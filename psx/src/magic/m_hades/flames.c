/* The four flames that light up round the place where the summon Hades comes. */
#include "hades.h"

#define FLAMES 4
#define FLAME_PICTURES 8
#define FLAME_LIGHT 80
#define FLAME_SCALE 7200
#define GLOW_SCALE 0x2000
#define GLOW_SIDEWAYS 0
#define GLOW_UP 50

extern s32 flame_glow_speeds[FLAMES];
extern s32 flame_angles[FLAMES];
extern s32 flame_lengths[FLAMES];
extern TintedSpriteRequest flame_sprite;
extern MATRIX flame_glow_scale;
extern s32 flame_starts[FLAMES];

/*
 * @routine m_hades 801B4798 RunHadesFlame
 * WHAT IT DOES: A task that burns one flame with its glow.
 * HOW: The flame stands 2600 from the middle at an angle of its own. It is the same sprite twice, half a turn of its
 *      pictures apart, each mirrored by chance whenever it begins again. Both are brought nearer to the camera. The glow is a
 *      model whose light goes up and down along a sine. All of them come up and go away within eight frames.
 * Entry: nothing; the running task holds the two mirrorings (valueC, stepC), the first picture (valueD), the glow's angle
 *        (stepD) and which flame it is (valueE). Exit: the task ends with the summon.
 */
void RunHadesFlame(void)
{
    SVECTOR turn;
    SVECTOR arm;
    MATRIX placed;
    MATRIX view;
    VECTOR scale;
    VECTOR direction;
    ShownEffectTask *task;
    ModelDrawRequest *glow;
    s32 which;
    u8 light;
    s32 size;                   /* of the flame, then other things of a moment */
    s32 rest;

    task = RUNNING_TASK;
    which = task->valueE;
    turn.vx = 0;
    turn.vy = flame_angles[which];
    turn.vz = 0;
    RotMatrix(&turn, &placed);
    arm.vx = 0;
    arm.vy = -200;
    arm.vz = -2600;
    ApplyMatrix(&placed, &arm, (VECTOR *)placed.t);
    CompMatrix(&summon_view, &ground_matrix, &view);
    CompMatrix(&view, &placed, &placed);
    flame_sprite.frame = (task->frame + task->valueD) % FLAME_PICTURES;
    if (task->frame < 8) {
        light = task->frame * 10;
    } else if (task->frame >= flame_lengths[which] - 8) {
        light = FLAME_LIGHT - (task->frame - (flame_lengths[which] - 8)) * 10;
    } else {
        light = FLAME_LIGHT;
    }
    flame_sprite.colour.r = flame_sprite.colour.g = flame_sprite.colour.b = light;
    size = FLAME_SCALE;
    scale.vx = scale.vy = scale.vz = size;
    turn.vx = 0;
    turn.vy = task->valueC * 0x800;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &placed);
    ScaleMatrix(&placed, &scale);
    SetRotMatrix(&placed);
    VectorNormal((VECTOR *)placed.t, &direction);
    size = -(size >> 3);
    view.t[0] = placed.t[0] + (size * direction.vx >> 12);
    view.t[1] = placed.t[1] + (size * direction.vy >> 12);
    view.t[2] = placed.t[2] + (size * direction.vz >> 12);
    SetTransMatrix(&view);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flame_sprite, battle_frame->depths, 12, battle_packet_pointer);
    flame_sprite.frame = (flame_sprite.frame + 4) % FLAME_PICTURES;
    turn.vy = task->stepC * 0x800;
    RotMatrixYXZ(&turn, &placed);
    ScaleMatrix(&placed, &scale);
    SetRotMatrix(&placed);
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&flame_sprite, battle_frame->depths, 12, battle_packet_pointer);
    glow = FAST_MODEL_REQUEST;
    glow->model = glow_model;
    glow->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    glow->textureScroll = 0;
    glow->fade = 0x1000 - light * 32;
    glow->texturePage = 0;
    glow->palette = 0;
    size = rsin(task->stepD);
    if (size < 0) {
        size = -size;
    }
    size += 0x300;
    if (size > 0x1000) {
        size = 0x1000;
    }
    rest = 0x1000 - glow->fade;
    glow->fade = 0x1000 - (size * rest >> 12);
    if (glow->fade < 0) {
        glow->fade = 0;
    }
    if (glow->fade > 0x1000) {
        glow->fade = 0x1000;
    }
    size = GLOW_SCALE;
    flame_glow_scale.m[0][0] = flame_glow_scale.m[1][1] = flame_glow_scale.m[2][2] = size;
    SetRotMatrix(&flame_glow_scale);
    view.t[0] += GLOW_SIDEWAYS;
    view.t[1] -= GLOW_UP;
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(glow, battle_frame->depths, 12, battle_packet_pointer);
    if (summon_over < 0) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (flame_sprite.frame == 0) {
            task->stepC = rand() % 2;
        }
        if (flame_sprite.frame == 4) {
            task->valueC = rand() % 2;
        }
        task->stepD += flame_glow_speeds[which];
        task->frame++;
    }
}

/*
 * @routine m_hades 801B4CAC StartHadesFlames
 * WHAT IT DOES: A task that lights the four flames, each at its own time.
 * HOW: A flame gets its first picture, its mirrorings and the start of its glow by chance.
 * Entry: nothing; the running task. Exit: the task ends with the start of the last flame.
 */
void StartHadesFlames(void)
{
    ShownEffectTask *task;
    ShownEffectTask *flame;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        for (i = 0; i < FLAMES; i++) {
            if (task->frame == flame_starts[i]) {
                flame = START_TASK(RunHadesFlame);
                flame->valueC = rand() % 2;
                flame->stepC = flame->valueC ^ 1;
                flame->valueD = rand() % FLAME_PICTURES;
                flame->stepD = rand() % 4 * 1024;
                flame->valueE = i;
            }
        }
        if (task->frame >= flame_starts[3]) {
            task->state = -1;
        }
        task->frame++;
    }
}
