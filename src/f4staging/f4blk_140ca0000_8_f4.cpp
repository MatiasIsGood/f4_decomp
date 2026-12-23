// src/f4staging/f4blk_140ca0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140ca8b70
namespace f4m_140ca8b70 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
    uint8_t auiData1B[0x284 - 0x1B];
    float fData284;      // +0x284
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x20];
};

struct Unknown140ca8b70Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        **ppTotal += arItem.pObject->fData284;
        return BSContainer::kContinue;
    }

    float** ppTotal;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140ca8b70
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140ca8b70Lambda>(unsigned char aeFormType, const Unknown140ca8b70Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                if (arFunctor(rItem) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140ca8b70
