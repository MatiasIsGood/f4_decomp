// src/f4staging/f4blk_140d80000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d892e0
namespace f4m_140d892e0 {
class Actor;
class BGSScene;
class TESFaction;

enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_TYPE_3 = 3
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle();
    BSPointerHandle(const BSPointerHandle& other);
};

class ActorMover
{
public:
    void ClearLookAtTarget();
};

class TESPackage
{
public:
    bool IsInterruptPackage();

    uint8_t pad00[0x24];
    int8_t cProcedureType;  // +0x24

    int GetProcedureType() const { return cProcedureType; }
    uint8_t pad25[0xe0 - 0x25];
    int32_t iRunCount;      // +0xe0
};

class Crime
{
public:
    void AddtoActorKnowList(BSPointerHandle<Actor> actor);

    uint32_t pad00;
    uint32_t uCrimeType;       // +0x04
    uint8_t pad08[8];
    bool bReported;            // +0x10
    uint8_t pad11[0x60 - 0x11];
    TESFaction* pFaction;      // +0x60
    uint8_t pad68[0x74 - 0x68];
    bool bWitnessed;           // +0x74
};

class ExtraDataList
{
public:
    BSSimpleList<Crime*>* GetPlayerCrimeList();
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

class AIProcess
{
public:
    void ClearMountDismountTimer();
    void ClearRunOncePackage(Actor& actor);
    void CallforHelp(Actor* actor, Crime* crime);
    void ClearCurrentPackage(Actor& actor);
    void LoadPackageFromExtraData(Actor* actor);
    bool CheckforNewPackage(Actor* actor, bool abForce);

    PROCESS_TYPE GetProcessLevel() const { return static_cast<PROCESS_TYPE>(cProcessLevel); }

    uint8_t pad00[0x20];
    TESPackage* pCurrentPackage;  // +0x20
    uint8_t pad28[0xdf - 0x28];
    uint8_t cProcessLevel;        // +0xdf
};

class TESObjectREFR
{
public:
    virtual void Virtual000();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void SetupPackage(bool abForce);
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual void Virtual089();
    virtual void Virtual090();
    virtual void Virtual091();
    virtual BGSScene* GetCurrentScene() const;
    virtual void Virtual093();
    virtual void Virtual094();
    virtual void Virtual095();
    virtual void Virtual096();
    virtual void Virtual097();
    virtual void Virtual098();
    virtual void Virtual099();
    virtual void Virtual100();
    virtual void Virtual101();
    virtual void Virtual102();
    virtual void Virtual103();
    virtual void Virtual104();
    virtual void Virtual105();
    virtual void Virtual106();
    virtual void Virtual107();
    virtual void Virtual108();
    virtual void Virtual109();
    virtual void Virtual110();
    virtual void Virtual111();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void Virtual114();
    virtual void Virtual115();
    virtual void Virtual116();
    virtual void Virtual117();
    virtual void Virtual118();
    virtual void Virtual119();
    virtual void Virtual120();
    virtual void Virtual121();
    virtual void Virtual122();
    virtual void Virtual123();
    virtual void Virtual124();
    virtual void Virtual125();
    virtual void Virtual126();
    virtual void Virtual127();
    virtual void Virtual128();
    virtual void Virtual129();
    virtual void Virtual130();
    virtual void Virtual131();
    virtual void Virtual132();
    virtual void Virtual133();
    virtual void Virtual134();
    virtual void Virtual135();
    virtual void Virtual136();
    virtual void Virtual137();
    virtual void Virtual138();
    virtual void Virtual139();
    virtual void Virtual140();
    virtual void Virtual141();
    virtual void Virtual142();
    virtual void Virtual143();
    virtual void Virtual144();
    virtual void Virtual145();
    virtual void Virtual146();
    virtual void Virtual147();
    virtual void Virtual148();
    virtual void Virtual149();
    virtual void Virtual150();
    virtual void Virtual151();
    virtual void Virtual152();
    virtual void Virtual153();
    virtual void Virtual154();
    virtual void Virtual155();
    virtual void Virtual156();
    virtual void Virtual157();
    virtual void Virtual158();
    virtual void Virtual159();
    virtual void Virtual160();
    virtual void Virtual161();
    virtual void Virtual162();
    virtual void Virtual163();
    virtual void Virtual164();
    virtual void Virtual165();
    virtual void Virtual166();
    virtual void Virtual167();
    virtual void Virtual168();
    virtual void Virtual169();
    virtual void Virtual170();
    virtual void Virtual171();
    virtual void Virtual172();
    virtual void Virtual173();
    virtual void Virtual174();
    virtual void Virtual175();
    virtual void Virtual176();
    virtual void Virtual177();
    virtual void Virtual178();
    virtual void Virtual179();
    virtual void Virtual180();
    virtual void Virtual181();
    virtual void Virtual182();
    virtual void Virtual183();
    virtual void Virtual184();
    virtual void Virtual185();
    virtual void Virtual186();
    virtual void Virtual187();
    virtual void Virtual188();
    virtual void Virtual189();
    virtual void Virtual190();
    virtual void Virtual191();
    virtual void Virtual192();
    virtual void Virtual193();
    virtual void Virtual194();
    virtual void Virtual195();
    virtual void Virtual196();
    virtual void Virtual197();
    virtual void Virtual198();
    virtual void Virtual199();
    virtual void Virtual200();
    virtual void Virtual201();
    virtual void Virtual202();
    virtual void Virtual203();
    virtual void Virtual204();
    virtual void Virtual205();
    virtual void Virtual206();
    virtual void Virtual207();
    virtual void Virtual208();
    virtual void Virtual209();
    virtual void Virtual210();
    virtual void Virtual211();
    virtual void Virtual212();
    virtual void Virtual213();
    virtual void Virtual214();
    virtual void Virtual215();
    virtual void Virtual216();
    virtual void Virtual217();
    virtual void Virtual218();
    virtual void Virtual219();
    virtual void Virtual220();
    virtual void Virtual221();
    virtual void Virtual222();
    virtual void Virtual223();
    virtual void Virtual224();
    virtual void Virtual225();
    virtual void Virtual226();
    virtual void Virtual227();
    virtual void Virtual228();
    virtual void Virtual229();
    virtual void Virtual230();
    virtual void Virtual231();
    virtual void Virtual232();
    virtual void Virtual233();
    virtual void Virtual234();
    virtual void Virtual235();
    virtual void Virtual236();
    virtual void Virtual237();
    virtual void Virtual238();
    virtual void Virtual239();
    virtual void Virtual240();
    virtual void Virtual241();
    virtual void Virtual242();
    virtual void Virtual243();
    virtual void Virtual244();
    virtual void Virtual245();
    virtual void ResetInterruptState();

    void ReenableInputForPlayer();

    uint8_t pad08[0x100 - 8];
    ExtraDataList* pExtraList;  // +0x100
};

class Actor : public TESObjectREFR
{
public:
    bool IsInCombatWithActor(Actor* actor) const;
    bool IsInActiveCombat() const;
    ActorMover* GetCurrentActorMover() const;
    TESFaction* GetCrimeTrackingFaction() const;
    BSPointerHandle<Actor> GetActorHandle();
    void AddCrimeTrackingFactionCrimeGold(Crime* crime);
    void EndInterruptPackage(bool abKeepScenePackage);

    uint8_t pad108[0x300 - 0x108];
    AIProcess* currentProcess;  // +0x300
    uint8_t pad308[0x43c - 0x308];
    PROCESS_TYPE GetProcessLevel() const
    {
        return currentProcess ? currentProcess->GetProcessLevel() : PROCESS_TYPE_NONE;
    }
    bool GetBoolBit7() const { return (boolBits >> 7) & 1; }
    bool GetBoolFlag13() const { return (boolFlags >> 13) & 1; }

    uint32_t boolBits;   // +0x43c
    uint32_t boolFlags;  // +0x440
};

class PlayerCharacter : public Actor
{
public:
    void SetAIControlledPackage(bool abAIControlled);

    uint8_t pad448[0x9f8 - 0x448];
    TESPackage* pInterruptedPackage;  // +0x9f8
};

class BGSScene
{
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* ref, ACTOR_ACTION_TYPE action, bool abForce);
};

struct ProcessListsFlags
{
    uint8_t pad00[0x100d];
    bool bPackagesFrozen;  // +0x100d
};

TESPackage* FUN_140e72bb0(AIProcess* process);
void SetByteBitAtDEMask8(unsigned char* bits, bool abSet);

extern PlayerCharacter* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern ProcessListsFlags* DAT_1458cf080;

// Sets the thread's memory context for the scope.
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = savedContext; }

    uint32_t savedContext;
};

// src: PC_PDB_2019 0x140d892e0
void Actor::EndInterruptPackage(bool abKeepScenePackage)
{
    ScopedMemoryContext memoryContext(0x6d);
    boolBits &= ~8u;
    if (GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH && GetProcessLevel() >= PROCESS_TYPE_HIGH)
        currentProcess->ClearMountDismountTimer();
    if (currentProcess)
    {
        if (!abKeepScenePackage)
            ResetInterruptState();
        if (!GetBoolBit7() || IsInCombatWithActor(DAT_145aa4388) || GetBoolFlag13())
        {
            if (currentProcess)
                SetByteBitAtDEMask8(reinterpret_cast<unsigned char*>(currentProcess), false);
        }
        TESPackage* package = currentProcess->pCurrentPackage;
        if (package == DAT_145aa4388->pInterruptedPackage)
            DAT_145aa4388->pInterruptedPackage = NULL;
        if (!IsInActiveCombat())
            GetCurrentActorMover()->ClearLookAtTarget();
        TESPackage* runOncePackage = FUN_140e72bb0(currentProcess);
        if (runOncePackage && !(abKeepScenePackage && runOncePackage->cProcedureType == 0x1c))
        {
            switch (runOncePackage->GetProcedureType())
            {
            case 0x1a:
            case 0x27:
                break;
            default:
                currentProcess->ClearRunOncePackage(*this);
                break;
            }
        }
        if (package && package->IsInterruptPackage())
        {
            int type = package->GetProcedureType();
            if (type == 0x17)
            {
                --package->iRunCount;
            }
            else if (type == 0x22)
            {
                BSSimpleList<Crime*>* node = pExtraList->GetPlayerCrimeList();
                TESFaction* faction = GetCrimeTrackingFaction();
                for (; node && node->m_item; node = node->m_pkNext)
                {
                    Crime* crime = node->m_item;
                    if (crime->uCrimeType <= 1 && crime->pFaction == faction && !crime->bReported)
                    {
                        crime->AddtoActorKnowList(GetActorHandle());
                        crime->bWitnessed = true;
                        AddCrimeTrackingFactionCrimeGold(crime);
                        if (faction)
                            currentProcess->CallforHelp(this, crime);
                        crime->bReported = true;
                        break;
                    }
                }
            }
            else if (type == 0x25 || type == 0x26)
            {
                if (this == DAT_1459d6fd0)
                {
                    DAT_145aa4388->ReenableInputForPlayer();
                    DAT_145aa4388->SetAIControlledPackage(false);
                }
            }
            SetupPackage(false);
            currentProcess->ClearCurrentPackage(*this);
            currentProcess->LoadPackageFromExtraData(this);
            if (!currentProcess->pCurrentPackage && !DAT_1458cf080->bPackagesFrozen)
                currentProcess->CheckforNewPackage(this, false);
            if (type == 0x18)
            {
                BGSScene* scene = GetCurrentScene();
                if (scene)
                    scene->EvaluateOutsideActorAction(this, ACTOR_ACTION_TYPE_3, true);
            }
        }
    }
}
}   // namespace f4m_140d892e0

// @f4 0x140d895e0
namespace f4m_140d895e0 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct UnknownD895E0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    UnknownD895E0SinkArray sinks;
    UnknownD895E0SinkArray pendingRegisters;
    UnknownD895E0SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: PC_PDB_2019 TESObjectREFR::GetWorldspace
    TESWorldSpace* GetWorldspace();
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // AIProcess::GetIdleTarget per PC_PDB_2019 0x140e2a230 (not in the symbol map); returns the handle at 0xbc.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e2a230();
};

class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;

// A character; form type 0x41.  src: PC_PDB_2019 (Actor layout)
class Actor : public TESObjectREFR {
public:
    bool PathFindImmediate();

    // The bases and fields from 0x110 to 0x300 are not used here.
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// Whether an actor in combat must path at once: its target is in another worldspace or cell.
// src: PC_PDB_2019 0x140d895e0
bool Actor::PathFindImmediate()
{
    bool bResult = false;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarg(pCurrentProcess->FUN_140e2a230());
    if (pCombatController && sptarg) {
        if (sptarg->GetWorldspace() != GetWorldspace() || sptarg->pParentCell != pParentCell) {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140d895e0

// @f4 0x140d89f50
namespace f4m_140d89f50 {
class Actor;
class BGSAction;

class ActorMover {
public:
    void ClearPath();
};

class AIProcess {
public:
    void ClearDetection();
    void SetEyeTrackingState(bool enabled, Actor* actor);
};

enum ACTOR_LIFE_STATE { kAlive = 0, kUnconscious = 3 };
enum SIT_SLEEP_STATE { kSleeping = 7 };

class ActorState {
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(lifeState); }
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }

private:
    struct VTable {
        void (*precedingSlots[0x120 / 8])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };
    const VTable* vtable;
    unsigned int movementFlags : 17;
    unsigned int lifeState : 4;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class TESObjectREFR {
public:
    void IncRefCount() { handleObject.IncRefCount(); }
    void DecRefCount() { handleObject.DecRefCount(); }

protected:
    struct VTable {
        void (*beforeStopDialogue[0x308 / 8])();
        void (*StopCurrentDialogue)(TESObjectREFR*, bool);
        void (*beforeStopCombat[(0x800 - 0x310) / 8])();
        void (*StopCombat)(Actor*);
        void (*beforeSetLifeState[(0x828 - 0x808) / 8])();
        void (*SetLifeState)(Actor*, ACTOR_LIFE_STATE);
    };
    const VTable* vtable;

private:
    unsigned char beforeHandleObject[0x18];
    BSHandleRefObject handleObject;
    unsigned char beforeActorState[0x128 - 0x30];
};

template <class T> class NiPointer {
public:
    explicit NiPointer(T* object) : pointer(object)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    NiPointer(const NiPointer& other) : pointer(other.pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

private:
    T* pointer;
};

namespace TESObjectREFR_Events {
void SendConsciousnessEvent(bool unconscious, NiPointer<TESObjectREFR> reference);
}
namespace ActorSounds {
void UpdateAwakeSound(Actor& actor);
}
extern "C" BGSAction* FUN_140802d30();
extern "C" BGSAction* FUN_140802d50();

class Actor : public TESObjectREFR {
public:
    void SetUnconscious(bool unconscious);
    ActorMover* GetCurrentActorMover() const;
    void EvaluatePackage(bool force, bool immediate);
    bool PerformAction(BGSAction* action, TESObjectREFR* target);

private:
    ActorState state;
    unsigned char beforeProcess[0x300 - 0x138];
    AIProcess* currentProcess;
};

enum MEM_CONTEXT { kActorMovementMemory = 0x4a };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

// src: PC_PDB_2019 0x140d89f50
void Actor::SetUnconscious(bool unconscious)
{
    if (unconscious) {
        {
            const AutoMemContext movementContext(kActorMovementMemory);
            GetCurrentActorMover()->ClearPath();
        }
        EvaluatePackage(true, false);
        vtable->StopCombat(this);
        vtable->StopCurrentDialogue(this, false);
        vtable->SetLifeState(this, kUnconscious);
        TESObjectREFR_Events::SendConsciousnessEvent(true, NiPointer<TESObjectREFR>(this));
        PerformAction(FUN_140802d30(), nullptr);
        if (currentProcess)
            currentProcess->ClearDetection();
    } else if (state.GetLifeState() == kUnconscious) {
        EvaluatePackage(true, false);
        vtable->SetLifeState(this, kAlive);
        TESObjectREFR_Events::SendConsciousnessEvent(false, NiPointer<TESObjectREFR>(this));
        PerformAction(FUN_140802d50(), nullptr);
    }

    ActorSounds::UpdateAwakeSound(*this);
    if (currentProcess)
        currentProcess->SetEyeTrackingState(!unconscious && state.GetSitSleepState() != kSleeping, this);
}
}   // namespace f4m_140d89f50
