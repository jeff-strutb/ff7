/* The enemy skill Frog Song: small pictures all round the target and a circle of notes in front of it. */
#include "../m_jibaku2/attack_calls.h"

#define PICTURES 222
#define PICTURES_PER_FRAME 4

extern u8 frog_song_textures[];
extern SpriteFrameRequest frog_song_picture_request;
extern TintedSpriteRequest frog_song_note_request;
extern VECTOR frog_song_facing;
extern void *frog_song_packet_pointer;
extern MovingEffectTask *frog_song_buffer_task;
extern s32 frog_song_target;
extern s32 frog_song_next_picture;
extern SVECTOR frog_song_pictures[];            /* pad is the size */
extern MATRIX frog_song_circle_matrix;

extern void FrogSongPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_kaeru 801B048C DrawFrogSongPictures
 * WHAT IT DOES: Draws four of the small pictures.
 * HOW: They lie one behind the other in the table, which goes on at its start after the last. All four show the same picture, one for each frame.
 *      They end after frame 11.
 * Entry: nothing; the running task holds the first one's number in valueD. Exit: the packet pointer moves on.
 */
void DrawFrogSongPictures(void)
{
    MovingEffectTask *task;
    s32 picture;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frog_song_picture_request.frame = task->frame;
    picture = task->valueD;
    for (i = 0; i < PICTURES_PER_FRAME; i++) {
        PlaceScaledBillboard(&frog_song_pictures[picture], frog_song_pictures[picture].pad, -(frog_song_pictures[picture].pad >> 2));
        frog_song_packet_pointer = DrawEffectSpriteFrame(&frog_song_picture_request, battle_frame->depths, 12, frog_song_packet_pointer);
        picture++;
        if (picture >= PICTURES) {
            picture = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kaeru 801B05A8 RunFrogSong
 * WHAT IT DOES: Runs Frog Song at the target.
 * HOW: Each of the frames 18 to 53 puts four new pictures at random places round the target, between the ground and twice its middle's height, with
 *      random sizes, and starts a task that draws them. A sound comes in frame 17, the hit in frame 30, and frame 60 is the end.
 * Entry: nothing; the running task holds the target's middle, how far the pictures lie to the sides (step) and their size (valueC). Exit: nothing.
 */
void RunFrogSong(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 share;
    s32 picture;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame > 17 && task->frame < 54) {
            picture = frog_song_next_picture;
            started = &effect_tasks[StartEffectTask(DrawFrogSongPictures)];
            started->valueD = picture;
            for (i = 0; i < PICTURES_PER_FRAME; i++) {
                share = rand() % 0x1000 + 0x800;
                frog_song_pictures[picture].vx = task->place.vx + rand() % task->step.vy - task->step.vx;
                frog_song_pictures[picture].vy = -(rand() % task->step.vz);
                frog_song_pictures[picture].vz = task->place.vz + rand() % task->step.vy - task->step.vx;
                frog_song_pictures[picture].pad = task->valueC * share >> 12;
                picture++;
                if (picture >= PICTURES) {
                    picture = 0;
                }
            }
            frog_song_next_picture = picture;
        }
        if (task->frame == 17) {
            PlayEffectSound(32, GetSoundPan(&task->place), 308);
        }
        if (task->frame == 30) {
            ShowTargetHit(frog_song_target);
        }
        if (task->frame >= 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_kaeru 801B0838 DrawFrogSongNote
 * WHAT IT DOES: Draws one note.
 * HOW: The notes lie on a circle that is turned towards the camera. A note goes round it and away from the middle; from frame 8 on it gets darker,
 *      and it ends in frame 12.
 * Entry: nothing; the running task holds the middle in place, the size in stepX, the angle and its step in stepZ and valueB, the distance and its
 *        step in valueC and stepC. Exit: the packet pointer moves on.
 */
void DrawFrogSongNote(void)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = task->stepZ;
    place.vx = 0;
    place.vy = -task->valueC;
    place.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixSV(&matrix, &place, &place);
    ApplyMatrixSV(&frog_song_circle_matrix, &place, &place);
    place.vx += task->place.vx;
    place.vy += task->place.vy;
    place.vz += task->place.vz;
    if (task->frame >= 8) {
        frog_song_note_request.colour.r = frog_song_note_request.colour.g = frog_song_note_request.colour.b = 128 - (task->frame - 8) * 32;
    }
    PlaceScaledBillboard(&place, task->stepX, -(task->stepX >> 2));
    frog_song_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&frog_song_note_request, battle_frame->depths, 12, frog_song_packet_pointer);
    if (task->frame >= 12) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/*
 * @routine m_kaeru 801B09E8 StartFrogSongNotes
 * WHAT IT DOES: Turns the circle of notes to the camera and starts a note in each of 20 frames.
 * HOW: Only the direction on the ground counts. The matrix turns a fixed direction into it. The angles go down by an eighth of a circle from note
 *      to note.
 * Entry: nothing; the running task holds the middle, the size (stepX) and the circle's size (stepY). Exit: the matrix of the circle is set.
 */
void StartFrogSongNotes(void)
{
    VECTOR way;
    VECTOR unit;
    VECTOR axis;
    ShownEffectTask *task;
    ShownEffectTask *note;

    task = RUNNING_TASK;
    way.vx = camera_eye.vx - task->place.vx;
    way.vy = 0;
    way.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&way, &unit);
    BuildAxisAngleMatrix(AngleBetweenVectors(&frog_song_facing, &unit, &axis), &frog_song_circle_matrix, &axis);
    if (!battle_paused) {
        if (task->frame >= 1 && task->frame <= 20) {
            note = START_TASK(DrawFrogSongNote);
            note->place = task->place;
            note->stepX = task->stepX;
            note->stepZ = (7 - (task->frame & 7)) * 0x200;
            note->valueB = 0x60;
            note->valueC = note->stepC = task->stepY >> 2;
        }
        if (task->frame > 20) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_kaeru 801B0B68 SetUpFrogSong
 * WHAT IT DOES: Sets Frog Song up for the target and starts its two parts.
 * HOW: Ends the task it runs in. All sizes follow the size of the target's body, up to a limit.
 * Entry: nothing; the target's number is set. Exit: nothing.
 */
void SetUpFrogSong(void)
{
    MovingEffectTask *song;
    MovingEffectTask *notes;
    s32 reach;

    song = &effect_tasks[current_effect_task];
    song->state = -1;
    song = &effect_tasks[StartEffectTask(RunFrogSong)];
    GetActorBonePosition(frog_song_target, battleModels[frog_song_target].centerPart, &song->place);
    reach = BODY_RADIUS(frog_song_target) + 224;
    if (reach > 1266) {
        reach = 1266;
    }
    song->step.vx = reach;
    song->step.vy = song->step.vx << 1;
    song->step.vz = -(song->place.vy << 1);
    song->valueC = (reach << 12) / 450;
    notes = &effect_tasks[StartEffectTask(StartFrogSongNotes)];
    notes->place = song->place;
    notes->step.vx = (reach << 12) / 1500;
    notes->step.vy = reach;
}

/*
 * @routine m_kaeru 801B0D08 BeginFrogSong
 * WHAT IT DOES: Starts Frog Song.
 * HOW: Starts the task for the drawing memory and sends the pictures to the texture memory. Only the first of the targets counts.
 * Entry: the targets as bits. Exit: the target's number is set; the table of pictures is empty.
 */
void BeginFrogSong(s32 targets)
{
    s32 count;
    s32 actor;

    frog_song_buffer_task = &effect_tasks[StartEffectTask(FrogSongPacketBufferTask)];
    EffectTexturesLoad(frog_song_textures, 0, 0, 0);
    actor = 0;
    for (count = 0; actor < ACTORS; actor++) {
        if (targets >> actor & 1) {
            count++;
            if (count == 1) {
                frog_song_target = actor;
            }
        }
    }
    StartEffectTask(SetUpFrogSong);
    frog_song_next_picture = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 155);
}
