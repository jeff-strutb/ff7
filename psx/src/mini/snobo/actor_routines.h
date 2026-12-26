/* The routines that move the things on the slope of the snowboard game in the story. An actor's record holds the one that
 * runs in each frame, and they put each other there. It goes with story_pieces.h. */
#ifndef ACTOR_ROUTINES_H
#define ACTOR_ROUTINES_H

extern s16 balloon_values[4];
extern s16 story_moogle_steps[6];

extern s32 abs(s32 value);

void ThrowStorySnowman(StoryActor *actor);
void FadeStorySnowman(StoryActor *actor);
void WobbleStoryBigSnowman(StoryActor *actor);
void FadeStoryBigSnowman(StoryActor *actor);
void SwayStoryBigSnowman(StoryActor *actor);
void ThrowStoryDomePiece(StoryActor *actor);
void FadeStoryDome(StoryActor *actor);
void ThrowStoryCrystal(StoryActor *actor);
void FadeStoryCrystal(StoryActor *actor);
void AddStoryCrystalShard(StoryActor *from, s16 turn, s16 way, MathWork *work);
void FadeStoryRock(StoryActor *actor);
void ReleaseStoryBalloon(StoryActor *actor);
void FellStoryTree(StoryActor *actor);
void FadeStoryTree(StoryActor *actor);
void PatrolStoryMoogle(StoryActor *actor);
void TurnStoryPatrol(StoryActor *actor);
void ThrowStoryMoogle(StoryActor *actor);
void FadeStoryMoogle(StoryActor *actor);
void CrossStoryMoogle(StoryActor *actor);
void TurnStoryMoogle(StoryActor *actor);
void HopStoryMoogle(StoryActor *actor);
void HoldStoryMoogle(StoryActor *actor);
void LookRoundStoryMoogle(StoryActor *actor);
void FadeStoryStalactite(StoryActor *actor);
void StartStoryCrossingBall(StoryActor *actor);
void RollStoryCrossingBall(StoryActor *actor);
void WaitStoryStalactite(StoryActor *actor);
void StartStorySnowball(StoryActor *actor);

#endif
