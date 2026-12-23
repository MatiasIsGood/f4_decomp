// src/f4staging/f4blk_141150000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include <float.h>

// @f4 0x14115f150
namespace f4m_14115f150 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern __declspec(thread) int64_t DAT_146a8c8f0;
void FUN_140c63910(uint64_t, uint64_t);

void FUN_14115f150(uint64_t *argument1)

{
  uint32_t *destination1;
  FUN_140c63910((uint64_t)(*argument1),(uint64_t)(0));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)argument1[2] + 0x60)))((uint64_t)((int64_t *)argument1[2]), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (DAT_146a8c8f0 + 0x158) + 0x68)));
  if (argument1[3] != 0) {
    destination1 = (uint32_t *)(argument1[3] + 0x34);
    *destination1 = *destination1 & 0xfffffebf;
  }
  return;
}
}   // namespace f4m_14115f150

// @f4 0x14115f1c0
namespace f4m_14115f1c0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) int64_t DAT_146a8c8f0;

uint64_t FUN_14115f1c0(int64_t argument1,uint64_t argument2)

{
  (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (DAT_146a8c8f0 + 0x158) + 0x68)));
  return argument2;
}
}   // namespace f4m_14115f1c0

// @f4 0x14115f210
namespace f4m_14115f210 {
class MagicSystem
{
public:
    enum CastingType : int;
};
class MagicItem
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual void unkVirtual08();
    virtual void unkVirtual09();
    virtual void unkVirtual0a();
    virtual void unkVirtual0b();
    virtual void unkVirtual0c();
    virtual void unkVirtual0d();
    virtual void unkVirtual0e();
    virtual void unkVirtual0f();
    virtual void unkVirtual10();
    virtual void unkVirtual11();
    virtual void unkVirtual12();
    virtual void unkVirtual13();
    virtual void unkVirtual14();
    virtual void unkVirtual15();
    virtual void unkVirtual16();
    virtual void unkVirtual17();
    virtual void unkVirtual18();
    virtual void unkVirtual19();
    virtual void unkVirtual1a();
    virtual void unkVirtual1b();
    virtual void unkVirtual1c();
    virtual void unkVirtual1d();
    virtual void unkVirtual1e();
    virtual void unkVirtual1f();
    virtual void unkVirtual20();
    virtual void unkVirtual21();
    virtual void unkVirtual22();
    virtual void unkVirtual23();
    virtual void unkVirtual24();
    virtual void unkVirtual25();
    virtual void unkVirtual26();
    virtual void unkVirtual27();
    virtual void unkVirtual28();
    virtual void unkVirtual29();
    virtual void unkVirtual2a();
    virtual void unkVirtual2b();
    virtual void unkVirtual2c();
    virtual void unkVirtual2d();
    virtual void unkVirtual2e();
    virtual void unkVirtual2f();
    virtual void unkVirtual30();
    virtual void unkVirtual31();
    virtual void unkVirtual32();
    virtual void unkVirtual33();
    virtual void unkVirtual34();
    virtual void unkVirtual35();
    virtual void unkVirtual36();
    virtual void unkVirtual37();
    virtual void unkVirtual38();
    virtual void unkVirtual39();
    virtual void unkVirtual3a();
    virtual void unkVirtual3b();
    virtual void unkVirtual3c();
    virtual void unkVirtual3d();
    virtual void unkVirtual3e();
    virtual void unkVirtual3f();
    virtual void unkVirtual40();
    virtual void unkVirtual41();
    virtual void unkVirtual42();
    virtual void unkVirtual43();
    virtual void unkVirtual44();
    virtual void unkVirtual45();
    virtual void unkVirtual46();
    virtual void unkVirtual47();
    virtual void unkVirtual48();
    virtual void unkVirtual49();
    virtual void unkVirtual4a();
    virtual void unkVirtual4b();
    virtual void unkVirtual4c();
    virtual void unkVirtual4d();
    virtual void unkVirtual4e();
    virtual void unkVirtual4f();
    virtual void unkVirtual50();
    virtual void unkVirtual51();
    virtual void unkVirtual52();
    virtual void unkVirtual53();
    virtual void unkVirtual54();
    virtual void unkVirtual55();
    virtual void unkVirtual56();
    virtual void unkVirtual57();
    virtual void unkVirtual58();
    virtual void unkVirtual59();
    virtual void unkVirtual5a();
    virtual void unkVirtual5b();
    virtual void unkVirtual5c();
    virtual void unkVirtual5d();
    virtual void unkVirtual5e();
    virtual void unkVirtual5f();
    virtual void unkVirtual60();
    virtual void unkVirtual61();
    virtual void unkVirtual62();
    virtual void unkVirtual63();
    virtual void unkVirtual64();
    virtual void unkVirtual65();
    virtual void unkVirtual66();
    virtual void unkVirtual67();
    virtual void unkVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105
};
class CombatBehaviorContextMagic
{
public:
    MagicSystem::CastingType FUN_14115f210() const;

    uint64_t unk00;
    MagicItem* magicItem;       // 0x08
};

// Selector of the "Casting Type Selector" node.
MagicSystem::CastingType CombatBehaviorContextMagic::FUN_14115f210() const
{
    return magicItem->GetCastingType();
}
}   // namespace f4m_14115f210

// @f4 0x14115f3c0
namespace f4m_14115f3c0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatState: whether the target is detected at 0x22; name assumed)
class CombatState
{
public:
    char cData[0x22];
    bool bTargetDetected;   // 0x22
};

// src: PC_PDB_2019 (CombatController: pCombatState 0x48, hAttacker 0x68, hTarget 0x6c, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x48];
    CombatState* pCombatState;              // 0x48
    char cControllerData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    BSPointerHandle<Actor> hTarget;         // 0x6c
    char cControllerData2[0x178 - 0x70];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatMagicCaster: slot 10 gives the target of the spell; its name assumed)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual CombatTargetPtrProxy GetTarget(CombatController* apController) const;   // slot 10
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic, 32 bytes: spCaster at 0x10)
class CombatBehaviorContextMagic
{
public:
    bool CheckDetection() const;

    char cContextData[0x10];
    NiPointer<CombatMagicCaster> spCaster;   // 0x10
};

// Whether the target can be cast at: true unless it is the controller's target and is not detected.
// src: PC_PDB_2019 0x14115f3c0
bool CombatBehaviorContextMagic::CheckDetection() const
{
    bool bDetected = true;
    const CombatTargetPtrProxy kTarget = spCaster->GetTarget(DAT_146a8c8f0->pContext->pController);
    CombatTargetPtr sptarget(kTarget);
    CombatController* pController = DAT_146a8c8f0->pContext->pController;
    if (sptarget.pActor)
    {
        const unsigned int uiTarget = pController->hTarget.kHandle.uiBits;
        if (sptarget->GetHandle().kHandle.uiBits == uiTarget)
            bDetected = pController->pCombatState->bTargetDetected;
    }
    return bDetected;
}
}   // namespace f4m_14115f3c0

// @f4 0x14115f4b0
namespace f4m_14115f4b0 {
// src: PC_PDB_2019 0x14115f4b0

class Actor;
class HandleManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

struct ActorLayout {
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    operator T*() const { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw()
{
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle const& handle, NiPointer<Actor>& out) throw();
};

struct PlayerHolder {
    char m_pad00[0x6c];
    unsigned int m_handle;
    char m_pad01[0x180 - 0x70];
    void* m_pDirect;
};

struct PlayerInner {
    char m_pad00[0x68];
    PlayerHolder* m_pHolder;
};

struct PlayerManager {
    char m_pad00[0x158];
    PlayerInner* m_pInner;
};

extern "C" __declspec(thread) PlayerManager* DAT_146a8c8f0;

struct TargetResult {
    void* m_p00;
    ActorPtrHandle m_handle;
};

class CombatMagicCaster {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void GetTarget(TargetResult& out, PlayerHolder* holder);
};

class CombatProjectileAimController {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual bool CheckAim(float angle);
};

class CombatBehaviorContextMagic {
public:
    void* m_p00;
    void* m_p08;
    CombatMagicCaster* m_spCaster;
    CombatProjectileAimController* m_spAimController;

    bool CheckAim(float afMaxAngle) const throw();
};

// src: PC_PDB_2019 0x14115f4b0
bool CombatBehaviorContextMagic::CheckAim(float afMaxAngle) const throw()
{
    bool result = true;
    if (m_spAimController)
    {
        TargetResult target;
        PlayerHolder* holder = DAT_146a8c8f0->m_pInner->m_pHolder;
        m_spCaster->GetTarget(target, holder);

        NiPointer<Actor> sptarget;
        if (target.m_handle.m_handle.m_handle)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.m_handle, sptarget);

        Actor* pTarget = sptarget.m_pObject;
        result = m_spAimController->CheckAim(afMaxAngle);
        if (pTarget)
            releaseActor(pTarget);
    }
    return result;
}
}   // namespace f4m_14115f4b0

// @f4 0x14115f580
namespace f4m_14115f580 {
class CombatController;
class CombatMagicCaster
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual bool CheckCast(CombatController* controller);       // slot 8
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;      // the combat behavior thread that runs now

class CombatBehaviorContextMagic
{
public:
    bool FUN_14115f580() const;

    uint64_t unk00, unk08;
    CombatMagicCaster* caster;          // 0x10
};

// Asks the caster with the combat controller of the behavior that runs now.
bool CombatBehaviorContextMagic::FUN_14115f580() const
{
    CombatController* controller = DAT_146a8c8f0->behavior->controller;
    return caster->CheckCast(controller);
}
}   // namespace f4m_14115f580

// @f4 0x14115f5c0
namespace f4m_14115f5c0 {
// Per-thread object holding the world state (TLS offset 0x8f0).  src: reasoned name
extern "C" { extern __declspec(thread) void* DAT_146a8c8f0; }

// Scale applied to the sampled value.  src: reasoned name
extern "C" float DAT_143721da0;

// Virtual table of the first object.  src: reasoned name
struct FirstVtbl {
    void* pad000[0x16];                 // +0x00 .. +0xaf
    int (*isReady)(void* self);         // +0xb0
};

struct First {
    FirstVtbl* vtable;
};

// Virtual table of the second object.  src: reasoned name
struct SecondVtbl {
    void* pad000[8];                            // +0x00 .. +0x3f
    float (*sample)(void* self, void* context); // +0x40
};

struct Second {
    SecondVtbl* vtable;
};

// Object sampled by this function.  src: reasoned name
struct Sampler {
    First* first;       // +0
    char pad008[8];
    Second* second;     // +0x10
};

// Returns the scaled sample from the thread's world state.  src: reasoned name
float FUN_14115f5c0(Sampler* self)
{
    First* first = self->first;
    if (!first->vtable->isReady(first)) {
        float scale = DAT_143721da0;
        Second* second = self->second;
        void* world = DAT_146a8c8f0;
        void* holder = *(void**)((char*)world + 0x158);
        void* context = *(void**)((char*)holder + 0x68);
        return second->vtable->sample(second, context) * scale;
    }
    return 0.0f;
}
}   // namespace f4m_14115f5c0

// @f4 0x14115f890
namespace f4m_14115f890 {
struct SaveStream;
struct SavedReference;
struct SavedPathA;
struct SavedPathB;

// Object with a numeric ID at virtual slot 22.
class IdentifiedObject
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual uint32_t GetID();
};

void FUN_140d09eb0(SaveStream* stream, void* data, uint32_t size, uint32_t count, uint32_t flags);
void FUN_140d09aa0(SaveStream* stream, SavedReference* reference, uint32_t flags);
void FUN_14108bad0(SaveStream* stream, SavedPathA* path);
void FUN_14108bbf0(SaveStream* stream, SavedPathB* path);

struct PathSaveState
{
    IdentifiedObject* owner;
    SavedReference* reference;  // 0x08
    SavedPathA* firstPath;      // 0x10
    SavedPathB* secondPath;     // 0x18

    void FUN_14115f890(SaveStream* stream);
};

void FUN_141164550(PathSaveState* state, SaveStream* stream);

// Writes the base state, the owner ID, the reference and both paths.
void PathSaveState::FUN_14115f890(SaveStream* stream)
{
    FUN_141164550(this, stream);
    uint32_t ownerID = owner->GetID();
    FUN_140d09eb0(stream, &ownerID, 4, 4, 0);
    FUN_140d09aa0(stream, reference, 0);
    FUN_14108bad0(stream, firstPath);
    FUN_14108bbf0(stream, secondPath);
}
}   // namespace f4m_14115f890

// @f4 0x14115fac0
namespace f4m_14115fac0 {
class CombatController;

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    bool CheckRange() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic: the aim controller at 0x18)
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const throw();
    bool CastSpell(bool abImmediate) const throw();

    char cContextData[0x18];
    CombatProjectileAimController* pAimController;   // 0x18
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStackEntries
{
    unsigned int uiAllocSize;
    unsigned int uiPad04;
    union
    {
        CombatBehaviorStackEntry* pHeap;
        CombatBehaviorStackEntry kLocal[1];
    };

    const CombatBehaviorStackEntry* GetData() const { return (uiAllocSize & 0x80000000) ? kLocal : pHeap; }
};

struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    CombatBehaviorStackEntries kEntries;

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        return reinterpret_cast<T*>(pBuffer + kEntries.GetData()[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130, the tree context at 0x158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { unsigned int i = uiStackIndex; return pStack->GetContext<T>(i); }
    void SetFailed(bool abFailed) throw();
    void Ascend() throw();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
    char cThreadData2[0x158 - 0x134];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorCastImmediateSpell: its cast flag at 0x8)
class CombatBehaviorCastImmediateSpell
{
public:
    void Enter();

    char cBehaviorData[8];
    bool bDualCast;   // 0x08
};

// Casts the spell at once when the target is in range and the cast can start; else fails the behavior.
// src: PC_PDB_2019 0x14115fac0
void CombatBehaviorCastImmediateSpell::Enter()
{
    CombatBehaviorContextMagic* pContext = DAT_146a8c8f0->GetCurrentContext<CombatBehaviorContextMagic>();
    CombatProjectileAimController* pAimController = pContext->pAimController;
    if ((!pAimController || pAimController->CheckRange()) && pContext->CheckStartCast() && pContext->CastSpell(bDualCast))
        return;
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14115fac0

// @f4 0x14115fb80
namespace f4m_14115fb80 {
// CombatBehaviorThread and the small-array frame stack of the behaviour tree.
// src: PDB 1.10.155
struct CombatBehaviorThread;

struct CombatBehaviorStack
{
    unsigned __int8* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

struct CombatBehaviorObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;     // 0x08
        unsigned __int64 uiStackIndexAndPad;
    };
};

struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned __int8 InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame   // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    unsigned __int8 InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                       // 0x108
};

struct CombatController;

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned __int8 gapResourceAndThreadArrays[0x68];  // ResourceMap, ThreadArray, CurrentThreadStack, pDefaultThread
    CombatController* pCombatController;               // 0x68
};

struct CombatBehaviorThread   // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    unsigned int uiStackPosition;                  // 0x120
    unsigned int uiReserved;                       // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    unsigned __int8 gapAfterContext[0x158 - 0x138];
    CombatBehaviorController* pController;         // 0x158
};

// src: PDB 1.10.155
struct MagicCaster
{
    enum State
    {
        NO_SPELL = 0x0,
        REQUEST = 0x1,
        CHARGE = 0x2,
        CAST = 0x4,
        RELEASE = 0x5,
        FIND_TARGETS = 0x6,
        ERR_SPELL_DISABLED = 0x7,
        ERR_ALREADY_CASTING = 0x8,
        ERR_CANNOT_CAST = 0x9,
    };

    void* vftable;                    // 0x00
    BSTArrayHeapAllocator hSounds;    // 0x08
    BSTArrayBase hSoundsBase;         // 0x18
    unsigned int hDesiredTarget;      // 0x20
    unsigned int uiReserved;          // 0x24
    void* pCurrentSpell;              // 0x28  (MagicItem *)
    State eState;                     // 0x30
};

struct CombatMagicCaster;

// src: PDB 1.10.155 (entries of CombatMagicCaster's vtable up to CalcMagicHoldTime)
struct CombatMagicCasterVtbl
{
    void (__fastcall* Destroy)(CombatMagicCaster*);
    void (__fastcall* DeleteThis)(CombatMagicCaster*);
    unsigned int (__fastcall* GetObjectType)(CombatMagicCaster*);
    void (__fastcall* SaveGame)(CombatMagicCaster*, void*);
    void (__fastcall* LoadGame)(CombatMagicCaster*, void*);
    int (__fastcall* GetCategory)(CombatMagicCaster*);
    bool (__fastcall* CheckStartCast)(CombatMagicCaster*, const CombatController*);
    bool (__fastcall* CheckStopCast)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcCastMagicChance)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcMagicHoldTime)(CombatMagicCaster*, const CombatController*);
};

struct CombatMagicCaster   // src: PDB 1.10.155
{
    CombatMagicCasterVtbl* vftable;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155 (its bases are empty, so pMagicCaster is the first member)
struct CombatBehaviorContextMagic
{
    MagicCaster* pMagicCaster;                        // 0x00
    void* pMagic;                                     // 0x08  (MagicItem *)
    NiPointer<CombatMagicCaster> spCaster;            // 0x10
    NiPointer<void> spAimController;                  // 0x18
};

struct AITimer   // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 0x14115fb80
struct CombatBehaviorCastImmediateSpell
{
    void Update();

    AITimer HoldTimer;   // 0x00
    bool bDualCast;      // 0x08
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the running behaviour thread
extern float DAT_145ac7a08;                                      // AITimer::fTimer
extern float DAT_143721d40;                                      // fCombatMagicProjectileFiringArc
extern const float DAT_142c4b1f4;                                // -FLT_MAX

void FUN_1410c7be0(CombatBehaviorThread* pThread);                             // CombatBehaviorThread::Ascend
void FUN_1410c7fd0(CombatBehaviorThread* pThread, bool bFailed);               // CombatBehaviorThread::SetFailed
void FUN_14115ef50(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReadyCast
void FUN_14115f0e0(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReleaseCast
void FUN_14115f150(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::StopCast
bool FUN_14115f3c0(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::CheckDetection
bool FUN_14115f4b0(CombatBehaviorContextMagic* pContext, float fFiringArc);    // CombatBehaviorContextMagic::CheckAim

// src: PC_PDB_2019 0x14115fb80
void CombatBehaviorCastImmediateSpell::Update()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
    CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
        pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

    if (!(HoldTimer.fTargetTime > DAT_142c4b1f4))
    {
        MagicCaster::State eState = pContext->pMagicCaster->eState;
        if (eState == (MagicCaster::CHARGE | MagicCaster::REQUEST))
        {
            FUN_14115ef50(pContext);

            CombatMagicCaster* pCaster = pContext->spCaster.m_pObject;
            const CombatController* pCombatController = DAT_146a8c8f0->pController->pCombatController;
            float fHoldTime = pCaster->vftable->CalcMagicHoldTime(pCaster, pCombatController);

            HoldTimer.fStartTime = DAT_145ac7a08;
            HoldTimer.fTargetTime = fHoldTime;
        }
        else if (eState == MagicCaster::NO_SPELL)
        {
            FUN_14115f150(pContext);
            FUN_1410c7be0(DAT_146a8c8f0);
        }
    }
    else if (DAT_145ac7a08 - HoldTimer.fStartTime >= HoldTimer.fTargetTime)
    {
        if (pContext->pMagicCaster->eState == MagicCaster::NO_SPELL)
        {
            FUN_1410c7fd0(pThread, true);
            FUN_1410c7be0(pThread);
        }
        else if (FUN_14115f3c0(pContext) && FUN_14115f4b0(pContext, DAT_143721d40))
        {
            FUN_14115f0e0(pContext);
            HoldTimer.fStartTime = -FLT_MAX;
            HoldTimer.fTargetTime = -FLT_MAX;
        }
        else
        {
            float fCurrentTime = DAT_145ac7a08;
            HoldTimer.fTargetTime = 0.25f;
            HoldTimer.fStartTime = fCurrentTime;
        }
    }
}
}   // namespace f4m_14115fb80

// @f4 0x14115fd50
namespace f4m_14115fd50 {
// The source object whose byte value is appended.  src: reasoned name
struct Source {
    char pad00[8];
    uint8_t value;        // +0x08
};

// A growable array of bytes.  src: reasoned name
struct ByteArray {
    char pad00[8];
    uint8_t* data;        // +0x08
    uint32_t capacity;    // +0x10
    uint32_t count;       // +0x14
};

extern "C" void FUN_140e8f060(Source* self);
extern "C" void FUN_140d0a110(ByteArray* array, uint32_t count);

// Appends the source's byte value to the array, growing it when full.
// src: reasoned name
void FUN_14115fd50(Source* self, ByteArray* array)
{
    FUN_140e8f060(self);

    uint8_t value = self->value;
    uint32_t newCount = array->count + 1;

    if (newCount > array->capacity)
        FUN_140d0a110(array, newCount);

    array->data[array->count] = value;
    array->count = newCount;
}
}   // namespace f4m_14115fd50

// @f4 0x14115fdb0
namespace f4m_14115fdb0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_140e8f110();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14115fdb0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140e8f110();
	FUN_140d06e20(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace f4m_14115fdb0

// @f4 0x14115fdf0
namespace f4m_14115fdf0 {
// The per-thread holder whose indexed entry is inspected here (TLS offset 0x8f0).
// src: reasoned name
struct TlsHolder;

// The resolved display object.  src: reasoned name
struct DisplayObject {
    uint8_t pad000[0x18];
    void* m_pLinked;            // 0x18
};

// The container that owns the indexed entry table.  src: reasoned name
struct EntryContainer {
    uint8_t* m_pBase;           // 0x00
    uint8_t pad008[0x8];
    uint32_t m_uiFlags;         // 0x10
    uint8_t pad014[0x4];
    void* m_pInline;            // 0x18
};

// One entry of the container's index table: the byte offset of the object.
struct Entry {
    uint8_t pad000[0x8];
    uint32_t m_uiOffset;        // 0x08
    uint8_t pad00c[0x4];
};

struct TlsHolder {
    uint8_t pad000[0x128];
    EntryContainer* m_pContainer;   // 0x128
    uint32_t m_uiIndex;             // 0x130
};

// The two-value result written on success.  src: reasoned name
struct PointResult {
    float m_fX;                 // 0x00
    float m_fY;                 // 0x04
    uint8_t m_bMode;            // 0x08
};

// Threshold and result constants.  src: reasoned name
extern "C" float DAT_143721d40;
extern "C" float DAT_145ac7a08;

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
extern "C" __declspec(thread) TlsHolder* DAT_146a8c8f0;

extern "C" bool FUN_140ff2030(void* linked);
extern "C" bool FUN_14115f230(DisplayObject* object);
extern "C" bool FUN_14115f3c0(DisplayObject* object);
extern "C" bool FUN_14115f4b0(DisplayObject* object, float limit);
extern "C" bool FUN_14115ec60(DisplayObject* object, uint8_t mode);
extern "C" void FUN_1410c7fd0(TlsHolder* holder, bool flag);
extern "C" void FUN_1410c7be0(TlsHolder* holder);

// Resolves the current entry and writes its position when it is displayable.
// src: reasoned name
void FUN_14115fdf0(PointResult* result)
{
    TlsHolder* holder = DAT_146a8c8f0;
    EntryContainer* container = holder->m_pContainer;
    Entry* pEntries = (container->m_uiFlags & 0x80000000) ? (Entry*)&container->m_pInline : (Entry*)container->m_pInline;
    DisplayObject* object = (DisplayObject*)(holder->m_pContainer->m_pBase + pEntries[holder->m_uiIndex].m_uiOffset);

    if ((object->m_pLinked == 0 || FUN_140ff2030(object->m_pLinked))
        && FUN_14115f230(object)
        && FUN_14115f3c0(object)
        && FUN_14115f4b0(object, DAT_143721d40)
        && FUN_14115ec60(object, result->m_bMode))
    {
        result->m_fX = DAT_145ac7a08;
        result->m_fY = 1.0f;
    }
    else
    {
        TlsHolder* current = DAT_146a8c8f0;
        FUN_1410c7fd0(current, 1);
        FUN_1410c7be0(current);
    }
}
}   // namespace f4m_14115fdf0

// @f4 0x14115fee0
namespace f4m_14115fee0 {
// CombatBehaviorCastConcentrationSpell::Update  // src: PC_PDB_2019 0x14115fee0
// A concentration spell that is already casting is stopped and the behaviour thread
// leaves the context when the caster is done, the target is out of range or out of the
// firing arc; otherwise the check timer is restarted.

struct CombatController;
struct CombatProjectileAimController;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;   // 0x00
    float fTargetTime;  // 0x04
};

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// Combat caster state; 0 = the caster holds no spell.  // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char pad00[0x30];
    int eState;  // 0x30
};

// src: PDB 1.10.155 (CombatMagicCaster_vtbl)
struct CombatMagicCaster
{
    virtual void Destructor();                                              // 0x00
    virtual void DeleteThis();                                              // 0x08
    virtual unsigned int GetObjectType();                                   // 0x10
    virtual void SaveGame(void* pBuffer);                                   // 0x18
    virtual void LoadGame(void* pBuffer);                                   // 0x20
    virtual int GetCategory();                                              // 0x28
    virtual bool CheckStartCast(const CombatController* pCombatController); // 0x30
    virtual bool CheckStopCast(const CombatController* pCombatController);  // 0x38
};

// src: PDB 1.10.155
struct CombatBehaviorContextMagic
{
    ActorMagicCaster* pMagicCaster;                            // 0x00
    void* pMagic;                                              // 0x08
    NiPointer<CombatMagicCaster> spCaster;                     // 0x10
    NiPointer<CombatProjectileAimController> spAimController;  // 0x18
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;      // 0x00
    unsigned int uiBufferSize;   // 0x08
    unsigned int uiSize;         // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorObjectPtr
{
    struct CombatBehaviorThread* pThread;  // 0x00
    unsigned int uiStackIndex;             // 0x08
};

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;   // 0x00
    unsigned int uiOffset;  // 0x08
    unsigned int uiPad;     // 0x0c
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;  // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                       // 0x108
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;  // 0x68

    CombatController* GetCombatController() const { return pCombatController; }
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                      // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;  // 0x010
    unsigned int uiStackPosition;                   // 0x120
    unsigned int uiReserved;                        // 0x124
    CombatBehaviorObjectPtr ContextPtr;             // 0x128
    const void* pCurrentNode;                       // 0x138
    const void* pPreviousNode;                      // 0x140
    int eStatus;                                    // 0x148
    int eState;                                     // 0x14c
    int Flags;                                      // 0x150
    unsigned int uiThreadID;                        // 0x154
    CombatBehaviorController* pController;          // 0x158
};

// src: PC_PDB_2019 0x14115fee0
struct CombatBehaviorCastConcentrationSpell
{
    AITimer CheckCastTimer;  // 0x00
    bool bDualCast;          // 0x08

    void Update();
};

extern float DAT_145ac7a08;  // AITimer::fTimer  // src: PDB 1.10.155
extern float DAT_143721d40;  // fCombatMagicProjectileFiringArc, 30 degrees  // src: PDB 1.10.155
extern float DAT_143721e00;  // fCombatMagicConcentrationFiringArcMult, 1.5  // src: PDB 1.10.155

// behaviour thread of the calling thread  // src: reasoned
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// CombatProjectileAimController::CheckRange  // src: PDB 1.10.155
extern "C" bool FUN_140ff2030(CombatProjectileAimController* pAimController);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void FUN_1410c7be0(CombatBehaviorThread* pThread);
// CombatBehaviorContextMagic::StopCast  // src: PDB 1.10.155
extern "C" void FUN_14115f150(CombatBehaviorContextMagic* pContext);
// CombatBehaviorContextMagic::CheckAim  // src: PDB 1.10.155
extern "C" bool FUN_14115f4b0(CombatBehaviorContextMagic* pContext, float fArc);

// src: PC_PDB_2019 0x14115fee0
void CombatBehaviorCastConcentrationSpell::Update()
{
    if ( DAT_145ac7a08 - CheckCastTimer.fStartTime >= CheckCastTimer.fTargetTime )
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* pFrames =
            pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
                : reinterpret_cast<CombatBehaviorStackFrame*>(
                      pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
        CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
            pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

        if ( pContext->pMagicCaster->eState == 0
             || pContext->spCaster.m_pObject->CheckStopCast(pThread->pController->GetCombatController())
             || (pContext->spAimController.m_pObject != NULL
                 && !FUN_140ff2030(pContext->spAimController.m_pObject))
             || !FUN_14115f4b0(pContext, DAT_143721d40 * DAT_143721e00) )
        {
            FUN_14115f150(pContext);
            FUN_1410c7be0(DAT_146a8c8f0);
        }

        float fTimerNow = DAT_145ac7a08;
        CheckCastTimer.fTargetTime = 0.25f;
        CheckCastTimer.fStartTime = fTimerNow;
    }
}
}   // namespace f4m_14115fee0
