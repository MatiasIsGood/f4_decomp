// src/f4staging/f4blk_140e80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e8a010
namespace f4m_140e8a010 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
uint32_t FUN_1408212b0(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~TagScope() { DAT_146a8c9c0 = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void FUN_140e8a010(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = FUN_1408212b0(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140e8a010

// @f4 0x140e8a3a0
namespace f4m_140e8a3a0 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_fe7b3b3829f707ab73188aed2d03b59b;
BSContainer::ForEachResult FUN_140e87450(const lambda_fe7b3b3829f707ab73188aed2d03b59b*, const EquippedItem&);

struct lambda_0d0b60ed39e666b5abc2ea85ed77d604 {
    const lambda_fe7b3b3829f707ab73188aed2d03b59b& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return FUN_140e87450(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a3a0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_0d0b60ed39e666b5abc2ea85ed77d604>(unsigned char aeFormType, const lambda_0d0b60ed39e666b5abc2ea85ed77d604& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140e8a3a0

// @f4 0x140e8a590
namespace f4m_140e8a590 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_de09f20b3a8c66d354a03e02ae7fb9c6;
BSContainer::ForEachResult FUN_140e87020(const lambda_de09f20b3a8c66d354a03e02ae7fb9c6*, const EquippedItem&);

struct lambda_39f31f38ffbfe5e9c158b3603e0842b4 {
    const lambda_de09f20b3a8c66d354a03e02ae7fb9c6& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return FUN_140e87020(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a590
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_39f31f38ffbfe5e9c158b3603e0842b4>(unsigned char aeFormType, const lambda_39f31f38ffbfe5e9c158b3603e0842b4& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140e8a590

// @f4 0x140e8a790
namespace f4m_140e8a790 {
// src: PC_PDB_2019 0x140e8a790

class MuzzleFlash;

namespace DeferredDeleter
{
    void Add(const MuzzleFlash* apMuzzleFlash);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;               // 1a
};

// The per-item equip data; only the muzzle flash is touched here.
struct EquippedItemData
{
    uint8_t pad00[0x28];
    MuzzleFlash* pMuzzleFlash;      // 28
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;        // 00
    uint8_t pad08[0x18];
    EquippedItemData* pData;        // 20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const T& item : *this)
        {
            eResult = arFunctor(item);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

struct MiddleHighProcessData
{
    uint8_t pad000[0x280];
    BSSpinLock EquippedItemsLock;                                   // 280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // 288
};

// Releases the muzzle flash of every equipped weapon.
struct ReleaseMuzzleFlashFunctor
{
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        EquippedItemData* pData = arItem.pData;
        DeferredDeleter::Add(pData->pMuzzleFlash);
        pData->pMuzzleFlash = 0;
        return BSContainer::kContinue;
    }
};

class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;

    void* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
};

template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<ReleaseMuzzleFlashFunctor>(unsigned char aeFormType, const ReleaseMuzzleFlashFunctor& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLock(pMiddleHigh ? &pMiddleHigh->EquippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = pMiddleHigh ? &pMiddleHigh->EquippedItems : 0;
    if (!pItems)
        return BSContainer::kContinue;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BSTArray<EquippedItem, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), end = pItems->end(); it != end; ++it)
    {
        if ((*it).pObject->formType == aeFormType)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
    }
    return eResult;
}
}   // namespace f4m_140e8a790

// @f4 0x140e8a880
namespace f4m_140e8a880 {
struct S_140e8a880 {
    uint64_t m_o0;
    void* m_o8;
};

struct Pair16_140e8a880 {
    bool* m_o0;
    void* m_o8;
};

struct BSSpinLockGuard_140e8a880 {
    BSSpinLock* m_target;
    BSSpinLockGuard_140e8a880(BSSpinLock* target) : m_target(target) {
        if (m_target) {
            m_target->Lock(0);
        }
    }
    ~BSSpinLockGuard_140e8a880() {
        if (m_target) {
            m_target->Unlock();
        }
    }
};

extern uint32_t FUN_140e89940(void* a1, Pair16_140e8a880* a2);

uint32_t FUN_140e8a880(S_140e8a880* a1, bool a2, void* a3) {
    BSSpinLock* lock = a1->m_o8 ? reinterpret_cast<BSSpinLock*>(reinterpret_cast<uint8_t*>(a1->m_o8) + 0x280) : NULL;
    BSSpinLockGuard_140e8a880 guard(lock);
    void* inner = a1->m_o8 ? (reinterpret_cast<uint8_t*>(a1->m_o8) + 0x288) : NULL;
    uint32_t res;
    if (inner) {
        Pair16_140e8a880 pair;
        pair.m_o0 = &a2;
        pair.m_o8 = a3;
        res = FUN_140e89940(inner, &pair);
    } else {
        res = 1;
    }
    return res;
}
}   // namespace f4m_140e8a880

// @f4 0x140e8a9d0
namespace f4m_140e8a9d0 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};


struct MiddleHighProcessData {
    unsigned char pad00[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> equippedItems;
};

struct lambda_98c64b435ef062dc6877ba5f1b28b06c;
BSContainer::ForEachResult FUN_140e87890(const lambda_98c64b435ef062dc6877ba5f1b28b06c*, const EquippedItem&);

// The closure that filters by form type (its compiler name is not in the symbols; reasoned stand-in).
struct EquippedItemFormTypeFilter_140e8a9d0 {
    const lambda_98c64b435ef062dc6877ba5f1b28b06c& visitor;
    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        return FUN_140e87890(&visitor, item);
    }
};

class MiddleLowProcessData;
class AIProcess {
public:
    template<class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e8a9d0
template<>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedItemFormTypeFilter_140e8a9d0>(unsigned char aeFormType, const EquippedItemFormTypeFilter_140e8a9d0& arFunctor) const
{
    BSAutoLock<BSSpinLock> locker(pMiddleHigh ? &pMiddleHigh->equippedItemsLock : 0);
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* items = pMiddleHigh ? &pMiddleHigh->equippedItems : 0;
    if (items) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (auto iter = items->begin(), last = items->end(); iter != last; ++iter) {
            const EquippedItem& item = *iter;
            result = item.pObject->cFormType == aeFormType ? arFunctor(item) : BSContainer::Continue;
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140e8a9d0

// @f4 0x140e8ac30
namespace f4m_140e8ac30 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140e89bc0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140e8a260(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140e8ac30(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140e89bc0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140e8a260(manager, &pair);
        }
    }
}
}   // namespace f4m_140e8ac30

// @f4 0x140e8acc0
namespace f4m_140e8acc0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140e89df0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140e8a2f0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140e8acc0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140e89df0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140e8a2f0(manager, &pair);
        }
    }
}
}   // namespace f4m_140e8acc0
