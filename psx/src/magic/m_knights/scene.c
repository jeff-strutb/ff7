/* The summon Knights of the Round as a whole: what comes when, and its start. */
#include "knights.h"

/* The next knight's file goes to one of two places by turns. */
#define START_KNIGHT(run) \
    StartKnight(knight_file_places[next_knight_slot], &knights[next_knight_slot], (void (*)(void))run); \
    next_knight_slot ^= 1
#define LOAD_KNIGHT(number) LoadKnightsFile(number, knight_file_places[next_knight_slot])

typedef struct {
    s16 wait;                   /* 00: the frames before the sounds; -1 ends the task */
    s16 frame;                  /* 02 */
    s16 sounds[3];              /* 04: the last can be 0 */
    u8 unk0A[22];
} KnightSoundsTask;

extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern s16 stage_fade_level;
extern u8 stage_hide_flags;
extern MATRIX battle_camera_matrix;
extern s32 knights_textures[];
extern s32 *knight_file_places[2];
extern SVECTOR knights_space_turn;
extern s16 knights_camera_script[];
extern s32 next_knight_slot;
extern s32 tunnel_buffer_side;
extern u8 tunnel_buffers[2][0x5A00];
extern void *tunnel_packet_pointer;
extern s32 tunnel_sections_drawn;

extern void MagicNothing(SVECTOR *first, SVECTOR *second);
extern s32 StartDrawTask(void (*task)(void));
extern void EndSpecialActionTask(void);
extern void ImageQueueLoad(s32 *place, s32 *colours);
extern void EffectTexturesLoad(s32 *textures, s32 slot, s32 x, s32 y);
extern void FadeStageBrightness(s32 level, s32 frames);
extern void GetTargetsCentre(s32 targets, SVECTOR *center);
extern void PlayEffectSound(s32 slot, s32 pan, ...);

/*
 * @routine m_knights 801BD718 LoadKnightsFile
 * WHAT IT DOES: Asks the battle to load one of the summon's files.
 * HOW: Sends a message with the file's number and where it goes.
 * Entry: the number, the place. Exit: nothing.
 */
void LoadKnightsFile(s32 number, s32 *place)
{
    EffectMessage *message;

    message = NewEffectMessage(7);
    message->number = number;
    message->data = place;
}

/*
 * @routine m_knights 801BD758 PlayKnightSounds
 * WHAT IT DOES: Plays a knight's sounds after a wait.
 * HOW: The first two are played always, the third one only when it is given.
 * Entry: nothing; the running task holds the wait and the sounds. Exit: nothing.
 */
void PlayKnightSounds(void)
{
    KnightSoundsTask *task;

    task = (KnightSoundsTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == task->wait) {
            PlayEffectSound(40, 64, task->sounds[0]);
            PlayEffectSound(41, 64, task->sounds[1]);
            if (task->sounds[2]) {
                PlayEffectSound(42, 64, task->sounds[2]);
            }
            task->wait = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801BD7FC StartKnightSounds
 * WHAT IT DOES: Has two or three sounds played after a wait.
 * HOW: Takes a free task and gives it the wait and the sounds.
 * Entry: the frames to wait, the sounds; the last can be 0. Exit: nothing.
 */
void StartKnightSounds(s32 wait, s32 sound0, s32 sound1, s32 sound2)
{
    KnightSoundsTask *task;

    task = (KnightSoundsTask *)&effect_tasks[StartEffectTask(PlayKnightSounds)];
    task->wait = wait;
    task->sounds[0] = sound0;
    task->sounds[1] = sound1;
    task->sounds[2] = sound2;
}

/*
 * @routine m_knights 801BD870 RunKnightsScene
 * WHAT IT DOES: Runs the whole summon: starts each part in its frame.
 * HOW: First gives this frame its buffer for the tunnel and works out the summon's matrix. Then finds the part the frame is in, by taking off the
 *      length of one part after the other. Each knight's file is loaded while an earlier part is seen. At the end the battle's own
 *      camera is started again.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnightsScene(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 i;

    tunnel_sections_drawn = 0;
    tunnel_packet_pointer = tunnel_buffers[tunnel_buffer_side];
    tunnel_buffer_side ^= 1;
    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &knights_space, &knights_view);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 5) {  /* nothing yet */
        } else if ((frame -= 5) < 20) {  /* the ground breaks */
            if (frame == 10) {
                StartEffectTask(RunKnightsCrater);
                StartEffectTask(StartKnightsGroundBits);
                ForEachTarget(knights_targets, 0, 0, StartKnightsTargetTask);
                if (knights_moved_targets & ~knights_targets) {
                    ForEachTarget(knights_moved_targets & ~knights_targets, 0, 0, StartKnightsTargetTask);
                }
                StartKnightsShake(50, 0, 10, 30);
                PlayEffectSound(40, 64, 689);
                PlayEffectSound(41, 64, 690);
                PlayEffectSound(42, 64, 691);
            }
        } else if ((frame -= 20) < 30) {  /* the tube of light */
            if (!frame) {
                StartEffectTask(RunKnightsTube);
            }
        } else if ((frame -= 30) < 30) {  /* the stage goes black and is hidden */
            if (!frame) {
                stage_colour_red = stage_colour_green = stage_colour_blue = 0;
                FadeStageBrightness(0x1000, 30);
            }
            if (frame == 29) {
                stage_hide_flags |= 7;
                for (i = FIRST_ENEMY; i < TARGET_COUNT; i++) {
                    if (!(knights_moved_targets >> i & 1)) {
                        SHOWN_ACTOR_FLAGS(i) |= ACTOR_OUT_OF_SIGHT;
                    }
                }
            }
            if (!frame) {
                LoadKnightsFile(11, knights_textures);
            }
            if (frame == 28) {
                WaitForEffectLoad();
                EffectTexturesLoad(knights_textures, 0, 0, 0);
            }
        } else if ((frame -= 30) < 25) {  /* a flight */
            if (!frame) {
                StartEffectTask(StartKnightsFlight1);
                StartKnightSounds(20, 692, 693, 722);
            }
            if (frame == 1) {
                LOAD_KNIGHT(12);
            }
        } else if ((frame -= 25) < 5) {
        } else if ((frame -= 5) < 5) {  /* the first knight */
            if (!frame) {
                START_KNIGHT(RunKnight1);
            }
        } else if ((frame -= 5) < 49) {
            if (frame == 1) {
                LOAD_KNIGHT(13);
            }
        } else if ((frame -= 49) < 0) {
        } else if ((frame -= 0) < 32) {  /* the second knight */
            if (!frame) {
                START_KNIGHT(RunKnight2);
                StartKnightSounds(20, 694, 695, 0);
            }
        } else if ((frame -= 32) < 27) {  /* a flight */
            if (!frame) {
                StartEffectTask(StartKnightsFlight2);
            }
            if (frame == 1) {
                LOAD_KNIGHT(14);
            }
        } else if ((frame -= 27) < 33) {  /* the third knight */
            if (!frame) {
                START_KNIGHT(RunKnight3);
                StartKnightSounds(5, 696, 697, 723);
            }
        } else if ((frame -= 33) < 11) {
            if (frame == 1) {
                LOAD_KNIGHT(15);
            }
        } else if ((frame -= 11) < 34) {  /* the fourth knight */
            if (!frame) {
                START_KNIGHT(RunKnight4);
                StartKnightSounds(35, 698, 699, 0);
            }
        } else if ((frame -= 34) < 30) {  /* a flight */
            if (!frame) {
                StartEffectTask(StartKnightsFlight3);
            }
            if (frame == 1) {
                LOAD_KNIGHT(16);
            }
        } else if ((frame -= 30) < 0) {
        } else if ((frame -= 0) < 35) {  /* the fifth knight */
            if (!frame) {
                START_KNIGHT(RunKnight5);
                StartKnightSounds(0, 700, 701, 0);
            }
        } else if ((frame -= 35) < 16) {
            if (frame == 1) {
                LOAD_KNIGHT(17);
            }
        } else if ((frame -= 16) < 5) {  /* the sixth knight */
            if (!frame) {
                START_KNIGHT(RunKnight6);
                StartKnightSounds(0, 702, 703, 0);
            }
        } else if ((frame -= 5) < 37) {  /* a flight */
            if (!frame) {
                StartEffectTask(StartKnightsFlight4);
            }
            if (frame == 1) {
                LOAD_KNIGHT(18);
            }
        } else if ((frame -= 37) < 6) {  /* the seventh knight */
            if (!frame) {
                START_KNIGHT(RunKnight7);
                StartKnightSounds(0, 704, 705, 724);
            }
        } else if ((frame -= 6) < 58) {
            if (frame == 1) {
                LOAD_KNIGHT(19);
            }
        } else if ((frame -= 58) < 7) {  /* the eighth knight */
            if (!frame) {
                START_KNIGHT(RunKnight8);
                StartKnightSounds(10, 706, 707, 0);
            }
        } else if ((frame -= 7) < 36) {  /* a flight */
            if (!frame) {
                StartEffectTask(StartKnightsFlight5);
            }
            if (frame == 1) {
                LOAD_KNIGHT(20);
            }
        } else if ((frame -= 36) < 8) {  /* the ninth knight */
            if (!frame) {
                START_KNIGHT(RunKnight9);
                StartKnightSounds(0, 708, 709, 0);
            }
        } else if ((frame -= 8) < 108) {
            if (frame == 1) {
                LOAD_KNIGHT(21);
            }
            if (!frame) {
                StartEffectTask(StartKnightsFlight6);
            }
        } else if ((frame -= 108) < 0) {
        } else if ((frame -= 0) < 9) {  /* the tenth knight */
            if (!frame) {
                START_KNIGHT(RunKnight10);
                StartKnightSounds(15, 710, 711, 0);
            }
        } else if ((frame -= 9) < 57) {
            if (frame == 1) {
                LOAD_KNIGHT(22);
            }
            if (!frame) {
                StartEffectTask(StartKnightsFlight7);
            }
        } else if ((frame -= 57) < 0) {
        } else if ((frame -= 0) < 10) {  /* the eleventh knight */
            if (!frame) {
                START_KNIGHT(RunKnight11);
                StartKnightSounds(20, 712, 713, 0);
            }
        } else if ((frame -= 10) < 51) {
            if (frame == 1) {
                LOAD_KNIGHT(23);
            }
        } else if ((frame -= 51) < 0) {
        } else if ((frame -= 0) < 11) {  /* the twelfth knight */
            if (!frame) {
                START_KNIGHT(RunKnight12);
                StartKnightSounds(30, 714, 715, 0);
            }
        } else if ((frame -= 11) < 60) {
        } else if ((frame -= 60) < 15) {
            if (!frame) {
                PlayEffectSound(40, 64, 716);
                PlayEffectSound(41, 64, 717);
                PlayEffectSound(42, 64, 718);
            }
        } else if ((frame -= 15) < 15) {
        } else if ((frame -= 15) < 15) {
            if (frame == 1) {
                LOAD_KNIGHT(24);
            }
        } else if ((frame -= 15) < 48) {  /* the king */
            if (!frame) {
                START_KNIGHT(RunKnight13);
                StartKnightSounds(5, 719, 720, 721);
            }
        } else if ((frame -= 48) < 18) {
        } else if ((frame -= 18) < 54) {
        } else if ((frame -= 54) < 10) {
        } else if ((frame -= 10) < 5) {
        } else if ((frame -= 5) < 5) {
        } else if ((frame -= 5) < 5) {
        } else if ((frame -= 5) < 10) {  /* the stage comes back and the shell bursts */
            if (!frame) {
                stage_fade_level = 0;
                stage_hide_flags &= ~7;
                for (i = FIRST_ENEMY; i < TARGET_COUNT; i++) {
                    if (!(knights_moved_targets >> i & 1)) {
                        SHOWN_ACTOR_FLAGS(i) = (SHOWN_ACTOR_FLAGS(i) & ~ACTOR_OUT_OF_SIGHT) | (knights_actor_flags[i] & ACTOR_OUT_OF_SIGHT);
                    }
                }
                StartEffectTask(RunKnightsShell);
            }
        } else if ((frame -= 10) < 10) {
        } else if ((frame -= 10) < 10) {
        } else if ((frame -= 10) < 45) {
            if (frame == 10) {
                PlayEffectSound(40, 64, 728);
            }
        } else if ((frame -= 45) < 15) {  /* the battle's textures come back */
            if (frame == 1) {
                LoadKnightsFile(25, knights_textures);
            }
            if (frame == 13) {
                WaitForEffectLoad();
                EffectTexturesLoad(knights_textures, 0, 0, 0);
            }
        } else {
            StartDrawTask(EndSpecialActionTask);
            stage_hide_flags = 0;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801BE87C StartKnightsScene
 * WHAT IT DOES: Starts the summon Knights of the Round.
 * HOW: Sends its textures to the texture memory. The summon's space has its middle at the depth of the targets and is turned to face them. Every
 *      enemy's flags are kept. An enemy that stands on the same spot as a target is taken along with it. Then the tasks that run the summon and its
 *      camera start.
 * Entry: the targets, one bit for each; the actor that calls the summon. Exit: nothing.
 */
void StartKnightsScene(s32 targets, s32 actor)
{
    SVECTOR center;
    s32 i;
    s32 j;

    EffectTexturesLoad(knights_textures + knights_textures[1], 0, 0, 0);
    ImageQueueLoad(knights_textures + knights_textures[2], knights_textures + 2 + knights_textures[2]);
    ImageQueueLoad(knights_textures + knights_textures[3], knights_textures + 2 + knights_textures[3]);
    ImageQueueLoad(knights_textures + knights_textures[4], knights_textures + 2 + knights_textures[4]);
    knights_targets = targets;
    GetTargetsCentre(knights_targets, &center);
    if (center.vz < battleModels[actor].z) {
        knights_space_turn.vy = 0x800;
    }
    RotMatrixYXZ(&knights_space_turn, &knights_space);
    knights_space.t[2] = center.vz;
    knights_moved_targets = knights_targets;
    knights_sharing_targets = 0;
    for (i = FIRST_ENEMY; i < TARGET_COUNT; i++) {
        knights_actor_flags[i] = SHOWN_ACTOR_FLAGS(i);
        if ((knights_targets >> i & 1) && !(knights_sharing_targets >> i & 1)) {
            for (j = FIRST_ENEMY; j < TARGET_COUNT; j++) {
                if (i != j && battleModels[i].x == battleModels[j].x && battleModels[i].z == battleModels[j].z) {
                    knights_shared_with[j] = i;
                    knights_moved_targets |= 1 << j;
                    knights_sharing_targets |= 1 << j;
                }
            }
        }
    }
    StartEffectTask(RunKnightsScene);
    StartKnightsCamera(knights_camera_script, &knights_space, actor);
    stage_hide_flags |= 8;
    MagicNothing(&SHOWN_ACTORS[FIRST_ENEMY].place, &SHOWN_ACTORS[FIRST_ENEMY + 1].place);
}
