/* The song: notes stream from the singer over the targets while the stage goes dark. */
#include "../m_raise/spell_calls.h"

/* The frames a note takes to its goal. */
#define NOTE_FRAMES 21

/* How far to each side of the middle of the targets a note may land. */
#define GOAL_REACH 2560

/* The colour the stage fades to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all the way */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 song_textures[];
extern TintedSpriteRequest song_note_request;
extern void *song_packet_pointer;
extern s32 *song_packet_buffer_task;
extern s32 song_targets;
extern s32 song_singer;
extern SVECTOR song_singer_middle;

extern void SongPacketBufferTask(void);

/*
 * @routine m_utagoe 801B0074 DrawSongNote
 * WHAT IT DOES: Draws one note of the song and moves it on.
 * HOW: A sprite that faces the camera. It grows for 13 frames and gets darker from frame 14 on. It goes straight on and swings up and down
 *      around that way, wider and wider; the last swing is taken back before the new one is added. It ends in frame 22.
 * Entry: nothing; the running task holds place and step, the last swing in place.pad, the size in valueC, how wide it swings in valueD and
 *        the angle of the swing in stepD, which grows by valueB. Exit: the packet pointer moves on.
 */
void DrawSongNote(void)
{
    ShownEffectTask *note;
    u8 light;
    s32 swing;

    note = RUNNING_TASK;
    if (note->frame >= 14) {
        light = 128 - (note->frame - 14) * 16;
    } else {
        light = 128;
    }
    song_note_request.colour.r = song_note_request.colour.g = song_note_request.colour.b = light;
    PlaceScaledBillboard(&note->place, note->valueC, -(note->valueC >> 2));
    DRAW_SPRITE(&song_note_request, song_packet_pointer);
    if (note->frame >= 22) {
        note->state = -1;
    }
    if (!battle_paused) {
        note->place.vx += note->stepX;
        note->place.vy += note->stepY;
        note->place.vz += note->stepZ;
        swing = (note->valueD * rsin(note->stepD) >> 12) - note->place.pad;
        note->place.vy -= swing;
        note->place.pad = swing;
        note->valueD += note->valueD >> 4;
        note->stepD += note->valueB;
        if (note->frame < 13) {
            note->valueC += note->stepC;
        }
        note->frame++;
    }
}

/*
 * @routine m_utagoe 801B0218 RunSong
 * WHAT IT DOES: Runs the song: sends out the notes, darkens the stage and tells the battle of the hits.
 * HOW: In frames 2 to 39 two notes a frame leave the singer for random places around the targets, each with a size and a swing of its own.
 *      The stage goes a quarter dark in the first eight frames and light again in the last eight. In frame 53 every target is hit. The task
 *      ends in frame 60.
 * Entry: nothing; the running task holds the middle of the targets, how far the notes may land from it, and the growth of a note in valueC.
 *        Exit: the stage's colour and level.
 */
void RunSong(void)
{
    VECTOR way;
    ShownEffectTask *task;
    ShownEffectTask *note;
    s32 i;
    s32 x, y, z;
    s32 growth;
    s16 level;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame > 1 && task->frame < 40) {
            for (i = 0; i < 2; i++) {
                note = START_TASK(DrawSongNote);
                note->place = song_singer_middle;
                note->place.pad = 0;
                x = task->place.vx + rand() % task->stepY - task->stepX;
                y = task->place.vy - rand() % task->valueB + task->stepZ;
                z = task->place.vz + rand() % task->stepY - task->stepX;
                way.vx = x - song_singer_middle.vx;
                way.vy = y - song_singer_middle.vy;
                way.vz = z - song_singer_middle.vz;
                note->stepX = way.vx / NOTE_FRAMES;
                note->stepY = way.vy / NOTE_FRAMES;
                note->stepZ = way.vz / NOTE_FRAMES;
                note->valueC = 0;
                growth = rand() % 0x1000 + 0x800;
                note->stepC = (task->valueC * growth >> 12) / 13;
                note->valueD = SquareRoot0(VectorNormal(&way, &way)) >> 5;
                note->valueB = rand() % 96 + 220;
                note->stepD = note->valueB;
            }
        }
        if (task->frame < 8) {
            STAGE_FADE->red = STAGE_FADE->green = STAGE_FADE->blue = 0;
            level = task->frame * 128;
        } else if (task->frame >= 52) {
            level = 0x400 - (task->frame - 52) * 128;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0x400;
        }
        if (task->frame == 53) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & song_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 60) {
            level = 0;
            task->state = -1;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_utagoe 801B05EC PrepareSong
 * WHAT IT DOES: Prepares the song: finds the singer and the targets.
 * HOW: A task that ends at once. The notes start at the singer's middle. Their goals lie up to 2560 to each side of the middle of the
 *      targets, from the ground up to a height of 2304.
 * Entry: nothing. Exit: the singer's place is kept in a global.
 */
void PrepareSong(void)
{
    ShownEffectTask *tasks;
    ShownEffectTask *task;
    s32 number;
    s32 height;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(song_singer, battleModels[song_singer].centerPart, &song_singer_middle);
    number = StartEffectTask(RunSong);
    tasks = (ShownEffectTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(song_targets, &task->place);
    task->place.vy = -1536;
    task->stepX = GOAL_REACH;
    task->stepY = GOAL_REACH * 2;
    height = -(task->place.vy >> 1);
    task->stepZ = height;
    task->valueB = height * 3;
    task->stepZ <<= 1;
    task->valueC = 2621;
}

/*
 * @routine m_utagoe 801B06EC StartSongNotes
 * WHAT IT DOES: Begins the song.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that prepares the song and plays the sound.
 * Entry: the targets as bits, the singer. Exit: both are kept in globals.
 */
void StartSongNotes(s32 targets, s32 attacker)
{
    song_packet_buffer_task = (s32 *)&effect_tasks[StartEffectTask(SongPacketBufferTask)];
    EffectTexturesLoad(song_textures, 0, 0, 0);
    StartEffectTask(PrepareSong);
    song_targets = targets;
    song_singer = attacker;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 367);
}
