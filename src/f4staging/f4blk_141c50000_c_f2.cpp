// src/f4staging/f4blk_141c50000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c5c940
namespace f4m_141c5c940 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysInheritVelocityModifier@@); compared fields from this function
class BSPSysInheritVelocityModifier {
public:
    virtual ~BSPSysInheritVelocityModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiPoint3 value38;   // 38
    NiPoint3 value44;   // 44
    float value50;      // 50
    float value54;      // 54
    float value58;      // 58
    float value5C;      // 5C
};

bool FUN_141c64ff0(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysInheritVelocityModifier) and RTTI. Equal
// when the modifier base is equal and the two vectors and four factors match.
bool IsEqual(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* other)
{
    bool equal = FUN_141c64ff0(modifier, other);
    if (equal) {
        equal &= SamePoint(modifier->value38, other->value38);
        equal &= SamePoint(modifier->value44, other->value44);
        equal &= modifier->value50 == other->value50;
        equal &= modifier->value54 == other->value54;
        equal &= modifier->value58 == other->value58;
        equal &= modifier->value5C == other->value5C;
    }
    return equal;
}
}   // namespace f4m_141c5c940
