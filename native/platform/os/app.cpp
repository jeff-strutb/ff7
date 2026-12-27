/* app.cpp: the game from its start to its end, and the makers and enders of its objects.
 *
 * The decompilation has an object's constructor twice: as a class of its own where the object is made
 * (new HighwayNodeList), and as the function that does the work (Object::MakeHighwayNodeList). In the
 * original both are the same code. Here the first calls the second. */
#include "game.h"
#include "os.h"
#include "check.h"
#include "gfx.h"

/* the game's own WinMain (src/lib/file/file.cpp): sets up, runs a mode's step after another, cleans up */
extern "C" int ff7_main(void) { return RunWindowsProgram(1, 0, 0, 0); }

static int s_quiet;
static int s_guarded;                      /* the check has set the party: nobody dies and only it acts; 2: all act */

static void guard(void)
{
    int i;
    for (i = 0; i < 10; i++)
        if (battleActors[i].kind != -1) {
            battleActors[i].hp = battleActors[i].maxHp = 9999999;
            battleActors[i].mp = battleActors[i].maxMp = 9999;
        }
    if (s_guarded == 1)
        gaugeWaitTime = 0x7000;
}

/* a battle's rounds have gone by for a while with nothing queued and nothing shown */
extern "C" int check_idle(void)
{
    int i;
    if (currentGameMode == 1)
        return 1;
    if (s_guarded && battleStep >= 5)
        guard();
    for (i = 0; i < 64 && actionQueue[i].priority == 255; i++)
        ;
    s_quiet = i == 64 && battleStep >= 7 && !animRecordCount ? s_quiet + 1 : 0;
    return s_quiet > 20;
}

/* a check's own actions: 101 A B C is the party; 100 ACTOR COMMAND NUMBER TARGETS is an action of a battle,
 * where everybody is kept alive and only the check acts; 103 EFFECT gives all attacks this effect;
 * 104 KIND NUMBER ACTOR TARGETS starts an effect at once: 0 of a limit break, 1 one of Tifa's blows, 2 a barrier's flash */
static int ask_battle(const int *ask)
{
    int i;
    if (ask[0] == 101) {
        for (i = 0; i < 3; i++) {
            partyMembers[i] = (u8)ask[1 + i];
            if (currentGameMode == 1)
                fieldParty[i] = (u8)ask[1 + i];
            if (ask[1 + i] == 6 || ask[1 + i] == 7) {      /* a new game has two others in their places */
                u8 *c = (u8 *)&characterRecords[ask[1 + i]];
                c[0] = (u8)ask[1 + i];
                c[28] = ask[1 + i] == 6 ? 101 : 114;       /* the weapon */
                *(u16 *)(c + 44) = *(u16 *)(c + 46) = *(u16 *)(c + 56) = 500;
            }
        }
        s_guarded = ask[4] ? 2 : 1;
        return 1;
    }
    if (ask[0] == 104) {
        if (currentGameMode == 1 || s_quiet <= 20)
            return 0;
        actingActor = (s8)ask[3];
        actionTargets = (s16)ask[4];
        battleActorStates[ask[3]].actionKind = 20;
        battleActorStates[ask[3]].actionIndex = (s8)ask[2];
        if (!ask[1]) {
            AT(int (*)(int, int), limitEffectRoutines[ask[2]])(ask[4], ask[3]);
        } else if (ask[1] == 1) {
            PrepareTifaLimits(ask[4], ask[3]);
            StartTifaBlow(ask[4], ask[3], ask[2]);
        } else {
            StartBarrierFlash(ask[3]);
        }
        s_quiet = 0;
        return 1;
    }
    if (ask[0] == 103) {
        for (i = 0; i < 128; i++) {
            ((u8 *)attackRecords)[i * 28 + 13] = (u8)ask[1];
            ((u8 *)limitAttackRecords)[i * 28 + 13] = (u8)ask[1];
            if (i < 32)
                ((u8 *)sceneAttacks)[i * 28 + 13] = (u8)ask[1];
        }
        return 1;
    }
    if (currentGameMode == 1 || s_quiet <= 20)
        return 0;
    for (i = 0; i < 10; i++)
        battleActors[i].statuses = 0;
    guard();
    if (ask[2] == 20 && ask[1] < 3) {
        u8 *limits = (u8 *)&memberStats[0].limitBreaks + ask[1] * 0x440;
        limits[0] = (u8)ask[3];
        for (i = 0; i < 28; i++)
            limits[8 + i] = (u8)limitAttackRecords[ask[3] * 28 + i];
    }
    s_quiet = 0;
    QueueBattleCommand(ask[1], 2, ask[2], ask[3], ask[4]);
    return 1;
}

/* a check's own request to the field, as opcodes 0x20, 0x49, 0x60 and 0x70 make theirs */
extern "C" int check_ask(const int *ask)
{
    static uint32_t since;                /* the tick it was asked for first; 0: it has been done */
    if (ask[0] == 102) {                  /* 102 MODEL: a vehicle or a chocobo of the world map stands where the player is */
        FRAME { SLOT WorldPosition place; } L;
        if (currentGameMode != 3 || !playerWorldEntity || !HasWorldPlayerControl())
            return 0;
        GetPlayerEntityPosition(REF(&L.place));
        AddWorldEntity();
        SetActiveEntityModel(ask[1]);
        PlaceActiveEntity(&L.place);
        CallEntityScript(ask[1], 0);
        return 1;
    }
    if (ask[0] == 103 && currentGameMode == 3) {       /* 103 NUMBER: a script of the world map itself */
        if (!HasWorldPlayerControl())
            return 0;
        CallWorldSystemScript(ask[1]);
        return 1;
    }
    if (ask[0] == 104 && currentGameMode == 3) {       /* 104 OUT SPEED KIND: its fade, of kind 1 to black, else to white */
        (ask[1] ? StartWorldFadeOut : StartWorldFadeIn)(ask[2], ask[3]);
        return 1;
    }
    if (ask[0] == 105 && currentGameMode == 1)         /* 105 ENTITY SCRIPT: a script of a field, as another script would ask for it */
        return fieldState && fieldScript && RequestEntityScript((s16)ask[1], 5, (s16)ask[2]);
    if (ask[0] == 106 && currentGameMode == 1) {       /* 106 PLACE VALUE: a byte that the scripts keep; 0 and 1 are the story's moment */
        savedVars[ask[1]] = (u8)ask[2];
        return 1;
    }
    if (ask[0] == 111) {                  /* 111 NUMBER X Y WIDTH HEIGHT: a message of the world map */
        FRAME { SLOT PsxShortVector frame; } L;
        if (currentGameMode != 3 || !HasWorldPlayerControl())
            return 0;
        L.frame.x = (s16)ask[2];
        L.frame.y = (s16)ask[3];
        L.frame.z = (s16)ask[4];
        L.frame.height = (s16)ask[5];
        SetWorldMessageFrame(&L.frame);
        ShowWorldMessage((u8)ask[1]);
        return 1;
    }
    if (ask[0] == 110) {                  /* 110 ENTITY PLACE: the entity's script goes on at that place of the field's */
        if (currentGameMode != 1 || !fieldState || !fieldScript || fieldState->request)
            return 0;
        CloseAllFieldWindows();
        scriptPlace[ask[1]] = (u16)ask[2];
        entityWait[ask[1]] = 0;
        return 1;
    }
    if (ask[0] >= 100)
        return ask_battle(ask);
    if (currentGameMode != 1 || !fieldState)
        return 0;
    if (!since)
        since = gfx_ticks();
    if (fieldState->request && fieldState->requestState != 2 && gfx_ticks() - since < 300)
        return 0;                         /* a script's own comes first, but not for ever */
    since = 0;
    fieldState->request = ask[0];
    fieldState->requestState = 0;
    fieldState->requestValue = ask[1];
    fieldState->entryX = ask[2];
    fieldState->entryY = ask[3];
    fieldState->entryTriangle = ask[4];
    fieldState->firstTileStates = ask[5];
    return 1;
}

#define SELF ((Object *)this)

/* ---- the motorcycle ---- */
struct HighwayMatrixSet { HighwayMatrixSet(); ~HighwayMatrixSet(); };
HighwayMatrixSet::HighwayMatrixSet() { SELF->InitHighwayMatrixSet(); }
HighwayMatrixSet::~HighwayMatrixSet() { SELF->FreeHighwayMatrixSet(); }
struct HighwayCameraObject { HighwayCameraObject(); };
HighwayCameraObject::HighwayCameraObject() { SELF->MakeHighwayCamera(); }
struct HighwayModelList { HighwayModelList(); ~HighwayModelList(); };
HighwayModelList::HighwayModelList() { SELF->MakeHighwayModelList(); }
HighwayModelList::~HighwayModelList() { SELF->FreeHighwayModelList(); }
struct HighwayNodeList { HighwayNodeList(); };
HighwayNodeList::HighwayNodeList() { SELF->MakeHighwayNodeList(); }
struct HighwayBackdropObject { HighwayBackdropObject(); };
HighwayBackdropObject::HighwayBackdropObject() { SELF->InitHighwayBackdrop(); }
struct HighwayDisplayObject { HighwayDisplayObject(); ~HighwayDisplayObject(); };
HighwayDisplayObject::HighwayDisplayObject() { SELF->MakeHighwayDisplay(); }
HighwayDisplayObject::~HighwayDisplayObject() { SELF->FreeHighwayDisplay(); }
struct HighwayRoadObject { HighwayRoadObject(); ~HighwayRoadObject(); };
HighwayRoadObject::HighwayRoadObject() { SELF->MakeHighwayRoad(); }
HighwayRoadObject::~HighwayRoadObject() { SELF->FreeHighwayRoad(); }
struct HighwayPieceObject { HighwayPieceObject(); };
HighwayPieceObject::HighwayPieceObject() { SELF->InitHighwayPiece(); }
struct HighwayPictureObject { HighwayPictureObject(int *names, int count); ~HighwayPictureObject(); };
HighwayPictureObject::HighwayPictureObject(int *names, int count) { SELF->MakeHighwayPictures(names, count); }
HighwayPictureObject::~HighwayPictureObject() { SELF->FreeHighwayPictures(); }
struct HighwayDisplayPictures { HighwayDisplayPictures(ref<char> *names); ~HighwayDisplayPictures(); };
HighwayDisplayPictures::HighwayDisplayPictures(ref<char> *names) { SELF->MakeHighwayDisplayPictures((int *)names); }
HighwayDisplayPictures::~HighwayDisplayPictures() { SELF->FreeHighwayDisplayPictures(); }

/* ---- the snowboard ---- */
struct SlopeFaceDrawer { SlopeFaceDrawer(); ~SlopeFaceDrawer(); };
SlopeFaceDrawer::SlopeFaceDrawer() { SELF->InitSlopeDrawer(); }
SlopeFaceDrawer::~SlopeFaceDrawer() { SELF->CloseSlopeDrawer(); }
struct SlopeModels { ~SlopeModels(); };
SlopeModels::~SlopeModels() { SELF->EndSlopeModels(); }
struct RiderFigure { ~RiderFigure(); };
RiderFigure::~RiderFigure() { SELF->CloseRiderModel(); }
struct SnowboardPanel { SnowboardPanel(); ~SnowboardPanel(); };
SnowboardPanel::SnowboardPanel() { SELF->MakeSnowboardPanel(); }
SnowboardPanel::~SnowboardPanel() { SELF->FreeSnowboardPanel(); }
struct RiderLimb { RiderLimb(); };
RiderLimb::RiderLimb() { SELF->InitRiderLimb(); }

struct ModelColour { int value; ModelColour(int colour); };
ModelColour::ModelColour(int colour) { SELF->InitTmdColour(colour); }
/* Object::FadeWithDepth reads all four bytes of a colour from the place on the stack of its first one.
 * There is no such place here, so this is the same sum over the whole colour. */
struct Fader { int FadeWithDepth(ModelColour colour, float depth, int mode); };
int Fader::FadeWithDepth(ModelColour colour, float depth, int)
{
    float left = depth < 0.0f ? 1.0f : depth > 4096.0f ? 0.0f : 1.0f - depth * 0.00024414062f;
    int r = (int)((float)(colour.value & 0xff) * left);
    int g = (int)((float)(colour.value >> 8 & 0xff) * left);
    int b = (int)((float)(colour.value >> 16 & 0xff) * left);
    return (int)(0xff000000u | (u32)r << 16 | (u32)g << 8 | (u32)b);
}

/* ---- the roller coaster ---- */
class CoasterDrawing { public: CoasterDrawing(); ~CoasterDrawing(); };
CoasterDrawing::CoasterDrawing() { SELF->CreateCoasterDrawing(); }
CoasterDrawing::~CoasterDrawing() { SELF->FreeCoasterDrawing(); }
