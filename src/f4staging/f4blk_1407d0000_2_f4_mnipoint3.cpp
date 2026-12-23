// src/f4staging/f4blk_1407d0000_2_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1407d2b00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407d2b00 {
#define NIPOINT3_SPECIAL_MEMBERS
extern const float DAT_142c4b1a0;

class NiObject : public NiRefObject {};
class BSMultiBoundShape : public NiObject
{
public:
    BSMultiBoundShape();
    enum BSMBCullResult : int;
    BSMBCullResult kCullResult;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 16, true); }
    BSMultiBoundAABB(const NiPoint3& center, const NiPoint3& halfExtents)
        : Center(center), HalfExtents(halfExtents) {}
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

namespace
{
struct SubBound
{
    float fMinX; // reasoned: center = (min + max) * k, half extent = (max - min) * k
    float fMinY; // reasoned
    float fMaxX; // reasoned
    float fMaxY; // reasoned
    BSMultiBoundAABB* CreateMultiBound(float afWaterHeight) const;
};
}

// src: PC_PDB_2019 0x1407d2b00
BSMultiBoundAABB* SubBound::CreateMultiBound(float afWaterHeight) const
{
    return new BSMultiBoundAABB(
        NiPoint3((fMinX + fMaxX) * DAT_142c4b1a0, (fMinY + fMaxY) * DAT_142c4b1a0, afWaterHeight),
        NiPoint3((fMaxX - fMinX) * DAT_142c4b1a0, (fMaxY - fMinY) * DAT_142c4b1a0, 0.0f));
}
}   // namespace f4m_1407d2b00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
