// src/f4staging/f4blk_140dd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dd7000
namespace f4m_140dd7000 {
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

class TESObjectWEAP : public TESForm {
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

class TaskQueueInterface {
public:
    void QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abFlag);
};

extern TaskQueueInterface* DAT_145ac64f0;

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x10];
    BGSEquipIndex kEquipIndex;  // +0x18
    void* pData;  // +0x20
};

struct Unknown140dd7000Outer {
    Actor* pActor;
    bool* pbFlag;
};

struct Unknown140dd7000Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        const Unknown140dd7000Outer& rOuter = *pOuter;
        if (arItem.pObject)
            DAT_145ac64f0->QueueReparentWeapon(rOuter.pActor, static_cast<const TESObjectWEAP*>(arItem.pObject), arItem.kEquipIndex, *rOuter.pbFlag);
        return BSContainer::kContinue;
    }

    const Unknown140dd7000Outer* pOuter;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd7000
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd7000Lambda>(unsigned char aeFormType, const Unknown140dd7000Lambda& arFunctor) const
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
}   // namespace f4m_140dd7000

// @f4 0x140dd71f0
namespace f4m_140dd71f0 {
// FUN_140dd71f0: under the owner's spin lock, hands the owner's container and the visitor to FUN_140dd2a80 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_140dd2a80(Container* container, Visitor& visitor);

uint32_t FUN_140dd71f0(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_140dd2a80(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_140dd71f0

// @f4 0x140dd7710
namespace f4m_140dd7710 {
struct Flagged_140dd7710 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_140dd7710 {
    uint8_t unk00[0x38];
    uint32_t link;             // +0x38
};

struct Entry_140dd7710 {
    Flagged_140dd7710* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_140dd7710* target;  // +0x20
};

struct EntryArray_140dd7710 {
    Entry_140dd7710* begin()
    {
        Entry_140dd7710* first = 0;
        if (size) {
            first = data;
        }
        return first;
    }
    Entry_140dd7710* end()
    {
        Entry_140dd7710* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return last;
    }

    Entry_140dd7710* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140dd7710* FUN_140e7ad00();
    uint32_t FUN_140dd7710(uint8_t aeFormType);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Clears the link of every equipped item of that form type, under the process lock; always continues.
uint32_t AIProcess::FUN_140dd7710(uint8_t aeFormType)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140dd7710* entries = FUN_140e7ad00();
    if (entries) {
        for (Entry_140dd7710* it = entries->begin(), *last = entries->end(); it != last; ++it) {
            if (it->owner->kind == aeFormType) {
                it->target->link = 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dd7710

// @f4 0x140dd7b00
namespace f4m_140dd7b00 {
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

class TESObjectWEAP : public TESForm {
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

class TaskQueueInterface {
public:
    void QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abFlag);
};

extern TaskQueueInterface* DAT_145ac64f0;

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x10];
    BGSEquipIndex kEquipIndex;  // +0x18
    void* pData;  // +0x20
};

struct Unknown140dd7b00Outer {
    Actor* pActor;
};

struct Unknown140dd7b00Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject)
            DAT_145ac64f0->QueueReparentWeapon(pOuter->pActor, static_cast<const TESObjectWEAP*>(arItem.pObject), arItem.kEquipIndex, false);
        return BSContainer::kContinue;
    }

    const Unknown140dd7b00Outer* pOuter;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd7b00
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd7b00Lambda>(unsigned char aeFormType, const Unknown140dd7b00Lambda& arFunctor) const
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
}   // namespace f4m_140dd7b00

// @f4 0x140dd7c00
namespace f4m_140dd7c00 {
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

class EquippedWeaponData {
public:
    void StopLoopingFireSounds();
    void ReleaseSounds(bool abReleaseAll);
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140dd7c00Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        arItem.pData->StopLoopingFireSounds();
        return BSContainer::kContinue;
    }
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd7c00
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd7c00Lambda>(unsigned char aeFormType, const Unknown140dd7c00Lambda& arFunctor) const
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
}   // namespace f4m_140dd7c00

// @f4 0x140dd7fb0
namespace f4m_140dd7fb0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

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
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class EquippedWeaponData {
public:
    void ReleaseSounds(bool abReleaseAll);

    uint8_t auiData00[0x10];
    const void* pData10;  // +0x10
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140dd7fb0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        return arItem.pData->pData10 != **pppTarget ? BSContainer::kContinue : BSContainer::kStop;
    }

    const void*** pppTarget;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd7fb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd7fb0Lambda>(unsigned char aeFormType, const Unknown140dd7fb0Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dd7fb0
