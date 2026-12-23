// src/f4staging/f4blk_140e60000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140e681e0
namespace f4m_140e681e0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    const char* pData;    // 00
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return this->size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 (AnimationSpeedInformationTypes::AnimationStateAdjustment)
    struct AnimationStateAdjustment
    {
        union Variable
        {
            float fValue;
            int iValue;
        };

        bool operator==(const AnimationStateAdjustment& arRHS) const
        {
            return AdjustmentName == arRHS.AdjustmentName && bIsVariable == arRHS.bIsVariable && bUseFloat == arRHS.bUseFloat
                && (bUseFloat ? AdjustmentVariable.fValue == arRHS.AdjustmentVariable.fValue : AdjustmentVariable.iValue == arRHS.AdjustmentVariable.iValue);
        }

        BSFixedString AdjustmentName;   // 00
        Variable AdjustmentVariable;    // 08
        bool bUseFloat;                 // 0c
        bool bIsVariable;               // 0d
    };
}

// src: PC_PDB_2019 0x140e681e0
template <class T, class Allocator, class V>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const V& arValue)
{
    int iIndex = -1;
    for (uint32_t i = 0; i < arArray.GetSize() && iIndex == -1; ++i)
    {
        if (arArray[i] == arValue)
            iIndex = i;
    }
    return iIndex != -1;
}

template bool IsInArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator, AnimationSpeedInformationTypes::AnimationStateAdjustment>(
    const BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>& arArray,
    const AnimationSpeedInformationTypes::AnimationStateAdjustment& arValue);
}   // namespace f4m_140e681e0
