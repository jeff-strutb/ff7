/* FF7 PC (1998, ff7.exe 1.00) -- byte-exact decompilation. Names are ours; original addresses in comments. */
/* Field-module globals. The field state block 0x00cf0000.. is addressed through a single base symbol
   g_cf so that every access is one relocation against g_cf with a constant addend; all such
   relocations imply the same original base (0xcf0000), which is what tools/score.py checks. */
#ifndef FIELD_GLOBALS_H
#define FIELD_GLOBALS_H
#include "ff7_types.h"

extern u8 g_cf[];                 /* base 0x00cf0000 (single symbol for the field state block) */

/* scalar / in-place access at a fixed offset into the block */
#define CF(t, off)   (*(t *)(g_cf + (off)))
/* a pointer/address VALUE stored in the block (Ghidra DAT_x used as a base address; kept as int
   so pointer arithmetic matches the original's integer-address codegen, cast to T* at deref). */
#define CFP(off)     (*(int *)(g_cf + (off)))

/* GDI SetRect, called through the import address table (0x7ac204). */
#ifndef _WINDEF_
struct tagRECT { long left, top, right, bottom; };
#endif
extern "C" __declspec(dllimport) int __stdcall SetRect(struct tagRECT *, int, int, int, int);

#endif
