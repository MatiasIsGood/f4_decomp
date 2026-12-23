// src/f4staging/f4blk_140e10000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e1c390
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e1c390 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSEquipSlot;
class SpellItem : public TESForm {
public:
    enum { FormType = 0x19 };
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};
template<class T> class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() {
        T* instance = ptr;
        if (instance && _InterlockedExchangeAdd(&instance->uiRefCount, -1) - 1 == 0)
            delete instance;
    }
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class EquippedItemData : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        T* object = m_pObject;
        if (object) object->DecRefCount();
    }
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    NiPointer<EquippedItemData> spData;
};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BSTArrayIteratorBase { public: ~BSTArrayIteratorBase() {} };
template<class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    T* current;
    BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        T* first = static_cast<T*>(data);
        if (!size) first = 0;
        return first;
    }
    BSTArrayIterator<T> end() { return size ? static_cast<T*>(data) + size : 0; }
    template<class Functor> BSContainer::ForEachResult ForEach(const Functor& functor) {
        if (size) {
            for (auto it = begin(), last = end(); it != last; ++it) {
                BSContainer::ForEachResult result = functor(*it);
                if (result != BSContainer::Continue) return result;
            }
        }
        return BSContainer::Continue;
    }
    void DestructItems(unsigned startIndex, unsigned count) {
        T* item = static_cast<T*>(data) + startIndex;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};
class AIProcess {
public:
    void GetItemsInSlot(const BGSEquipSlot*, BSScrapArray<EquippedItem>&) const;
};
class TESObjectREFR : public TESForm {
public:
    bool CanUnequipObject(const BGSObjectInstance&, const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {
public:
    char referenceAndActorData[0x2e0];
    AIProcess* pCurrentProcess;
};
class ActorEquipManager {
public:
    bool UnequipSlot(Actor*, const BGSEquipSlot*, bool, bool);
    void UnequipSpell(Actor*, SpellItem*, const BGSEquipSlot*);
    bool UnequipObject(Actor*, const BGSObjectInstance&, unsigned, const BGSEquipSlot*, unsigned, bool, bool, bool, bool, const BGSEquipSlot*);
};

// src: PC_PDB_2019 0x140e1c390
bool ActorEquipManager::UnequipSlot(Actor* apActor, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip) {
    if (!apActor || !apSlot) return true;
    AIProcess* process = apActor->pCurrentProcess;
    if (process) {
        BSScrapArray<EquippedItem> unequippedItems;
        process->GetItemsInSlot(apSlot, unequippedItems);
        bool canUnequip = abForceEquip || unequippedItems.ForEach([&](const EquippedItem& item) {
            return apActor->CanUnequipObject(item.Item, item.pEquipSlot) ? BSContainer::Continue : BSContainer::Stop;
        }) == BSContainer::Continue;
        if (canUnequip) {
            EquippedItem* it = unequippedItems.begin().current;
            EquippedItem* last;
            if (!unequippedItems.size)
                last = nullptr;
            else
                last = static_cast<EquippedItem*>(unequippedItems.data) + unequippedItems.size;
            for (; it != last; ++it) {
                const auto& item = *it;
                if (item.Item.pObject->cFormType == SpellItem::FormType)
                    UnequipSpell(apActor, static_cast<SpellItem*>(item.Item.pObject), item.pEquipSlot);
                else
                    UnequipObject(apActor, item.Item, ~0u, item.pEquipSlot, ~0u, abQueueEquip, true, false, false, 0);
            }
        }
        return canUnequip;
    }
    return true;
}
}   // namespace f4m_140e1c390
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
