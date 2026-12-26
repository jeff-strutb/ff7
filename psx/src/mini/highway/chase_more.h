/* The second half of the motorcycle chase: what highway.h does not hold. The rows of things beside the road, the
 * camera, the events, the models that move, the effects and the packets of the hand-written drawers. */
#ifndef CHASE_MORE_H
#define CHASE_MORE_H

/* ---- the pad ---- */

#define PAD_CIRCLE 0x0020
#define PAD_SQUARE 0x0080
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000

#define ABS(value) ((value) >= 0 ? (value) : -(value))

/* ---- riders ---- */

#define NO_MOTION 19

/* fields of a rider's state that have no name in highway.h */
#define BURST_FRAMES unkDC[5]       /* frames that the burst of a hit still shows */
#define IS_LEAVING unk114[0]        /* the enemy is to go away */
#define FALL_SORT unk114[1]         /* which of the three ways to fall it takes */
#define CIRCLE_FRAMES unk114[2]     /* frames that it circles in one place */

/* How a rider's model stands. */
typedef struct {
    MATRIX matrix;              /* 00 */
    s32 lengths[20];            /* 20  frames of each animation, less 1 */
    u8 unk70[0x28];
    s32 firstCleared;
    s32 secondCleared;
    s32 animation;              /* A0 */
    s32 frame;                  /* A4 */
    s32 thirdCleared;
    s16 flash;                  /* AC  how bright it is lit after a hit */
    s16 tintOff;                /* AE  the light has changed */
    s16 lastAnimation;          /* B0 */
    s16 padB2;
} Pose;                         /* B4 bytes */

/* further fields of a Motion of highway.h, which is the head of a model in the model file */
#define ANIMATION_COUNT unk01[3]
#define UNK05 unk01[4]
#define UNK06 unk01[5]
#define UNK07 unk01[6]
/* the head of an animation, and where a model has its heads */
typedef struct {
    u16 frames;
    u8 unk02[14];
} AnimationHead;
#define ANIMATION(motion, n) ((AnimationHead *)((motion).unk1A + (motion).unk1C + (n) * 16))

/* The colours that ModelTint gives a model. */
typedef struct {
    u8 r, g, b;
    u8 r2, g2, b2;
    u8 isOn;
} Tint;

/* The body of RemoveHighwayActor, which stands in line where a rider goes. */
extern __inline__ void TakeRiderAway(s32 number)
{
    RiderState *state;
    s32 i;

    state = &riders[number].state;
    motions[state->motion].inUse = 0;
    motions[state->otherMotion].inUse = 0;
    state->mode = RIDER_ABSENT;
    for (i = 0; i < state->partCount; i++) {
        RemoveChaseObject(riders[number].parts[i]);
    }
}

/* ---- effects ---- */

enum { EFFECT_WITH_RIDER = 1, EFFECT_THREE_FRAMES = 2, EFFECT_TWO_FRAMES = 3, EFFECT_RISES = 4 };

typedef struct {
    VECTOR pos;                 /* 00 */
    u8 unk10[8];
    SVECTOR turn;               /* 18 */
    u8 unk20[8];
    s32 kind;                   /* 28  EFFECT_... */
    s32 model;                  /* 2C */
    s32 unk30;
    s32 isStarted;              /* 34 */
    s32 frames;                 /* 38  that it has been shown */
    u8 unk3C[0x14];
    s32 ahead;                  /* 50  kind 1: the way it has gone */
    s32 speed;                  /* 54  up or down */
    s32 step;                   /* 58  which of three models it shows */
    s32 shownModel;             /* 5C */
    u8 unk60[0x18];
    s32 rider;                  /* 78  kind 1: the rider it goes with */
    u8 unk7C[0x2C];
    s32 clearedAtStart;
    u8 unkAC[0x28];
    Object *object;             /* D4 */
    s16 slot;                   /* D8  its own number, -1 when it is free */
    s16 isOn;                   /* DA */
} Effect;                       /* DC bytes */

/* ---- things beside the road ---- */

/* A line of a row's list. */
typedef struct {
    s16 pattern;
    s16 times;                  /* how often the pattern is repeated */
    s16 side;
    s16 drop;
    s16 flags;
    s16 turn;
} Thing;

/* A step of a pattern. */
typedef struct {
    u8 kind;
    u8 extra;
    u8 unk02;
} ThingStep;

/* ---- events ---- */

typedef struct {
    s32 place;                  /* pieces of road that must have passed */
    s32 kind;
} Event;

/* ---- the camera ---- */

enum { CAMERA_FIXED = 0, CAMERA_FOLLOWS = 1, CAMERA_ON_PATH = 4, CAMERA_WAITS = 5 };

/* ---- polygons of a model ---- */

typedef struct {
    SVECTOR corners[3];         /* 00 */
    u32 colours[3];             /* 18 */
} PlainMesh;                    /* 24 bytes */

typedef struct {
    SVECTOR corners[3];         /* 00 */
    s32 unk18;
    u32 uv[3];                  /* 1C  the texture words of a packet */
} TexturedMesh;                 /* 28 bytes */

/* ---- globals ---- */

extern s16 sound_command[];            /* the sound program's command and its two values */
extern s32 sound_first_value;
extern s32 sound_second_value;
extern VECTOR chase_eye;           /* where the camera stands */
extern VECTOR chase_look_at;           /* what it looks at */
extern VECTOR fixed_camera_target;           /* camera kind 0: what it looks at, from the player on */
extern VECTOR fixed_camera_eye;           /* camera kind 0: where it stands, from the chase's place on */
extern SVECTOR chase_no_turn;          /* no turn */
extern VECTOR chase_no_move;           /* no move */
extern s32 chase_pictures_sector;              /* the three files: sector and size */
extern s32 chase_pictures_size;
extern s32 rider_models_sector;
extern s32 rider_models_size;
extern s32 chase_last_file_sector;
extern s32 chase_last_file_size;
extern s32 chase_song;              /* the song */
extern u8 *thing_files[];            /* patterns and rows of things: 0 to 10 the story's, 14 to 24 the arcade's */
extern Event *story_chase_events;           /* the story's events */
extern Event *arcade_chase_events;           /* the arcade's */
extern s32 *path_file_counts;             /* the path file: number of points of each path */
extern s32 *path_file_starts;             /* where each begins */
extern s32 path_file_points;              /* the points */
extern Model *rider_setup_zero_first;
extern u8 chase_fade_level;               /* how far the picture has faded */
extern s32 view_first_inside;              /* view planes: which side of the first one is inside */
extern s32 arcade_end_going;              /* the arcade's end is going on */
extern s32 found_path;              /* the path that was looked up */
extern s32 pieces_this_frame;              /* pieces of road that pass in this frame */
extern s32 view_second_inside;              /* view planes: which side of the second one is inside */
extern Pose chase_rider_poses[];
extern Object *backdrop_first;          /* the things far away */
extern Object *backdrop_second;
extern Object *backdrop_third;
extern Object *backdrop_fourth;
extern Tint hit_tint;
extern s32 chase_speed;              /* the chase's speed, 0x100 a piece of road in a frame */
extern s32 found_path_points;              /* points of the path that was looked up */
extern u8 thing_pattern_count;               /* number of patterns */
extern u8 *thing_patterns;              /* the file of patterns */
extern s32 chase_pad_held;              /* the buttons that are held */
extern s32 nearest_enemy;              /* the enemy nearest to the camera, 0 none */
extern s32 nearest_enemy_distance;              /* its distance */
extern s32 chase_unread_128;
extern s32 mist_start;              /* where the mist begins */
extern s32 chase_unread_near;
extern s16 thing_row_repeats[];            /* how often each row's pattern is still repeated */
extern ThingStep *thing_pattern_steps[];     /* where each pattern begins */
extern AnimationHead *current_animation_head;
extern s32 view_first_offset;              /* view planes: the first one's own value */
extern s32 view_second_offset;              /* the second one's */
extern s32 camera_path;              /* the camera's path */
extern u32 camera_path_end;              /* its end */
extern s32 camera_path_step;              /* the way on it in a frame */
extern SVECTOR waiting_camera_offset;          /* camera kind 5: how far it stands to the side and how high */
extern s32 next_chase_event;              /* the next event */
extern u32 camera_path_place;              /* place on the camera's path */
extern s32 rider_setup_zero_second;
extern VECTOR camera_path_point;           /* the path's point */
extern s32 *chase_path_starts;
extern s16 sound_first_kept;              /* frames that sound channel 1 is kept */
extern s16 sound_second_kept;              /* the same for channel 2 */
extern Thing *last_thing_line;           /* the last line taken from a row's list */
extern s32 view_first_length;              /* view planes: length of the first normal */
extern s32 view_second_length;              /* of the second */
extern s32 chase_end_frames;              /* frames of the end that have passed */
extern s32 camera_lift;              /* how much higher the camera looks */
extern WorkRam *chase_fast_ram_copy;
extern Event *chase_events;           /* the events */
extern u8 chase_start_zero_byte;
extern Camera chase_camera_room;           /* the camera's room */
extern s16 thing_row_turns[];            /* rows of things: turn */
extern u8 thing_row_lengths[];             /* steps of the pattern */
extern s32 nearest_rider_distance;              /* distance of the rider nearest to the camera */
extern u8 thing_row_line_due[];             /* a new line is to be taken */
extern Thing *thing_row_lists[];         /* the ten lists */
extern s32 camera_heading;              /* the way the camera looks */
extern s16 thing_row_next_lines[];            /* the next line */
extern s16 thing_row_sides[];            /* side */
extern s32 piece_part_passed;              /* part of a piece of road that has passed */
extern u8 *rider_packet_room;              /* room for the packets of the moving models */
extern u8 chase_camera_kind;               /* the camera's kind */
extern s32 rider_setup_zero_third;
extern VECTOR view_first_normal;           /* view planes: the first normal */
extern VECTOR view_second_normal;           /* the second */
extern s32 chase_pad_unread;
extern s16 next_free_effects[];            /* the free effect that follows each one */
extern s16 thing_row_flags[];            /* rows of things: flags */
extern s32 motorcycle_volume;              /* how loud the motorcycle is */
extern s32 chase_unread_volume;
extern s32 nearest_enemy_volume;              /* how loud the nearest enemy is */
extern s32 motorcycle_volume_copy;
extern u8 thing_row_steps[];             /* rows of things: step of the pattern */
extern Effect new_chase_effect;           /* what a new effect is made from */
extern s32 chase_way_ridden;              /* the way that has been ridden */
extern Effect chase_effects[];         /* the 100 effects */
extern s16 first_free_effect;              /* the first free effect */
extern s16 thing_row_patterns[];            /* rows of things: pattern */
extern s32 chase_unread_far;
extern s16 thing_row_drops[];            /* rows of things: drop */
extern MATRIX *chase_unread_matrix;
extern s32 story_end_going;              /* the story's end is going on */
extern s16 chase_effect_count;              /* number of effects */
extern u8 *rider_model_file;              /* the file of the moving models: the first byte is their number */
extern s32 chase_start_zero_word;
extern s32 waiting_camera_place;              /* camera kind 5: its place on the road */
extern u8 backdrop_first_shown;               /* which of the things far away are shown */
extern u8 backdrop_second_shown;
extern u8 backdrop_third_shown;
extern u8 backdrop_fourth_shown;
extern s32 *chase_path_counts;

/* ---- routines of the main program and Sony's library ---- */

extern s32 PadReadBoth(s32 pad);
extern void RunSoundCommand(void);
extern void DiscRead(s32 sector, s32 size, u32 to, s32 done);
extern s32 DiscStep(void);
extern VECTOR *VectorNormal(VECTOR *in, VECTOR *out);
extern void OuterProduct0(VECTOR *a, VECTOR *b, VECTOR *out);
extern MATRIX *TransMatrix(MATRIX *matrix, VECTOR *move);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *out);
extern void SetLightMatrix(MATRIX *matrix);
extern void SetSemiTrans(void *packet, s32 on);

/* ---- this half's own routines ---- */

extern void PoseHighwayActor(s32 number);
extern void DrawHighwayActor(s32 number);
extern void DrawHighwayActorBursts(s32 number);
extern s32 DistanceToHighwayActor(Rider *from, Rider *to);
extern void PlaceHighwayCircles(s16 number, SVECTOR *first, SVECTOR *second, s16 *size);
extern void BumpHighwayActors(s16 from, s16 to, s32 distance);
extern void HitHighwayActor(s32 number, s32 power);
extern void HitHighwayTruck(s32 number, s32 power);
extern void SendChaseRiderOnPath(s32 number, u8 path);
extern void SteerHighwayEnemy(s32 number);
extern void ReadThingStep(u8 pattern, u8 step, u8 *kind, u8 *second, u8 *unused);
extern void StartHighwayCameraPath();        /* its callers do not cut the path's number */
extern void FindHighwayPath(u8 path);
extern void FadeOutHighwaySounds(void);
extern void SetHighwaySoundPitch(s32 value, s32 channel);
extern void SetHighwaySoundVolume(s32 volume, u8 channel);
extern void SetHighwaySoundSide();        /* its callers do not cut the side */
extern void HurtHighwayParty(u8 who, s16 damage);
extern void DrawStrengthGauge();        /* its caller does not cut the gauge's number */
extern s16 AddHighwayEffect(Effect *effect, s16 parent);
extern void RemoveHighwayEffect(Effect *effect);
extern s16 TakeHighwayEffectPlace(void);
extern void GiveBackHighwayEffectPlace(s16 slot);
extern Effect *StartHighwayEffect(s16 x, s16 y, s16 z, s16 kind, s16 model);
extern u8 *ModelMemoryGive(Motion *model, u8 *packets, s32 number);
extern void ModelDraw(Motion *model);
extern void ModelPose(Motion *model, Pose *pose, s32 animation, s32 frame);
extern void ModelTint(Motion *model, Tint *tint);

#endif
