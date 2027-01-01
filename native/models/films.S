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
.globl NAME(ff7_film_light)
NAME(ff7_film_light):
.incbin "native/models/light.ff7y"
.globl NAME(ff7_film_light_end)
NAME(ff7_film_light_end):
.p2align 4
.globl NAME(ff7_film_full)
NAME(ff7_film_full):
.incbin "native/models/full.ff7r"
.globl NAME(ff7_film_full_end)
NAME(ff7_film_full_end):
#ifdef __ELF__
.section .note.GNU-stack,"",%progbits
#endif
