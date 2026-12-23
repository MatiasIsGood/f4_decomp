// src/f4staging/f4blk_140660000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140662120
namespace f4m_140662120 {
struct RefObject_140662120
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Handle_140662120;
void FUN_1402f7bf0(Handle_140662120* self, const Handle_140662120* source) throw();
void FUN_1402f7b50(Handle_140662120* self, void* key, int flags) throw();

struct Handle_140662120
{
    Handle_140662120() throw() {}
    Handle_140662120(const Handle_140662120& other) throw() { FUN_1402f7bf0(this, &other); }
    Handle_140662120(void* key, int flags) throw() { FUN_1402f7b50(this, key, flags); }
    ~Handle_140662120() throw()
    {
        RefObject_140662120* p = second;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Delete(1);
    }

    void* first;                    // 0x00
    RefObject_140662120* second;    // 0x08
};

struct Source_140662120;
void FUN_140dffd80(Source_140662120* source, Handle_140662120* out) throw();
extern void* DAT_1459d6f70;

Handle_140662120 FUN_140662120(Source_140662120* source)
{
    Handle_140662120 local;
    FUN_140dffd80(source, &local);
    return local.first ? Handle_140662120(local) : Handle_140662120(DAT_1459d6f70, 0);
}
}   // namespace f4m_140662120

// @f4 0x140662eb0
namespace f4m_140662eb0 {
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
};

class Unknown140662eb0Data {
public:
    uint8_t auiData00[0x3C];
    float fData3C;  // +0x3C
};

class EquippedWeaponData {
public:
    uint8_t auiData00[0x20];
    Unknown140662eb0Data* pData20;  // +0x20
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140662eb0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        Unknown140662eb0Data* pData = arItem.pData->pData20;
        if (pData) {
            float& rfValue = ***pppfValue;
            rfValue = !(rfValue >= pData->fData3C) ? rfValue : pData->fData3C;
        }
        return BSContainer::kContinue;
    }

    float*** pppfValue;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140662eb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140662eb0Lambda>(unsigned char aeFormType, const Unknown140662eb0Lambda& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                eResult = arFunctor(rItem);
                if (eResult != BSContainer::kContinue)
                    break;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140662eb0
