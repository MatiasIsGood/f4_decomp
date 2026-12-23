// src/f4staging/f4blk_140f70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x140f70350
namespace f4m_140f70350 {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (Actor) and the TESObjectREFR base list seen in the vtable symbols. Names marked "guess" are reasoned.

class BGSKeyword;
class TBO_InstanceData;
class HandleManager;
class TESForm;
class BGSLocation;
struct BSTSmartPointerIntrusiveRefCount;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;   // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR;

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +08
};

class RefrInteraction : public SyncQueueObj
{
public:
    static void EndInteractionFinalize(TESObjectREFR& arRef);

    uint32_t uiUnknown10;                       // +10 meaning unknown
    BSPointerHandle<TESObjectREFR> hTargetRef;  // +14 guess: the reference being interacted with
};

class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                                // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                   // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;        // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;      // +38
    unsigned char cNotifying;                                                        // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& aspInteraction) const;

    TESObjectCELL* pParentCell;                                                    // +B8
    OBJ_REFR data;                                                                 // +C0
    LOADED_REF_DATA* pLoadedData;                                                  // +F0
    BGSInventoryList* pInventoryList;                                              // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                                                     // +108
    unsigned char eModelState;                                                     // +10A
    bool bPredestroyed;                                                            // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pUnknown08;          // +08 meaning unknown
    unsigned char ucUnknown10;  // +10 meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // +08 meaning unknown
    unsigned int uiUnknown0C;  // +0C meaning unknown
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uiFlags;   // name is a guess
};

class AIProcess;
class ActorMover;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e753a0() const;   // AIProcess::GetOccupiedFurniture
};

namespace PowerArmor
{
    void FinalizePowerArmorExit(Actor& arActor);
}

BGSKeyword* FUN_1401e29d0();   // PowerArmor::GetPipboyLightOverrideKeyword

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid reference handle

namespace
{
// src: PC_PDB_2019 0x140f70350
void FurnitureExitHelper(Actor& arActor)
{
    BSPointerHandle<TESObjectREFR> hInteractionRef(DAT_1438cce04);
    BSTSmartPointer<RefrInteraction> spint;
    if (arActor.GetInteraction(spint))
        hInteractionRef = spint->hTargetRef;

    if (arActor.pCurrentProcess && arActor.pCurrentProcess->FUN_140e753a0() == hInteractionRef)
        RefrInteraction::EndInteractionFinalize(arActor);

    BSPointerHandle<TESObjectREFR> hFurniture =
        arActor.pCurrentProcess ? arActor.pCurrentProcess->FUN_140e753a0() : DAT_1438cce04;
    NiPointer<TESObjectREFR> spoccupiedFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hFurniture, spoccupiedFurniture);
    if (spoccupiedFurniture && spoccupiedFurniture->HasKeyword(FUN_1401e29d0(), 0))
        PowerArmor::FinalizePowerArmorExit(arActor);
}
}
}   // namespace f4m_140f70350

// @f4 0x140f707e0
namespace f4m_140f707e0 {
class IMovementMotionDrivenControl;
struct BSTSmartPointerIntrusiveRefCount;
extern char DAT_1465946b8;

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    volatile long uiRefCount;       // 0x08
    virtual void* Slot1();
    virtual void* Slot2();
    virtual IMovementMotionDrivenControl* QueryInterface(const void* aId);
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    T* pPtr;
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

namespace
{
// src: PC_PDB_2019 0x140f707e0
IMovementMotionDrivenControl* GetControlFromActor(const Actor& arActor)
{
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(arActor.QMovementControllerNPC());
    if (spController.pPtr)
        return spController.pPtr->QueryInterface(&DAT_1465946b8);
    return 0;
}
}
}   // namespace f4m_140f707e0

// @f4 0x140f70850
namespace f4m_140f70850 {
// src: PC_PDB_2019 0x140f70850

class BSFixedString;
class NiAVObject;
class bhkNPCollisionObject;

extern const BSFixedString DAT_1458d5248;   // "iGetUpType"
extern const BSFixedString DAT_1458d5430;   // graph bool cleared when the controller has a support body
extern const hkVector4f DAT_143828470;      // zero angular velocity
extern float DAT_1438532b8;

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float fPad;
};

struct hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HKNP_CHARACTER_ON_GROUND = 0,
        HKNP_CHARACTER_JUMPING,
        HKNP_CHARACTER_IN_AIR,
        HKNP_CHARACTER_CLIMBING,
        HKNP_CHARACTER_FLYING,
        HKNP_CHARACTER_SWIMMING,
        HKNP_CHARACTER_USER_STATE_0
    };
};

class bhkCharacterController
{
public:
    void ApplyRotation(const hkQuaternionf& arRotation, bool abImmediate);
    void SetPosition(const NiPoint3A& arPosition);
    bool FUN_141d7fa50(const hkVector4f& arVelocity);   // SetAngularVelocity
    bhkNPCollisionObject* GetSupportBody() const;
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeState);

    hkUint8 pad000[0x304];
    hknpCharacterState::hknpCharacterStateType eWantState;   // 304
    hkUint8 pad308[0x314 - 0x308];
    float fFallStartHeight;                                  // 314
    hkUint8 pad318[0x334 - 0x318];
    hkUint32 uiFlags334;                                     // 334
    hkUint32 uiFlags338;                                     // 338
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& arValue) const;   // +0xa0

    bool FUN_14081d3f0(const BSFixedString& arVariable, bool abValue);   // SetGraphVariable

    void* pad08;
};

class TESRace
{
public:
    bool GetSwims() const { return (uiFlags >> 2) & 1; }

    hkUint8 pad000[0x1d8];
    hkUint32 uiFlags;   // 1D8
};

class ActorState
{
public:
    virtual ~ActorState();

    hkUint32 moveMode : 14;
    hkUint32 flyState : 3;
    hkUint32 lifeState : 4;
    hkUint32 knockState : 4;
    hkUint32 meleeAttackState : 3;
    hkUint32 talkingToPlayer : 1;
    hkUint32 forceRun : 1;
    hkUint32 forceSneak : 1;
    hkUint32 headTracking : 1;
    hkUint32 reanimating : 1;
    hkUint32 rest : 31;
};

class TESObjectREFR
{
public:
    hkUint8 pad000[0x48];
    IAnimationGraphManagerHolder kGraphHolder;   // 48
    hkUint8 pad058[0xb8 - 0x58];
    TESObjectCELL* pParentCell;                  // B8
    NiPoint3A kAngle;                            // C0
    NiPoint3A kLocation;                         // D0
    hkUint8 pad0e0[0x110 - 0xe0];
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;

    hkUint8 pad110[0x128 - 0x110];
    ActorState kState;                           // 128
    hkUint8 pad138[0x418 - 0x138];
    TESRace* pRace;                              // 418
    hkUint8 pad420[0x490 - 0x420];
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace TESObjectREFR_Events
{
    void SendOnPlayerSwimming();
}

class TaskQueueInterface
{
public:
    void QueueActorSetWorldCharController(Actor* __restrict apActor, bhkWorld* apWorld);
};

extern Actor* DAT_1459d6fd0;                 // PlayerCharacter singleton
extern TaskQueueInterface* DAT_145ac64f0;    // TaskQueueInterface singleton

namespace
{
bool GetUpStartImpl(Actor& arActor)
{
    int igetupType;
    arActor.kGraphHolder.GetGraphVariableImpl(DAT_1458d5248, igetupType);
    bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
    bhkCharacterController* pController = arActor.GetCharController();
    if (pController)
    {
        pController->uiFlags334 = 0;
        pController->uiFlags338 = 0;

        float fAngle = -arActor.kAngle.z;
        float fHalfAngle = fAngle * 0.5f;
        float fSin = sinf(fHalfAngle);
        float fCos = cosf(fHalfAngle);
        float afQuat[4] = { 0.0f, 0.0f, fSin, fCos };
        hkQuaternionf rot;
        rot.m_vec.m_quad.m128_f32[0] = afQuat[0];
        rot.m_vec.m_quad.m128_f32[1] = afQuat[1];
        rot.m_vec.m_quad.m128_f32[2] = afQuat[2];
        rot.m_vec.m_quad.m128_f32[3] = afQuat[3];
        pController->ApplyRotation(rot, true);
        pController->SetPosition(arActor.kLocation);

        hknpCharacterState::hknpCharacterStateType eState = hknpCharacterState::HKNP_CHARACTER_IN_AIR;
        if (pWorld)
        {
            bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::kWrite);
            pController->FUN_141d7fa50(DAT_143828470);
            if (pController->GetSupportBody())
                arActor.kGraphHolder.FUN_14081d3f0(DAT_1458d5430, false);
        }
        pController->fFallStartHeight = DAT_1438532b8;
        if (!PowerArmor::QActorInPowerArmor(arActor))
        {
            if (arActor.pRace && arActor.pRace->GetSwims())
            {
                eState = hknpCharacterState::HKNP_CHARACTER_USER_STATE_0;
                pController->SetTrueState(eState);
            }
            else if (igetupType == 2)
            {
                if (&arActor == DAT_1459d6fd0)
                    TESObjectREFR_Events::SendOnPlayerSwimming();
                eState = hknpCharacterState::HKNP_CHARACTER_SWIMMING;
            }
        }
        pController->eWantState = eState;
        DAT_145ac64f0->QueueActorSetWorldCharController(&arActor, pWorld);
    }

    switch (igetupType)
    {
    case 0:
        arActor.kState.reanimating = 1;
        break;
    case 1:
        arActor.kState.knockState = 6;
        break;
    case 2:
        arActor.kState.knockState = 6;
        break;
    }
    return true;
}
}
}   // namespace f4m_140f70850

// @f4 0x140f70c00
namespace f4m_140f70c00 {
class HandleManager;
class TESObjectWEAP;
class TESObjectCELL;
class ExtraDataList;

// src: PC_PDB_2019 (BSStringPool::Entry)
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pool entry of the string; two strings are equal when they share it)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData; // 00
};

// src: PC_PDB_2019 (BSAnimationGraphEventUtils)
namespace BSAnimationGraphEventUtils
{
    // src: PC_PDB_2019 0x14161b6b0
    const BSFixedString& QStateEnterPayload();
    // src: PC_PDB_2019 0x14161b710
    const BSFixedString& QStateExitPayload();
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions start at slot 4a of the primary virtual table; the
// ones before slot 61 are not used here and carry their slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    // src: reasoned name (virtual slot 61, called with false when the player enters the sighted state)
    virtual void SetActorSightedState(bool abState);

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;             // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
// src: modding-community layout (0x10 bytes; the virtual functions before slot 25 are not used here and carry
// their slot number)
class ActorState
{
public:
    virtual ~ActorState();                  // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08();
    virtual void Unk09(); virtual void Unk0a(); virtual void Unk0b(); virtual void Unk0c();
    virtual void Unk0d(); virtual void Unk0e(); virtual void Unk0f(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18();
    virtual void Unk19(); virtual void Unk1a(); virtual void Unk1b(); virtual void Unk1c();
    virtual void Unk1d(); virtual void Unk1e(); virtual void Unk1f(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    // src: reasoned name (virtual slot 25: turns the sighted state of the actor on or off)
    virtual void SetSighted(bool abSighted);

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;           // 00
};

// src: PC_PDB_2019 (TBO_InstanceData, the counted instance data of an object)
// src: modding-community layout (a virtual destructor, then the reference count at 08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its counted instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    T* pObject;                         // 00
    TBO_InstanceData* spInstanceData;   // 08
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140dffd00
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI (PlayerCharacter: its Actor base is at 0)
class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019 0x140eb3790
    BSPointerHandle<Actor> GetAutoAimActorSimple() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer holds a reference when the actor was found)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: reasoned name (the index of the iron sights event among the story events)
extern unsigned int DAT_14374ab60;

// src: PC_PDB_2019 (BGSIronSights, the story event of an actor sighted through iron sights; 0x10 bytes)
class BGSIronSights
{
public:
    // src: PC_PDB_2019 0x1407e7f20
    BGSIronSights(TESObjectREFR* apActor, TESObjectWEAP* apWeapon);

    // src: reasoned name (the index of the iron sights event among the story events)
    static unsigned int QEventIndex() { return DAT_14374ab60; }

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
};

// src: reasoned name (the player as a reference)
extern TESObjectREFR* DAT_1459d6fd0;
// src: reasoned name (the player character singleton)
extern PlayerCharacter* DAT_145aa4388;
// src: reasoned name (the equip index of the weapon in the hands)
extern BGSEquipIndex DAT_1458e2998;

// src: reasoned name (the iron sights event of an actor sighted through the current weapon of the player)
inline BGSIronSights MakeIronSights(Actor* apActor)
{
    BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
    return BGSIronSights(apActor, weapon.pObject);
}

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager
{
public:
    // src: reasoned name (hands a story event to the manager under the index of its event type)
    template <class T>
    unsigned int AddEvent(const T& arEvent)
    {
        return AddEvent(T::QEventIndex(), &arEvent);
    }

protected:
    // src: PC_PDB_2019 0x1407ed840
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEvent);
};

// src: PC_PDB_2019 (BSTSingletonImplicit<BGSStoryEventManager>)
template <class T>
class BSTSingletonImplicit
{
public:
    // src: PC_PDB_2019 0x14038ad70
    static T& QInstance();
};

namespace
{
    void HandleSightedStageChangeEvent(Actor& arActor, const BSFixedString& arPayload);
}

// src: PC_PDB_2019 0x140f70c00
// Entering the sighted state turns the sighted state of the actor on; when the player does it with an auto-aim
// target, the story manager is told that the target was sighted through the current weapon of the player.
// Leaving the state turns it off.
void HandleSightedStageChangeEvent(Actor& arActor, const BSFixedString& arPayload)
{
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload()) {
        arActor.SetSighted(true);
        if (&arActor == DAT_1459d6fd0) {
            arActor.SetActorSightedState(false);
            NiPointer<Actor> spfound(LookupActorByHandle(DAT_145aa4388->GetAutoAimActorSimple()));
            if (spfound) {
                BSScopedHandleRef<Actor> spactor(spfound);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(MakeIronSights(spactor));
            }
        }
    } else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload()) {
        arActor.SetSighted(false);
    }
}
}   // namespace f4m_140f70c00
