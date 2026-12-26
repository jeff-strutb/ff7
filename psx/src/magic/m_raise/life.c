/* Life and the reviving of an enemy: a creature flies up from the target while sparks and glints fall. The four ways into the program are here too.
 * */
#include "revival.h"

/* The palette of the second form's sparks. */
#define SECOND_FORM_PALETTE 0x7947

/* The size of a spark of size 1, with 12 bits of fraction. */
#define SPARK_SCALE 0x22AA

extern SpriteRectRequest life_spark_request;
extern SpriteRectRequest life_glint_request;

extern void StartLifeScene(s32 targets, s32 caster);
extern void StartLife2Scene(s32 targets, s32 caster);

/*
 * @routine m_raise 801B0054 StartLifeEffect
 * WHAT IT DOES: Starts Life.
 * HOW: The first form of the first effect.
 * Entry: targets, caster. Exit: the program's data for the battle.
 */
u8 *StartLifeEffect(s32 targets, s32 caster)
{
    revive_second_form = 0;
    StartLifeScene(targets, caster);
    return life_battle_data;
}

/*
 * @routine m_raise 801B0084 StartLife2Effect
 * WHAT IT DOES: Starts Life 2.
 * HOW: The first form of the second effect.
 * Entry: targets, caster. Exit: the program's data for the battle.
 */
u8 *StartLife2Effect(s32 targets, s32 caster)
{
    revive_second_form = 0;
    StartLife2Scene(targets, caster);
    return life_battle_data;
}

/*
 * @routine m_raise 801B00B4 StartAngelWhisperEffect
 * WHAT IT DOES: Starts Angel Whisper.
 * HOW: The second form of the second effect; with one target its light comes from above.
 * Entry: targets, caster. Exit: the program's data for the battle.
 */
u8 *StartAngelWhisperEffect(s32 targets, s32 caster)
{
    revive_second_form = 1;
    StartLife2Scene(targets, caster);
    return life_battle_data;
}

/*
 * @routine m_raise 801B00E8 StartEnemyReviveEffect
 * WHAT IT DOES: Starts the reviving that an enemy uses.
 * HOW: The second form of the first effect, which has other colours.
 * Entry: targets, caster. Exit: the program's data for the battle.
 */
u8 *StartEnemyReviveEffect(s32 targets, s32 caster)
{
    revive_second_form = 1;
    StartLifeScene(targets, caster);
    return life_battle_data;
}

/*
 * @routine m_raise 801B011C RunLifeSpark
 * WHAT IT DOES: Draws one spark of the ring and moves it on.
 * HOW: A new picture every second frame. It is thrown up and falls faster and faster; it ends after 14 frames or at the ground.
 * Entry: nothing; the running task holds place, step, the size in valueC and the pull down in valueD. Exit: the packet pointer moves on.
 */
void RunLifeSpark(void)
{
    MovingEffectTask *spark;

    if (revive_second_form) {
        life_spark_request.palette = SECOND_FORM_PALETTE;
    }
    spark = &effect_tasks[current_effect_task];
    life_spark_request.u = (spark->frame >> 1) * 32;
    PlaceScaledBillboard(&spark->place, spark->valueC, -(spark->valueC >> 4));
    DRAW_SPRITE_RECT(&life_spark_request, revive_packets);
    if (spark->frame >= 14) {
        spark->state = -1;
    }
    if (spark->place.vy > 0) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->step.vy += spark->valueD;
        spark->valueD -= spark->valueD >> 4;
        spark->frame++;
    }
}

/*
 * @routine m_raise 801B0270 RunLifeGlint
 * WHAT IT DOES: Draws one falling glint and moves it on.
 * HOW: Eight pictures, one for each frame. It falls more and more slowly and ends after 10 frames.
 * Entry: nothing; the running task holds the place, the size in stepY and the way down in valueB. Exit: the packet pointer moves on.
 */
void RunLifeGlint(void)
{
    ShownEffectTask *glint;

    if (revive_second_form) {
        life_glint_request.palette = SECOND_FORM_PALETTE;
    }
    glint = RUNNING_TASK;
    life_glint_request.u = (glint->frame & 7) * 32;
    PlaceScaledBillboard(&glint->place, glint->stepY, -(glint->stepY >> 4));
    DRAW_SPRITE_RECT(&life_glint_request, revive_packets);
    if (glint->frame >= 10) {
        glint->state = -1;
    }
    if (!battle_paused) {
        glint->place.vy += glint->valueB;
        glint->valueB -= glint->valueB >> 3;
        glint->frame++;
    }
}

/*
 * @routine m_raise 801B037C RunLifeCreature
 * WHAT IT DOES: Runs the creature of Life.
 * HOW: Frame 1 tells the battle to show it, frame 32 to take it away. It goes one way for 15 frames and back again later. The targets are treated as
 *      hit in frame 40; the task ends after frame 45.
 * Entry: nothing; the running task holds the place, the turn in step.vx and the creature's step in valueC. Exit: nothing.
 */
void RunLifeCreature(void)
{
    MovingEffectTask *task;
    EffectMessage *message;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (task->frame == 1) {
        message = NewEffectMessage(1);
        *(SVECTOR *)&message->x = task->place;
        message->angle = task->step.vx;
    } else if (task->frame == 32) {
        NewEffectMessage(2);
    }
    if (task->frame > 1 && task->frame < 17) {
        battleModels[CREATURE].place.vy += task->valueC;
    }
    if (task->frame > 32 && task->frame < 48) {
        battleModels[CREATURE].place.vy -= task->valueC;
    }
    if (task->frame == 40) {
        for (i = 0; i < ACTORS; i++) {
            if (1 << i & revive_targets) {
                ShowTargetHit(i);
            }
        }
    }
    if (task->frame >= 45) {
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_raise 801B04F0 RunLifeSparkRing
 * WHAT IT DOES: Throws the sparks out in a ring.
 * HOW: 16 sparks a frame in frames 18 to 21. Each gets a random direction on the ground and a distance it covers in 16 frames, a throw upwards, and a
 *      pull down that grows with the height.
 * Entry: nothing; the running task holds the middle of the ring and its size in step.vy. Exit: nothing.
 */
void RunLifeSparkRing(void)
{
    VECTOR way;
    MovingEffectTask *ring;
    MovingEffectTask *spark;
    s32 scale;
    s32 amount;                 /* the way a spark goes, then its size */
    s32 i;

    ring = &effect_tasks[current_effect_task];
    if (ring->frame >= 18 && ring->frame <= 21) {
        scale = SPARK_SCALE;
        for (i = 0; i < 16; i++) {
            spark = &effect_tasks[StartEffectTask(RunLifeSpark)];
            spark->place = ring->place;
            way.vx = rand() % 0x1000 - 0x800;
            way.vy = 0;
            way.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&way, &way);
            amount = ring->step.vy + rand() % 448;
            spark->step.vx = spark->place.vx + (amount * way.vx >> 12);
            spark->step.vy = 0;
            spark->step.vz = spark->place.vz + (amount * way.vz >> 12);
            spark->step.vx = (spark->step.vx - spark->place.vx) / 16;
            spark->step.vy = -(rand() % 60 + 250);
            spark->step.vz = (spark->step.vz - spark->place.vz) / 16;
            amount = rand() % 0xC00 + 0xA00;
            spark->valueC = scale * amount >> 12;
            spark->valueD = -spark->place.vy / 24;
        }
    }
    if (ring->frame >= 45) {
        ring->state = -1;
    }
    ring->frame++;
}

/*
 * @routine m_raise 801B07A4 RunLifeGlintShower
 * WHAT IT DOES: Lets glints fall over one target.
 * HOW: Two a frame in frames 18 to 28, each at a random place in a square round the target, above it, with a size and a speed of its own.
 * Entry: nothing; the running task holds the place, half the square's side in stepY and the whole side in stepZ. Exit: nothing.
 */
void RunLifeGlintShower(void)
{
    ShownEffectTask *shower;
    ShownEffectTask *glint;
    s32 size;
    s32 scale;
    s32 i;

    shower = RUNNING_TASK;
    if (shower->frame >= 18 && shower->frame <= 28) {
        scale = SPARK_SCALE;
        for (i = 0; i < 2; i++) {
            glint = START_TASK(RunLifeGlint);
            size = rand() % 0xC00 + 0xA00;
            glint->place.vx = shower->place.vx + rand() % shower->stepZ - shower->stepY;
            glint->place.vy = shower->place.vy + rand() % 100 - 300;
            glint->place.vz = shower->place.vz + rand() % shower->stepZ - shower->stepY;
            glint->stepY = scale * size >> 12;
            glint->valueB = shower->stepY / 6 + rand() % 100;
        }
    }
    if (shower->frame >= 45) {
        shower->state = -1;
    }
    shower->frame++;
}

/*
 * @routine m_raise 801B09FC SetUpLifeScene
 * WHAT IT DOES: Sets up the scene of Life.
 * HOW: Counts the targets. Over one target the creature stands above its head and glints fall round it; with more it stands over their middle and a
 *      ring of sparks is thrown out. The creature starts lower by 672 and faces away from the caster. The task ends at once.
 * Entry: nothing; the targets and the caster are in globals. Exit: nothing.
 */
void SetUpLifeScene(void)
{
    SVECTOR head;
    MovingEffectTask *creature;
    ShownEffectTask *lights;
    s32 only;
    s32 count;
    s32 i;
    s32 radius;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & revive_targets) {
            count++;
            if (count == 1) {
                only = i;
            }
        }
    }
    creature = &effect_tasks[current_effect_task];
    creature->state = -1;
    creature = &effect_tasks[StartEffectTask(RunLifeCreature)];
    if (count == 1) {
        GetActorBonePosition(only, battleModels[only].centerPart, &creature->place);
        GetActorBonePosition(only, battleModels[only].attachPart10, &head);
        creature->place.vy = head.vy - 448;
        radius = battleModels[only].bodyRadius + 224;
        if (radius > 950) {
            radius = 950;
        }
        lights = START_TASK(RunLifeGlintShower);
        lights->place = creature->place;
        lights->stepY = radius;
        lights->stepZ = radius * 2;
    } else {
        GetTargetsCentre(revive_targets, &creature->place);
        creature->place.vy = -1568;
        radius = 2688;
        lights = START_TASK(RunLifeSparkRing);
        lights->place = creature->place;
        lights->stepY = radius;
    }
    creature->place.vy -= 672;
    creature->step.vx = (battleModels[revive_caster].turn.vy + 0x800) & 0xFFF;
    creature->valueC = 42;
}

/*
 * @routine m_raise 801B0C3C StartLifeScene
 * WHAT IT DOES: Starts the scene of Life.
 * HOW: Starts the task that changes the packet buffer and the one that sets the scene up, keeps targets and caster, and plays the sound.
 * Entry: targets, caster. Exit: the packet task, targets and caster in globals.
 */
void StartLifeScene(s32 targets, s32 caster)
{
    revive_packet_task = &effect_tasks[StartEffectTask(RevivePacketBufferTask)];
    StartEffectTask(SetUpLifeScene);
    revive_targets = targets;
    revive_caster = caster;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 382);
}
