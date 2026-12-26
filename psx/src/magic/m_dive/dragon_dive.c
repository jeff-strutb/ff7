/* The limit break Dragon Dive: Cid comes down on up to six enemies one after the other, each time with a blast, smoke and a flash of the screen. */
#include "../m_hado/attack_effects.h"

#define DIVES 6
#define BLAST_POINTS 122

extern u8 effectTargetList[];
extern u8 dragon_dive_textures[];
extern SVECTOR dragon_dive_blast_points[];
extern SVECTOR dragon_dive_blast_first_shape[];
extern SVECTOR dragon_dive_blast_last_shape[];
extern LongAnimation dragon_dive_smoke_animation;
extern s16 dragon_dive_flash_red;
extern s16 dragon_dive_flash_blue;
extern SpriteFrameRequest dragon_dive_smoke_request;
extern SVECTOR dragon_dive_blast_turn;
extern ModelDrawRequest dragon_dive_blast_request;
extern s16 dragon_dive_count;
extern s16 dragon_dive_start_frames[];
extern void *dragon_dive_packet_pointer;

extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);
extern void DragonDivePacketBufferTask(void);

/*
 * @routine m_dive 801B0088 FlashDragonDiveScreenTask
 * WHAT IT DOES: Lets the screen flash when a dive lands.
 * HOW: Adds red and blue to the whole screen. Both grow for five frames; red goes back in the next five, blue in the last five of the 15.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void FlashDragonDiveScreenTask(void)
{
    ShownEffectTask *flash;

    flash = RUNNING_TASK;
    battle_packet_pointer = AddScreenColour(dragon_dive_flash_red, 0, dragon_dive_flash_blue);
    if (!battle_paused) {
        if (flash->frame < 5) {
            dragon_dive_flash_red += 24;
            dragon_dive_flash_blue += 24;
        }
        if (flash->frame >= 5 && flash->frame < 10) {
            dragon_dive_flash_red -= 24;
        }
        if (flash->frame >= 10) {
            dragon_dive_flash_blue -= 24;
        }
        flash->frame++;
        if (flash->frame == 15) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_dive 801B01AC DrawDragonDiveSmokeTask
 * WHAT IT DOES: Draws one cloud of smoke and lets it rise.
 * HOW: An animated sprite, one picture for each frame; ends with the last one.
 * Entry: nothing; the running task holds the place and the step upwards. Exit: the packet pointer moves on.
 */
void DrawDragonDiveSmokeTask(void)
{
    ShownEffectTask *smoke;

    smoke = RUNNING_TASK;
    PlaceScaledBillboard(&smoke->place, 0x4000, 0);
    dragon_dive_smoke_request.frame = smoke->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&dragon_dive_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        smoke->place.vy += smoke->stepY;
        smoke->frame++;
        if (smoke->frame == dragon_dive_smoke_animation.frames) {
            smoke->state = -1;
        }
    }
}

/*
 * @routine m_dive 801B0274 DrawDragonDiveBlastTask
 * WHAT IT DOES: Draws the blast where a dive lands and moves it on.
 * HOW: In the first five frames the points of the model go from one shape to another, then it grows upwards for five frames. After that it gets
 *      narrower and higher. In the first ten frames a cloud of smoke rises beside it in each. At the end, after 15 frames, the model gets its first
 *      shape back.
 * Entry: nothing; the running task holds the place and the size (steps). Exit: the packet pointer moves on.
 */
void DrawDragonDiveBlastTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    ShownEffectTask *blast;
    ShownEffectTask *smoke;
    SVECTOR *firstShape;
    SVECTOR *lastShape;
    SVECTOR *points;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *point;
    s16 i;
    s16 angle;

    blast = RUNNING_TASK;
    RotMatrixYXZ(&dragon_dive_blast_turn, &matrix);
    scale.vx = blast->stepX;
    scale.vy = blast->stepY;
    scale.vz = blast->stepZ;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = blast->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = blast->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    dragon_dive_packet_pointer = DrawEffectModel(&dragon_dive_blast_request, battle_frame->depths, 12, dragon_dive_packet_pointer);
    if (!battle_paused) {
        if (blast->frame < 10) {
            if (blast->frame < 5) {
                firstShape = dragon_dive_blast_first_shape;
                lastShape = dragon_dive_blast_last_shape;
                points = dragon_dive_blast_points;
                for (i = 0; i < BLAST_POINTS; i++) {
                    from = &firstShape[i];
                    to = &lastShape[i];
                    point = &points[i];
                    point->vx = from->vx + (to->vx - from->vx) * (blast->frame + 1) / 5;
                    point->vy = from->vy + (to->vy - from->vy) * (blast->frame + 1) / 5;
                    point->vz = from->vz + (to->vz - from->vz) * (blast->frame + 1) / 5;
                }
            } else {
                blast->stepY += 400;
            }
        }
        if (blast->frame >= 10) {
            blast->stepX -= 400;
            blast->stepZ -= 400;
            blast->stepY += 200;
        } else {
            smoke = START_TASK(DrawDragonDiveSmokeTask);
            angle = rand() % 0x1000;
            smoke->place.vx = blast->place.vx + (rsin(angle) * 1500 >> 12);
            smoke->place.vz = blast->place.vz + (rcos(angle) * 1500 >> 12);
            smoke->place.vy = -rand() % 1000;
            smoke->stepY = -400;
        }
        blast->frame++;
        if (blast->frame == 15) {
            blast->state = -1;
            firstShape = dragon_dive_blast_first_shape;
            points = dragon_dive_blast_points;
            for (i = 0; i < BLAST_POINTS; i++) {
                from = &firstShape[i];
                point = &points[i];
                point->vx = from->vx;
                point->vy = from->vy;
                point->vz = from->vz;
            }
        }
    }
}

/*
 * @routine m_dive 801B0650 DragonDiveStrikeTask
 * WHAT IT DOES: Lets one dive strike.
 * HOW: Keeps the attacker at this dive's place for 28 frames. In frame 10 the battle is told of the hit, with the number of the dive, and the hit
 *      mark and a sound start; in frame 15 the blast and the flash, with another sound.
 * Entry: nothing; the running task holds the place, the turn (valueC), the dive's number (stepD), the target (valueE) and the attacker (valueF).
 *        Exit: the attacker's place and turn.
 */
void DragonDiveStrikeTask(void)
{
    MATRIX matrix;              /* never used */
    ShownEffectTask *dive;
    ShownEffectTask *blast;
    EffectMessage *message;

    dive = RUNNING_TASK;
    if (!battle_paused) {
        if (dive->frame == 10) {
            message = NewEffectMessage(10);
            message->target = dive->valueE;
            message->angle = dive->stepD;
            dive->stepY = -210;
            StartHitMarkScaled(dive->valueE, 35, 0x1000);
            PlayBattleSoundAtActor(346, dive->valueF, 0);
        }
        if (dive->frame == 15) {
            blast = START_TASK(DrawDragonDiveBlastTask);
            blast->place.vx = battleModels[dive->valueE].place.vx;
            blast->place.vy = battleModels[dive->valueE].place.vy;
            blast->place.vz = battleModels[dive->valueE].place.vz;
            blast->stepX = 2000;
            blast->stepY = 2000;
            blast->stepZ = 2000;
            StartEffectTask(FlashDragonDiveScreenTask);
            PlayBattleSoundAtActor(250, dive->valueF, 0);
        }
        dive->frame++;
        if (dive->frame == 28) {
            dive->state = -1;
        }
        battleModels[dive->valueF].place.vx = dive->place.vx;
        battleModels[dive->valueF].place.vy = dive->place.vy;
        battleModels[dive->valueF].place.vz = dive->place.vz;
        battleModels[dive->valueF].turnY = dive->valueC;
    }
}

/*
 * @routine m_dive 801B08E8 DirectDragonDiveTask
 * WHAT IT DOES: Runs the limit break frame by frame.
 * HOW: Each of the six dives starts in a frame of its own out of a table. It goes to the next target in the battle's list, and lands 3500 in front
 *      of the target's body as seen from the attacker's old place. In frame 240 the attacker gets his old place and turn back and the task ends.
 * Entry: nothing; the running task holds the attacker (valueF) and his old place and turn. Exit: a task for each dive.
 */
void DirectDragonDiveTask(void)
{
    SVECTOR place;
    VECTOR way;                 /* never used */
    ShownEffectTask *task;
    ShownEffectTask *dive;
    SVECTOR *stand;
    s16 target;
    s16 reach;
    s16 angle;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 54) {
            PlayBattleSoundAtActor(48, task->valueF, 0);
        }
        if (dragon_dive_count < DIVES && task->frame == dragon_dive_start_frames[dragon_dive_count]) {
            dive = START_TASK(DragonDiveStrikeTask);
            dive->valueF = task->valueF;
            target = effectTargetList[dragon_dive_count];
            dive->valueE = target;
            dive->stepD = dragon_dive_count;
            stand = &battleModels[0].place;
            do { } while (0);       /* gives no code, but keeps the lines before it apart from those behind it, as in the original */
            stand = (SVECTOR *)((ActorFigure *)stand + target);
            place.vx = stand->vx;
            place.vy = stand->vy;
            place.vz = stand->vz;
            angle = ratan2(place.vx - task->place.vx, place.vz - task->place.vz) + 0x800;
            dive->valueC = angle;
            reach = battleModels[target].bodyRadius + 3500;
            place.vx += rsin(angle) * reach >> 12;
            dive->place.vx = place.vx;
            dive->place.vy = 0;
            place.vz += rcos(angle) * reach >> 12;
            dive->place.vz = place.vz;
            dragon_dive_count++;
        }
        task->frame++;
        if (task->frame == 240) {
            battleModels[task->valueF].place.vx = task->place.vx;
            battleModels[task->valueF].place.vy = task->place.vy;
            battleModels[task->valueF].place.vz = task->place.vz;
            battleModels[task->valueF].turnY = task->valueC;
            task->state = -1;
        }
    }
}

/*
 * @routine m_dive 801B0BD4 StartDragonDive
 * WHAT IT DOES: Starts the limit break.
 * HOW: Starts the task of the packet buffer, loads the textures, and starts the task that runs the dives. Keeps where the attacker stands and how
 *      he is turned.
 * Entry: the targets (not used), the attacker. Exit: two tasks more.
 */
void StartDragonDive(s32 targets, s32 attacker)
{
    ShownEffectTask *task;
    SVECTOR *stand;

    StartEffectTask(DragonDivePacketBufferTask);
    EffectTexturesLoad(dragon_dive_textures, 0, 0, 0);
    task = START_TASK(DirectDragonDiveTask);
    task->valueF = attacker;
    task->valueC = battleModels[attacker].turnY;
    stand = &battleModels[attacker].place;
    task->place.vx = stand->vx;
    task->place.vy = stand->vy;
    task->place.vz = stand->vz;
}
