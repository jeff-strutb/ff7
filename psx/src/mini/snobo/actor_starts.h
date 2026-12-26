/* The things on the slope that are put there by the routines beside them: moogles that a dome of snow held, stalactites,
 * snowballs, and signs before a jump. It goes with story_pieces.h. */
#ifndef ACTOR_STARTS_H
#define ACTOR_STARTS_H

/* what each kind begins with */
extern ActorStart dome_moogle_template;
extern ActorStart stalactite_template;
extern ActorStart bouncing_ball_template;
extern ActorStart crossing_ball_template;
extern ActorStart jump_sign_template;
extern s16 jump_sign_models[2];

/* A sign that shows the way to a jump. */
extern __inline__ void AddStoryJumpSign(s16 piece, s16 turn, s16 kind, Place *place)
{
    jump_sign_template.model = jump_sign_models[kind];
    jump_sign_template.turn.vy = turn;
    jump_sign_template.place.x = place->x;
    jump_sign_template.place.y = place->y;
    jump_sign_template.place.z = place->z;
    AddStoryActor(piece, &jump_sign_template);
}

#endif
