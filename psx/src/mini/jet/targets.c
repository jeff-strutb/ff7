/* The coaster's targets: how they come, move, are shot and go again. */
#include "ff7.h"
#include "coaster.h"

#define TARGETS 100
#define SEE_THROUGH 1

/* the start of nearly every kind of target: its sound, and the path it moves on */
#define PLAY_START_SOUND(motion) \
    if ((motion)->params[17] != 0) { \
        PlayCoasterSound((motion)->params[17]); \
    }
#define TAKE_PATH(target, path, which) \
    CoasterChoosePath(path, which); \
    (target)->pathPlaces = coaster_path; \
    (target)->pathLength = coaster_path_length
/* it moves along its path; params[1] is 1 when it goes round and round */
#define MOVE_ALONG_PATH(motion) \
    (motion)->work[0] += (motion)->speed; \
    if ((motion)->params[1] == 1) { \
        (motion)->work[0] %= (motion)->work[1]; \
    } \
    if ((motion)->work[0] > (motion)->work[1]) { \
        (motion)->alive = 0; \
    }
/* it goes when the ride is past its last step */
#define END_WITH_STEP(motion) \
    if ((motion)->params[2] < coaster_step) { \
        (motion)->alive = 0; \
    }
#define TAKE_HIT(target, motion) \
    if ((motion)->hit != 0) { \
        HitCoasterTarget(target); \
    }

/*
 * @routine jet 800A3AAC SetUpCoasterTargets
 * WHAT IT DOES: Empties the table of targets and sets the sight, the beams and their power for the start.
 * HOW: The free places are a chain of numbers, each with the number of the next one.
 * Entry: nothing. Exit: the globals of the targets.
 */
void SetUpCoasterTargets(void)
{
    s32 i;

    for (i = 0; i < TARGETS; i++) {
        coaster_targets[i].id = -1;
        coaster_targets[i].isOn = 0;
    }
    coaster_first_free_target = 0;
    for (i = 0; i < TARGETS; i++) {
        coaster_free_targets[i] = i + 1;
    }
    coaster_power = 128;
    coaster_sight_x = 160;
    coaster_is_firing = 0;
    coaster_fire_delay = 0;
    coaster_sight_y = 120;
    coaster_target_step = 0;
    coaster_next_entry = 0;
    coaster_target_count = 0;
}

/*
 * @routine jet 800A3B58 CoasterChoosePath
 * WHAT IT DOES: Chooses the path a target moves on.
 * HOW: The loaded file has two sets of paths. The first one is for the targets, the second one is the tracks.
 * Entry: the number of the path, and the set, 0 or 1. Exit: coaster_path_length is its length, coaster_path its first place.
 */
inline void CoasterChoosePath(u8 path, u8 which)
{
    s32 *lengths;
    s32 *offsets;
    s32 offset;

    if (which == 0) {
        lengths = coaster_path_lengths;
        offsets = coaster_path_offsets;
        coaster_path_length = lengths[path];
        offset = offsets[path];
        coaster_path = (SVECTOR *)(coaster_paths + offset);
    }
    if (which == 1) {
        lengths = coaster_loaded_track_lengths;
        offsets = coaster_loaded_track_offsets;
        coaster_path_length = lengths[path];
        offset = offsets[path];
        coaster_path = (SVECTOR *)(coaster_tracks + offset);
    }
}

/*
 * @routine jet 800A3C04 GetTargetPathPlace
 * WHAT IT DOES: Works out where a target on a path stands.
 * HOW: The upper half of the place is the point of the path, the lower half the way to the next one. The paths have y
 *      and z the other way round than the world, so both change their sign unless the values are wanted as they are.
 * Entry: the place, the path, where the position goes, and 1 to leave the signs. Exit: the position is set.
 */
void GetTargetPathPlace(u32 place, SVECTOR *path, VECTOR *position, u8 isPlain)
{
    SVECTOR first;
    SVECTOR second;
    VECTOR step;
    s32 part;
    s32 point;

    point = place >> 16;
    part = place & 0xFFFF;
    first.vx = path[point].vx;
    first.vy = path[point].vy;
    first.vz = path[point].vz;
    second.vx = path[point + 1].vx;
    second.vy = path[point + 1].vy;
    second.vz = path[point + 1].vz;
    step.vx = second.vx - first.vx;
    step.vy = second.vy - first.vy;
    step.vz = second.vz - first.vz;
    step.vx *= part;
    step.vy *= part;
    step.vz *= part;
    step.vx >>= 16;
    step.vy >>= 16;
    step.vz >>= 16;
    if (isPlain == 0) {
        position->vx = path[point].vx + step.vx;
        position->vy = -path[point].vy - step.vy;
        position->vz = -path[point].vz - step.vz;
    } else {
        position->vx = path[point].vx + step.vx;
        position->vy = path[point].vy + step.vy;
        position->vz = path[point].vz + step.vz;
    }
}

/*
 * @routine jet 800A3D50 CoasterDrawSight
 * WHAT IT DOES: Draws the sight.
 * HOW: A picture of 32 by 32 with its middle at the sight's place, in the second entry of the ordering table.
 * Entry: the display. Exit: the next packet stands in the display.
 */
void CoasterDrawSight(Display *display)
{
    POLY_FT4 *sight;
    s16 x;
    s16 y;

    sight = display->packets.ft4;
    x = coaster_sight_x;
    y = coaster_sight_y;
    SET_XY4(sight, x - 16, y - 16, x + 16, y - 16, x - 16, y + 16, x + 16, y + 16);
    SET_RGB(sight, 128, 128, 128);
    SET_UV4(sight, 0, 0, 0x40, 0, 0, 0x40, 0x40, 0x40);
    sight->tpage = coaster_picture_pages[0];
    sight->clut = coaster_picture_colours[0];
    SetSemiTrans(sight, 0);
    addPrim(&display->ot[1], sight);
    sight++;
    display->packets.ft4 = sight;
}

/*
 * @routine jet 800A3E58 CoasterDrawBeams
 * WHAT IT DOES: Draws the two beams from the car's guns to the sight, when they are fired in this frame.
 * HOW: Each is a see-through polygon that comes to a point at the sight. At the gun it is as wide as a quarter of the
 *      power. The texture moves on with each shot.
 * Entry: nothing. Exit: the next packet stands in the display.
 */
void CoasterDrawBeams(void)
{
    POLY_FT4 *beam;
    s16 width;

    if (coaster_is_firing == 1) {
        beam = coaster_display->packets.ft4;
        width = coaster_power >> 3;
        SET_XY4(beam, coaster_left_gun_x + width, coaster_left_gun_y, coaster_sight_x, coaster_sight_y,
                coaster_left_gun_x - width, coaster_left_gun_y, coaster_sight_x, coaster_sight_y);
        SET_RGB(beam, 128, 128, 128);
        SET_UV4(beam, 0x20 - coaster_beam_phase, 0, 0x20 - coaster_beam_phase, 0x40,
                0x10 - coaster_beam_phase, 0, 0x10 - coaster_beam_phase, 0x40);
        beam->tpage = coaster_picture_pages[1];
        beam->clut = coaster_picture_colours[1];
        SetSemiTrans(beam, SEE_THROUGH);
        addPrim(&coaster_display->ot[1], beam);
        beam++;
        SET_XY4(beam, coaster_right_gun_x + width, coaster_right_gun_y, coaster_sight_x, coaster_sight_y,
                coaster_right_gun_x - width, coaster_right_gun_y, coaster_sight_x, coaster_sight_y);
        SET_RGB(beam, 128, 128, 128);
        SET_UV4(beam, 0x20 - coaster_beam_phase, 0, 0x20 - coaster_beam_phase, 0x40,
                0x10 - coaster_beam_phase, 0, 0x10 - coaster_beam_phase, 0x40);
        beam->tpage = coaster_picture_pages[1];
        beam->clut = coaster_picture_colours[1];
        SetSemiTrans(beam, SEE_THROUGH);
        addPrim(&coaster_display->ot[1], beam);
        beam++;
        coaster_display->packets.ft4 = beam;
    }
}

/*
 * @routine jet 800A40F4 AddCoasterTarget
 * WHAT IT DOES: Puts a new target on the track.
 * HOW: Takes a free place, copies the record into it and makes a node for its model. The corners the shots are tried
 *      with are the middles of the six sides of the model's box. Nothing happens when 99 are there.
 * Entry: the record, and the target it hangs on, 0 for none. Exit: its number, which has no value when there was no
 *      room.
 */
s16 AddCoasterTarget(Target *from, s16 parent)
{
    s16 id;
    s16 model;
    s16 x1;
    s16 x2;
    s16 y1;
    s16 y2;
    s16 z1;
    s16 z2;

    if (coaster_target_count < TARGETS - 1) {
        coaster_target_count++;
        id = TakeTargetSlot();
        coaster_targets[id] = *from;
        model = from->motion.model;
        coaster_targets[id].id = id;
        coaster_targets[id].isOn = 1;
        if (parent == 0) {
            coaster_targets[id].node = CreateCoasterInstance(model, 0, 0, 1, &coaster_root_node, from->x, from->y, from->z,
                                                    from->turn.vx, from->turn.vy, from->turn.vz);
        } else {
            coaster_targets[id].node = CreateCoasterInstance(model, 0, 0, 1, coaster_targets[parent].node, from->x, from->y,
                                                    from->z, from->turn.vx, from->turn.vy, from->turn.vz);
        }
        x1 = coaster_model_table[model].x1;
        x2 = coaster_model_table[model].x2;
        y1 = coaster_model_table[model].y1;
        y2 = coaster_model_table[model].y2;
        z1 = coaster_model_table[model].z1;
        z2 = coaster_model_table[model].z2;
        coaster_targets[id].corner[0].vx = (x2 + x1) >> 1;
        coaster_targets[id].corner[0].vy = (y2 + y1) >> 1;
        coaster_targets[id].corner[0].vz = z2;
        coaster_targets[id].corner[1].vx = (x2 + x1) >> 1;
        coaster_targets[id].corner[1].vy = (y2 + y1) >> 1;
        coaster_targets[id].corner[1].vz = z1;
        coaster_targets[id].corner[2].vx = (x2 + x1) >> 1;
        coaster_targets[id].corner[2].vy = y2;
        coaster_targets[id].corner[2].vz = (z2 + z1) >> 1;
        coaster_targets[id].corner[3].vx = (x2 + x1) >> 1;
        coaster_targets[id].corner[3].vy = y1;
        coaster_targets[id].corner[3].vz = (z2 + z1) >> 1;
        coaster_targets[id].corner[4].vx = x2;
        coaster_targets[id].corner[4].vy = (y2 + y1) >> 1;
        coaster_targets[id].corner[4].vz = (z2 + z1) >> 1;
        coaster_targets[id].corner[5].vx = x1;
        coaster_targets[id].corner[5].vy = (y2 + y1) >> 1;
        coaster_targets[id].corner[5].vz = (z2 + z1) >> 1;
    }
    return id;
}

/*
 * @routine jet 800A4390 RemoveCoasterTarget
 * WHAT IT DOES: Takes a target away.
 * HOW: Its node leaves the tree and its place is free again.
 * Entry: the target. Exit: nothing.
 */
inline void RemoveCoasterTarget(Target *target)
{
    if (target->id != -1) {
        coaster_target_count--;
        FreeCoasterInstance(target->node);
        ReturnTargetSlot(target->id);
        target->id = -1;
        target->isOn = 0;
    }
}

/*
 * @routine jet 800A4400 TakeTargetSlot
 * WHAT IT DOES: Takes the next free place for a target.
 * HOW: It is the first of the chain, and the one behind it becomes the first.
 * Entry: nothing. Exit: the number of the place.
 */
s16 TakeTargetSlot(void)
{
    s16 id;

    id = coaster_first_free_target;
    coaster_first_free_target = coaster_free_targets[id];
    return id;
}

/*
 * @routine jet 800A442C ReturnTargetSlot
 * WHAT IT DOES: Gives a target's place back.
 * HOW: It becomes the first of the chain of free ones.
 * Entry: the number of the place. Exit: nothing.
 */
void ReturnTargetSlot(s16 id)
{
    coaster_free_targets[id] = coaster_first_free_target;
    coaster_first_free_target = id;
}

/*
 * @routine jet 800A4458 AddTargetsOfRide
 * WHAT IT DOES: Puts the targets on the track that belong to the steps the ride has passed since the last call.
 * HOW: The loaded file has a count for every step and one list of all targets in their order. Each entry gives the
 *      kind, the model, the path, the speed and 20 more values.
 * Entry: nothing. Exit: coaster_target_step is the step reached, coaster_next_entry the next entry of the list.
 */
void AddTargetsOfRide(void)
{
    s32 step;
    s32 i;
    s32 j;
    u8 *count;
    LevelEntry *entries;

    for (step = coaster_target_step; step < coaster_step; step++) {
        count = coaster_target_counts + step;
        for (i = 0; i < *count; i++) {
            entries = coaster_target_list;
            for (j = 0; j < 20; j++) {
                coaster_new_target.motion.params[j] = entries[coaster_next_entry].params[j];
            }
            coaster_new_target.motion.path = entries[coaster_next_entry].path;
            coaster_new_target.motion.speed = entries[coaster_next_entry].speed;
            AddListedTarget(0, 0, 0, entries[coaster_next_entry].kind, entries[coaster_next_entry].model);
            coaster_next_entry++;
        }
    }
    coaster_target_step = coaster_step;
}

/*
 * @routine jet 800A45C0 AddListedTarget
 * WHAT IT DOES: Makes a target of the loaded list.
 * HOW: The parameters of the list already stand in the record coaster_new_target, which is copied.
 * Entry: its place, kind and model. Exit: nothing.
 */
void AddListedTarget(s16 x, s16 y, s16 z, s16 kind, s16 model)
{
    coaster_new_target.x = x;
    coaster_new_target.y = y;
    coaster_new_target.z = z;
    coaster_new_target.motion.kind = kind;
    coaster_new_target.motion.isFresh = 1;
    coaster_new_target.motion.model = model;
    coaster_new_target.motion.hit = 0;
    AddCoasterTarget(&coaster_new_target, 0);
}

/*
 * @routine jet 800A4650 AddTargetEffect
 * WHAT IT DOES: Makes a piece, a spark or another thing that a target throws out.
 * HOW: As AddListedTarget, but one of the parameters is cleared. The others are those of the last target of the list.
 * Entry: its place, kind and model. Exit: nothing.
 */
inline void AddTargetEffect(s16 x, s16 y, s16 z, s16 kind, s16 model)
{
    coaster_new_target.x = x;
    coaster_new_target.y = y;
    coaster_new_target.z = z;
    coaster_new_target.motion.kind = kind;
    coaster_new_target.motion.isFresh = 1;
    coaster_new_target.motion.model = model;
    coaster_new_target.motion.hit = 0;
    coaster_new_target.motion.params[12] = 0;
    AddCoasterTarget(&coaster_new_target, 0);
}

/*
 * @routine jet 800A46E8 RunCoasterTargets
 * WHAT IT DOES: Moves and draws everything on the track, the sight and the beams.
 * HOW: The new targets come first. Then each one moves by its kind:
 *      0 to 2, 5 and 17 follow a path; 1 looks where it goes.
 *      3 stays above the car. 10 is the car itself. 4, 7, 8, 13, 14 and 230 stand at the start of their path until
 *      something moves them. 100 flies at the car, and takes 5 points when it is reached.
 *      9, 11, 12, 15, 16 and 201 to 203 are pieces and sparks that fly for some frames.
 *      250 to 255 have no use as targets: they stop the car and start it again, and bring the picture in and out at
 *      the start and the end of the ride.
 *      Kinds with a last step go when the ride is past it. A target that is hit gives its share to HitCoasterTarget.
 *      In the end each gets its matrix and is drawn, the car over the rest.
 * Entry: the display. Exit: nothing.
 */
void RunCoasterTargets(Display *display)
{
    VECTOR ahead;
    VECTOR unused[2];
    VECTOR place;
    SVECTOR turn;
    Target *target;
    Motion *motion;
    POLY_G4 *shadow;
    POLY_FT4 *empty;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 time;
    u8 isCar;
    s16 depth;
    u8 shade;
    u8 order;

    AddTargetsOfRide();
    CoasterDrawSight(display);
    CoasterDrawBeams();
    for (i = 0; i < TARGETS; i++) {
        target = coaster_targets + i;
        motion = &target->motion;
        depth = 0;
        if (target->isOn != 0) {
            do {
                isCar = 0;
            } while (0);
            switch (motion->kind) {
            case 100:
                if (motion->isFresh == 1) {
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->ticks = 0;
                    motion->hit = 0;
                    motion->params[10] = 1;
                    motion->work[0] = 0;
                    motion->work[1] = target->x;
                    motion->work[2] = target->y;
                    motion->work[3] = target->z;
                    motion->params[0] = 0;
                } else {
                    motion->ticks++;
                    motion->work[0]++;
                }
                if (motion->alive != 0) {
                    time = motion->work[0];
                    GetTrackPlace(coaster_car_position + 0x2FFFD, -100, &place, &turn);
                    x = motion->work[1] + (time * (-motion->work[1] + place.vx) >> 7);
                    y = motion->work[2] + (time * (-motion->work[2] + place.vy) >> 7);
                    z = motion->work[3] + (time * (-motion->work[3] + place.vz) >> 7);
                    target->x = x;
                    target->y = y;
                    target->z = z;
                    GetTrackPlace(coaster_car_position + 0x3FFFC, -100, &place, &turn);
                    dx = target->x - place.vx;
                    dy = target->y - place.vy;
                    dz = target->z - place.vz;
                    SquareRoot0(dx * dx + dy * dy + dz * dz);
                    if (motion->ticks > 128) {
                        if (coaster_score > 5) {
                            coaster_score -= 5;
                        } else {
                            coaster_score = 0;
                        }
                        motion->alive = 0;
                    }
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 17:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->ticks = 0;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    motion->work[1] = (target->pathLength - 2) << 16;
                } else {
                    motion->ticks++;
                }
                if (motion->params[3] < coaster_step) {
                    motion->work[0] += motion->speed;
                }
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    TAKE_HIT(target, motion);
                    if (motion->work[0] < motion->work[1]) {
                        GetTargetPathPlace(motion->work[0], target->pathPlaces, (VECTOR *)target, 0);
                        target->turn.vx = 0;
                        target->turn.vy = 0;
                        target->turn.vz = 0;
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 0:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->ticks = 0;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    motion->work[1] = (target->pathLength - 1) << 16;
                } else {
                    motion->ticks++;
                }
                MOVE_ALONG_PATH(motion);
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    GetTargetPathPlace(motion->work[0], target->pathPlaces, (VECTOR *)target, 0);
                    target->turn.vx += motion->params[3];
                    target->turn.vy += motion->params[4];
                    target->turn.vz += motion->params[5];
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 1:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->ticks = 0;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    motion->work[1] = (target->pathLength - 1) << 16;
                } else {
                    motion->ticks++;
                }
                MOVE_ALONG_PATH(motion);
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    GetTargetPathPlace(motion->work[0], target->pathPlaces, (VECTOR *)target, 0);
                    GetTargetPathPlace((motion->work[0] + 0x10000) % ((target->pathLength - 1) << 16), target->pathPlaces,
                                  &ahead, 0);
                    dx = ahead.vx - target->x;
                    dy = ahead.vy - target->y;
                    dz = ahead.vz - target->z;
                    target->turn.vx = ratan2(dy, SquareRoot0(dx * dx + dz * dz));
                    target->turn.vy = -ratan2(dz, dx) - 0x400;
                    target->turn.vz = 0;
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 10:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, 0, 1);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->ticks = 0;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    motion->work[1] = (target->pathLength - 1) << 16;
                } else {
                    motion->ticks++;
                }
                MOVE_ALONG_PATH(motion);
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    GetTrackPlace(coaster_car_position + 0x3FFFC, 10, (VECTOR *)target, &target->turn);
                    isCar = 1;
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 4:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    GetTargetPathPlace(0, target->pathPlaces, (VECTOR *)target, 0);
                }
                END_WITH_STEP(motion);
                if (motion->params[3] < coaster_step) {
                    motion->work[1] += 4;
                }
                if (motion->alive != 0) {
                    target->y += motion->work[1];
                    if (target->y > 0) {
                        motion->alive = 0;
                    }
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 5:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    motion->work[1] = (target->pathLength - 1) << 16;
                    target->turn.vx = motion->params[3];
                    target->turn.vy = motion->params[4];
                    target->turn.vz = motion->params[5];
                }
                MOVE_ALONG_PATH(motion);
                END_WITH_STEP(motion);
                target->turn.vx += motion->params[6];
                target->turn.vy += motion->params[7];
                target->turn.vz += motion->params[8];
                if (motion->params[10] == 5) {
                    target->node->model = coaster_model_by_number[91 + motion->params[14]];
                }
                if (motion->params[14] == 1) {
                    motion->params[14] = 0;
                }
                if (motion->alive != 0) {
                    GetTargetPathPlace(motion->work[0], target->pathPlaces, (VECTOR *)target, 0);
                    if (motion->hit != 0) {
                        if (motion->params[10] != 5) {
                            HitCoasterTarget(target);
                        } else if (coaster_speed < 0x4015) {
                            HitCoasterTarget(target);
                        }
                        if (motion->params[10] == 5) {
                            motion->params[14] = 1;
                        }
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 2:
                if (motion->isFresh == 1) {
                    PLAY_START_SOUND(motion);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    motion->work[0] = rand() % motion->params[3] * 2 - motion->params[3] - 1;
                    motion->work[1] = 0;
                    motion->work[2] = 0;
                    motion->work[3] = (target->pathLength - 1) << 16;
                    target->turn.vx = 0;
                    target->turn.vy = 0;
                    target->turn.vz = 0;
                    GetTargetPathPlace(0, target->pathPlaces, (VECTOR *)target, 0);
                }
                motion->work[2] += motion->speed;
                if (motion->work[2] > motion->work[3]) {
                    motion->alive = 0;
                }
                END_WITH_STEP(motion);
                if (motion->work[1] > motion->work[0]) {
                    motion->work[1] -= 5;
                }
                if (motion->work[1] < motion->work[0]) {
                    motion->work[1] += 5;
                }
                target->turn.vx = motion->work[1];
                target->turn.vy += motion->params[4];
                if (motion->alive != 0) {
                    GetTargetPathPlace(motion->work[2], target->pathPlaces, (VECTOR *)target, 0);
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 230:
                if (motion->isFresh == 1) {
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                }
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 7:
            case 13:
                if (motion->isFresh == 1) {
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    target->turn.vx = motion->params[3];
                    target->turn.vy = motion->params[4];
                    target->turn.vz = 0;
                    GetTargetPathPlace(0, target->pathPlaces, (VECTOR *)target, 0);
                    motion->work[0] = 0;
                }
                END_WITH_STEP(motion);
                if (motion->params[5] < coaster_step && motion->work[0]++ < motion->params[7]) {
                    target->turn.vx += motion->params[6];
                }
                if (motion->alive != 0) {
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 11:
                PlayCoasterSound(142);
                for (n = 0; n < motion->params[3]; n++) {
                    AddTargetEffect(13382, -10000, 8395, 12, 42);
                }
                RemoveCoasterTarget(target);
                /* it moves on once more, as a piece */
            case 12:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 100;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = rand() % 60 - 30;
                    motion->work[1] = -rand() % 200;
                    motion->work[2] = rand() % 60 - 30;
                } else {
                    motion->ticks++;
                }
                motion->work[1]++;
                target->x += motion->work[0];
                target->y += motion->work[1];
                target->z += motion->work[2];
                target->turn.vx += 10;
                target->turn.vy += 400;
                target->turn.vz += 200;
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 8:
                if (motion->isFresh == 1) {
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    motion->work[0] = 0;
                    GetTargetPathPlace(0, target->pathPlaces, (VECTOR *)target, 0);
                }
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    target->y -= motion->params[3];
                    motion->params[3] -= motion->params[4];
                    if (motion->params[3] < 0) {
                        PlayCoasterSound(152);
                        for (n = 0; n < 20; n++) {
                            AddTargetEffect(target->x, target->y, target->z, 9, rand() % 3 + 68);
                        }
                        motion->alive = 0;
                    }
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 9:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 100;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = rand() % 60 - 30;
                    motion->work[1] = rand() % 60 - 30;
                    motion->work[2] = rand() % 60 - 30;
                } else {
                    motion->ticks++;
                }
                target->x += motion->work[0];
                target->y += motion->work[1];
                target->z += motion->work[2];
                target->turn.vx += 10;
                target->turn.vy += 400;
                target->turn.vz += 200;
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 14:
                if (motion->isFresh == 1) {
                    PlayCoasterSound(10);
                    TAKE_PATH(target, motion->path, 0);
                    motion->isFresh = 0;
                    motion->alive = 1;
                    motion->hit = 0;
                    motion->ticks = 0;
                    motion->work[0] = -70;
                    GetTargetPathPlace(0, target->pathPlaces, (VECTOR *)target, 0);
                }
                motion->work[0]++;
                motion->ticks++;
                if (motion->ticks == 5) {
                    for (n = 0; n < motion->params[3]; n++) {
                        AddTargetEffect(target->x + rand() % 100 - 50, target->y + 500, target->z + rand() % 100 - 50,
                                      15, 42);
                    }
                    AddTargetEffect(target->x, target->y, target->z, 16, 41);
                }
                if (motion->work[0] < 0) {
                    target->turn.vy += 20;
                }
                if (motion->work[0] == 80) {
                    motion->alive = 0;
                }
                target->y += motion->work[0];
                END_WITH_STEP(motion);
                if (motion->alive != 0) {
                    TAKE_HIT(target, motion);
                } else {
                    RemoveCoasterTarget(target);
                }
                break;
            case 15:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 200;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = rand() % 80 - 40;
                    motion->work[1] = rand() % 80 - 40;
                    motion->work[2] = -(rand() % 40 + 40);
                } else {
                    motion->ticks++;
                }
                motion->work[2]++;
                target->turn.vx += 480;
                target->turn.vy += 40;
                target->turn.vz += 610;
                target->x += motion->work[0];
                target->y += motion->work[2];
                target->z += motion->work[1];
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 16:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 200;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = -60;
                } else {
                    motion->ticks++;
                }
                if (motion->ticks > 20) {
                    target->y += motion->work[0];
                    motion->work[0]++;
                }
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 3:
                target->x = coaster_car_place.vx;
                target->y = coaster_car_place.vy - 2500;
                target->z = coaster_car_place.vz;
                target->turn.vx = 0;
                target->turn.vy = 0;
                target->turn.vz = 0;
                depth = 1000;
                break;
            case 201:
                if (motion->isFresh == 1) {
                    motion->alive = 20;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->hit = 0;
                } else {
                    motion->ticks++;
                }
                AddTargetEffect(target->x, target->y, target->z, 202, 42);
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 202:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 50;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = rand() % 20 - 10;
                    motion->work[1] = rand() % 40 - 20;
                    motion->work[2] = rand() % 20 - 10;
                } else {
                    motion->ticks++;
                }
                target->x += motion->work[0];
                target->y += motion->work[1];
                target->z += motion->work[2];
                target->turn.vx += 10;
                target->turn.vy += 100;
                target->turn.vz += 20;
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 203:
                if (motion->isFresh == 1) {
                    motion->hit = 0;
                    motion->alive = 50;
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = rand() % 200 - 100;
                    motion->work[1] = rand() % 200 - 100;
                    motion->work[2] = rand() % 200 - 100;
                } else {
                    motion->ticks++;
                }
                target->x += motion->work[0];
                target->y += motion->work[1];
                target->z += motion->work[2];
                target->turn.vx = target->turn.vx;
                target->turn.vy += 300;
                target->turn.vz = target->turn.vz;
                motion->alive--;
                if (motion->alive == 0) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 255:
                if (motion->isFresh == 1) {
                    motion->isFresh = 0;
                    motion->ticks = 0;
                } else {
                    motion->ticks++;
                }
                if (coaster_speed > motion->params[2]) {
                    coaster_speed -= motion->params[0];
                }
                if (coaster_speed < 0) {
                    coaster_speed = 0;
                    AddTargetEffect(0, 0, 0, 253, 29);
                }
                if (motion->ticks > motion->params[1]) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 254:
                if (motion->isFresh == 1) {
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    motion->work[0] = 0;
                    motion->work[1] = VSync(-1);
                    motion->work[2] = 0;
                } else {
                    motion->ticks++;
                }
                if (motion->work[0] == 0) {
                    coaster_speed = 0;
                }
                if (motion->work[0] == 1) {
                    coaster_speed += motion->params[1];
                    motion->work[2]++;
                }
                if (VSync(-1) - motion->work[1] > motion->params[0]) {
                    motion->work[0] = 1;
                }
                if (motion->work[2] > motion->params[2]) {
                    RemoveCoasterTarget(target);
                }
                break;
            case 252:
                if (motion->isFresh == 1) {
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    coaster_speed = 0;
                    coaster_picture_is_on = 1;
                    AddTargetEffect(0, 0, 0, 3, 59);
                } else {
                    motion->ticks++;
                }
                shade = 255 - motion->ticks * 2;
                shadow = display->packets.g4;
                SET_XY4(shadow, 0, 0, 320, 0, 0, 240, 320, 240);
                shadow->r0 = shade;
                shadow->g0 = shade;
                shadow->b0 = shade;
                shadow->r1 = shade;
                shadow->g1 = shade;
                shadow->b1 = shade;
                shadow->r2 = shade;
                shadow->g2 = shade;
                shadow->b2 = shade;
                shadow->r3 = shade;
                shadow->g3 = shade;
                shadow->b3 = shade;
                SetSemiTrans(shadow, SEE_THROUGH);
                addPrim(&display->ot2[0], shadow);
                shadow++;
                display->packets.g4 = shadow;
                empty = display->packets.ft4;
                SET_RGB(empty, 0, 0, 0);
                SET_XY4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
                empty->tpage = coaster_fade_page;
                empty->clut = coaster_fade_colours;
                SetSemiTrans(empty, 0);
                addPrim(&display->ot2[1], empty);
                empty++;
                display->packets.ft4 = empty;
                if (motion->ticks > 125) {
                    RemoveCoasterTarget(target);
                    coaster_speed = 0x4000;
                }
                break;
            case 253:
                if (motion->isFresh == 1) {
                    motion->isFresh = 0;
                    motion->ticks = 0;
                    coaster_speed = 0;
                    FadeCoasterSounds();
                } else {
                    motion->ticks++;
                }
                shade = motion->ticks * 2;
                shadow = display->packets.g4;
                SET_XY4(shadow, 0, 0, 320, 0, 0, 240, 320, 240);
                shadow->r0 = shade;
                shadow->g0 = shade;
                shadow->b0 = shade;
                shadow->r1 = shade;
                shadow->g1 = shade;
                shadow->b1 = shade;
                shadow->r2 = shade;
                shadow->g2 = shade;
                shadow->b2 = shade;
                shadow->r3 = shade;
                shadow->g3 = shade;
                shadow->b3 = shade;
                SetSemiTrans(shadow, SEE_THROUGH);
                addPrim(&display->ot2[0], shadow);
                shadow++;
                display->packets.g4 = shadow;
                empty = display->packets.ft4;
                SET_RGB(empty, 0, 0, 0);
                SET_XY4(empty, 0, 0, 0, 0, 0, 0, 0, 0);
                empty->tpage = coaster_fade_page;
                empty->clut = coaster_fade_colours;
                SetSemiTrans(empty, 0);
                addPrim(&display->ot2[1], empty);
                empty++;
                display->packets.ft4 = empty;
                if (motion->ticks > 127) {
                    RemoveCoasterTarget(target);
                    coaster_speed = 0x4000;
                    coaster_picture_is_on = 0;
                    coaster_is_over = 1;
                }
                break;
            case 250:
                if (coaster_score < motion->params[0]) {
                    coaster_new_target.motion.params[0] = 300;
                    coaster_new_target.motion.params[1] = 400;
                    coaster_new_target.motion.params[2] = 0;
                    AddTargetEffect(target->x, target->y, target->z, 255, 30);
                }
                RemoveCoasterTarget(target);
                break;
            }
            target->node->matrix.t[0] = target->x;
            target->node->matrix.t[1] = target->y;
            target->node->matrix.t[2] = target->z;
            order = coaster_turn_order;
            if (order == 0) {
                RotMatrixYXZ(&target->turn, &target->node->matrix);
            }
            if (order == 1) {
                RotMatrixZYX(&target->turn, &target->node->matrix);
            }
            if (order == 2) {
                RotMatrix(&target->turn, &target->node->matrix);
            }
            if (isCar == 0) {
                DrawCoasterTarget(display, target->node, depth, 0, target);
            }
            if (isCar == 1) {
                CoasterDrawCar(display, target->node, depth, 0, target);
            }
        }
    }
}

/*
 * @routine jet 800A6B08 HitCoasterTarget
 * WHAT IT DOES: Takes from a target what the beams do to it.
 * HOW: The harm is a thirty-second of the power, but 1 at least. While something is left a spark flies off.
 * Entry: the target. Exit: DestroyCoasterTarget is called when nothing is left.
 */
void HitCoasterTarget(Target *target)
{
    u8 harm;

    harm = (u16)coaster_power >> 5;
    if (harm == 0) {
        harm = 1;
    }
    target->motion.params[13] -= harm;
    if (target->motion.params[13] < 0) {
        DestroyCoasterTarget(target);
    } else {
        AddTargetEffect(target->x, target->y, target->z, 202, 63);
    }
}

/* shows the target that was shot, and its points, on the screen for 100 frames */
#define SHOW_SHOT_TARGET(target, points) \
    coaster_shot_model = (target)->node->modelNumber; \
    coaster_shot_points = (points); \
    coaster_shot_frames = 100; \
    coaster_shot_is_shown = 1; \
    coaster_shot_turn.vx = 0; \
    coaster_shot_turn.vy = 0; \
    coaster_shot_turn.vz = 0

/*
 * @routine jet 800A6BD8 DestroyCoasterTarget
 * WHAT IT DOES: Shoots a target down: gives its points and lets it break in its own way.
 * HOW: params[10] is that way. 1 and 2 break into 3 pieces, 5 into 100. 3 stays and turns by one step, so that it can
 *      give its points again and again. 4 is gone without any pieces. params[0] are the points, params[18] the sound.
 * Entry: the target. Exit: the score is 9999 at most.
 */
void DestroyCoasterTarget(Target *target)
{
    Motion *motion;
    s32 n;

    motion = &target->motion;
    if (motion->params[10] == 1) {
        coaster_score += motion->params[0];
        PlayCoasterSound(motion->params[18]);
        motion->alive = 0;
        for (n = 0; n < 3; n++) {
            AddTargetEffect(target->x, target->y, target->z, 202, rand() % 3 + 63);
        }
        SHOW_SHOT_TARGET(target, motion->params[0]);
    }
    if (motion->params[10] == 2) {
        coaster_score += motion->params[0];
        PlayCoasterSound(motion->params[18]);
        motion->alive = 0;
        for (n = 0; n < 3; n++) {
            AddTargetEffect(target->x, target->y, target->z, 203, rand() % 3 + 60);
        }
        SHOW_SHOT_TARGET(target, motion->params[0]);
    }
    if (motion->params[10] == 3) {
        coaster_score += motion->params[0];
        target->turn.vx += motion->params[11];
    }
    if (motion->params[10] == 4) {
        coaster_score += motion->params[0];
        PlayCoasterSound(motion->params[18]);
        motion->alive = 0;
        SHOW_SHOT_TARGET(target, motion->params[0]);
    }
    if (motion->params[10] == 5) {
        coaster_score += motion->params[0];
        PlayCoasterSound(motion->params[18]);
        motion->alive = 0;
        for (n = 0; n < 100; n++) {
            AddTargetEffect(target->x, target->y, target->z, 203, rand() % 3 + 63);
        }
        SHOW_SHOT_TARGET(target, motion->params[0]);
    }
    if (coaster_score >= 10000) {
        coaster_score = 9999;
    }
}
