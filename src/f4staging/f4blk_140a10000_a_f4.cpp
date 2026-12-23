// src/f4staging/f4blk_140a10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a1a800
namespace f4m_140a1a800 {
class TESBoundObject;

struct BSReadWriteLock
{
    uint32_t uiThreadID;
    uint32_t uiLockCount;

    void LockForRead();
    void UnlockRead();
};

struct BSAutoReadLock
{
    BSReadWriteLock* pLock;

    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForRead();
    }

    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

struct BGSInventoryItemStack
{
    uint64_t uiHeader00;
    uint64_t uiExtraData08;
    BGSInventoryItemStack* pNextStack;
    uint64_t uiFlags18;
    uint32_t uiCount;
};

struct BGSInventoryItem;
bool FUN_1401a6c20(const BGSInventoryItem* apItem, uint32_t auiStackIndex);

struct BGSInventoryItem
{
    TESBoundObject* pObject;
    BGSInventoryItemStack* pStackData;

    bool IsEquipped(uint32_t auiStackIndex = 0) const
    {
        return FUN_1401a6c20(this, auiStackIndex);
    }

    template <class F>
    void ForEachStack(const F& arFunc) const
    {
        const BGSInventoryItemStack* pStack = pStackData;
        bool bContinue = true;
        while (bContinue)
        {
            if (pStack)
            {
                arFunc(*pStack);
                pStack = pStack->pNextStack;
            }
            else
            {
                bContinue = false;
            }
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap = 0) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };
};

struct BGSInventoryItemRange
{
    const BGSInventoryItem* pEnd;
    const BGSInventoryItem* pCur;

    BGSInventoryItemRange() : pEnd(0), pCur(0) {}
};

struct BGSInventoryList
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> kData;
    uint64_t uiField70;
    BSReadWriteLock rwLock;
};

struct HUDAmmoCountState
{
    uint32_t uiField00;
    uint32_t uiTotalCount;
};

struct AddStackCountFunctor
{
    HUDAmmoCountState* pState;

    AddStackCountFunctor(HUDAmmoCountState* apState) : pState(apState) {}

    void operator()(const BGSInventoryItemStack& arStack) const
    {
        pState->uiTotalCount += arStack.uiCount;
    }
};

struct EquippedAmmoCountFunctor
{
    TESBoundObject* const* ppTargetForm;
    HUDAmmoCountState* pState;

    void operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject == *ppTargetForm)
        {
            arItem.ForEachStack(AddStackCountFunctor(pState));
        }
    }
};

// src: PC_PDB_2019 0x140a1a800
class TESObjectREFR
{
public:
    uint64_t uiBase00;
    uint64_t uiBase08;
    uint64_t uiBase10;
    uint64_t uiBase18;
    uint64_t uiBase20;
    uint64_t uiBase28;
    uint64_t uiBase30;
    uint64_t uiBase38;
    uint64_t uiBase40;
    uint64_t uiBase48;
    uint64_t uiBase50;
    uint64_t uiBase58;
    uint64_t uiBase60;
    uint64_t uiBase68;
    uint64_t uiBase70;
    uint64_t uiBase78;
    uint64_t uiBase80;
    uint64_t uiBase88;
    uint64_t uiBase90;
    uint64_t uiBase98;
    uint64_t uiBaseA0;
    uint64_t uiBaseA8;
    uint64_t uiBaseB0;
    uint64_t uiBaseB8;
    uint64_t uiBaseC0;
    uint64_t uiBaseC8;
    uint64_t uiBaseD0;
    uint64_t uiBaseD8;
    uint64_t uiBaseE0;
    uint64_t uiBaseE8;
    uint64_t uiBaseF0;
    BGSInventoryList* pInventoryList;

    template <class Functor>
    void ForEachEquippedItem(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x140a1a800
template <>
void TESObjectREFR::ForEachEquippedItem<EquippedAmmoCountFunctor>(const EquippedAmmoCountFunctor& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoReadLock kLock(pList->rwLock);

    BGSInventoryItemRange kRange;
    if (pList->kData.size)
    {
        kRange.pCur = static_cast<const BGSInventoryItem*>(pList->kData.data);
        kRange.pEnd = kRange.pCur + pList->kData.size;
    }

    for (BSTArray<BGSInventoryItem>::const_iterator it(kRange.pCur), itEnd(kRange.pEnd); it != itEnd; ++it)
    {
        if (it->IsEquipped(0))
            arFunctor(*it);
    }
}
}   // namespace f4m_140a1a800

// @f4 0x140a1ac80
namespace f4m_140a1ac80 {
struct AmmoCount_140a1ac80 {
    uint32_t current;
    uint32_t total;
};

class PlayerAmmoCountEvent {
public:
    PlayerAmmoCountEvent() : hasValue(false) {}
    explicit PlayerAmmoCountEvent(const AmmoCount_140a1ac80& a_count) : count(a_count), hasValue(true) {}

    AmmoCount_140a1ac80 count;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>* DAT_145a60560;
extern uint8_t DAT_145a60610[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<PlayerAmmoCountEvent>* GetEventSource_140a1ac80()
{
    if (!DAT_145a60560) {
        DAT_145a60560 = new (DAT_145a60610) BSTGlobalEvent::EventSource<PlayerAmmoCountEvent>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a60560->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    AmmoCount_140a1ac80 value;   // +0x08
    bool hasValue;               // +0x10
    uint8_t pad11[3];
    BSSpinLock lock;             // +0x14
};

// src: PC_PDB_2019 0x140a1ac80
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<PlayerAmmoCountEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_140a1ac80()->Notify(PlayerAmmoCountEvent(value));
    } else {
        GetEventSource_140a1ac80()->Notify(PlayerAmmoCountEvent());
    }
}
}   // namespace f4m_140a1ac80
