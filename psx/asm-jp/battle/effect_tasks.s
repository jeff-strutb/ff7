# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BBEAC StartEffectTask
# WHAT IT DOES: Puts a routine in the list of a hundred effect tasks.
# HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
#      this picture. A full list stops the game with error a.
# Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
.section .text.StartEffectTask, "ax", @progbits
.globl StartEffectTask
StartEffectTask:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $t0, %hi(current_effect_task)
    lh $t0, %lo(current_effect_task)($t0)
    lui $t1, %hi(effect_task_routines)
    addiu $t1, $t1, %lo(effect_task_routines)
    sw $ra, 0x18($sp)
    addu $a3, $t0, $zero
    sll $v0, $a2, 16
.L800BBED0:
    sra $v1, $v0, 16
    sll $v0, $v1, 2
    addu $a1, $v0, $t1
    lw $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800BBF30
     addiu $v0, $a2, 0x1
    slt $v0, $v1, $t0
    bne $v0, $zero, .L800BBF30
     addiu $v0, $a2, 0x1
    addu $v0, $v1, $zero
    sw $a0, 0x0($a1)
    lui $a0, %hi(effect_task_count)
    lhu $a0, %lo(effect_task_count)($a0)
    sll $v1, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(effect_task_count)
    sh $a0, %lo(effect_task_count)($at)
    j .L800BBF6C
     nop
.L800BBF30:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L800BBED0
     sll $v0, $a2, 16
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x61
    jal func_80042818
     ori $a1, $zero, 0x1
.L800BBF6C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BBF7C StartActorTask
# WHAT IT DOES: Puts a routine in the list of ten tasks that move or fade units.
# HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
#      this picture. A full list stops the game with error a.
# Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
.section .text.StartActorTask, "ax", @progbits
.globl StartActorTask
StartActorTask:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $t0, %hi(currentActorTask)
    lh $t0, %lo(currentActorTask)($t0)
    lui $t1, %hi(actor_task_routines)
    addiu $t1, $t1, %lo(actor_task_routines)
    sw $ra, 0x18($sp)
    addu $a3, $t0, $zero
    sll $v0, $a2, 16
.L800BBFA0:
    sra $v1, $v0, 16
    sll $v0, $v1, 2
    addu $a1, $v0, $t1
    lw $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800BC000
     addiu $v0, $a2, 0x1
    slt $v0, $v1, $t0
    bne $v0, $zero, .L800BC000
     addiu $v0, $a2, 0x1
    addu $v0, $v1, $zero
    sw $a0, 0x0($a1)
    lui $a0, %hi(actorTaskCount)
    lhu $a0, %lo(actorTaskCount)($a0)
    sll $v1, $v0, 5
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(actorTaskCount)
    sh $a0, %lo(actorTaskCount)($at)
    j .L800BC03C
     nop
.L800BC000:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L800BBFA0
     sll $v0, $a2, 16
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x61
    jal func_80042818
     ori $a1, $zero, 0x2
.L800BC03C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BC04C StartDrawTask
# WHAT IT DOES: Puts a routine in the list of sixty drawing tasks.
# HOW: Takes the first free place that is not before the task that runs now, so that the new one still has its turn in
#      this picture. A full list stops the game with error a.
# Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
.section .text.StartDrawTask, "ax", @progbits
.globl StartDrawTask
StartDrawTask:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $t0, %hi(currentDrawTask)
    lh $t0, %lo(currentDrawTask)($t0)
    lui $t1, %hi(draw_task_routines)
    addiu $t1, $t1, %lo(draw_task_routines)
    sw $ra, 0x18($sp)
    addu $a3, $t0, $zero
    sll $v0, $a2, 16
.L800BC070:
    sra $v1, $v0, 16
    sll $v0, $v1, 2
    addu $a1, $v0, $t1
    lw $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800BC0D0
     addiu $v0, $a2, 0x1
    slt $v0, $v1, $t0
    bne $v0, $zero, .L800BC0D0
     addiu $v0, $a2, 0x1
    addu $v0, $v1, $zero
    sw $a0, 0x0($a1)
    lui $a0, %hi(drawTaskCount)
    lhu $a0, %lo(drawTaskCount)($a0)
    sll $v1, $v0, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $v1
    sh $a3, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(drawTaskCount)
    sh $a0, %lo(drawTaskCount)($at)
    j .L800BC10C
     nop
.L800BC0D0:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L800BC070
     sll $v0, $a2, 16
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x61
    jal func_80042818
     ori $a1, $zero, 0x4
.L800BC10C:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800BC11C StartCameraTask
# WHAT IT DOES: Puts a routine in the list of sixteen camera tasks.
# HOW: Takes the first free place of the list. A full list stops the game with error a.
# Entry: the routine. Exit: its place in the list; its state is the place of the task that started it.
.section .text.StartCameraTask, "ax", @progbits
.globl StartCameraTask
StartCameraTask:
    addiu $sp, $sp, -0x18
    addu $a3, $zero, $zero
    lui $t0, %hi(currentCameraTask)
    lhu $t0, %lo(currentCameraTask)($t0)
    lui $t1, %hi(camera_task_routines)
    addiu $t1, $t1, %lo(camera_task_routines)
    sw $ra, 0x10($sp)
    sll $v0, $a3, 16
.L800BC13C:
    sra $a2, $v0, 16
    sll $v1, $a2, 2
    addu $a1, $v1, $t1
    lw $v0, 0x0($a1)
    nop
    bne $v0, $zero, .L800BC194
     addiu $v0, $a3, 0x1
    addu $v0, $a2, $zero
    addu $v1, $v1, $v0
    sw $a0, 0x0($a1)
    lui $a0, %hi(cameraTaskCount)
    lhu $a0, %lo(cameraTaskCount)($a0)
    sll $v1, $v1, 3
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $v1
    sh $t0, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(cameraTaskCount)
    sh $a0, %lo(cameraTaskCount)($at)
    j .L800BC1D0
     nop
.L800BC194:
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BC13C
     sll $v0, $a3, 16
    jal PadStop
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    jal StopCallback
     nop
    ori $a0, $zero, 0x61
    jal func_80042818
     ori $a1, $zero, 0x3
.L800BC1D0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC1E0 ClearEffectTasks
# WHAT IT DOES: Empties all four lists of tasks.
# HOW: Clears routines, states and frames; the camera's list has a routine of its own.
# Entry: nothing. Exit: nothing.
.section .text.ClearEffectTasks, "ax", @progbits
.globl ClearEffectTasks
ClearEffectTasks:
    addiu $sp, $sp, -0x18
    addu $v1, $zero, $zero
    lui $a2, %hi(effect_tasks)
    addiu $a2, $a2, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $a0, %hi(effect_task_routines)
    addiu $a0, $a0, %lo(effect_task_routines)
    sw $ra, 0x10($sp)
    lui $at, %hi(drawTaskCount)
    sh $zero, %lo(drawTaskCount)($at)
    lui $at, %hi(actorTaskCount)
    sh $zero, %lo(actorTaskCount)($at)
    lui $at, %hi(effect_task_count)
    sh $zero, %lo(effect_task_count)($at)
.L800BC218:
    sw $zero, 0x0($a0)
    sh $zero, 0x2($a2)
    addiu $a2, $a2, 0x20
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    addiu $a1, $a1, 0x20
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L800BC218
     addiu $a0, $a0, 0x4
    addu $v1, $zero, $zero
    lui $a2, %hi(actorTasks)
    addiu $a2, $a2, %lo(actorTasks)
    addu $a1, $zero, $zero
    lui $a0, %hi(actor_task_routines)
    addiu $a0, $a0, %lo(actor_task_routines)
.L800BC260:
    sw $zero, 0x0($a0)
    sh $zero, 0x2($a2)
    addiu $a2, $a2, 0x20
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    addiu $a1, $a1, 0x20
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800BC260
     addiu $a0, $a0, 0x4
    addu $v1, $zero, $zero
    lui $a2, %hi(drawTasks)
    addiu $a2, $a2, %lo(drawTasks)
    addu $a1, $zero, $zero
    lui $a0, %hi(draw_task_routines)
    addiu $a0, $a0, %lo(draw_task_routines)
.L800BC2A8:
    sw $zero, 0x0($a0)
    sh $zero, 0x2($a2)
    addiu $a2, $a2, 0x20
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    addiu $a1, $a1, 0x20
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x3C
    bne $v0, $zero, .L800BC2A8
     addiu $a0, $a0, 0x4
    jal ClearCameraTasks
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC2F0 ClearCameraTasks
# WHAT IT DOES: Empties the list of camera tasks.
# HOW: Clears routines, states and phases.
# Entry: nothing. Exit: nothing.
.section .text.ClearCameraTasks, "ax", @progbits
.globl ClearCameraTasks
ClearCameraTasks:
    lui $at, %hi(cameraTaskCount)
    sh $zero, %lo(cameraTaskCount)($at)
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
    lui $a0, %hi(camera_task_routines)
    addiu $a0, $a0, %lo(camera_task_routines)
.L800BC308:
    sw $zero, 0x0($a0)
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F82D6)
    addiu $at, $at, %lo(D_800F82D6)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $v1, $v1, 0x28
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x10
    bne $v0, $zero, .L800BC308
     addiu $a0, $a0, 0x4
    jr $ra
     nop

# @routine battle 800BC348 RunEffectTasks
# WHAT IT DOES: Gives every effect task its turn and takes out those that are over.
# HOW: The number of the running task is global: each task finds its own values with it.
# Entry: nothing. Exit: nothing.
.section .text.RunEffectTasks, "ax", @progbits
.globl RunEffectTasks
RunEffectTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_task_routines)
    addiu $s0, $s0, %lo(effect_task_routines)
    sw $ra, 0x14($sp)
    lui $at, %hi(current_effect_task)
    sh $zero, %lo(current_effect_task)($at)
.L800BC364:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800BC3F8
     nop
    jalr $v0
     nop
    lui $a1, %hi(current_effect_task)
    lh $a1, %lo(current_effect_task)($a1)
    nop
    sll $a0, $a1, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800BC3F8
     sll $v0, $a1, 2
    lui $v1, %hi(effect_task_count)
    lhu $v1, %lo(effect_task_count)($v1)
    addu $v0, $v0, $s0
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80162D76)
    addiu $at, $at, %lo(D_80162D76)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(effect_task_count)
    sh $v1, %lo(effect_task_count)($at)
.L800BC3F8:
    lui $v0, %hi(current_effect_task)
    lhu $v0, %lo(current_effect_task)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(current_effect_task)
    sh $v0, %lo(current_effect_task)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L800BC364
     nop
    lui $at, %hi(current_effect_task)
    sh $zero, %lo(current_effect_task)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC440 RunActorTasks
# WHAT IT DOES: Gives every task that moves or fades a unit its turn and takes out those that are over.
# HOW: The number of the running task is global: each task finds its own values with it.
# Entry: nothing. Exit: nothing.
.section .text.RunActorTasks, "ax", @progbits
.globl RunActorTasks
RunActorTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(actor_task_routines)
    addiu $s0, $s0, %lo(actor_task_routines)
    sw $ra, 0x14($sp)
    lui $at, %hi(currentActorTask)
    sh $zero, %lo(currentActorTask)($at)
.L800BC45C:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800BC4F0
     nop
    jalr $v0
     nop
    lui $a1, %hi(currentActorTask)
    lh $a1, %lo(currentActorTask)($a1)
    nop
    sll $a0, $a1, 5
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800BC4F0
     sll $v0, $a1, 2
    lui $v1, %hi(actorTaskCount)
    lhu $v1, %lo(actorTaskCount)($v1)
    addu $v0, $v0, $s0
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801624AA)
    addiu $at, $at, %lo(D_801624AA)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(actorTaskCount)
    sh $v1, %lo(actorTaskCount)($at)
.L800BC4F0:
    lui $v0, %hi(currentActorTask)
    lhu $v0, %lo(currentActorTask)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentActorTask)
    sh $v0, %lo(currentActorTask)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L800BC45C
     nop
    lui $at, %hi(currentActorTask)
    sh $zero, %lo(currentActorTask)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC538 RunDrawTasks
# WHAT IT DOES: Gives every drawing task its turn and takes out those that are over.
# HOW: The number of the running task is global: each task finds its own values with it.
# Entry: nothing. Exit: nothing.
.section .text.RunDrawTasks, "ax", @progbits
.globl RunDrawTasks
RunDrawTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(draw_task_routines)
    addiu $s0, $s0, %lo(draw_task_routines)
    sw $ra, 0x14($sp)
    lui $at, %hi(currentDrawTask)
    sh $zero, %lo(currentDrawTask)($at)
.L800BC554:
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800BC5E8
     nop
    jalr $v0
     nop
    lui $a1, %hi(currentDrawTask)
    lh $a1, %lo(currentDrawTask)($a1)
    nop
    sll $a0, $a1, 5
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800BC5E8
     sll $v0, $a1, 2
    lui $v1, %hi(drawTaskCount)
    lhu $v1, %lo(drawTaskCount)($v1)
    addu $v0, $v0, $s0
    lui $at, %hi(drawTasks)
    addiu $at, $at, %lo(drawTasks)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801625EE)
    addiu $at, $at, %lo(D_801625EE)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(drawTaskCount)
    sh $v1, %lo(drawTaskCount)($at)
.L800BC5E8:
    lui $v0, %hi(currentDrawTask)
    lhu $v0, %lo(currentDrawTask)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentDrawTask)
    sh $v0, %lo(currentDrawTask)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3C
    bne $v0, $zero, .L800BC554
     nop
    lui $at, %hi(currentDrawTask)
    sh $zero, %lo(currentDrawTask)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BC630 RunCameraTasks
# WHAT IT DOES: Gives every camera task its turn and takes out those that are over.
# HOW: The number of the running task is global: each task finds its own values with it.
# Entry: nothing. Exit: nothing.
.section .text.RunCameraTasks, "ax", @progbits
.globl RunCameraTasks
RunCameraTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(camera_task_routines)
    addiu $s0, $s0, %lo(camera_task_routines)
    sw $ra, 0x14($sp)
    lui $at, %hi(currentCameraTask)
    sh $zero, %lo(currentCameraTask)($at)
.L800BC64C:
    lui $v0, %hi(currentCameraTask)
    lh $v0, %lo(currentCameraTask)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L800BC6E4
     nop
    jalr $v0
     nop
    lui $v0, %hi(currentCameraTask)
    lh $v0, %lo(currentCameraTask)($v0)
    nop
    sll $a1, $v0, 2
    addu $v0, $a1, $v0
    sll $a0, $v0, 3
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L800BC6E4
     addu $v0, $a1, $s0
    lui $v1, %hi(cameraTaskCount)
    lhu $v1, %lo(cameraTaskCount)($v1)
    lui $at, %hi(cameraTasks)
    addiu $at, $at, %lo(cameraTasks)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_800F82D6)
    addiu $at, $at, %lo(D_800F82D6)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    lui $at, %hi(cameraTaskCount)
    sh $v1, %lo(cameraTaskCount)($at)
.L800BC6E4:
    lui $v0, %hi(currentCameraTask)
    lhu $v0, %lo(currentCameraTask)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentCameraTask)
    sh $v0, %lo(currentCameraTask)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L800BC64C
     nop
    lui $at, %hi(currentCameraTask)
    sh $zero, %lo(currentCameraTask)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
