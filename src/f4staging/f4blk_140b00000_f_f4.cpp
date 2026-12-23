// src/f4staging/f4blk_140b00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b0f180
namespace f4m_140b0f180 {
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
void FUN_140b0ec90(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140b0ef60(Manager* manager, Pair* pair);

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
void FUN_140b0f180(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140b0ec90(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140b0ef60(manager, &pair);
        }
    }
}
}   // namespace f4m_140b0f180

// @f4 0x140b0f210
namespace f4m_140b0f210 {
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
void FUN_140b0ed50(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140b0f080(Manager* manager, Pair* pair);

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
void FUN_140b0f210(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140b0ed50(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140b0f080(manager, &pair);
        }
    }
}
}   // namespace f4m_140b0f210

// @f4 0x140b0f2a0
namespace f4m_140b0f2a0 {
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
void FUN_140b0ee10(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140b0eed0(Manager* manager, Pair* pair);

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
void FUN_140b0f2a0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140b0ee10(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140b0eed0(manager, &pair);
        }
    }
}
}   // namespace f4m_140b0f2a0

// @f4 0x140b0f870
namespace f4m_140b0f870 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the element (the order is kept) and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface singleton

namespace InventoryUserUIUtils
{
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*>& arObjects, bool abFlagA, bool abFlagB);
}

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent: the change and the entry index)
struct InvInterfaceStateChangeEvent
{
    int eChange;
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the inventory handle first, then the stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int uiHandleID;
    char cData04[0x1c];
};

// The removal test of a partial update: whether an entry's object is among the changed objects.
class lambda_1726fa33ba5fe02f2861e3f0136c0e87
{
public:
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        return InventoryUserUIUtils::ShouldPerformPartialUpdate(DAT_1458d4980->GetObjectA(arEntry.uiHandleID), rObjects, rbFlagA, rbFlagB);
    }

    const BSTArray<const TESBoundObject*>& rObjects;   // the captures, by reference
    const bool& rbFlagA;
    const bool& rbFlagB;
};

// src: PC_PDB_2019 (InventoryUserUIInterface, 128 bytes: its event source first, the stacked entries at 0x60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class F>
    void RemoveEntries(const F& arRemovalFunc);

    char cEventSource[0x58];
    unsigned int hInventoryRef;                                  // 0x58
    unsigned int uiPad5C;
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;     // 0x60
    bool bEntriesInvalid;                                        // 0x78
};

// Removes the entries the function picks, telling the listeners the index of each one removed.
// src: PC_PDB_2019 0x140b0f870
template <class F>
void InventoryUserUIInterface::RemoveEntries(const F& arRemovalFunc)
{
    unsigned int uiIndex = 0;
    BSTArrayIterator<InventoryUserUIInterfaceEntry> it = StackedEntriesA.begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != StackedEntriesA.end() && eResult == BSContainer::Continue)
    {
        if (arRemovalFunc(*it))
        {
            InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            Notify(kEvent);
            it = StackedEntriesA.RemoveAt(it);
        }
        else
        {
            ++uiIndex;
            ++it;
        }
    }
}

template void InventoryUserUIInterface::RemoveEntries<lambda_1726fa33ba5fe02f2861e3f0136c0e87>(const lambda_1726fa33ba5fe02f2861e3f0136c0e87& arRemovalFunc);
}   // namespace f4m_140b0f870
