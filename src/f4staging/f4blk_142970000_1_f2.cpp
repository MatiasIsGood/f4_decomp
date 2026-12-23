// src/f4staging/f4blk_142970000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142971ef0
namespace f4m_142971ef0 {
void* NiMalloc(size_t stSizeInBytes);

class NiCompUtility
{
public:
    class NiCompArray
    {
    public:
        short* m_asArray;
        float m_fOffset;
        float m_fHalfRange;
        unsigned int m_uiNumValues;
    };

    static NiCompArray CompressFloatArray(const float* pfSrcArray, unsigned int uiSrcCount);

protected:
    static void GetMinMax(const float* pfSrcArray, unsigned int uiSrcCount, float& fMin, float& fMax);
};

// src: PC_PDB_2019 0x142971ef0
NiCompUtility::NiCompArray NiCompUtility::CompressFloatArray(const float* pfSrcArray, unsigned int uiSrcCount)
{
    float fMin, fMax;
    GetMinMax(pfSrcArray, uiSrcCount, fMin, fMax);

    float fOffset = (fMin + fMax) * 0.5f;
    float fHalfRange = (fMax - fMin) * 0.5f;

    NiCompArray kArray;
    kArray.m_asArray = (short*)NiMalloc(uiSrcCount * sizeof(short));
    kArray.m_fOffset = fOffset;
    kArray.m_fHalfRange = fHalfRange;
    kArray.m_uiNumValues = uiSrcCount;

    for (unsigned int i = 0; i < uiSrcCount; i++)
    {
        float fValue = (pfSrcArray[i] - fOffset) * (1.0f / fHalfRange) * 32767.0f;
        if (fValue < -32767.0f)
            fValue = -32767.0f;
        else if (fValue > 32767.0f)
            fValue = 32767.0f;
        kArray.m_asArray[i] = (short)fValue;
    }

    return kArray;
}
}   // namespace f4m_142971ef0
