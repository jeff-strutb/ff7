/* The balloons of the snowboard game of the Gold Saucer, and the titles two of them bring up. */
#include "ff7.h"
#include "slope_actors.h"

/* the kinds that give no points */
enum { BALLOON_CLOCK = 3, BALLOON_BOOST };

void DrawTimeAttackTitle(s32 time);
void DrawBoostTitle(s32 time);
void ShowTimeAttackTitle();                   /* the piece is left out in the call */
void ShowBoostTitle();

/*
 * @routine snobo2 800B1D74 PlaceSlopeBalloon
 * WHAT IT DOES: Puts a balloon on a piece of the course, 192 pixels above its place. With the clock there is only the one
 *      that lets the rider gain speed faster.
 * HOW: The kind also gives its colours.
 * Entry: the piece, the place with the kind. Exit: one more actor.
 */
void PlaceSlopeBalloon(s16 piece, KindPlace *place)
{
    if (place->kind == BALLOON_BOOST || saucer_is_race_against_clock == 0) {
        saucer_balloon_template.values[0] = place->kind;
        saucer_balloon_template.drawValue = (place->kind + 0x1F0 << 6 & 0xFFFF) | 0x2000000;
        SetStartPlace(piece, &saucer_balloon_template, &place->at);
        saucer_balloon_template.place.y -= 0xC0000;
        AddActor(piece, &saucer_balloon_template, 1);
    }
}

/*
 * @routine snobo2 800B1F34 UpdateSlopeBalloon
 * WHAT IT DOES: Lets a balloon float, and gives the rider what it is worth when he takes it.
 * HOW: Kind 3 starts the race against the clock, kind 4 lets him gain speed faster, the others give points. It takes the
 *      next of four models every eighth frame. It flies away when something was hit on its piece or one next to it.
 * Entry: the actor. Exit: its place and model, or the actor is free and the balloon counts.
 */
void UpdateSlopeBalloon(StoryActor *actor)
{
    s32 frame;

    if (actor->hitFlags != 0) {
        actor->isUsed = 0;
        PlaySnowboardSound(3, 249, 0);
        switch (actor->look.values[0]) {
        case BALLOON_CLOCK:
            ShowTimeAttackTitle();
            saucer_is_race_against_clock = 1;
            break;
        case BALLOON_BOOST:
            ShowBoostTitle();
            saucer_has_boost = 1;
            break;
        default:
            saucer_balloon_points_taken += saucer_balloon_points[actor->look.values[0]];
            break;
        }
    } else {
        frame = actor->timer++;
        actor->look.model = (frame >> 3 & 3) + 184;
        actor->look.place.y += rsin(frame * 32) * 2;
        if (saucer_hit_piece != 0 && abs(saucer_hit_piece - actor->piece) <= 1) {
            actor->look.move = ReleaseSlopeBalloon;
            saucer_hit_piece = 0;
        }
    }
}

/*
 * @routine snobo2 800B2084 ReleaseSlopeBalloon
 * WHAT IT DOES: Lets a balloon fly away, faster and faster. After 61 frames it flickers for 31 and goes.
 * HOW: It rises faster by half a pixel a frame. Its four models take turns, eight frames each.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ReleaseSlopeBalloon(StoryActor *actor)
{
    if (actor->extraCount++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->look.model = (actor->timer++ >> 3 & 3) + 184;
        actor->look.place.y += actor->velocity.y;
        actor->velocity.y -= 0x800;
    }
}

/*
 * @routine snobo2 800B2110 ShowTimeAttackTitle
 * WHAT IT DOES: Brings up the title of the race against the clock, as an actor that has no model.
 * HOW: Both titles share one record of what they begin with; it gets the routine that draws this one.
 * Entry: the piece, which its caller does not give; it does not matter, because the actor stays when the rider passes.
 * Exit: one more actor.
 */
void ShowTimeAttackTitle(s32 piece)
{
    saucer_title_template.move = UpdateTimeAttackTitle;
    AddActor(piece, &saucer_title_template, 2);
}

/*
 * @routine snobo2 800B220C UpdateTimeAttackTitle
 * WHAT IT DOES: Draws the title of the race against the clock for 62 frames.
 * HOW: Hands its count of frames to the routine that draws the title, which flashes by it.
 * Entry: the actor. Exit: the packets are linked in; the actor is free at the end.
 */
void UpdateTimeAttackTitle(StoryActor *actor)
{
    DrawTimeAttackTitle(actor->timer);
    if (actor->timer++ > 60) {
        actor->isUsed = 0;
    }
}

/*
 * @routine snobo2 800B2260 ShowBoostTitle
 * WHAT IT DOES: Brings up the title of the balloon that lets the rider gain speed faster, as an actor without a model.
 * HOW: Both titles share one record of what they begin with; it gets the routine that draws this one. The actor stays
 *      when the rider passes, so the piece does not matter.
 * Entry: the piece, which its caller does not give. Exit: one more actor.
 */
void ShowBoostTitle(s32 piece)
{
    saucer_title_template.move = UpdateBoostTitle;
    AddActor(piece, &saucer_title_template, 2);
}

/*
 * @routine snobo2 800B235C UpdateBoostTitle
 * WHAT IT DOES: Draws the title of the balloon that lets the rider gain speed faster for 62 frames.
 * HOW: Hands its count of frames to the routine that draws the title, which flashes by it.
 * Entry: the actor. Exit: the packets are linked in; the actor is free at the end.
 */
void UpdateBoostTitle(StoryActor *actor)
{
    DrawBoostTitle(actor->timer);
    if (actor->timer++ > 60) {
        actor->isUsed = 0;
    }
}
