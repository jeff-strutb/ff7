# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_tears 801B0450 tranquilizer_flake_request
.section .data.tranquilizer_flake_request, "aw", @progbits
.globl tranquilizer_flake_request
tranquilizer_flake_request:
    .incbin "orig/psx-jp/MAGIC/TEARS.BIN", 0x450, 0x4
.globl D_801B0454
D_801B0454:
    .incbin "orig/psx-jp/MAGIC/TEARS.BIN", 0x454, 0x4
.globl D_801B0458
D_801B0458:
    .incbin "orig/psx-jp/MAGIC/TEARS.BIN", 0x458, 0x1
.globl D_801B0459
D_801B0459:
    .incbin "orig/psx-jp/MAGIC/TEARS.BIN", 0x459, 0x1
.globl D_801B045A
D_801B045A:
    .incbin "orig/psx-jp/MAGIC/TEARS.BIN", 0x45A, 0x6
