// nativize: makes one source file of the native core from one file of the decompilation.
//
// The decompilation is C++ for a 32-bit machine. This reads a file as its compiler did (clang, for
// 32-bit Windows), so that every cast's meaning is known, and rewrites only what a 64-bit machine
// needs said differently (native/include/ref.h):
//
//   (T *)n            AT(T *, n)          a stored pointer becomes a native one
//   (int)p            REF(p)              a native pointer becomes a stored one
//   T **              ref<T> *            what lies in memory is a ref
//   T *v; ... &v      ref<T> v;           so is a pointer variable whose address is taken
//   f(s16 a)          f(int a_in)         where f is called through a pointer: its caller passes ints
//   sprintf(...)      ff7_sprintf(...)    the C library and Windows are the platform's
//   void f() { g(); }  int f() { return g(); }   where a caller by address uses g's answer (PASSES)
//
// The original's compiler laid a function's variables out in a known order, and the game walks from
// one into the next (a record on the stack is often several variables). A function that gives out the
// address of one keeps all of them in one record in that order: `L` for locals, `A` for parameters.
//
// usage: nativize SRC OUT LEFT_OUT CALLED_BY_ADDRESS GAME PASSES -- compiler flags
#include "clang/AST/ASTConsumer.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/ParentMapContext.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/FrontendAction.h"
#include "clang/Lex/Lexer.h"
#include "clang/Lex/Preprocessor.h"
#include "clang/Rewrite/Core/Rewriter.h"
#include "clang/Tooling/Tooling.h"
#include <algorithm>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>

using namespace clang;

static std::string gOut;
static std::set<std::string> gLeftOut, gByAddress, gGame, gPasses;
static std::map<unsigned, std::string> gTexts;      // offset in the file: address      // (gGame: every function that is the game's own)

static std::set<std::string> readList(const char *path) {
    std::set<std::string> s;
    std::ifstream f(path);
    for (std::string l; f >> l;) s.insert(l);
    return s;
}

// ---- types -------------------------------------------------------------------------------------

static std::string spell(QualType t, const PrintingPolicy &pp);

// int (*)(float, int): a float goes to a function called by address as an f32arg
static std::string throughPointer(std::string s) {
    s = std::regex_replace(s, std::regex(" *__attribute__\\(\\(cdecl\\)\\)"), "");
    size_t i = s.find("(*)(");
    if (i == std::string::npos) return s;
    return s.substr(0, i) + std::regex_replace(s.substr(i), std::regex("\\bfloat\\b"), "f32arg");
}
static bool takesFloat(QualType t) {
    const auto *p = t->getAs<PointerType>();
    const auto *f = p ? p->getPointeeType()->getAs<FunctionProtoType>() : nullptr;
    if (f) for (QualType a : f->param_types()) if (a->isSpecificBuiltinType(BuiltinType::Float)) return true;
    return false;
}

// a type as it lies in memory: a pointer there is a ref
static std::string spellStored(QualType t, const PrintingPolicy &pp) {
    if (const auto *p = t->getAs<PointerType>()) {
        QualType e = p->getPointeeType();
        return "ref<" + (e->isPointerType() ? spellStored(e, pp) : e.getAsString(pp)) + ">";
    }
    return spell(t, pp);
}

static std::string spell(QualType t, const PrintingPolicy &pp) {
    if (const auto *p = t->getAs<PointerType>()) {
        QualType e = p->getPointeeType();
        if (e->isFunctionType()) return throughPointer(t.getAsString(pp));
        if (e->isPointerType()) return spellStored(e, pp) + " *";
        if (e->isArrayType()) return t.getAsString(pp);
        return e.getAsString(pp) + " *";
    }
    return t.getAsString(pp);
}

static bool storesPointer(QualType t) {          // T **, or an array of pointers
    if (const auto *p = t->getAs<PointerType>()) return p->getPointeeType()->isPointerType();
    if (t->isArrayType()) return QualType(t->getBaseElementTypeUnsafe(), 0)->isPointerType();
    return false;
}

// ---- the original compiler's order of locals (tools/c1hash.py) ------------------------------------

static unsigned bucket(llvm::StringRef s) {
    uint32_t v = 0;
    for (unsigned char c : s) v = (v << 2) + (v >> 4) + c;
    return (v ^ (v >> 16)) & 15;
}

// ---- one function --------------------------------------------------------------------------------

// variables whose address leaves the expression it is taken in
struct Escapes : RecursiveASTVisitor<Escapes> {
    ASTContext &c;
    std::set<const VarDecl *> taken;
    explicit Escapes(ASTContext &c) : c(c) {}

    static const VarDecl *root(const Expr *e) {
        for (;;) {
            e = e->IgnoreParenImpCasts();
            if (auto *m = dyn_cast<MemberExpr>(e)) { if (m->isArrow()) return nullptr; e = m->getBase(); }
            else if (auto *a = dyn_cast<ArraySubscriptExpr>(e)) {
                const Expr *b = a->getBase()->IgnoreParenImpCasts();
                if (!b->getType()->isArrayType()) return nullptr;
                e = b;
            } else break;
        }
        if (auto *d = dyn_cast<DeclRefExpr>(e))
            if (auto *v = dyn_cast<VarDecl>(d->getDecl()))
                if (v->hasLocalStorage()) return v;
        return nullptr;
    }
    bool VisitUnaryOperator(UnaryOperator *u) {
        if (u->getOpcode() == UO_AddrOf)
            if (auto *v = root(u->getSubExpr())) taken.insert(v);
        return true;
    }
    bool VisitImplicitCastExpr(ImplicitCastExpr *i) {
        if (i->getCastKind() != CK_ArrayToPointerDecay) return true;
        auto ps = c.getParents(*i);
        if (!ps.empty())
            if (auto *a = ps[0].get<ArraySubscriptExpr>())
                if (a->getBase() == i) return true;
        if (auto *v = root(i->getSubExpr())) taken.insert(v);
        return true;
    }
};

class Convert : public RecursiveASTVisitor<Convert> {
    using Base = RecursiveASTVisitor<Convert>;
    ASTContext &c;
    Rewriter &rw;
    SourceManager &sm;
    PrintingPolicy pp;
    std::map<const VarDecl *, std::string> renamed;
    std::set<unsigned> done;                     // casts already rewritten, by offset

public:
    int problems = 0;

    Convert(ASTContext &c, Rewriter &rw) : c(c), rw(rw), sm(c.getSourceManager()), pp(c.getLangOpts()) {
        pp.SuppressTagKeyword = true;
        pp.Bool = true;
    }

    void complain(SourceLocation l, const llvm::Twine &why) {
        llvm::errs() << sm.getFilename(sm.getExpansionLoc(l)) << ":" << sm.getExpansionLineNumber(l) << ": " << why << "\n";
        problems++;
    }
    // where a token stands in the file; a macro's body is rewritten where it is written
    SourceLocation at(SourceLocation l) { return sm.getSpellingLoc(l); }
    bool mine(SourceLocation l) { return sm.isWrittenInMainFile(at(l)); }
    SourceLocation after(SourceLocation l) {
        l = at(l);
        return l.getLocWithOffset(Lexer::MeasureTokenLength(l, sm, c.getLangOpts()));
    }
    std::string text(SourceRange r) {
        return Lexer::getSourceText(CharSourceRange::getCharRange(at(r.getBegin()), after(r.getEnd())), sm, c.getLangOpts()).str();
    }
    void replace(SourceLocation b, SourceLocation e, const std::string &s) {
        unsigned n = sm.getFileOffset(after(e)) - sm.getFileOffset(at(b));
        rw.ReplaceText(at(b), n, s);
    }

    // ---- casts
    bool VisitCStyleCastExpr(CStyleCastExpr *x) {
        if (!mine(x->getLParenLoc())) return true;
        if (!done.insert(sm.getFileOffset(at(x->getLParenLoc()))).second) return true;
        QualType to = x->getTypeAsWritten();
        switch (x->getCastKind()) {
        case CK_IntegralToPointer:
        case CK_NullToPointer:
            replace(x->getLParenLoc(), x->getRParenLoc(), "AT(" + spell(to, pp) + ", ");
            rw.InsertTextAfter(after(x->getSubExpr()->getEndLoc()), ")");
            return true;
        case CK_PointerToIntegral:
            if (c.getTypeSize(to) != 32) complain(x->getBeginLoc(), "a pointer cast to a number that is not 32 bits");
            replace(x->getLParenLoc(), x->getRParenLoc(), to->isUnsignedIntegerType() ? "(u32)REF(" : "REF(");
            rw.InsertTextAfter(after(x->getSubExpr()->getEndLoc()), ")");
            return true;
        case CK_FloatingToIntegral:
            // the original goes by way of 64 bits and keeps the low ones; other machines stop at the largest int
            rw.InsertTextAfter(after(x->getRParenLoc()), "(long long)");
            return true;
        default:
            if (storesPointer(to) || takesFloat(to)) replace(x->getLParenLoc(), x->getRParenLoc(), "(" + spell(to, pp) + ")");
            return true;
        }
    }
    bool VisitImplicitCastExpr(ImplicitCastExpr *x) {
        if (x->getCastKind() == CK_IntegralToPointer || x->getCastKind() == CK_PointerToIntegral)
            complain(x->getBeginLoc(), "a pointer and a number change into each other unsaid");
        if (x->getCastKind() == CK_FloatingToIntegral && mine(x->getBeginLoc()) &&
            done.insert(sm.getFileOffset(at(x->getBeginLoc())) | 0x40000000u).second) {
            rw.InsertTextAfter(at(x->getBeginLoc()), "(" + x->getType().getAsString(pp) + ")(long long)(");
            rw.InsertTextAfter(after(x->getEndLoc()), ")");
        }
        return true;
    }
    bool VisitCompoundAssignOperator(CompoundAssignOperator *x) {
        if (x->getLHS()->getType()->isIntegerType() && x->getComputationResultType()->isRealFloatingType())
            complain(x->getOperatorLoc(), "a float is added to a number in place");
        return true;
    }

    // c ? stored : native  has no one type until the stored pointer is read as a native one
    bool VisitConditionalOperator(ConditionalOperator *x) {
        if (!x->getType()->isPointerType() || !mine(x->getQuestionLoc())) return true;
        for (Expr *e : {x->getTrueExpr(), x->getFalseExpr()}) {
            Expr *in = e->IgnoreParenImpCasts();
            if (!in->isLValue() || !(isa<MemberExpr>(in) || isa<DeclRefExpr>(in) || isa<ArraySubscriptExpr>(in))) continue;
            if (!in->getType()->isPointerType() || !done.insert(sm.getFileOffset(at(e->getBeginLoc())) | 0x80000000u).second) continue;
            rw.InsertTextBefore(at(e->getBeginLoc()), "(" + spell(x->getType(), pp) + ")");
        }
        return true;
    }

    // ---- texts in the game's letters: the original's own, not the literal, which ends at the first space
    bool VisitStringLiteral(StringLiteral *x) {
        SourceLocation l = x->getBeginLoc();
        if (gTexts.empty() || !l.isFileID() || !sm.isInMainFile(l)) return true;
        auto t = gTexts.find(sm.getFileOffset(l));
        if (t != gTexts.end()) replace(l, x->getEndLoc(), "((char *)ff7_data_at(" + t->second + "))");
        return true;
    }

    // ---- calls through a pointer whose answer is used (NATIVIZE_USED names a file for the list)
    bool VisitCallExpr(CallExpr *x) {
        static const char *list = getenv("NATIVIZE_USED");
        if (!list || x->getDirectCallee() || isa<CXXMemberCallExpr>(x) || x->getType()->isVoidType() || !mine(x->getBeginLoc())) return true;
        DynTypedNode n = DynTypedNode::create(*x);
        for (;;) {
            auto ps = c.getParents(n);
            if (ps.empty()) return true;
            if (ps[0].get<ParenExpr>()) { n = ps[0]; continue; }
            if (auto *e = ps[0].get<ImplicitCastExpr>()) { (void)e; n = ps[0]; continue; }
            if (ps[0].get<CompoundStmt>()) return true;
            if (auto *i = ps[0].get<IfStmt>()) if (i->getCond() != n.get<Expr>()) return true;
            break;
        }
        std::ofstream(list, std::ios::app) << sm.getFilename(at(x->getBeginLoc())).str() << ":" << sm.getSpellingLineNumber(at(x->getBeginLoc())) << ": " << text(x->getSourceRange()) << "\n";
        return true;
    }

    // ---- names
    bool VisitDeclRefExpr(DeclRefExpr *d) {
        if (!mine(d->getLocation())) return true;
        if (auto *v = dyn_cast<VarDecl>(d->getDecl())) {
            auto i = renamed.find(v);
            if (i != renamed.end() && done.insert(sm.getFileOffset(at(d->getLocation()))).second)
                replace(d->getLocation(), d->getLocation(), i->second);
        } else if (auto *f = dyn_cast<FunctionDecl>(d->getDecl())) {
            if (platform(f) && done.insert(sm.getFileOffset(at(d->getLocation()))).second)
                rw.InsertTextAfter(at(d->getLocation()), "ff7_");
        }
        return true;
    }
    static bool platform(const FunctionDecl *f) {
        if (!f->getIdentifier() || isa<CXXMethodDecl>(f)) return false;
        return f->isExternC() && !f->hasBody() && !gGame.count(f->getName().str());
    }

    // ---- declarations at file scope
    void fileScope(Decl *d) {
        if (!mine(d->getLocation())) return;
        if (auto *l = dyn_cast<LinkageSpecDecl>(d)) {
            bool only = true;
            for (auto *i : l->decls()) if (!isa<FunctionDecl>(i) || !platform(cast<FunctionDecl>(i))) only = false;
            if (only) { drop(l->getSourceRange(), true); return; }
            for (auto *i : l->decls()) fileScope(i);
            return;
        }
        if (auto *f = dyn_cast<FunctionDecl>(d)) {
            if (f->hasBody() && f->isThisDeclarationADefinition()) function(f);
            else if (platform(f)) drop(f->getSourceRange(), true);
            else signature(f, false);
            return;
        }
        if (auto *r = dyn_cast<CXXRecordDecl>(d)) {
            if (!r->isThisDeclarationADefinition()) return;
            for (auto *f : r->fields()) storedDeclarator(f);
            for (auto *m : r->methods()) {
                if (!m->isUserProvided()) continue;
                if (m->hasInlineBody()) function(m); else signature(m, false);
            }
            return;
        }
        if (auto *v = dyn_cast<VarDecl>(d)) {
            storedDeclarator(v);
            if (v->isThisDeclarationADefinition() != VarDecl::DeclarationOnly && v->getInit()) TraverseStmt(v->getInit());
        }
    }
    void drop(SourceRange r, bool semi) {
        SourceLocation e = after(r.getEnd());
        if (semi) {
            auto t = Lexer::findNextToken(at(r.getEnd()), sm, c.getLangOpts());
            if (t && t->is(tok::semi)) e = after(t->getLocation());
        }
        rw.RemoveText(at(r.getBegin()), sm.getFileOffset(e) - sm.getFileOffset(at(r.getBegin())));
    }
    // a field, or a variable in memory: T *name becomes ref<T> name
    void storedDeclarator(DeclaratorDecl *d) {
        QualType t = d->getType(), e = t;
        while (const auto *a = e->getAsArrayTypeUnsafe()) e = a->getElementType();
        if (!e->isPointerType() || !mine(d->getLocation())) return;
        SourceLocation b = d->getTypeSpecStartLoc();
        if (at(b) == at(d->getLocation())) return;
        auto next = Lexer::findNextToken(at(d->getEndLoc()), sm, c.getLangOpts());
        if (next && next->is(tok::comma)) { complain(d->getLocation(), "several stored pointers in one declaration"); return; }
        unsigned n = sm.getFileOffset(at(d->getLocation())) - sm.getFileOffset(at(b));
        rw.ReplaceText(at(b), n, spellStored(e, pp) + " ");
    }

    // ---- functions
    static bool narrow(QualType t) {
        t = t.getCanonicalType();
        return t->isIntegerType() && !t->isBooleanType() && (t->isSpecificBuiltinType(BuiltinType::Short) || t->isSpecificBuiltinType(BuiltinType::UShort) ||
               t->isAnyCharacterType() || t->isSpecificBuiltinType(BuiltinType::SChar) || t->isSpecificBuiltinType(BuiltinType::UChar));
    }
    static bool calledByAddress(const FunctionDecl *f) { return f->getIdentifier() && gByAddress.count(f->getName().str()); }

    static bool passes(const FunctionDecl *f) {
        return !isa<CXXMethodDecl>(f) && f->getIdentifier() && f->getReturnType()->isVoidType() && gPasses.count(f->getName().str());
    }
    // the call a function ends in gives its answer
    void answer(Stmt *s) {
        if (auto *b = dyn_cast_or_null<CompoundStmt>(s)) { if (!b->body_empty()) answer(b->body_back()); return; }
        if (auto *i = dyn_cast_or_null<IfStmt>(s)) { answer(i->getThen()); answer(i->getElse()); return; }
        auto *x = dyn_cast_or_null<CallExpr>(s);
        const FunctionDecl *g = x ? x->getDirectCallee() : nullptr;
        if (!g || (g->getReturnType()->isVoidType() && !passes(g)) || g->getReturnType()->isRealFloatingType() || g->getReturnType()->isRecordType()) return;
        bool p = g->getReturnType()->isPointerType();
        if (p && platform(g)) return;            // memcpy and its like
        rw.InsertTextBefore(at(x->getBeginLoc()), p ? "return REF(" : "return ");
        if (p) rw.InsertTextAfter(after(x->getEndLoc()), ")");
    }
    struct Returns : RecursiveASTVisitor<Returns> {
        std::vector<ReturnStmt *> all;
        bool VisitReturnStmt(ReturnStmt *r) { all.push_back(r); return true; }
    };

    // the parameters as other files see them; returns the lines that open the body
    void signature(FunctionDecl *f, bool body, std::string *open = nullptr, const std::set<const VarDecl *> *own = nullptr) {
        if (passes(f)) replace(f->getReturnTypeSourceRange().getBegin(), f->getReturnTypeSourceRange().getEnd(), "int");
        for (auto *p : f->parameters()) {
            bool real = calledByAddress(f) && p->getType()->isSpecificBuiltinType(BuiltinType::Float);
            bool ptr = calledByAddress(f) && p->getType()->isPointerType();
            if (ptr && p->getType()->getPointeeType()->isFunctionType()) { complain(p->getLocation(), "a function pointer given to a function called by address"); ptr = false; }
            bool widen = real || ptr || (calledByAddress(f) && narrow(p->getType()));
            bool apart = body && own && own->count(p);
            if (!widen && !apart) {
                if (storesPointer(p->getType())) retype(p, spell(p->getType(), pp) + " ");
                continue;
            }
            std::string name = p->getName().str(), was = spell(p->getType(), pp), is = real ? "f32arg" : ptr ? "refarg" + spellStored(p->getType(), pp).substr(3) : widen ? "int" : was;
            if (!body) { if (widen) retype(p, name.empty() ? is : is + " "); continue; }
            retype(p, is + (is.back() == '*' ? "" : " "));
            if (name.empty()) continue;
            replace(p->getLocation(), p->getLocation(), name + "_in");
            // the whole four bytes of a narrow parameter's place, as the original's callers pushed them
            if (apart && narrow(p->getType())) *open += "    *(int *)&" + renamed[p] + " = " + name + "_in;\n";
            else if (apart) *open += "    " + renamed[p] + " = " + (widen ? "(" + was + ")" : "") + name + "_in;\n";
            else *open += "    " + was + " " + name + " = (" + was + ")" + name + "_in;\n";
        }
    }
    void retype(ParmVarDecl *p, const std::string &s) {
        SourceLocation b = p->getTypeSpecStartLoc();
        if (p->getIdentifier()) rw.ReplaceText(at(b), sm.getFileOffset(at(p->getLocation())) - sm.getFileOffset(at(b)), s);
        else replace(b, p->getEndLoc(), s);
    }

    struct Slot { VarDecl *v; DeclStmt *s; int order; };

    void function(FunctionDecl *f) {
        if (f->getIdentifier() && gLeftOut.count(f->getName().str())) { drop(withHeader(f), false); return; }
        auto *body = cast<CompoundStmt>(f->getBody());
        Escapes esc(c);
        esc.TraverseStmt(body);
        renamed.clear();

        std::vector<Slot> slots;
        bool frame = false;
        for (auto *s : body->body())
            if (auto *ds = dyn_cast<DeclStmt>(s))
                for (auto *d : ds->decls())
                    if (auto *v = dyn_cast<VarDecl>(d)) {
                        if (!v->hasLocalStorage()) continue;
                        slots.push_back({v, ds, (int)slots.size()});
                        if (esc.taken.count(v)) frame = true;
                    }
        std::string open;
        if (frame) {
            for (auto &s : slots) renamed[s.v] = "L." + s.v->getName().str();
            // nearest the frame's base first: bucket up, later declaration first; then turned round
            std::vector<Slot> o = slots;
            std::stable_sort(o.begin(), o.end(), [](const Slot &a, const Slot &b) {
                unsigned x = bucket(a.v->getName()), y = bucket(b.v->getName());
                return x != y ? x < y : a.order > b.order;
            });
            std::reverse(o.begin(), o.end());
            open += "    FRAME {\n";
            for (auto &s : o) open += "        SLOT " + member(s.v) + ";\n";
            open += "    } L;\n";
        }
        // parameters: from the first one whose address is taken to the last
        std::set<const VarDecl *> own;
        bool args = false;
        for (auto *p : f->parameters()) {
            if (esc.taken.count(p)) args = true;
            if (args && p->getIdentifier()) own.insert(p);
        }
        if (args) {
            open += "    FRAME {\n";
            for (auto *p : f->parameters())
                if (own.count(p)) {
                    renamed[p] = "A." + p->getName().str();
                    open += "        SLOT " + member(p) + ";\n";
                }
            open += "    } A;\n";
        }
        signature(f, true, &open, &own);

        // the declarations themselves
        std::set<DeclStmt *> seen;
        for (auto &s : slots) {
            if (frame) {
                if (!seen.insert(s.s).second) continue;
                std::string set;
                for (auto *d : s.s->decls()) {
                    auto *v = cast<VarDecl>(d);
                    if (!v->getInit() || isa<CXXConstructExpr>(v->getInit())) continue;
                    if (v->getType()->isArrayType() || v->getType()->isRecordType())
                        set += "    { static const " + declared(v) + " = " + text(v->getInit()->getSourceRange()) + "; ff7_copy(&" + renamed[v] + ", &" + v->getName().str() + ", sizeof " + renamed[v] + "); }\n";
                    else { keep.push_back(v); }
                }
                bool simple = true;
                for (auto *d : s.s->decls()) if (std::find(keep.begin(), keep.end(), d) != keep.end()) simple = false;
                if (simple) { drop(s.s->getSourceRange(), false); open += set; }
                else {
                    // T v = e;  becomes  L.v = e;  in its place
                    if (!s.s->isSingleDecl()) complain(s.s->getBeginLoc(), "several set variables in one declaration");
                    auto *v = cast<VarDecl>(s.s->getSingleDecl());
                    rw.ReplaceText(at(s.s->getBeginLoc()), sm.getFileOffset(after(v->getLocation())) - sm.getFileOffset(at(s.s->getBeginLoc())), renamed[v]);
                }
            } else if (storesPointer(s.v->getType()) || (s.v->getType()->isArrayType() && storesPointer(s.v->getType()))) {
                if (!s.s->isSingleDecl()) complain(s.s->getBeginLoc(), "several stored pointers in one declaration");
                else if (s.v->getType()->isArrayType()) storedDeclarator(s.v);
                else rw.ReplaceText(at(s.v->getTypeSpecStartLoc()), sm.getFileOffset(at(s.v->getLocation())) - sm.getFileOffset(at(s.v->getTypeSpecStartLoc())), spell(s.v->getType(), pp));
            }
        }
        for (auto *v : esc.taken)
            if (!renamed.count(v)) {
                if (v->getType()->isPointerType()) storedDeclarator(const_cast<VarDecl *>(v));
            }
        if (!open.empty()) rw.InsertTextAfter(after(body->getLBracLoc()), "\n" + open.substr(0, open.size() - 1));
        if (passes(f)) {
            answer(body);
            Returns r;
            r.TraverseStmt(body);
            for (auto *x : r.all) rw.InsertTextAfter(after(x->getEndLoc()), " 0");
            rw.InsertTextBefore(at(body->getRBracLoc()), "    return 0;\n");
        }
        TraverseStmt(body);
    }
    std::vector<const Decl *> keep;

    // the comment and tag above a function that is left out go with it
    SourceRange withHeader(FunctionDecl *f) { return f->getSourceRange(); }

    std::string member(const VarDecl *v) {
        QualType t = v->getType();
        std::string dims;
        while (const auto *a = c.getAsConstantArrayType(t)) {
            dims += "[" + std::to_string(a->getSize().getZExtValue()) + "]";
            t = a->getElementType();
        }
        return spellStored(t.getUnqualifiedType(), pp) + " " + v->getName().str() + dims;
    }
    std::string declared(const VarDecl *v) { return member(v); }
};

class Consumer : public ASTConsumer {
    Rewriter &rw;
    int &problems;
public:
    Consumer(Rewriter &rw, int &p) : rw(rw), problems(p) {}
    void HandleTranslationUnit(ASTContext &c) override {
        if (c.getDiagnostics().hasUncompilableErrorOccurred()) return;
        Convert v(c, rw);
        for (auto *d : c.getTranslationUnitDecl()->decls()) v.fileScope(d);
        // macros are rewritten where they are written, once, by their first use
        problems = v.problems;
    }
};

class Action : public ASTFrontendAction {
    Rewriter rw;
    int problems = 0;
public:
    std::unique_ptr<ASTConsumer> CreateASTConsumer(CompilerInstance &ci, llvm::StringRef) override {
        rw.setSourceMgr(ci.getSourceManager(), ci.getLangOpts());
        return std::make_unique<Consumer>(rw, problems);
    }
    void EndSourceFileAction() override {
        auto &sm = rw.getSourceMgr();
        if (getCompilerInstance().getDiagnostics().hasUncompilableErrorOccurred()) return;
        std::string s;
        if (auto *b = rw.getRewriteBufferFor(sm.getMainFileID())) { llvm::raw_string_ostream o(s); b->write(o); }
        else s = sm.getBufferData(sm.getMainFileID()).str();
        // the original compiler's switches mean nothing here
        std::istringstream in(s);
        std::string out;
        int blank = 0;
        for (std::string l; std::getline(in, l);) {
            if (l.rfind("#pragma intrinsic", 0) == 0 || l.rfind("#pragma function", 0) == 0) continue;
            bool empty = l.find_first_not_of(" \t") == std::string::npos;
            blank = empty ? blank + 1 : 0;
            if (blank > 1) continue;
            out += empty ? "\n" : l + "\n";
        }
        std::ofstream(gOut) << out;
    }
};

int main(int argc, const char **argv) {
    int dash = 0;
    for (int i = 1; i < argc; i++) if (std::string(argv[i]) == "--") { dash = i; break; }
    if (dash != 7) { llvm::errs() << "usage: nativize SRC OUT LEFT_OUT CALLED_BY_ADDRESS GAME PASSES -- flags\n"; return 2; }
    gOut = argv[2];
    gLeftOut = readList(argv[3]);
    gByAddress = readList(argv[4]);
    gGame = readList(argv[5]);
    gPasses = readList(argv[6]);
    if (const char *texts = getenv("NATIVIZE_TEXTS")) {
        std::ifstream t(texts);
        std::string where, address, file = std::string(argv[1]) + ":";
        while (t >> where >> address)
            if (where.compare(0, file.size(), file) == 0) gTexts[(unsigned)atoi(where.c_str() + file.size())] = address;
    }
    std::vector<std::string> args(argv + dash + 1, argv + argc);
    std::ifstream f(argv[1]);
    std::stringstream code;
    code << f.rdbuf();
    // the original's compiler took  c ? "a" : "b"  for a char *
    std::string src = std::regex_replace(code.str(), std::regex("\\? (\"[^\"\\n]*\") : (\"[^\"\\n]*\")(?=[,)])"), "? (char *)$1 : (char *)$2");
    return tooling::runToolOnCodeWithArgs(std::make_unique<Action>(), src, args, argv[1], "nativize") ? 0 : 1;
}
