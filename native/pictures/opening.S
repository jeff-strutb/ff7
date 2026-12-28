/* The picture behind the names of the opening, in every build, locked (tools/seal_opening.py). */
#ifdef __APPLE__
.section __TEXT,__const
#define NAME(x) _##x
#else
#ifdef _WIN32
.section .rdata,"dr"
#else
.section .rodata
#endif
#define NAME(x) x
#endif
.p2align 4
.globl NAME(ff7_opening)
NAME(ff7_opening):
.incbin "native/pictures/opening.ff7p"
.globl NAME(ff7_opening_end)
NAME(ff7_opening_end):
#ifdef __ELF__
.section .note.GNU-stack,"",%progbits
#endif
