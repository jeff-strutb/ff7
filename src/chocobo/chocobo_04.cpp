#include "game.h"

/* WHAT IT DOES: Gives the models that stand in the race course.
 * HOW: Each course has a list of its own.
 * Entry: nonzero for the short course.
 * Exit: the list. */
/* @implements 0x00767810 ff7 GetCourseStandingModels */
CourseModelStep *GetCourseStandingModels(int shortCourse)
{
    if (!shortCourse) {
        return (CourseModelStep *)longCourseStandingModels;
    }
    return (CourseModelStep *)shortCourseStandingModels;
}
