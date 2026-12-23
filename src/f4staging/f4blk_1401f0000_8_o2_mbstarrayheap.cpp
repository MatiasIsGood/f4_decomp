// src/f4staging/f4blk_1401f0000_8_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401f8cd0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1401f8cd0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    explicit BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    bool operator==(const BSTArrayConstIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    const T* pCurrent;
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(QBuffer())[auiIndex]; }
};

namespace Workshop
{
    class BGSKeyword;
    class BGSConstructibleObject;
    class TESForm;

    class WorkshopMenuNode
    {
    public:
        BGSKeyword* pFilterKeyword;
        WorkshopMenuNode* pParent;
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
        BGSConstructibleObject* pRecipe;
        BGSConstructibleObject* pSourceFormListRecipe;
        TESForm* pForm;
        unsigned int uiUniqueID;
        unsigned short uiRow;
        unsigned short uiColumn;
        bool bSelected;
    };

    extern WorkshopMenuNode DAT_1458e0850;

    // src: PC_PDB_2019 0x1401f8cd0
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiColumn)
    {
        auiColumn = 0;
        WorkshopMenuNode* pNode = 0;
        for (WorkshopMenuNode* pChild : DAT_1458e0850.ChildA)
        {
            if (pChild->bSelected)
            {
                pNode = pChild;
                break;
            }
            ++auiColumn;
        }
        if (!pNode)
        {
            DAT_1458e0850.ChildA[0]->bSelected = true;
            auiColumn = 0;
            pNode = DAT_1458e0850.ChildA[0];
        }
        unsigned int uiRow = 0;
        while (uiRow < auiRow)
        {
            auiColumn = 0;
            if (!pNode || pNode->ChildA.size <= 0)
                break;
            WorkshopMenuNode* pSelectedChild = 0;
            for (WorkshopMenuNode* pChild : pNode->ChildA)
            {
                if (pChild->bSelected)
                {
                    pSelectedChild = pChild;
                    break;
                }
                ++auiColumn;
            }
            if (pSelectedChild)
            {
                ++uiRow;
                pNode = pSelectedChild;
            }
            else
            {
                pNode->ChildA[0]->bSelected = true;
                auiColumn = 0;
                pNode = pNode->ChildA[0];
            }
        }
        return uiRow == auiRow ? pNode : 0;
    }
}
}   // namespace f4m_1401f8cd0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
