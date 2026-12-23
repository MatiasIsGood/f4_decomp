// src/f4staging/f4blk_140dc0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140dc1460
namespace f4m_140dc1460 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}
    // A handle of a derived class (an actor) stands for the same object as a handle of its base (a reference).
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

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

    // src: reasoned name (form type 41 is a placed actor)
    bool IsActor() const { return formType == 0x41; }

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// each one not used here carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (virtual slot c0)
    // src: modding-community layout (the parameter name)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5();

    // src: PC_PDB_2019 0x14040f620 (the distance to another reference; both options are off here)
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool, bool) const;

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
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the block's last 8 bytes
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (holds the reference a handle lookup adds and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (the process levels: an actor without a process has none, 0 is the high process)
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0
};

// src: PC_PDB_2019 (AIProcess)
// src: reasoned layout (the process level is the byte at df, which Actor::GetProcessLevel at 0x140db8920 reads;
// the members before it are not used here)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e738e0
    bool IsRunningRunOnce() const;
    // src: PC_PDB_2019 0x140e2a230 (AIProcess::GetIdleTarget, a name not bound to its address yet)
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;

    uint64_t unk00;                 // 00
    uint64_t unk08;                 // 08
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint32_t unkd8;                         // d8
    uint16_t unkdc;                         // dc
    uint8_t unkde;                          // de
    uint8_t cProcessLevel;                  // df  PROCESS_TYPE
};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
class ActorState
{
public:
    virtual ~ActorState();

    uint32_t uiFlags1;                      // 08
    uint32_t uiFlags2;                      // 0c
};

// src: PC_PDB_2019 (BSTEventSource<...>, 0x58 bytes; its members are not used here)
struct ActorEventSource
{
    void* pSinks;                           // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
};

// src: PC_PDB_2019 (ActorValueStorage, 0x38 bytes; its members are not used here)
struct ActorValueStorage
{
    void* pBaseValues;                      // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    void* pModifiers;                       // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    // src: reasoned name (the priority this function asks with)
    DETECTION_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128, pCurrentProcess at 300,
// hCurrentCombatTarget at 380)
// src: modding-community layout (its own virtual functions start at slot c6 of the primary virtual table; each one
// not used here carries its slot number)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void Virtualc6(); virtual void Virtualc7(); virtual void Virtualc8(); virtual void Virtualc9();
    virtual void Virtualca(); virtual void Virtualcb(); virtual void Virtualcc(); virtual void Virtualcd();
    virtual void Virtualce(); virtual void Virtualcf(); virtual void Virtuald0(); virtual void Virtuald1();
    virtual void Virtuald2(); virtual void Virtuald3(); virtual void Virtuald4(); virtual void Virtuald5();
    virtual void Virtuald6(); virtual void Virtuald7(); virtual void Virtuald8(); virtual void Virtuald9();
    virtual void Virtualda(); virtual void Virtualdb(); virtual void Virtualdc(); virtual void Virtualdd();
    virtual void Virtualde(); virtual void Virtualdf(); virtual void Virtuale0(); virtual void Virtuale1();
    virtual void Virtuale2(); virtual void Virtuale3(); virtual void Virtuale4(); virtual void Virtuale5();
    virtual void Virtuale6(); virtual void Virtuale7(); virtual void Virtuale8(); virtual void Virtuale9();
    virtual void Virtualea(); virtual void Virtualeb(); virtual void Virtualec(); virtual void Virtualed();
    virtual void Virtualee(); virtual void Virtualef(); virtual void Virtualf0(); virtual void Virtualf1();
    virtual void Virtualf2(); virtual void Virtualf3(); virtual void Virtualf4(); virtual void Virtualf5();
    virtual void Virtualf6(); virtual void Virtualf7(); virtual void Virtualf8(); virtual void Virtualf9();
    virtual void Virtualfa(); virtual void Virtualfb(); virtual void Virtualfc(); virtual void Virtualfd();
    // src: reasoned name (virtual slot fe: true while the actor has a combat controller whose flag at 18c is clear)
    virtual bool IsInCombat() const;

    // src: PC_PDB_2019 0x140d97220
    bool IsFleeing();
    // src: PC_PDB_2019 0x140daa460
    bool RequestLOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    // src: PC_PDB_2019 0x140db86e0
    bool GetMoving() const;

    // src: reasoned name (the inline form of Actor::GetProcessLevel at 0x140db8920: the level of the current
    // process, none without one)
    PROCESS_TYPE GetCurrentProcessLevel() const
    {
        return pCurrentProcess ? (PROCESS_TYPE)pCurrentProcess->cProcessLevel : PROCESS_TYPE_NONE;
    }

    // src: reasoned name (the combat target while fighting, unless a run-once package runs and the actor is not
    // fleeing; otherwise the target of the current idle)
    BSPointerHandle<TESObjectREFR> GetCombatOrIdleTarget()
    {
        if (IsInCombat() && (!pCurrentProcess->IsRunningRunOnce() || IsFleeing()))
            return hCurrentCombatTarget;
        return pCurrentProcess->FUN_140e2a230();
    }

protected:
    float ComputeTargetDesirability(TESObjectREFR* apRef);

public:
    // src: PC_PDB_2019 (Actor base sub-objects: six event sinks, the animation channel functor, four event sources)
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationEventSink;      // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdate;       // 168  IPostAnimationChannelUpdateFunctor
    ActorEventSource movementMessageSource; // 170  BSTEventSource<MovementMessageUpdateRequestImmediate>
    ActorEventSource perkValueChangedSource;    // 1c8  BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    ActorEventSource perkEntryUpdatedSource;    // 220  BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    ActorEventSource actorCPMSource;        // 278  BSTEventSource<ActorCPMEvent>
    // src: PC_PDB_2019 (the members of Actor from 2d0 on, with simplified types)
    uint32_t m_uFlags;                      // 2d0
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8
    AIProcess* pCurrentProcess;             // 300
    void* pActorMover;                      // 308
    void* pSpeakingAnimArchType;            // 310
    void* spMovementController;             // 318
    void* pInitialPackage;                  // 320
    void* pCombatController;                // 328
    void* pVendorFaction;                   // 330
    ActorValueStorage AVStorage;            // 338
    void* pExclusiveBranch;                 // 370
    uint32_t eCriticalStage;                // 378
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;     // 37c
    BSPointerHandle<Actor> hCurrentCombatTarget;            // 380
};

// src: PC_PDB_2019 0x14371b0b8 (the distance at which a reference rates 1; at 1000 units it rates 0)
extern SettingT<GameSettingCollection> fAIBestHeadTrackDistance;
// src: PC_PDB_2019 0x14371b118 (the factor for the reference the actor is already after)
extern SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod;

// src: PC_PDB_2019 0x140dc1460
float Actor::ComputeTargetDesirability(TESObjectREFR* apRef)
{
    // Q14: one return of the result for both outcomes; leaving early with return 0.0f compiles to the same
    // instructions with the divisor in xmm1 instead of xmm0.
    float fDesirability = 0.0f;

    // Only an actor in high process rates the references around it.
    // Q14: the level is read through the inline getter, which answers PROCESS_TYPE_NONE without a process;
    // testing the level byte of the process directly compiles to a byte compare instead of loading the level.
    if (apRef && GetCurrentProcessLevel() == PROCESS_TYPE_HIGH) {
        // The reference this actor is already after.
        // Q14: the handle is picked by an inline helper and kept in a named local. Picked in the body (if/else or
        // ?:) it changes the frame and the register saves; handed to the lookup as a temporary, the pointer is
        // zeroed before the handle is picked instead of after it.
        const BSPointerHandle<TESObjectREFR> htarget = GetCombatOrIdleTarget();
        BSScopedHandleRef<TESObjectREFR> sptargetRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptargetRef);

        // Nearer is better; an actor out of sight, or this actor on the move, halves it.
        Actor* pActor = apRef->IsActor() ? static_cast<Actor*>(apRef) : 0;
        const float fDistance = apRef->GetDistanceFromReference(this, false, false);
        bool bLOS = true;
        if (pActor)
            bLOS = RequestLOS(pActor, DETECTION_PRIORITY_3);
        fDesirability = (1000.0f - fDistance) / (1000.0f - fAIBestHeadTrackDistance.uValue.f);
        if (!bLOS || GetMoving())
            fDesirability *= 0.5f;

        // A dead reference is worth half as much.
        if (apRef->IsDead(false))
            fDesirability *= 0.5f;

        // The reference the actor is already after, when it is an actor, is scaled by its own setting.
        if (apRef == sptargetRef && pActor)
            fDesirability *= fAIActorPackTargetHeadTrackMod.uValue.f;
    }
    return fDesirability;
}
}   // namespace f4m_140dc1460
