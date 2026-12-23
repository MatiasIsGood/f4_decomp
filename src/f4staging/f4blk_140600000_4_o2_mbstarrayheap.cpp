// src/f4staging/f4blk_140600000_4_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x1406043a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1406043a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BGSCharacterMorph
{
struct Group;
}

template <class T, class A>
unsigned int FindArrayItem(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && uiIndex == (unsigned int)-1; ++i)
    {
        if (((const T*)arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class A>
void RemoveArrayItem(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    if (arArray.size == 1)
    {
        if (arArray.QBuffer())
            arArray.size = 0;
    }
    else
    {
        arArray.MoveItems(arArray.QBuffer(), auiIndex, auiIndex + 1, arArray.size - auiIndex - 1, sizeof(T));
        --arArray.size;
    }
}

class TESRace
{
public:
    // Face data for one sex.
    struct FaceRelatedData
    {
        char m_pad0[0x38];
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroups;  // 0x38
    };

    void RemoveMorphGroup(BGSCharacterMorph::Group& arGroup);

    char m_pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

// src: PC_PDB_2019 0x1406043a0
void TESRace::RemoveMorphGroup(BGSCharacterMorph::Group& arGroup)
{
    bool bRemoved = false;
    for (unsigned int i = 0; !bRemoved && i < 2; ++i)
    {
        FaceRelatedData* pData = pFaceRelatedData[i];
        if (pData && pData->pMorphGroups)
        {
            BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroups = pData->pMorphGroups;
            BGSCharacterMorph::Group* pGroup = &arGroup;
            unsigned int uiIndex = FindArrayItem(*pMorphGroups, pGroup);
            if (uiIndex < (unsigned int)-1)
            {
                bRemoved = true;
                RemoveArrayItem(*pData->pMorphGroups, uiIndex);
            }
        }
    }
}
}   // namespace f4m_1406043a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
