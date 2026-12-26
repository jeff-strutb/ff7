/* The spell Freeze: the block of ice, the light behind it, the rings when it breaks, the mist, and the run of the whole spell. */
#include "freeze.h"

extern SpriteAnimation freeze_mist_puff_animation;
extern ModelDrawRequest freeze_ice_block_request;
extern MATRIX freeze_ice_block_matrix;
extern ModelDrawRequest freeze_flash_request;
extern MATRIX freeze_flash_matrix;
extern ModelDrawRequest freeze_breeze_request;
extern MATRIX freeze_breeze_matrix;
extern ModelDrawRequest freeze_ice_base_request;
extern MATRIX freeze_ice_base_matrix;
extern ModelDrawRequest freeze_ring_request;
extern MATRIX freeze_ring_matrix;
extern SpriteFrameRequest freeze_mist_puff_request;
extern s32 freeze_target;

extern void StartFreezeSnow(void);

/*
 * @routine m_freeze 801B04B8 DrawFreezeIceBlock
 * WHAT IT DOES: Draws the block of ice the target is in.
 * HOW: It comes out of black, half clear, in 5 frames, stands for 40 and goes back to black in 15.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFreezeIceBlock(void)
{
    FreezeTask *task;
    MATRIX *matrix;
    s32 age;

    task = THIS_TASK(FreezeTask);
    matrix = FAST_MATRIX;
    age = task->frame;
    if (age < 5) {
        freeze_ice_block_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        freeze_ice_block_request.fade = age * -0x1000 / 5 + 0x1000;
    } else {
        age -= 5;
        if (age < 40) {
            freeze_ice_block_request.flags = DRAW_OWN_SHADE;
            freeze_ice_block_request.fade = 0;
        } else {
            age -= 40;
            if (age < 15) {
                freeze_ice_block_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
                freeze_ice_block_request.fade = (age << 12) / 15;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    freeze_ice_block_matrix.t[0] = task->place.vx;
    freeze_ice_block_matrix.t[1] = task->place.vy;
    freeze_ice_block_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &freeze_ice_block_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&freeze_ice_block_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B067C DrawFreezeFlash
 * WHAT IT DOES: Draws the light behind the ice when it appears.
 * HOW: The place is projected, and the model put as far behind it as the screen allows, so that it always faces the camera. It is drawn before all
 *      else. It grows for four frames and goes to black in four more.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFreezeFlash(void)
{
    FreezeTask *task;
    DVECTOR screen;
    s32 cue;
    s32 flag;
    s32 offsetX;
    s32 offsetY;
    s32 age;
    s32 size;

    task = THIS_TASK(FreezeTask);
    age = task->frame;
    if (age < 4) {
        freeze_flash_request.fade = 0;
        size = age * 0x1100 / 4 + 0x400;
    } else {
        age -= 4;
        if (age < 4) {
            freeze_flash_request.fade = age * 0x1000 / 4;
            size = 0x1500;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(&task->place, &screen, &cue, &flag);
    ReadGeomOffset(&offsetX, &offsetY);
    freeze_flash_matrix.t[0] = (screen.vx - offsetX) * 32;
    freeze_flash_matrix.t[1] = (screen.vy - offsetY) * 32;
    freeze_flash_matrix.t[2] = ReadGeomScreen() * 32;
    freeze_flash_matrix.m[0][0] = freeze_flash_matrix.m[1][1] = freeze_flash_matrix.m[2][2] = size;
    SetRotMatrix(&freeze_flash_matrix);
    SetTransMatrix(&freeze_flash_matrix);
    SetFarColor(0, 0, 0);
    freeze_packet_pointer = DrawEffectModel(&freeze_flash_request, &battle_frame->behind, 0, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B0828 DrawFreezeBreeze
 * WHAT IT DOES: Draws the cold breeze that comes out of the ice.
 * HOW: A model that grows faster to the sides than in height. It goes to black from frame 10 on and ends at frame 15.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFreezeBreeze(void)
{
    FreezeTask *task;
    MATRIX *matrix;
    s32 age;

    task = THIS_TASK(FreezeTask);
    matrix = FAST_MATRIX;
    age = task->frame;
    if (age < 10) {
        freeze_breeze_request.fade = 0;
    } else {
        age -= 10;
        if (age < 5) {
            freeze_breeze_request.fade = (age << 12) / 5;
        } else {
            task->state = -1;
            return;
        }
    }
    freeze_breeze_matrix.m[0][0] = freeze_breeze_matrix.m[2][2] = task->frame * 0xF00 / 15 + 0x100;
    freeze_breeze_matrix.m[1][1] = task->frame * 0x700 / 15 + 0x100;
    freeze_breeze_matrix.t[0] = task->place.vx;
    freeze_breeze_matrix.t[1] = task->place.vy;
    freeze_breeze_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &freeze_breeze_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&freeze_breeze_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B09D4 StartFreezeBreeze
 * WHAT IT DOES: Starts the breeze.
 * HOW: It would start one in every fifth frame, but it ends after five, so it starts a single one, on the ground.
 * Entry: nothing. Exit: nothing.
 */
void StartFreezeBreeze(void)
{
    FreezeTask *task;
    FreezeTask *breeze;

    task = THIS_TASK(FreezeTask);
    if (!battle_paused) {
        if (!(task->frame % 5)) {
            breeze = NEW_TASK(FreezeTask, DrawFreezeBreeze);
            breeze->place.vx = freeze_target_place.vx;
            breeze->place.vy = 0;
            breeze->place.vz = freeze_target_place.vz;
        }
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_freeze 801B0AC0 DrawFreezeIceBase
 * WHAT IT DOES: Draws the ice on the ground below the block.
 * HOW: It grows in 5 frames, stands for 30 and goes to black, half clear, in 15.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawFreezeIceBase(void)
{
    FreezeTask *task;
    MATRIX *matrix;
    s32 age;

    task = THIS_TASK(FreezeTask);
    matrix = FAST_MATRIX;
    age = task->frame;
    if (age < 5) {
        freeze_ice_base_request.flags = DRAW_OWN_SHADE;
        freeze_ice_base_request.fade = 0;
        freeze_ice_base_matrix.m[0][0] = freeze_ice_base_matrix.m[1][1] = freeze_ice_base_matrix.m[2][2] = task->frame * 720 / 5 + 0x80;
    } else {
        age -= 5;
        if (age < 30) {
            freeze_ice_base_request.flags = DRAW_OWN_SHADE;
            freeze_ice_base_request.fade = 0;
            freeze_ice_base_matrix.m[0][0] = freeze_ice_base_matrix.m[1][1] = freeze_ice_base_matrix.m[2][2] = 848;
        } else {
            age -= 30;
            if (age < 15) {
                freeze_ice_base_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
                freeze_ice_base_request.fade = (age << 12) / 15;
                freeze_ice_base_matrix.m[0][0] = freeze_ice_base_matrix.m[1][1] = freeze_ice_base_matrix.m[2][2] = 848;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    freeze_ice_base_matrix.t[0] = task->place.vx;
    freeze_ice_base_matrix.t[1] = task->place.vy;
    freeze_ice_base_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &freeze_ice_base_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&freeze_ice_base_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B0CA8 DrawFreezeRing
 * WHAT IT DOES: Draws one of the rings that fly out when the ice breaks.
 * HOW: It grows to the sides, by less in each frame. It goes to black from frame 3 on and ends at frame 13.
 * Entry: nothing; the running task has the place, the size and its growth. Exit: the packet pointer moves on.
 */
void DrawFreezeRing(void)
{
    FreezeTask *task;
    MATRIX *matrix;
    s32 age;

    task = THIS_TASK(FreezeTask);
    matrix = FAST_MATRIX;
    age = task->frame;
    if (age < 3) {
        freeze_ring_request.fade = 0;
    } else {
        age -= 3;
        if (age < 10) {
            freeze_ring_request.fade = (age << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    freeze_ring_matrix.m[0][0] = freeze_ring_matrix.m[2][2] = task->size;
    freeze_ring_matrix.t[0] = task->place.vx;
    freeze_ring_matrix.t[1] = task->place.vy;
    freeze_ring_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &freeze_ring_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&freeze_ring_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->size += task->growth;
        task->growth = task->growth * 0x950 >> 12;
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B0E44 StartFreezeRings
 * WHAT IT DOES: Starts the rings when the ice breaks.
 * HOW: One in every third of nine frames, at a random height, with a random size and growth.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void StartFreezeRings(void)
{
    FreezeTask *task;
    FreezeTask *ring;

    task = THIS_TASK(FreezeTask);
    if (!battle_paused) {
        if (!(task->frame % 3)) {
            ring = NEW_TASK(FreezeTask, DrawFreezeRing);
            ring->place.vx = task->place.vx;
            ring->place.vy = -(rand() % 2180 + 320);
            ring->place.vz = task->place.vz;
            ring->size = rand() % 0x300 + 0x400;
            ring->growth = rand() % 0x100 + 0x300;
        }
        task->frame++;
        if (task->frame >= 9) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_freeze 801B0FC4 DrawFreezeMistPuff
 * WHAT IT DOES: Draws one puff of mist and moves it on.
 * HOW: An animated sprite, one picture in each frame, that ends after its last one.
 * Entry: nothing; the running task has the place, the step and the size. Exit: the packet pointer moves on.
 */
void DrawFreezeMistPuff(void)
{
    FreezeTask *task;

    task = THIS_TASK(FreezeTask);
    PlaceScaledBillboard(&task->place, task->size, 0);
    freeze_mist_puff_request.frame = task->frame;
    DRAW_SPRITE(&freeze_mist_puff_request, freeze_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (task->frame >= freeze_mist_puff_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_freeze 801B10B0 StartFreezeMist
 * WHAT IT DOES: Starts the mist round the ice.
 * HOW: For 40 frames, six puffs in each, 1000 to 1499 from the middle. Three begin above the ground and sink; three begin on it and go outwards.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void StartFreezeMist(void)
{
    FreezeTask *task;
    FreezeTask *puff;
    s32 angle;
    s32 distance;
    s32 i;

    task = THIS_TASK(FreezeTask);
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            puff = NEW_TASK(FreezeTask, DrawFreezeMistPuff);
            angle = rand() & 0xFFF;
            distance = rand() % 500 + 1000;
            puff->place.vx = task->place.vx + (rsin(angle) * distance >> 12);
            puff->place.vy = -(rand() % 2500 + 500);
            puff->place.vz = task->place.vz + (rcos(angle) * distance >> 12);
            puff->step.vx = 0;
            puff->step.vy = 50;
            puff->step.vz = 0;
            puff->size = rand() % 0x2800 + 0x1000;
        }
        for (i = 0; i < 3; i++) {
            puff = NEW_TASK(FreezeTask, DrawFreezeMistPuff);
            angle = rand() & 0xFFF;
            distance = rand() % 500 + 1000;
            puff->place.vx = task->place.vx + (rsin(angle) * distance >> 12);
            puff->place.vy = 0;
            puff->place.vz = task->place.vz + (rcos(angle) * distance >> 12);
            puff->step.vx = rsin(angle) * 130 >> 12;
            puff->step.vy = 0;
            puff->step.vz = rcos(angle) * 130 >> 12;
            puff->size = rand() % 0x2800 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_freeze 801B13A8 RunFreeze
 * WHAT IT DOES: Runs the whole spell.
 * HOW: The stage goes to a dark blue at the start and back at the end. Frame 4 starts the snow and the sounds, 34 the block of ice with its light, 39
 *      the mist, 44 the ice on the ground, 54 the breeze, and 79 the rings and the hit. Frame 94 ends it.
 * Entry: nothing; the running task has the place of the target. Exit: nothing.
 */
void RunFreeze(void)
{
    FreezeTask *task;
    FreezeTask *part;

    task = THIS_TASK(FreezeTask);
    if (!battle_paused) {
        if (!task->frame) {
            FadeStageBrightness(0x400, 4);
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 128;
        }
        if (task->frame == 4) {
            PlayEffectSound(33, GetSoundPan(&freeze_target_place), 452, 453);
            StartEffectTask(StartFreezeSnow);
        }
        if (task->frame == 34) {
            part = NEW_TASK(FreezeTask, DrawFreezeIceBlock);
            part->place.vx = freeze_target_place.vx;
            part->place.vy = ICE_MIDDLE;
            part->place.vz = freeze_target_place.vz;
        }
        if (task->frame == 34) {
            part = NEW_TASK(FreezeTask, DrawFreezeFlash);
            part->place.vx = freeze_target_place.vx;
            part->place.vy = ICE_MIDDLE;
            part->place.vz = freeze_target_place.vz;
        }
        if (task->frame == 54) {
            StartEffectTask(StartFreezeBreeze);
        }
        if (task->frame == 44) {
            part = NEW_TASK(FreezeTask, DrawFreezeIceBase);
            part->place.vx = freeze_target_place.vx;
            part->place.vy = 0;
            part->place.vz = freeze_target_place.vz;
        }
        if (task->frame == 79) {
            effect_tasks[StartEffectTask(StartFreezeRings)].place = task->place;
        }
        if (task->frame == 39) {
            effect_tasks[StartEffectTask(StartFreezeMist)].place = task->place;
        }
        if (task->frame == 79) {
            ShowTargetHit(freeze_target);
        }
        if (task->frame == 94) {
            FadeStageBrightness(0, 4);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_freeze 801B16BC StartFreezeOnTarget
 * WHAT IT DOES: Starts the spell Freeze on one target.
 * HOW: The place of the target's middle part is kept for all the parts of the spell.
 * Entry: the target. Exit: the target and its place in the effect's globals.
 */
void StartFreezeOnTarget(s32 target)
{
    FreezeTask *task;

    freeze_target = target;
    task = NEW_TASK(FreezeTask, RunFreeze);
    GetActorBonePosition(target, battleModels[target].centerPart, &freeze_target_place);
    task->place = freeze_target_place;
}
