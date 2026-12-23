// src/f4staging/f4blk_1412b0000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1412b56f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412b56f0 {
#define BSTARRAY_SPECIAL_MEMBERS

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        T* pItem = GetData() + auiIndex;
        new (pItem) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::InsertUninitialized(functor, this->data, this->capacity, auiIndex, sizeof(T));
    }
};

// Inserts the item at its place in an array kept in ascending order; returns the index.
template <class T, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    if (arArray.size == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == (uint32_t)-1)
        {
            uint32_t uiMid = iLow + ((iHigh - iLow) >> 1);
            const T& rEntry = arArray.GetData()[uiMid];
            if (arItem <= rEntry)
            {
                if (rEntry > arItem)
                    iHigh = uiMid - 1;
                else
                    uiIndex = uiMid;
            }
            else
            {
                iLow = uiMid + 1;
            }
        }
        if (uiIndex == (uint32_t)-1)
            uiIndex = iLow;
    }
    if (uiIndex != (uint32_t)-1)
        arArray.Insert(uiIndex, arItem);
    return uiIndex;
}

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

class TutorialMenu
{
public:
    static void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// The tutorial pages already shown, kept sorted (a static array; its real name is unknown).
extern BSTArray<int, BSTArrayHeapAllocator> DAT_145adc4f8;

// src: PC_PDB_2019 0x1412b56f0
void TutorialMenu::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uiNumTutorialsShown = 0;
    uint32_t uipage = 0;
    apLoadGameBuffer->LoadDataEndian(&uiNumTutorialsShown, 4, 4);
    for (uint32_t i = 0; i < uiNumTutorialsShown; ++i)
    {
        apLoadGameBuffer->LoadDataEndian(&uipage, 4, 4);
        SortedInsert(DAT_145adc4f8, (int)uipage);
    }
}
}   // namespace f4m_1412b56f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
