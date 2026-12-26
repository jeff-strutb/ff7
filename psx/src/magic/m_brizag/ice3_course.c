/* The choice between the two courses of the spell Ice 3: shards alone for one target, ribbons first for several. */
#include "ice3.h"

#define LARGEST_TARGET 1644

/*
 * @routine m_brizag 801B303C SetUpIce3
 * WHAT IT DOES: Starts the spell's course and prepares the pieces of the block of ice for it.
 * HOW: Counts the targets. A single one gets the shards at the middle of its body, with a size from its radius, and a block that melts. For several
 *      the ribbons start at their middle, 0x500 above the ground, and the block will burst. The task ends at once.
 * Entry: nothing; the targets are in the effect's global. Exit: the pieces, and for several targets their middle.
 */
void SetUpIce3(void)
{
    Ice3Task *course;
    IceSetup *setup;
    s32 i;
    s32 count;
    s32 target;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & ice3_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    course = RUNNING(Ice3Task);
    course->state = -1;
    setup = (IceSetup *)FAST_RAM;
    setup->model = ice3_block_model;
    setup->longestDelay = 10;
    setup->firstSpeed = 12;
    if (count == 1) {
        course = START(Ice3Task, RunIce3Shards);
        GetActorBonePosition(target, battleModels[target].centerPart, &course->place);
        course->size = battleModels[target].bodyRadius + 256;
        if (course->size > LARGEST_TARGET) {
            course->size = LARGEST_TARGET;
        }
        course->volley = 0;
        course->value = 0;
        SetUpIce3Melt(setup);
        PlayEffectSound(32, GetTargetsSoundPan(ice3_targets), 121);
    } else {
        course = START(Ice3Task, RunIce3Ribbons);
        GetTargetsCentre(ice3_targets, &course->place);
        course->place.vy = -0x500;
        course->size = 0x700;
        ice3_targets_middle = course->place;
        SetUpIce3Burst(setup);
        PlayEffectSound(41, GetTargetsSoundPan(ice3_targets), 163);
    }
}
