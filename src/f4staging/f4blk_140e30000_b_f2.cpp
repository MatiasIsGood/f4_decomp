// src/f4staging/f4blk_140e30000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e3bf70
namespace f4m_140e3bf70 {
struct Node
{
    uint8_t unknown000[0x378];
    float unknown378;
    uint8_t unknown37c[4];
    float unknown380;
};

struct Container
{
    uint8_t unknown000[0x10];
    Node* node;
};

void FUN_140e3bf70(Container* object, float value)
{
    Node* node = object->node;
    if (node != NULL)
    {
        float first = node->unknown378;
        float second = node->unknown380;
        if (first <= value)
            first = value;
        object->node->unknown378 = first;
        if (second <= value)
            second = value;
        object->node->unknown380 = second;
    }
}
}   // namespace f4m_140e3bf70
