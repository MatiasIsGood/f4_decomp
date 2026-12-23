// src/f4staging/f4blk_141c60000_2_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <intrin.h>

// @f4 0x141c625f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c625f0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c625f0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names and layouts of the stand-in types)

// src: PDB 1.10.155 (namespace, member)
namespace BSRandom
{
    float Float0To1();
}

// src: PDB 1.10.155 (the conversion to __m128, the constructor from __m128, the three-float constructor,
// operator* and operator+ with their bodies as the game's kept copies have them;
// the fourth lane is not used)
class __declspec(align(16)) NiPoint3A : public NiPoint3 // the packed operations on it assume 16-byte alignment
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(&x, arRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }

    float unknown00c;
};

// src: PDB 1.10.155 (member, operator* with its parameter pt)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        float fX = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z;
        float fY = m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z;
        float fZ = m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z;
        return NiPoint3A(fX, fY, fZ);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator* with its parameter arPoint)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return m_Rotate * arPoint * m_fScale + m_Translate;
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (base at its size; the range the code does not touch is a gap)
class NiPSysVolumeEmitter
{
public:
    virtual ~NiPSysVolumeEmitter();

    uint8_t unknown008[0x70];
};

extern const float DAT_14384bd08;  // NI_TWO_PI (src: PDB 1.10.155)

// src: PDB 1.10.155 (the two tables at their offsets from the image base)
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    float s_fSinTableA[512];
    float s_fCosTableA[512];
};

extern ImageLayout DAT_140000000;

// src: PDB 1.10.155 (parameters afRadians, arSin and arCos)
inline void NiSinCosQ(float afRadians, float& arSin, float& arCos)
{
    int32_t iIndex = (int32_t)(512.0f / DAT_14384bd08 * afRadians) & 0x1ff;
    arSin = DAT_140000000.s_fSinTableA[iIndex];
    arCos = DAT_140000000.s_fCosTableA[iIndex];
}

// src: PDB 1.10.155 (base, members, the virtual function)
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter
{
protected:
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity);

public:
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};

void NiPSysCylinderEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform& kEmitterToPSys, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    float fRadius = BSRandom::Float0To1() * m_fEmitterRadius;
    float fRandAngle = BSRandom::Float0To1();
    float fSin;
    float fCos;
    NiSinCosQ(DAT_14384bd08 * fRandAngle, fSin, fCos);
    kPosition.x = fRadius * fCos;
    kPosition.y = fRadius * fSin;
    kPosition.z = (BSRandom::Float0To1() - 0.5f) * m_fEmitterHeight;

    kPosition = kEmitterToPSys * kPosition;
    kVelocity = kEmitterToPSys.m_Rotate * kVelocity;
}
}   // namespace f4m_141c625f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
