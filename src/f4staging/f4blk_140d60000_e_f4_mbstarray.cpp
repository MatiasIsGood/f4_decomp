// src/f4staging/f4blk_140d60000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140d6e9a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d6e9a0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class SpellItem;
class ActorMagicCaster;
class MagicItem;
class CastPowerItem;
class TESRace;
class BipedAnim;

enum ACTOR_CRITICAL_STAGE {
    ACS_NONE = 0
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
};

template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiAllocSize(0x80000000u) {}

    uint32_t uiAllocSize;
    union {
        void* pHeap;
        uint8_t aLocal[LOCAL_SIZE];
    } Data;
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() {}
};

template <class T>
class BSTEventSink {
public:
    BSTEventSink() {}
    virtual ~BSTEventSink();
};

// Supplies BSSpinLock's default zero-initialization (BSSpinLock.h omits a constructor).
struct BSSpinLockInit : BSSpinLock {
    BSSpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTEventSource {
public:
    BSTEventSource() : Lock(), Sinks(), PendingRegisters(), PendingUnregisters(), bNotifying(false) {}
    ~BSTEventSource();

    BSSpinLockInit Lock;
    BSTArray<BSTEventSink<T>*> Sinks;
    BSTArray<BSTEventSink<T>*> PendingRegisters;
    BSTArray<BSTEventSink<T>*> PendingUnregisters;
    bool bNotifying;
};

class BSHandleRefObject : public NiRefObject {
public:
    virtual ~BSHandleRefObject();
};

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

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectREFR();
    virtual ~TESObjectREFR();

    uint64_t aRefrData[11];
};

class MagicTarget {
public:
    MagicTarget() : pPostUpdateDispelList(0), bFlags(0) {}
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    uint8_t bFlags;
};

class ActorState {
public:
    virtual ~ActorState();

protected:
    ActorState();

    uint32_t uiFlags1;
    uint32_t uiFlags2;
};

class IPostAnimationChannelUpdateFunctor {
public:
    IPostAnimationChannelUpdateFunctor() {}
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class Storage, class Owner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    Storage m_uFlags;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    T* pObject;
};

class ActorValueStorage {
public:
    ActorValueStorage();

    uint64_t aStorageData[7];
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) {}
    float fTimeStamp;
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

class Modifiers {
public:
    Modifiers();

    float aValues[3];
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
    struct Perks;

    Actor(bool abAddToProcessList);
    virtual ~Actor();

protected:
    void ConstructorInitialize(bool abAddToProcessList);

public:
    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
    BSPointerHandle<Actor> hCurrentCombatTarget;
    BSPointerHandle<Actor> hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    AITimeStamp fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BSTSmartPointer<BipedAnim> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    float fLastUpdate;
    unsigned int iLastSeenTime;
    float fArmorRating;
    float fArmorBaseFactorSum;
    unsigned int nVisFlags : 4;
    bool bRaceSwitchPending : 1;
    char cSoundCallBackSet;
    bool bTrespassing;
};

// src: PC_PDB_2019 0x140d6e9a0
Actor::Actor(bool abAddToProcessList) {
    ConstructorInitialize(abAddToProcessList);
}
}   // namespace f4m_140d6e9a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
