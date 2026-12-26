/* The tree of the places where the coaster's models stand. */
#include "ff7.h"
#include "coaster.h"

#define NODES 200
#define LEVELS 10

/*
 * @routine jet 800A8010 SetUpCoasterInstances
 * WHAT IT DOES: Empties the tree of nodes.
 * HOW: The root is set up. The free nodes are a chain of numbers. For each level of the tree there is a list between
 *      two nodes of its own, one at each end.
 * Entry: nothing. Exit: nothing.
 */
void SetUpCoasterInstances(void)
{
    s32 i;

    ResetCoasterInstance(&coaster_root_node, 0);
    coaster_root_node.level = 0;
    coaster_first_free_node = 0;
    for (i = 0; i < NODES; i++) {
        coaster_free_nodes[i] = i + 1;
    }
    for (i = 0; i < LEVELS; i++) {
        coaster_list_tails[i].next = 0;
        coaster_list_tails[i].before = coaster_list_heads + i;
        coaster_list_heads[i].next = coaster_list_tails + i;
        coaster_list_heads[i].before = 0;
    }
}

/*
 * @routine jet 800A80F8 CreateCoasterInstance
 * WHAT IT DOES: Makes a node for a model.
 * HOW: Takes a free one, hangs it below its parent and works its matrix out from the turn and the place.
 * Entry: the number of the model, three values not used, the parent, the place and the turn. Exit: the node.
 */
Node *CreateCoasterInstance(s16 model, s32 unused1, s32 unused2, s32 unused3, Node *parent, s32 x, s32 y, s32 z,
                    s16 turnX, s16 turnY, s16 turnZ)
{
    SVECTOR turn;
    Node *node;
    s16 id;

    id = TakeCoasterInstanceNumber();
    node = coaster_nodes + id;
    LinkCoasterInstance(node, parent);
    node->model = coaster_model_by_number[model];
    node->modelNumber = model;
    node->id = id;
    turn.vx = turnX;
    turn.vy = turnY;
    turn.vz = turnZ;
    RotMatrix(&turn, &node->matrix);
    node->matrix.t[0] = x;
    node->matrix.t[1] = y;
    node->matrix.t[2] = z;
    return node;
}

/*
 * @routine jet 800A8238 TakeCoasterInstanceNumber
 * WHAT IT DOES: Takes the next free node.
 * HOW: It is the first of the chain, and the one behind it becomes the first.
 * Entry: nothing. Exit: its number.
 */
s16 TakeCoasterInstanceNumber(void)
{
    s16 id;

    id = coaster_first_free_node;
    coaster_first_free_node = coaster_free_nodes[id];
    return id;
}

/*
 * @routine jet 800A8264 ReturnCoasterInstanceNumber
 * WHAT IT DOES: Gives a node back.
 * HOW: It becomes the first of the chain of free ones.
 * Entry: its number. Exit: nothing.
 */
void ReturnCoasterInstanceNumber(s16 id)
{
    coaster_free_nodes[id] = coaster_first_free_node;
    coaster_first_free_node = id;
}

/*
 * @routine jet 800A8290 LinkCoasterInstance
 * WHAT IT DOES: Hangs a node below another one.
 * HOW: Its level is one deeper than the parent's. It goes to the beginning of that level's list.
 * Entry: the node and its parent. Exit: nothing.
 */
void LinkCoasterInstance(Node *node, Node *parent)
{
    s16 level;

    node->parent = parent;
    level = parent->level + 1;
    node->level = level;
    node->next = coaster_list_heads[level].next;
    node->before = node->next->before;
    coaster_list_heads[level].next->before = node;
    coaster_list_heads[level].next = node;
}
