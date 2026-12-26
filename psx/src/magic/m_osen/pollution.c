/* The attack that pollutes all targets: slime flies over to them, a dirty light covers the picture, and explosions and sparks follow. */
#include "../effect_more.h"

/* An animation whose length is read as a whole word. */
typedef struct {
    u8 unk00[4];
    s32 frames;                 /* 04 */
} SpriteSequence;

#define TARGETS 10
#define SLIME_FRAMES 35
#define RIBBON_PIECES 8
#define RIBBON_HALF 63                  /* half of the ribbon's width and height, before it is made eight times as large */
#define MOUTH_PART(actor) (battleModels[actor].unk02C[8])

extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];

extern u8 pollution_textures[];
extern s32 pollution_explosion_frames;                  /* the lengths of two animations */
extern s32 pollution_spark_frames;
extern SpriteSequence pollution_slime_animation;
extern SpriteFrameRequest pollution_explosion_request;
extern SpriteFrameRequest pollution_spark_request;
extern TintedSpriteRequest pollution_screen_request;
extern s16 pollution_screen_light;
extern TintedSpriteRequest pollution_slime_request;
extern s16 pollution_backdrop_fade;
extern VECTOR pollution_backdrop_scale;
extern ModelDrawRequest pollution_backdrop_request;
extern void *pollution_packets;
extern s32 pollution_targets;

extern s32 ratan2(s32 y, s32 x);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern s32 StartDrawTask(void (*task)(void));
extern void ChangeTexturePage(u32 *order, s32 page);

extern void PollutionPacketBufferTask(void);
extern MATRIX *PlacePollutionScreenPicture(SVECTOR *place, SVECTOR *turn, s16 size);

/*
 * @routine m_osen 801B008C DrawPollutionExplosion
 * WHAT IT DOES: Draws one explosion at a target until its animation ends.
 * HOW: A sprite that faces the camera, only drawn in front of it. Before that a command for the way of mixing is put behind what the order has at
 *      a quarter of its depth: the entry itself is handed on, not its address.
 * Entry: nothing; the running task has the place and counts the frames. Exit: the effect's packet pointer moves on.
 */
void DrawPollutionExplosion(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceScaledBillboard(&task->place, 0x2000, 0);
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], 0x20);
        pollution_explosion_request.frame = task->frame;
        pollution_packets = DrawEffectSpriteFrame(&pollution_explosion_request, battle_frame->depths, 12, pollution_packets);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == pollution_explosion_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B0174 DrawPollutionSpark
 * WHAT IT DOES: Draws one spark at a target until its animation ends.
 * HOW: A sprite that faces the camera and does not move.
 * Entry: nothing; the running draw task has the place and counts the frames. Exit: the packet pointer moves on.
 */
void DrawPollutionSpark(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x1000, 0);
    pollution_spark_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&pollution_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == pollution_spark_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B02DC DrawPollutionScreenPicture
 * WHAT IT DOES: Draws a picture that turns in front of the whole view, for 60 frames.
 * HOW: It lies in the camera's space and turns by 16 in every frame. It gets brighter for 16 frames and darker in the last 15.
 * Entry: nothing; the running task has the place and the turn and counts the frames. Exit: the effect's packet pointer moves on.
 */
void DrawPollutionScreenPicture(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlacePollutionScreenPicture(&task->place, &task->step, 0x1000);
    pollution_screen_request.colour.r = pollution_screen_request.colour.g = pollution_screen_request.colour.b = pollution_screen_light * 6;
    pollution_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollution_screen_request, battle_frame->depths, 12, pollution_packets);
    if (!battle_paused) {
        task->step.vz += 16;
        if (task->frame < 16) {
            pollution_screen_light++;
        }
        if (task->frame > 44) {
            pollution_screen_light--;
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B040C DrawPollutionRibbon
 * WHAT IT DOES: Draws a ribbon that waves to the sides, in eight pieces from top to bottom.
 * HOW: A sine gives the place of each edge. The pieces show the right half of a texture one below the other. The matrix has to be set before.
 * Entry: how far the ribbon goes to the side, the angle of its first edge, what each edge adds to it, the brightness. Exit: the effect's packet
 *        pointer moves on.
 */
void DrawPollutionRibbon(s16 swing, s16 angle, s16 step, s16 brightness)
{
    SVECTOR corner0;
    SVECTOR corner1;
    SVECTOR corner2;
    SVECTOR corner3;
    s32 cue;
    s32 flag;
    u16 palette;
    u16 texturePage;
    u32 colour;
    POLY_FT4 *quad;
    s32 depth;
    s16 upper;
    s16 lower;
    s16 i;

    colour = brightness << 16 | 0x2E000000 | brightness << 8 | brightness;
    texturePage = GetTPage(0, 2, 896, 0);
    palette = GetClut(128, 483);
    quad = pollution_packets;
    for (i = 0; i < RIBBON_PIECES; i++) {
        upper = rsin(angle + i * step) * swing >> 12;
        lower = rsin(angle + (i + 1) * step) * swing >> 12;
        corner0.vx = upper - RIBBON_HALF;
        corner1.vx = upper + RIBBON_HALF;
        corner2.vx = lower - RIBBON_HALF;
        corner3.vx = lower + RIBBON_HALF;
        corner0.vy = corner1.vy = i * 127 / RIBBON_PIECES - RIBBON_HALF;
        corner2.vy = corner3.vy = (i + 1) * 127 / RIBBON_PIECES - RIBBON_HALF;
        corner0.vx <<= 3;
        corner1.vx <<= 3;
        corner2.vx <<= 3;
        corner3.vx <<= 3;
        corner0.vy <<= 3;
        corner1.vy <<= 3;
        corner2.vy <<= 3;
        corner3.vy <<= 3;
        corner0.vz = corner1.vz = corner2.vz = corner3.vz = 0;
        depth = RotTransPers4(&corner0, &corner1, &corner2, &corner3, (u32 *)&quad->x0, (u32 *)&quad->x1, (u32 *)&quad->x2, (u32 *)&quad->x3,
                              &cue, &flag);
        if (depth > 0) {
            quad->tag = 0x09000000;
            setColour0(quad, colour);
            quad->u0 = quad->u2 = 128;
            quad->u1 = quad->u3 = 255;
            quad->v0 = quad->v1 = i * 127 / RIBBON_PIECES;
            quad->v2 = quad->v3 = (i + 1) * 127 / RIBBON_PIECES;
            quad->tpage = texturePage;
            quad->clut = palette;
            addPrim(&battle_frame->depths[depth >> 2], quad);
            quad++;
        }
    }
    pollution_packets = quad;
}

/*
 * @routine m_osen 801B0718 DrawPollutionSlime
 * WHAT IT DOES: Draws one drop of slime on its way to the targets, for 35 frames.
 * HOW: A waving ribbon and an animated sprite at the same place, that goes dark in the last eight frames.
 * Entry: nothing; the running task has the place, the step and the ribbon's angle in stepD, and counts the frames. Exit: the effect's packet
 *        pointer moves on.
 */
void DrawPollutionSlime(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s16 brightness;

    task = &effect_tasks[current_effect_task];
    brightness = task->frame < SLIME_FRAMES - 8 ? 8 : SLIME_FRAMES - task->frame;
    matrix = PlaceScaledBillboard(&task->place, 0x1800, 0);
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], 0x20);
        DrawPollutionRibbon(8, task->stepD, 800, brightness * 4);
    }
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    pollution_slime_request.frame = task->frame % pollution_slime_animation.frames;
    pollution_slime_request.colour.r = pollution_slime_request.colour.g = pollution_slime_request.colour.b = brightness * 12;
    pollution_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&pollution_slime_request, battle_frame->depths, 12, pollution_packets);
    task->stepD += 0x100;
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == SLIME_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B08F0 DrawPollutionBackdrop
 * WHAT IT DOES: Draws a model far in front of the camera behind the explosions, for 50 frames.
 * HOW: It lies in the camera's space, turns and grows upwards. The middle of the view is put to (160, 100) for it and back again. A count that
 *      goes up in the first eight frames and down in the last seven gives its fade.
 * Entry: nothing; the running task counts the frames. Exit: the effect's packet pointer moves on.
 */
void DrawPollutionBackdrop(void)
{
    MATRIX matrix;
    MATRIX unused;
    SVECTOR turn;
    s32 x;
    s32 y;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    ReadGeomOffset(&x, &y);
    SetGeomOffset(160, 100);
    pollution_backdrop_scale.vy = task->frame * 300 + 0x2000;
    turn.vx = 0x400;
    turn.vy = task->frame << 4;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &pollution_backdrop_scale);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 8000;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    pollution_backdrop_request.fade = pollution_backdrop_fade << 4;
    pollution_packets = DrawEffectModel(&pollution_backdrop_request, battle_frame->depths, 12, pollution_packets);
    SetGeomOffset(x, y);
    if (!battle_paused) {
        if (task->frame < 8) {
            pollution_backdrop_fade++;
        }
        if (task->frame > 42) {
            pollution_backdrop_fade--;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B0AA0 RunPollutionEffect
 * WHAT IT DOES: The timetable of the attack.
 * HOW: In each of the first twelve frames a drop of slime starts from the attacker's mouth, with a way to the targets' middle that is bent by 80 to
 *      a side taken by chance. In the frames 31 to 39 every target gets an explosion and a spark in each. The two pictures before the camera
 *      start at frame 30, and the battle hears of all the hits at 80.
 * Entry: nothing; the running task has the attacker's mouth as its place, the targets' middle in step and counts the frames. Exit: the tasks it
 *        starts.
 */
void RunPollutionEffect(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 12) {
            made = &effect_tasks[StartEffectTask(DrawPollutionSlime)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            angle = rand() & 0xFFF;
            way.vx = rcos(angle) * 80 >> 12;
            way.vy = rsin(angle) * 80 >> 12;
            way.vz = 0;
            turn.vx = turn.vz = 0;
            turn.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&way, &way, &flag);
            made->step.vx = (task->step.vx - task->place.vx) / 30 + way.vx;
            made->step.vy = (task->step.vy - task->place.vy) / 30 + way.vy;
            made->step.vz = (task->step.vz - task->place.vz) / 30 + way.vz;
            made->stepD = 50;
        }
        if (task->frame > 30 && task->frame < 40) {
            for (i = 0; i < TARGETS; i++) {
                if (pollution_targets >> i & 1) {
                    made = &effect_tasks[StartEffectTask(DrawPollutionExplosion)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                    made->place.vx += rand() % 800 - 400;
                    made->place.vy += rand() % 800 - 400;
                    made->place.vz += rand() % 800 - 400;
                    made = &drawTasks[StartDrawTask(DrawPollutionSpark)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                    made->place.vx += rand() % 1200 - 600;
                    made->place.vy += rand() % 1200 - 600;
                    made->place.vz += rand() % 1200 - 600;
                }
            }
        }
        if (task->frame == 30) {
            made = &effect_tasks[StartEffectTask(DrawPollutionScreenPicture)];
            made->place.vx = 0;
            made->place.vy = 0;
            made->place.vz = 2000;
            made->step.vx = made->step.vy = made->step.vz = 0;
        }
        if (task->frame == 30) {
            StartEffectTask(DrawPollutionBackdrop);
        }
        if (task->frame == 80) {
            for (i = 0; i < TARGETS; i++) {
                if (pollution_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_osen 801B100C StartPollutionTask
 * WHAT IT DOES: Starts the attack on all its targets at once.
 * HOW: Its task gets the attacker's mouth and the middle of the targets.
 * Entry: the targets as a set of bits, the attacker. Exit: the targets are kept in a global.
 */
void StartPollutionTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(PollutionPacketBufferTask);
    pollution_targets = targets;
    EffectTexturesLoad(pollution_textures, 0, 0, 0);
    PlayBattleSoundAtActor(186, attacker, 0);
    task = &effect_tasks[StartEffectTask(RunPollutionEffect)];
    GetActorBonePosition(attacker, MOUTH_PART(attacker), &task->place);
    GetTargetsCentre(targets, &task->step);
}
