# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BC72C UseGlidingCamera
# WHAT IT DOES: Shows the battle through the camera that glides while nothing happens.
# HOW: GlideCameraTowardsFixed moves the fourth view, which is then taken.
# Entry: nothing. Exit: nothing.
.section .text.UseGlidingCamera, "ax", @progbits
.globl UseGlidingCamera
UseGlidingCamera:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal GlideCameraTowardsFixed
     nop
    jal UseCameraView
     ori $a0, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC754 UseFixedCamera
# WHAT IT DOES: Shows the battle through one of the fixed cameras of its formation.
# HOW: Copies eye and target of the one in use.
# Entry: nothing. Exit: nothing.
.section .text.UseFixedCamera, "ax", @progbits
.globl UseFixedCamera
UseFixedCamera:
    lui $v1, %hi(fixedCameraNumber)
    lbu $v1, %lo(fixedCameraNumber)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(formationCameras)
    addiu $at, $at, %lo(formationCameras)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_eye)
    sh $v1, %lo(camera_eye)($at)
    lui $at, %hi(D_80163A26)
    addiu $at, $at, %lo(D_80163A26)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801590FE)
    sh $v1, %lo(D_801590FE)($at)
    lui $at, %hi(D_80163A28)
    addiu $at, $at, %lo(D_80163A28)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80159100)
    sh $v1, %lo(D_80159100)($at)
    lui $at, %hi(D_80163A2A)
    addiu $at, $at, %lo(D_80163A2A)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_target)
    sh $v1, %lo(camera_target)($at)
    lui $at, %hi(D_80163A2C)
    addiu $at, $at, %lo(D_80163A2C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801035E6)
    sh $v1, %lo(D_801035E6)($at)
    lui $at, %hi(D_80163A2E)
    addiu $at, $at, %lo(D_80163A2E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801035E8)
    sh $v0, %lo(D_801035E8)($at)
    jr $ra
     nop

# @routine battle 800BC81C RunCameraScripts
# WHAT IT DOES: Runs the camera scripts for one picture.
# HOW: For each of the three pairs the target comes first, because the eye can depend on it; then the movements that
#      the scripts have started. Nothing is done while the scripts are halted.
# Entry: the camera number, the action. Exit: nothing.
.section .text.RunCameraScripts, "ax", @progbits
.globl RunCameraScripts
RunCameraScripts:
    lui $v0, %hi(camera_scripts_halted)
    lbu $v0, %lo(camera_scripts_halted)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L800BC890
     sw $s0, 0x10($sp)
    addu $s1, $zero, $zero
    sll $v0, $a1, 16
    sra $s3, $v0, 16
    sll $v0, $a0, 16
    sra $s2, $v0, 16
    andi $s0, $s1, 0xFF
.L800BC858:
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal RunCameraTargetScript
     addu $a2, $s2, $zero
    addu $a0, $s0, $zero
    addu $a1, $s3, $zero
    jal RunCameraEyeScript
     addu $a2, $s2, $zero
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L800BC858
     andi $s0, $s1, 0xFF
    jal RunCameraTasks
     nop
.L800BC890:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800BC8B0 ChooseBattleCamera
# WHAT IT DOES: Chooses through which camera the battle is seen.
# HOW: The setting for the camera, the stage and the camera number decide between the fixed camera, the gliding one
#      and the one the scripts move. With the fixed camera seven numbers still get the scripts' one. Stage 78 never
#      has the fixed camera: the setting itself is changed there.
# Entry: the camera number. Exit: nothing.
.section .text.ChooseBattleCamera, "ax", @progbits
.globl ChooseBattleCamera
ChooseBattleCamera:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x4E
    bne $v1, $v0, .L800BC8E0
     sw $ra, 0x10($sp)
    lui $v1, %hi(menu_settings)
    addiu $v1, $v1, %lo(menu_settings)
    lhu $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFCFF
    sh $v0, 0x0($v1)
.L800BC8E0:
    lui $v1, %hi(victoryShown)
    lbu $v1, %lo(victoryShown)($v1)
    ori $v0, $zero, 0x64
    bne $v1, $v0, .L800BC914
     ori $v1, $zero, 0x100
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    andi $v0, $v0, 0x300
    beq $v0, $v1, .L800BC9E4
     nop
    j .L800BCA2C
     nop
.L800BC914:
    lui $v0, %hi(battleInputWindow)
    lh $v0, %lo(battleInputWindow)($v0)
    nop
    bne $v0, $zero, .L800BC93C
     sll $v0, $a0, 16
    lui $v0, %hi(cinematicEffectActive)
    lbu $v0, %lo(cinematicEffectActive)($v0)
    nop
    beq $v0, $zero, .L800BCA1C
     sll $v0, $a0, 16
.L800BC93C:
    sra $a1, $v0, 16
    addiu $v0, $zero, -0x2
    beq $a1, $v0, .L800BCA2C
     addiu $v0, $zero, -0x1
    bne $a1, $v0, .L800BC974
     ori $v1, $zero, 0x100
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    andi $v0, $v0, 0x300
    beq $v0, $v1, .L800BC9E4
     nop
    j .L800BCA1C
     nop
.L800BC974:
    lui $v0, %hi(menu_settings)
    lhu $v0, %lo(menu_settings)($v0)
    nop
    andi $v0, $v0, 0x300
    bne $v0, $v1, .L800BC9F4
     ori $v0, $zero, 0x1
    addiu $v0, $a0, -0x3B
    andi $v0, $v0, 0xFFFF
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800BC9C8
     ori $v0, $zero, 0x45
    beq $a1, $v0, .L800BC9C8
     ori $v0, $zero, 0x59
    beq $a1, $v0, .L800BC9C8
     ori $v0, $zero, 0x6D
    beq $a1, $v0, .L800BC9C8
     ori $v0, $zero, 0x77
    beq $a1, $v0, .L800BC9C8
     ori $v0, $zero, 0xCB
    bne $a1, $v0, .L800BC9E4
     nop
.L800BC9C8:
    lui $v1, %hi(battleShowIdle)
    lbu $v1, %lo(battleShowIdle)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BCA1C
     nop
    j .L800BCA2C
     nop
.L800BC9E4:
    jal UseFixedCamera
     nop
    j .L800BCA48
     nop
.L800BC9F4:
    lui $v1, %hi(battleShowIdle)
    lbu $v1, %lo(battleShowIdle)($v1)
    nop
    bne $v1, $v0, .L800BCA2C
     ori $v0, $zero, 0x4E
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    nop
    beq $v1, $v0, .L800BCA2C
     nop
.L800BCA1C:
    jal UseGlidingCamera
     nop
    j .L800BCA48
     nop
.L800BCA2C:
    lui $a0, %hi(cameraViewNumber)
    lbu $a0, %lo(cameraViewNumber)($a0)
    ori $v0, $zero, 0x1
    lui $at, %hi(cameraGlideOn)
    sb $v0, %lo(cameraGlideOn)($at)
    jal UseCameraView
     nop
.L800BCA48:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BCA58 UseCameraView
# WHAT IT DOES: Shows the battle through one of the four views the scripts move.
# HOW: Copies its eye and its target.
# Entry: the view. Exit: nothing.
.section .text.UseCameraView, "ax", @progbits
.globl UseCameraView
UseCameraView:
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_eye)
    sh $v1, %lo(camera_eye)($at)
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801590FE)
    sh $v1, %lo(D_801590FE)($at)
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80159100)
    sh $v1, %lo(D_80159100)($at)
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_target)
    sh $v1, %lo(camera_target)($at)
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_801035E6)
    sh $v1, %lo(D_801035E6)($at)
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801035E8)
    sh $v0, %lo(D_801035E8)($at)
    jr $ra
     nop

# @routine battle 800BCB1C RunCameraEyeScript
# WHAT IT DOES: Runs the script that moves the camera's eye until it waits or ends.
# HOW: Takes the script by the camera number: three for each in the loaded file, others for the opening, for the time
#      between actions and for the end. Commands set the eye at once, beside a unit or on a circle round it, or start
#      a movement as a camera task; others wait, play a sound, flash the screen or choose who is looked at.
# Entry: which of the three scripts, the action, which is not used, the camera number. Exit: nothing.
.section .text.RunCameraEyeScript, "ax", @progbits
.globl RunCameraEyeScript
RunCameraEyeScript:
    addiu $sp, $sp, -0x38
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    ori $s2, $s2, 0x20
    ori $v0, $zero, 0x1
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $v1, %hi(camera_eye_scripts)
    lw $v1, %lo(camera_eye_scripts)($v1)
    andi $a1, $s5, 0xFF
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sb $v0, 0x0($s2)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x3
    bne $a2, $v0, .L800BCBC4
     addiu $v0, $zero, -0x1
    lui $v1, %hi(victory_eye_scripts)
    lw $v1, %lo(victory_eye_scripts)($v1)
    sll $v0, $a1, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x1
.L800BCBC4:
    bne $a2, $v0, .L800BCBE0
     addiu $v0, $zero, -0x2
    lui $v0, %hi(idle_eye_script)
    addiu $v0, $v0, %lo(idle_eye_script)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x2
.L800BCBE0:
    bne $a2, $v0, .L800BCC18
     sll $v0, $a1, 3
    lui $v0, %hi(openingMovement)
    lbu $v0, %lo(openingMovement)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(opening_eye_scripts)
    addiu $at, $at, %lo(opening_eye_scripts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sll $v0, $a1, 3
.L800BCC18:
    subu $v0, $v0, $a1
    sll $a0, $v0, 1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800BCC7C
     nop
    lui $at, %hi(D_80151C4C)
    addiu $at, $at, %lo(D_80151C4C)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151C4A)
    addiu $at, $at, %lo(D_80151C4A)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151C4D)
    addiu $at, $at, %lo(D_80151C4D)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
.L800BCC7C:
    lbu $v0, 0x0($s2)
    nop
    beq $v0, $zero, .L800BE468
     addu $s4, $a1, $zero
    addu $s3, $a0, $zero
    lui $v0, %hi(camera_eye_ends)
    addiu $v0, $v0, %lo(camera_eye_ends)
    addu $fp, $s3, $v0
    lui $s6, 0x1F80
    ori $s6, $s6, 0xC
    lui $s7, 0x1F80
    ori $s7, $s7, 0x14
.L800BCCAC:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0x1($s2)
    lbu $v0, 0x1($s2)
    nop
    addiu $v1, $v0, -0xD5
    sltiu $v0, $v1, 0x2B
    beq $v0, $zero, .L800BE454
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0674)
    addiu $at, $at, %lo(D_800A0674)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BCD20:
    lui $at, %hi(D_80151C4A)
    addiu $at, $at, %lo(D_80151C4A)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800BE458
     nop
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x1($s2)
    lbu $v1, 0x1($s2)
    ori $v0, $zero, 0xC0
    bne $v1, $v0, .L800BE458
     nop
    sh $zero, 0x8($fp)
    lui $at, %hi(D_80151C4A)
    addiu $at, $at, %lo(D_80151C4A)
    addu $at, $at, $s3
    sh $zero, 0x0($at)
    j .L800BE458
     nop
.L800BCD90:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a0, 0x0($at)
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    lui $v1, 0x1F80
    addu $a0, $a0, $v0
    lui $at, %hi(D_1F800000)
    sw $a1, %lo(D_1F800000)($at)
    lbu $v0, 0x0($a0)
    ori $v1, $v1, 0x4
    sw $v0, 0x0($v1)
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(script_switches)
    addiu $at, $at, %lo(script_switches)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    jal UpdateScriptGaugeHold
     nop
    j .L800BE458
     nop
.L800BCE30:
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     andi $a1, $s5, 0xFF
    sll $a0, $v0, 16
    sra $a0, $a0, 16
    addiu $a1, $zero, -0x1
    lui $at, %hi(D_1F800000)
    sw $a0, %lo(D_1F800000)($at)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    j .L800BE458
     nop
.L800BCE60:
    ori $a0, $zero, 0x10C
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    ori $a0, $zero, 0xFA
    ori $a1, $zero, 0xFA
    jal AddScreenColour
     ori $a2, $zero, 0xFA
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L800BE458
     nop
.L800BCE90:
    lui $v0, %hi(camera_eye)
    lhu $v0, %lo(camera_eye)($v0)
    nop
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lui $v0, %hi(D_801590FE)
    lhu $v0, %lo(D_801590FE)($v0)
    nop
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lui $v0, %hi(D_80159100)
    lhu $v0, %lo(D_80159100)($v0)
    nop
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    j .L800BE458
     nop
.L800BCEEC:
    lui $v1, %hi(fixedCameraNumber)
    lbu $v1, %lo(fixedCameraNumber)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(formationCameras)
    addiu $at, $at, %lo(formationCameras)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163A26)
    addiu $at, $at, %lo(D_80163A26)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s3
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163A28)
    addiu $at, $at, %lo(D_80163A28)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    j .L800BE458
     nop
.L800BCF78:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(fixedCameraNumber)
    sb $v0, %lo(fixedCameraNumber)($at)
    j .L800BE458
     nop
.L800BCFC4:
    lui $a0, %hi(MoveEyeTask)
    addiu $a0, $a0, %lo(MoveEyeTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $a0, %hi(fixedCameraNumber)
    lbu $a0, %lo(fixedCameraNumber)($a0)
    lui $a1, %hi(cameraTasks)
    addiu $a1, $a1, %lo(cameraTasks)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(formationCameras)
    addiu $at, $at, %lo(formationCameras)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $s0, $v1, $a1
    sh $a0, 0x6($s0)
    lui $at, %hi(D_80163A26)
    addiu $at, $at, %lo(D_80163A26)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x8($s0)
    lui $at, %hi(D_80163A28)
    addiu $at, $at, %lo(D_80163A28)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($s0)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    j .L800BE184
     sh $v0, 0x4($s0)
.L800BD084:
    lui $at, %hi(D_80151C4D)
    addiu $at, $at, %lo(D_80151C4D)
    addu $at, $at, $s3
    sb $zero, 0x0($at)
    j .L800BE458
     nop
.L800BD09C:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80151C4D)
    addiu $at, $at, %lo(D_80151C4D)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    j .L800BE458
     nop
.L800BD0B8:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800BE458
     ori $v0, $zero, 0x3
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    j .L800BE458
     nop
.L800BD10C:
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    j .L800BE458
     nop
.L800BD168:
    lui $a0, %hi(CircleCameraEyeTask)
    addiu $a0, $a0, %lo(CircleCameraEyeTask)
    jal StartCameraTask
     nop
    addu $a1, $s4, $zero
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $s1, $v0, $zero
    sll $s0, $s1, 2
    addu $s0, $s0, $s1
    sll $s0, $s0, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82EC)
    addiu $at, $at, %lo(D_800F82EC)
    addu $at, $at, $s0
    sb $s5, 0x0($at)
    j .L800BE458
     nop
.L800BD248:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80151C4A)
    addiu $at, $at, %lo(D_80151C4A)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    j .L800BE458
     nop
.L800BD29C:
    lui $at, %hi(D_80151C4A)
    addiu $at, $at, %lo(D_80151C4A)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BE458
     ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    sh $v0, 0xA($fp)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    j .L800BE450
     addu $v0, $v0, $v1
.L800BD2D8:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80151C4C)
    addiu $at, $at, %lo(D_80151C4C)
    addu $at, $at, $s3
    sb $v0, 0x0($at)
    j .L800BE458
     nop
.L800BD2F4:
    lui $at, %hi(D_80151C4C)
    addiu $at, $at, %lo(D_80151C4C)
    addu $at, $at, $s3
    sb $zero, 0x0($at)
    j .L800BE458
     nop
.L800BD30C:
    ori $v0, $zero, 0xF
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    j .L800BE458
     nop
.L800BD320:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    lw $a0, 0x4($s2)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    addu $a1, $s4, $zero
    jal ReadCameraEyeWord
     sw $v0, 0x0($s6)
    lui $v1, 0x1F80
    ori $v1, $v1, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x0($v1)
    lhu $a2, 0x0($v1)
    lui $v1, %hi(cameraSubject)
    lbu $v1, %lo(cameraSubject)($v1)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    addiu $a2, $a2, 0x800
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    sll $v1, $a1, 1
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    subu $a2, $a2, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    sh $a2, 0xA($s2)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    mflo $v1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    mult $a1, $v0
    lhu $a0, 0xA($s2)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sra $v1, $v1, 12
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s2)
    lhu $v1, 0x8($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    mflo $a1
    bgez $a1, .L800BD4A4
     sll $v0, $v0, 2
    addiu $a1, $a1, 0xFFF
.L800BD4A4:
    sra $v1, $a1, 12
    lw $a0, 0x0($s6)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sllv $v1, $v1, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lhu $a0, 0xA($s2)
    nop
    sll $a0, $a0, 16
    jal rcos
     sra $a0, $a0, 16
    lhu $v1, 0x8($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    j .L800BD6EC
     mult $v0, $v1
.L800BD508:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    lw $a0, 0x4($s2)
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    addu $a1, $s4, $zero
    jal ReadCameraEyeWord
     sw $v0, 0x0($s6)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x8
    sll $v0, $v0, 16
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sra $v0, $v0, 16
    sw $v0, 0x0($a1)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $v0, 0x0($a1)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    addiu $v0, $v0, 0x800
    subu $v0, $v0, $a0
    sh $v0, 0xA($s2)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    mflo $v1
    lui $at, %hi(D_80151CE6)
    addiu $at, $at, %lo(D_80151CE6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    lhu $a0, 0xA($s2)
    sra $v1, $v1, 12
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x8($s2)
    lhu $v1, 0x8($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    mflo $a1
    bgez $a1, .L800BD68C
     sll $v0, $v0, 2
    addiu $a1, $a1, 0xFFF
.L800BD68C:
    sra $v1, $a1, 12
    lw $a0, 0x0($s6)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sllv $v1, $v1, $a0
    subu $v0, $v0, $v1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lhu $a0, 0xA($s2)
    nop
    sll $a0, $a0, 16
    jal rcos
     sra $a0, $a0, 16
    lhu $v1, 0x8($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v0, $v1
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
.L800BD6EC:
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    mflo $a1
    bgez $a1, .L800BD718
     sll $v0, $v0, 2
    addiu $a1, $a1, 0xFFF
.L800BD718:
    sra $v1, $a1, 12
    lw $a0, 0x0($s6)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    sllv $v1, $v1, $a0
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    subu $v1, $v1, $v0
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s3
    sh $v1, 0x0($at)
    j .L800BE458
     nop
.L800BD784:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    nop
    sll $v1, $a1, 1
    sw $a1, 0x0($s6)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    addu $v1, $v1, $a1
    addiu $v0, $a2, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s2)
    lw $a0, 0x4($s2)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s4, $zero
    jal ReadCameraEyeWord
     sw $v0, 0x0($s7)
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    andi $a2, $s5, 0xFF
    addu $a3, $zero, $zero
    sll $v0, $v0, 16
    lh $a0, 0x0($s6)
.L800BD87C:
    lh $a1, 0x0($s7)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    jal PutEyeAtActor
     nop
    j .L800BE458
     sb $zero, 0x0($s2)
.L800BD89C:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    lui $a1, %hi(cameraSubject)
    lbu $a1, %lo(cameraSubject)($a1)
    addiu $v0, $a2, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s2)
    lw $a0, 0x4($s2)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s4, $zero
    jal ReadCameraEyeWord
     sw $v0, 0x0($s7)
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    andi $a2, $s5, 0xFF
    ori $a3, $zero, 0x1
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    j .L800BD87C
     sll $v0, $v0, 16
.L800BD964:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    addiu $v0, $a2, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s2)
    lw $a0, 0x4($s2)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s4, $zero
    jal ReadCameraEyeWord
     sw $v0, 0x0($s7)
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s2)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    andi $a2, $s5, 0xFF
    addu $a3, $zero, $zero
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    j .L800BD87C
     sll $v0, $v0, 16
.L800BDA2C:
    lui $a0, %hi(FollowActorWithEyeTask)
    addiu $a0, $a0, %lo(FollowActorWithEyeTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s2)
    sll $v0, $v0, 16
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a1, 0x0($at)
    sra $v0, $v0, 16
    addiu $v1, $a1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v1, 0x0($at)
    sll $v1, $v0, 2
    lw $a0, 0x4($s2)
    addu $v1, $v1, $v0
    addu $a1, $a1, $a0
    lbu $a0, 0x0($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    lhu $v1, 0x8($s2)
    lui $at, %hi(D_1F80000C)
    sw $a0, %lo(D_1F80000C)($at)
    j .L800BDD54
     addiu $v0, $a2, 0x1
.L800BDAB8:
    lui $a0, %hi(FollowActorWithEyeTask)
    addiu $a0, $a0, %lo(FollowActorWithEyeTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(cameraSubject)
    lbu $v0, %lo(cameraSubject)($v0)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    lhu $v1, 0x8($s2)
    addiu $v0, $a2, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x4($s2)
    sll $v0, $v0, 2
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a0, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    sll $a1, $a1, 3
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lhu $a0, 0x8($s2)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sll $v0, $v0, 16
    lhu $v1, 0x8($s2)
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    lui $at, %hi(D_800F82E4)
    addiu $at, $at, %lo(D_800F82E4)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lhu $a0, 0x8($s2)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a1, 0x0($at)
    lhu $v1, 0x8($s2)
    addiu $v0, $a1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 2
    lw $a0, 0x4($s2)
    addu $v0, $v0, $v1
    addu $a1, $a1, $a0
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x8($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    andi $v0, $s5, 0xFF
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v0, 0x8($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(D_800F82EC)
    addiu $at, $at, %lo(D_800F82EC)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    j .L800BE458
     nop
.L800BDCF4:
    lui $a0, %hi(FollowActorWithEyeTask)
    addiu $a0, $a0, %lo(FollowActorWithEyeTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a2, 0x0($at)
    lhu $v1, 0x8($s2)
    addiu $v0, $a2, 0x1
.L800BDD54:
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x4($s2)
    sll $v0, $v0, 2
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a0, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    sll $a1, $a1, 3
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lhu $a0, 0x8($s2)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sll $v0, $v0, 16
    lhu $v1, 0x8($s2)
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    lui $at, %hi(D_800F82E4)
    addiu $at, $at, %lo(D_800F82E4)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    lhu $a0, 0x8($s2)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a1, 0x0($at)
    lhu $v1, 0x8($s2)
    addiu $v0, $a1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 2
    lw $a0, 0x4($s2)
    addu $v0, $v0, $v1
    addu $a1, $a1, $a0
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x8($s2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    andi $v0, $s5, 0xFF
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lhu $v1, 0x8($s2)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82EC)
    addiu $at, $at, %lo(D_800F82EC)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800BE458
     nop
.L800BDF2C:
    lui $a0, %hi(MoveEyeTask)
    addiu $a0, $a0, %lo(MoveEyeTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    addu $s0, $v1, $v0
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sh $v0, 0x6($s0)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sh $v0, 0x8($s0)
    lw $a0, 0x4($s2)
    jal ReadCameraEyeWord
     addu $a1, $s4, $zero
    sh $v0, 0xA($s0)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    j .L800BE184
     sh $v0, 0x4($s0)
.L800BDFC4:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $a0, 0x0($at)
    addu $v1, $v1, $v0
    lbu $a2, 0x0($v1)
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $a0, $a0, $v0
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    lui $at, %hi(D_1F800014)
    sw $a2, %lo(D_1F800014)($at)
    lbu $v0, 0x0($a0)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    sll $v1, $v1, 2
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t1, $v0, 2
    addu $t0, $v1, $t1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a3, $v0, 2
    lui $at, %hi(D_8015160A)
    addiu $at, $at, %lo(D_8015160A)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a3
    lh $a0, 0x0($at)
    lui $at, %hi(D_8015160E)
    addiu $at, $at, %lo(D_8015160E)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a3
    lh $a1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
    bne $a2, $zero, .L800BE0FC
     nop
    lui $at, %hi(D_8015160C)
    addiu $at, $at, %lo(D_8015160C)
    addu $at, $at, $t1
    lh $v0, 0x0($at)
    j .L800BE124
     nop
.L800BE0FC:
    lui $at, %hi(D_8015160C)
    addiu $at, $at, %lo(D_8015160C)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
.L800BE124:
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $a0, %hi(MoveEyeTask)
    addiu $a0, $a0, %lo(MoveEyeTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    lui $a0, %hi(D_1F800000)
    lhu $a0, %lo(D_1F800000)($a0)
    lui $a1, %hi(D_1F800004)
    lhu $a1, %lo(D_1F800004)($a1)
    lui $a2, %hi(D_1F800008)
    lhu $a2, %lo(D_1F800008)($a2)
    lui $a3, %hi(D_1F80000C)
    lhu $a3, %lo(D_1F80000C)($a3)
    addu $s0, $v1, $v0
    sh $a0, 0x6($s0)
    sh $a1, 0x8($s0)
    sh $a2, 0xA($s0)
    sh $a3, 0x4($s0)
.L800BE184:
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($s0)
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s0)
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    andi $v0, $s5, 0xFF
    sh $v0, 0x12($s0)
    j .L800BE458
     sh $v1, 0x10($s0)
.L800BE1D4:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    lui $v1, 0x1F80
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $a3, 0x0($at)
    ori $v1, $v1, 0x1C
    sw $a3, 0x0($v1)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $t0, 0x0($at)
    addu $a1, $s4, $zero
    addiu $v0, $t0, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lh $a0, 0x0($v1)
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lw $v1, 0x4($s2)
    lw $a2, 0x4($s2)
    addu $t0, $t0, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a3, 0x0($t0)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    lbu $v0, 0x0($v0)
    j .L800BE420
     ori $a3, $zero, 0x1
.L800BE29C:
    addu $a1, $s4, $zero
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $t0, 0x0($at)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    lui $a3, %hi(cameraSubject)
    lbu $a3, %lo(cameraSubject)($a3)
    addiu $v0, $t0, 0x1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lw $v1, 0x4($s2)
    lw $a2, 0x4($s2)
    addu $t0, $t0, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a3, 0x0($t0)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    lbu $v0, 0x0($v0)
    j .L800BE420
     ori $a3, $zero, 0x1
.L800BE31C:
    addu $a1, $s4, $zero
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $t0, 0x0($at)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    lui $a3, %hi(actingActor)
    lbu $a3, %lo(actingActor)($a3)
    addiu $v0, $t0, 0x1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    j .L800BE3F8
     sll $v0, $v0, 2
.L800BE374:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v1, 0x0($at)
    lui $a0, 0x1F80
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lw $v0, 0x4($s2)
    ori $a0, $a0, 0x10
    addu $v1, $v1, $v0
    lbu $a3, 0x0($v1)
    addu $a1, $s4, $zero
    sll $v1, $a3, 1
    sw $a3, 0x0($a0)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $t0, 0x0($at)
    addu $v1, $v1, $a3
    addiu $v0, $t0, 0x1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lh $a0, 0x0($a0)
.L800BE3F8:
    lw $v1, 0x4($s2)
    lw $a2, 0x4($s2)
    addu $t0, $t0, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a3, 0x0($t0)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a3
    lbu $v0, 0x0($v0)
    addu $a3, $zero, $zero
.L800BE420:
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    jal StartEyeMoveToActor
     nop
    j .L800BE458
     nop
.L800BE438:
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
.L800BE450:
    sh $v0, 0x8($fp)
.L800BE454:
    sb $zero, 0x0($s2)
.L800BE458:
    lbu $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L800BCCAC
     nop
.L800BE468:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @table battle 800A0674 D_800A0674
.section .rodata.D_800A0674, "a", @progbits
.globl D_800A0674
D_800A0674:
    .word .L800BCE30
    .word .L800BCE60
    .word .L800BCD90
    .word .L800BE1D4
    .word .L800BCE90
    .word .L800BD084
    .word .L800BD09C
    .word .L800BD2D8
    .word .L800BCF78
    .word .L800BD0B8
    .word .L800BD30C
    .word .L800BDFC4
    .word .L800BCEEC
    .word .L800BCFC4
    .word .L800BE374
    .word .L800BE31C
    .word .L800BE29C
    .word .L800BDF2C
    .word .L800BDCF4
    .word .L800BE454
    .word .L800BDAB8
    .word .L800BE454
    .word .L800BDA2C
    .word .L800BE454
    .word .L800BE454
    .word .L800BE454
    .word .L800BD784
    .word .L800BD964
    .word .L800BD2F4
    .word .L800BD508
    .word .L800BD320
    .word .L800BD29C
    .word .L800BD248
    .word .L800BE454
    .word .L800BD89C
    .word .L800BD168
    .word .L800BD10C
    .word .L800BE454
    .word .L800BE454
    .word .L800BE454
    .word .L800BE454
    .word .L800BCD20
    .word .L800BE438

# @routine battle 800BE49C CircleCameraEyeTask
# WHAT IT DOES: Camera task: takes the eye round the target on a circle.
# HOW: Angle, radius and height change by a fixed step for each picture.
# Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
.section .text.CircleCameraEyeTask, "ax", @progbits
.globl CircleCameraEyeTask
CircleCameraEyeTask:
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $s1, $v0, 3
    ori $v1, $zero, 0x1
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    lui $at, %hi(D_800F82EC)
    addiu $at, $at, %lo(D_800F82EC)
    addu $at, $at, $s1
    lbu $s2, 0x0($at)
    bne $v0, $v1, .L800BE504
     sll $s0, $s2, 3
    addiu $v0, $zero, -0x1
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
.L800BE504:
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    sll $a0, $v0, 16
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    jal rsin
     sra $a0, $a0, 16
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    subu $s0, $s0, $s2
    sll $s0, $s0, 1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 9
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $s1
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $s1
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    mflo $v0
    sra $v0, $v0, 9
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $s1
    lhu $v1, 0x0($at)
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    addiu $v1, $v1, -0x1
    addu $v0, $v0, $a0
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $s1
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BE69C StartEyeMoveToActor
# WHAT IT DOES: Starts a movement of the eye to a place beside a unit.
# HOW: Reads the distances and the frames from the script; FindEyePlaceAtActor adds the place of the unit's part.
# Entry: the unit, which of the three scripts, the script, whether the unit is the one aimed at; WORK_F holds the
#      part. Exit: nothing.
.section .text.StartEyeMoveToActor, "ax", @progbits
.globl StartEyeMoveToActor
StartEyeMoveToActor:
    addiu $sp, $sp, -0x38
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    addu $a0, $s2, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sw $s1, 0x14($sp)
    andi $s1, $s4, 0xFF
    addu $a1, $s1, $zero
    sw $fp, 0x30($sp)
    addu $fp, $a3, $zero
    sw $ra, 0x34($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    jal ReadCameraEyeWord
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraEyeWord
     addu $a1, $s1, $zero
    lui $s7, 0x1F80
    ori $s7, $s7, 0x4
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal ReadCameraEyeWord
     sw $v0, 0x0($s7)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x8
    lui $s6, 0x1F80
    ori $s6, $s6, 0xC
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $s0, $s1, 3
    subu $s0, $s0, $s1
    sll $s0, $s0, 1
    sll $s3, $s3, 16
    sra $a0, $s3, 16
    addu $a2, $s1, $zero
    sw $v0, 0x0($s5)
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s0
    lhu $v1, 0x0($at)
    lui $a1, %hi(D_1F800014)
    lh $a1, %lo(D_1F800014)($a1)
    addiu $v0, $v1, 0x1
    addu $v1, $v1, $s2
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lbu $v0, 0x0($v1)
    andi $a3, $fp, 0xFF
    jal FindEyePlaceAtActor
     sw $v0, 0x0($s6)
    lui $a0, %hi(MoveEyeTask)
    addiu $a0, $a0, %lo(MoveEyeTask)
    jal StartCameraTask
     andi $s4, $s4, 0xFF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    lui $a0, %hi(D_1F800000)
    lhu $a0, %lo(D_1F800000)($a0)
    addu $v1, $v1, $v0
    sh $a0, 0x6($v1)
    lhu $v0, 0x0($s7)
    nop
    sh $v0, 0x8($v1)
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0xA($v1)
    lhu $v0, 0x0($s6)
    nop
    sh $v0, 0x4($v1)
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($v1)
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($v1)
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    sh $s4, 0x12($v1)
    sh $v0, 0x10($v1)
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine battle 800BE86C StartTargetMoveToActor
# WHAT IT DOES: Starts a movement of the camera's target to a place beside a unit.
# HOW: As for the eye; FindTargetPlaceAtActor adds the place of the unit's part. The height is 0 while target_at_ground is set.
# Entry: the unit, which of the three scripts, the script; WORK_F holds the part. Exit: nothing.
.section .text.StartTargetMoveToActor, "ax", @progbits
.globl StartTargetMoveToActor
StartTargetMoveToActor:
    addiu $sp, $sp, -0x30
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    addu $a0, $s1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sw $s0, 0x10($sp)
    andi $s0, $s4, 0xFF
    addu $a1, $s0, $zero
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    jal ReadCameraTargetWord
     sw $s3, 0x1C($sp)
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $s3, %hi(D_1F800000)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal ReadCameraTargetWord
     sw $v0, %lo(D_1F800000)($s3)
    lui $s5, 0x1F80
    ori $s5, $s5, 0x4
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal ReadCameraTargetWord
     sw $v0, 0x0($s5)
    sll $v0, $v0, 16
    sll $v1, $s0, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 1
    sra $v0, $v0, 16
    lui $a1, %hi(D_1F800014)
    lh $a1, %lo(D_1F800014)($a1)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    sll $s2, $s2, 16
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    addiu $v0, $a0, 0x1
    addu $a0, $a0, $s1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    jal FindTargetPlaceAtActor
     sra $a0, $s2, 16
    lui $a0, %hi(MoveTargetTask)
    addiu $a0, $a0, %lo(MoveTargetTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    lhu $a0, %lo(D_1F800000)($s3)
    lui $a1, %hi(target_at_ground)
    lbu $a1, %lo(target_at_ground)($a1)
    addu $a2, $v1, $v0
    beq $a1, $zero, .L800BE990
     sh $a0, 0x6($a2)
    j .L800BE99C
     sh $zero, 0x8($a2)
.L800BE990:
    lhu $v0, 0x0($s5)
    nop
    sh $v0, 0x8($a2)
.L800BE99C:
    lui $v1, %hi(D_1F80000C)
    lhu $v1, %lo(D_1F80000C)($v1)
    lui $v0, %hi(D_1F800008)
    lhu $v0, %lo(D_1F800008)($v0)
    sh $v1, 0x4($a2)
    andi $v1, $s4, 0xFF
    sh $v0, 0xA($a2)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0xC($a2)
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0xE($a2)
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    andi $v0, $s4, 0xFF
    sh $v0, 0x12($a2)
    sh $v1, 0x10($a2)
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800BEA38 RunCameraTargetScript
# WHAT IT DOES: Runs the script that moves the camera's target until it waits or ends.
# HOW: As the script of the eye, with commands of its own numbers.
# Entry: which of the three scripts, the action, which is not used, the camera number. Exit: nothing.
.section .text.RunCameraTargetScript, "ax", @progbits
.globl RunCameraTargetScript
RunCameraTargetScript:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x20
    ori $v0, $zero, 0x1
    sll $a2, $a2, 16
    sra $a2, $a2, 16
    lui $v1, %hi(camera_target_scripts)
    lw $v1, %lo(camera_target_scripts)($v1)
    andi $a1, $s4, 0xFF
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sb $v0, 0x0($s1)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    addu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x3
    bne $a2, $v0, .L800BEAD8
     addiu $v0, $zero, -0x1
    lui $v1, %hi(victory_target_scripts)
    lw $v1, %lo(victory_target_scripts)($v1)
    sll $v0, $a1, 2
    addu $v0, $v0, $v1
    lw $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x1
.L800BEAD8:
    bne $a2, $v0, .L800BEAF4
     addiu $v0, $zero, -0x2
    lui $v0, %hi(idle_target_script)
    addiu $v0, $v0, %lo(idle_target_script)
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    addiu $v0, $zero, -0x2
.L800BEAF4:
    bne $a2, $v0, .L800BEB2C
     sll $v0, $a1, 3
    lui $v0, %hi(openingMovement)
    lbu $v0, %lo(openingMovement)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(opening_target_scripts)
    addiu $at, $at, %lo(opening_target_scripts)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lui $at, %hi(D_1F800024)
    sw $v0, %lo(D_1F800024)($at)
    sll $v0, $a1, 3
.L800BEB2C:
    subu $v0, $v0, $a1
    sll $a0, $v0, 1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $a0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $v1, $v0, .L800BEB88
     nop
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151CAA)
    addiu $at, $at, %lo(D_80151CAA)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80151CAC)
    addiu $at, $at, %lo(D_80151CAC)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(target_at_ground)
    sb $zero, %lo(target_at_ground)($at)
.L800BEB88:
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L800BFA6C
     addu $s3, $a1, $zero
    addu $s2, $a0, $zero
    lui $v0, %hi(camera_target_ends)
    addiu $v0, $v0, %lo(camera_target_ends)
    addu $s6, $s2, $v0
    lui $s5, 0x1F80
    ori $s5, $s5, 0x14
.L800BEBB0:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    sb $v0, 0x1($s1)
    lbu $v0, 0x1($s1)
    nop
    addiu $v1, $v0, -0xD8
    sltiu $v0, $v1, 0x28
    beq $v0, $zero, .L800BFA58
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0724)
    addiu $at, $at, %lo(D_800A0724)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BEC24:
    lui $at, %hi(D_80151CAA)
    addiu $at, $at, %lo(D_80151CAA)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800BFA5C
     nop
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    sb $v0, 0x1($s1)
    lbu $v1, 0x1($s1)
    ori $v0, $zero, 0xC0
    bne $v1, $v0, .L800BFA5C
     nop
    sh $zero, 0x8($s6)
    lui $at, %hi(D_80151CAA)
    addiu $at, $at, %lo(D_80151CAA)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    j .L800BFA5C
     nop
.L800BEC94:
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BECF0:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(D_80151CAA)
    addiu $at, $at, %lo(D_80151CAA)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BED44:
    lui $at, %hi(D_80151CAA)
    addiu $at, $at, %lo(D_80151CAA)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BFA5C
     ori $v1, $zero, 0xFFFF
    addu $v0, $v0, $v1
    sh $v0, 0xA($s6)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    j .L800BFA54
     addu $v0, $v0, $v1
.L800BED80:
    lui $at, %hi(D_80151CAC)
    addiu $at, $at, %lo(D_80151CAC)
    addu $at, $at, $s2
    sb $zero, 0x0($at)
    j .L800BFA5C
     nop
.L800BED98:
    ori $v0, $zero, 0x1
    lui $at, %hi(D_80151CAC)
    addiu $at, $at, %lo(D_80151CAC)
    addu $at, $at, $s2
    sb $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BEDB4:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    lui $s0, 0x1F80
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    ori $s0, $s0, 0xC
    sll $v1, $a1, 1
    sw $a1, 0x0($s0)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    addu $v1, $v1, $a1
    addiu $v0, $a2, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s1)
    lw $a0, 0x4($s1)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s3, $zero
    jal ReadCameraTargetWord
     sw $v0, 0x0($s5)
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    andi $a2, $s4, 0xFF
    sll $v0, $v0, 16
    lh $a0, 0x0($s0)
.L800BEEA8:
    lh $a1, 0x0($s5)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    jal PutTargetAtActor
     nop
    j .L800BFA5C
     sb $zero, 0x0($s1)
.L800BEEC8:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    lui $a1, %hi(cameraSubject)
    lbu $a1, %lo(cameraSubject)($a1)
    addiu $v0, $a2, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s1)
    lw $a0, 0x4($s1)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s3, $zero
    jal ReadCameraTargetWord
     sw $v0, 0x0($s5)
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    andi $a2, $s4, 0xFF
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    j .L800BEEA8
     sll $v0, $v0, 16
.L800BEF8C:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L800BFA5C
     ori $v0, $zero, 0x3
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    j .L800BFA5C
     nop
.L800BEFE0:
    ori $v0, $zero, 0xF
    lui $at, %hi(cameraSubject)
    sb $v0, %lo(cameraSubject)($at)
    j .L800BFA5C
     nop
.L800BEFF4:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    addiu $v0, $a2, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lw $v1, 0x4($s1)
    lw $a0, 0x4($s1)
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    addu $a1, $s3, $zero
    jal ReadCameraTargetWord
     sw $v0, 0x0($s5)
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sll $v0, $v0, 16
    lw $a0, 0x4($s1)
    sra $v0, $v0, 16
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    andi $a2, $s4, 0xFF
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    j .L800BEEA8
     sll $v0, $v0, 16
.L800BF0B8:
    lui $a0, %hi(FollowActorWithTargetTask)
    addiu $a0, $a0, %lo(FollowActorWithTargetTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s1)
    sll $v0, $v0, 16
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a1, 0x0($at)
    sra $v0, $v0, 16
    addiu $v1, $a1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    sll $v1, $v0, 2
    lw $a0, 0x4($s1)
    addu $v1, $v1, $v0
    addu $a1, $a1, $a0
    lbu $a0, 0x0($a1)
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v1
    sh $a0, 0x0($at)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    lhu $v1, 0x8($s1)
    lui $at, %hi(D_1F80000C)
    sw $a0, %lo(D_1F80000C)($at)
    j .L800BF1E0
     addiu $v0, $a2, 0x1
.L800BF144:
    lui $a0, %hi(FollowActorWithTargetTask)
    addiu $a0, $a0, %lo(FollowActorWithTargetTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(cameraSubject)
    lbu $v0, %lo(cameraSubject)($v0)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    j .L800BF1B8
     sll $v1, $v1, 3
.L800BF180:
    lui $a0, %hi(FollowActorWithTargetTask)
    addiu $a0, $a0, %lo(FollowActorWithTargetTask)
    jal StartCameraTask
     nop
    sh $v0, 0x8($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    sll $v1, $v1, 3
.L800BF1B8:
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a2, 0x0($at)
    lhu $v1, 0x8($s1)
    addiu $v0, $a2, 0x1
.L800BF1E0:
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    lw $v1, 0x4($s1)
    sll $v0, $v0, 2
    addu $a2, $a2, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a0, 0x0($a2)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    sll $a1, $a1, 3
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    lhu $a0, 0x8($s1)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sll $v0, $v0, 16
    lhu $v1, 0x8($s1)
    sra $v0, $v0, 16
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $a0, $a0, 3
    lui $at, %hi(D_800F82E4)
    addiu $at, $at, %lo(D_800F82E4)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    lhu $a0, 0x8($s1)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a1, 0x0($at)
    lhu $v1, 0x8($s1)
    addiu $v0, $a1, 0x1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 2
    lw $a0, 0x4($s1)
    addu $v0, $v0, $v1
    addu $a1, $a1, $a0
    lbu $v1, 0x0($a1)
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lhu $v0, 0x8($s1)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    andi $v0, $s4, 0xFF
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BF38C:
    lui $v0, %hi(camera_target)
    lhu $v0, %lo(camera_target)($v0)
    nop
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $v0, %hi(D_801035E6)
    lhu $v0, %lo(D_801035E6)($v0)
    nop
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $v0, %hi(D_801035E8)
    lhu $v0, %lo(D_801035E8)($v0)
    nop
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BF3E8:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    nop
    lui $at, %hi(fixedCameraNumber)
    sb $v0, %lo(fixedCameraNumber)($at)
    j .L800BFA5C
     nop
.L800BF434:
    lui $v1, %hi(fixedCameraNumber)
    lbu $v1, %lo(fixedCameraNumber)($v1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80163A2A)
    addiu $at, $at, %lo(D_80163A2A)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163A2C)
    addiu $at, $at, %lo(D_80163A2C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    lui $at, %hi(D_80163A2E)
    addiu $at, $at, %lo(D_80163A2E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    j .L800BFA5C
     nop
.L800BF4C0:
    lui $a0, %hi(MoveTargetTask)
    addiu $a0, $a0, %lo(MoveTargetTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $a0, %hi(fixedCameraNumber)
    lbu $a0, %lo(fixedCameraNumber)($a0)
    lui $a1, %hi(cameraTasks)
    addiu $a1, $a1, %lo(cameraTasks)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80163A2A)
    addiu $at, $at, %lo(D_80163A2A)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $s0, $v1, $a1
    sh $a0, 0x6($s0)
    lui $at, %hi(D_80163A2C)
    addiu $at, $at, %lo(D_80163A2C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    sh $v1, 0x8($s0)
    lui $at, %hi(D_80163A2E)
    addiu $at, $at, %lo(D_80163A2E)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xA($s0)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    j .L800BF7D8
     sh $v0, 0x4($s0)
.L800BF580:
    lui $a0, %hi(MoveTargetTask)
    addiu $a0, $a0, %lo(MoveTargetTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    addu $s0, $v1, $v0
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sh $v0, 0x6($s0)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sh $v0, 0x8($s0)
    lw $a0, 0x4($s1)
    jal ReadCameraTargetWord
     addu $a1, $s3, $zero
    sh $v0, 0xA($s0)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $v1, $v1, $v0
    lbu $v0, 0x0($v1)
    j .L800BF7D8
     sh $v0, 0x4($s0)
.L800BF618:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a0, 0x0($at)
    addu $v1, $v1, $v0
    lbu $a2, 0x0($v1)
    addiu $v0, $a0, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    nop
    addu $a0, $a0, $v0
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    lui $at, %hi(D_1F800014)
    sw $a2, %lo(D_1F800014)($at)
    lbu $v0, 0x0($a0)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    sll $v1, $v1, 2
    lui $at, %hi(D_1F80000C)
    sw $v0, %lo(D_1F80000C)($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $t1, $v0, 2
    addu $t0, $v1, $t1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $a3, $v0, 2
    lui $at, %hi(D_80151610)
    addiu $at, $at, %lo(D_80151610)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151E48)
    addiu $at, $at, %lo(D_80151E48)
    addu $at, $at, $a3
    lh $a0, 0x0($at)
    lui $at, %hi(D_80151614)
    addiu $at, $at, %lo(D_80151614)
    addu $at, $at, $t0
    lh $v1, 0x0($at)
    lui $at, %hi(D_80151E4C)
    addiu $at, $at, %lo(D_80151E4C)
    addu $at, $at, $a3
    lh $a1, 0x0($at)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
    bne $a2, $zero, .L800BF750
     nop
    lui $at, %hi(D_80151612)
    addiu $at, $at, %lo(D_80151612)
    addu $at, $at, $t1
    lh $v0, 0x0($at)
    j .L800BF778
     nop
.L800BF750:
    lui $at, %hi(D_80151612)
    addiu $at, $at, %lo(D_80151612)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151E4A)
    addiu $at, $at, %lo(D_80151E4A)
    addu $at, $at, $a3
    lh $v1, 0x0($at)
    nop
    addu $v0, $v0, $v1
.L800BF778:
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $a0, %hi(MoveTargetTask)
    addiu $a0, $a0, %lo(MoveTargetTask)
    jal StartCameraTask
     nop
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $v0, %hi(cameraTasks)
    addiu $v0, $v0, %lo(cameraTasks)
    lui $a0, %hi(D_1F800000)
    lhu $a0, %lo(D_1F800000)($a0)
    lui $a1, %hi(D_1F800004)
    lhu $a1, %lo(D_1F800004)($a1)
    lui $a2, %hi(D_1F800008)
    lhu $a2, %lo(D_1F800008)($a2)
    lui $a3, %hi(D_1F80000C)
    lhu $a3, %lo(D_1F80000C)($a3)
    addu $s0, $v1, $v0
    sh $a0, 0x6($s0)
    sh $a1, 0x8($s0)
    sh $a2, 0xA($s0)
    sh $a3, 0x4($s0)
.L800BF7D8:
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xC($s0)
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    sh $v0, 0xE($s0)
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    andi $v0, $s4, 0xFF
    sh $v0, 0x12($s0)
    j .L800BFA5C
     sh $v1, 0x10($s0)
.L800BF828:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $a0, 0x4($s1)
    ori $v0, $zero, 0x1
    lui $at, %hi(target_at_ground)
    sb $v0, %lo(target_at_ground)($at)
    addu $v1, $v1, $a0
    lbu $v0, 0x0($v1)
    lui $v1, 0x1F80
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    ori $v1, $v1, 0x1C
    sw $a1, 0x0($v1)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a3, 0x0($at)
    nop
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lh $a0, 0x0($v1)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    j .L800BF9FC
     sll $v0, $v0, 2
.L800BF8D0:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a3, 0x0($at)
    lui $a0, %hi(cameraSubject)
    lbu $a0, %lo(cameraSubject)($a0)
    lui $a1, %hi(cameraSubject)
    lbu $a1, %lo(cameraSubject)($a1)
    addiu $v0, $a3, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    j .L800BF9FC
     sll $v0, $v0, 2
.L800BF924:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a3, 0x0($at)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    lui $a1, %hi(actingActor)
    lbu $a1, %lo(actingActor)($a1)
    addiu $v0, $a3, 0x1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    j .L800BF9FC
     sll $v0, $v0, 2
.L800BF978:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    nop
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lw $v0, 0x4($s1)
    lui $a0, 0x1F80
    addu $v1, $v1, $v0
    lbu $a1, 0x0($v1)
    ori $a0, $a0, 0x10
    sll $v1, $a1, 1
    sw $a1, 0x0($a0)
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $a3, 0x0($at)
    addu $v1, $v1, $a1
    addiu $v0, $a3, 0x1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lh $a0, 0x0($a0)
.L800BF9FC:
    lw $v1, 0x4($s1)
    lw $a2, 0x4($s1)
    addu $a3, $a3, $v1
    lui $v1, %hi(actor_part_numbers)
    addiu $v1, $v1, %lo(actor_part_numbers)
    lbu $a1, 0x0($a3)
    addu $v0, $v0, $v1
    addu $v0, $v0, $a1
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(D_1F800014)
    sw $v0, %lo(D_1F800014)($at)
    jal StartTargetMoveToActor
     addu $a1, $s3, $zero
    j .L800BFA5C
     nop
.L800BFA3C:
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
.L800BFA54:
    sh $v0, 0x8($s6)
.L800BFA58:
    sb $zero, 0x0($s1)
.L800BFA5C:
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L800BEBB0
     nop
.L800BFA6C:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @table battle 800A0724 D_800A0724
.section .rodata.D_800A0724, "a", @progbits
.globl D_800A0724
D_800A0724:
    .word .L800BF828
    .word .L800BF38C
    .word .L800BFA58
    .word .L800BED80
    .word .L800BED98
    .word .L800BF3E8
    .word .L800BEF8C
    .word .L800BEFE0
    .word .L800BF618
    .word .L800BF434
    .word .L800BF4C0
    .word .L800BF978
    .word .L800BF924
    .word .L800BF8D0
    .word .L800BF580
    .word .L800BFA58
    .word .L800BF180
    .word .L800BFA58
    .word .L800BF144
    .word .L800BFA58
    .word .L800BF0B8
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BEDB4
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BED44
    .word .L800BECF0
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BEEC8
    .word .L800BEFF4
    .word .L800BEC94
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BFA58
    .word .L800BEC24
    .word .L800BFA3C

# @routine battle 800BFA98 ReadCameraEyeWord
# WHAT IT DOES: Reads a number of two bytes from the script of the camera's eye.
# HOW: The low byte comes first; the script moves on by two.
# Entry: the script, which of the three. Exit: the number.
.section .text.ReadCameraEyeWord, "ax", @progbits
.globl ReadCameraEyeWord
ReadCameraEyeWord:
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 1
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addiu $a2, $v1, 0x1
    addu $a1, $v1, $a0
    addiu $v1, $v1, 0x2
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    andi $a2, $a2, 0xFFFF
    lbu $a1, 0x0($a1)
    addu $a0, $a0, $a2
    lui $at, %hi(D_80151C48)
    addiu $at, $at, %lo(D_80151C48)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    addu $v0, $v0, $a1
    sll $v0, $v0, 16
    jr $ra
     sra $v0, $v0, 16

# @routine battle 800BFB10 ReadCameraTargetWord
# WHAT IT DOES: Reads a number of two bytes from the script of the camera's target.
# HOW: The low byte comes first; the script moves on by two.
# Entry: the script, which of the three. Exit: the number.
.section .text.ReadCameraTargetWord, "ax", @progbits
.globl ReadCameraTargetWord
ReadCameraTargetWord:
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 1
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addiu $a2, $v1, 0x1
    addu $a1, $v1, $a0
    addiu $v1, $v1, 0x2
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $v0
    sh $a2, 0x0($at)
    andi $a2, $a2, 0xFFFF
    lbu $a1, 0x0($a1)
    addu $a0, $a0, $a2
    lui $at, %hi(D_80151CA8)
    addiu $at, $at, %lo(D_80151CA8)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lbu $v0, 0x0($a0)
    nop
    sll $v0, $v0, 8
    addu $v0, $v0, $a1
    sll $v0, $v0, 16
    jr $ra
     sra $v0, $v0, 16

# @routine battle 800BFB88 FollowActorWithEyeTask
# WHAT IT DOES: Camera task: keeps the eye beside a part of a unit.
# HOW: Takes the part's place and adds the distances; FitCameraOffsetToActor fits them to the unit first.
# Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
.section .text.FollowActorWithEyeTask, "ax", @progbits
.globl FollowActorWithEyeTask
FollowActorWithEyeTask:
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    addiu $sp, $sp, -0x30
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 3
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BFBE4
     lui $s0, 0x1F80
    addiu $v0, $zero, -0x1
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800BFBE4:
    ori $s0, $s0, 0xC
    lui $s2, 0x1F80
    ori $s2, $s2, 0x18
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    addiu $a2, $sp, 0x10
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $s3, 0x1F80
    sw $a0, 0x0($s0)
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    ori $s3, $s3, 0x4
    lui $at, %hi(D_1F800014)
    sw $a1, %lo(D_1F800014)($at)
    jal GetActorBonePosition
     sw $v0, 0x0($s2)
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    lh $a0, 0x0($s0)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $s0, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($s0)
    lui $at, %hi(D_800F82E4)
    addiu $at, $at, %lo(D_800F82E4)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $s1, 0x1F80
    sw $v1, 0x0($s3)
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $s1, $s1, 0x8
    sw $v1, 0x0($s1)
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $at, %hi(D_800F82EC)
    addiu $at, $at, %lo(D_800F82EC)
    addu $at, $at, $v0
    lbu $a2, 0x0($at)
    jal FitCameraOffsetToActor
     nop
    lw $v0, 0x0($s2)
    lhu $v1, %lo(D_1F800000)($s0)
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    lhu $v0, 0x10($sp)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    lui $at, %hi(camera_eye_ends)
    addiu $at, $at, %lo(camera_eye_ends)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x0($s3)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151C42)
    addiu $at, $at, %lo(D_80151C42)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lhu $v1, 0x0($s1)
    lui $a1, %hi(currentCameraTask)
    lh $a1, %lo(currentCameraTask)($a1)
    addu $v0, $v0, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    lui $at, %hi(D_80151C44)
    addiu $at, $at, %lo(D_80151C44)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800BFDA0 FollowActorWithTargetTask
# WHAT IT DOES: Camera task: keeps the camera's target beside a part of a unit.
# HOW: Takes the part's place and adds the distances. What AddActorCameraLift works out for the height is written over.
# Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
.section .text.FollowActorWithTargetTask, "ax", @progbits
.globl FollowActorWithTargetTask
FollowActorWithTargetTask:
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    addiu $sp, $sp, -0x28
    sw $ra, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a0, $v0, 3
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BFDF8
     lui $s1, 0x1F80
    addiu $v0, $zero, -0x1
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800BFDF8:
    ori $s1, $s1, 0xC
    lui $s2, 0x1F80
    ori $s2, $s2, 0x18
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    lui $s0, 0x1F80
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $at, %hi(D_800F82DC)
    addiu $at, $at, %lo(D_800F82DC)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    ori $s0, $s0, 0x4
    sw $a0, 0x0($s1)
    lui $at, %hi(D_800F82DE)
    addiu $at, $at, %lo(D_800F82DE)
    addu $at, $at, $v0
    lh $a1, 0x0($at)
    lui $at, %hi(D_800F82E0)
    addiu $at, $at, %lo(D_800F82E0)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a2, $sp, 0x10
    lui $at, %hi(D_1F800014)
    sw $a1, %lo(D_1F800014)($at)
    jal GetActorBonePosition
     sw $v0, 0x0($s2)
    lw $a0, 0x0($s0)
    lbu $a1, 0x0($s1)
    jal AddActorCameraLift
     nop
    lui $v1, %hi(currentCameraTask)
    lh $v1, %lo(currentCameraTask)($v1)
    lui $a2, %hi(D_1F800000)
    sw $v0, 0x0($s0)
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $a1, $a1, 3
    lui $at, %hi(D_800F82E2)
    addiu $at, $at, %lo(D_800F82E2)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $a3, 0x1F80
    sw $v0, %lo(D_1F800000)($a2)
    lui $at, %hi(D_800F82E4)
    addiu $at, $at, %lo(D_800F82E4)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    ori $a3, $a3, 0x8
    sw $v0, 0x0($s0)
    lw $v0, 0x0($s2)
    lui $at, %hi(D_800F82DA)
    addiu $at, $at, %lo(D_800F82DA)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    sll $a0, $v0, 3
    subu $a0, $a0, $v0
    sw $v1, 0x0($a3)
    lhu $v0, 0x10($sp)
    lhu $v1, %lo(D_1F800000)($a2)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    lui $at, %hi(camera_target_ends)
    addiu $at, $at, %lo(camera_target_ends)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x12($sp)
    lhu $v1, 0x0($s0)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151CA2)
    addiu $at, $at, %lo(D_80151CA2)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lhu $v0, 0x14($sp)
    lhu $v1, 0x0($a3)
    nop
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151CA4)
    addiu $at, $at, %lo(D_80151CA4)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_800F82D8)
    addiu $at, $at, %lo(D_800F82D8)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
