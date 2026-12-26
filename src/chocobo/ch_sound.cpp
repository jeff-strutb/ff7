#include "game.h"

/* WHAT IT DOES: Chooses the sounds of the race course.
 * HOW: Notes the list of sound effects to load, nine for the long course and seven for the
 *      short one.
 * Entry: nonzero for the short course.
 * Exit: the sound commands that marks in the course call for. */
/* @implements 0x007643A0 ff7 GetCourseSounds */
CourseSound *GetCourseSounds(int shortCourse)
{
    if (!shortCourse) {
        courseEffects = (int *)longCourseEffects;
        courseEffectCount = 9;
        return (CourseSound *)longCourseSounds;
    }
    courseEffects = (int *)shortCourseEffects;
    courseEffectCount = 7;
    return (CourseSound *)shortCourseSounds;
}

/* WHAT IT DOES: Loads the sound effects of the course.
 * HOW: Goes through the list that was chosen with the course.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007643DF ff7 LoadCourseEffects */
void LoadCourseEffects(void)
{
    int effect;

    for (effect = 0; effect < courseEffectCount; effect++) {
        LoadSoundEffect(courseEffects[effect], 0);
    }
}

/* WHAT IT DOES: Frees the sound effects of the course.
 * HOW: Goes through the list that was chosen with the course.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076441C ff7 UnloadCourseEffects */
void UnloadCourseEffects(void)
{
    int effect;

    for (effect = 0; effect < courseEffectCount; effect++) {
        UnloadSoundEffect(courseEffects[effect], 15);
    }
}
