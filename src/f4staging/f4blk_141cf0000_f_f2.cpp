// src/f4staging/f4blk_141cf0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cff680
namespace f4m_141cff680 {
// src: modding community (Gamebryo NiRTTI)
struct ScaleExtraDataRTTI {
    const char* name;
    const ScaleExtraDataRTTI* base;
};

extern ScaleExtraDataRTTI DAT_14609bf38;  // BSNonUniformScaleExtraData::ms_RTTI

// src: modding community (Gamebryo NiPoint3 with its inline equality)
struct ScalePoint3 {
    float x;
    float y;
    float z;

    bool operator==(const ScalePoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

// src: RTTI (.?AVBSNonUniformScaleExtraData@@, a NiExtraData); fields from this function. GetRTTI is vtable slot 2.
class NonUniformScaleExtraDataView {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ScaleExtraDataRTTI* GetRTTI();  // slot 2

    void* unk08;
    void* unk10;
    ScalePoint3 scale;  // 18
};

bool FUN_141b964e0(NonUniformScaleExtraDataView* data, NonUniformScaleExtraDataView* other);  // NiExtraData::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSNonUniformScaleExtraData) and RTTI. Equal when
// the base part is, the other object is exactly this class, and the scales match.
bool IsEqual(NonUniformScaleExtraDataView* data, NonUniformScaleExtraDataView* other)
{
    bool equal = FUN_141b964e0(data, other);
    NonUniformScaleExtraDataView* scaleData = 0;
    if (other && other->GetRTTI() == &DAT_14609bf38) {
        scaleData = other;
    }
    return equal && scaleData && scaleData->scale == data->scale;
}
}   // namespace f4m_141cff680
