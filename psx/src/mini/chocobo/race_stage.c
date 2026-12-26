/* The chocobo race from its first frame to its last, and the models that stand beside the course. */
#include "ff7.h"
#include "gte.h"
#include "chocobo.h"
#include "chocobo_gte.h"

#define SOUND (*(SoundCommand *)sound_command)

/* The stack goes to the end of the fast RAM for a call or two, and back. */
#define STACK_TO(address) { \
    __asm__ volatile("move $8,%0" : : "r"(address) : "$8", "$9", "$10", "$11", "$12", "$13", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8"); \
    __asm__ volatile("move $29,$8" : : : "memory"); \
}
#define STACK_BACK() { \
    __asm__ volatile("addiu $29,$29,4" : : : "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "memory"); \
}

/*
 * @routine chocobo 800A02D0 RunRaceStage
 * WHAT IT DOES: runs a chocobo race: loading, betting, the race itself and the result.
 * HOW: loads the course, sets up the racers and lets the player bet if the race is a public one. Then one turn of the
 *      loop is one frame: moves the racers, builds the picture, waits for the screen and shows it. The race ends when the
 *      screen has gone dark. Racers still under way then get the places that are left, in the order of how far they came.
 *      Buttons 8 and 2 in turn, eleven times, give a player a little stamina back.
 * Entry: nothing. Exit: nothing; the player's place, 0 for the winner, is in the entry record.
 */
void RunRaceStage(void)
{
    RECT unusedArea = { 0, 0, 0, 0 };
    RECT unusedPicture = { 0, 0, 0, 0 };
    s32 unusedSizes[4] = { 0, 400, 488, 0 };
    s32 late[RACERS];
    s32 reached[RACERS];
    CourseSegment *segment;
    s32 slowestWork;
    s32 slowestDrawing;
    s32 secondButton = 0;
    s32 presses;
    s32 lateCount;
    s32 place;
    s32 old;
    s32 i, j;
    s32 number;
    Racer *racer;
    FrameBuffer *frame;

    LoadRace();
    race_frame = race_frame_buffers;
    DrawSync(0);
    ReadRaceSettings();
    SetUpRacers();
    PlaceCameraRacer(0, 0, 0);
    StopRaceSounds();
    SOUND.command = 192;
    SOUND.values[0] = 127;
    RunSoundCommand();
    presses = 0;
    if (!race_entry.isShort) {
        RunBettingScreen();
    }
    ResetRacerModelAngles();
    followed_racer = 0;
    screen_darkness = 255;
    screen_darkness_step = -16;
    for (i = 0; i < RACERS; i++) {
        if (!player_takes_part || racers[i].chocobo) {
            racers[i].stamina *= 2;
            racers[i].fullStamina *= 2;
        }
    }
    SOUND.command = 16;
    SOUND.values[0] = (s32)race_song;
    RunSoundCommand();
    slowestDrawing = 0;
    slowestWork = slowestDrawing;
    race_frames = 0;
    VSync(2);
    while (1) {
        if (standing_racer_frames > 3000) {
            screen_darkness_step = 16;
            SOUND.command = 193;
            SOUND.values[0] = 60;
            SOUND.values[1] = 0;
            RunSoundCommand();
        }
        drawn_model_count = 0;
        picture_number[0] ^= 1;
        frame = race_frame_buffers;
        if (race_frame == frame) {
            frame++;
        }
        race_frame = frame;
        ClearOTagR(frame->table, 0x1000);
        model_frame = race_frame;
        STACK_TO(FAST_STACK);
        UpdateRaceCamera();
        STACK_BACK();
        segment = &course_segments[racers[followed_racer].segment];
        if (segment->sky & 1) {
            ClearOTag(race_frame->backdropTable, 4);
            STACK_TO(FAST_STACK);
            BuildBackdropTriangles();
            STACK_BACK();
        }
        if (segment->sky & 2) {
            race_frame->sky.r0 = segment->r;
            race_frame->sky.g0 = segment->g;
            race_frame->sky.b0 = segment->b;
            addPrim(&race_frame->table[10], &race_frame->sky);
        }
        STACK_TO(FAST_STACK);
        MoveRacers();
        DrawCourseInView();
        STACK_BACK();
        DrawCourseModelsInView();
        for (number = 0; number < RACERS; number++) {
            if (racers_seen[number]) {
                s32 animation;
                s32 step;

                racer = &racers[number];
                animation = racer->animation;
                step = racer->frame >> 8;

                MODEL_DRAW_MODE = 3;
                ModelPose(&race_models->models[racer->rider], &race_view, animation, step);
                MODEL_DRAW_MODE = 3;
                ModelPose(&race_models->models[racer->chocobo], &race_view, animation, step);
            }
        }
        for (number = 0; number < RACERS; number++) {
            if (racers_seen[number]) {
                drawn_models[drawn_model_count++] = &race_models->models[racers[number].rider];
                drawn_models[drawn_model_count++] = &race_models->models[racers[number].chocobo];
            }
        }
        for (number = 0; number < drawn_model_count; number++) {
            ModelDraw(drawn_models[number]);
        }
        frames_since_start++;
        if (frames_since_start == 60) {
            race_has_started = -1;
            for (i = 0; i < RACERS; i++) {
                racer = &racers[i];
                if (racer->bolts) {
                    racer->sprint = 60;
                } else {
                    racer->sprint = 10;
                }
            }
        }
        race_buttons_before = race_buttons;
        if (race_buttons & PAD_START && second_place_taken) {
            screen_darkness_step = 16;
            SOUND.command = 193;
            SOUND.values[0] = 60;
            SOUND.values[1] = 0;
            RunSoundCommand();
        }
        race_buttons = PadReadBoth();
        if (race_buttons_before != race_buttons && player_takes_part && race_buttons & PAD_SELECT) {
            racers[0].isAutomatic = !racers[0].isAutomatic;
        }
        frame_work_lines = VSync(1);
        DrawSync(0);
        frame_drawing_lines = VSync(1);
        if (frame_work_lines > slowestWork) {
            slowestWork = frame_work_lines;
        }
        if (frame_drawing_lines > slowestDrawing) {
            slowestDrawing = frame_drawing_lines;
        }
        if (secondButton) {
            if (race_buttons & 8) {
                secondButton = !secondButton;
                presses++;
            }
        } else if (race_buttons & 2) {
            secondButton = !secondButton;
            presses++;
        }
        if (player_takes_part && presses > 10) {
            racers[0].stamina += racers[0].fullStamina / 150;
            if (racers[0].stamina > racers[0].fullStamina) {
                racers[0].stamina = racers[0].fullStamina;
            }
            presses = 0;
        }
        if (screen_darkness > 255 && screen_darkness_step > 0) {
            screen_darkness_step = 0;
            break;
        }
        racers[0].bumpWait--;
        VSync(2);
        race_frames++;
        frame_start_lines = VSync(1);
        PutDrawEnv(&race_frame->drawEnv);
        PutDispEnv(&race_frame->dispEnv);
        ClearImage(&race_frame->drawEnv.clip, segment->r, segment->g, segment->b);
        if (segment->sky & 1) {
            DrawOTag(race_frame->backdropTable);
        }
        STACK_TO(FAST_STACK);
        DrawRaceStandings();
        STACK_BACK();
        DrawOTag(&race_frame->table[0xFFF]);
        FadeRaceScreen();
    }
    place = 0;
    lateCount = 0;
    for (i = 0; i < RACERS; i++) {
        if (racers[i].finishPlace > place) {
            place = racers[i].finishPlace;
        }
    }
    place++;
    for (i = 0; i < RACERS; i++) {
        if (racers[i].finishPlace == 0) {
            late[lateCount] = i;
            reached[lateCount] = racers[i].segment;
            lateCount++;
        }
    }
    for (i = 0; i < lateCount; i++) {
        for (j = 0; j < lateCount - 1; j++) {
            if (reached[j] < reached[i]) {
                old = reached[j];
                reached[j] = reached[i];
                reached[i] = old;
                old = late[j];
                late[j] = late[i];
                late[i] = old;
            }
        }
    }
    for (i = 0; i < lateCount; i++) {
        racers[late[i]].finishPlace = place++;
    }
    SOUND.command = 228;
    SOUND.values[0] = 64;
    RunSoundCommand();
    if (!race_entry.isShort) {
        RunResultScreen();
    }
    race_entry.finishPlace = racers[0].finishPlace - 1;
}

/*
 * @routine chocobo 800A1260 DrawCourseModelsInView
 * WHAT IT DOES: draws the models that stand along the part of the course in view.
 * HOW: the course is a ring, so a view over its end is drawn in two parts.
 * Entry: nothing. Exit: nothing.
 */
void DrawCourseModelsInView(void)
{
    s32 count = race_course->segmentCount;
    s32 first = (view_first_segment + count) % count;
    s32 last = (view_last_segment + count) % count;

    PushMatrix();
    if (first > last) {
        DrawCourseModels(0, last);
        DrawCourseModels(first, count);
    } else {
        DrawCourseModels(first, last);
    }
    PopMatrix();
}

/*
 * @routine chocobo 800A1354 DrawCourseModels
 * WHAT IT DOES: puts the standing models of some steps of the course on the list of models to draw, and moves them on.
 * HOW: one that the geometry processor cannot place on the screen is left out, and its animation waits. At the end of its
 *      animation a model begins again or keeps its last picture, as its flags say.
 * Entry: the first step and the one after the last. Exit: nothing.
 */
void DrawCourseModels(s32 from, s32 to)
{
    s32 i;
    s32 number;
    s32 which;
    StandingModel *standing;
    Model *model;
    ModelAnimation *animation;
    s32 flags;

    for (i = from; i < to; i++) {
        number = course_segments[i].standing;
        if (number) {
            standing = &race_course->standing[number - 1];
            which = standing->model;
            gte_ldv0(standing);
            gte_rtps();
            model = &race_models->models[which];
            animation = MODEL_ANIMATIONS(model);
            gte_stflg(&flags);
            if (flags >= 0) {
                model->x = standing->x;
                model->y = standing->y;
                model->z = standing->z;
                model->angleX = standing->angleX;
                model->angleY = standing->angleY;
                model->angleZ = standing->angleZ;
                PushMatrix();
                MODEL_DRAW_MODE = 3;
                ModelPose(&race_models->models[which], &race_view, 0, standing->frame);
                drawn_models[drawn_model_count++] = &race_models->models[which];
                PopMatrix();
                standing->frame += standing->frameStep;
                if (standing->frame >= animation->frameCount) {
                    if (standing->flags & 2) {
                        standing->frame = 0;
                    } else {
                        standing->frame = animation->frameCount - 1;
                    }
                }
                if (standing->frame < 0) {
                    standing->frame = 0;
                }
            }
        }
    }
}

/*
 * @routine chocobo 800A157C ResetRacerModelAngles
 * WHAT IT DOES: turns the models of the six racers and their riders the way they stand at the start.
 * HOW: writes the three angles of both models of each racer.
 * Entry: nothing. Exit: nothing.
 */
void ResetRacerModelAngles(void)
{
    s32 i;
    Racer *racer;
    Model *chocobo;

    for (i = 0; i < RACERS; i++) {
        racer = &racers[i];
        chocobo = &race_models->models[racer->chocobo];
        race_models->models[racer->rider].angleX = chocobo->angleX = 192;
        race_models->models[racer->rider].angleY = chocobo->angleY = 0;
        race_models->models[racer->rider].angleZ = chocobo->angleZ = 128;
    }
}
