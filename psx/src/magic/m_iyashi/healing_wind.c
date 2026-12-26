/* The limit break Healing Wind: a light at the caster's hands, ribbons of light, and a spiral of twinkles round each target. */
#include "healing_wind.h"

/* The matrix of one body part of an actor. */
#define PART_MATRIX(actor, part) (&(battleModels[actor].parts + (part))->matrix)

/*
 * @routine m_iyashi 801B0028 DrawHealingWindLight
 * WHAT IT DOES: Draws the light the caster holds.
 * HOW: It shines halfway between two of the caster's body parts and faces the camera. It grows for 10 frames, stays for 30 and shrinks for 10.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawHealingWindLight(void)
{
    MATRIX matrix;
    VECTOR one;
    VECTOR other;
    s32 flag;
    LightTask *task;
    s32 size;
    s32 frame;

    task = (LightTask *)RUNNING_TASK;
    MakeMatrixRelative(&battle_camera_matrix, PART_MATRIX(healing_wind_caster, ONE_LIGHT_PART), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&healing_wind_hand_offset, &one, &flag);
    MakeMatrixRelative(&battle_camera_matrix, PART_MATRIX(healing_wind_caster, OTHER_LIGHT_PART), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&healing_wind_hand_offset, &other, &flag);
    task->place.vx = (one.vx + other.vx) / 2;
    task->place.vy = (one.vy + other.vy) / 2;
    task->place.vz = (one.vz + other.vz) / 2;
    frame = task->frame;
    if (frame < 10) {
        size = frame * 0x800 / 10;
    } else {
        frame -= 10;
        if (frame < 30) {
            size = 0x800;
        } else {
            frame -= 30;
            if (frame < 10) {
                size = frame * -0x800 / 10 + 0x800;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceScaledBillboard(&task->place, size, 0);
    healing_wind_next_packet = DrawEffectModel(&healing_wind_light_request, battle_frame->depths, 12, healing_wind_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_iyashi 801B028C DrawHealingWindTwinkle
 * WHAT IT DOES: Draws one twinkle.
 * HOW: A sprite that faces the camera and stays where it is. It ends after its last picture.
 * Entry: nothing; the running task holds the animation, the place and the size. Exit: the packet pointer moves on.
 */
void DrawHealingWindTwinkle(void)
{
    LightTask *task;

    task = (LightTask *)RUNNING_TASK;
    healing_wind_twinkle_request.animation = task->animation;
    healing_wind_twinkle_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, task->size, 0);
    healing_wind_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&healing_wind_twinkle_request, battle_frame->depths, 12, healing_wind_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= task->animation->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_iyashi 801B035C RunHealingWindSpiral
 * WHAT IT DOES: Lets twinkles rise or sink round one target, one in each frame.
 * HOW: The place goes round the target at the distance of its body and 33 down in each frame. The two kinds of twinkles take turns. After 30 frames
 *      the target is healed.
 * Entry: nothing; the running task holds the target, the distance and the angle. Exit: the twinkles run as tasks.
 */
void RunHealingWindSpiral(void)
{
    MATRIX matrix;
    SVECTOR place;
    SpiralTask *task;
    LightTask *twinkle;

    task = (SpiralTask *)RUNNING_TASK;
    if (!battle_paused) {
        healing_wind_spiral_turn.vy = task->angle;
        RotMatrixYXZ(&healing_wind_spiral_turn, &matrix);
        ApplyMatrixSV(&matrix, &task->offset, &place);
        place.vx += battleModels[task->target].root.place.vx;
        place.vy += battleModels[task->target].root.place.vy;
        place.vz += battleModels[task->target].root.place.vz;
        twinkle = (LightTask *)START_TASK(DrawHealingWindTwinkle);
        twinkle->place = place;
        if (task->frame & 1) {
            twinkle->animation = &healing_wind_twinkle_odd;
        } else {
            twinkle->animation = &healing_wind_twinkle_even;
        }
        twinkle->size = 0x1000;
        task->angle = task->angle + task->angleStep & 0xFFF;
        task->offset.vy += 33;
        task->frame++;
        if (task->frame >= SPIRAL_FRAMES) {
            ShowTargetHit(task->target);
            task->state = -1;
        }
    }
}

/*
 * @routine m_iyashi 801B055C DrawHealingWindFleck
 * WHAT IT DOES: Draws a small sprite of four pictures at the task's place. Nothing is known to reach it.
 * HOW: The pictures lie side by side in the texture, 32 dots apart from the middle on. It is drawn a little farther away than it is.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawHealingWindFleck(void)
{
    LightTask *task;

    task = (LightTask *)RUNNING_TASK;
    healing_wind_fleck_request.u = task->frame * 32 + 128;
    PlaceScaledBillboard(&task->place, 0x1000, -128);
    healing_wind_next_packet = DrawEffectSprite(&healing_wind_fleck_request, battle_frame->depths, 12, healing_wind_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 4) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_iyashi 801B0624 DrawHealingWindRibbon
 * WHAT IT DOES: Draws one ribbon.
 * HOW: Half clear faces stand upright between the last places of its trail. It is as long as its age, up to eight places, and gets shorter from
 *      age 13 on. The end is widest and darkest; each place on it gets narrower and brighter.
 * Entry: the ribbon. Exit: the packet pointer moves on.
 */
void DrawHealingWindRibbon(Ribbon *ribbon)
{
    SVECTOR oldTop;
    SVECTOR oldBottom;
    SVECTOR newTop;
    SVECTOR newBottom;
    s32 cue;
    s32 flag;
    u32 colour;
    s32 length;
    s32 half;
    s32 at;
    s32 i;
    POLY_G4 *quad;
    s32 depth;

    colour = 0x3A000000;
    if (ribbon->age <= 8) {
        length = ribbon->age;
    } else if (ribbon->age <= 12) {
        length = 8;
    } else if (ribbon->age <= 20) {
        length = 20 - ribbon->age;
    } else {
        return;
    }
    if (length < 2) {
        return;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    half = length * 20;
    at = ribbon->next - length & (TRAIL_POINTS - 1);
    for (i = 1; i < length; i++) {
        oldTop.vx = oldBottom.vx = ribbon->trail[at].vx;
        oldTop.vy = ribbon->trail[at].vy - half;
        oldBottom.vy = ribbon->trail[at].vy + half;
        oldTop.vz = oldBottom.vz = ribbon->trail[at].vz;
        at = at + 1 & (TRAIL_POINTS - 1);
        half -= 20;
        newTop.vx = newBottom.vx = ribbon->trail[at].vx;
        newTop.vy = ribbon->trail[at].vy - half;
        newBottom.vy = ribbon->trail[at].vy + half;
        newTop.vz = newBottom.vz = ribbon->trail[at].vz;
        quad = healing_wind_next_packet;
        depth = RotAverage4(&oldTop, &oldBottom, &newTop, &newBottom, (u32 *)&quad->x0, (u32 *)&quad->x1, (u32 *)&quad->x2, (u32 *)&quad->x3, &cue, &flag);
        if (depth > 0) {
            quad->tag = 0x08000000;
            setColour1(quad, colour);
            setColour0(quad, colour);
            colour += 0x101010;
            setColour3(quad, colour);
            setColour2(quad, colour);
            AddPrim(battle_frame->depths + (depth >> 2), quad);
            healing_wind_next_packet = quad + 1;
        }
    }
}

/*
 * @routine m_iyashi 801B082C MoveHealingWindRibbon
 * WHAT IT DOES: Moves one ribbon and draws it.
 * HOW: Its way from the caster is turned by its angle and written into the trail. Each frame the angle grows, a quarter of the width and an eighth of
 *      the height go. After 20 frames the ribbon is free.
 * Entry: the ribbon. Exit: its trail has one more place.
 */
void MoveHealingWindRibbon(Ribbon *ribbon)
{
    MATRIX matrix;
    SVECTOR unused;

    if (!battle_paused) {
        healing_wind_ribbon_turn.vy = ribbon->angle;
        RotMatrixYXZ(&healing_wind_ribbon_turn, &matrix);
        ApplyMatrixSV(&matrix, &ribbon->offset, &ribbon->trail[ribbon->next]);
        ribbon->trail[ribbon->next].vx += healing_wind_caster_place->vx;
        ribbon->trail[ribbon->next].vy += healing_wind_caster_place->vy;
        ribbon->trail[ribbon->next].vz += healing_wind_caster_place->vz;
        ribbon->next = ribbon->next + 1 & (TRAIL_POINTS - 1);
        ribbon->angle = ribbon->angle + ribbon->angleStep & 0xFFF;
        ribbon->offset.vx -= ribbon->offset.vx >> 2;
        ribbon->offset.vy -= ribbon->offset.vy >> 3;
        ribbon->age++;
        if (ribbon->age >= 20) {
            ribbon->inUse = 0;
            return;
        }
    }
    DrawHealingWindRibbon(ribbon);
}

/*
 * @routine m_iyashi 801B0978 RunHealingWindRibbons
 * WHAT IT DOES: Moves and draws all ribbons in use.
 * HOW: The task ends when none is left.
 * Entry: nothing; the running task. Exit: as said.
 */
void RunHealingWindRibbons(void)
{
    ShownEffectTask *task;
    s32 count;
    s32 i;

    task = RUNNING_TASK;
    count = 0;
    for (i = 0; i < RIBBONS; i++) {
        if (healing_wind_ribbons[i].inUse) {
            MoveHealingWindRibbon(&healing_wind_ribbons[i]);
            count++;
        }
    }
    if (!count) {
        task->state = -1;
    }
}

/*
 * @routine m_iyashi 801B0A28 TakeHealingWindRibbon
 * WHAT IT DOES: Takes a free ribbon.
 * HOW: Goes through the list from its start.
 * Entry: nothing. Exit: the ribbon, or 0 when all are in use.
 */
Ribbon *TakeHealingWindRibbon(void)
{
    s32 i;

    for (i = 0; i < RIBBONS; i++) {
        if (!healing_wind_ribbons[i].inUse) {
            healing_wind_ribbons[i].inUse = 1;
            return &healing_wind_ribbons[i];
        }
    }
    return 0;
}

/*
 * @routine m_iyashi 801B0A74 RunHealingWind
 * WHAT IT DOES: Runs Healing Wind.
 * HOW: The sound at once, the light and the ribbons from frame 11 on, a spiral of twinkles for each target in frame 52. For 80 frames every fourth
 *      starts a ribbon with an angle by chance; the later it is, the farther and higher it begins. It ends in frame 91.
 * Entry: nothing; the running task counts the frames. Exit: the parts run as tasks.
 */
void RunHealingWind(void)
{
    MATRIX unused[2];
    ShownEffectTask *task;
    s32 frame;
    s32 i;
    s32 width;
    s32 height;
    SpiralTask *spiral;
    Ribbon *ribbon;

    task = RUNNING_TASK;
    if (!battle_paused) {
        frame = task->frame;
        if (!frame) {
            PlayEffectSound(32, GetSoundPan(&battleModels[healing_wind_caster].root.place), 34);
        }
        if (frame == 11) {
            StartEffectTask(DrawHealingWindLight);
            StartEffectTask(RunHealingWindRibbons);
        }
        if (frame == 52) {
            for (i = 0; i < ACTORS; i++) {
                if (healing_wind_targets & 1 << i) {
                    spiral = (SpiralTask *)START_TASK(RunHealingWindSpiral);
                    spiral->target = i;
                    spiral->offset.vx = battleModels[i].bodyRadius;
                    spiral->offset.vy = -1000;
                    spiral->offset.vz = 0;
                    spiral->angle = rand() & 0xFFF;
                    spiral->angleStep = 0x200;
                }
            }
        }
        if (frame < 11) {
        } else {
            frame -= 11;
            if (frame < 80 && !(frame % 4)) {
                ribbon = TakeHealingWindRibbon();
                if (ribbon) {
                    width = frame * 25 + 1000;
                    height = frame * 6 + 500;
                    ribbon->offset.vx = rand() % width + width;
                    ribbon->offset.vy = -(rand() % height) - height;
                    ribbon->offset.vz = 0;
                    ribbon->angle = rand() & 0xFFF;
                    ribbon->angleStep = (rand() & 0x3F) + 128;
                    ribbon->next = 0;
                    ribbon->age = 0;
                }
            }
        }
        if (task->frame == 91) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_iyashi 801B0D04 SwapHealingWindPackets
 * WHAT IT DOES: Gives the effect its packet memory anew in every frame.
 * HOW: Two halves take turns, as one is still being drawn while the other is filled. It ends when no other task is left.
 * Entry: nothing; the running task holds which half is next. Exit: the packet pointer.
 */
void SwapHealingWindPackets(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    healing_wind_next_packet = healing_wind_packets[task->frame];
    if (effect_task_count < 2) {
        task->state = -1;
    }
    task->frame ^= 1;
}

/*
 * @routine m_iyashi 801B0D64 StartHealingWind
 * WHAT IT DOES: Starts Healing Wind: its textures, its packets, its timetable and its lists.
 * HOW: All ribbons are free at first.
 * Entry: the targets, one bit for each actor; the caster. Exit: the running tasks, the caster and his place.
 */
void StartHealingWind(s32 targets, s32 caster)
{
    s32 i;

    EffectTexturesLoad(healing_wind_textures, 0, 0, 0);
    StartEffectTask(SwapHealingWindPackets);
    StartEffectTask(RunHealingWind);
    healing_wind_targets = targets;
    healing_wind_caster = caster;
    healing_wind_caster_state = &battleModels[caster];
    healing_wind_caster_place = &battleModels[caster].root.place;
    for (i = 0; i < RIBBONS; i++) {
        healing_wind_ribbons[i].inUse = 0;
    }
}
