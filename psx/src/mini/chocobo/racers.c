/* The six racers of a chocobo race: what they can do, how they are set up, and how they run each frame. */
#include "ff7.h"
#include "gte.h"
#define course_record D_800B74F8_word
#include "chocobo.h"
#undef course_record

/* The names of the other racers: a list of whole ones, or in the Japanese release three lists of halves. */
#ifdef JAPAN
#define RACER_NAMES 11
#define RACER_NAME_ROW 8
#define RIVAL_NAME_LETTERS 8
#else
#define RACER_NAMES 43
#define RIVAL_NAME_LETTERS 7
#endif

/* How wide the lanes the racers may use are, of the 256 parts of the course. */
#define LANE_LEAST 48
#define LANE_MOST 216

/* The size and the steps of the course as one record. Most of the code uses the words by their own names. */
typedef struct {
    s32 unk00;
    s32 steps;
    CourseSegment *segments;
} CourseRecord;

extern CourseRecord course_record;

/* The segments of the record, by their address. */
#define COURSE_SEGMENTS (*(CourseSegment **)((s32)&course_record + 8))

/* Bits that stay of a fraction of the way: the sign and what is less than one unit. */
#define FRACTION_BITS 0x80000FFF

/* Red, green and blue, each a 16-bit number in bytes. */
#define SET_RIDER_TINT(red, green, blue) { \
    model_tint[0][0] = (red); \
    model_tint[0][1] = 0; \
    model_tint[0][2] = (green); \
    model_tint[0][3] = 0; \
    model_tint[0][4] = (blue); \
    model_tint[0][5] = 0; \
    model_tint[0][6] = 1; \
}

/*
 * @routine chocobo 800A3308 ApplyRacerTrait
 * WHAT IT DOES: gives a racer one of thirteen traits that change how it runs a race.
 * HOW: 1 and 3 move the place of its spurt, 2, 8 and 11 change its stamina, 4 makes it a sprinter, 5 takes the spurt away,
 *      6 makes it as clever as can be, 9 and 10 leave it one weak ground of two, 11 lets it bolt at the start, 12 keeps it
 *      at one speed, 13 gives it the worst row of hints. 7 sets a flag this part does not read.
 * Entry: the number of the racer and of the trait; the American release only ever asks for 0, which does nothing. In the
 *        Japanese release each half of a name brings a trait. Exit: nothing.
 */
void ApplyRacerTrait(s32 number, s32 trait)
{
    Racer *racer = &racers[number];

    switch (trait) {
    case 1:
        racer->spurtSegment = race_course->spurtSegment + 20;
        break;
    case 2:
        racer->fullStamina += racer->fullStamina * 4 / 3;
        racer->stamina = racer->fullStamina;
        break;
    case 3:
        racer->spurtSegment = race_course->spurtSegment - 20;
        break;
    case 4:
        racer->kind = 2;
        break;
    case 5:
        racer->maySpurt = 0;
        break;
    case 6:
        racer->intelligence = 100;
        racer->hintRow = 0;
        racer->tactic = 3;
        break;
    case 7:
        racer->hasTraitSeven = -1;
        break;
    case 8:
        racer->fullStamina /= 2;
        racer->stamina = racer->fullStamina;
        break;
    case 9:
        racer->groundMask &= 2;
        break;
    case 10:
        racer->groundMask &= 1;
        break;
    case 11:
        racer->bolts = -1;
        if (rand() & 1) {
            racer->fullStamina /= 2;
        }
        break;
    case 12:
        racer->isEven = -1;
        break;
    case 13:
        racer->hintRow = 3;
        break;
    }
}

/*
 * @routine chocobo 800A34A8 SetUpRacers
 * WHAT IT DOES: sets up the six racers at the start of a race.
 * HOW: spreads them over the course and mixes their lanes. The player's chocobo takes its values from the entry record, the
 *      others roll theirs by the class of the race. How clever a racer is chooses its row of hints. The famous rival, if he
 *      runs, is a copy of racer 0 and a little better. Names come from a list that is mixed first. In the
 *      Japanese release a name is put together from two halves, and each half brings the racer a trait. Last, the riders of
 *      the other racers are tinted by their tactic.
 * Entry: the course and the entry record. Exit: nothing.
 */
void SetUpRacers(void)
{
    VECTOR way;
#ifndef JAPAN
    s32 names[RACER_NAMES];
#endif
    SVECTOR place;
    SVECTOR aim;
    Racer *racer;
    Model *model;
    s16 i;
    s32 j;
    s32 rest;

    for (i = 0; i < RACERS; i++) {
        racer = &racers[i];
        racer->lane = i * 224 / 6 + 16;
    }
    for (i = 0; i < 40; i++) {
        s32 a = rand() % 6;
        s32 b = rand() % 6;
        s32 old;

        old = racers[a].lane;
        racers[a].lane = racers[b].lane;
        racers[b].lane = old;
    }
    for (i = 0; i < RACERS; i++) {
        racer = &racers[i];
        if (player_takes_part && i == 0) {
            racer->sprintSpeed = race_entry.sprintSpeed[0] + race_entry.sprintSpeed[1] * 256;
            racer->cruiseSpeed = race_entry.cruiseSpeed[0] + race_entry.cruiseSpeed[1] * 256;
            racer->acceleration = race_entry.acceleration;
            racer->response = race_entry.response;
            racer->tactic = rand() % 4;
            racer->stamina = racer->fullStamina = race_entry.stamina[0] + race_entry.stamina[1] * 256;
            racer->isAutomatic = 1;
            racer->kind = race_entry.kind;
            racer->unreadIntelligence = racer->intelligence / 10;
            switch (race_entry.colour) {
            case 1:
                racer->groundMask = 1;
                break;
            case 2:
                racer->groundMask = 2;
                break;
            case 3:
            case 4:
                racer->groundMask = 0;
                break;
            default:
                racer->groundMask = 3;
                break;
            }
            racer->intelligence = race_entry.intelligence;
        } else {
            racer->sprintSpeed = race_classes[race_entry.raceClass].sprintSpeed + rand() % race_classes[race_entry.raceClass].sprintRange;
            racer->cruiseSpeed = race_classes[race_entry.raceClass].cruiseSpeed + rand() % race_classes[race_entry.raceClass].cruiseRange;
            racer->acceleration = 50;
            racer->response = 100;
            racer->tactic = rand() % 4;
            racer->stamina = racer->fullStamina = race_classes[race_entry.raceClass].sprintSpeed + rand() % 300;
            racer->isAutomatic = 1;
            racer->kind = rand() & 7 ? 0 : 2;
            racer->unreadIntelligence = racer->intelligence / 10;
            racer->groundMask = 3;
            racer->intelligence = (rand() & 1) * 50 + 50;
        }
        if (racer->intelligence < 40) {
            racer->hintRow = 3;
            racer->sideStep = (40 - racer->intelligence) / 10;
        } else if (racer->intelligence < 60) {
            racer->hintRow = 2;
            racer->sideStep = (60 - racer->intelligence) / 5;
        } else if (racer->intelligence < 80) {
            racer->hintRow = 1;
            racer->sideStep = (80 - racer->intelligence) / 5;
        } else {
            racer->hintRow = 0;
            racer->sideStep = (110 - racer->intelligence) / 5;
        }
        racer->unreadIntelligence = racer->intelligence / 8;
        racer->spurtSegment = race_course->spurtSegment;
        racer->rank = i;
        racer->speed = racer->cruiseSpeed / 2;
        racer->wantedSpeed = racer->cruiseSpeed;
        racer->segment = 10;
        racer->next = 11;
        racer->framesOffTrack = 0;
        racer->maySpurt = -1;
        racer->bolts = 0;
        racer->clearedAtStart = 0;
        racer->hasTraitSeven = 0;
        racer->isEven = 0;
        rest = 256 - racer->lane;
        racer->startLane = racer->lane;
        racer->place.vx = BETWEEN_EDGES(course_segments[racer->segment], vx, racer->lane, rest);
        racer->place.vy = BETWEEN_EDGES(course_segments[racer->segment], vy, racer->lane, rest);
        racer->place.vz = BETWEEN_EDGES(course_segments[racer->segment], vz, racer->lane, rest);
        racer->start.vx = racer->place.vx;
        racer->start.vy = racer->place.vy;
        racer->start.vz = racer->place.vz;
        racer->aim.vx = BETWEEN_EDGES(course_segments[racer->next], vx, racer->lane, rest);
        racer->aim.vy = BETWEEN_EDGES(course_segments[racer->next], vy, racer->lane, rest);
        racer->aim.vz = BETWEEN_EDGES(course_segments[racer->next], vz, racer->lane, rest);
        racer->turn.vx = 0;
        racer->turn.vy = 0;
        racer->turn.vz = 0;
        racer->aimTurn.vx = 0;
        racer->aimTurn.vy = 0;
        racer->aimTurn.vz = 0;
        racer->turn.vy = GetRacePointsAngle(&course_segments[10].left, &course_segments[11].left);
        racer->finishPlace = 0;
        racer->frame = 0;
        racer->frameStep = racer->speed / animation_divisor;
        racer->hasFinished = 0;
        racer->animation = 0;
        way.vx = racer->aim.vx - racer->place.vx;
        way.vy = racer->aim.vy - racer->place.vy;
        way.vz = racer->aim.vz - racer->place.vz;
        VectorNormal(&way, &way);
        racer->aimTurn.vy = GetRaceDirectionAngle(way.vx, way.vz);
        racer->turn.vy = racer->aimTurn.vy;
    }
    if (race_entry.hasRival) {
        place = racers[1].place;
        aim = racers[1].aim;
        racers[1] = racers[0];
        racers[1].place = place;
        racers[1].start = place;
        racers[1].aim = aim;
        racers[1].fullStamina += racers[1].fullStamina / 4;
        racers[1].stamina += racers[1].stamina / 4;
        racers[1].cruiseSpeed += racers[1].cruiseSpeed / 10;
        racers[1].sprintSpeed += racers[1].sprintSpeed / 10;
        racers[1].acceleration = 100;
        racers[1].intelligence = 100;
        racers[1].rider = 2;
        racers[1].tactic = 3;
        racers[1].groundMask = 0;
        racers[1].rider = 9;
        racers[1].chocobo = 1;
    }
#ifndef JAPAN
    for (j = RACER_NAMES - 1; j >= 0; j--) {
        names[j] = j;
    }
    for (j = 0; j < 200; j++) {
        s32 a = rand() % RACER_NAMES;
        s32 b = rand() % RACER_NAMES;
        s32 old;

        old = names[a];
        names[a] = names[b];
        names[b] = old;
    }
#endif
    for (i = 0; i < RACERS; i++) {
        s32 n;

        if (race_entry.hasRival && i == 1) {
            for (n = 0; n < RIVAL_NAME_LETTERS; n++) {
                racers[i].name[n] = rival_name[n];
            }
        } else {
#ifdef JAPAN
            u8 *halves;
            u8 *letter;
            s32 firstLength;
            s32 secondLength;
            s32 first;
            s32 second;

            switch (rand() % 3) {
            case 0:
                firstLength = 3;
                secondLength = 3;
                halves = racer_names_three_three;
                break;
            case 1:
                firstLength = 2;
                secondLength = 4;
                halves = racer_names_two_four;
                break;
            case 2:
                firstLength = 4;
                secondLength = 2;
                halves = racer_names_four_two;
                break;
            }
            first = rand() % RACER_NAMES * RACER_NAME_ROW;
            letter = &halves[first];
            for (n = 0; n < firstLength; n++) {
                racers[i].name[n] = *letter++;
            }
            second = rand() % RACER_NAMES * RACER_NAME_ROW;
            letter = &halves[second] + firstLength;
            for (n = 0; n < secondLength; n++) {
                racers[i].name[n + firstLength] = *letter++;
            }
            racers[i].name[n + firstLength] = 255;
            if (player_takes_part && i) {
                s32 firstTrait = halves[first + 6];
                s32 secondTrait = halves[second + 7];

                ApplyRacerTrait(i, firstTrait);
                ApplyRacerTrait(i, secondTrait);
            }
#else
            u8 *letter = racer_names[names[i]];

            for (n = 0; n < 6; n++) {
                racers[i].name[n] = *letter++;
            }
            racers[i].name[n] = 255;
            if (player_takes_part && i) {
                ApplyRacerTrait(i, 0);
                ApplyRacerTrait(i, 0);
            }
#endif
        }
    }
    if (player_takes_part) {
        *(s32 *)&racers[0].name[0] = *(s32 *)&race_entry.name[0];
        *(s16 *)&racers[0].name[4] = *(s16 *)&race_entry.name[4];
        racers[0].name[6] = 255;
    }
    for (i = 0; i < RACERS; i++) {
        racer = &racers[i];
        model = &race_models->models[racer->rider];
        if (race_entry.hasRival && i == 1) {
            continue;
        }
        if (player_takes_part && i == 0) {
            continue;
        }
        switch (racer->tactic) {
        case 0:
            SET_RIDER_TINT(0, 0, 0);
            break;
        case 1:
            SET_RIDER_TINT(64, 64, 0);
            break;
        case 2:
            SET_RIDER_TINT(64, 16, 0);
            break;
        case 3:
            SET_RIDER_TINT(0, 16, 64);
            break;
        }
        picture_number[0] = 0;
        ModelTint(model, model_tint[0]);
        picture_number[0] = 1;
        ModelTint(model, model_tint[0]);
    }
}

/*
 * @routine chocobo 800A44E4 MoveRacers
 * WHAT IT DOES: moves all racers on by one frame, and the camera's racer after them.
 * HOW: sorts the racers by how far along the course they are and gives each its rank first. The one in the last place is
 *      kept too: it runs a little faster.
 * Entry: nothing. Exit: nothing.
 */
void MoveRacers(void)
{
    s32 steps[RACERS];
    s32 order[RACERS];
    s32 i, j;
    s32 old;

    for (i = 0; i < RACERS; i++) {
        steps[i] = racers[i].segment;
        order[i] = i;
    }
    for (i = 0; i < RACERS; i++) {
        for (j = i; j < RACERS; j++) {
            if (steps[i] < steps[j]) {
                old = steps[i];
                steps[i] = steps[j];
                steps[j] = old;
                old = order[i];
                order[i] = order[j];
                order[j] = old;
            }
        }
    }
    for (i = 0; i < RACERS; i++) {
        racers[order[i]].rank = i;
    }
    last_racer = order[5];
    for (i = 0; i < RACERS; i++) {
        MoveRacer(i);
    }
    if (player_takes_part) {
        MoveCameraRacer(1);
    } else {
        MoveCameraRacer(0);
    }
}

/*
 * @routine chocobo 800A4888 MoveRacer
 * WHAT IT DOES: moves one racer on by one frame, lets it bump into others and places its two models.
 * HOW: before the start it runs on the spot; when it has come to a stand it shows how it feels about its place. Two racers
 *      nearer than 150 push each other apart, each by the other's speed, and the one that ran into the other loses an
 *      eighth of its own. The player hears it, at most once in thirty frames. A racer that is off the screen is marked so and
 *      its models stay where they were.
 * Entry: the number of the racer. Exit: nothing; whether it is seen and how far away it is go into two tables.
 */
void MoveRacer(s16 number)
{
    DVECTOR at;
    VECTOR way;
    s32 flags;
    s32 depth;
    Racer *racer;
    Racer *other;
    s32 i;
    s32 distance;
    s32 far;
    s32 turn;
    Model *model;
    ModelAnimation *animations;
    s32 ownPart;
    s32 otherPart;

    racer = &racers[number];
    if (!race_has_started) {
        racer->animation = 3;
        racer->frameStep = 256;
        racer->speed = 10;
    } else if (racer->speed) {
        RunRacer(number);
        racer->frameStep = racer->speed / animation_divisor;
    } else {
        standing_racer_frames++;
        if (race_entry.hasRival && racer->chocobo == 1) {
            switch (racer->finishPlace) {
            case 1:
                racer->animation = 2;
                break;
            case 2:
                racer->animation = 3;
                break;
            default:
                racer->animation = 4;
                break;
            }
        } else {
            switch (racer->finishPlace) {
            case 1:
                racer->animation = 2;
                break;
            case 6:
                racer->animation = 4;
                break;
            default:
                racer->animation = 3;
                break;
            }
        }
        racer->frameStep = 256;
    }
    racer->frame += racer->frameStep;
    racer->framesRun += racer->frameStep;
    model = &race_models->models[racer->chocobo];
    animations = MODEL_ANIMATIONS(model);
    if (racer->frame >> 8 >= animations[racer->animation].frameCount) {
        if (racer->shownAnimation != racer->animation) {
            racer->shownAnimation = racer->animation;
            racer->frame = 0;
        } else {
            racer->frame &= 0xFF;
        }
    }
    for (i = 0; i < RACERS; i++) {
        if (i == number) {
            continue;
        }
        other = &racers[i];
        distance = racer->place.vx - other->place.vx;
        far = racer->place.vz - other->place.vz;
        distance = SquareRoot0(distance * distance + far * far);
        if (distance < 150) {
            if (other->hasFinished) {
                other->speed = racer->speed;
                racer->speed = 10;
            }
            if (!other->speed || !racer->speed) {
                continue;
            }
            way.vx = racer->place.vx - other->place.vx;
            way.vy = 0;
            way.vz = racer->place.vz - other->place.vz;
            ownPart = 0x80000 / other->speed;
            VectorNormal(&way, &way);
            otherPart = 0x80000 / racer->speed;
            turn = GetRaceDirectionAngle(way.vx, way.vz);
            if (racer->chocobo == 0 && racer->bumpWait < 0) {
                SoundCommand *sound = (SoundCommand *)sound_command;
                s32 softer;

                racer->bumpWait = 30;
                softer = racer_depths[number] >> 5;
                sound->command = 163;
                sound->values[0] = 127 - softer;
                RunSoundCommand();
                sound->command = 43;
                sound->values[0] = racer->lane / 2;
                sound->values[1] = (rand() & 1) + 276;
                RunSoundCommand();
            }
            if (ownPart) {
                racer->place.vx += rsin(turn) / ownPart;
                racer->place.vz += -rcos(turn) / ownPart;
                racer->speed -= racer->speed / 8;
                if (racer->speed < 100) {
                    racer->speed = 100;
                }
            }
            if (otherPart) {
                other->place.vx -= rsin(turn) / otherPart;
                other->place.vz -= -rcos(turn) / otherPart;
            }
        }
        if (racer->kind == 2 && distance < 170) {
            rand();
        }
    }
    gte_ldv0(&racer->place);
    gte_rtps();
    racers_seen[number] = 0;
    gte_stflg(&flags);
    if (flags >= 0) {
        gte_stsxy(&at);
        gte_stszotz(&depth);
        if (depth < 2200 && at.vx > -20 && at.vx < 350 && at.vy > 0 && at.vy < 300) {
            race_models->models[racer->rider].angleY = race_models->models[racer->chocobo].angleY = -(racer->turn.vy >> 4);
            race_models->models[racer->rider].x = race_models->models[racer->chocobo].x = racer->place.vx;
            race_models->models[racer->rider].y = race_models->models[racer->chocobo].y = racer->place.vy;
            race_models->models[racer->rider].z = race_models->models[racer->chocobo].z = racer->place.vz;
            racers_seen[number] = -1;
            racer_depths[number] = depth;
        }
    }
}

/*
 * @routine chocobo 800A500C RunRacer
 * WHAT IT DOES: runs one racer for one frame: what speed and lane it wants, where that takes it and whether it is in.
 * HOW: the step of the course it is on is the first whose line it has not crossed. When it comes to a new one it thinks:
 *      its tactic changes the speed it wants and when it sprints, both of which cost stamina, and a row of the course's hints
 *      gives its lane. The player does the same with the buttons: faster, slower, sprint, left and right. Bad ground, a lack
 *      of stamina and a leading rank slow it down. When it has not crossed a line for 16 frames it is put back on the course.
 *      Ten steps before the end it takes the next free place. Last it turns towards its aim, moves, and takes on the height of
 *      the ground.
 * Entry: the number of the racer. Exit: nothing; the winner, the second place and the spurt have globals of their own.
 */
void RunRacer(s16 number)
{
    VECTOR edge;
    VECTOR way;
    VECTOR up;
    VECTOR ahead;
    VECTOR target;
    Racer *racer;
    SVECTOR *left;
    SVECTOR *right;
    s32 oldSpeed;
    s32 rest;
    s32 i, j;
    s32 n;
    CourseSegment *course;
    s32 step;
    s16 cue;
    s32 height;

    racer = &racers[number];
    if (racer->hasFinished) {
        racer->speed -= (racer->finishPlace + 1) * 80 + racer->speed / 64;
        if (racer->speed < 100) {
            racer->speed = 0;
        } else {
            racer->animation = 0;
            racer->sprint = 0;
            if (racer->kind == 2) {
                racer->frame = 0;
                racer->animation = 1;
                racer->speed -= 50;
            }
        }
    }
    oldSpeed = racer->speed;
    left = &course_segments[racer->next].left;
    right = &course_segments[racer->next].right;
    edge.vx = right->vx - left->vx;
    edge.vy = 0;
    edge.vz = right->vz - left->vz;
    way.vx = racer->place.vx - left->vx;
    way.vy = 0;
    way.vz = racer->place.vz - left->vz;
    OuterProduct12(&edge, &way, &edge);
    if (edge.vy >= 0) {
        racer->framesOffTrack = 0;
        j = racer->segment + 20;
        for (i = racer->segment - 5; i < j; i++) {
            n = (i + course_length) % course_length;
            left = &course_segments[n].left;
            right = &course_segments[n].right;
            edge.vx = right->vx - left->vx;
            edge.vy = 0;
            edge.vz = right->vz - left->vz;
            way.vx = racer->place.vx - left->vx;
            way.vy = 0;
            way.vz = racer->place.vz - left->vz;
            OuterProduct12(&edge, &way, &edge);
            if (edge.vy < 0) {
                break;
            }
        }
        racer->segment = racer->next;
        racer->next = n + course_length;
        racer->next = racer->next % course_length;
        if (number || !player_takes_part || racer->isAutomatic) {
            if (rand() < 5000) {
                switch (racer->tactic) {
                case 3:
                    if (racer->spurtSegment < racer->segment) {
                        racer->lane = (racer->lane * 7 + racer->startLane) / 8;
                    }
                case 0:
                    for (i = 0; i < RACERS; i++) {
                        if (racers[i].rank == 0) {
                            break;
                        }
                    }
                    if (i != number) {
                        if (racers[i].rank - racer->rank > 30) {
                            racer->push = 10;
                        } else if (racer->wantedSpeed > racer->cruiseSpeed * 5 / 4) {
                            racer->push = -5;
                        } else if (racer->wantedSpeed < racer->cruiseSpeed) {
                            racer->push = 3;
                        } else {
                            racer->push = 0;
                        }
                    }
                    break;
                case 1:
                    if (last_racer == number) {
                        if (racer->sprint == 0) {
                            racer->sprint = rand() & 0x28;
                        }
                    } else if (racer->wantedSpeed > racer->cruiseSpeed * 5 / 4) {
                        racer->push = -5;
                    } else if (racer->wantedSpeed < racer->cruiseSpeed * 9 / 10) {
                        racer->push = 3;
                    } else {
                        racer->push = 0;
                    }
                    break;
                case 2:
                    if (racer->stamina > racer->fullStamina / 3) {
                        racer->push = 20;
                        if (racer->spurtSegment > racer->segment && racer->maySpurt) {
                            racer->sprint = 10;
                        }
                    } else if (racer->wantedSpeed > racer->cruiseSpeed * 10 / 9) {
                        racer->push = -10;
                    } else {
                        racer->push = 2;
                    }
                    break;
                }
                if (racer->spurtSegment < racer->segment && racer->tactic != 2) {
                    if (racer->maySpurt) {
                        racer->sprint = 50;
                    }
                    if (racer->sprint) {
                        spurt_has_begun = -1;
                    }
                    racer->lane = (racer->lane * 7 + racer->startLane) / 8;
                }
            }
            racer->meanLane = (racer->meanLane + racer->lane) / 2;
        } else {
            if (racer->spurtSegment < racer->segment && racer->sprint) {
                spurt_has_begun = -1;
            }
            if (racer->stamina > 0 && !racer->hasFinished) {
                if (race_buttons & PAD_FASTER) {
                    racer->push = 2;
                }
                if (race_buttons & PAD_SLOWER) {
                    racer->push = -2;
                }
                if (race_buttons & PAD_SPURT && racer->stamina > 0) {
                    racer->sprint = 2;
                }
            }
        }
        if ((rand() & 0x3F) < racer->response && racer->sprint == 0) {
            racer->wantedSpeed += racer->wantedSpeed * racer->push / 100;
            i = racer->cruiseSpeed * 5 / 4;
            if (racer->wantedSpeed > i) {
                racer->wantedSpeed = i;
            }
            if (racer->stamina < 0) {
                racer->wantedSpeed = racer->cruiseSpeed;
            }
            if (racer->wantedSpeed > racer->cruiseSpeed) {
                racer->stamina -= (racer->wantedSpeed - racer->cruiseSpeed) / 128;
            }
            if (racer->push > 0) {
                racer->push--;
            } else if (racer->push < 0) {
                racer->push++;
            }
        }
        if (racer->sprint) {
            racer->sprint--;
            if (racer->sprint < 0) {
                racer->sprint = 0;
            }
            racer->stamina -= racer->fullStamina / 300;
            if (racer->stamina <= 0) {
                racer->sprint = 0;
                racer->stamina = 0;
            }
            if (racer->sprint == 0) {
                racer->animation = 0;
            } else {
                racer->animation = 1;
            }
            if (racer->bolts && frames_since_start < 150) {
                racer->pace = 5500;
            } else {
                racer->pace = racer->sprintSpeed;
            }
        } else if (racer->isEven) {
            racer->pace = racer->cruiseSpeed;
        } else {
            racer->pace += (racer->wantedSpeed - racer->pace) * racer->acceleration / 100;
        }
        if (racer->rank > 1 && racer->kind == 1) {
            racer->pace = racer->pace * 9 / 10;
        }
        if (!racer->isAutomatic && player_takes_part) {
            if ((rand() & 0x3F) < racer->response) {
                if (race_buttons & PAD_LEFT) {
                    racer->lane += racer->sideStep + racer->response / 32;
                }
                if (race_buttons & PAD_RIGHT) {
                    racer->lane -= racer->sideStep + racer->response / 32;
                }
            }
            if (race_buttons & 0xFFFF && racer->response < (rand() & 0x1F)) {
                i = 25 - racer->response / 2;
                racer->lane += ((rand() & 3) - 1) * i;
                if (racer->stamina > 0 && (rand() & 7) == 0) {
                    racer->stamina -= racer->fullStamina / 500;
                    if (racer->kind == 2) {
                        racer->sprint = 10;
                    } else {
                        racer->speed -= racer->speed / 4;
                    }
                }
            }
        } else {
            i = race_course->hints[racer->segment].lane[racer->hintRow];
            i -= racer->lane;
            if (i < 0) {
                if (-i > racer->sideStep) {
                    i = -racer->sideStep + racer->laneOffset;
                }
            } else if (i > racer->sideStep) {
                i = racer->sideStep + racer->laneOffset;
            }
            for (j = 0; j < RACERS; j++) {
                if (j == number) {
                    continue;
                }
                n = racer->segment - racers[j].segment;
                n = n < 0 ? -n : n;
                if (n < 20) {
                    n = racer->lane - racers[j].lane;
                    n = n < 0 ? -n : n;
                    if ((n < 16 && (rand() & 0x1F) == 0) || racer->hasFinished) {
                        i += ((rand() & 7) - 3) * 16;
                    }
                }
            }
            racer->lane += i;
        }
        if (!racer->hasFinished) {
            racer->speed = racer->pace + race_course->hints[racer->segment].speed[racer->hintRow] * racer->pace / 1024;
            if (racer->stamina <= 5) {
                racer->speed = racer->speed - racer->speed / 4;
                racer->animation = 5;
            } else if (last_racer == number) {
                racer->speed += racer->speed / 8;
            }
        }
        if (racer->sprint == 0 && racer->rank < 3) {
            if (racer->tactic != 2) {
                if (racer->segment < racer->spurtSegment) {
                    racer->speed -= racer->speed / (racer->rank + 7);
                }
            } else if (racer->segment < racer->spurtSegment) {
                racer->speed -= racer->speed / (racer->rank + 8);
            }
        }
        i = racer->groundMask & course_segments[racer->segment].ground;
        if (i) {
            racer->speed -= racer->speed * i / 4;
        }
        if (racer->lane > LANE_MOST) {
            racer->lane = LANE_MOST;
        } else if (racer->lane < LANE_LEAST) {
            racer->lane = LANE_LEAST;
        }
        course = COURSE_SEGMENTS;
        rest = 256 - racer->lane;
        step = racer->next;
        racer->aim.vx = BETWEEN_EDGES(course[step], vx, racer->lane, rest);
        racer->aim.vy = BETWEEN_EDGES(course[step], vy, racer->lane, rest);
        racer->aim.vz = BETWEEN_EDGES(course[step], vz, racer->lane, rest);
        step = (racer->next + 1) % course_length;
        target.vx = BETWEEN_EDGES(course[step], vx, racer->lane, rest);
        target.vy = BETWEEN_EDGES(course[step], vy, racer->lane, rest);
        target.vz = BETWEEN_EDGES(course[step], vz, racer->lane, rest);
        ahead.vx = target.vx - racer->place.vx;
        ahead.vy = 0;
        ahead.vz = target.vz - racer->place.vz;
        VectorNormal(&ahead, &ahead);
        racer->aimTurn.vy = GetRaceDirectionAngle(ahead.vx, ahead.vz);
        cue = course_segments[racer->segment].camera;
        if (cue) {
            StartRaceCamera(cue, number);
            course_segments[racer->segment - 1].camera = 0;
            course_segments[racer->segment].camera = 0;
            course_segments[racer->segment + 1].camera = 0;
        }
        cue = course_segments[racer->segment].right.pad;
        if (cue) {
            StartCourseModel(cue);
        }
    } else {
        s32 resetRest = 256 - racer->lane;

        racer->framesOffTrack++;
        if (racer->framesOffTrack > 15 && race_has_started && !racer->hasFinished) {
            racer->segment += 2;
            racer->next += 2;
            racer->place.vx = BETWEEN_EDGES(course_segments[racer->segment], vx, racer->lane, resetRest);
            racer->place.vy = BETWEEN_EDGES(course_segments[racer->segment], vy, racer->lane, resetRest);
            racer->place.vz = BETWEEN_EDGES(course_segments[racer->segment], vz, racer->lane, resetRest);
            racer->aim.vx = BETWEEN_EDGES(course_segments[racer->next], vx, racer->lane, resetRest);
            racer->aim.vy = BETWEEN_EDGES(course_segments[racer->next], vy, racer->lane, resetRest);
            racer->aim.vz = BETWEEN_EDGES(course_segments[racer->next], vz, racer->lane, resetRest);
            racer->speed = racer->pace = racer->wantedSpeed = racer->cruiseSpeed;
            racer->framesOffTrack = 0;
            ahead.vx = racer->aim.vx - racer->place.vx;
            ahead.vy = 0;
            ahead.vz = racer->aim.vz - racer->place.vz;
            VectorNormal(&ahead, &ahead);
            racer->aimTurn.vy = GetRaceDirectionAngle(ahead.vx, ahead.vz);
            racer->turn.vy = racer->aimTurn.vy;
        }
    }
    if (racer->segment > course_length - 10 && !racer->hasFinished) {
        racer->hasFinished = -1;
        racer->aim.vx = racer->start.vx;
        racer->aim.vy = racer->start.vy;
        racer->aim.vz = racer->start.vz;
        i = 1;
        for (j = 0; j < RACERS; j++) {
            if (racers[j].finishPlace >= i) {
                i = racers[j].finishPlace + 1;
            }
        }
        racer->finishPlace = i;
        if (i == 1) {
            winning_racer = number;
            if (!player_takes_part) {
                sound_command[0] = 16;
                sound_first_value = (s32)race_won_song;
                RunSoundCommand();
            }
        }
        if (i == 2) {
            second_place_taken = -1;
        }
        if (player_takes_part && !number) {
            if (racers[0].finishPlace == 1) {
                sound_first_value = (s32)race_won_song;
            } else {
                sound_first_value = (s32)race_lost_song;
            }
            sound_command[0] = 16;
            RunSoundCommand();
        }
    }
    if (racer->turn.vy - racer->aimTurn.vy > 3000) {
        racer->turn.vy -= 0x1000;
    }
    if (racer->turn.vy - racer->aimTurn.vy < -3000) {
        racer->turn.vy += 0x1000;
    }
    racer->turn.vy = (racer->turn.vy * 3 + racer->aimTurn.vy) / 4;
    if (oldSpeed) {
        racer->fraction.vx += rsin(racer->turn.vy) * oldSpeed / 64;
        racer->fraction.vz += -rcos(racer->turn.vy) * oldSpeed / 64;
        racer->place.vx += racer->fraction.vx / 0x1000;
        racer->place.vz += racer->fraction.vz / 0x1000;
        racer->fraction.vx &= FRACTION_BITS;
        racer->fraction.vz &= FRACTION_BITS;
    }
    edge.vx = course_segments[racer->next].right.vx - course_segments[racer->next].left.vx;
    edge.vy = course_segments[racer->next].right.vy - course_segments[racer->next].left.vy;
    edge.vz = course_segments[racer->next].right.vz - course_segments[racer->next].left.vz;
    way.vx = course_segments[racer->next].left.vx - course_segments[racer->segment].left.vx;
    way.vy = course_segments[racer->next].left.vy - course_segments[racer->segment].left.vy;
    way.vz = course_segments[racer->next].left.vz - course_segments[racer->segment].left.vz;
    OuterProduct12(&way, &edge, &up);
    if (up.vy) {
        i = ((course_segments[racer->segment].left.vx - racer->place.vx) * up.vx + (course_segments[racer->segment].left.vz - racer->place.vz) * up.vz + up.vy * course_segments[racer->segment].left.vy) / up.vy;
    } else {
        i = racer->place.vy;
    }
    height = (racer->lastHeight + i) / 2;
    racer->place.vy = height;
    racer->lastHeight = height;
}

/*
 * @routine chocobo 800A68D4 FollowRacerWithCamera
 * WHAT IT DOES: sets the camera's racer beside another racer, in the middle of the course.
 * HOW: copies the whole record, then works out place, aim and angle anew for the middle lane. Nothing happens when the
 *      camera's racer is that racer's copy already.
 * Entry: the number of the racer. Exit: nothing.
 */
void FollowRacerWithCamera(s32 number)
{
    VECTOR ahead;
    Racer *racer;
    s32 rest;

    if (copied_racer == number) {
        return;
    }
    copied_racer = number;
    racer = &racers[CAMERA_RACER];
    *racer = racers[number];
    racer->lane = 127;
    rest = 256 - racer->lane;
    racer->place.vx = BETWEEN_EDGES(course_segments[racer->segment], vx, racer->lane, rest);
    racer->place.vy = BETWEEN_EDGES(course_segments[racer->segment], vy, racer->lane, rest);
    racer->place.vz = BETWEEN_EDGES(course_segments[racer->segment], vz, racer->lane, rest);
    racer->aim.vx = BETWEEN_EDGES(course_segments[racer->next], vx, racer->lane, rest);
    racer->aim.vy = BETWEEN_EDGES(course_segments[racer->next], vy, racer->lane, rest);
    racer->aim.vz = BETWEEN_EDGES(course_segments[racer->next], vz, racer->lane, rest);
    ahead.vx = racer->aim.vx - racer->place.vx;
    ahead.vy = 0;
    ahead.vz = racer->aim.vz - racer->place.vz;
    VectorNormal(&ahead, &ahead);
    racer->aimTurn.vy = GetRaceDirectionAngle(ahead.vx, ahead.vz);
}

/*
 * @routine chocobo 800A6B9C PlaceCameraRacer
 * WHAT IT DOES: sets the camera's racer on a given step of the course, with a given speed.
 * HOW: copies a racer's record for all else, and works out place, aim and angle for the middle lane.
 * Entry: the number of the racer that is copied, the speed and the step of the course. Exit: nothing.
 */
void PlaceCameraRacer(s32 number, s32 speed, s32 segment)
{
    VECTOR ahead;
    Racer *racer;
    s32 rest;
    s32 next;

    copied_racer = number;
    racer = &racers[CAMERA_RACER];
    *racer = racers[number];
    next = course_length + 1;
    next = (segment + next) % course_length;
    racer->next = next;
    racer->segment = segment;
    racer->lane = 127;
    rest = 256 - racer->lane;
    racer->speed = speed;
    racer->place.vx = BETWEEN_EDGES(course_segments[segment], vx, racer->lane, rest);
    racer->place.vy = BETWEEN_EDGES(course_segments[segment], vy, racer->lane, rest);
    racer->place.vz = BETWEEN_EDGES(course_segments[segment], vz, racer->lane, rest);
    racer->aim.vx = BETWEEN_EDGES(course_segments[next], vx, racer->lane, rest);
    racer->aim.vy = BETWEEN_EDGES(course_segments[next], vy, racer->lane, rest);
    racer->aim.vz = BETWEEN_EDGES(course_segments[next], vz, racer->lane, rest);
    ahead.vx = racer->aim.vx - racer->place.vx;
    ahead.vy = 0;
    ahead.vz = racer->aim.vz - racer->place.vz;
    VectorNormal(&ahead, &ahead);
    racer->aimTurn.vy = GetRaceDirectionAngle(ahead.vx, ahead.vz);
}
