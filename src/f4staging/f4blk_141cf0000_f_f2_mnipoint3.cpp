// src/f4staging/f4blk_141cf0000_f_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141cff370
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cff370 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiQuaternion {
public:
    float w, x, y, z;
    void FromRotation(const NiMatrix3& rotation);

    void Normalize() {
        const float scale = 1.0f / sqrtf(w * w + x * x + y * y + z * z);
        w *= scale;
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiAVObject {
public:
    char base[0x30];
    NiTransform local;
};

class NiTimeController {
protected:
    char base[0x38];
    NiAVObject* target;
    char tail[8];
};

class BSLagBoneController : public NiTimeController {
protected:
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity, fRotVelocity, fMaxDistance;
    void SetTargetLocalData();
};

// src: PC_PDB_2019 0x141cff370
void BSLagBoneController::SetTargetLocalData() {
    if (target) {
        const NiPoint3& position = target->local.translate;
        // Q14: Construct the point from its components to load all three before storing.
        LocalPosition = NiPoint3(position.x, position.y, position.z);
        LocalRotation.FromRotation(target->local.rotate);
        LocalRotation.Normalize();
    }
}
}   // namespace f4m_141cff370
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
