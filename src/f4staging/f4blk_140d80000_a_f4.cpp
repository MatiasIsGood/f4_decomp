// src/f4staging/f4blk_140d80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"

// @f4 0x140d8a6d0
namespace f4m_140d8a6d0 {
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual NiNode* IsNode();
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestLeaves);
};

class TaskQueueInterface {
public:
    void QueueNodeRemoveAllChildren(NiNode* __restrict apNode);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize.uiCapacity = 0;
        uiAllocSize.bLocal = 1;
    }

    struct {
        uint32_t uiCapacity : 31;
        uint32_t bLocal : 1;
    } uiAllocSize;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBasePart {
public:
    ~BSTSmallArray()
    {
        if (data()) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* data() { return this->uiAllocSize.bLocal ? (T*)this->Data.cBuffer : (T*)this->Data.pHeap; }
};

class TESForm;
class TESObjectREFR;
class TESBoundObject;
class Actor;

class BGSInventoryItem {
public:
    class Stack {
    public:
        char pad00[0x20];
        int iCount;
    };

    uint32_t GetStackCount() const;
    const Stack* GetStackAt(uint32_t auiIndex) const;
};

enum ITEM_REMOVE_REASON { ITEM_REMOVE_DROPPING = 3 };

class TESObjectCELL {
public:
    TESForm* GetOwner() const;
};

class TESForm {
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00a();
    virtual void Unk_00b();
    virtual void Unk_00c();
    virtual void Unk_00d();
    virtual void Unk_00e();
    virtual void Unk_00f();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01a();
    virtual void Unk_01b();
    virtual void Unk_01c();
    virtual void Unk_01d();
    virtual void Unk_01e();
    virtual void Unk_01f();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02a();
    virtual void Unk_02b();
    virtual void Unk_02c();
    virtual void Unk_02d();
    virtual bool IsBoundObject() const;
    virtual void Unk_02f();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual TESObjectREFR* AsReference();

    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apObject, int aiCount, ITEM_REMOVE_REASON aeReason, TESObjectREFR* apOtherContainer)
            : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0)
        {
        }

        BSTSmallArray<uint32_t, 4> StackData;
        TESBoundObject* pObject;
        int iCount;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const void* pDropLoc;
        const void* pRotate;
    };

    virtual void Ref_034();
    virtual void Ref_035();
    virtual void Ref_036();
    virtual void Ref_037();
    virtual void Ref_038();
    virtual void Ref_039();
    virtual void Ref_03a();
    virtual void Ref_03b();
    virtual void Ref_03c();
    virtual void Ref_03d();
    virtual void Ref_03e();
    virtual void Ref_03f();
    virtual void Ref_040();
    virtual void Ref_041();
    virtual void Ref_042();
    virtual void Ref_043();
    virtual void Ref_044();
    virtual void Ref_045();
    virtual void Ref_046();
    virtual void Ref_047();
    virtual void Ref_048();
    virtual void Ref_049();
    virtual void Ref_04a();
    virtual void Ref_04b();
    virtual void Ref_04c();
    virtual void Ref_04d();
    virtual void Ref_04e();
    virtual void Ref_04f();
    virtual void Ref_050();
    virtual void Ref_051();
    virtual void Ref_052();
    virtual void Ref_053();
    virtual void Ref_054();
    virtual void Ref_055();
    virtual void Ref_056();
    virtual void Ref_057();
    virtual void Ref_058();
    virtual void Ref_059();
    virtual void Ref_05a();
    virtual void Ref_05b();
    virtual void Ref_05c();
    virtual void Ref_05d();
    virtual void Ref_05e();
    virtual void Ref_05f();
    virtual void Ref_060();
    virtual void Ref_061();
    virtual void Ref_062();
    virtual void Ref_063();
    virtual void Ref_064();
    virtual void Ref_065();
    virtual void Ref_066();
    virtual void Ref_067();
    virtual void Ref_068();
    virtual void Ref_069();
    virtual void Ref_06a();
    virtual void Ref_06b();
    virtual void Ref_06c();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);
    virtual void Ref_06e();
    virtual void Ref_06f();
    virtual void Ref_070();
    virtual void Ref_071();
    virtual void Ref_072();
    virtual void Ref_073();
    virtual void Ref_074();
    virtual void Ref_075();
    virtual void Ref_076();
    virtual void Ref_077();
    virtual void Ref_078();
    virtual void Ref_079();
    virtual void Ref_07a();
    virtual void Ref_07b();
    virtual void Ref_07c();
    virtual void Ref_07d();
    virtual void Ref_07e();
    virtual void Ref_07f();
    virtual void Ref_080();
    virtual void Ref_081();
    virtual void Ref_082();
    virtual void Ref_083();
    virtual void Ref_084();
    virtual void Ref_085();
    virtual void Ref_086();
    virtual void Ref_087();
    virtual void Ref_088();
    virtual void Ref_089();
    virtual void Ref_08a();
    virtual void Ref_08b();
    virtual NiAVObject* Get3D() const;

    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
    bool IsAnOwner(const Actor* apActor, bool abTestFaction, bool abIgnoreNoCrime) const;
    void SetOwner(TESForm* apOwner);

    char pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
    char padc0[0xe0 - 0xc0];
    TESBoundObject* pObjectReference;
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    TESObjectREFR* pRef = 0;
    FUN_14000ac90(ahHandle, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&pRef));
    NiPointer<TESObjectREFR> result;
    result.m_pObject = pRef;
    return result;
}

class AIProcess {
public:
    TESForm* GetCurrentRetrieveTarget() const;
    void SetCurrentRetrieveTarget(TESForm* apTarget, Actor* apActor);
};

struct GameFlags_DAT_145a73360 {
    char pad[0x360];
    uint32_t uiFlags;
};

inline bool TestBit(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }

extern const BSFixedString DAT_1458d54a0;
extern TaskQueueInterface* DAT_145ac64f0;
extern GameFlags_DAT_145a73360* DAT_145a73360;
extern Actor* DAT_145aa4388;

class Actor : public TESObjectREFR {
public:
    void DropDogItems();

    char padf0[0x300 - 0xe8];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d8a6d0
void Actor::DropDogItems()
{
     NiAVObject* p3D = Get3D();
    NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, DAT_1458d54a0, true, true);
    
    if (!pObject)
        return;
    NiNode* pNode = pObject->IsNode();
    if (!pNode)
        return;
    DAT_145ac64f0->QueueNodeRemoveAllChildren(pNode);
    AIProcess* pProcess = pCurrentProcess;
    if (!pProcess)
        return;
    TESForm* pTarget = pProcess->GetCurrentRetrieveTarget();
    if (!pTarget)
        return;
    TESBoundObject* pBound = pTarget->IsBoundObject() ? (TESBoundObject*)pTarget : 0;
    
    if (pTarget->AsReference())
        pBound = ((TESObjectREFR*)pTarget)->pObjectReference;
    if (pBound) {
        const BGSInventoryItem* pItem = GetInventoryItem(pBound);
        
        uint32_t uiStacks = pItem ? pItem->GetStackCount() : 0;
        int iCount = 0;
        while (uiStacks) {
            --uiStacks;
            iCount += pItem->GetStackAt(uiStacks)->iCount;
        }
        
        if (!TestBit(DAT_145a73360->uiFlags, 1)) {
            RemoveItemData data(pBound, iCount ? iCount : 1, ITEM_REMOVE_DROPPING, 0);
            NiPointer<TESObjectREFR> pref = GetRefSmartPointer(RemoveItem(data));
            if (pref) {
                if (parentCell && parentCell->GetOwner() && !pref->IsAnOwner(DAT_145aa4388, true, false))
                    pref->SetOwner((TESForm*)DAT_145aa4388);
            }
        }
    }
    pProcess->SetCurrentRetrieveTarget(0, this);
}
}   // namespace f4m_140d8a6d0

// @f4 0x140d8af00
namespace f4m_140d8af00 {
// A companion carries out the command the player gave it on a reference: by the base form type of the reference it
// fetches an item, opens or unlocks a container or door, attacks or follows an actor, and afterwards it may carry the
// fetched item in its mouth.

class Actor;
class PlayerCharacter;
class TESPackage;
class TESBoundObject;
class BGSKeyword;
class BGSDialogueBranch;
class TBO_InstanceData;
class CombatTargetSelector;
class NiAVObject;

enum COMMAND_TYPE {};
enum DEFAULT_OBJECT {};
enum PACKAGE_OBJECT_TYPE {};
enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum EXTRA_FLAGS_ENUM {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abSet);
};
short FUN_14008b350(const ExtraDataList* apList);   // ExtraDataList::GetCount

// Q14: stand-in for the keyword interface of a form (slot 1 is the keyword test).
class KeywordFormInterface
{
public:
    virtual void vfunc000();   // slot 0
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;   // slot 1 (+0x8)
};

class BGSKeywordForm : public BaseFormComponent, public KeywordFormInterface
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class TESBoundObject : public TESForm
{
public:
    uint64_t unknown020;   // 0x20
    uint64_t unknown028;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t unknown060;   // 0x60
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    uint64_t unknown0d8;   // 0xd8
    uint64_t unknown0e0;   // 0xe0
    uint64_t unknown0e8;   // 0xe8
    uint64_t unknown0f0;   // 0xf0
    uint64_t unknown0f8;   // 0xf8
    uint64_t unknown100;   // 0x100
    uint64_t unknown108;   // 0x108
    uint64_t unknown110;   // 0x110
    uint64_t unknown118;   // 0x118
    uint64_t unknown120;   // 0x120
    uint64_t unknown128;   // 0x128
    uint64_t unknown130;   // 0x130
    uint64_t unknown138;   // 0x138
    uint64_t unknown140;   // 0x140
    uint64_t unknown148;   // 0x148
    uint64_t unknown150;   // 0x150
    TESBoundObject* pActivateObject;   // 0x158
};

const char* FUN_140323890(TESBoundObject* apObject, TESObjectREFR* apRef);   // TESObject::GetModelFileName

struct REFR_LOCK
{
    void SetLocked(bool abLocked);

    uint64_t unknown00;   // 0x0
    TESBoundObject* pKey;   // 0x8
    unsigned int uiFlags;   // 0x10
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public KeywordFormInterface, public ActorValueOwner
{
public:
    REFR_LOCK* GetLock() const;
    float GetWeightInContainer();
    TESBoundObject* RemoveMostValuableItem(TESObjectREFR* apTo, bool abAll, BGSKeyword* apKeyword, bool abKeyword);
    TESForm* GetOwner() const;
    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckCrime) const;
    void AddLockChange();
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefault, bool abFromScript, bool abLooping);

    uint64_t unknown060;   // 0x60
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    float fLocationZ;   // 0xd8
    unsigned int unknown0dc;   // 0xdc
    TESBoundObject* pObjectReference;   // 0xe0
    uint64_t unknown0e8;   // 0xe8
    uint64_t unknown0f0;   // 0xf0
    uint64_t unknown0f8;   // 0xf8
    ExtraDataList* pExtraList;   // 0x100
    uint64_t unknown108;   // 0x108
};

class AIProcess
{
public:
    void SetEvalTimer(float afTime);
    void ClearScriptHeadTrackTarget(Actor* apActor);
    COMMAND_TYPE QCommandType();
    void SetPCapLineFired(bool abFired);
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeIdle, TESBoundObject* apObject, TESObjectREFR* apTarget);
    TESPackage* GetCommandPackage() const;
    void SetCommandPackage(TESPackage* apPackage);
    void SetCommandType(COMMAND_TYPE aeType);
    void SetIgnoringCombat(bool abIgnore);
    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage, TESObjectREFR* apTarget);
    void ClearCurrentPackage(Actor& arActor);
    void ClearCurrentDataforProcess(Actor* apActor);
    void SetAwarePlayerTimer(float afTime);
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abA, bool abB, bool abC, bool abD);
    void SetCurrentRetrieveTarget(TESForm* apTarget, Actor* apActor);
    static TESPackage* FUN_140e2a710(AIProcess* apProcess);   // AIProcess::GetPackageThatIsRunning

    uint64_t unknown000;   // 0x0
    uint64_t unknown008;   // 0x8
    uint64_t unknown010;   // 0x10
    uint64_t unknown018;   // 0x18
    uint64_t unknown020;   // 0x20
    uint64_t unknown028;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t unknown060;   // 0x60
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    unsigned int unknownd8;   // 0xd8
    short sUnknowndc;   // 0xdc
    unsigned char ucUnknownde;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
};
void FUN_140e3a490(AIProcess* apProcess, float afHeight);   // AIProcess::SetActivationHeight
float FUN_140e398c0(AIProcess* apProcess);   // AIProcess::GetAwarePlayerTimer
int FUN_140718fa0(TESPackage* apPackage);
TESPackage* FUN_1405b3950(TESBoundObject* apNPC, Actor* apActor);   // TESNPC::ComputePlayerOnElevatorOverridePackage
TESPackage* FUN_1405b38f0(TESBoundObject* apNPC, Actor* apActor);   // TESNPC::ComputeEnterCombatOverrideInteruptPackage

class CombatController
{
public:
    void SetDefaultTargetSelector(CombatTargetSelector* apSelector);
    void UnPauseCombat();

    uint64_t unknown000;   // 0x0
    uint64_t unknown008;   // 0x8
    uint64_t unknown010;   // 0x10
    uint64_t unknown018;   // 0x18
    uint64_t unknown020;   // 0x20
    uint64_t unknown028;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t unknown038;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t unknown058;   // 0x58
    uint64_t unknown060;   // 0x60
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
    uint64_t unknown080;   // 0x80
    uint64_t unknown088;   // 0x88
    uint64_t unknown090;   // 0x90
    uint64_t unknown098;   // 0x98
    uint64_t unknown0a0;   // 0xa0
    uint64_t unknown0a8;   // 0xa8
    uint64_t unknown0b0;   // 0xb0
    uint64_t unknown0b8;   // 0xb8
    uint64_t unknown0c0;   // 0xc0
    uint64_t unknown0c8;   // 0xc8
    uint64_t unknown0d0;   // 0xd0
    uint64_t unknown0d8;   // 0xd8
    uint64_t unknown0e0;   // 0xe0
    uint64_t unknown0e8;   // 0xe8
    uint64_t unknown0f0;   // 0xf0
    uint64_t unknown0f8;   // 0xf8
    uint64_t unknown100;   // 0x100
    uint64_t unknown108;   // 0x108
    uint64_t unknown110;   // 0x110
    uint64_t unknown118;   // 0x118
    uint64_t unknown120;   // 0x120
    uint64_t unknown128;   // 0x128
    uint64_t unknown130;   // 0x130
    uint64_t unknown138;   // 0x138
    uint64_t unknown140;   // 0x140
    uint64_t unknown148;   // 0x148
    uint64_t unknown150;   // 0x150
    uint64_t unknown158;   // 0x158
    uint64_t unknown160;   // 0x160
    uint64_t unknown168;   // 0x168
    uint64_t unknown170;   // 0x170
    uint64_t unknown178;   // 0x178
    uint64_t unknown180;   // 0x180
    unsigned char ucUnknown188;   // 0x188
    unsigned char ucUnknown189;   // 0x189
    unsigned char ucUnknown18a;   // 0x18a
    bool bStartedCombat;   // 0x18b
    bool bCombatPaused;   // 0x18c
};
void* AllocateDefaultAlignedBytes(size_t auiSize);
CombatTargetSelector* FUN_1410a3db0(void* apMemory, CombatController* apController, Actor* apTarget, unsigned int auiFlags);

class Actor : public TESObjectREFR
{
public:
    virtual void vfunc250();   // slot 74
    virtual void vfunc258();   // slot 75
    virtual void vfunc260();   // slot 76
    virtual void vfunc268();   // slot 77
    virtual void vfunc270();   // slot 78
    virtual void vfunc278();   // slot 79
    virtual void vfunc280();   // slot 80
    virtual void vfunc288();   // slot 81
    virtual void vfunc290();   // slot 82
    virtual void vfunc298();   // slot 83
    virtual void vfunc2a0();   // slot 84
    virtual void vfunc2a8();   // slot 85
    virtual void vfunc2b0();   // slot 86
    virtual void vfunc2b8();   // slot 87
    virtual void vfunc2c0();   // slot 88
    virtual void vfunc2c8();   // slot 89
    virtual void vfunc2d0();   // slot 90
    virtual void vfunc2d8();   // slot 91
    virtual void vfunc2e0();   // slot 92
    virtual void vfunc2e8();   // slot 93
    virtual void vfunc2f0();   // slot 94
    virtual void vfunc2f8();   // slot 95
    virtual void vfunc300();   // slot 96
    virtual void SetAlerted(bool abAlerted);   // slot 97 (+0x308)
    virtual void vfunc310();   // slot 98
    virtual void vfunc318();   // slot 99
    virtual void vfunc320();   // slot 100
    virtual void vfunc328();   // slot 101
    virtual void vfunc330();   // slot 102
    virtual void vfunc338();   // slot 103
    virtual void vfunc340();   // slot 104
    virtual void vfunc348();   // slot 105
    virtual void vfunc350();   // slot 106
    virtual void vfunc358();   // slot 107
    virtual void vfunc360();   // slot 108
    virtual void vfunc368();   // slot 109
    virtual void vfunc370();   // slot 110
    virtual void vfunc378();   // slot 111
    virtual void vfunc380();   // slot 112
    virtual void vfunc388();   // slot 113
    virtual void vfunc390();   // slot 114
    virtual void vfunc398();   // slot 115
    virtual void vfunc3a0();   // slot 116
    virtual void vfunc3a8();   // slot 117
    virtual void vfunc3b0();   // slot 118
    virtual void vfunc3b8();   // slot 119
    virtual void vfunc3c0();   // slot 120
    virtual void vfunc3c8();   // slot 121
    virtual void vfunc3d0();   // slot 122
    virtual void vfunc3d8();   // slot 123
    virtual void vfunc3e0();   // slot 124
    virtual void vfunc3e8();   // slot 125
    virtual void vfunc3f0();   // slot 126
    virtual void vfunc3f8();   // slot 127
    virtual void vfunc400();   // slot 128
    virtual void vfunc408();   // slot 129
    virtual void vfunc410();   // slot 130
    virtual void vfunc418();   // slot 131
    virtual void vfunc420();   // slot 132
    virtual void vfunc428();   // slot 133
    virtual void vfunc430();   // slot 134
    virtual void vfunc438();   // slot 135
    virtual void vfunc440();   // slot 136
    virtual void vfunc448();   // slot 137
    virtual void vfunc450();   // slot 138
    virtual void vfunc458();   // slot 139
    virtual void vfunc460();   // slot 140
    virtual void vfunc468();   // slot 141
    virtual void vfunc470();   // slot 142
    virtual void vfunc478();   // slot 143
    virtual void vfunc480();   // slot 144
    virtual void vfunc488();   // slot 145
    virtual void vfunc490();   // slot 146
    virtual void vfunc498();   // slot 147
    virtual void vfunc4a0();   // slot 148
    virtual void vfunc4a8();   // slot 149
    virtual void vfunc4b0();   // slot 150
    virtual void vfunc4b8();   // slot 151
    virtual void vfunc4c0();   // slot 152
    virtual void vfunc4c8();   // slot 153
    virtual void vfunc4d0();   // slot 154
    virtual void vfunc4d8();   // slot 155
    virtual void vfunc4e0();   // slot 156
    virtual void vfunc4e8();   // slot 157
    virtual void vfunc4f0();   // slot 158
    virtual void vfunc4f8();   // slot 159
    virtual void vfunc500();   // slot 160
    virtual void vfunc508();   // slot 161
    virtual void vfunc510();   // slot 162
    virtual void vfunc518();   // slot 163
    virtual void vfunc520();   // slot 164
    virtual void vfunc528();   // slot 165
    virtual void vfunc530();   // slot 166
    virtual void vfunc538();   // slot 167
    virtual void vfunc540();   // slot 168
    virtual void vfunc548();   // slot 169
    virtual void vfunc550();   // slot 170
    virtual void vfunc558();   // slot 171
    virtual void vfunc560();   // slot 172
    virtual void vfunc568();   // slot 173
    virtual void vfunc570();   // slot 174
    virtual void vfunc578();   // slot 175
    virtual void vfunc580();   // slot 176
    virtual void vfunc588();   // slot 177
    virtual void vfunc590();   // slot 178
    virtual void vfunc598();   // slot 179
    virtual void vfunc5a0();   // slot 180
    virtual void vfunc5a8();   // slot 181
    virtual void vfunc5b0();   // slot 182
    virtual void vfunc5b8();   // slot 183
    virtual void vfunc5c0();   // slot 184
    virtual void vfunc5c8();   // slot 185
    virtual void vfunc5d0();   // slot 186
    virtual void vfunc5d8();   // slot 187
    virtual void vfunc5e0();   // slot 188
    virtual void vfunc5e8();   // slot 189
    virtual void vfunc5f0();   // slot 190
    virtual void vfunc5f8();   // slot 191
    virtual bool IsHostileToActor(bool abCheck);   // slot 192 (+0x600)

    void DropDogItems();
    void InitiateFavorPackage(TESObjectREFR* apTarget, COMMAND_TYPE aeType);
    bool GetShouldAttackActor(Actor* apTarget, char acReason);
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrime);
    void AttackAlarm(Actor* apTarget, bool abForce);
    void ForceDetect(Actor* apTarget, bool abForce, float afTime);
    bool StartCombat(Actor* apTarget, Actor* apHelper);
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    bool PerformAction(unsigned int auiAction, TESObjectREFR* apTarget);
    bool IsIgnoringCombat() const;
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& areUseItem) const;
    void ClearPath();
    void ComputenewRangeDistance();
    void QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject* apModel, TESBoundObject* apObject);
    void DoCommand(TESObjectREFR* apRef);
    // Q14: the running package read through the process when there is one.
    TESPackage* GetRunningPackage() { TESPackage* p = 0; if (pCurrentProcess) p = AIProcess::FUN_140e2a710(pCurrentProcess); return p; }
    int GetProcessLevel() const { return pCurrentProcess ? (int)pCurrentProcess->ucProcessLevel : -1; }

    uint64_t unknown110;   // 0x110
    uint64_t unknown118;   // 0x118
    uint64_t unknown120;   // 0x120
    uint64_t unknown128;   // 0x128
    uint64_t unknown130;   // 0x130
    uint64_t unknown138;   // 0x138
    uint64_t unknown140;   // 0x140
    uint64_t unknown148;   // 0x148
    uint64_t unknown150;   // 0x150
    uint64_t unknown158;   // 0x158
    uint64_t unknown160;   // 0x160
    uint64_t unknown168;   // 0x168
    uint64_t unknown170;   // 0x170
    uint64_t unknown178;   // 0x178
    uint64_t unknown180;   // 0x180
    uint64_t unknown188;   // 0x188
    uint64_t unknown190;   // 0x190
    uint64_t unknown198;   // 0x198
    uint64_t unknown1a0;   // 0x1a0
    uint64_t unknown1a8;   // 0x1a8
    uint64_t unknown1b0;   // 0x1b0
    uint64_t unknown1b8;   // 0x1b8
    uint64_t unknown1c0;   // 0x1c0
    uint64_t unknown1c8;   // 0x1c8
    uint64_t unknown1d0;   // 0x1d0
    uint64_t unknown1d8;   // 0x1d8
    uint64_t unknown1e0;   // 0x1e0
    uint64_t unknown1e8;   // 0x1e8
    uint64_t unknown1f0;   // 0x1f0
    uint64_t unknown1f8;   // 0x1f8
    uint64_t unknown200;   // 0x200
    uint64_t unknown208;   // 0x208
    uint64_t unknown210;   // 0x210
    uint64_t unknown218;   // 0x218
    uint64_t unknown220;   // 0x220
    uint64_t unknown228;   // 0x228
    uint64_t unknown230;   // 0x230
    uint64_t unknown238;   // 0x238
    uint64_t unknown240;   // 0x240
    uint64_t unknown248;   // 0x248
    uint64_t unknown250;   // 0x250
    uint64_t unknown258;   // 0x258
    uint64_t unknown260;   // 0x260
    uint64_t unknown268;   // 0x268
    uint64_t unknown270;   // 0x270
    uint64_t unknown278;   // 0x278
    uint64_t unknown280;   // 0x280
    uint64_t unknown288;   // 0x288
    uint64_t unknown290;   // 0x290
    uint64_t unknown298;   // 0x298
    uint64_t unknown2a0;   // 0x2a0
    uint64_t unknown2a8;   // 0x2a8
    uint64_t unknown2b0;   // 0x2b0
    uint64_t unknown2b8;   // 0x2b8
    uint64_t unknown2c0;   // 0x2c0
    uint64_t unknown2c8;   // 0x2c8
    uint64_t unknown2d0;   // 0x2d0
    uint64_t unknown2d8;   // 0x2d8
    uint64_t unknown2e0;   // 0x2e0
    uint64_t unknown2e8;   // 0x2e8
    uint64_t unknown2f0;   // 0x2f0
    uint64_t unknown2f8;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t unknown308;   // 0x308
    uint64_t unknown310;   // 0x310
    uint64_t unknown318;   // 0x318
    uint64_t unknown320;   // 0x320
    CombatController* pCombatController;   // 0x328
    uint64_t unknown330;   // 0x330
    uint64_t unknown338;   // 0x338
    uint64_t unknown340;   // 0x340
    uint64_t unknown348;   // 0x348
    uint64_t unknown350;   // 0x350
    uint64_t unknown358;   // 0x358
    uint64_t unknown360;   // 0x360
    uint64_t unknown368;   // 0x368
    uint64_t unknown370;   // 0x370
    uint64_t unknown378;   // 0x378
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;   // 0x380
};

class PlayerCharacter : public Actor
{
public:
    void SetCurrentCommandTarget(TESObjectREFR* apTarget);
};
extern NiPointer<PlayerCharacter> pPlayer;

class HandleManager
{
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        const unsigned int iBits = arHandle.iBits;
        if (iBits) {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || (arspSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
                arspSmartPointerOut = 0;
            }
        } else {
            arspSmartPointerOut = 0;
        }
        return static_cast<T*>(arspSmartPointerOut) != 0;
    }
};

extern BGSKeyword* DAT_1459d7190;
extern BGSKeyword* DAT_1459d71c8;
extern BGSKeyword* DAT_1459d7200;
extern bool DAT_1436ea3d8;
extern float DAT_142c4b1f0, DAT_14371ac58, DAT_14371ac40, DAT_142c48d60;

struct ModelEntry
{
    uint64_t unknown00;   // 0x0
    uint64_t unknown08;   // 0x8
    uint64_t unknown10;   // 0x10
    uint64_t unknown18;   // 0x18
    NiAVObject* pModel;   // 0x20
};

// Q14: stand-in for BSModelDB::DBTraits::ArgsType (two 32-bit LOD fields, 6 option bits, ctor/dtor).
struct LoadArgs
{
    uint32_t uiLODFadeMult;
    uint32_t uiLoadLevel;
    uint8_t bFlag0 : 1;
    uint8_t bFlag1 : 1;
    uint8_t bFlag2 : 1;
    uint8_t bFlag3 : 1;
    uint8_t bFlag4 : 1;
    uint8_t bFlag5 : 1;
    LoadArgs(uint32_t auiLODFadeMult = 0)
        : uiLODFadeMult(auiLODFadeMult)
        , uiLoadLevel(0)
        , bFlag0(1)
        , bFlag1(0)
        , bFlag2(1)
        , bFlag3(1)
        , bFlag4(0)
        , bFlag5(1)
    {
    }
    ~LoadArgs() {}
};

struct QueueEntry
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
};
void FUN_14000e6f0(QueueEntry* apQueue, ModelEntry* apEntry);
bool FUN_141b6e100(ModelEntry* apEntry);
bool FUN_141c8e190(const char* apName, ModelEntry** appEntry);
int FUN_141c8df60(const char* apName, ModelEntry** appEntry, const LoadArgs& arArgs);

struct ModelQueue
{
    QueueEntry kEntries[512];
};
struct ModelDB
{
    uint8_t unknown00[0x88700];   // 0x0
    ModelQueue kQueue;   // 0x88700
    volatile unsigned int uiPos;
    void Push(ModelEntry* apEntry) { size_t uiSlot = uiPos + 511U; FUN_14000e6f0(&kQueue.kEntries[uiSlot & 511U], apEntry); }   // 0x8b700
};
extern ModelDB* DAT_1458cd0a0;


class ModelHandle
{
public:
    ModelHandle() : entry(nullptr) {}
    ~ModelHandle() {
        if (entry) {
            ModelEntry* pEntry = entry;
            ModelDB* pDB = DAT_1458cd0a0;
            if (FUN_141b6e100(pEntry))
                pDB->Push(pEntry);
        }
    }
    ModelEntry* entry;
};

// src: PC_PDB_2019 0x140d8af00
void Actor::DoCommand(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    if (!pCurrentProcess)
        return;
    pCurrentProcess->SetEvalTimer(0.0f);
    pCurrentProcess->ClearScriptHeadTrackTarget(this);
    bool bCheckPackage = true;
    BGSKeyword* pDogKeyword = DAT_1459d7190;
    bool bDogItem = false;
    if (pDogKeyword) {
        TBO_InstanceData* pInst = pExtraList->GetInstanceData();
        if (HasKeyword(pDogKeyword, pInst))
            bDogItem = true;
    }
    COMMAND_TYPE eCommand = pCurrentProcess->QCommandType();
    Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
    REFR_LOCK* pLock = apRef->GetLock();
    TESBoundObject* pItem = 0;
    DropDogItems();
    pCurrentProcess->SetPCapLineFired(false);
    TESBoundObject* pBase = apRef->pObjectReference;
    switch (pBase->cFormType) {
    case 0x2d:
        if (apRef != pPlayer) {
            if (pActor->IsHostileToActor(true)) {
                if (eCommand == 6) {
                    if (!bDogItem) {
                        ActorValueInfo* pCW = ActorValue::QInstance().pCARRY_WEIGHT;
                        float fCarryWeight = GetActorValue(*pCW);
                        float fWeight = GetWeightInContainer();
                        pItem = apRef->RemoveMostValuableItem(this, false, 0, false);
                        while (fCarryWeight > fWeight && pItem) {
                            pItem = apRef->RemoveMostValuableItem(this, false, 0, false);
                            fWeight = GetWeightInContainer();
                        }
                    } else {
                        pItem = apRef->RemoveMostValuableItem(this, false, DAT_1459d7200, bDogItem);
                    }
                    InitiateFavorPackage(pPlayer, (COMMAND_TYPE)6);
                    bCheckPackage = false;
                    if (!bDogItem) {
                        FUN_140e3a490(pCurrentProcess, apRef->fLocationZ - fLocationZ);
                        pCurrentProcess->FindSpecialIdletoPlay(*this, (DEFAULT_OBJECT)0x2b, apRef->pObjectReference, apRef);
                    }
                }
            } else if (pActor->GetShouldAttackActor(pPlayer, -1) && eCommand == 4) {
                if (pActor->GetOwner()) {
                    if (!pActor->IsAnOwner(pPlayer, true, false))
                        pPlayer->TrespassAlarm(pActor, pActor->GetOwner(), -1);
                } else {
                    pActor->AttackAlarm(pPlayer, false);
                }
                ForceDetect(pActor, true, DAT_142c4b1f0);
                if (StartCombat(pActor, 0)) {
                    void* pMemory = AllocateDefaultAlignedBytes(0x38);
                    if (pMemory) pMemory = FUN_1410a3db0(pMemory, pCombatController, pActor, 1);
                    pCombatController->SetDefaultTargetSelector(static_cast<CombatTargetSelector*>(pMemory));
                    TESPackage* pElevatorPackage = FUN_1405b3950(pObjectReference, this);
                    if (pCurrentProcess->GetCommandPackage() != pElevatorPackage)
                        pCurrentProcess->SetCommandPackage(0);
                    ActorValueInfo* pAV = ActorValue::QInstance().pWAITING_FOR_PLAYER;
                    SetActorValue(*pAV, 0.0f);
                    EvaluatePackage(true, false);
                    pCurrentProcess->SetIgnoringCombat(false);
                    if (pCombatController) {
                        pCombatController->UnPauseCombat();
                        PerformAction(0x96, 0);
                    }
                    if (!IsIgnoringCombat()) {
                        // Q14: the look-up goes through a reference handle copied from the combat target's handle.
                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
                        hTarget.iBits = hCurrentCombatTarget.iBits;
                        NiPointer<TESObjectREFR> spref;
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spref);
                        TESPackage* pPackage = FUN_1405b38f0(pObjectReference, this);
                        if (pPackage) {
                            if (pPackage != GetRunningPackage())
                                pCurrentProcess->InitiateCombatInterruptOverridePackage_MiddleHigh(*this, *pPackage, spref);
                        } else if (GetRunningPackage()) {
                            if (FUN_140718fa0(GetRunningPackage()) == 4) {
                                pCurrentProcess->ClearCurrentPackage(*this);
                                pCurrentProcess->ClearCurrentDataforProcess(this);
                            }
                        }
                    }
                    bCheckPackage = false;
                }
            } else if (pActor == this) {
                ActorValueInfo* pAV = ActorValue::QInstance().pWAITING_FOR_PLAYER;
                SetActorValue(*pAV, DAT_142c48d60);
            } else {
                pCurrentProcess->SetAwarePlayerTimer(DAT_14371ac58);
            }
        }
        break;
    case 0x1f:
        if (pLock && (pLock->uiFlags & 1)) {
            PACKAGE_OBJECT_TYPE eUseItem = (PACKAGE_OBJECT_TYPE)0;
            if (apRef->IsAnOwner(this, true, false)
                || (pLock->pKey && HasObjects(pLock->pKey, (PACKAGE_OBJECT_TYPE)0, 1, 0, eUseItem))) {
                pLock->SetLocked(false);
                apRef->AddLockChange();
            } else {
                SetAlerted(false);
                pCurrentProcess->ProcessGreet(this, (DIALOGUE_TYPE)4, (DIALOGUE_SUBTYPE)0x14, pPlayer, 0, false, false, true, false);
                pCurrentProcess->SetCommandPackage(0);
                ClearPath();
            }
            break;
        }
        if (!bDogItem) {
            ActorValueInfo* pCW = ActorValue::QInstance().pCARRY_WEIGHT;
            float fCarryWeight = GetActorValue(*pCW);
            pItem = apRef->RemoveMostValuableItem(this, false, 0, false);
            while (fCarryWeight > GetWeightInContainer() && pItem)
                pItem = apRef->RemoveMostValuableItem(this, false, 0, false);
        } else {
            pItem = apRef->RemoveMostValuableItem(this, false, DAT_1459d7200, false);
        }
        InitiateFavorPackage(pPlayer, eCommand);
        if (!bDogItem) {
            FUN_140e3a490(pCurrentProcess, apRef->fLocationZ - fLocationZ);
            pCurrentProcess->FindSpecialIdletoPlay(*this, (DEFAULT_OBJECT)0x2b, apRef->pObjectReference, apRef);
        }
        bCheckPackage = false;
        break;
    case 0x20:
        if (pLock && (pLock->uiFlags & 1)) {
            PACKAGE_OBJECT_TYPE eUseItem = (PACKAGE_OBJECT_TYPE)0;
            if (apRef->IsAnOwner(this, true, false)
                || (pLock->pKey && HasObjects(pLock->pKey, (PACKAGE_OBJECT_TYPE)0, 1, 0, eUseItem))) {
                pLock->SetLocked(false);
                apRef->AddLockChange();
            } else {
                SetAlerted(false);
                pCurrentProcess->ProcessGreet(this, (DIALOGUE_TYPE)4, (DIALOGUE_SUBTYPE)0x14, pPlayer, 0, false, false, true, false);
                pCurrentProcess->SetCommandPackage(0);
                pCurrentProcess->SetPCapLineFired(false);
                ClearPath();
            }
        }
        break;
    case 0x24:
        if (eCommand == 3) {
            ComputenewRangeDistance();
            pCurrentProcess->SetAwarePlayerTimer(DAT_14371ac40);
            break;
        }
    case 0x2a:
    case 0x37:
        if (eCommand != 3 && eCommand != 7 && eCommand != 10 && eCommand != 12)
        {
            ActorValueInfo* pAV = ActorValue::QInstance().pWAITING_FOR_PLAYER;
            SetActorValue(*pAV, DAT_142c48d60);
        }
        break;
    case 0x29:
        if (eCommand != 5) {
            apRef->ActivateRef(this, 0, 1, false, false, false);
            pItem = pBase->pActivateObject;
            InitiateFavorPackage(pPlayer, eCommand);
        }
        break;
    case 0x1d:
    case 0x1e:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x2b:
    case 0x2c:
    case 0x30:
    case 0x32:
    case 0x33:
        InitiateFavorPackage(pPlayer, eCommand);
        bCheckPackage = false;
        if (eCommand == 6 && bDogItem) {
            BGSKeyword* pFetchKeyword = DAT_1459d71c8;
            BGSKeyword* pSkipKeyword = DAT_1459d7200;
            BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(apRef->pObjectReference);
            bool bHasFetch = false;
            if (pFetchKeyword && pKeywordForm) {
                TBO_InstanceData* pInst = apRef->pExtraList->GetInstanceData();
                bHasFetch = pKeywordForm->HasKeyword(pFetchKeyword, pInst);
            }
            if (bHasFetch) {
                if (pSkipKeyword) {
                    TBO_InstanceData* pInst = apRef->pExtraList->GetInstanceData();
                    if (pKeywordForm->HasKeyword(pSkipKeyword, pInst))
                        break;
                }
                if (DAT_1436ea3d8)
                    pCurrentProcess->SetCurrentRetrieveTarget(apRef, this);
            } else if (GetProcessLevel() == 0
                       && (!pCombatController || pCombatController->bCombatPaused || pCombatController->bStartedCombat)) {
                FUN_140e3a490(pCurrentProcess, apRef->fLocationZ - fLocationZ);
                pCurrentProcess->FindSpecialIdletoPlay(*this, (DEFAULT_OBJECT)0x2b, apRef->pObjectReference, apRef);
                pCurrentProcess->SetCurrentRetrieveTarget(apRef, this);
                apRef->pExtraList->SetExtraFlag((EXTRA_FLAGS_ENUM)2, true);
                break;
            }
        }
    default:
        if (eCommand != 5)
            apRef->ActivateRef(this, 0, FUN_14008b350(apRef->pExtraList), false, false, false);
        break;
    }

    pPlayer->SetCurrentCommandTarget(0);
    if (bCheckPackage && !(FUN_140e398c0(pCurrentProcess) > 0.0f)) {
        TESPackage* pElevatorPackage = FUN_1405b3950(pObjectReference, this);
        if (pCurrentProcess->GetCommandPackage() != pElevatorPackage) {
            pCurrentProcess->SetCommandType((COMMAND_TYPE)0);
            pCurrentProcess->SetCommandPackage(0);
            EvaluatePackage(true, false);
        }
    }
    if (pItem && bDogItem) {
        BGSKeyword* pFetchKeyword = DAT_1459d71c8;
        BGSKeyword* pSkipKeyword = DAT_1459d7200;
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(pItem);
        if (pFetchKeyword && pKeywordForm && pKeywordForm->HasKeyword(pFetchKeyword, 0)) {
            if (pSkipKeyword) {
                TBO_InstanceData* pInst = apRef->pExtraList->GetInstanceData();
                if (pKeywordForm->HasKeyword(pSkipKeyword, pInst))
                    return;
            }
            if (DAT_1436ea3d8)
                pCurrentProcess->SetCurrentRetrieveTarget(pItem, this);
            return;
        }
        ModelHandle handle;
        NiAVObject* pModel = 0;
        if (FUN_141c8e190(FUN_140323890(pItem, 0), &handle.entry))
            pModel = handle.entry->pModel;
        if (!pModel && FUN_141c8df60(FUN_140323890(pItem, 0), &handle.entry, LoadArgs(7)) == 0 && handle.entry)
            pModel = handle.entry->pModel;
        if (pModel)
            QueueAttachDogObject((ENUM_FORM_ID)apRef->pObjectReference->cFormType, pModel, pItem);
    }
}
}   // namespace f4m_140d8af00
