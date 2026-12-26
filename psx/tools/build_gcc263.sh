#!/bin/sh
# Builds GCC 2.6.3's C compiler (cc1) and preprocessor (cpp) for the PlayStation, to run on this Mac.
#   psx/tools/build_gcc263.sh [gcc-2.6.3.tar.bz2]
# Unpacks the source, applies toolchain-patches/gcc-2.6.3-mac.patch and builds in build/psx/gcc263/native/work.
# Puts cc1 and cpp into psx/tools/toolchain/gcc263.
set -e

root=$(cd "$(dirname "$0")/../.." && pwd)
tar=${1:-$root/build/psx/gcc263/src/gcc-2.6.3.tar.bz2}
patch=$root/psx/tools/toolchain-patches/gcc-2.6.3-mac.patch
work=$root/build/psx/gcc263/native/work
out=$root/psx/tools/toolchain/gcc263
jobs=${JOBS:-2}

rm -rf "$work"
mkdir -p "$work" "$out"
tar xjf "$tar" -C "$work"
src=$work/gcc-2.6.3
chmod -R u+w "$src"
[ -n "$NO_PATCH" ] || (cd "$src" && patch -s -t -p1 < "$patch")

cd "$work"
cc=${CC:-clang}
flags="${CFLAGS:--O2} -std=gnu89 -fno-strict-aliasing -fwrapv -fno-common -w -DCROSS_COMPILE -DIN_GCC -I. -I$src -I$src/config"
flags="$flags -Wno-error=implicit-function-declaration"

# The headers configure would have made.
echo '#include "xm-mac.h"' > config.h
echo '#include "xm-mac.h"' > hconfig.h
echo '#include "xm-mac.h"' > tconfig.h
echo '#include "mips/psx.h"' > tm.h
cp "$src/config/mips/mips.md" md

# compile [flag...] -- file...: each to an object here, a few at a time
compile () {
  extra=
  while [ "$1" != -- ]; do extra="$extra $1"; shift; done
  shift
  printf '%s\n' "$@" | compile_with="$cc $flags $extra" xargs -P "$jobs" -n 1 \
    sh -c '$compile_with -c "$0" -o "$(basename "$0" .c).o" || exit 255'
}
from_src () { for f; do echo "$src/$f.c"; done; }
objects () { for f; do echo "$f.o"; done; }

# The bytecode tables.
compile -- $(from_src bi-arity bi-opcode bi-opname bi-parser bi-lexer bi-reverse)
for t in arity opcode opname; do
  $cc -o bi-$t bi-$t.o bi-parser.o bi-lexer.o bi-reverse.o
  ./bi-$t < "$src/bytecode.def" > bc-$t.h
done

# The generators, and what they make of the machine description.
gen () { $cc -o gen$1 gen$1.o rtl.o $2 obstack.o host-mac.o; }
compile -- $(from_src rtl obstack host-mac genconfig)
gen config
./genconfig md > insn-config.h
# genattr hands a name to an int in the text of an error, which never comes.
compile -Wno-error=int-conversion -- $(from_src rtlanal genflags gencodes genattr genemit genrecog genopinit genextract genpeep genoutput genattrtab)
for g in flags codes attr; do
  gen $g
  ./gen$g md > insn-$g.h
done
gen attrtab rtlanal.o
for g in emit recog opinit extract peep output; do gen $g; done
for g in emit recog opinit extract peep output attrtab; do ./gen$g md > insn-$g.c; done

# The compiler.
insn="insn-peep insn-opinit insn-recog insn-extract insn-output insn-emit insn-attrtab"
c="c-parse c-lang c-lex c-pragma c-decl c-typeck c-convert c-aux-info c-common c-iterate"
rest="toplev version tree print-tree stor-layout fold-const function stmt expr calls expmed explow optabs varasm
  rtl print-rtl rtlanal emit-rtl real dbxout sdbout dwarfout xcoffout integrate jump cse loop unroll flow stupid
  combine regclass local-alloc global reload reload1 caller-save reorg sched final recog reg-stack getpwd convert
  bc-emit bc-optab obstack"
cp "$src/config/mips/mips.c" aux-output.c
compile -include host-protos.h -- $(from_src $c $rest) $(for f in $insn aux-output; do echo $f.c; done)
$cc -o cc1 $(objects $c $rest $insn aux-output host-mac)

# The preprocessor.  Its directories are those of the Linux build.
top=/opt/cross
lib=$top/lib/gcc-lib/mips-sony-psx/2.6.3
cat > cpp-dirs.h <<EOF
#define GCC_INCLUDE_DIR "$lib/include"
#define GPLUSPLUS_INCLUDE_DIR "$top/lib/g++-include"
#define CROSS_INCLUDE_DIR "$lib/sys-include"
#define TOOL_INCLUDE_DIR "$top/mips-sony-psx/include"
EOF
compile -include cpp-dirs.h -- $(from_src cccp cexp)
$cc -o cpp $(objects cccp cexp version host-mac)

strip cc1 cpp
codesign -s - -f cc1 cpp 2>/dev/null
cp cc1 cpp "$out/"
ls -l "$out/cc1" "$out/cpp"
