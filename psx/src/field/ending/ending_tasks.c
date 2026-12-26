/* The list of tasks: routines that are called once a picture. It has two ends that never run, the first with the highest
 * rank and the last with the lowest. */
#include "ff7.h"
#include "ending.h"

extern Task first_task;
extern Task last_task;

/* Puts the task in front of the one at. */
#define LINK_TASK() \
    task->kind = kind; \
    task->run = run; \
    task->state = TASK_IS_NEW; \
    task->rank = rank; \
    task->next = at; \
    task->previous = at->previous; \
    at->previous = task; \
    at = task->previous; \
    at->next = task

/*
 * @routine ending 800A310C TasksClear
 * WHAT IT DOES: Empties the list of tasks.
 * HOW: Joins its two ends.
 * Entry: nothing. Exit: nothing.
 */
void TasksClear(void)
{
    first_task.kind = 0;
    first_task.state = TASK_IS_END;
    first_task.rank = 255;
    first_task.previous = 0;
    first_task.next = &last_task;
    last_task.kind = 1;
    last_task.state = TASK_IS_END;
    last_task.rank = 0;
    last_task.previous = &first_task;
    last_task.next = 0;
}

/*
 * @routine ending 800A3178 TaskAdd
 * WHAT IT DOES: Puts a task into the list.
 * HOW: It goes in front of the first one with a lower rank. The task runs from the next picture on.
 * Entry: the task, its kind, its rank, its routine. Exit: nothing; with rank 0 it is left out.
 */
void TaskAdd(Task *task, s32 kind, u8 rank, void (*run)(Task *task))
{
    Task *at;

    at = &first_task;
    do {
        if (at->rank < rank) {
            LINK_TASK();
            return;
        }
        at = at->next;
    } while (at->next);
    if (at->rank < rank) {
        LINK_TASK();
    }
}

/*
 * @routine ending 800A3210 TasksRun
 * WHAT IT DOES: Runs the tasks of one picture.
 * HOW: Calls those that run, then lets the new ones run from the next picture on.
 * Entry: nothing. Exit: nothing.
 */
void TasksRun(void)
{
    Task *task;

    for (task = first_task.next; task->next; task = task->next) {
        if (task->state == TASK_RUNS) {
            task->run(task);
        }
    }
    for (task = first_task.next; task->next; task = task->next) {
        if (task->state == TASK_IS_NEW) {
            task->state = TASK_RUNS;
        }
    }
}

/*
 * @routine ending 800A32D8 TaskRemove
 * WHAT IT DOES: Takes a task out of the list.
 * HOW: Joins its two neighbours.
 * Entry: the task. Exit: nothing.
 */
void TaskRemove(Task *task)
{
    Task *previous;
    Task *next;

    previous = task->previous;
    next = task->next;
    previous->next = next;
    next->previous = previous;
}

/*
 * @routine ending 800A32F0 TaskRest
 * WHAT IT DOES: Lets a task rest.
 * HOW: It stays in the list and is not called. Nothing is known to reach it.
 * Entry: the task. Exit: nothing.
 */
void TaskRest(Task *task)
{
    task->state = TASK_RESTS;
}

/*
 * @routine ending 800A32FC TaskResume
 * WHAT IT DOES: Lets a task run.
 * HOW: Sets its state. Nothing is known to reach it.
 * Entry: the task. Exit: nothing.
 */
void TaskResume(Task *task)
{
    task->state = TASK_RUNS;
}

/*
 * @routine ending 800A3308 TaskMarkOver
 * WHAT IT DOES: Marks a task as over.
 * HOW: Sets its state; no routine here takes such a task out. Nothing is known to reach it.
 * Entry: the task. Exit: nothing.
 */
void TaskMarkOver(Task *task)
{
    task->state = TASK_IS_OVER;
}

/*
 * @routine ending 800A3314 TaskFind
 * WHAT IT DOES: Looks for a task by its kind.
 * HOW: Goes through the list from the highest rank down.
 * Entry: the kind. Exit: the task, 0 when there is none.
 */
Task *TaskFind(s16 kind)
{
    Task *task;

    for (task = first_task.next; task->next; task = task->next) {
        if (task->kind == kind) {
            return task;
        }
    }
    return 0;
}
