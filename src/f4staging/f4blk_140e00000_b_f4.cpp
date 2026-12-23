// src/f4staging/f4blk_140e00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140e0b430
namespace f4m_140e0b430 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    bool operator==(const BGSEquipIndex& arIndex) const { return uiIndex == arIndex.uiIndex; }

    unsigned int uiIndex;
};

extern const BGSEquipIndex DAT_1436e000c;   // the invalid equip index

// The data kept with an equipped item (its value at 0x38).  src: offsets used here
struct EquippedItemData
{
    char cData[0x38];
    unsigned int uiValue;
};

// src: PC_PDB_2019 (EquippedItem, 40 bytes)
struct EquippedItem
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedItemData* spData;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;

    BSSpinLock* FUN_140e7ace0() const;                      // AIProcess::GetEquippedItemArray (its lock)
    const BSTArray<EquippedItem>* FUN_140e7ad00() const;    // AIProcess::GetEquippedItemArray
};

// What the enclosing lambda in Actor_Combat.cpp captures: where the equip index goes.
struct FindEquipIndexCaptures
{
    BGSEquipIndex& rEquipIndex;
};

// The lambda in Actor_Combat.cpp that keeps the equip index of an equipped item whose value is in the first range.
class lambda_42b7009fab268de6a302703614fdccf9
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        const FindEquipIndexCaptures& rCapture = rCaptures;
        if (arItem.spData->uiValue >= 1 && arItem.spData->uiValue <= 6)
            rCapture.rEquipIndex = arItem.kEquipIndex;
        return rCapture.rEquipIndex == DAT_1436e000c ? BSContainer::Continue : BSContainer::Stop;
    }

    const FindEquipIndexCaptures& rCaptures;
};

// Hands the equipped items of one form type to the functor.
template <class F>
struct EquippedItemTypeVisitor
{
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.pObject->cFormType == ucFormType)
            return rFunctor(arItem);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    unsigned char ucFormType;
};

// Calls the functor for each equipped item of the form type until it stops.
// src: PC_PDB_2019 0x140e0b430
template <class F>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLock(FUN_140e7ace0());
    const BSTArray<EquippedItem>* pItems = FUN_140e7ad00();
    if (pItems)
    {
        const EquippedItemTypeVisitor<F> kVisitor = { arFunctor, aeFormType };
        return pItems->ForEach(kVisitor);
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult AIProcess::ForEachEquippedItem<lambda_42b7009fab268de6a302703614fdccf9>(unsigned char aeFormType,
                                                                                                         const lambda_42b7009fab268de6a302703614fdccf9& arFunctor) const;
}   // namespace f4m_140e0b430

// @f4 0x140e0b690
namespace f4m_140e0b690 {
// FUN_140e0b690: under the owner's spin lock, hands the owner's container and the visitor to FUN_140e09e90 and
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
uint32_t FUN_140e09e90(Container* container, Visitor& visitor);

uint32_t FUN_140e0b690(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_140e09e90(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_140e0b690

// @f4 0x140e0ba90
namespace f4m_140e0ba90 {
struct Flagged_140e0ba90 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_140e0ba90 {
    uint8_t unk00[0x38];
    uint32_t state;            // +0x38
};

struct Entry_140e0ba90 {
    Flagged_140e0ba90* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_140e0ba90* target;  // +0x20
};

template <class T>
class Iter_140e0ba90 {
public:
    explicit Iter_140e0ba90(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_140e0ba90& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_140e0ba90& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_140e0ba90 {
    Iter_140e0ba90<Entry_140e0ba90> begin()
    {
        Entry_140e0ba90* first = 0;
        if (size) {
            first = data;
        }
        return Iter_140e0ba90<Entry_140e0ba90>(first);
    }
    Iter_140e0ba90<Entry_140e0ba90> end()
    {
        Entry_140e0ba90* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_140e0ba90<Entry_140e0ba90>(last);
    }

    Entry_140e0ba90* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_140e0ba90 {
    uint32_t operator()(Entry_140e0ba90& a_entry) const
    {
        bool*& found = *flag;
        const uint32_t state = a_entry.target->state;
        *found = *found || (state - 1 <= 5);
        return state == 0;
    }
    bool** flag;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140e0ba90* FUN_140e7ad00();
    uint32_t FUN_140e0ba90(uint8_t a_kind, const Functor_140e0ba90& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor notes whether any such item is in states 1-6 and stops at the first item in a state other than 0.
uint32_t AIProcess::FUN_140e0ba90(uint8_t a_kind, const Functor_140e0ba90& a_functor)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140e0ba90* entries = FUN_140e7ad00();
    uint32_t result = 1;
    if (entries) {
        for (Entry_140e0ba90& entry : *entries) {
            if (entry.owner->kind == a_kind && a_functor(entry) != 1) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140e0ba90

// @f4 0x140e0bc30
namespace f4m_140e0bc30 {
class TESBoundObject;
class TESObjectREFR;
class TESObjectCELL;
class ExtraDataList;
class LOADED_REF_DATA;
class BGSEquipSlot;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;

namespace ActorValueEvents {
    class ActorValueChangedEvent;
}

namespace BGSInventoryListEvent {
    class Event;
}

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class GetCurrentWeaponHealthPctFunctor {
public:
    TESBoundObject* pCurrentObject;
    const BGSEquipSlot* pEquipSlot;
    float fHealth;
    BSContainer::ForEachResult eResult;
};

class TESBoundObject : public TESForm {
};

class BGSInventoryItem {
public:
    bool IsEquipped(unsigned int auiStackIndex) const;

    template <class Func>
    BSContainer::ForEachResult ForEachStack(Func& arFunctor) const;

    TESBoundObject* pObject;
    void* spStackData;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCur = 0) : pCur(apCur) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    T& operator*() const { return *pCur; }
    T* operator->() const { return pCur; }

    T* pCur;
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<const T> const_iterator;

    bool empty() const { return this->size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + this->size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& aFunc) const {
        for (const auto& item : *this) {
            if (aFunc(item) != BSContainer::kContinue) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    template <class Func>
    void ForEach(Func& aFunc) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        DataA.ForEach(aFunc);
    }

    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

class BSHandleRefObject : public NiRefObject {
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    template <class Func>
    void ForEachEquippedItem(Func& arFunctor) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};


class EquippedWeaponHealthVisitor {
public:
    GetCurrentWeaponHealthPctFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const {
        if (arItem.IsEquipped(0)) {
            if (arItem.pObject && arItem.pObject->cFormType == 0x2b) {
                arItem.ForEachStack(rFunctor);
            }
            return rFunctor.eResult;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140e0bc30
template <>
void TESObjectREFR::ForEachEquippedItem<GetCurrentWeaponHealthPctFunctor>(GetCurrentWeaponHealthPctFunctor& arFunctor) const {
    if (pInventoryList) {
        EquippedWeaponHealthVisitor visitor = { arFunctor };
        pInventoryList->ForEach(visitor);
    }
}
}   // namespace f4m_140e0bc30
