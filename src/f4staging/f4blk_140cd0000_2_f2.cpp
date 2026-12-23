// src/f4staging/f4blk_140cd0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140cd2210
namespace f4m_140cd2210 {
extern float DAT_142c48d68;

struct Object
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

float FUN_140cd2210(Object* object)
{
    float value = object->unknown048;
    if (value == 0.0f)
        return DAT_142c48d68;
    return fabsf(object->unknown04c - value);
}
}   // namespace f4m_140cd2210

// @f4 0x140cd26d0
namespace f4m_140cd26d0 {
namespace {

class RangeInfo {
public:
    bool LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                         unsigned int auiTransParent, unsigned int auiRecParent) const;

    NiPoint3 m_kTransLoc;         // +0x00
    NiPoint3 m_kRecLoc;           // +0x0C
    unsigned char pad_18[0x8];    // +0x18
    unsigned int m_uiTransParent; // +0x20
    unsigned int m_uiRecParent;   // +0x24
};

// src: PC_PDB_2019 0x140cd26d0
bool RangeInfo::LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                                unsigned int auiTransParent, unsigned int auiRecParent) const
{
    if (auiTransParent != m_uiTransParent)
        return true;
    if (auiRecParent != m_uiRecParent)
        return true;
    if (arTransLoc.x != m_kTransLoc.x || arTransLoc.y != m_kTransLoc.y || arTransLoc.z != m_kTransLoc.z)
        return true;
    if (arRecLoc.x != m_kRecLoc.x || arRecLoc.y != m_kRecLoc.y || arRecLoc.z != m_kRecLoc.z)
        return true;
    return false;
}

}  // namespace
}   // namespace f4m_140cd26d0
