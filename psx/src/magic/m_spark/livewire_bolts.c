/* What is seen of the limit break Livewire: bolts and streaks of lightning, flashes, waves, sparks and glows. */
#include "livewire.h"

#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

extern s32 livewire_wave_model[];
extern s32 livewire_flash_model[];
extern VECTOR livewire_bolt_axis;
extern VECTOR livewire_view_axis;
extern s32 livewire_flash_sizes[];
extern SpriteFrameRequest livewire_bolt_request;
extern SpriteFrameRequest livewire_bolt_end_request;
extern TintedSpriteRequest livewire_spark_request;
extern TintedSpriteRequest livewire_glow_request;

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern s32 RotAverage3(SVECTOR *a, SVECTOR *b, SVECTOR *c, s16 *sa, s16 *sb, s16 *sc, s32 *cue, s32 *flag);
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);

/*
 * @routine m_spark 801B0490 DrawLivewireFlashTask
 * WHAT IT DOES: Draws one flash where a bolt strikes.
 * HOW: The model faces the camera, and a table gives its size in each of its five frames.
 * Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
 */
void DrawLivewireFlashTask(void)
{
    LivewireTask *flash;
    s32 size;

    flash = LIVEWIRE_TASK(current_effect_task);
    size = flash->size * livewire_flash_sizes[flash->count] >> 12;
    PlaceScaledBillboard(&flash->place, size, -(size >> 4));
    FAST_REQUEST->model = livewire_flash_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    livewire_packet_pointer = DrawEffectModel(FAST_REQUEST, battle_frame->depths, 12, livewire_packet_pointer);
    if (flash->frame >= 4) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->count++;
        flash->frame++;
    }
}

/*
 * @routine m_spark 801B05AC DrawLivewireWaveTask
 * WHAT IT DOES: Draws one wave of light that spreads from the attacker.
 * HOW: It grows, less by a third in every frame. From its fourth frame on it goes to black, and it ends after the eighth.
 * Entry: nothing; the running task is the wave. Exit: the packet pointer moves on.
 */
void DrawLivewireWaveTask(void)
{
    LivewireTask *wave;

    wave = LIVEWIRE_TASK(current_effect_task);
    PlaceScaledBillboard(&wave->place, wave->size, -(wave->size >> 2));
    FAST_REQUEST->model = livewire_wave_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    if (wave->frame >= 4) {
        FAST_REQUEST->fade = (wave->frame - 4) * 0x400;
    }
    SetFarColor(0, 0, 0);
    livewire_packet_pointer = DrawEffectModel(FAST_REQUEST, battle_frame->depths, 12, livewire_packet_pointer);
    if (wave->frame >= 8) {
        wave->state = -1;
    }
    if (!battle_paused) {
        wave->size += wave->growth;
        wave->growth -= wave->growth / 3;
        wave->frame++;
    }
}

/*
 * @routine m_spark 801B0700 DrawLivewireStreakTask
 * WHAT IT DOES: Draws one streak of light at a bolt's end and moves it.
 * HOW: A half clear triangle from the attacker to both ends of the streak, bright at the attacker and nearly black at the ends. The streak gets
 *      longer in the first half of its life and shorter in the second. It flies along its direction, and that turns by 24 to 73 in each frame round
 *      the line to the attacker. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the streak. Exit: the packet pointer moves on.
 */
void DrawLivewireStreakTask(void)
{
    SVECTOR end;
    VECTOR axis;
    MATRIX turn;
    s32 cue;
    s32 flag;
    LivewireTask *streak;
    POLY_G3 *packet;
    s32 length;
    s32 depth;

    streak = LIVEWIRE_TASK(current_effect_task);
    end = streak->place;
    length = streak->size;
    end.vx += length * streak->way.vx >> 12;
    end.vy += length * streak->way.vy >> 12;
    end.vz += length * streak->way.vz >> 12;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = livewire_packet_pointer;
    depth = RotAverage3(&livewire_source, &end, &streak->place, &packet->x0, &packet->x1, &packet->x2, &cue, &flag);
    if (depth > 0) {
        setColour0(packet, 0xA0A0A0);
        setColour1(packet, 0x40404);
        setColour2(packet, 0x40404);
        setlen(packet, 6);
        setcode(packet, 0x32);
        addPrim(&battle_frame->depths[depth >> 2], packet);
        packet++;
    }
    livewire_packet_pointer = packet;
    if (streak->frame >= streak->count) {
        streak->state = -1;
    }
    if (!battle_paused) {
        if (streak->frame < streak->count >> 1) {
            streak->size += streak->growth;
        } else {
            streak->size -= streak->growth;
        }
        axis.vx = streak->place.vx - livewire_source.vx;
        axis.vy = streak->place.vy - livewire_source.vy;
        axis.vz = streak->place.vz - livewire_source.vz;
        VectorNormal(&axis, &axis);
        length = streak->place.pad;
        streak->place.vx += length * streak->way.vx >> 12;
        streak->place.vy += length * streak->way.vy >> 12;
        streak->place.vz += length * streak->way.vz >> 12;
        BuildAxisAngleMatrix(rand() % 50 + 24, &turn, &axis);
        ApplyMatrixSV(&turn, &streak->way, &streak->way);
        streak->frame++;
    }
}

/*
 * @routine m_spark 801B0A38 DrawLivewireBoltTask
 * WHAT IT DOES: Draws one bolt of lightning from the attacker to a place near the targets.
 * HOW: The picture of a bolt is flat and has to be laid along the line. The line on the ground gives a first turn, its slope a second one. Then the
 *      camera's nearest place on the line is found, and the bolt is turned round the line until its flat side looks to the camera from there. Its
 *      length follows from the distance. It has two parts of four pictures each.
 * Entry: nothing; the running task has the bolt's end and its width. Exit: the packet pointer moves on.
 */
void DrawLivewireBoltTask(void)
{
    SVECTOR turn;
    SVECTOR nearest;
    MATRIX world;
    MATRIX line;
    VECTOR scale;
    VECTOR flatWay;
    VECTOR way;
    VECTOR eye;
    VECTOR axis;
    LivewireTask *bolt;
    s32 distance;
    s32 value;

    bolt = LIVEWIRE_TASK(current_effect_task);
    flatWay.vx = bolt->place.vx - livewire_source.vx;
    flatWay.vy = 0;
    flatWay.vz = bolt->place.vz - livewire_source.vz;
    distance = VectorNormal(&flatWay, &flatWay);
    value = AngleBetweenVectors(&livewire_bolt_axis, &flatWay, &way);
    BuildAxisAngleMatrix(value, &line, &way);
    way.vx = bolt->place.vx - livewire_source.vx;
    way.vy = bolt->place.vy - livewire_source.vy;
    way.vz = bolt->place.vz - livewire_source.vz;
    VectorNormal(&way, &way);
    value = AngleBetweenVectors(&flatWay, &way, &eye);
    BuildAxisAngleMatrix(value, &world, &eye);
    MulMatrix2(&world, &line);
    axis.vx = bolt->place.vx - livewire_source.vx;
    axis.vy = bolt->place.vy - livewire_source.vy;
    axis.vz = bolt->place.vz - livewire_source.vz;
    eye.vx = camera_eye.vx - livewire_source.vx;
    eye.vy = camera_eye.vy - livewire_source.vy;
    eye.vz = camera_eye.vz - livewire_source.vz;
    value = axis.vx * eye.vx + axis.vy * eye.vy + axis.vz * eye.vz >> 12;
    nearest = livewire_source;
    nearest.vx += value * way.vx >> 12;
    nearest.vy += value * way.vy >> 12;
    nearest.vz += value * way.vz >> 12;
    eye.vx = camera_eye.vx - nearest.vx;
    eye.vy = camera_eye.vy - nearest.vy;
    eye.vz = camera_eye.vz - nearest.vz;
    VectorNormal(&eye, &eye);
    value = AngleBetweenVectors(&livewire_view_axis, &eye, &axis);
    OuterProduct12(&way, &eye, &axis);
    if (axis.vy > 0) {
        value = -value;
    }
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz = value;
    RotMatrixZYX(&turn, &world);
    world.t[0] = livewire_source.vx;
    world.t[1] = livewire_source.vy;
    world.t[2] = livewire_source.vz;
    MulMatrix2(&line, &world);
    value = SquareRoot0(distance) * 2;
    scale.vy = value + value / 3;
    scale.vx = scale.vz = bolt->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    if (bolt->frame < 4) {
        livewire_bolt_request.frame = bolt->frame;
        livewire_packet_pointer = DrawEffectSpriteFrame(&livewire_bolt_request, battle_frame->depths, 12, livewire_packet_pointer);
    } else {
        livewire_bolt_end_request.frame = bolt->frame - 4;
        livewire_packet_pointer = DrawEffectSpriteFrame(&livewire_bolt_end_request, battle_frame->depths, 12, livewire_packet_pointer);
    }
    if (bolt->frame >= 8) {
        bolt->state = -1;
    }
    if (!battle_paused) {
        bolt->frame++;
    }
}

/*
 * @routine m_spark 801B0E70 DrawLivewireSparkTask
 * WHAT IT DOES: Draws one spark at the attacker's body.
 * HOW: Four pictures. Half of the sparks are turned by half a turn, so that they are seen from behind. Drawn a little nearer than its place.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void DrawLivewireSparkTask(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    LivewireTask *spark;

    spark = LIVEWIRE_TASK(current_effect_task);
    livewire_spark_request.frame = spark->frame;
    livewire_spark_request.colour.r = livewire_spark_request.colour.g = livewire_spark_request.colour.b = spark->growth;
    turn.vx = 0;
    turn.vy = spark->way.vx;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    scale.vx = scale.vy = scale.vz = spark->size;
    ScaleMatrix(&world, &scale);
    PlaceBillboard(&spark->place, -(spark->size >> 1), &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    livewire_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewire_spark_request, battle_frame->depths, 12, livewire_packet_pointer);
    if (spark->frame >= 3) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->frame++;
    }
}

/*
 * @routine m_spark 801B0FAC DrawLivewireGlowTask
 * WHAT IT DOES: Draws one glow around the attacker's body.
 * HOW: Eight pictures that face the camera, drawn nearer than its place by a quarter of its size.
 * Entry: nothing; the running task is the glow. Exit: the packet pointer moves on.
 */
void DrawLivewireGlowTask(void)
{
    LivewireTask *glow;

    glow = LIVEWIRE_TASK(current_effect_task);
    livewire_glow_request.frame = glow->frame;
    livewire_glow_request.colour.r = livewire_glow_request.colour.g = livewire_glow_request.colour.b = glow->growth;
    PlaceScaledBillboard(&glow->place, glow->size, -(glow->size >> 2));
    livewire_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&livewire_glow_request, battle_frame->depths, 12, livewire_packet_pointer);
    if (glow->frame >= 7) {
        glow->state = -1;
    }
    if (!battle_paused) {
        glow->frame++;
    }
}
