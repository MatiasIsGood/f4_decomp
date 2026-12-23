// src/f4staging/f4blk_141c30000_9_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141c39a90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c39a90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiQuaternion
{
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiQuatTransform
{
public:
    NiPoint3 GetTranslate() const { return m_kTranslate; }
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiBSplineData : public NiRefObject {};

class NiBSplineInterpolator
{
protected:
    unsigned char pad_0000[0x20];
    NiBSplineData* m_spData;
    unsigned char pad_0028[8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    void SetPoseValue(NiQuatTransform kPoseValue);

private:
    void SetPoseTranslate(NiPoint3 kTranslate)
    {
        m_kTransformValue.m_kTranslate = kTranslate;
        if (m_spData)
            m_kTransCPHandle = 0xffff;
    }

    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c39a90
void NiBSplineTransformInterpolator::SetPoseValue(NiQuatTransform kPoseValue)
{
    NiBSplineData** ppData = &m_spData;
    SetPoseTranslate(kPoseValue.GetTranslate());

    m_kTransformValue.m_kRotate = kPoseValue.m_kRotate;
    if (*ppData)
        m_kRotCPHandle = 0xffff;

    m_kTransformValue.m_fScale = kPoseValue.m_fScale;
    NiBSplineData* pkData = *ppData;
    if (pkData)
    {
        m_kScaleCPHandle = 0xffff;
        m_spData = 0;
        pkData->DecRefCount();
    }
}
}   // namespace f4m_141c39a90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
