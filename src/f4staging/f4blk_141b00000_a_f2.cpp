// src/f4staging/f4blk_141b00000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b0a7d0
namespace f4m_141b0a7d0 {
// src: PC_PDB_2019 0x141b0a7d0
//
// Grows the buffer so that one more write of aRequiredSize bytes fits: either by
// the configured growth factor or by the shortfall, whichever is larger.

class BSByteBuffer
{
private:
    void HandleExpansion(unsigned __int64 aRequiredSize);
    void ExpandBy(unsigned __int64 aSize);

public:
    unsigned char m_unknown00[0x10];
    float m_fGrowFactor;           // 0x10
    unsigned char m_unknown14[0xc];
    unsigned __int64 m_uiCapacity; // 0x20
    unsigned __int64 m_uiSize;     // 0x28
};

inline float Ceil(float fValue)
{
    float fResult = (float)(int)fValue;
    const float fDifference = fResult - fValue;
    if (fDifference < 0.0f)
        fResult += 1.0f;
    return fResult;
}

void BSByteBuffer::HandleExpansion(unsigned __int64 aRequiredSize)
{
    const unsigned __int64 uiCapacity = m_uiCapacity;
    const unsigned __int64 uiSize = m_uiSize;

    if (aRequiredSize <= uiCapacity - uiSize)
        return;

    const unsigned __int64 uiNeeded = aRequiredSize - (uiCapacity - uiSize);
    const float fCapacity = (float)uiCapacity;
    const unsigned __int64 uiGrowth = (unsigned __int64)Ceil(m_fGrowFactor * fCapacity - fCapacity);

    ExpandBy(uiNeeded > uiGrowth ? uiNeeded : uiGrowth);
}
}   // namespace f4m_141b0a7d0
