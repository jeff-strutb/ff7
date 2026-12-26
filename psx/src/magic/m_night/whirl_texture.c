/* How the texture is laid round the model of Nightmare's whirl. */
#include "nightmare.h"

/* The faces whose middle is higher up than this belong to the upper ring. */
#define UPPER_RING -555

/* A textured face of the model, with four corners. */
typedef struct {
    u16 points[4];              /* 00: in bytes from the first point */
    u8 u0, v0;                  /* 08 */
    u16 palette;                /* 0A */
    u8 u1, v1;                  /* 0C */
    u8 u2, v2;                  /* 0E */
    u8 u3, v3;                  /* 10 */
    u16 colour;                 /* 12 */
} WhirlFace;

/* A face in the order of the angles. */
typedef struct {
    s16 angle;                  /* 00 */
    u8 face;                    /* 02 */
    u8 upper;                   /* 03 */
} FaceOrder;

/* Two of them are changed over as one word. */
#define ORDER_WORD(order) (*(s32 *)&(order))

extern FaceOrder nightmare_upper_faces[];
extern FaceOrder nightmare_lower_faces[];

/*
 * @routine m_night 801B048C MapNightmareWindFaces
 * WHAT IT DOES: Lays the texture once round each of the two rings of faces that make up the model of the whirl.
 * HOW: Works out at which angle round the middle each face stands and puts it into the list of the upper or of the lower ring. Both lists are
 *      sorted by the angle; then the faces get strips of the texture from right to left in that order, the two rings the other way round from each
 *      other. The strips share the 256 dots of the width; the last ones get one more where they do not divide evenly. The upper ring gets lines
 *      128 to 192, the lower one 192 to 255.
 * Entry: the working memory, the model's points, the list of faces with its count. Exit: the first face; the faces' texture places are set.
 */
s32 *MapNightmareWindFaces(NightWork *work, u8 *points, s32 *list)
{
    s32 count;
    s32 rest;
    s32 n;
    s32 number;
    s32 j;
    s32 i;
    SVECTOR *point;
    s32 z;
    s32 y;
    s32 x;
    WhirlFace *face;

    work->start.vx = 0;
    work->start.vy = 0;
    work->start.vz = -0x1000;
    count = *list;
    j = 0;
    n = 0;
    face = (WhirlFace *)(list + 1);
    for (i = 0; i < count; i++, face++) {
        point = (SVECTOR *)(points + face->points[0]);
        x = point->vx;
        y = point->vy;
        z = point->vz;
        point = (SVECTOR *)(points + face->points[1]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        point = (SVECTOR *)(points + face->points[2]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
        point = (SVECTOR *)(points + face->points[3]);
        x += point->vx;
        y += point->vy;
        z += point->vz;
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
        if (y < UPPER_RING) {
            nightmare_upper_faces[j].angle = number;
            nightmare_upper_faces[j].face = i;
            nightmare_upper_faces[j].upper = 1;
            j++;
        } else {
            nightmare_lower_faces[n].angle = number;
            nightmare_lower_faces[n].face = i;
            nightmare_lower_faces[n].upper = 0;
            n++;
        }
    }
    number = count / 2;
    for (i = 0; i < number - 1; i++) {
        for (j = i + 1; j < number; j++) {
            if (nightmare_upper_faces[i].angle > nightmare_upper_faces[j].angle) {
                n = ORDER_WORD(nightmare_upper_faces[i]);
                ORDER_WORD(nightmare_upper_faces[i]) = ORDER_WORD(nightmare_upper_faces[j]);
                ORDER_WORD(nightmare_upper_faces[j]) = n;
            }
            if (nightmare_lower_faces[i].angle > nightmare_lower_faces[j].angle) {
                n = ORDER_WORD(nightmare_lower_faces[i]);
                ORDER_WORD(nightmare_lower_faces[i]) = ORDER_WORD(nightmare_lower_faces[j]);
                ORDER_WORD(nightmare_lower_faces[j]) = n;
            }
        }
    }
    j = 255;
    rest = 256 % number;
    face = (WhirlFace *)(list + 1);
    for (i = 0; i < number; i++) {
        x = nightmare_upper_faces[i].face;
        y = nightmare_lower_faces[i].face;
        if (i < number - rest) {
            n = j - 256 / number;
        } else {
            n = j - 256 / number - 1;
            if (n < 0) {
                n = 0;
            }
        }
        face[x].u0 = face[x].u2 = n;
        face[x].u1 = face[x].u3 = j;
        face[x].v0 = face[x].v1 = 192;
        face[x].v2 = face[x].v3 = 128;
        face[y].u0 = face[y].u2 = j;
        face[y].u1 = face[y].u3 = n;
        face[y].v0 = face[y].v1 = 192;
        face[y].v2 = face[y].v3 = 255;
        j = n;
    }
    return (s32 *)face;
}
