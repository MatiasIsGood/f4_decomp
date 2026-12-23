// src/f4staging/f4blk_140df0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140dff330
namespace f4m_140dff330 {
class Actor;
class PlayerCharacter;
class TaskQueueInterface;

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" uint32_t DAT_145aa4390;
extern "C" TaskQueueInterface* DAT_145ac64f0;

enum MEM_CONTEXT { kCombatUpdateContext = 0x71 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class CombatController {
public:
    void CacheActorHandles();
    void UnCacheActorHandles();
    void UpdateTarget();
    bool ShouldStopCombat();
    void Update();
    void UpdateLow();

    char beforeTargetHandle[0x6c];
    uint32_t targetHandle;
    char beforePaused[0x18b - 0x70];
    bool paused;
};

class AIProcess {
public:
    bool IsInCombatFurniture() const;
};

class TaskQueueInterface {
public:
    void QueueActorStopCombat(Actor& actor);
};

enum PROCESS_TYPE { kHighProcess = 0 };
extern "C" PROCESS_TYPE FUN_140db8920(const Actor* actor);

class Actor {
public:
    virtual void UpdateCombat();
    bool IsIgnoringCombat() const;
    bool IsBeingRidden() const;
    bool QMountCanEnterCombat() const;
    bool IsInSittingSleepingState(bool includeTransitions);
    void UpdateCombatData();

private:
    enum { kLifeStateMask = 0xf << 17, kRestrained = 6 << 17 };
    struct Dispatch {
        void* beforeIsDead[0x600 / sizeof(void*)];
        bool (*isDead)(const Actor*, bool);
        void* beforeInitiateGetUpPackage[(0x7c8 - 0x608) / sizeof(void*)];
        void (*initiateGetUpPackage)(Actor*);
        void* beforeIsInCombat[(0x7f0 - 0x7d0) / sizeof(void*)];
        bool (*isInCombat)(const Actor*);
    };

    const Dispatch& GetDispatch() const { return **reinterpret_cast<const Dispatch* const*>(this); }
    bool SkipsCombatUpdate() const { return (formFlags >> 21) & 1; }

    char beforeFormFlags[0x10 - sizeof(void*)];
    uint32_t formFlags;
    char beforeLifeState[0x130 - 0x14];
    uint32_t lifeState;
    char beforeProcess[0x300 - 0x134];
    AIProcess* currentProcess;
    char beforeController[0x328 - 0x308];
    CombatController* combatController;
};

class PlayerCharacter : public Actor {};

// src: PC_PDB_2019 0x140dff330
void Actor::UpdateCombat()
{
    if (SkipsCombatUpdate())
        return;

    CombatController* controller = combatController;
    bool stopCombat = true;
    if (!GetDispatch().isDead(this, true) && currentProcess && (!IsBeingRidden() || QMountCanEnterCombat())) {
        if (controller) {
            AutoMemContext context(kCombatUpdateContext);
            controller->CacheActorHandles();
            controller->UpdateTarget();
            stopCombat = controller->ShouldStopCombat();
            if (!stopCombat && (lifeState & kLifeStateMask) != kRestrained &&
                (controller->targetHandle != DAT_145aa4390 || !DAT_145aa4388->IsIgnoringCombat())) {
                if (IsInSittingSleepingState(true) && GetDispatch().isInCombat(this) && !controller->paused &&
                    !currentProcess->IsInCombatFurniture()) {
                    GetDispatch().initiateGetUpPackage(this);
                }
                if (FUN_140db8920(this) == kHighProcess)
                    controller->Update();
                else
                    controller->UpdateLow();
            }
            controller->UnCacheActorHandles();
        }
    }

    if (stopCombat && controller)
        DAT_145ac64f0->QueueActorStopCombat(*this);
    UpdateCombatData();
}
}   // namespace f4m_140dff330

// @f4 0x140dff4d0
namespace f4m_140dff4d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_COMBAT = 0x71 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE = 0 };

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

class TESObjectREFR;
class Actor;
class TESPackage;
class BGSAction;
class ActorValueInfo;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(uint32_t auiHandle) { this->uiHandle = auiHandle; return *this; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    template <class U> bool operator==(U* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(ahHandle, spResult);
    return spResult;
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue
{
public:
    char pad000[0xd8];
    ActorValueInfo* pHealth;
};

class BGSDefaultObjectManager
{
public:
    char pad000[0x4d0];
    BGSAction* pActionIdle;
};

class TESForm
{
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
    virtual void Unk_02e();
    virtual void Unk_02f();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03a();
    virtual void Unk_03b();
    virtual void Unk_03c();
    virtual void Unk_03d();
    virtual void Unk_03e();
    virtual void Unk_03f();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04a();
    virtual void Unk_04b();
    virtual void Unk_04c();
    virtual void Unk_04d();
    virtual void Unk_04e();
    virtual void Unk_04f();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05a();
    virtual void Unk_05b();
    virtual void* GetMountedFurniture() const;
    virtual void Unk_05d();
    virtual void Unk_05e();
    virtual void Unk_05f();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06a();
    virtual void Unk_06b();
    virtual void Unk_06c();
    virtual void Unk_06d();
    virtual void Unk_06e();
    virtual void Unk_06f();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07a();
    virtual void Unk_07b();
    virtual void Unk_07c();
    virtual void Unk_07d();
    virtual void Unk_07e();
    virtual void Unk_07f();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08a();
    virtual void Unk_08b();
    virtual void Unk_08c();
    virtual void Unk_08d();
    virtual void Unk_08e();
    virtual void Unk_08f();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09a();
    virtual void Unk_09b();
    virtual void Unk_09c();
    virtual void Unk_09d();
    virtual void Unk_09e();
    virtual void Unk_09f();
    virtual void Unk_0a0();
    virtual void Unk_0a1();
    virtual void Unk_0a2();
    virtual void Unk_0a3();
    virtual void Unk_0a4();
    virtual void Unk_0a5();
    virtual void Unk_0a6();
    virtual void Unk_0a7();
    virtual void Unk_0a8();
    virtual void Unk_0a9();
    virtual void Unk_0aa();
    virtual void Unk_0ab();
    virtual void Unk_0ac();
    virtual void Unk_0ad();
    virtual void Unk_0ae();
    virtual void Unk_0af();
    virtual void Unk_0b0();
    virtual void Unk_0b1();
    virtual void Unk_0b2();
    virtual void Unk_0b3();
    virtual void Unk_0b4();
    virtual void Unk_0b5();
    virtual void Unk_0b6();
    virtual void Unk_0b7();
    virtual void Unk_0b8();
    virtual void Unk_0b9();
    virtual void Unk_0ba();
    virtual void Unk_0bb();
    virtual void Unk_0bc();
    virtual void Unk_0bd();
    virtual void Unk_0be();
    virtual void Unk_0bf();
    virtual bool GetIsCommandable(bool abCheck);
    virtual void Unk_0c1();
    virtual void Unk_0c2();
    virtual void Unk_0c3();
    virtual void Unk_0c4();
    virtual void Unk_0c5();
    virtual void Unk_0c6();
    virtual void Unk_0c7();
    virtual void Unk_0c8();
    virtual void Unk_0c9();
    virtual void Unk_0ca();
    virtual void Unk_0cb();
    virtual void Unk_0cc();
    virtual void Unk_0cd();
    virtual void Unk_0ce();
    virtual void Unk_0cf();
    virtual void Unk_0d0();
    virtual void Unk_0d1();
    virtual void Unk_0d2();
    virtual void Unk_0d3();
    virtual void Unk_0d4();
    virtual void Unk_0d5();
    virtual void Unk_0d6();
    virtual void Unk_0d7();
    virtual void Unk_0d8();
    virtual void Unk_0d9();
    virtual void Unk_0da();
    virtual void Unk_0db();
    virtual void Unk_0dc();
    virtual void Unk_0dd();
    virtual void Unk_0de();
    virtual void Unk_0df();
    virtual void Unk_0e0();
    virtual void Unk_0e1();
    virtual void Unk_0e2();
    virtual void Unk_0e3();
    virtual void Unk_0e4();
    virtual void Unk_0e5();
    virtual void Unk_0e6();
    virtual void Unk_0e7();
    virtual void Unk_0e8();
    virtual void Unk_0e9();
    virtual void Unk_0ea();
    virtual void Unk_0eb();
    virtual void Unk_0ec();
    virtual void Unk_0ed();
    virtual void Unk_0ee();
    virtual void Unk_0ef();
    virtual void Unk_0f0();
    virtual void Unk_0f1();
    virtual void Unk_0f2();
    virtual void Unk_0f3();
    virtual void Unk_0f4();
    virtual void Unk_0f5();
    virtual void Unk_0f6();
    virtual void Unk_0f7();
    virtual void Unk_0f8();
    virtual void Unk_0f9();
    virtual void Unk_0fa();
    virtual void Unk_0fb();
    virtual void Unk_0fc();
    virtual void Unk_0fd();
    virtual bool GetIsGuard() const;
    virtual void Unk_0ff();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void SetInCombatState(bool abInCombat);

    char pad08[0x18];
};

class BSHandleRefObject
{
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad030[0x110 - 0x30];
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;
    BSPointerHandle<TESObjectREFR> GetIdleTarget() const { return FUN_140e2a230(); }
    void FUN_140e43f50(int aiDelta);
    void SetNumberGuardsArresting(int aiDelta) { FUN_140e43f50(aiDelta); }
    bool FUN_140e2adb0() const;
    bool GetPackageIdleDone() const { return FUN_140e2adb0(); }
    void FUN_140e2add0(bool abAlert);
    void SetAlert(bool abAlert) { FUN_140e2add0(abAlert); }
    void FUN_140e2a1e0(float afTimer);
    void SetEssentialDownTimer(float afTimer) { FUN_140e2a1e0(afTimer); }
    void FUN_140e2a4f0(bool abAggressor);
    void SetIsAggressor(bool abAggressor) { FUN_140e2a4f0(abAggressor); }
    void SetRegenDelay(const ActorValueInfo& arInfo, float afDelay);
    void ClearCombatHeadTrackTarget(Actor* apActor);
};

class CombatController
{
public:
    ~CombatController();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class CombatManager
{
public:
    void RemoveCombatant(Actor* apActor);
};

class bhkCharacterController
{
public:
    char pad000[0x300];
    uint32_t uiFlags;
    bool GetFlag28() const { return (uiFlags >> 28) & 1; }
    void ClearFlag14() { uiFlags &= ~0x4000; }

};

extern CombatManager* DAT_1459d9dc8;
extern float DAT_14371af58;

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;


int FUN_140718fa0(TESPackage* apPackage);

class Actor : public TESObjectREFR
{
public:
    void StopCombat();
    bool IsPlayerResistingArrest();
    bool GetCanDoFavor(bool abCheck) const;
    bool GetEssential(bool abCheck) const;
    void RestoreFullHealthAndConditions();
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
    bool PerformAction(BGSAction* apAction, TESObjectREFR* apTarget);
    TESPackage* GetCurrentPackage() const;
    void EvaluatePackage(bool abImmediate, bool abResetAI);
    void ResetRegenDelay(const ActorValueInfo& arInfo, const ActorValueInfo& arDamagedInfo) { pCurrentProcess->SetRegenDelay(arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo)); }
    void SetFaceToArchetypeExpression();
    bhkCharacterController* GetCharController() const;

    bool GetIgnoreEssential() const { return (uiFlags >> 5) & 1; }

    bool GetArrestFlag() const { return (uiActorFlags2d0 >> 30) & 1; }
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)((uiStateFlags >> 17) & 0xf); }
    bool IsBleedingOut() const { return GetLifeState() == ACTOR_LIFE_STATE_ESSENTIAL_DOWN || GetLifeState() == ACTOR_LIFE_STATE_BLEEDOUT; }

    char pad110[0x130 - 0x110];
    uint32_t uiStateFlags;
    char pad134[0x2d0 - 0x134];
    uint32_t uiActorFlags2d0;
    char pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
    char pad308[0x328 - 0x308];
    CombatController* pCombatController;
    char pad330[0x380 - 0x330];
    BSPointerHandle<Actor> hCurrentCombatTarget;

    char pad384[0x43c - 0x384];
    uint32_t uiFlags;
    uint32_t uiMoreFlags;

protected:
    float GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const;
};

class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }
    void RemoveActorFromPlayercombatList(Actor* apActor);
};

// src: PC_PDB_2019 0x140dff4d0
void Actor::StopCombat()
{
    AutoMemContext context(MEM_CONTEXT_COMBAT);
    if (GetArrestFlag() && IsPlayerResistingArrest() && GetIsGuard() && pCurrentProcess &&
        GetRefSmartPointer(pCurrentProcess->FUN_140e2a230()) == PlayerCharacter::GetSingleton())
        PlayerCharacter::GetSingleton()->pCurrentProcess->SetNumberGuardsArresting(-1);
    if (GetIsGuard()) {
        if (GetMountedFurniture())
            uiMoreFlags |= 0x4000;
        if (pCurrentProcess && GetCanDoFavor(true) && !IsBleedingOut() && !pCurrentProcess->GetPackageIdleDone()) {
            pCurrentProcess->SetAlert(true);
            pCurrentProcess->SetEssentialDownTimer(DAT_14371af58);
        }
    }
    PlayerCharacter::GetSingleton()->RemoveActorFromPlayercombatList(this);
    SetInCombatState(false);
    if (pCombatController) {
        DAT_1459d9dc8->RemoveCombatant(this);
        delete pCombatController;
        pCombatController = 0;
        hCurrentCombatTarget = 0;

        if (!GetIgnoreEssential() && GetEssential(true) && !GetIsCommandable(false))
            RestoreFullHealthAndConditions();
        NiPointer<TESObjectREFR> spself = GetRefSmartPointer(GetHandle());
        if (spself) {
            NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
            PerformAction(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pActionIdle, 0);
            TESPackage* pPackage = GetCurrentPackage();
            if (pPackage && FUN_140718fa0(pPackage) == 4)
                EvaluatePackage(false, false);
        }
        if (pCurrentProcess)
            ResetRegenDelay(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth, *BSTSingletonImplicit<ActorValue>::QInstance().pHealth);
    }
    if (pCurrentProcess) {
        if (!GetIsCommandable(false) && GetLifeState() != ACTOR_LIFE_STATE_DYING)
            pCurrentProcess->SetIsAggressor(false);
        pCurrentProcess->ClearCombatHeadTrackTarget(this);
        SetFaceToArchetypeExpression();
    }
    bhkCharacterController* pController = GetCharController();
    if (pController && !pController->GetFlag28())
        pController->ClearFlag14();
}
}   // namespace f4m_140dff4d0

// @f4 0x140dff9a0
namespace f4m_140dff9a0 {
class TESForm;
class BGSEquipSlot;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object = nullptr, TBO_InstanceData* data = nullptr);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    volatile long refCount;
};

class EquippedItemData : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSEquipIndex {
public:
    BGSEquipIndex() : index(uint32_t(-1)) {}

private:
    uint32_t index;
};

class EquippedItem {
public:
    EquippedItem() : item(), equipSlot(nullptr), equipIndex(), equippedData() {}

    BGSObjectInstance item;

private:
    BGSEquipSlot* equipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<EquippedItemData> equippedData;
};

class AIProcess {
public:
    bool GetEquippedItem(BGSEquipIndex index, EquippedItem& item) const;
};

class Actor {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipIndex index) const;

private:
    uint8_t actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dff9a0
BGSObjectInstance Actor::GetEquippedItem(BGSEquipIndex index) const {
    EquippedItem equipped;
    return pCurrentProcess && pCurrentProcess->GetEquippedItem(index, equipped) ? equipped.item : BGSObjectInstance();
}
}   // namespace f4m_140dff9a0

// @f4 0x140dffdd0
namespace f4m_140dffdd0 {
class TESForm
{
public:
    virtual ~TESForm();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class BGSEquipSlot;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class BGSEquipType : public BaseFormComponent
{
public:
    // slot 7 (the name of the static GetEquipSlot that takes a BGSObjectInstance)
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;
};

class TESObjectWEAP : public TESForm
{
public:
    // The BGSEquipType component (+0xf0).
    BGSEquipType* QEquipType() { return reinterpret_cast<BGSEquipType*>(reinterpret_cast<char*>(this) + 0xf0); }
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}

    unsigned int uiIndex;
};

extern const BGSEquipIndex DAT_1436e000c; // no equip index

class TESRace
{
public:
    // The race's unarmed weapon (+0x5f8).
    TESObjectWEAP* QUnarmedWeapon() const { return *reinterpret_cast<TESObjectWEAP* const*>(reinterpret_cast<const char*>(this) + 0x5f8); }
};

// Closure of the lambda GetWeaponEquipIndex passes to AIProcess::ForEachEquippedWeapon
// (<lambda_442f7f95844615465a3f1b47637b287b>): the result and the weapon, by reference.
struct WeaponEquipIndexLambda
{
    WeaponEquipIndexLambda(BGSEquipIndex& arkIndex, const BGSObjectInstanceT<TESObjectWEAP>& arkWeapon) : rkIndex(arkIndex), rkWeapon(arkWeapon) {}

    BGSEquipIndex& rkIndex;
    const BGSObjectInstanceT<TESObjectWEAP>& rkWeapon;
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
    // AIProcess::ForEachEquippedWeapon<lambda> (the map has no name for this instance)
    void FUN_140e0bef0(const WeaponEquipIndexLambda& akFunctor);
};

class TESObjectREFR : public TESForm
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    // Slots 1 to 144 are not called here.
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual TESRace* FUN_140db91f0() const; // slot 145: the race (the power armor race when there is one)

    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

// src: PC_PDB_2019 0x140dffdd0
BGSEquipIndex Actor::GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const
{
    BGSEquipIndex kIndex = DAT_1436e000c;
    if (QCurrentProcess())
    {
        BGSObjectInstanceT<TESObjectWEAP> kUnarmed(FUN_140db91f0()->QUnarmedWeapon(), 0);
        bool bUnarmed = kUnarmed.pObject &&
                        (!arWeapon.pObject || (kUnarmed.pObject == arWeapon.pObject && kUnarmed.spInstanceData.pObject == arWeapon.spInstanceData.pObject)) &&
                        QCurrentProcess()->GetEquippedItem(static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject)).pObject == 0;
        if (bUnarmed)
            kIndex = GetEquipIndex(static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject));
        else
            QCurrentProcess()->FUN_140e0bef0(WeaponEquipIndexLambda(kIndex, arWeapon));
    }
    return kIndex;
}
}   // namespace f4m_140dffdd0

// @f4 0x140dfff60
namespace f4m_140dfff60 {
// src: PC_PDB_2019 0x140dfff60

extern uint32_t DAT_1436e000c;

struct LockGuard_140dfff60 {
    explicit LockGuard_140dfff60(BSSpinLock* l) : target(l) {
        if (target) {
            target->Lock();
        }
    }
    ~LockGuard_140dfff60() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Pair_140dfff60 {
    uint8_t* m_tag;
    uint32_t*** m_ptr;
};

class Sub_140dfff60 {
public:
    void FUN_140e09f20(Pair_140dfff60& pair);
};

class Inner_140dfff60 {
public:
    BSSpinLock* FUN_140e7ace0();
    Sub_140dfff60* FUN_140e7ad00();
};

class Host_140dfff60 {
public:
    uint32_t* Get_140dfff60(uint32_t* a_out);

    uint8_t m_unk00[0x300];
    Inner_140dfff60* m_inner;
};

uint32_t* Host_140dfff60::Get_140dfff60(uint32_t* a_out) {
    *a_out = DAT_1436e000c;
    Inner_140dfff60* inner = m_inner;
    if (inner) {
        uint32_t* val = a_out;
        uint32_t** localPtr = &val;
        uint8_t tag = 0x2b;
        LockGuard_140dfff60 guard(inner->FUN_140e7ace0());
        Sub_140dfff60* sub = inner->FUN_140e7ad00();
        if (sub) {
            Pair_140dfff60 p;
            p.m_tag = &tag;
            p.m_ptr = &localPtr;
            sub->FUN_140e09f20(p);
        }
    }
    return a_out;
}
}   // namespace f4m_140dfff60
