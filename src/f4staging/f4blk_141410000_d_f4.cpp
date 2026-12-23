// src/f4staging/f4blk_141410000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14141d5f0
namespace f4m_14141d5f0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRef()
    {
        unsigned long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(count & 0x3ff)) DeleteThis();
    }
private:
    long refCount;
};

class TESObjectREFR
{
public:
    bool GetMarkerUsed(unsigned int, bool);
    unsigned char objectState[32];
    BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {};
template<class T> class NiPointer
{
public:
    T* p;
    NiPointer() : p(0) {}
    ~NiPointer() { if (p) p->handleRef.DecRef(); }
};
template<unsigned int Bits, unsigned int Age> class BSUntypedPointerHandle
{
public:
    unsigned int value;
};
template<class T, class H> class BSPointerHandle : public H { public: NiPointer<T> get() const; };
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > Handle;
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const Handle&, NiPointer<T>&);
};
template<class T, class H>
NiPointer<T> BSPointerHandle<T,H>::get() const
{
    NiPointer<T> actor;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, actor);
    return actor;
}
class ExtraReservedMarkers {
public:
    Handle GetMarkerReserver(unsigned int index) const;
};
namespace GameScript { namespace {
    struct IsAnyMarkerUsedFunctor {
        TESObjectREFR* reference;
        const ExtraReservedMarkers* reservations;
        bool used;
        int operator()(unsigned int index) {
            used = used || reference->GetMarkerUsed(index, true);
            if (!used && reservations) {
                used = reservations->GetMarkerReserver(index).get().p != nullptr;
            }
            return !used;
        }
    };
} }
class TESFurniture {
public:
    bool GetMarkerEnabled(unsigned int) const;
    template<class F> void ForEachEnabledMarkerIndex(F& arFunc);
};

// src: PC_PDB_2019 0x14141d5f0
template<>
void TESFurniture::ForEachEnabledMarkerIndex<GameScript::IsAnyMarkerUsedFunctor>(GameScript::IsAnyMarkerUsedFunctor& arFunc)
{
    int keepGoing = 1;
    for (unsigned int index = 0; keepGoing == 1 && index < 22; ++index) {
        if (GetMarkerEnabled(index))
            keepGoing = arFunc(index);
    }
}
}   // namespace f4m_14141d5f0

// @f4 0x14141dbf0
namespace f4m_14141dbf0 {
struct TESContainer;
struct BGSInventoryItem;

// Reader/writer lock guarding an inventory list.
struct BSReadWriteLock {  // src: PDB 1.10.155
    void FUN_141b10930();  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
    void FUN_141b10bf0();  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

    unsigned uiWriterThread;  // src: PDB 1.10.155
    unsigned iLock;           // src: PDB 1.10.155
};

// Holds a read lock for the lifetime of the scope.
struct BSAutoReadLock {  // src: PDB 1.10.155
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (pLock != 0)
            pLock->FUN_141b10bf0();
    }

    BSReadWriteLock* pLock;  // src: PDB 1.10.155
};

// The read-inventory script command's per-item callback.
struct ReadInventoryObjFunctor;  // GameScript::ReadInventoryObj lambda  // src: PDB 1.10.155

// Item array of an inventory list.
struct InventoryItemArray {  // BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>  // src: PDB 1.10.155
    void FUN_14141c4d0(const ReadInventoryObjFunctor* arFunctor);  // BSTArray<BGSInventoryItem>::ForEach  // src: PDB 1.10.155
};

struct BGSInventoryList {  // src: PDB 1.10.155
    char unknown00[0x58];
    InventoryItemArray DataA;  // src: PDB 1.10.155
    char unknown59[0x1f];
    BSReadWriteLock RWLock;    // src: PDB 1.10.155
};

// Adapts a container entry to the inventory callback through a scratch item.
struct ContainerObjectFunctor {  // TESObjectREFR::ForEachInventoryItem lambda  // src: PDB 1.10.155
    BGSInventoryItem* ritem;                    // src: PDB 1.10.155
    const ReadInventoryObjFunctor* arFunctor;   // src: PDB 1.10.155
};

BGSInventoryItem* FUN_1401a5f80();                                            // BGSInventoryItem::GetScratchItem  // src: PDB 1.10.155
void FUN_14141d200(TESContainer* container, ContainerObjectFunctor* arFunc);  // TESContainer::ForEachContainerObject  // src: PDB 1.10.155

struct TESObjectREFR {  // src: PDB 1.10.155
    TESContainer* FUN_1404011f0();  // TESObjectREFR::HasContainer  // src: PDB 1.10.155

    char unknown000[0xf8];
    BGSInventoryList* pInventoryList;  // src: PDB 1.10.155

    void FUN_14141dbf0(const ReadInventoryObjFunctor* arFunctor, bool abSkipIfOriginalContainer);
};

// TESObjectREFR::ForEachInventoryItem<ReadInventoryObj lambda>  // src: PDB 1.10.155
// Calls the functor for every inventory item; without an inventory list, walks the base container
// unless only the live inventory was asked for.
void TESObjectREFR::FUN_14141dbf0(const ReadInventoryObjFunctor* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* inventoryList = pInventoryList;
    if (inventoryList != 0) {
        BSAutoReadLock locker(&inventoryList->RWLock);
        inventoryList->DataA.FUN_14141c4d0(arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        TESContainer* container = FUN_1404011f0();
        if (container != 0) {
            ContainerObjectFunctor arFunc;
            arFunc.ritem = FUN_1401a5f80();
            arFunc.arFunctor = arFunctor;
            FUN_14141d200(container, &arFunc);
        }
    }
}
}   // namespace f4m_14141dbf0

// @f4 0x14141dc80
namespace f4m_14141dc80 {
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
void FUN_14141c590(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d170(Manager* manager, Pair* pair);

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
void FUN_14141dc80(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141c590(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d170(manager, &pair);
        }
    }
}
}   // namespace f4m_14141dc80

// @f4 0x14141dd10
namespace f4m_14141dd10 {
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
void FUN_14141c650(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d290(Manager* manager, Pair* pair);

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
void FUN_14141dd10(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141c650(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d290(manager, &pair);
        }
    }
}
}   // namespace f4m_14141dd10

// @f4 0x14141dda0
namespace f4m_14141dda0 {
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
void FUN_14141c840(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d560(Manager* manager, Pair* pair);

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
void FUN_14141dda0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141c840(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d560(manager, &pair);
        }
    }
}
}   // namespace f4m_14141dda0

// @f4 0x14141de30
namespace f4m_14141de30 {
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
void FUN_14141c900(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d0e0(Manager* manager, Pair* pair);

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
void FUN_14141de30(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141c900(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d0e0(manager, &pair);
        }
    }
}
}   // namespace f4m_14141de30

// @f4 0x14141dec0
namespace f4m_14141dec0 {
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
void FUN_14141ca60(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d4d0(Manager* manager, Pair* pair);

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
void FUN_14141dec0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141ca60(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d4d0(manager, &pair);
        }
    }
}
}   // namespace f4m_14141dec0

// @f4 0x14141dfe0
namespace f4m_14141dfe0 {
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
void FUN_14141cd10(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_14141d3b0(Manager* manager, Pair* pair);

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
void FUN_14141dfe0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_14141cd10(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_14141d3b0(manager, &pair);
        }
    }
}
}   // namespace f4m_14141dfe0
