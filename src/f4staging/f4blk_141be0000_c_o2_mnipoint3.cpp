// src/f4staging/f4blk_141be0000_c_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141becd00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141becd00 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

static inline NiPoint3 operator*(const NiPoint3& kPt, const NiMatrix3& kMat) {
    return NiPoint3(
        kMat.m_pEntry[0][0] * kPt.x + kMat.m_pEntry[1][0] * kPt.y + kMat.m_pEntry[2][0] * kPt.z,
        kMat.m_pEntry[0][1] * kPt.x + kMat.m_pEntry[1][1] * kPt.y + kMat.m_pEntry[2][1] * kPt.z,
        kMat.m_pEntry[0][2] * kPt.x + kMat.m_pEntry[1][2] * kPt.y + kMat.m_pEntry[2][2] * kPt.z);
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiCapsule {
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
    float m_fRadius;
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    // src: PC_PDB_2019 0x141becd00
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);

protected:
    void CalculateCapsule();

public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PC_PDB_2019 0x141becd00
void NiCapsuleBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld) {
    const NiCapsuleBV* pkModel = static_cast<const NiCapsuleBV*>(&kModelABV);

    const NiPoint3& kModelAxis = pkModel->m_kAxis;

    NiPoint3 kCenter = pkModel->m_kCenter * kWorld.m_Rotate;
    m_kCenter.x = kCenter.x;
    m_kCenter.y = kCenter.y;
    m_kCenter.z = kCenter.z;
    float fScale = kWorld.m_fScale;
    kCenter.x *= fScale;
    kCenter.y *= fScale;
    kCenter.z *= fScale;
    m_kCenter.x = kCenter.x;
    m_kCenter.y = kCenter.y;
    m_kCenter.z = kCenter.z;
    m_kCenter.x = kCenter.x + kWorld.m_Translate.x;
    m_kCenter.y = kCenter.y + kWorld.m_Translate.y;
    m_kCenter.z = kCenter.z + kWorld.m_Translate.z;

    m_kAxis = kModelAxis * kWorld.m_Rotate;

    m_fExtent = pkModel->m_fExtent * kWorld.m_fScale;
    m_kCapsule.m_fRadius = pkModel->m_kCapsule.m_fRadius * kWorld.m_fScale;

    CalculateCapsule();
}
}   // namespace f4m_141becd00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
