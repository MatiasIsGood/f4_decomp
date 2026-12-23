#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};
// The game's array allocation goes to its heap.  src: reasoned
inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// A lock with readers and writers.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint8_t pad00[8];
};
// Holds a read lock for its scope.  src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }
    BSReadWriteLock* lock;
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10fc0(BSTArrayBase* array);

// A BSTArray block taken from a scrap heap.  src: PC_PDB_2019 (class name); layout src: modding community (the
// scrap_ctor family)
class BSScrapArrayAllocator {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t count)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class TESForm;
class TESKey;
class TESActorBase;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    static BGSInventoryItem& GetScratchItem();
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    // src: PC_PDB_2019 (bound name)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;

    Allocator allocator;
    BSTArrayBase base;
};

// The items of a reference.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;  // +58
    uint8_t pad70[8];
    BSReadWriteLock rwLock;                                  // +78
};

// Collects the keys in an inventory.  src: PC_PDB_2019 (class name); layout src: reasoned
class GatherKeysFunctor {
public:
    GatherKeysFunctor() : kKeys(2), bFound(false) {}
    BSScrapArray<TESKey*> kKeys;     // +00
    TESForm* pKeyType;               // +20
    bool bFound;                     // +28
};

// The lambda that hands each object of a base container to the functor, written as a class named after its type
// (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_2172e9858ef6486668f2dbb48b30a270_ {
    BGSInventoryItem& scratchItem;
    GatherKeysFunctor& functor;
};

// The objects of a base form.  src: PC_PDB_2019 (class name)
class TESContainer {
public:
    // TESContainer::ForEachContainerObject<lambda>  // src: PC_PDB_2019 0x14030b5a0
    void FUN_14030b5a0(_lambda_2172e9858ef6486668f2dbb48b30a270_& functor);
};

// The game's default objects.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x40];
    TESForm* pObject40;              // +40
};
// The singleton of a class.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonImplicit {
public:
    // src: PC_PDB_2019 (bound name)
    static T& QInstance();
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the inventory at +F8)
class TESObjectREFR {
public:
    // TESObjectREFR::HasContainer  // src: PC_PDB_2019 0x1404011f0
    TESContainer* FUN_1404011f0();

    virtual ~TESObjectREFR();
    uint8_t pad08[0xf0];
    BGSInventoryList* inventoryList;  // +F8
};
// An actor.  src: PC_PDB_2019 (class name); layout src: reasoned
class Actor : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    TESActorBase* GetActorBase() const;
    bool IsAlarmed();

    uint8_t pad100[0x1d0];
    uint32_t m_uFlags;                // +2D0 (NiTFlags<unsigned int,Actor>)
};

// What an actor holds that opens locks.  src: PC_PDB_2019 (class, field names and types)
class ActorLockData {
public:
    // src: PC_PDB_2019 (bound name)
    ActorLockData(Actor* apActor);

    TESActorBase* pActorBase;        // +00
    TESKey* pKey1;                   // +08
    TESKey* pKey2;                   // +10
    TESKey** pOtherKeysA;             // +18
    unsigned char cOtherKeyCount;    // +20
    bool bHasLockPick;               // +21
    bool bIsAlarmed;                   // +22
    bool bIsGuard;                    // +23
};

// Notes the actor's base, whether it is alarmed, and the keys it carries: two in place, the rest in a block.
// src: PC_PDB_2019 0x14030adc0
ActorLockData::ActorLockData(Actor* apActor) : pActorBase(apActor->GetActorBase())
{
    pKey1 = 0;
    pKey2 = 0;
    pOtherKeysA = 0;
    cOtherKeyCount = 0;
    bHasLockPick = false;
    bIsAlarmed = apActor->IsAlarmed();
    bIsGuard = ((apActor->m_uFlags >> 30) & 1) != 0;
    GatherKeysFunctor kGather;
    kGather.pKeyType = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObject40;
    BGSInventoryList* pInventory = apActor->inventoryList;
    if (pInventory) {
        BSAutoReadLock kLock(&pInventory->rwLock);
        pInventory->data.ForEach(kGather);
    } else {
        TESContainer* pContainer = apActor->FUN_1404011f0();
        if (pContainer) {
            _lambda_2172e9858ef6486668f2dbb48b30a270_ kLambda = { BGSInventoryItem::GetScratchItem(), kGather };
            pContainer->FUN_14030b5a0(kLambda);
        }
    }
    switch (kGather.kKeys.size) {
    case 0:
        break;
    case 1:
        pKey1 = kGather.kKeys[0];
        break;
    case 2:
        pKey2 = kGather.kKeys[1];
        pKey1 = kGather.kKeys[0];
        break;
    default:
        cOtherKeyCount = uint8_t(kGather.kKeys.size - 2);
        pOtherKeysA = new TESKey*[cOtherKeyCount];
        memcpy_s(pOtherKeysA, cOtherKeyCount * sizeof(TESKey*), &kGather.kKeys[2], cOtherKeyCount * sizeof(TESKey*));
        pKey2 = kGather.kKeys[1];
        pKey1 = kGather.kKeys[0];
        break;
    }
}
