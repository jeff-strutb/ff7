/* What a chocobo race needs before it can start: its settings, the screen, the course, the models and the music.
 * The Japanese release has this file as the compiler makes it without optimization. */
#include "ff7.h"
#include "chocobo.h"

/* The race's files begin seven sectors later on the Japanese disc. */
#ifdef JAPAN
#define RACE_SECTOR(sector) ((sector) + 7)
#else
#define RACE_SECTOR(sector) (sector)
#endif

/* A colour goes into the tint as three 16-bit numbers in bytes: the byte itself and its sign. */
#define SET_TINT(red, green, blue) { \
    model_tint[0][0] = (red); \
    model_tint[0][1] = (s8)(red) >> 8; \
    model_tint[0][2] = (green); \
    model_tint[0][3] = (s8)(green) >> 8; \
    model_tint[0][4] = (blue); \
    model_tint[0][5] = (s8)(blue) >> 8; \
    model_tint[0][6] = 1; \
}

/* The colour of a polygon. */
#define SET_COLOUR(packet, red, green, blue) { \
    (packet)->r0 = (red); \
    (packet)->g0 = (green); \
    (packet)->b0 = (blue); \
}

/* The polygons of one model for one of the two pictures. */
#define TINT_MODEL(model, picture) { \
    picture_number[0] = (picture); \
    ModelTint(model, model_tint[0]); \
}

/* The disc sends a file while the program waits. */
#define LOAD_FILE(sector, size, to) { \
    DiscReadPacked(RACE_SECTOR(sector), size, to, 0); \
    while (DiscStep()) { \
    } \
}

/*
 * @routine chocobo 800A1630 ReadRaceSettings
 * WHAT IT DOES: sets the race's globals to where they stand before the first frame.
 * HOW: takes the class, the rider and whether the player takes part from the entry record. A second pad with 0xF0 held
 *      down can choose the rider.
 * Entry: nothing. Exit: nothing. The course has to be in memory for its two values to be right.
 */
void ReadRaceSettings(void)
{
    s32 buttons;

    race_course = (Course *)0x80110000;
    course_length = race_course->segmentCount;
    course_segments = race_course->segments;
    second_place_taken = 0;
    screen_darkness = 255;
    screen_darkness_step = -16;
    has_enough_gp = savedVars + savedVarsHigh * 256 >= 1000 ? -1 : 0;
    camera_view_begins_anew = -1;
    buttons = (u32)PadReadBoth() >> 16;
    if ((buttons & 0xF0) == 0xF0) {
        if (buttons & 8) {
            race_entry.rider = 1;
        }
        if (buttons & 2) {
            race_entry.rider = 2;
        }
    }
    if (race_entry.isShort) {
        race_entry.takesPart = 255;
    }
    animation_divisor = (race_class + 3) * 2;
    race_class = race_entry.raceClass;
    race_frames = 0;
    course_record = 0;
    followed_racer = 0;
    race_unread_flag = -1;
    course_camera_racer = -1;
    if (race_entry.takesPart) {
        player_takes_part = -1;
    } else {
        player_takes_part = 0;
    }
    frames_since_start = 0;
    standing_racer_frames = 0;
    race_has_started = 0;
    camera_seat_number = 1;
    copied_racer = -1;
    spurt_has_begun = 0;
    winning_racer = -1;
    racers[0].bumpWait = 30;
    followed_racer = 0;
}

/*
 * @routine chocobo 800A17F0 StopRaceSounds
 * WHAT IT DOES: silences the sounds a race can leave behind.
 * HOW: one command puts a sound back to its middle, four more set volumes 0xA0 to 0xA3 to full.
 * Entry: nothing. Exit: nothing.
 */
void StopRaceSounds(void)
{
    sound_command[0] = 35;
    sound_first_value = 64;
    sound_fifth_value = 0;
    sound_fourth_value = 0;
    sound_third_value = 0;
    sound_second_value = 0;
    RunSoundCommand();
    sound_command[0] = 160;
    sound_first_value = 127;
    RunSoundCommand();
    sound_command[0] = 161;
    sound_first_value = 127;
    RunSoundCommand();
    sound_command[0] = 162;
    sound_first_value = 127;
    RunSoundCommand();
    sound_command[0] = 163;
    sound_first_value = 127;
    RunSoundCommand();
}

/*
 * @routine chocobo 800A18BC LoadRace
 * WHAT IT DOES: loads a race and gets the screen ready for it.
 * HOW: clears the race's globals, sets up both pictures, loads the files and fills in the polygons that stay the same in
 *      every frame: a mark for each racer, the panel, the bar, the sign and the sky.
 * Entry: nothing. Exit: nothing.
 */
void LoadRace(void)
{
    s32 i;
    RECT screens = { 0, 0, 320, 480 };
    s32 *word;

    for (word = race_cleared_start; word != race_cleared_end;) {
        *word++ = 0;
    }
    SetGeomOffset(160, 120);
    SetGeomScreen(270);
    SetDispMask(1);
    SetDefDrawEnv(&race_frame_buffers[0].drawEnv, 0, 0, 320, 232);
    SetDefDrawEnv(&race_frame_buffers[1].drawEnv, 0, 240, 320, 232);
    race_frame_buffers[1].drawEnv.tpage = race_frame_buffers[0].drawEnv.tpage = GetTPage(0, 1, 0, 0);
    race_frame_buffers[1].drawEnv.isbg = race_frame_buffers[0].drawEnv.isbg = 0;
    SetDefDispEnv(&race_frame_buffers[0].dispEnv, 0, 240, 320, 232);
    SetDefDispEnv(&race_frame_buffers[1].dispEnv, 0, 0, 320, 232);
    race_frame_buffers[0].drawEnv.dfe = race_frame_buffers[1].drawEnv.dfe = 1;
    ClearOTagR(race_frame_buffers[0].table, 0x1000);
    ClearOTagR(race_frame_buffers[1].table, 0x1000);
    ClearOTag(race_frame_buffers[0].backdropTable, 4);
    ClearOTag(race_frame_buffers[1].backdropTable, 4);
    ClearImage(&screens, 0, 0, 0);
    SetBackColor(64, 64, 64);
    SetDispMask(1);
    PutDispEnv(&race_frame_buffers[0].dispEnv);
    PutDrawEnv(&race_frame_buffers[1].drawEnv);
    srand(VSync(-1));
    ReadRaceSettings();
    race_unread_vector.vx = 0;
    race_unread_vector.vy = 0;
    race_unread_vector.vz = 0;
    LoadRaceMusic();
    LoadRaceCourse(race_entry.course, race_entry.raceClass);
    race_camera = race_course->cameras[0];
    if (player_takes_part) {
        race_camera.kind = -1;
    }
    race_camera.kind = -1;
    for (i = 0; i < RACERS; i++) {
        SetPolyF4(&race_frame_buffers[0].marks[i]);
        SetPolyF4(&race_frame_buffers[1].marks[i]);
        SET_COLOUR(&race_frame_buffers[0].marks[i], i & 2 ? 255 : 0, i & 4 ? 255 : 0, i & 1 ? 255 : 0);
        SET_COLOUR(&race_frame_buffers[1].marks[i], i & 2 ? 255 : 0, i & 4 ? 255 : 0, i & 1 ? 255 : 0);
    }
    race_frame_buffers[0].sky.x0 = race_frame_buffers[0].sky.x2 = race_frame_buffers[0].sky.y0 = race_frame_buffers[0].sky.y1 = 0;
    race_frame_buffers[0].sky.x1 = race_frame_buffers[0].sky.x3 = 320;
    race_frame_buffers[0].sky.y2 = race_frame_buffers[0].sky.y3 = 232;
    SetPolyF4(&race_frame_buffers[0].sky);
    SetSemiTrans(&race_frame_buffers[0].sky, 1);
    race_frame_buffers[1].sky = race_frame_buffers[0].sky;
    race_frame_buffers[0].panel = race_panel_packet;
    SetPolyFT4(&race_frame_buffers[0].panel);
    SetSemiTrans(&race_frame_buffers[0].panel, 1);
    race_frame_buffers[0].panel.clut = GetClut(576, 128);
    race_frame_buffers[0].panel.tpage = GetTPage(0, 0, 384, 0);
    race_frame_buffers[1].panel = race_frame_buffers[0].panel;
    race_frame_buffers[0].sign = race_sign_packet;
    SetPolyFT4(&race_frame_buffers[0].sign);
    SetSemiTrans(&race_frame_buffers[0].sign, 1);
    race_frame_buffers[0].sign.clut = GetClut(576, 129);
    race_frame_buffers[0].sign.tpage = GetTPage(0, 0, 384, 0);
    race_frame_buffers[1].sign = race_frame_buffers[0].sign;
    SetPolyF4(&race_frame_buffers[0].bar);
    race_frame_buffers[0].bar.x0 = race_frame_buffers[0].bar.x2 = 25;
    race_frame_buffers[0].bar.x1 = race_frame_buffers[0].bar.x3 = 30;
    race_frame_buffers[0].bar.y2 = race_frame_buffers[0].bar.y3 = 209;
    race_frame_buffers[1].bar = race_frame_buffers[0].bar;
    ColourRaceModels(race_models, race_entry.course);
    LoadRaceStandingsPalettes();
}

/*
 * @routine chocobo 800A1F40 ColourRaceModels
 * WHAT IT DOES: builds the polygons of all models of a race and gives the chocobos their colours.
 * HOW: models 0 to 5 are the chocobos. The rival's is black, the player's has the colour of the entry record, the others
 *      take theirs from a table; each is tinted for both pictures. Models 6 to 11 are riders the entry chooses among, 12 to
 *      15 the riders of racers 2 to 5, the rest belongs to the course. Standing models with the flag for it are made
 *      see-through at the end.
 * Entry: the list of models and the number of the course. Exit: nothing.
 */
void ColourRaceModels(ModelList *list, s32 course)
{
    register u32 i;
    register Model *model;
    register s32 number;

    if (course) {
        model_packets = (u8 *)0x801AE000;
    } else {
        model_packets = (u8 *)0x801AE800;
    }
    MODEL_DRAW_MODE = 3;
    MODEL_TINT_MODE = 1;
    for (i = 0; i < RACERS; i++) {
        racers[i].chocobo = i;
        model = &list->models[i];
        model->scale = 640;
        model_packets = ModelMemoryGive(model, model_packets, i);
        if (race_entry.hasRival && i == 1) {
            model_tint[0][0] = 156;
            model_tint[0][1] = 255;
            model_tint[0][2] = 156;
            model_tint[0][3] = 255;
            model_tint[0][4] = 156;
            model_tint[0][5] = 255;
            model_tint[0][6] = 1;
            TINT_MODEL(model, 0);
            TINT_MODEL(model, 1);
            race_colours[i].part[0] = race_colours[i].part[1] = race_colours[i].part[2] = 64;
        } else if (player_takes_part && i == 0) {
            s32 colour = race_entry.colour;

            race_colours[i] = player_colours[colour];
            SET_TINT(player_colours[colour].part[0], player_colours[colour].part[1], player_colours[colour].part[2]);
            TINT_MODEL(model, 0);
            SET_TINT(player_colours_second[colour].part[0], player_colours_second[colour].part[1], player_colours_second[colour].part[2]);
            TINT_MODEL(model, 1);
        } else {
            race_colours[i] = racer_colours[i];
            SET_TINT(racer_colours[i].part[0], racer_colours[i].part[1], racer_colours[i].part[2]);
            TINT_MODEL(model, 0);
            SET_TINT(racer_colours[i].part[0], racer_colours[i].part[1], racer_colours[i].part[2]);
            TINT_MODEL(model, 1);
        }
    }
    number = 6;
    if (player_takes_part) {
        racers[0].rider = race_entry.rider + 6;
        model = &list->models[race_entry.rider + 6];
    } else {
        racers[0].rider = 10;
        model = &list->models[10];
    }
    model->scale = 640;
    model_packets = ModelMemoryGive(model, model_packets, number++);
    if (race_entry.hasRival) {
        racers[1].rider = 9;
        model = &list->models[9];
    } else {
        racers[1].rider = 11;
        model = &list->models[11];
    }
    model->scale = 640;
    model_packets = ModelMemoryGive(model, model_packets, number++);
    for (i = 12; i < 16; i++) {
        racers[i - 10].rider = i;
        model = &list->models[i];
        model->scale = 640;
        model_packets = ModelMemoryGive(model, model_packets, number++);
    }
    for (i = 16; i < list->count; i++) {
        model = &list->models[i];
        model->scale = 640;
        model_packets = ModelMemoryGive(model, model_packets, number++);
    }
    for (i = 0; i < list->count; i++) {
        model = &list->models[i];
        model->angleX = 192;
        model->y = 0;
        model->angleZ = 128;
    }
    for (i = 0; i < race_course->standingCount; i++) {
        u8 *parts;                                  /* not used */

        if (!(race_course->standing[i].flags & 1)) {
            continue;
        }
        model = &list->models[race_course->standing[i].model];
        parts = model->data + model->partsAt;
        MODEL_FADE[0] = 255;
        ModelSeeThroughSet(model, MODEL_FADE);
    }
}

/*
 * @routine chocobo 800A272C LoadRaceCourse
 * WHAT IT DOES: loads the files of a course from the disc.
 * HOW: the course's pictures, the models, the pictures for the class of the race and the course itself. The pictures go
 *      through the memory at 80110000 into the video memory, so the course has to come last.
 * Entry: the number of the course and the class of the race. Exit: nothing.
 */
void LoadRaceCourse(s32 course, s32 raceClass)
{
    s32 i;                                          /* not used */
    RECT courseArea = { 0x180, 0, 0x100, 0x100 };
    RECT classArea = { 0x140, 0x100, 0x180, 0x100 };

    if (course) {
        DiscReadPacked(RACE_SECTOR(961), 0x20000, (void *)0x80110000, 0);
    } else {
        DiscReadPacked(RACE_SECTOR(812), 0x20000, (void *)0x80110000, 0);
    }
    while (DiscStep()) {
    }
    LoadImage(&courseArea, (void *)0x80110000);
    DrawSync(0);
    if (course) {
        DiscReadPacked(RACE_SECTOR(1009), 0x1E000, (void *)0x80190000, 0);
    } else {
        DiscReadPacked(RACE_SECTOR(974), 0x1E800, (void *)0x80190000, 0);
    }
    while (DiscStep()) {
    }
    switch (raceClass) {
    case 0:
        DiscReadPacked(RACE_SECTOR(1113), 0x30000, (void *)0x80110000, 0);
        break;
    case 1:
        DiscReadPacked(RACE_SECTOR(1075), 0x30000, (void *)0x80110000, 0);
        break;
    case 2:
        DiscReadPacked(RACE_SECTOR(1047), 0x30000, (void *)0x80110000, 0);
        break;
    case 3:
        DiscReadPacked(RACE_SECTOR(1180), 0x30000, (void *)0x80110000, 0);
        break;
    }
    while (DiscStep()) {
    }
    LoadImage(&classArea, (void *)0x80110000);
    DrawSync(0);
    if (course) {
        DiscReadPacked(RACE_SECTOR(830), 0x6A000, (void *)0x80110000, 0);
    } else {
        DiscReadPacked(RACE_SECTOR(659), 0x7D000, (void *)0x80110000, 0);
    }
    while (DiscStep()) {
    }
}

/*
 * @routine chocobo 800A28D8 LoadRaceMusic
 * WHAT IT DOES: loads the four pieces of music of a race from the disc.
 * HOW: one after the other, each time waiting for the disc.
 * Entry: nothing. Exit: nothing.
 */
void LoadRaceMusic(void)
{
    LOAD_FILE(1225, 0x1000, race_song);
    LOAD_FILE(1226, 0x1000, betting_song);
    LOAD_FILE(1224, 0x800, race_won_song);
    LOAD_FILE(1223, 0x800, race_lost_song);
}
