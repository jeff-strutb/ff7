/* The models of the world map's entities: which are in memory, and loading them. */
#include "map_records.h"

/* A file with models and their pictures. */
typedef struct {
    u32 unk00, unk04;
    u32 texturesAt;             /* 08: counted from the file's second word */
    u32 unk0C;
    WorldModelSlot *models;     /* 10 */
} ModelFile;

#define SET_DIAGONAL(p, d) \
    (p)->m[0][0] = (p)->m[1][1] = (p)->m[2][2] = (d), \
    (p)->m[0][1] = (p)->m[0][2] = (p)->m[1][0] = (p)->m[1][2] = (p)->m[2][0] = (p)->m[2][1] = \
    (p)->t[0] = (p)->t[1] = (p)->t[2] = 0

/* The leader's file and the memory for its packets, and that for the packets of the map's own set. */
#define LEADER_FILE ((ModelFile *)0x8014A600)
#define LEADER_PACKETS ((u8 *)0x8014FC00)
#define SET_PACKETS ((u8 *)0x80117000)
#define EXTRA_PACKETS_END 0x801BD7FF

/* A number of two bytes, low byte first. */
#define PUT_HALF(at, v) \
    fast[at] = (u8)(v); \
    fast[(at) + 1] = (u8)((v) >> 8)

extern s8 world_model_slots[];
extern s8 extra_model_ready[];
extern ModelFile *extra_model_file;
extern u8 *extra_model_packets;
extern s32 leader_model_loaded;
extern s32 model_set_loaded;
extern s32 extra_models_loaded;
extern s32 clearedModelValue;
extern s32 world_model_set;
extern s32 leader_model;
extern s32 world_model_loading;
extern s32 section_load_delay;
extern s32 highwind_upgraded;
extern u8 cut_point_room[];
extern u8 *cut_points;
extern s8 world_model_sets[][32];
extern s32 world_model_files[];          /* sector and size of four files */
extern ModelOrdering world_model_ordering;
extern u8 model_set_count;
extern WorldModelSlot *model_set_models;
extern u32 leader_textures_at;
extern WorldModelSlot *leader_model_slot;

void DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscStep(void);
void DiscStop(void);
void CancelWorldBlockLoad(void);
void AllowWorldBlockLoad(void);
ModelFile *FreeWorldBlockSlotsFrom(s32 sections);
s32 HasExtraModelEntity(void);
s32 ClaimWorldLoader(s32 user);
void ReleaseWorldLoader(s32 user);
void SetUsualWorldLight(void);
void SetWorldModelColour(s16 number, s16 color);
u8 *ModelMemoryGive(WorldModelSlot *model, u8 *to, s32 number);
void ModelTexturesSend(u32 *textures);
void ModelPose(WorldModelSlot *model, MATRIX *root, s32 animation, s32 frame);
void ModelTint(WorldModelSlot *model, u8 *tint);
void ModelLightForGood(WorldModelSlot *model, u8 *lights);
void SetModelPartBlend(ModelPart *part, s32 on);
s32 GetWorldModelSize(WorldModelSlot *model);

void FinishWorldLeaderModel(void);
void FinishWorldExtraModels(void);

/*
 * @routine world 800B667C ResetWorldModels
 * WHAT IT DOES: Clears the table of loaded models.
 * HOW: No model number has a model, and nothing is being loaded. The large airship is without its jets.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldModels(void)
{
    s32 i;

    for (i = 0; i < 43; i++) {
        world_model_slots[i] = -1;
        extra_model_ready[i] = 0;
    }
    extra_model_file = 0;
    extra_model_packets = 0;
    leader_model_loaded = model_set_loaded = extra_models_loaded = 0;
    clearedModelValue = 0;
    world_model_set = world_model_loading = leader_model = section_load_delay = 0;
    highwind_upgraded = 0;
    cut_points = cut_point_room;
}

/*
 * @routine world 800B6724 LightWorldModel
 * WHAT IT DOES: Gives a model that was just loaded its light.
 * HOW: Works out the pose at rest, then hands ModelLightForGood the colour from all sides, those of three lights and
 *      their directions. Then ModelTint gets no change of colour, once for each picture buffer.
 * Entry: the model. Exit: nothing.
 */
void LightWorldModel(WorldModelSlot *model)
{
    MATRIX still;
    u8 *fast = FAST_RAM;

    SET_DIAGONAL(&still, 0x1000);
    *(s32 *)fast = 1;
    ModelPose(model, &still, 0, 0);
    fast[0] = 64;
    fast[1] = 64;
    fast[2] = 64;
    fast[3] = 110;
    fast[4] = 110;
    fast[5] = 110;
    fast[6] = 170;
    fast[7] = 170;
    fast[8] = 170;
    fast[9] = 60;
    fast[10] = 60;
    fast[11] = 60;
    PUT_HALF(12, -659);
    PUT_HALF(14, 411);
    PUT_HALF(16, 4034);
    PUT_HALF(18, 1536);
    PUT_HALF(20, -3349);
    PUT_HALF(22, -1839);
    PUT_HALF(24, -2920);
    PUT_HALF(26, -1474);
    PUT_HALF(28, -2484);
    fast[30] = 0;
    ModelLightForGood(model, fast);
    fast[0] = 0;
    fast[1] = 0;
    fast[2] = 0;
    fast[3] = 0;
    fast[4] = 0;
    fast[5] = 0;
    fast[6] = 1;
    ModelTint(model, fast);
    world_model_ordering.buffer ^= 1;
    fast[0] = 0;
    fast[1] = 0;
    fast[2] = 0;
    fast[3] = 0;
    fast[4] = 0;
    fast[5] = 0;
    fast[6] = 1;
    ModelTint(model, fast);
    world_model_ordering.buffer ^= 1;
    SetUsualWorldLight();
}

/*
 * @routine world 800B69A4 RequestWorldFigure
 * WHAT IT DOES: Starts loading the model of the party's leader.
 * HOW: Only when nothing is being loaded and the disc drive is free. FinishWorldLeaderModel goes on when the file is there.
 * Entry: the model's number, 0 to 2. Exit: leader_model is the number.
 */
void RequestWorldFigure(s16 number)
{
    if (!world_model_loading && ClaimWorldLoader(2)) {
        leader_model_loaded = 0;
        DiscReadPacked(world_model_files[number * 2], world_model_files[number * 2 + 1], LEADER_FILE, FinishWorldLeaderModel);
        DiscStep();
        world_model_loading = 1;
    }
    leader_model = number;
}

/*
 * @routine world 800B6A4C SetUpWorldLeaderModel
 * WHAT IT DOES: Makes the leader's model ready to be drawn when its file is in memory.
 * HOW: Sends the pictures to video memory, makes the packets, sets the light, and marks the leader's number, alone of
 *      0 to 2, as loaded.
 * Entry: nothing. Exit: nothing.
 */
void SetUpWorldLeaderModel(void)
{
    WorldModelSlot *model;

    ModelTexturesSend((u32 *)LEADER_FILE + 1 + (leader_textures_at >> 2));
    model = leader_model_slot;
    ModelMemoryGive(model, LEADER_PACKETS, 0);
    LightWorldModel(model);
    leader_model_loaded = 1;
    world_model_slots[0] = world_model_slots[1] = world_model_slots[2] = -1;
    world_model_slots[leader_model] = 0;
}

/*
 * @routine world 800B6AEC FinishWorldLeaderModel
 * WHAT IT DOES: Goes on when the file of the leader's model is in memory.
 * HOW: Gives the disc drive back and makes the model ready, unless loading was stopped.
 * Entry: nothing. Exit: nothing.
 */
void FinishWorldLeaderModel(void)
{
    if (world_model_loading) {
        world_model_loading = 0;
        ReleaseWorldLoader(2);
        SetUpWorldLeaderModel();
    }
}

/*
 * @routine world 800B6B28 SetUpWorldModelSet
 * WHAT IT DOES: Makes the map's own set of models ready to be drawn.
 * HOW: Makes the packets of all of them, then takes from a table which model each number from 3 to 31 has in this
 *      set. The parts of model 24 are made see-through.
 * Entry: nothing. Exit: model_set_loaded is 1.
 */
void SetUpWorldModelSet(void)
{
    WorldModelSlot *model;
    ModelPart *parts;
    u8 *to;
    s32 i;
    s32 j;

    to = SET_PACKETS;
    for (i = 0; i < model_set_count; i++) {
        to = ModelMemoryGive(&model_set_models[i], to, i);
    }
    for (i = 3; i < 32; i++) {
        world_model_slots[i] = world_model_sets[world_model_set][i];
        if (world_model_slots[i] >= 0 && i == 24) {
            model = &model_set_models[world_model_slots[24] - 1];
            parts = (ModelPart *)(model->data + model->partsAt);
            for (j = 0; j < model->parts; j++) {
                SetModelPartBlend(&parts[j], 1);
            }
        }
    }
    model_set_loaded = 1;
}

/*
 * @routine world 800B6C84 LoadWorldExtraModels
 * WHAT IT DOES: Starts loading the extra models, numbers 32 to 42. Nothing is known to call it.
 * HOW: Only when nothing is being loaded. The memory is that of the last map sections, whose loading it stops.
 *      FinishWorldExtraModels goes on when the file is there.
 * Entry: nothing. Exit: nothing.
 */
void LoadWorldExtraModels(void)
{
    if (!world_model_loading) {
        CancelWorldBlockLoad();
        extra_model_file = FreeWorldBlockSlotsFrom(2);
        if (ClaimWorldLoader(2)) {
            world_model_loading = 1;
            extra_models_loaded = 0;
            DiscReadPacked(world_model_files[6], world_model_files[7], extra_model_file, FinishWorldExtraModels);
            DiscStep();
        }
    }
}

/*
 * @routine world 800B6D10 SetUpWorldExtraModels
 * WHAT IT DOES: Marks the extra models as loaded.
 * HOW: Their packets will go where the pictures stand in the file. Numbers 32 to 42 have models 13 to 23. Numbers
 *      41 and 42 get their colour.
 * Entry: nothing. Exit: extra_models_loaded is 1.
 */
void SetUpWorldExtraModels(void)
{
    s32 i;

    extra_model_packets = (u8 *)((u32 *)extra_model_file + ((extra_model_file->texturesAt >> 2) + 1));
    extra_models_loaded = 1;
    for (i = 32; i < 43; i++) {
        world_model_slots[i] = i - 19;
        if (world_model_slots[i] >= 0 && (i == 41 || i == 42)) {
            SetWorldModelColour(i, 0);
        }
    }
}

/*
 * @routine world 800B6DCC FinishWorldExtraModels
 * WHAT IT DOES: Goes on when the file of the extra models is in memory.
 * HOW: Gives the disc drive back and marks the models as loaded, unless loading was stopped.
 * Entry: nothing. Exit: nothing.
 */
void FinishWorldExtraModels(void)
{
    if (world_model_loading) {
        world_model_loading = 0;
        ReleaseWorldLoader(2);
        SetUpWorldExtraModels();
    }
}

/*
 * @routine world 800B6E08 DropExtraWorldModels
 * WHAT IT DOES: Gives up the extra models.
 * HOW: Numbers 32 to 42 have no model any more. Three frames later the loading of map sections goes on.
 * Entry: nothing. Exit: nothing.
 */
void DropExtraWorldModels(void)
{
    s32 i;

    if (extra_models_loaded) {
        extra_models_loaded = 0;
        section_load_delay = 3;
        for (i = 0; i < 43; i++) {
            extra_model_ready[i] = 0;
        }
        for (i = 32; i < 43; i++) {
            world_model_slots[i] = -1;
        }
    }
}

/*
 * @routine world 800B6E78 UpdateWorldModelLoad
 * WHAT IT DOES: Goes on loading models, once in each frame.
 * HOW: Has the disc reader work. When no entity uses the extra models they are given up, and after the wait the loading
 *      of map sections starts again.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldModelLoad(void)
{
    if (world_model_loading) {
        DiscStep();
    }
    if (extra_models_loaded && !HasExtraModelEntity()) {
        DropExtraWorldModels();
    }
    if (section_load_delay) {
        section_load_delay--;
        if (!section_load_delay) {
            AllowWorldBlockLoad();
        }
    }
}

/*
 * @routine world 800B6EFC GetWorldModel
 * WHAT IT DOES: Gives the loaded model of a model number.
 * HOW: A number out of range counts as 0. Numbers 0 to 2 are the leader's model, whose loading starts when it is
 *      another; 3 to 31 are of the map's own set; from 32 on they are the extra models, whose packets and light are
 *      made at the first call. Error 8 when their memory runs out.
 * Entry: the number. Exit: the model, NULL when it is not there.
 */
WorldModelSlot *GetWorldModel(s16 number)
{
    WorldModelSlot *model;
    s32 index;

    if (number < 0 || number >= 43) {
        number = 0;
    }
    if (world_model_slots[number] < 0) {
        if (number < 3) {
            RequestWorldFigure(number);
        } else if (number < 32) {
            return NULL;
        }
    }
    if (number < 3) {
        return leader_model_loaded ? leader_model_slot : NULL;
    }
    if (number < 32) {
        return model_set_loaded ? &model_set_models[world_model_slots[number] - 1] : NULL;
    }
    if (extra_models_loaded) {
        index = world_model_slots[number] - 13;
        if (!extra_model_ready[number]) {
            model = &extra_model_file->models[index];
            if (GetWorldModelSize(model) + (u32)extra_model_packets > EXTRA_PACKETS_END) {
                ReportWorldError(8);
            }
            extra_model_packets = ModelMemoryGive(model, extra_model_packets, index);
            if (number < 41) {
                LightWorldModel(model);
            }
            extra_model_ready[number] = 1;
        }
        return &extra_model_file->models[index];
    }
    return NULL;
}

/*
 * @routine world 800B7104 SetWorldModelSet
 * WHAT IT DOES: Chooses the map's own set of models.
 * HOW: Keeps its number and makes the set ready.
 * Entry: the set, 0 to 2. Exit: nothing.
 */
void SetWorldModelSet(s16 set)
{
    world_model_set = set;
    SetUpWorldModelSet();
}

/*
 * @routine world 800B7134 CancelWorldModelLoad
 * WHAT IT DOES: Stops loading models.
 * HOW: Stops the disc reader; what it had is not used.
 * Entry: nothing. Exit: nothing.
 */
void CancelWorldModelLoad(void)
{
    DiscStop();
    world_model_loading = 0;
}

/*
 * @routine world 800B715C SetHighwindUpgraded
 * WHAT IT DOES: Sets whether the airship flies with its jets.
 * HOW: Keeps the switch.
 * Entry: 1 or 0. Exit: nothing.
 */
void SetHighwindUpgraded(s32 on)
{
    highwind_upgraded = on;
}

/*
 * @routine world 800B716C IsHighwindUpgraded
 * WHAT IT DOES: Tells whether the airship flies with its jets.
 * HOW: Reads highwind_upgraded.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsHighwindUpgraded(void)
{
    return highwind_upgraded;
}
