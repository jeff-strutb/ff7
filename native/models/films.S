/* Keep the same trained tables in standalone, mobile and builder binaries. */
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
.globl NAME(ff7_medium)
NAME(ff7_medium):
.incbin "native/models/c96.ff7y"
.globl NAME(ff7_medium_end)
NAME(ff7_medium_end):
.p2align 4
.globl NAME(ff7_high)
NAME(ff7_high):
.incbin "native/models/c160.ff7y"
.globl NAME(ff7_high_end)
NAME(ff7_high_end):
#ifdef __ELF__
.section .note.GNU-stack,"",%progbits
#endif
