/* The threads: what is drawn of them, and how they are thrown and wound round the target. */
#include "ito.h"

/*
 * @routine m_ito 801B008C DrawItoFlash
 * WHAT IT DOES: Draws the flash where the threads leave the caster.
 * HOW: A sprite that faces the camera at three times its size, for 10 frames. Its pictures begin again when there are fewer than that.
 * Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
 */
void DrawItoFlash(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    ito_flash_request.frame = task->frame % ito_flash_animation.frames;
    ito_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&ito_flash_request, battle_frame->depths, 12, ito_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ito 801B0178 DrawItoTuft
 * WHAT IT DOES: Draws one tuft of thread at the target.
 * HOW: A sprite that faces the camera at twice its size. The task holds which animation it is; it ends after that one's last picture.
 * Entry: nothing; the running task is the tuft. Exit: the packet pointer moves on.
 */
void DrawItoTuft(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    ito_tuft_request.frame = task->frame;
    ito_tuft_request.animation = ito_tuft_animations[task->stepC];
    ito_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&ito_tuft_request, battle_frame->depths, 12, ito_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == ito_tuft_animations[task->stepC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ito 801B0268 TakeItoPiece
 * WHAT IT DOES: Takes a free piece of thread.
 * HOW: Goes through the list from its start.
 * Entry: nothing. Exit: the piece, with its age at 0, or 0 when all are in use.
 */
ThreadPiece *TakeItoPiece(void)
{
    s16 i;

    for (i = 0; i < THREAD_PIECES; i++) {
        if (!ito_thread_pieces[i].inUse) {
            ito_thread_pieces[i].inUse = 1;
            ito_thread_pieces[i].age = 0;
            return &ito_thread_pieces[i];
        }
    }
    return 0;
}

/*
 * @routine m_ito 801B02F4 DrawItoThreads
 * WHAT IT DOES: Draws all pieces of thread in use.
 * HOW: Each is a half clear grey line between its two ends. A line whose second end is behind the camera is left out.
 * Entry: the shade, twice as bright as it is drawn. Exit: the packet pointer moves on.
 */
void DrawItoThreads(s16 shade)
{
    s32 cue;
    s32 flag;
    s16 i;
    LINE_F2 *line;
    s32 depth;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < THREAD_PIECES; i++) {
        if (ito_thread_pieces[i].inUse) {
            line = ito_next_packet;
            SetLineF2(line);
            line->code = 0x42;
            RotTransPers(&ito_thread_pieces[i].from, (u32 *)&line->x0, &cue, &flag);
            depth = RotTransPers(&ito_thread_pieces[i].to, (u32 *)&line->x1, &cue, &flag);
            if (depth > 0) {
                line->r0 = line->g0 = line->b0 = shade >> 1;
                AddPrim(battle_frame->depths + (depth >> 2), line);
                ito_next_packet = line + 1;
            }
        }
    }
}

/*
 * @routine m_ito 801B0440 RunItoThreads
 * WHAT IT DOES: Draws the threads for 40 frames and lets their pieces get old.
 * HOW: A piece lasts 10 frames. The shade stays at 128 and goes to 0 in the last eight frames.
 * Entry: nothing; the running task counts the frames. Exit: pieces are free again.
 */
void RunItoThreads(void)
{
    ShownEffectTask *task;
    s16 shade;
    s16 i;

    task = RUNNING_TASK;
    shade = task->frame < 32 ? 128 : (40 - task->frame) << 4;
    DrawItoThreads(shade);
    if (!battle_paused) {
        for (i = 0; i < THREAD_PIECES; i++) {
            if (ito_thread_pieces[i].inUse) {
                if (++ito_thread_pieces[i].age == PIECE_FRAMES) {
                    ito_thread_pieces[i].inUse = 0;
                }
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ito 801B0574 PlaceItoThreadEnd
 * WHAT IT DOES: Gives the place of a thread's tip.
 * HOW: The tip goes round the thread's middle, level with it, at the angle and the distance the task holds.
 * Entry: the thread, where to put the place. Exit: the place.
 */
void PlaceItoThreadEnd(ShownEffectTask *task, SVECTOR *end)
{
    end->vx = task->place.vx + (rcos(task->valueC) * task->valueD >> 12);
    end->vy = task->place.vy;
    end->vz = task->place.vz + (rsin(task->valueC) * task->valueD >> 12);
}

/*
 * @routine m_ito 801B0604 MoveItoThread
 * WHAT IT DOES: Moves one thread and leaves a piece of it behind.
 * HOW: For 10 frames it flies to the target and swings out from its way by a sine. Then it goes round the target, a little higher each frame, and
 *      from frame 21 on wider. The piece goes from the tip's place before the move to the one after it.
 * Entry: nothing; the running task is the thread. Exit: one more piece is in use, if one was free.
 */
void MoveItoThread(void)
{
    VECTOR unused;
    ShownEffectTask *task;
    ThreadPiece *piece;

    task = RUNNING_TASK;
    if (!battle_paused) {
        piece = TakeItoPiece();
        if (piece) {
            PlaceItoThreadEnd(task, &piece->from);
        }
        if (task->frame < 10) {
            task->place.vx += task->stepX;
            task->place.vy += task->stepY;
            task->place.vz += task->stepZ;
            task->valueD = rsin(task->frame * 200) * task->stepD >> 12;
        } else {
            task->valueC += task->stepC;
            task->place.vy -= 5;
        }
        if (task->frame > 20) {
            task->valueD += task->valueD / 64;
        }
        if (piece) {
            PlaceItoThreadEnd(task, &piece->to);
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ito 801B076C RunIto
 * WHAT IT DOES: Runs the effect on one target.
 * HOW: The first frame starts the flash, 400 before the caster, and 20 threads that reach the target after 10 frames, one above the other. Every
 *      second one goes round the other way. From frame 17 to 30 tufts of thread fly round the target. In frame 36 the target is hit.
 * Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
 */
void RunIto(void)
{
    SVECTOR unused;
    SVECTOR way;
    SVECTOR held;
    MATRIX matrix;
    ShownEffectTask *part;
    s16 i;
    s16 height;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            part = START_TASK(DrawItoFlash);
            part->stepX = part->stepY = 0;
            part->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
            way.vx = way.vy = 0;
            way.vz = 400;
            RotMatrixYXZ((SVECTOR *)&part->stepX, &matrix);
            ApplyMatrixSV(&matrix, &way, &way);
            part->place.vx = task->place.vx += way.vx;
            part->place.vy = task->place.vy += way.vy;
            part->place.vz = task->place.vz += way.vz;
            GetActorBonePosition(task->valueE, battleModels[singleTargetActor].heldPart, &held);
            height = held.vy - 200;
            for (i = 0; i < THREADS; i++) {
                part = START_TASK(MoveItoThread);
                part->place.vx = task->place.vx;
                part->place.vy = task->place.vy;
                part->place.vz = task->place.vz;
                part->stepX = (task->stepX - part->place.vx) / 10;
                part->stepY = (height / THREADS * i - part->place.vy) / 10;
                part->stepZ = (task->stepZ - part->place.vz) / 10;
                if (!(i % 2)) {
                    part->valueC = rand() % 512 - 256;
                    part->stepC = ito_winding_side * 384;
                } else {
                    part->valueC = rand() % 512 + 0x700;
                    part->stepC = ito_winding_side * -384;
                }
                part->valueD = 0;
                part->stepD = (rsin(i * 102) * 600 >> 12) + 600 + (rsin(i * 800) * 200 >> 12);
            }
        }
        if (task->frame == 36) {
            StartHitMark(task->valueE, 51);
            ShowTargetHit(task->valueE);
        }
        if (task->frame > 16 && task->frame < 31) {
            part = START_TASK(DrawItoTuft);
            GetActorBonePosition(task->valueE, battleModels[singleTargetActor].centerPart, &part->place);
            part->place.vx += rand() % 1000 - 500;
            part->place.vy += rand() % 1000 - 500;
            part->place.vz += rand() % 1000 - 500;
            part->stepC = rand() % 2;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ito 801B0CA8 StartItoOnTarget
 * WHAT IT DOES: Starts the effect on one target.
 * HOW: It goes from the part the caster throws from to the target's middle. When that is forward, the threads go round the other way.
 * Entry: the target, the caster. Exit: two running tasks.
 */
void StartItoOnTarget(s32 target, s32 caster)
{
    ShownEffectTask *task;

    task = START_TASK(RunIto);
    GetActorBonePosition(caster, battleModels[caster].launchPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, (SVECTOR *)&task->stepX);
    task->valueE = target;
    if (task->place.vz > task->stepZ) {
        ito_winding_side = -1;
    }
    StartEffectTask(RunItoThreads);
}

/*
 * @routine m_ito 801B0D98 StartItoTargets
 * WHAT IT DOES: Starts the effect: its packets, its textures, its sound, and one task for each target, four frames apart.
 * HOW: All pieces of thread are free at first.
 * Entry: the targets, one bit for each actor; the caster. Exit: the running tasks.
 */
void StartItoTargets(s32 targets, s32 caster)
{
    s16 i;

    StartEffectTask(ItoPacketBufferTask);
    EffectTexturesLoad(ito_textures_first, 0, 0, 0);
    EffectTexturesLoad(ito_textures_second, 0, 0, 0);
    ForEachTarget(targets, caster, 4, StartItoOnTarget);
    PlayBattleSoundAtActor(106, caster, 64);
    for (i = 0; i < THREAD_PIECES; i++) {
        ito_thread_pieces[i].inUse = 0;
    }
}
