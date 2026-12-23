// src/f4staging/f4blk_140db0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140db1a00
namespace f4m_140db1a00 {
class Actor;
class TESObjectCELL;
class PlayerCharacter;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            RefCount::Acquire(arPointer.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            RefCount::Release(p);
    }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iHandle == arHandle.iHandle; }

    uint32_t iHandle;
};

extern BSUntypedPointerHandle DAT_1438cce04;

class BSPathingCell
{
public:
    virtual ~BSPathingCell();

    volatile long uiRefCount;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;
    uint8_t pad0C[0x58 - 0xc];
    BSPathingLocation kStart;
    uint8_t pad59[0x139 - 0x59];
    bool bFlag139;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    volatile long uiRefCount;
};

class MovementMessageNewPath
{
public:
    void* pVTable;
    uint64_t uiUnk08;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};

class IMovementPathListener
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void OnPathRequest(BSTSmartPointer<BSPathingRequest>& arRequest);
};

class MovementControllerNPC
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementPathListener* QueryInterface(const void* apID);
};

extern char DAT_145ad3b60;

class BSFixedString
{
public:
    ~BSFixedString();

    uintptr_t pData;
};

class PackageLocation
{
public:
    virtual ~PackageLocation();
    void FUN_1407268b0(TESObjectCELL* apObject);
    void SetLocObject(TESObjectCELL* apObject) { FUN_1407268b0(apObject); }
};

extern void* DAT_142ceea18;
extern void* DAT_142ceea48;
extern void* DAT_142cee978;
extern void* DAT_142cee9a8;
extern void* DAT_142cee8d8;
extern void* DAT_142cee908;

class IPackageDataAIWorldLocationHandle
{
public:
    void* pVTable;
    void* pVTablePackageData;
};

class BGSNamedPackageData : public IPackageDataAIWorldLocationHandle
{
public:
    ~BGSNamedPackageData()
    {
        pVTable = &DAT_142cee8d8;
        pVTablePackageData = &DAT_142cee908;
    }

    BSFixedString sName;
};

class BGSPackageDataPointerTemplate : public BGSNamedPackageData
{
public:
    void FUN_1406ab230();
    ~BGSPackageDataPointerTemplate()
    {
        pVTable = &DAT_142cee978;
        pVTablePackageData = &DAT_142cee9a8;
        if (pPointer)
            delete pPointer;
        sName.pData &= ~(uintptr_t)3;
    }

    PackageLocation* pPointer;
};

class BGSPackageDataLocation : public BGSPackageDataPointerTemplate
{
public:
    BGSPackageDataLocation()
    {
        FUN_1406ab230();
        pVTable = &DAT_142ceea18;
        pVTablePackageData = &DAT_142ceea48;
    }
};

class AIProcess
{
public:
    uint32_t FUN_140e44ad0() const;
    uint32_t GetFadeState() const { return FUN_140e44ad0(); }
    bool FUN_140e492d0() const;
    void ForceFadeToNormal(Actor* apActor);
    uint32_t* FUN_140e3cc90(uint32_t* apHandle);
    bool StopCurrentIdle(Actor& arActor, bool abA, bool abB);

    template <class F>
    void ForEachActorKnowledge(F& arFunctor);

    uint8_t pad00[0xdf];
    uint8_t cProcessLevel;
    int GetLevel() const { return cProcessLevel; }
    bool IsLevelSet() const { return cProcessLevel != 0; }
};

namespace LockUtils
{
struct FindActorToWarn
{
    FindActorToWarn(Actor* apActor) : pActor(apActor), pFound(0), bFound(false) {}

    Actor* pActor;
    Actor* pFound;
    bool bFound;
};
}

class TESObjectCELL
{
public:
    bool GetActorInLockList(Actor& arActor) const;
    bool IsLastLockListActorLeaving(Actor& arActor);
    void SetWarnToLeave(bool abWarn);

    uint8_t pad00[0x40];
    uint8_t cCellFlags;
};

class Pathing
{
public:
    bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell>& arCell);
};

extern Pathing* DAT_1458cd038;

class PlayerCharacter
{
public:
    bool IsSleepingorResting();
};

extern PlayerCharacter* DAT_145aa4388;

struct GameFlags
{
    uint8_t pad00[0x360];
    uint32_t uiFlags;
    bool Bit1() const { return (uiFlags >> 1) & 1; }
};

extern GameFlags* DAT_145a73360;

class CombatPathStartedEvent
{
public:
    CombatPathStartedEvent(Actor* apActor, const BSTSmartPointer<BSPathingSolution>& arPath);

    Actor* pActor;
    BSTSmartPointer<BSPathingSolution> spPath;
};

class CombatEventSource
{
    friend class Actor;
protected:
    template <class E>
    bool NotifyInternal(const E& arEvent);
};

class CombatController : public CombatEventSource
{
};

class ActorValueOwner
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void GetFlag(uint32_t auiIndex, bool& arValue);
    bool GetFlagValue(uint32_t auiIndex)
    {
        bool bValue = false;
        GetFlag(auiIndex, bValue);
        return bValue;
    }
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ActorVirtuals
{
public:
    virtual void Unk000();
};

class Actor
{
public:
    void* pVTable;
    uint8_t pad08[0x48 - 0x8];
    ActorValueOwner kValueOwner;
    uint8_t pad50[0xb8 - 0x50];
    TESObjectCELL* pParentCell;
    uint8_t padC0[0x134 - 0xc0];
    uint32_t uiFormFlags;
    uint8_t pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    uint8_t pad308[0x318 - 0x308];
    MovementControllerNPC* spMovementController;
    uint8_t pad320[0x328 - 0x320];
    CombatController* pCombatController;

    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }
    void ClearPath();
    void InitiateWarnToLeavePackage(Actor* apActor, const IPackageDataAIWorldLocationHandle* apLocation);
    void StopInteractingQuick(bool abA, bool abB, bool abC);
    BSContainer::ForEachResult OnNewPath(const MovementMessageNewPath& arNewPathMessage);
    void FinishNewPath(const MovementMessageNewPath& arNewPathMessage)
    {
        typedef void (*Fn)(Actor*, const MovementMessageNewPath&);
        (*(Fn*)((char*)pVTable + 0x990))(this, arNewPathMessage);
    }
};

BSContainer::ForEachResult Actor::OnNewPath(const MovementMessageNewPath& arNewPathMessage)
{
    if (GetProcessLevel() == 0 && pCurrentProcess->GetFadeState() == 2 && pCurrentProcess->FUN_140e492d0())
        pCurrentProcess->ForceFadeToNormal(this);

    BSTSmartPointer<BSPathingRequest> sprequest(arNewPathMessage.spRequest);
    if (sprequest) {
        bool bFlag = false;
        kValueOwner.GetFlag(0x13, bFlag);
        if (bFlag && pCurrentProcess) {
            uint32_t hDoor;
            if (*pCurrentProcess->FUN_140e3cc90(&hDoor) == DAT_1438cce04.iHandle)
                pCurrentProcess->StopCurrentIdle(*this, true, true);
        }

        if (pParentCell && (pParentCell->cCellFlags & 1) && pParentCell->GetActorInLockList(*this)) {
            BSTSmartPointer<BSPathingCell> spparentPathingCell;
            if (DAT_1458cd038->GetPathingCell(pParentCell, spparentPathingCell) && spparentPathingCell
                && sprequest->kStart.GetCell() != spparentPathingCell
                && pParentCell->IsLastLockListActorLeaving(*this)) {
                pParentCell->SetWarnToLeave(true);
                if (DAT_145aa4388->IsSleepingorResting() && pCurrentProcess) {
                    LockUtils::FindActorToWarn functor(this);
                    pCurrentProcess->ForEachActorKnowledge(functor);
                    if (functor.pFound) {
                        Actor* pWarn = functor.pFound;
                        BGSPackageDataLocation whileWithinCell;
                        whileWithinCell.pPointer->SetLocObject(pParentCell);
                        ClearPath();
                        InitiateWarnToLeavePackage(pWarn, &whileWithinCell);
                    }
                }
            }
        }

        if (spMovementController) {
            IMovementPathListener* pListener = spMovementController->QueryInterface(&DAT_145ad3b60);
            if (pListener)
                pListener->OnPathRequest(sprequest);
        }

        if (pCurrentProcess && pCurrentProcess->cProcessLevel && (uiFormFlags & 0xc0000) == 0x80000 && sprequest->bFlag139
            && !DAT_145a73360->Bit1())
            StopInteractingQuick(true, true, true);
    }

    CombatController* pCombat = pCombatController;
    if (pCombat) {
        pCombat->NotifyInternal<const CombatPathStartedEvent>(CombatPathStartedEvent(this, arNewPathMessage.spPath));
    }

    FinishNewPath(arNewPathMessage);
    return BSContainer::kContinue;
}
}   // namespace f4m_140db1a00

// @f4 0x140db1db0
namespace f4m_140db1db0 {
struct Target_140db1db0;

struct Manager_140db1db0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual Target_140db1db0* unk18(void* key) = 0;
};

struct Target_140db1db0
{
    virtual void unk00(uint32_t flags) = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(Target_140db1db0** target) = 0;
    uint32_t refCount; 
};

struct Ref_140db1db0
{
    Ref_140db1db0() : object(0) {}
    ~Ref_140db1db0()
    {
        Target_140db1db0* held = object;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0)
            held->unk00(1);
    }
    Target_140db1db0* object; 
};

struct Arg_140db1db0
{
    uint64_t unk00; 
    uint64_t unk08; 
    Target_140db1db0* target; 
};

struct Self_140db1db0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    uint64_t unkc8; 
    uint64_t unkd0; 
    uint64_t unkd8; 
    uint64_t unke0; 
    uint64_t unke8; 
    uint64_t unkf0; 
    uint64_t unkf8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint32_t flags; 
    uint32_t unk134; 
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
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint64_t unk1e8; 
    uint64_t unk1f0; 
    uint64_t unk1f8; 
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
    uint64_t unk2a0; 
    uint64_t unk2a8; 
    uint64_t unk2b0; 
    uint64_t unk2b8; 
    uint64_t unk2c0; 
    uint64_t unk2c8; 
    uint64_t unk2d0; 
    uint64_t unk2d8; 
    uint64_t unk2e0; 
    uint64_t unk2e8; 
    uint64_t unk2f0; 
    uint64_t unk2f8; 
    uint64_t unk300; 
    uint64_t unk308; 
    uint64_t unk310; 
    Manager_140db1db0* manager; 
};

extern char DAT_145ad3b60;
extern void* DAT_145aa4700;

void* FUN_140dadfb0();
void FUN_140f21130(void* token, Ref_140db1db0* ref);
uint32_t FUN_140796180();
uint32_t FUN_140793e60();
uint32_t FUN_140795140();
uint32_t FUN_1407932a0();
void FUN_140dac770(Self_140db1db0* self, int mode);
void FUN_140dad140(Self_140db1db0* self);
void FUN_140dacfa0(Self_140db1db0* self);
void FUN_140dac8e0(Self_140db1db0* self, int mode);
void FUN_140dc5320(Self_140db1db0* self);
void FUN_142532d60(void* global, Target_140db1db0* target, bool flag);

int FUN_140db1db0(Self_140db1db0* self, Arg_140db1db0* arg)
{
    Ref_140db1db0 ref;
    void* token = FUN_140dadfb0();
    FUN_140f21130(token, &ref);

    if (arg->target != 0 && (!ref.object || arg->target == ref.object))
    {
        if (arg->target->unk08() == FUN_140796180())
        {
            uint32_t mode = (self->flags >> 14) & 7;
            switch (mode)
            {
            case 0:
            case 5:
                FUN_140dac770(self, 1);
                break;
            case 3:
                FUN_140dad140(self);
                break;
            default:
                break;
            }
        }
        else if (arg->target->unk08() == FUN_140793e60())
        {
            FUN_140dacfa0(self);
        }
        else if (arg->target->unk08() == FUN_140795140())
        {
            FUN_140dac8e0(self, 0);
        }
        else if (arg->target->unk08() == FUN_1407932a0())
        {
            FUN_140dc5320(self);
        }
    }

    Manager_140db1db0* manager = self->manager;
    Target_140db1db0* found = manager->unk18(&DAT_145ad3b60);
    if (found != 0)
        found->unk18(&arg->target);

    FUN_142532d60(DAT_145aa4700, arg->target, true);

    return 1;
}
}   // namespace f4m_140db1db0

// @f4 0x140db1f70
namespace f4m_140db1f70 {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };   // value names are guesses
}

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                      // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;   // +38
    char cNotifying;                                       // +50
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;      // +08
    unsigned int iFormFlags;           // +10
    unsigned int iFormID;              // +14
    unsigned short sInGameFormFlags;   // +18
    unsigned char cFormType;           // +1A
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    // SetGraphVariable, int value form (not bound in the symbol map)
    bool FUN_14081d3f0(const BSFixedString& arName, int aiValue);
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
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

// PC_PDB_2019 bases; the fields are not used here.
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
    uint64_t uiUnknownB8;    // meaning unknown
    uint64_t uiUnknownC0;    // meaning unknown
    uint64_t uiUnknownC8;    // meaning unknown
    uint64_t uiUnknownD0;    // meaning unknown
    uint64_t uiUnknownD8;    // meaning unknown
    uint64_t uiUnknownE0;    // meaning unknown
    uint64_t uiUnknownE8;    // meaning unknown
    uint64_t uiUnknownF0;    // meaning unknown
    uint64_t uiUnknownF8;    // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    uint32_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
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

template <class T, class Owner>
class NiTFlags
{
public:
    T uiFlags;   // name is a guess
};

class AIProcess
{
public:
    void FreezeGraphLocomotionEvents(bool abFreeze);
};

class BGSLocation;
class MovementMessageFreezeDirection;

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
    BSContainer::ForEachResult OnFreezeDirection(const MovementMessageFreezeDirection& arFreezeDirectionMessage);

    // PC_PDB_2019 fields, up to the one used here.
    NiTFlags<unsigned int, Actor> m_uFlags;   // +2D0
    float fUpdateTargetTimer;                 // +2D4
    NiPoint3 EditorLocCoord;                  // +2D8
    NiPoint3 EditorLocRot;                    // +2E4
    TESForm* pEditorLocForm;                  // +2F0
    BGSLocation* pEditorLocation;             // +2F8
    AIProcess* pCurrentProcess;               // +300
};

class MovementMessage
{
public:
    virtual ~MovementMessage();

    uint64_t uiUnknown08;   // meaning unknown
};

class MovementMessageFreezeDirection : public MovementMessage
{
public:
    enum FreezeMessageType
    {
        kFreeze = 0,         // names are guesses
        kTypeTwo = 2,
        kTypeFour = 4,
        kNone = -1
    };

    FreezeMessageType eFreeze;   // +10
    float fDirection;            // +14
};

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    void* pUnknown18;               // meaning unknown (zeroed as a pointer)
    void* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiFlags;   // +58
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

class BGSAction : public TESForm
{
};

class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* objects[394];   // the default form pointers, cleared as one array
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

unsigned int CalculateIntegerDirection(float afDirection);

extern BSFixedString DAT_145ac6b30;
extern BSFixedString DAT_145ac6b40;
extern BSFixedString DAT_145ac6b48;
extern BSFixedString DAT_145ac6b50;
extern int DAT_145ac6b38;
void FUN_142bde510();
void FUN_142bdd7b0();
void FUN_142bde730();
void FUN_142bde720();

// src: PC_PDB_2019 0x140db1f70
BSContainer::ForEachResult Actor::OnFreezeDirection(const MovementMessageFreezeDirection& arFreezeDirectionMessage)
{
    if (!(DAT_145ac6b38 & 1))
    {
        DAT_145ac6b38 |= 1;
        new (&DAT_145ac6b30) BSFixedString("CyclicFreeze");
        atexit(FUN_142bde510);
    }
    if (!(DAT_145ac6b38 & 2))
    {
        DAT_145ac6b38 |= 2;
        new (&DAT_145ac6b40) BSFixedString("CyclicCrossBlend");
        atexit(FUN_142bdd7b0);
    }
    if (!(DAT_145ac6b38 & 4))
    {
        DAT_145ac6b38 |= 4;
        new (&DAT_145ac6b48) BSFixedString("iSyncFreezeDirection");
        atexit(FUN_142bde730);
    }
    if (!(DAT_145ac6b38 & 8))
    {
        DAT_145ac6b38 |= 8;
        new (&DAT_145ac6b50) BSFixedString("iSyncBlendDirection");
        atexit(FUN_142bde720);
    }

    // default objects 95, 94 and 53 are the freeze, blend and directional actions (names are guesses)
    if (arFreezeDirectionMessage.eFreeze == MovementMessageFreezeDirection::kTypeTwo)
    {
        BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        TESActionData actionData(ActionInput::ACTIONPRIORITY(2), this, static_cast<BGSAction*>(rDefaults.objects[95]), 0, 0.0f);
        actionData.DoIt();
        if (pCurrentProcess)
            pCurrentProcess->FreezeGraphLocomotionEvents(false);
    }
    else if (arFreezeDirectionMessage.eFreeze == MovementMessageFreezeDirection::kTypeFour)
    {
        BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        TESActionData actionData(ActionInput::ACTIONPRIORITY(2), this, static_cast<BGSAction*>(rDefaults.objects[94]), 0, 0.0f);
        actionData.DoIt();
    }
    else if (arFreezeDirectionMessage.eFreeze != MovementMessageFreezeDirection::kNone)
    {
        BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        TESActionData actionData(ActionInput::ACTIONPRIORITY(2), this, static_cast<BGSAction*>(rDefaults.objects[53]), 0, 0.0f);
        unsigned int uiDirection = CalculateIntegerDirection(arFreezeDirectionMessage.fDirection);
        if (arFreezeDirectionMessage.eFreeze == MovementMessageFreezeDirection::kFreeze)
        {
            FUN_14081d3f0(DAT_145ac6b48, uiDirection);
            actionData.strEvent = DAT_145ac6b30;
            actionData.DoIt();
            if (arFreezeDirectionMessage.eFreeze == MovementMessageFreezeDirection::kFreeze && pCurrentProcess)
                pCurrentProcess->FreezeGraphLocomotionEvents(true);
        }
        else
        {
            FUN_14081d3f0(DAT_145ac6b50, uiDirection);
            actionData.strEvent = DAT_145ac6b40;
            actionData.DoIt();
            if (pCurrentProcess)
                pCurrentProcess->FreezeGraphLocomotionEvents(false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140db1f70
