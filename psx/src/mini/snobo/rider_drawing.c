/* The snowboard rider's body: the turns of his joints, and his parts on the list of what is drawn. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte.h"
#include "snobo_gte_by_one.h"

/* The turns of a matrix alone, and a number behind them. */
typedef struct {
    s16 m[3][3];
    s16 link;
} ShortMatrix;

/* A joint of the body. */
typedef struct {
    ShortMatrix place;          /* the way to it; the number is the joint it hangs on, below 0 none */
    ShortMatrix turn;           /* its turn at rest; the number is the joint that turns it, below 0 none */
    ShortMatrix toModel;        /* from the joint to its model; the number is its distance */
    s16 isFixed;                /* it has no distance */
    s16 unk3E;
} BodyJoint;

/* A part of the body that is drawn. */
typedef struct {
    s16 model;
    s16 drawMode;
    s16 turn;                   /* the joint that turns it */
    s16 place;                  /* the joint it stands at, below 0 the body's own place */
} BodyPart;

/* What drawing the rider keeps in the fast RAM. */
typedef struct {
    ShortMatrix turns[19];
    SVECTOR places[19];
    SVECTOR partPlaces[15];
    s32 unk28C[8];
    MATRIX turn;
    MATRIX screen;
    MATRIX body;                /* the rider's matrix in the camera's view */
    ShortMatrix first;
    ShortMatrix second;
    VECTOR sum;
    SVECTOR arm;
} BodyWork;

/* The three turns of a joint. */
typedef struct { s16 x, y, z; } JointTurns;

/* The matrices of turns about one axis, from a row of the table with sine and cosine. */
#define SET_TURN_X(matrix, row) { \
    s16 sine = (row)[0]; \
    s16 cosine = (row)[1]; \
    (matrix)->m[0][0] = 0x1000; \
    (matrix)->m[0][1] = 0; \
    (matrix)->m[0][2] = 0; \
    (matrix)->m[1][0] = 0; \
    (matrix)->m[2][0] = 0; \
    (matrix)->m[1][1] = cosine; \
    (matrix)->m[1][2] = -sine; \
    (matrix)->m[2][1] = sine; \
    (matrix)->m[2][2] = cosine; \
}
#define SET_TURN_Y(matrix, row) { \
    s16 sine = (row)[0]; \
    s16 cosine = (row)[1]; \
    (matrix)->m[0][1] = 0; \
    (matrix)->m[1][0] = 0; \
    (matrix)->m[1][1] = 0x1000; \
    (matrix)->m[1][2] = 0; \
    (matrix)->m[2][1] = 0; \
    (matrix)->m[0][0] = cosine; \
    (matrix)->m[0][2] = sine; \
    (matrix)->m[2][0] = -sine; \
    (matrix)->m[2][2] = cosine; \
}
#define SET_TURN_Z(matrix, row) { \
    s16 sine = (row)[0]; \
    s16 cosine = (row)[1]; \
    (matrix)->m[0][2] = 0; \
    (matrix)->m[1][2] = 0; \
    (matrix)->m[2][0] = 0; \
    (matrix)->m[2][1] = 0; \
    (matrix)->m[2][2] = 0x1000; \
    (matrix)->m[0][0] = cosine; \
    (matrix)->m[0][1] = -sine; \
    (matrix)->m[1][0] = sine; \
    (matrix)->m[1][1] = cosine; \
}

extern BodyJoint rider_joints[19];
extern BodyPart rider_body_parts[15];

/*
 * @routine snobo 800A8E20 AddRiderBody
 * WHAT IT DOES: Puts the rider's body in its present pose on the list of what is drawn.
 * HOW: Each joint gets the matrix of its three turns, between its turn at rest and the way to its model. Joints are
 *      turned by the joint they belong to, and then get their places: the distance along the joint, added to the place
 *      of the joint before. The body hangs 881 below its middle, in sixteenths of a pixel. Some signs of a turn change on
 *      the way into the view, because the models are kept with two axes the other way.
 * Entry: the rider's matrix, the camera's matrix. Exit: slope_things is 15 longer.
 */
s32 AddRiderBody(MATRIX *model, MATRIX *view)
{
    BodyWork *work;
    MATRIX unusedMatrix;
    VECTOR unusedPlace;

    work = (BodyWork *)FAST_RAM;
    {
        ShortMatrix *turn = work->turns;
        JointTurns *pose = (JointTurns *)rider_pose;
        BodyJoint *joint = rider_joints;
        s32 count = 19;

        while (--count != -1) {
            s16 *first;                 /* a row of the table, then the matrix made from it */
            s16 *second;
            s16 *row;

            first = &sin_cos_rows[pose->z & 0xFFF].sin;
            SET_TURN_Z(&work->first, first);
            first = &work->first.m[0][0];
            second = &sin_cos_rows[pose->x & 0xFFF].sin;
            SET_TURN_X(&work->second, second);
            second = &work->second.m[0][0];
            gte_SetRotByOne(&work->first);
            TURN_MATRIX_BY_ONE(&work->second, &work->first);
            row = &sin_cos_rows[pose->y & 0xFFF].sin;
            SET_TURN_Y(&work->second, row);
            gte_SetRotByOne(&work->first);
            TURN_MATRIX_BY_ONE(&work->second, &work->first);
            gte_SetRotByOne(&joint->turn);
            TURN_MATRIX_BY_ONE(&work->first, &work->first);
            gte_SetRotByOne(&work->first);
            TURN_MATRIX_BY_ONE(&joint->toModel, turn);
            turn++;
            pose++;
            joint++;
        }
    }
    {
        BodyJoint *joint = rider_joints;
        ShortMatrix *turn = work->turns;
        SVECTOR *place = work->places;
        s32 count;

        work->arm.vx = work->arm.vy = 0;
        work->turn.t[0] = work->turn.t[1] = work->turn.t[2] = 0;
        gte_SetTransByOne(&work->turn);
        count = 19;
        while (--count != -1) {
            if (joint->turn.link >= 0) {
                gte_SetRotByOne(&work->turns[joint->turn.link]);
                TURN_MATRIX_BY_ONE(turn, turn);
            }
            if (joint->isFixed == 0) {
                gte_SetRotByOne(turn);
                TURN_MATRIX_BY_ONE(&joint->place, &work->turn);
                gte_SetRotByOne(&work->turn);
                work->arm.vz = joint->toModel.link;
                gte_LoadV0(&work->arm);
                gte_rt();
                gte_StoreSum(&work->sum);
                place->vx = work->sum.vx >> 3;
                place->vy = work->sum.vy >> 3;
                place->vz = work->sum.vz >> 3;
            }
            joint++;
            turn++;
            place++;
        }
    }
    {
        BodyJoint *joint = rider_joints;
        SVECTOR *place = work->places;
        s32 count = 19;

        while (--count != -1) {
            if (joint->place.link >= 0) {
                SVECTOR *before = &work->places[joint->place.link];

                place->vx += before->vx;
                place->vy += before->vy;
                place->vz += before->vz;
            }
            joint++;
            place++;
        }
    }
    gte_SetRotByOne(model);
    gte_LoadV0(&pose_offset);
    gte_rtv0();
    gte_StoreSum(&work->sum);
    work->sum.vy -= 881;
    work->first.m[0][0] = model->m[0][0];
    work->first.m[1][0] = model->m[1][0];
    work->first.m[2][0] = model->m[2][0];
    work->first.m[0][1] = -model->m[0][1];
    work->first.m[1][1] = -model->m[1][1];
    work->first.m[2][1] = -model->m[2][1];
    work->first.m[0][2] = -model->m[0][2];
    work->first.m[1][2] = -model->m[1][2];
    work->first.m[2][2] = -model->m[2][2];
    gte_SetRotByOne(&work->first);
    work->turn.t[0] = (work->sum.vx >> 4) + model->t[0];
    work->turn.t[1] = (work->sum.vy >> 4) + model->t[1];
    work->turn.t[2] = (work->sum.vz >> 4) + model->t[2];
    gte_SetTransByOne(&work->turn);
    {
        SVECTOR *place = work->partPlaces;
        BodyPart *part = rider_body_parts;
        s32 count = 15;

        while (--count != -1) {
            if (part->place >= 0) {
                gte_LoadV0(&work->places[part->place]);
                gte_rt();
                gte_StoreSum(&work->sum);
                place->vx = work->sum.vx;
                place->vy = work->sum.vy;
                place->vz = work->sum.vz;
            } else {
                place->vx = work->turn.t[0];
                place->vy = work->turn.t[1];
                place->vz = work->turn.t[2];
            }
            part++;
            place++;
        }
    }
    {
        SVECTOR *place = work->partPlaces;
        BodyPart *part = rider_body_parts;
        s32 count;

        work->turn = *view;
        gte_SetRotByOne(&work->turn);
        TURN_MATRIX_BY_ONE(model, &work->body);
        count = 15;
        while (--count != -1) {
            SlopeThing *thing;
            ShortMatrix *from;

            gte_SetRotByOne(&work->turn);
            gte_SetTransByOne(&work->turn);
            gte_LoadV0(place);
            gte_rt();
            gte_StoreSum(work->screen.t);
            from = &work->turns[part->turn];
            work->screen.m[0][0] = from->m[0][0];
            work->screen.m[0][1] = -from->m[0][1];
            work->screen.m[0][2] = -from->m[0][2];
            work->screen.m[1][0] = -from->m[1][0];
            work->screen.m[1][1] = from->m[1][1];
            work->screen.m[1][2] = from->m[1][2];
            work->screen.m[2][0] = -from->m[2][0];
            work->screen.m[2][1] = from->m[2][1];
            work->screen.m[2][2] = from->m[2][2];
            gte_SetRotByOne(&work->body);
            TURN_MATRIX_BY_ONE(&work->screen, &work->screen);
            place++;
            thing = &slope_things[slope_thing_count++];
            thing->screen = work->screen;
            thing->kind = 0;
            thing->model = part->model;
            thing->drawMode = part->drawMode;
            thing->drawValue = 0;
            part++;
        }
    }
}
