/* The enemy skill Chocobuckle: a creature runs at one target in jumps, hits it from above and is thrown off, spinning. Dust rises where it lands. */
#include "creature.h"

#define MOST_TASKS 96
#define FULL_LIGHT 104
#define FULL_SIZE 0x1000

/* What the creature does. */
#define COMING_DOWN 1
#define JUMPING 2
#define LAST_JUMP 3
#define THROWN_OFF 4
#define DONE 5
#define ENDED 6

/* The creature. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 fall;                   /* 12: how much faster it falls in each frame */
    s16 turn;                   /* 14 */
    s16 unk16;                  /* 16 */
    s16 dustReach;              /* 18 */
    s16 sink;                   /* 1A: how far it goes down in each frame at first */
    s16 phase;                  /* 1C: what it does */
    s16 hitFrame;               /* 1E: counts from the hit on, 99 before it */
} JumpingCreatureTask;

extern s16 model_faces_read;

extern VECTOR chocobuckle_forward;
extern VECTOR chocobuckle_creature_forward;
extern SVECTOR chocobuckle_target_place;
extern SVECTOR chocobuckle_spin;
extern s32 chocobuckle_run_speed;
extern VECTOR chocobuckle_way;

/*
 * @routine m_conf 801B04C0 ChocobuckleStart
 * WHAT IT DOES: Starts the enemy skill Chocobuckle.
 * HOW: The common start with 1 for the kind.
 * Entry: targets as bits, attacker. Exit: the creature's data for the battle.
 */
s32 *ChocobuckleStart(s32 targets, s32 attacker)
{
    ConfusionOrChocobuckleStart(targets, attacker, 1);
    return confusion_creature_data;
}

/*
 * @routine m_conf 801B04E8 DrawChocobuckleDust
 * WHAT IT DOES: Draws one puff of the dust where the creature lands and moves it on.
 * HOW: An animated sprite that faces the camera, one picture for each frame, a little nearer than it is. It moves along the ground only and ends
 *      after its 12 pictures.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void DrawChocobuckleDust(void)
{
    PictureTask *puff;

    puff = (PictureTask *)RUNNING;
    chocobuckle_dust_request.frame = puff->frame;
    PlaceScaledBillboard(&puff->place, puff->size, -(puff->size >> 3));
    DRAW_SPRITE(&chocobuckle_dust_request, confusion_packet_pointer);
    if (puff->frame >= 11) {
        puff->state = -1;
    }
    if (!battle_paused) {
        puff->place.vx += puff->stepX;
        puff->place.vz += puff->stepZ;
        puff->frame++;
    }
}

/*
 * @routine m_conf 801B05D0 StartChocobuckleDust
 * WHAT IT DOES: Throws up the dust where the creature lands.
 * HOW: Waits one frame and starts 22 puffs, each in a direction by chance along the ground and with a size by chance. It stops early when 96 effect
 *      tasks are running.
 * Entry: nothing; the running task holds the place, the reach and the size. Exit: the puffs run as tasks.
 */
void StartChocobuckleDust(void)
{
    VECTOR way;
    ScatterTask *dust;
    PictureTask *puff;
    s32 amount;
    s32 size;
    s32 i;

    dust = (ScatterTask *)RUNNING;
    if (dust->frame < 1) {
        dust->frame++;
    } else {
        size = dust->size;
        for (i = 0; i < 22; i++) {
            if (effect_task_count >= MOST_TASKS) {
                break;
            }
            puff = (PictureTask *)START(DrawChocobuckleDust);
            puff->place = dust->place;
            puff->place.vy -= 60;
            way.vx = rand() % 0x1000 - 0x800;
            way.vy = 0;
            way.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&way, &way);
            amount = dust->reach + rand() % 448;
            puff->stepX = (amount * way.vx >> 12) / 12;
            puff->stepY = 0;
            puff->stepZ = (amount * way.vz >> 12) / 12;
            amount = rand() % 0x800 + 0xA00;
            puff->size = size * amount >> 12;
        }
        dust->state = -1;
        dust->frame++;
    }
}

/*
 * @routine m_conf 801B0800 DrawChocobuckleBurst
 * WHAT IT DOES: Draws one of the pictures that burst out at the hit and moves it on.
 * HOW: A sprite that faces the camera. It gets bright in 6 frames and dark from frame 12 on, and in one of every four frames it is twice as bright.
 *      It falls and bounces at the ground. It ends after 20 frames.
 * Entry: nothing; the running task is the picture. Exit: the packet pointer moves on.
 */
void DrawChocobuckleBurst(void)
{
    PictureTask *picture;
    u8 light;

    picture = (PictureTask *)RUNNING;
    PlaceScaledBillboard(&picture->place, picture->size, -(picture->size >> 3));
    if (picture->frame < 6) {
        light = picture->frame * 17;
    } else if (picture->frame >= 12) {
        light = FULL_LIGHT - (picture->frame - 12) * 13;
    } else {
        light = FULL_LIGHT;
    }
    if (picture->frame % 4 == picture->flicker) {
        light <<= 1;
    }
    chocobuckle_burst_request.colour.r = chocobuckle_burst_request.colour.g = chocobuckle_burst_request.colour.b = light;
    DRAW_SPRITE(&chocobuckle_burst_request, confusion_packet_pointer);
    if (picture->frame >= 20) {
        picture->state = -1;
    }
    if (!battle_paused) {
        picture->place.vx += picture->stepX;
        picture->place.vy += picture->stepY;
        picture->place.vz += picture->stepZ;
        picture->stepY += picture->fall;
        picture->fall -= picture->fall >> 4;
        picture->turn += picture->turnStep;
        if (picture->place.vy >= 0) {
            picture->stepY = -(rand() % 300 + 40);
            picture->fall += rand() % 50;
        }
        picture->frame++;
    }
}

/*
 * @routine m_conf 801B0A40 StartChocobuckleBurst
 * WHAT IT DOES: Lets pictures burst out at the hit.
 * HOW: Waits one frame and starts 24, each with a direction, a height, a size and a fall by chance. It stops early when 96 effect tasks are running.
 * Entry: nothing; the running task holds the place, the reach and the size. Exit: the pictures run as tasks.
 */
void StartChocobuckleBurst(void)
{
    VECTOR way;
    ScatterTask *burst;
    PictureTask *picture;
    s32 amount;
    s32 size;
    s32 i;

    burst = (ScatterTask *)RUNNING;
    if (burst->frame < 1) {
        burst->frame++;
    } else {
        size = burst->size;
        for (i = 0; i < 24; i++) {
            if (effect_task_count >= MOST_TASKS) {
                break;
            }
            picture = (PictureTask *)START(DrawChocobuckleBurst);
            picture->place = burst->place;
            way.vx = rand() % 0x1000 - 0x800;
            way.vy = 0;
            way.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&way, &way);
            amount = burst->reach + rand() % 672 + 224;
            picture->stepX = (amount * way.vx >> 12) / 10;
            picture->stepY = -(rand() % 380 + 60);
            picture->stepZ = (amount * way.vz >> 12) / 10;
            amount = rand() % 0xC00 + 0xA00;
            picture->size = size * amount >> 12;
            picture->flicker = rand() % 4;
            picture->fall = rand() % 72 + 28;
        }
        burst->state = -1;
        burst->frame++;
    }
}

/*
 * @routine m_conf 801B0EB4 CountChocobuckleFall
 * WHAT IT DOES: Counts how many frames a jump takes until it is down at a height.
 * HOW: Goes through the jump frame by frame as the creature does, 99 at most. The fall gets a sixteenth smaller each time.
 * Entry: height, speed, how much faster it falls, the height to reach. Exit: the frames.
 */
s32 CountChocobuckleFall(s32 height, s32 speed, s32 fall, s32 floor)
{
    s32 frames;

    height += speed;
    speed += fall;
    for (frames = 0; frames < 99; frames++) {
        height += speed;
        speed += fall;
        fall -= fall >> 4;
        if (height >= floor && speed > 0) {
            break;
        }
    }
    return frames;
}

/*
 * @routine m_conf 801B0F00 RunChocobuckle
 * WHAT IT DOES: Runs the creature from its coming to its going.
 * HOW: It sinks down for 17 frames and jumps towards the target, each jump faster than the last. When one jump is enough to reach the target, the
 *      last, high one is worked out to end there. At the hit it gets a spin, whose direction depends on the way it ran and the way it looked at
 *      first, and is thrown off in small jumps for 20 frames. The target is hit in the fifth of them. Dust rises whenever it touches the ground.
 * Entry: nothing; the running task is the creature. Exit: the creature's place and turn in the battle.
 */
void RunChocobuckle(void)
{
    VECTOR way;
    s32 spare[10];              /* never used; the original keeps room for it */
    JumpingCreatureTask *creature;
    ScatterTask *dust;
    EffectMessage *message;
    s32 frames;
    s32 speed;
    s32 number;

    creature = (JumpingCreatureTask *)RUNNING;
    switch (creature->phase) {
    case 0:
        message = NewEffectMessage(CREATURE_COMES);
        *(SVECTOR *)&message->x = creature->place;
        message->angle = creature->turn;
        creature->phase = COMING_DOWN;
        PlayEffectSound(EFFECT_SOUND, GetSoundPan(&creature->place), 417);
        break;
    case COMING_DOWN:
        creature->place.vy += creature->sink;
        if (creature->frame >= 17) {
            creature->stepX = chocobuckle_run_speed * chocobuckle_way.vx >> 12;
            creature->stepY = -300;
            creature->stepZ = chocobuckle_run_speed * chocobuckle_way.vz >> 12;
            creature->fall = 68;
            chocobuckle_run_speed += 20;
            creature->phase = JUMPING;
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&creature->place), 415);
        }
        break;
    case JUMPING:
        if (creature->place.vy < 0) {
            creature->place.vx += creature->stepX;
            creature->place.vy += creature->stepY;
            creature->place.vz += creature->stepZ;
            creature->stepY += creature->fall;
            creature->fall -= creature->fall >> 4;
            if (creature->place.vy > 0) {
                creature->place.vy = 0;
            }
        } else {
            if (chocobuckle_target == confusion_attacker) {
                GetActorBonePosition(chocobuckle_target, battleModels[chocobuckle_target].attachPart10, &chocobuckle_target_place);
            }
            frames = CountChocobuckleFall(0, -380, 96, 0);
            frames = frames * 2 * chocobuckle_run_speed;
            frames *= frames;
            way.vx = chocobuckle_target_place.vx - creature->place.vx;
            way.vy = 0;
            way.vz = chocobuckle_target_place.vz - creature->place.vz;
            number = VectorNormal(&way, &way);
            chocobuckle_way = way;
            if (number > frames) {
                creature->stepX = chocobuckle_run_speed * way.vx >> 12;
                creature->stepY = -380;
                creature->stepZ = chocobuckle_run_speed * way.vz >> 12;
                creature->fall = 96;
                creature->place.vy += creature->stepY;
                creature->stepY += creature->fall;
                chocobuckle_run_speed += 20;
                PlayEffectSound(EFFECT_SOUND, GetSoundPan(&creature->place), 153);
            } else {
                frames = CountChocobuckleFall(0, -1800, 220, chocobuckle_target_place.vy);
                if (frames == 0) {
                    frames = 1;
                }
                speed = SquareRoot0(number) / frames;
                if (speed <= 0) {
                    number = 2;         /* never read again */
                }
                creature->stepX = speed * way.vx >> 12;
                creature->stepY = -1800;
                creature->stepZ = speed * way.vz >> 12;
                creature->fall = 220;
                creature->place.vy += creature->stepY;
                creature->stepY += creature->fall;
                creature->phase = LAST_JUMP;
                PlayEffectSound(EFFECT_SOUND, GetSoundPan(&creature->place), 425);
            }
        }
        break;
    case LAST_JUMP:
        if (creature->place.vy < chocobuckle_target_place.vy || creature->stepY < 0) {
            creature->place.vx += creature->stepX;
            creature->place.vy += creature->stepY;
            creature->place.vz += creature->stepZ;
            creature->stepY += creature->fall;
            creature->fall -= creature->fall >> 4;
            if (creature->place.vy > chocobuckle_target_place.vy) {
                creature->place.vy = chocobuckle_target_place.vy;
            }
        } else {
            chocobuckle_spin.vx = rand() % 66 + 132;
            number = chocobuckle_way.vx * chocobuckle_creature_forward.vx + (chocobuckle_way.vy + chocobuckle_creature_forward.vy) + chocobuckle_way.vz * chocobuckle_creature_forward.vz;
            if (number < 0) {
                chocobuckle_spin.vx = -chocobuckle_spin.vx;
            }
            chocobuckle_spin.vz = (rand() % 24 + 48) * (rand() % 2 - 1);
            number = rand() % 80 + 160;
            creature->stepX = number * chocobuckle_way.vx >> 12;
            creature->stepY = -(rand() % 120 + 400);
            creature->stepZ = number * chocobuckle_way.vz >> 12;
            creature->fall = rand() % 40 + 70;
            creature->place.vy += creature->stepY;
            creature->stepY += creature->fall;
            creature->phase = THROWN_OFF;
            creature->hitFrame = 0;
        }
        break;
    case THROWN_OFF:
        if (creature->hitFrame < 20) {
            creature->place.vx += creature->stepX;
            creature->place.vy += creature->stepY;
            creature->place.vz += creature->stepZ;
            creature->stepY += creature->fall;
            creature->fall -= creature->fall >> 4;
            if (creature->place.vy > -160) {
                creature->place.vy = -160;
            }
        } else {
            creature->phase = DONE;
        }
        if (creature->hitFrame == 4) {
            NewEffectMessage(CREATURE_GOES);
            ShowTargetHit(chocobuckle_target);
        }
        if (creature->place.vy >= -160) {
            creature->stepY = -(rand() % 50 + 250);
            creature->fall = rand() % 30 + 50;
            creature->place.vy += creature->stepY;
            creature->stepY += creature->fall;
        }
        creature->hitFrame++;
        break;
    case DONE:
        creature->phase = ENDED;
        creature->state = -1;
        break;
    case ENDED:
        break;
    }
    battle_creature_place = creature->place;
    if (creature->hitFrame < 20) {
        battle_creature_turn_x += chocobuckle_spin.vx;
        battle_creature_turn_z += chocobuckle_spin.vz;
    }
    if (creature->place.vy >= 0) {
        dust = (ScatterTask *)START(StartChocobuckleDust);
        dust->place = creature->place;
        dust->reach = creature->dustReach;
        dust->size = 0x1555;
    }
    if (creature->hitFrame == 0) {
        dust = (ScatterTask *)START(StartChocobuckleBurst);
        dust->place = creature->place;
        dust->reach = creature->dustReach;
        dust->size = 0xAAA;
    }
    model_faces_read = chocobuckle_target_place.vy;
    creature->frame++;
}

/*
 * @routine m_conf 801B2350 SetUpChocobuckle
 * WHAT IT DOES: Sets Chocobuckle up: the creature above the attacker, the target's place and the way to it.
 * HOW: Only the first target counts. When the attacker is the target itself, the way is the one the attacker looks along. The way the creature
 *      looks is worked out in any case. The task ends itself.
 * Entry: nothing; targets and attacker in the effect's globals. Exit: the creature runs as a task; the target, its place, the way and the first
 *      speed.
 */
void SetUpChocobuckle(void)
{
    SVECTOR head;
    SVECTOR turn;
    MATRIX matrix;
    JumpingCreatureTask *creature;
    s32 count;
    s32 i;

    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (1 << i & confusion_targets) {
            count++;
            if (count == 1) {
                chocobuckle_target = i;
            }
        }
    }
    RUNNING->state = -1;
    creature = (JumpingCreatureTask *)START(RunChocobuckle);
    GetActorBonePosition(confusion_attacker, battleModels[confusion_attacker].centerPart, &creature->place);
    GetActorBonePosition(confusion_attacker, battleModels[confusion_attacker].attachPart10, &head);
    creature->place.vy = head.vy - 448;
    creature->place.vy -= 672;
    creature->turn = battleModels[confusion_attacker].turnY;
    creature->dustReach = 0x460;
    creature->sink = 42;
    creature->phase = 0;
    creature->hitFrame = 99;
    GetActorBonePosition(chocobuckle_target, battleModels[chocobuckle_target].attachPart10, &chocobuckle_target_place);
    if (chocobuckle_target_place.vy >= 0) {
        chocobuckle_target_place.vy = -100;
    }
    if (confusion_attacker != chocobuckle_target) {
        chocobuckle_way.vx = chocobuckle_target_place.vx - creature->place.vx;
        chocobuckle_way.vy = 0;
        chocobuckle_way.vz = chocobuckle_target_place.vz - creature->place.vz;
        VectorNormal(&chocobuckle_way, &chocobuckle_way);
    } else {
        turn.vx = 0;
        turn.vy = creature->turn;
        turn.vz = 0;
        RotMatrix(&turn, &matrix);
        ApplyMatrixLV(&matrix, &chocobuckle_forward, &chocobuckle_way);
    }
    chocobuckle_run_speed = 90;
    turn.vx = 0;
    turn.vy = creature->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &chocobuckle_creature_forward, &chocobuckle_creature_forward);
}
