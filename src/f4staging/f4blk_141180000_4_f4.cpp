// src/f4staging/f4blk_141180000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1411846b0
namespace f4m_1411846b0 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class CombatController;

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
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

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

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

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


// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (the weapon state is three bits at bit 1 of the second flag word)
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

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128, pCombatController at 328)

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140daf800 (Actor::IsPathing)
    bool FUN_140daf800() const;
    // src: PC_PDB_2019 0x140e00a20
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;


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
    void* pCurrentProcess;                  // 300
    void* pActorMover;                      // 308
    void* pSpeakingAnimArchType;            // 310
    void* spMovementController;             // 318
    void* pInitialPackage;                  // 320
    CombatController* pCombatController;          // 328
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
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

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

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the behavior tree data of a combat controller; the count of its entries at 98)
struct CombatBehaviorTreeData
{
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint32_t uiCount;                   // 98
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the behavior tree data at 40, the attacker handle at 68, the combat state at 78 and the
// cached attacker pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatBehaviorTreeData* pTreeData;  // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint32_t eState;                    // 78
    uint32_t unk7c;                     // 7c
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (CombatBehaviorTreeNode)
// src: reasoned layout (its name getter in virtual slot 1)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
};

class ConditionalChildSelector;

// src: PC_PDB_2019 (CombatBehaviorDynamicSelector<ConditionalChildSelector>)
template <class T>
class CombatBehaviorDynamicSelector
{
public:
    // src: PC_PDB_2019 0x141187ef0
    static const CombatBehaviorTreeNode* GetSelectedNode();
};

// src: PC_PDB_2019 (the default equip index)
extern BGSEquipIndex DAT_1436e000c;

// src: PC_PDB_2019 (searchLinkName, the function-local name of the search link node, and its guard bits)
extern BSFixedString DAT_145ad9d00;
extern unsigned int DAT_145ad9d08;
// src: PC_PDB_2019 (the exit function that destroys searchLinkName)
void __cdecl DAT_142bece20();

// src: PC_PDB_2019 0x1411846b0
bool CheckShouldSearch(Actor* apActor)
{
    bool bResult = false;
    CombatController* pController = apActor->pCombatController;
    if (pController && pController->pTreeData->uiCount > 0) {
        const CombatBehaviorTreeNode* pNode = CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode();
        if (!(DAT_145ad9d08 & 1)) {
            DAT_145ad9d08 |= 1;
            ::new (&DAT_145ad9d00) BSFixedString("Search Link");
            atexit(DAT_142bece20);
        }
        if (pNode && !(pNode->GetName() == DAT_145ad9d00)) {
            CombatHandlePtr<Actor> spattacker(pController->GetAttacker());
            if (pController->eState != 3) {
                Actor* pAttacker = spattacker.GetPointer();
                if (!pAttacker->FUN_140daf800() && !pAttacker->IsAttacking(DAT_1436e000c))
                    bResult = true;
            }
        } else {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411846b0

// @f4 0x141184b80
namespace f4m_141184b80 {
// Movement combat behavior tree, virtual function slot 0: builds the movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    BSFixedString& FUN_141b41fc0(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

enum FLY_STATE { FLY_STATE_0 };

class ActorState {
public:
    virtual void Unk00();
    FLY_STATE DAT_1404ddf90() const;
};
class ActorForm {
public:
    virtual void Unk00();
};
class Actor : public ActorForm, public ActorState {
public:
    bool DAT_140acca00() const;
    bool FUN_140d71c70() const;
    bool FUN_140d89c60() const;
};
class CombatState {
public:
    bool FUN_14108e3a0() const;
    bool FUN_14108e4d0() const;
};
class CombatInventory {
public:
    float DAT_1408c3f30() const;
};
class CombatController {
public:
    bool FUN_1408a0b00(Actor* actor) const;
};
class GameSettingCollection;
template <class C> class SettingT;

class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2 };
};

bool FUN_1411846b0(Actor* actor);
bool FUN_141184830(Actor* actor);
bool FUN_141184b20(Actor* actor);
float DAT_141142170(SettingT<GameSettingCollection>* setting);
extern SettingT<GameSettingCollection> DAT_14371cfb0;
extern float DAT_14371ea70;
extern BSFixedString DAT_145ad9ca8;

class CombatBehaviorTreeNode_FUN_1410cb900;
void FUN_1410cb9e0(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorMovementIdle;
class CombatBehaviorTrackTarget;
class CombatBehaviorAcquireResource;
class CombatBehaviorSequence;
class CombatBehaviorParallel;
class CombatBehaviorRepeat;
class CombatBehaviorIdle;
class CombatBehaviorWaitForCondition;
class ConditionalChildSelector;
template <class S> class CombatBehaviorDynamicSelector;
template <class A, class B> class CombatBehaviorComposite;
struct OpNot;
struct OpOr;
struct OpNotEquals;
struct OpGreaterThan;

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& FUN_1410c9430(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& FUN_1410c94c0(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* FUN_1410c94f0() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void FUN_1410c96b0(CombatBehaviorTree* tree, TreeNode* root) throw();
TreeNode* FUN_1410c95f0(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B>
inline NodeHolder CreateHeld2(const A& arg1, B arg2) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(arg1, arg2));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.FUN_141b41fc0(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

typedef CombatBehaviorTree::CombatBehaviorAttacker Attacker;
typedef SettingT<GameSettingCollection> GameSetting;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorFunc;
typedef CombatBehaviorExpression<ActorFunc> ActorTest;
typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateFunc;
typedef CombatBehaviorExpression<StateFunc> StateTest;
typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyStateFunc;
typedef CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpNotEquals> FlyStateNotOp;
typedef CombatBehaviorExpression<FlyStateNotOp> FlyStateNot;
typedef CombatBehaviorBinaryExpression<ActorFunc, FlyStateNot, OpOr> FlightOp;
typedef CombatBehaviorExpression<FlightOp> FlightTest;
typedef CombatBehaviorBinaryExpression<StateFunc, ActorTest, OpOr> FleeOp;
typedef CombatBehaviorExpression<FleeOp> FleeTest;
typedef CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> InventoryFunc;
typedef CombatBehaviorBinaryExpression<InventoryFunc, float, OpGreaterThan> RangeOp;
typedef CombatBehaviorExpression<RangeOp> RangeTest;
typedef CombatBehaviorFunc1<bool (*)(Actor*), Attacker> AttackerBoolFunc;
typedef CombatBehaviorExpression<AttackerBoolFunc> AttackerBool;
typedef CombatBehaviorUnaryExpression<AttackerBoolFunc, OpNot> NotAttackerOp;
typedef CombatBehaviorExpression<NotAttackerOp> NotAttacker;
typedef CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor*) const, Attacker> ControllerFunc;
typedef CombatBehaviorUnaryExpression<ControllerFunc, OpNot> NotControllerOp;
typedef CombatBehaviorExpression<NotControllerOp> NotController;
typedef CombatBehaviorUnaryExpression<ActorFunc, OpNot> NotActorOp;
typedef CombatBehaviorExpression<NotActorOp> NotActor;
typedef CombatBehaviorFunc1<float (*)(GameSetting*), GameSetting*> SettingFunc;
typedef CombatBehaviorExpression<SettingFunc> SettingFloat;
typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> IdleTrackTarget;

inline NotActor NotActorCall(bool (Actor::*func)() const) {
    return NotActorOp(ActorFunc(func));
}

inline FleeTest StateOrActor(bool (CombatState::*state)() const, bool (Actor::*actor)() const) {
    return FleeOp(StateFunc(state), ActorFunc(actor));
}

inline FlightTest ActorOrFlyStateNot(bool (Actor::*actor)() const, FLY_STATE (ActorState::*getter)() const, FLY_STATE state) {
    return FlightOp(ActorFunc(actor), FlyStateNotOp(FlyStateFunc(getter), state));
}

inline AttackerBool AttackerTest(bool (*func)(Actor*)) {
    return AttackerBoolFunc(func);
}

inline NotAttacker NotAttackerTest(bool (*func)(Actor*)) {
    return NotAttackerOp(AttackerBoolFunc(func));
}

inline NotController NotControllerCall(bool (CombatController::*func)(Actor*) const) {
    return NotControllerOp(ControllerFunc(func));
}

inline StateTest StateCall(bool (CombatState::*func)() const) {
    return StateFunc(func);
}

inline RangeTest InventoryGreater(float (CombatInventory::*func)() const, float value) {
    return RangeOp(InventoryFunc(func), value);
}

inline SettingFloat SettingValue(float (*func)(GameSetting*), GameSetting* setting) {
    return SettingFunc(func, setting);
}

template <class T, class A>
inline NodeHolder CreateHeldRef1(const A& arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

void FUN_141184b80(CombatBehaviorTree* tree) {
    float rangedDistance = DAT_14371ea70;
    FUN_1410c96b0(tree,
        TreeBuilder("Movement Sequence", CreateObject<CombatBehaviorSequence>()).FUN_1410c94c0(
            TreeBuilder("Initial Movement Delay", CreateHeldRef1<CombatBehaviorIdle, SettingFloat>(SettingValue(DAT_141142170, &DAT_14371cfb0))).FUN_1410c9430(
                CreateValueNode<CombatBehaviorWaitForCondition, unsigned int, NotAttacker>("Wait for Equip", NotAttackerTest(FUN_141184b20), CreateObject<CombatBehaviorWaitForCondition>())).FUN_1410c9430(
                TreeBuilder("Movement Parallel", CreateObject<CombatBehaviorParallel>()).FUN_1410c94c0(
                    TreeBuilder("Check Unreachable Target Link", FUN_1410c95f0("CheckUnreachableTarget")).FUN_1410c9430(
                        TreeBuilder("Movement Request Link", FUN_1410c95f0("MovementRequest"))).FUN_1410c9430(
                        TreeBuilder("Acquire Object Link", FUN_1410c95f0("AcquireObject"))).FUN_1410c9430(
                        TreeBuilder("Acquire Movement Resource", CreateHeld2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(DAT_145ad9ca8, CombatBehaviorResource::PRIORITY_2)).FUN_1410c94c0(
                            TreeBuilder("Movement Repeat", CreateObject<CombatBehaviorRepeat>()).FUN_1410c94c0(
                                TreeBuilder("!Movement Selector", CreateHeld1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(0.25f)).FUN_1410c94c0(
                                    CreateValueNode<IdleTrackTarget, unsigned int, NotActor>("Cannot Move ", NotActorCall(&Actor::FUN_140d89c60), CreateHeld1<IdleTrackTarget, float>(10000.0f)).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, FlightTest>("Flight Link", ActorOrFlyStateNot(&Actor::FUN_140d71c70, &ActorState::DAT_1404ddf90, FLY_STATE_0), FUN_1410c95f0("Flight"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, AttackerBool>("Find Valid Location Link", AttackerTest(FUN_141184830), FUN_1410c95f0("FindValidLocation"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, NotController>("Return to Combat Area Link", NotControllerCall(&CombatController::FUN_1408a0b00), FUN_1410c95f0("ReturnToCombatArea"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, FleeTest>("Flee Link", StateOrActor(&CombatState::FUN_14108e3a0, &Actor::DAT_140acca00), FUN_1410c95f0("Flee"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, StateTest>("Hide Link", StateCall(&CombatState::FUN_14108e4d0), FUN_1410c95f0("Hide"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, AttackerBool>("Search Link", AttackerTest(FUN_1411846b0), FUN_1410c95f0("Search"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, RangeTest>("Ranged Movement Link", InventoryGreater(&CombatInventory::DAT_1408c3f30, rangedDistance), FUN_1410c95f0("RangedMovement"))).FUN_1410c9430(
                                        CreateValueNode<TreeNode, unsigned int, int>("Close Movement Link", 1, FUN_1410c95f0("CloseMovement")))))))
                    .FUN_1410c9430(
                        TreeBuilder("Avoid Threat Link", FUN_1410c95f0("AvoidThreat"))))))
        .FUN_1410c94f0());
}
}   // namespace f4m_141184b80
