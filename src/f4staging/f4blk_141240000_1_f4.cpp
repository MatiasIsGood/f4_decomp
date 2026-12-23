// src/f4staging/f4blk_141240000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141241030
namespace f4m_141241030 {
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

class Actor;
class TESObjectWEAP;

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    void* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class CombatAIFormulas {
public:
    static float CalcTimeUntilReload(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

class EquippedItem {
public:
    BGSObjectInstance kItem;
    uint8_t auiData10[0x8];
    BGSEquipIndex kEquipIndex;  // +0x18
    void* pData;  // +0x20
};

struct Unknown141241030Outer {
    Actor** ppActor;
    float* pfMinTime;
};

struct Unknown141241030Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        const Unknown141241030Outer& rOuter = *pOuter;
        float fTime = CombatAIFormulas::CalcTimeUntilReload(*rOuter.ppActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem.kItem), arItem.kEquipIndex);
        float& rfMin = *rOuter.pfMinTime;
        rfMin = !(rfMin >= fTime) ? rfMin : fTime;
        return BSContainer::kContinue;
    }

    const Unknown141241030Outer* pOuter;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x141241030
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown141241030Lambda>(unsigned char aeFormType, const Unknown141241030Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.kItem.pObject->ucFormType == aeFormType) {
                if (arFunctor(rItem) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141241030
