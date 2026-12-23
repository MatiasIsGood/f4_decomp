// src/f4staging/f4blk_140840000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1408447b0
namespace f4m_1408447b0 {
extern uint64_t DAT_145c08fd8;

struct Point3_1408447b0
{
    float x;
    float y;
    float z;
};

struct TransformState_1408447b0
{
    char pad00[0xe8];
    float offsetX;
    float offsetY;
};

void FUN_1408447b0(TransformState_1408447b0* state, Point3_1408447b0* point)
{
    point->x = point->x + state->offsetX;
    point->y = state->offsetY + point->y;
    *(uint64_t*)&state->offsetX = DAT_145c08fd8;
}
}   // namespace f4m_1408447b0

// @f4 0x1408447f0
namespace f4m_1408447f0 {
// src: reasoned name. The fields this function touches.
struct Record_1408447f0 {
    char unk0[0x10];
    float value;  // 10
};

// src: reasoned name. Compares the two records by their float at +0x10 (1, -1 or 0).
int32_t FUN_1408447f0(const Record_1408447f0* first, const Record_1408447f0* second)
{
    float a = first->value;
    float b = second->value;
    int32_t result = 0;
    if (b > a) {
        result = -1;
    }
    if (a > b) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1408447f0

// @f4 0x140844820
namespace f4m_140844820 {
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142d08be0[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

uint64_t FUN_140844820(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint32_t*>(arg1) = 0x80000000u;
    FUN_141b10d00((arg1 + 0x68));
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142d08be0);
    localState1.value2 = arg1;
    FUN_141b10d50(arg1 + 0x68, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0x18) - 0x14), 0x18);
    const float value6 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1 + 0x70) = value6;
    const float value8 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x74) = value8;
    const float value10 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x78) = value10;
    const float value12 = DAT_145c08da0;
    *reinterpret_cast<float*>(arg1 + 0x80) = value12;
    const float value14 = DAT_145c08da4;
    *reinterpret_cast<float*>(arg1 + 0x84) = value14;
    const float value16 = DAT_145c08da8;
    *reinterpret_cast<float*>(arg1 + 0x88) = value16;
    return arg1;
}
}   // namespace f4m_140844820

// @f4 0x140844ec0
namespace f4m_140844ec0 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140844ec0(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_140844ec0

// @f4 0x140844ef0
namespace f4m_140844ef0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_140844ef0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_140844ef0

// @f4 0x140844f10
namespace f4m_140844f10 {
struct PlayerCamera;

class CameraNode_140844f10
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long references;
    char unknown0c[0x94];
    float x;                    // 0xa0
    float y;                    // 0xa4
    float z;                    // 0xa8
};

struct ZeroVector_140844f10
{
    char unknown[0xd0];
    __m128 value;               // 0xd0
};

struct Position_140844f10
{
    __m128 value;
};

extern PlayerCamera* DAT_1458ceb28;
extern ZeroVector_140844f10* DAT_145aa4388;

bool FUN_14082e7c0(PlayerCamera*, CameraNode_140844f10**) throw();

struct NodeRef_140844f10
{
    NodeRef_140844f10() throw() : node(0) {}
    ~NodeRef_140844f10() throw()
    {
        CameraNode_140844f10* n = node;
        if (n && _InterlockedDecrement(&n->references) == 0)
            n->DeleteThis();
    }
    CameraNode_140844f10* node;
};

void FUN_140844f10(Position_140844f10* out, void* unused1)
{
    NodeRef_140844f10 ref;
    FUN_14082e7c0(DAT_1458ceb28, &ref.node);
    CameraNode_140844f10* node = ref.node;
    if (node)
    {
        float* p = (float*)out;
        p[0] = node->x;
        p[1] = node->y;
        p[2] = node->z;
    }
    else
        out->value = DAT_145aa4388->value;
}
}   // namespace f4m_140844f10
