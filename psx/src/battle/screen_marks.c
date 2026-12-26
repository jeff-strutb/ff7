/* Where the units stand on the screen, for the marks and numbers that are shown over them. */
#include "battle_pictures.h"

#define HEAD_HEIGHT -500

extern SVECTOR no_offset;
extern Node actorMarkMatrices[];

/*
 * @routine battle 800B91CC ActorScreenPlacesUpdate
 * WHAT IT DOES: Works out where on the screen each unit stands.
 * HOW: Takes the middle part of the unit's model to the screen. With the fixed camera the party's place is taken
 *      instead, 500 above the ground and with the unit's own turn, so that it does not shake with the model.
 * Entry: nothing. Exit: nothing; the places are kept for the next picture.
 */
void ActorScreenPlacesUpdate(void)
{
    s32 screen;
    s32 cue;
    s32 flag;
    s32 i;

    if ((game_settings.options & 0x300) == 0x100) {
        for (i = 0; i < PARTY; i++) {
            actorMarkMatrices[i].parent = battleModels[i].root.parent;
            actorMarkMatrices[i].place.vx = battleModels[i].root.place.vx;
            actorMarkMatrices[i].place.vy = HEAD_HEIGHT;
            actorMarkMatrices[i].place.vz = battleModels[i].root.place.vz;
            actorMarkMatrices[i].turn.vx = battleModels[i].root.turn.vx;
            actorMarkMatrices[i].turn.vy = battleModels[i].root.turn.vy;
            actorMarkMatrices[i].turn.vz = battleModels[i].root.turn.vz;
            RotMatrixYXZ(&actorMarkMatrices[i].turn, &actorMarkMatrices[i].m);
            ApplyChildMatrix(&actorMarkMatrices[i]);
            RotTransPers(&no_offset, &screen, &cue, &flag);
            actorScreenPlaces[i].markX = screen;
            actorScreenPlaces[i].markY = screen >> 16;
        }
        for (i = FIRST_ENEMY; i < UNITS; i++) {
            SetRotMatrix(&battleModels[i].parts[battleModels[i].bones[0]].m);
            SetTransMatrix(&battleModels[i].parts[battleModels[i].bones[0]].m);
            RotTransPers(&no_offset, &screen, &cue, &flag);
            actorScreenPlaces[i].markX = screen;
            actorScreenPlaces[i].markY = screen >> 16;
        }
    } else {
        for (i = 0; i < UNITS; i++) {
            SetRotMatrix(&battleModels[i].parts[battleModels[i].bones[0]].m);
            SetTransMatrix(&battleModels[i].parts[battleModels[i].bones[0]].m);
            RotTransPers(&no_offset, &screen, &cue, &flag);
            actorScreenPlaces[i].markX = screen;
            actorScreenPlaces[i].markY = screen >> 16;
        }
    }
}

/*
 * @routine battle 800B950C PublishActorScreenPlaces
 * WHAT IT DOES: Makes the units' places that were worked out last the ones that count.
 * HOW: Copies them for all ten.
 * Entry: nothing. Exit: nothing.
 */
void PublishActorScreenPlaces(void)
{
    s32 i;

    for (i = 0; i < UNITS; i++) {
        actorScreenPlaces[i].screenX = actorScreenPlaces[i].markX;
        actorScreenPlaces[i].screenY = actorScreenPlaces[i].markY;
    }
}
