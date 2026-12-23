// src/f4staging/f4blk_140d60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <BSTArray.h>
#include <BSSpinLock.h>

// @f4 0x140d6ed80
namespace f4m_140d6ed80 {
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b10d00(BSTArrayBase* apThis);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);

public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMem, bool abAlignmentRequired);
};

class ExtraDataList {
public:
    ~ExtraDataList();

    static void operator delete(void* apMem) {
        MemoryManager::GetSingleton()->Deallocate(apMem, false);
    }

    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static void Release(T* apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0) {
            apObj->~T();
            MemoryManager::GetSingleton()->Deallocate(apObj, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject) {
            RefCount<T>::Acquire(pObject);
        }
    }
    ~BSTSmartPointer() {
        if (pObject) {
            RefCount<T>::Release(pObject);
        }
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    __forceinline BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    union {
        T* pData;
        uint8_t localData[sizeof(T) * N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    __forceinline BSTSmallArray() : allocator() {
        FUN_141b10d00(&base);
    }

    BSTSmallArrayHeapAllocator<T, N> allocator;
    BSTArrayBase base;
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint8_t unk08[0x08];
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct BSTEventSourceLock : public BSSpinLock {
    __forceinline BSTEventSourceLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTEventSource {
public:
    __forceinline BSTEventSource() : mLock(), cNotifying(0) {}

    BSTEventSourceLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner {
public:
    explicit TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);

    uint8_t unk60[0xb0];
};

class MagicTarget {
public:
    MagicTarget() : pPostUpdateDispelList(0), ucFlags(0) {}
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
protected:
    ActorState();

public:
    uint32_t uiMoveFlags;
    uint32_t uiActionFlags;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

class MovementControllerNPC {
public:
    volatile long uiRefCount;
};

class BipedAnim {
public:
    volatile long uiRefCount;
};

class SpellItem;

class ActorValueStorage {
public:
    ActorValueStorage();
    uint8_t unk00[0x38];
};

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint32_t uiLock;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct Modifiers {
    Modifiers();
    float fModifiers[3];
};

struct BSPointerHandleBase {
    BSPointerHandleBase() : uiHandle(0) {}
    uint32_t uiHandle;
};

struct AITimeStamp {
    AITimeStamp() : fTimeStamp(-3.4028234663852886e+38f) {}
    float fTimeStamp;
};

template <class T, class Owner>
struct NiTFlags {
    NiTFlags() : m_uFlags(0) {}
    T m_uFlags;
};

class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList);

protected:
    void ConstructorInitialize(bool abAddToProcessList);

public:
    NiTFlags<uint32_t, Actor> m_uFlags;
    uint8_t unk2d4[0x44];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    uint8_t unk320[0x18];
    ActorValueStorage AVStorage;
    uint8_t unk370[0x0c];
    BSPointerHandleBase hDialogueItemTarget;
    BSPointerHandleBase hCurrentCombatTarget;
    BSPointerHandleBase hMyKiller;
    uint8_t unk388[0x1c];
    AITimeStamp fCalculateVendorFactionTimer;
    uint8_t unk3a8[0x08];
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    uint8_t unk3c8[0x60];
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    uint8_t unk474[0x1c];
};

// src: PC_PDB_2019 0x140d6ed80
Actor::Actor(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, bool abAddToProcessList)
    : TESObjectREFR(aspExtra)
    , MagicTarget()
    , ActorState()
    , m_uFlags()
    , spMovementController()
    , AVStorage()
    , hDialogueItemTarget()
    , hCurrentCombatTarget()
    , hMyKiller()
    , fCalculateVendorFactionTimer()
    , AddedSpellsA()
    , spBiped()
    , AddingToOrRemovingFromScene()
    , PerkArrayLock()
    , HealthModifiers()
    , ActionPointsModifiers()
    , StaminaModifiers()
    , RadsModifiers() {
    ConstructorInitialize(abAddToProcessList);
}
}   // namespace f4m_140d6ed80
