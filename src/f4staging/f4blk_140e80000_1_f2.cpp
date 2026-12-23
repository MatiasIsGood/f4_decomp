// src/f4staging/f4blk_140e80000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140e817d0
namespace f4m_140e817d0 {
extern void* DAT_1458d0ac0;
extern float DAT_143795110;

struct Timing
{
    uint8_t unk00[8];
    void* link;
    uint8_t unk10[0x10];
    float value;
};

struct Parent
{
    uint8_t unk00[0x60];
    Timing timing;
};

struct Child;

struct Node
{
    uint8_t unk00[8];
    Parent* parent;
    uint8_t unk10[8];
    Timing timing;
};

float FUN_140d1dc90(void* clock);
float FUN_140d1dae0(void* clock);
void FUN_140e2a800(Node* node, void* arg, int flag);
void FUN_140717d00(Child* child, bool flag);

static bool HasMoved(float now, float start)
{
    return fabsf(now - start) >= DAT_143795110;
}

void FUN_140e817d0(Node* node, void* arg)
{
    bool refresh = true;
    if (FUN_140d1dc90(DAT_1458d0ac0) > 0.0f)
    {
        Parent* parent = node->parent;
        float start;
        if (parent)
        {
            Timing* timing = parent->timing.link ? &parent->timing : &node->timing;
            start = timing->value;
        }
        else
            start = node->timing.value;
        float now = FUN_140d1dae0(DAT_1458d0ac0);
        refresh = fabsf(now - start) >= DAT_143795110;
    }
    if (refresh)
    {
        FUN_140e2a800(node, arg, 1);
        if (node->timing.link)
            FUN_140717d00((Child*)node->timing.link, true);
    }
}
}   // namespace f4m_140e817d0
