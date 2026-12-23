// src/f4staging/f4blk_140af0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140af6110
namespace f4m_140af6110 {
struct BSReadWriteLock
{
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCur) : pCur(apCur) {}
        const_iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pCur != arRHS.pCur; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }
        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

template <class T>
class BSScrapArray;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct TESForm
{
    void* pVtable;
    uint64_t uiFlagsAndID;
    uint64_t pFileAndSource;
    uint16_t usUnk18;
    uint8_t cFormType;
};

class BGSInventoryItem
{
public:
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t auiStackID) const;

    TESForm* pObject;
    Stack* pStackData;
};

bool FUN_1401a6c20(const BGSInventoryItem* apItem, uint32_t auiIndex);

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
                            BSScrapArray<BSTTuple<uint32_t, float> >& arDamageTypes);
}

struct BGSInventoryList
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> aData;
    uint64_t unk70;
    BSReadWriteLock kLock;
};

struct FillEquippedDamageTypesFunctor
{
    void operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->cFormType == 0x2b)
        {
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *pDamageTypes);
        }
    }

    BSScrapArray<BSTTuple<uint32_t, float> >* pDamageTypes;
};

class TESObjectREFR
{
public:
    void ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140af6110
void TESObjectREFR::ForEachEquippedItem(const FillEquippedDamageTypesFunctor& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kReadLock(pList->kLock);
        BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
        BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
        for (; it != itEnd; ++it)
        {
            if (FUN_1401a6c20(&(*it), 0))
            {
                arFunctor(*it);
            }
        }
    }
}
}   // namespace f4m_140af6110

// @f4 0x140af61d0
namespace f4m_140af61d0 {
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
void FUN_140af54d0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140af5b90(Manager* manager, Pair* pair);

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
void FUN_140af61d0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140af54d0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140af5b90(manager, &pair);
        }
    }
}
}   // namespace f4m_140af61d0

// @f4 0x140af6260
namespace f4m_140af6260 {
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
void FUN_140af5590(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140af5ac0(Manager* manager, Pair* pair);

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
void FUN_140af6260(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140af5590(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140af5ac0(manager, &pair);
        }
    }
}
}   // namespace f4m_140af6260

// @f4 0x140af62f0
namespace f4m_140af62f0 {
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
void FUN_140af57c0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140af5c20(Manager* manager, Pair* pair);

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
void FUN_140af62f0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140af57c0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140af5c20(manager, &pair);
        }
    }
}
}   // namespace f4m_140af62f0
