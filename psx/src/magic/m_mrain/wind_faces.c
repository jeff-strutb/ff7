/* Meteorain's wind: how its texture is laid round the model. */
#include "meteorain.h"

/* A textured face of the model, with four corners. */
typedef struct {
    u16 corners[4];             /* 00: how far each lies behind the first one */
    u8 u0, v0;                  /* 08 */
    u16 palette;                /* 0A */
    u8 u1, v1;                  /* 0C */
    u8 u2, v2;                  /* 0E */
    u8 u3, v3;                  /* 10 */
    u16 colour;                 /* 12 */
} WindFace;

/* A face in the order of the angles. */
typedef struct {
    s16 angle;                  /* 00 */
    u8 face;                    /* 02 */
    u8 alwaysZero;                   /* 03 */
} FaceOrder;

/* The same as one word, to change two of them over. */
#define ORDER_WORD(n) (*(s32 *)&meteorain_wind_face_order[n])

extern FaceOrder meteorain_wind_face_order[];

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);

/*
 * @routine m_mrain 801B0494 MapMeteorainWindFaces
 * WHAT IT DOES: Lays the texture once round the model of the wind.
 * HOW: Works out at which angle round the middle each face stands, sorts the faces by it, and gives them strips of the texture from right to left
 *      in that order. The strips share the 256 dots of the width; the last ones get one more where they do not divide evenly. All go
 *      from line 255 up to line 128.
 * Entry: the work area, the model's corners, the list of faces with its count. Exit: the first face; the faces' texture places are set.
 */
s32 *MapMeteorainWindFaces(WindWork *work, u8 *corners, s32 *list)
{
    s32 count;
    s32 rest;
    s32 n;
    s32 number;
    s32 j;
    s32 i;
    SVECTOR *corner;
    s32 z;
    s32 y;
    s32 x;
    WindFace *face;

    work->start.vx = 0;
    work->start.vy = 0;
    work->start.vz = -0x1000;
    count = *list;
    n = 0;
    face = (WindFace *)(list + 1);
    for (i = 0; i < count; i++, face++) {
        corner = (SVECTOR *)(corners + face->corners[0]);
        x = corner->vx;
        y = corner->vy;
        z = corner->vz;
        corner = (SVECTOR *)(corners + face->corners[1]);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        corner = (SVECTOR *)(corners + face->corners[2]);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        corner = (SVECTOR *)(corners + face->corners[3]);
        x += corner->vx;
        y += corner->vy;
        z += corner->vz;
        face->u3 = 0;
        face->u2 = 0;
        face->u1 = 0;
        face->u0 = 0;
        x /= 4;
        y /= 4;
        z /= 4;
        work->way.vx = x;
        work->way.vy = 0;
        work->way.vz = z;
        VectorNormal(&work->way, &work->way);
        number = AngleBetweenVectors(&work->start, &work->way, &work->axis);
        if (work->axis.vy > 0) {
            number = 0x1000 - number;
        }
        meteorain_wind_face_order[n].angle = number;
        meteorain_wind_face_order[n].face = i;
        meteorain_wind_face_order[n].alwaysZero = 0;
        n++;
    }
    number = count;
    for (i = 0; i < number - 1; i++) {
        for (j = i + 1; j < number; j++) {
            if (meteorain_wind_face_order[i].angle > meteorain_wind_face_order[j].angle) {
                n = ORDER_WORD(i);
                ORDER_WORD(i) = ORDER_WORD(j);
                ORDER_WORD(j) = n;
            }
        }
    }
    j = 255;
    rest = 256 % number;
    face = (WindFace *)(list + 1);
    for (i = 0; i < number; i++) {
        y = meteorain_wind_face_order[i].face;
        if (i < number - rest) {
            n = j - 256 / number;
        } else {
            n = j - 256 / number - 1;
            if (n < 0) {
                n = 0;
            }
        }
        face[y].u0 = face[y].u1 = j;
        j = n;
        face[y].u2 = face[y].u3 = j;
        face[y].v0 = face[y].v2 = 255;
        face[y].v1 = face[y].v3 = 128;
    }
    return (s32 *)face;
}

/*
 * @routine m_mrain 801B083C PrepareMeteorainWind
 * WHAT IT DOES: Gets the model of the wind ready.
 * HOW: Finds the list of faces behind the corners and has the texture laid round them. The stack stands at the end of the fast RAM meanwhile.
 * Entry: the work area with the model in it. Exit: the work area's result, which nothing here sets.
 */
s32 PrepareMeteorainWind(WindWork *work)
{
    u8 *corners;
    s32 *list;

    corners = (u8 *)(work->model + 1);
    list = (s32 *)(corners + *work->model);
    work->textureBits = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    MapMeteorainWindFaces(work, corners, list + 1);
    ResetStack();
    return work->result;
}
