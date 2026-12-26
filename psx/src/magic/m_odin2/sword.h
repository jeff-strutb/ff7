/* The summon Odin who cuts all enemies with his sword: what the files of this program share. */
#ifndef SWORD_H
#define SWORD_H

#include "../m_odin1/odin.h"

#define SWORD_PART 18                   /* the part of the summon that holds the sword */
#define FRAMES_A_TARGET 15              /* how long the view stays on each target */
#define TARGETS 10

/* ActorModel.displayFlags, beside SHOW_HALTED */
#define SHOW_NO_TURN_MARK 0x01
#define SHOW_NO_SHADOW 0x10

/* ActorLook.flags */
#define LOOK_PARTS_STILL 0x02

/* ActorModel.displayFlags by way of the battle's own table. */
#define DISPLAY_FLAGS(actor) (battleModels[actor].unk016[0xF])

/* What the battle keeps of each actor beside its model. */
typedef struct {
    u8 unk00[0xC];
    u16 flags;                  /* 0C */
    u8 unk0E[0x20];
    u16 textureScroll;          /* 2E */
    u8 unk30[0x44];
} ActorLook;

extern s16 hitTargetMask;
extern ActorLook actorLooks[];

extern MATRIX odin_sword_summon_matrix;               /* the summon's space */
extern SVECTOR odin_sword_summon_turn;              /* the turn it is made from */
extern MATRIX odin_sword_view_matrix;               /* the same as it is seen */
extern s32 odin_sword_targets;
extern s16 odin_sword_cut_frames;

extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);

extern void *DrawOdinSwordAfterimageModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void *DrawOdinSwordGlow(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *PlaceOdinSwordBillboard(SVECTOR *place, s32 scale, s32 nearer);
extern MATRIX *PlaceOdinSwordMist(SVECTOR *place, s32 nearer, MATRIX *m);
extern void DrawOdinSwordSky(void);
extern void DrawOdinSwordMoon(void);
extern void DrawOdinSwordRock(void);
extern void DrawOdinSwordMist(void);
extern void CutOdinSwordTargets(void);
extern void StartOdinSwordSmoke(s32 count);
extern void StartOdinSwordAfterimages(void);
extern void PushOdinSwordTrailEdge(SVECTOR *from, SVECTOR *to, s32 length, SVECTOR *result);
extern void BuildOdinSwordTrail(void);
extern void MoveOdinSwordRider(void);

#endif
