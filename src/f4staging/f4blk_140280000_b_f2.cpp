// src/f4staging/f4blk_140280000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14028b890
namespace f4m_14028b890 {
extern float DAT_142c48d68;

float FUN_140297b10(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Container
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float FUN_14028b890(Container* container)
{
    float result = DAT_142c48d68;
    Node* node = container->unknown028;
    while (node && node->unknown000) {
        float value = FUN_140297b10(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace f4m_14028b890

// @f4 0x14028b950
namespace f4m_14028b950 {
extern float DAT_142c48d68;

float FUN_140297b90(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Container
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float FUN_14028b950(Container* container)
{
    float result = DAT_142c48d68;
    Node* node = container->unknown028;
    while (node && node->unknown000) {
        float value = FUN_140297b90(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace f4m_14028b950
