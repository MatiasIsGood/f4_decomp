// src/f4staging/f4blk_140d80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d8fc20
namespace f4m_140d8fc20 {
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

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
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
    virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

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
    void* spExtraList;             // 100
    uint64_t unk108;                        // 108

};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESFurniture)
class TESFurniture
{
public:
    // src: PC_PDB_2019 0x140315370
    static bool CanUseForCombat(const TESObjectREFR& arRef);
};

class Actor;

// src: reasoned name (what the equipped-item visitor in CanBeDisarmed captures: the actor and its result)
struct CanBeDisarmedCaptures
{
    const Actor* pActor;        // 00
    bool* pbValid;              // 08
};

// src: reasoned name (the visitor object handed to ForEachEquippedItem; it refers to its captures)
struct CanBeDisarmedVisitor
{
    CanBeDisarmedCaptures* pCaptures;       // 00
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e753a0 (AIProcess::GetOccupiedFurniture)
    BSPointerHandle<TESObjectREFR> FUN_140e753a0() const;
    // src: PC_PDB_2019 0x140dd7d30 (AIProcess::ForEachEquippedItem, the instance for the CanBeDisarmed visitor)
    int FUN_140dd7d30(unsigned char aucSlotMask, const CanBeDisarmedVisitor& arVisitor) const;
};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
// src: modding-community layout (IsInvulnerable in virtual slot 4)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual bool IsInvulnerable() const;

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: PC_PDB_2019 (WEAPON_STATE)
// src: modding-community layout (the values; only the one tested here is named)
enum WEAPON_STATE
{
    WEAPON_STATE_DRAWN = 3
};

// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (the weapon state is three bits at bit 1 of the second flag word)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (the weapon state bits read as the enumeration)
    WEAPON_STATE GetWeaponState() const { return (WEAPON_STATE)((uiFlags2 >> 1) & 7); }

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

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128, pCurrentProcess at 300,
// uiFlags at 43c)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool CanBeDisarmed() const;

    // src: reasoned name (bit 18 of the actor flags keeps the actor from being disarmed)
    bool GetNoDisarm() const { return ((uiFlags >> 18) & 1) != 0; }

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
    float EditorLocCoord[3];                // 2d8
    float EditorLocRot[3];                  // 2e4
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
    uint32_t hDialogueItemTarget;           // 37c
    uint32_t hCurrentCombatTarget;          // 380
    uint32_t hMyKiller;                     // 384
    float fCheckMyDeadBodyTimer;            // 388
    float fVoiceTimer;                      // 38c
    float fVoiceLengthTotal;                // 390
    float fUnderWaterTimer;                 // 394
    int32_t iThiefCrimeStamp;               // 398
    int32_t iActionValue;                   // 39c
    float fTimeronAction;                   // 3a0
    uint32_t fCalculateVendorFactionTimer;  // 3a4
    uint32_t iIntimidateBribeDayStamp;      // 3a8
    float fEquippedWeight;                  // 3ac
    void* AddedSpellsData;                  // 3b0  BSTSmallArray<SpellItem *,1>
    void* AddedSpellsSize;                  // 3b8
    void* AddedSpellsInline;                // 3c0
    void* pMagicCastersA[4];                // 3c8
    void* pSelectedSpell[4];                // 3e8
    void* pCastPowerItems;                  // 408
    TESForm* pSelectedPower;                // 410
    void* pRace;                            // 418
    void* pPerks;                           // 420
    void* spBiped;                          // 428
    uint32_t AddingToOrRemovingFromScene;   // 430  BSNonReentrantSpinLock
    uint32_t PerkArrayLockWriter;           // 434  BSReadWriteLock
    uint32_t PerkArrayLockCount;            // 438
    uint32_t uiFlags;                       // 43c
};

// src: PC_PDB_2019 0x140d8fc20
bool Actor::CanBeDisarmed() const
{
    bool bvalid = false;

    // An actor that cannot be hurt, is marked never to be disarmed, has no process or has no weapon out keeps it.
    // Q14: the two protections are merged into one bool through ?:; testing them directly in the condition, or
    // merging them with ||, tests the flag bit without first turning it into a bool.
    const bool bprotected = IsInvulnerable() ? true : GetNoDisarm();
    if (!bprotected && pCurrentProcess && GetWeaponState() >= WEAPON_STATE_DRAWN) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(pCurrentProcess->FUN_140e753a0()));

        // Sitting in furniture that allows combat keeps the weapon; otherwise look at the equipped items.
        if (!spfurniture || !TESFurniture::CanUseForCombat(*spfurniture)) {
            CanBeDisarmedCaptures captures = { this, &bvalid };
            CanBeDisarmedVisitor visitor = { &captures };
            pCurrentProcess->FUN_140dd7d30(0x2b, visitor);
        }
    }
    return bvalid;
}
}   // namespace f4m_140d8fc20
