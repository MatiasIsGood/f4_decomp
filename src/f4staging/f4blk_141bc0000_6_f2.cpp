// src/f4staging/f4blk_141bc0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bc67a0
namespace f4m_141bc67a0 {
// src: PC_PDB_2019 0x141bc67a0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    float SqrLength() const { return x * x + y * y + z * z; }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
    }

    float x;
    float y;
    float z;
};

// NiBound::ms_fTolerance (src: PDB 1.10.155), a static member the shared map does not name
extern float DAT_143848e40;

// src: PDB 1.10.155 (members, Merge and its parameter)
class NiBound
{
public:
    void Merge(const NiBound* pBound);

private:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// Grows this sphere to the smallest one holding both itself and pBound: pBound's sphere when it already holds this
// one, this sphere unchanged when it holds pBound's, otherwise the sphere spanning both along the line between the
// centres.
void NiBound::Merge(const NiBound* pBound)
{
    NiPoint3 offset = m_kCenter - pBound->m_kCenter;
    float distanceSquared = offset.SqrLength();
    float growth = pBound->m_fRadius - m_fRadius;
    float growthSquared = growth * growth;

    if (growth >= 0.0f)
    {
        if (growthSquared >= distanceSquared)
        {
            m_kCenter = pBound->m_kCenter;
            m_fRadius = pBound->m_fRadius;
        }
        else
        {
            float distance = sqrtf(distanceSquared);
            if (distance > DAT_143848e40)
            {
                float shift = (distance - growth) / (2.0f * distance);
                m_kCenter = pBound->m_kCenter + shift * offset;
            }
            m_fRadius = 0.5f * (pBound->m_fRadius + distance + m_fRadius);
        }
    }
    else if (growthSquared < distanceSquared)
    {
        float distance = sqrtf(distanceSquared);
        if (distance > DAT_143848e40)
        {
            float shift = (distance - growth) / (2.0f * distance);
            m_kCenter = pBound->m_kCenter + shift * offset;
        }
        m_fRadius = 0.5f * (pBound->m_fRadius + distance + m_fRadius);
    }}
}   // namespace f4m_141bc67a0

// @f4 0x141bc68c0
namespace f4m_141bc68c0 {
// src: reasoned name unknown; kept as the placeholder.

// A rotation quaternion: w, then the vector part.
class Type_141ba8a70 {
public:
    Type_141ba8a70(float afW, float afX, float afY, float afZ);

    static Type_141ba8a70 FUN_141bc68c0(const Type_141ba8a70& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// Sine and cosine of an angle.
inline void SinCos141bc68c0(float fAngle, float& fSin, float& fCos)
{
    fSin = sinf(fAngle);
    fCos = cosf(fAngle);
}

// The exponential of a pure quaternion: (cos |v|, sin |v| * v / |v|).
Type_141ba8a70 Type_141ba8a70::FUN_141bc68c0(const Type_141ba8a70& q)
{
    float fAngle = sqrtf(q.m_fX * q.m_fX + q.m_fY * q.m_fY + q.m_fZ * q.m_fZ);
    float fSin, fCos;
    SinCos141bc68c0(fAngle, fSin, fCos);
    float fCoeff;
    if (fabsf(fSin) < 0.001f)
        fCoeff = 1.0f;
    else
        fCoeff = fSin / fAngle;
    return Type_141ba8a70(fCos, fCoeff * q.m_fX, fCoeff * q.m_fY, fCoeff * q.m_fZ);
}
}   // namespace f4m_141bc68c0
