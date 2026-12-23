// src/f4staging/f4blk_140fd0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140fd2d70
namespace f4m_140fd2d70 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-06f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }
    float GetZAngleFromVector() const;
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned int iFlags;
    float fGravity;
    float GetGravity() const { return (static_cast<unsigned char>(iFlags >> 17) & 1) ? 1.0f : fGravity; }
};

struct OBJ_REFR {
    NiPoint3 angle;
    float pad0c;
    NiPoint3 location;
    float pad1c;
    BGSProjectile* objectReference;
};

class TESObjectREFR {
public:
    void SetAngleOnReferenceZ(float afz);
    void SetAngleOnReferenceX(float afx);

    char pad[0xc0];
    OBJ_REFR data;
};

extern float DAT_145ad6f00;

class Projectile : public TESObjectREFR {
public:
    void AimAtPoint(const NiPoint3& arTargetLocation);
};

// src: PC_PDB_2019 0x140fd2d70
void Projectile::AimAtPoint(const NiPoint3& arTargetLocation) {
    NiPoint3 direction;
    direction = arTargetLocation - data.location;
    if (direction.Unitize() > 0.0f) {
        float fXAngle = data.angle.x;
        float fGravity = data.objectReference->GetGravity();
        if (fGravity == 0.0f)
            fXAngle = -atanf(direction.z / (1.0f - direction.z * direction.z));
        float fZAngle = fabsf(direction.z) == 1.0f ? 0.0f : direction.GetZAngleFromVector();
        if (fGravity == 0.0f || fabsf(fZAngle - data.angle.z) <= 2.5f)
            SetAngleOnReferenceZ(fZAngle);
        float fMaxAngle = DAT_145ad6f00 * 89.0f;
        float fAngle = fMaxAngle;
        if (fXAngle < -fMaxAngle)
            fAngle = -fMaxAngle;
        else if (fXAngle <= fMaxAngle)
            fAngle = fXAngle;
        SetAngleOnReferenceX(fAngle);
    }
}
}   // namespace f4m_140fd2d70
