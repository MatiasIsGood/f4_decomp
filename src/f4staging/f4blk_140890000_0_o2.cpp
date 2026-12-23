// src/f4staging/f4blk_140890000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1408902a0
namespace f4m_1408902a0 {
extern const float DAT_14371df90;
extern const float DAT_14371df78;
extern const float DAT_14371df60;
extern const float DAT_14371df48;

float FUN_141b12e50(float a, float b);

struct Stats_1408902a0
{
    char pad[0xf8];
    float rate;
};

struct Fallback_1408902a0
{
    char pad[0x290];
    float rate;
};

struct Owner_1408902a0
{
    char pad10[0x10];
    void* begin;
    char pad18[8];
    void* end;
    Fallback_1408902a0* fallback;
    Stats_1408902a0* stats;

    float FUN_1408902a0();
};

float Owner_1408902a0::FUN_1408902a0()
{
    float scale;
    if (end != begin)
        scale = FUN_141b12e50(DAT_14371df78, DAT_14371df90);
    else
        scale = FUN_141b12e50(DAT_14371df48, DAT_14371df60);
    float rate;
    if (stats)
        rate = stats->rate;
    else
        rate = fallback->rate;
    return rate * scale;
}
}   // namespace f4m_1408902a0

// @f4 0x140890470
namespace f4m_140890470 {
uint64_t FUN_1408992e0();
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_1402f80c0(uint64_t, uint64_t);
uint64_t FUN_1402abb20(uint64_t, uint64_t);
uint64_t FUN_140e8f060(uint64_t, uint64_t);

uint64_t FUN_140890470(uint64_t arg1, uint64_t arg2)
{
    FUN_1408992e0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_14108bbf0(arg2, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    FUN_14108bbf0(arg2, value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    FUN_14108bbf0(arg2, value6);
    FUN_1402f80c0(arg1 + 0x28, arg2);
    FUN_1402abb20(arg1 + 0x38, arg2);
    FUN_140e8f060(arg1, arg2);
    return FUN_140e8f060(arg1 + 0x8, arg2);
}
}   // namespace f4m_140890470

// @f4 0x1408904f0
namespace f4m_1408904f0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatObject {
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// An object instance of one form type.  src: PC_PDB_2019 BGSObjectInstanceT
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// An equip slot index.  src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Reads a four-byte value from a save game.  src: f4decomp_symbols.json (LoadFourByteField)
void LoadFourByteField(uint32_t& arValue, BGSLoadGameBuffer* apLoadGameBuffer);

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the gun behaviors.  src: PC_PDB_2019 CombatBehaviorContextGun
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
};

// Reads the blackboard, the aim controllers, the gun and its timers from a save game.  src: PC_PDB_2019 0x1408904f0
void CombatBehaviorContextGun::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGun>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressionAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    pCurrentAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    TargetUpdateTimer.LoadGame(apLoadGameBuffer);
    GunStateUpdateTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1408904f0

// @f4 0x1408905c0
namespace f4m_1408905c0 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool CanRangedAttack(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatTargetState {
  char state[0x27];
  bool bTargetDetected;
};
struct CombatController {
  char state[0x48];
  CombatTargetState *pTargetState;
  char state50[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatProjectileAimController {
public:
  bool CheckRange() throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float t) throw();
};
class CombatBehaviorContextGun {
public:
  AITimer TargetUpdateTimer, GunStateUpdateTimer;
  NiPointer<CombatProjectileAimController> spAimController,
      spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  char weaponState[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  bool CheckDetection() const throw();
  bool CheckAim() const throw();
  bool StartFiring() throw();
  float CalcBurstFireTime() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern float DAT_145ac7a08;
inline void AITimer::Start(float t) throw() {
  fStartTime = DAT_145ac7a08;
  fTargetTime = t;
}
extern float DAT_14371d900;
template <class T> class CombatBehaviorContextAction {};
class CombatBehaviorGunBurstFire
    : public CombatBehaviorContextAction<CombatBehaviorContextGun> {
  AITimer UpdateTimer;
  AITimer FireTimer;
  AITimer CooldownTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408905c0
void CombatBehaviorGunBurstFire::Enter() throw() {
  ActorRef spattacker(
      DAT_146a8c8f0->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = DAT_146a8c8f0->Context();
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() && context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange()) &&
      context->CheckAim() && context->StartFiring()) {
    FireTimer.Start(context->CalcBurstFireTime());
    UpdateTimer.Start(DAT_14371d900);
  } else {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1408905c0

// @f4 0x140890a20
namespace f4m_140890a20 {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void FUN_140e8f060(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f060.
void FUN_140890a20(ThreeSameParts* parts, void* argument)
{
    FUN_140e8f060(&parts->first, argument);
    FUN_140e8f060(&parts->second, argument);
    FUN_140e8f060(&parts->third, argument);
}
}   // namespace f4m_140890a20

// @f4 0x140890a60
namespace f4m_140890a60 {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void FUN_140e8f110(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f110.
void FUN_140890a60(ThreeSameParts* parts, void* argument)
{
    FUN_140e8f110(&parts->first, argument);
    FUN_140e8f110(&parts->second, argument);
    FUN_140e8f110(&parts->third, argument);
}
}   // namespace f4m_140890a60

// @f4 0x140890aa0
namespace f4m_140890aa0 {
struct CombatBehaviorStackFrame_140890aa0
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140890aa0
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140890aa0* pHeap;
        CombatBehaviorStackFrame_140890aa0 kLocal[1];
    };

    CombatBehaviorStackFrame_140890aa0* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140890aa0
{
    CombatBehaviorStack_140890aa0* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140890aa0 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140890aa0 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct CombatTarget_140890aa0
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140890aa0
{
    uint8_t pad00[0x10];
    CombatTarget_140890aa0* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140890aa0
{
    uint8_t pad00[0x10];
    CombatAim_140890aa0* pAim;
    CombatAim_140890aa0* pFire;
    CombatAim_140890aa0* pPrevFire;
};

class CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890aa0
void CombatBehaviorGunSuppressiveBurstFire::Enter()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    GunData_140890aa0* pData = pThread->GetCurrentObject().Get<GunData_140890aa0>();
    CombatAim_140890aa0* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunBurstFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140890aa0

// @f4 0x140890b60
namespace f4m_140890b60 {
struct CombatBehaviorStackFrame_140890b60
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140890b60
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140890b60* pHeap;
        CombatBehaviorStackFrame_140890b60 kLocal[1];
    };

    CombatBehaviorStackFrame_140890b60* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140890b60
{
    CombatBehaviorStack_140890b60* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr_140890b60 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140890b60 kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatAimController
{
public:
    void ClearAim();
    uint8_t pad00[0x34];
    uint32_t uiFlags;
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    uint8_t pad00[0x10];
    CombatAimController* pAim;
    CombatAimController* pFire;
    CombatAimController* pPrevFire;
};

extern float DAT_142c4b1f4;

class CombatBehaviorGunBurstFire
{
public:
    uint8_t pad00[0xc];
    float fBurstTime;
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x140890b60
void CombatBehaviorGunSuppressiveBurstFire::Exit()
{
    if (!(fBurstTime <= DAT_142c4b1f4))
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        uint32_t uiIndex = pThread->kCurrentObject.uiIndex;
        pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextGun>(uiIndex)->StopFiring();
    }
    CombatBehaviorContextGun* pData = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextGun>();
    if (pData->pAim && pData->pFire)
    {
        pData->pAim->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pData->pFire;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pData->pPrevFire = pData->pAim;
    }
}
}   // namespace f4m_140890b60

// @f4 0x140890c40
namespace f4m_140890c40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    bool CanRangedAttack(BGSEquipIndex aEquipIndex) const;

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle DAT_1438cce04;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource_140890c40
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource_140890c40(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? DAT_1438cce04 : ahActor) {}
};

struct CombatActorResolver_140890c40
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource_140890c40& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

class CombatProjectileAimController
{
public:
    bool CheckRange();
};

class CombatBehaviorContextGun
{
public:
    bool StartFiring();
    bool CheckAmmo() const;
    bool CheckDetection() const;
    bool CheckAim() const;

    char pad00[0x20];
    CombatProjectileAimController* pAimController;  // 0x20
    char pad28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                       // 0x38
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_140890c40
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard_140890c40
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    StackFrameArray_140890c40 StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard_140890c40* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890c40
void CombatBehaviorGunFire::Enter()
{
    CombatController* controller = DAT_146a8c8f0->pBlackboard->pCombatController;
    CombatActorSource_140890c40 source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver_140890c40 spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    CombatBehaviorContextGun* context = DAT_146a8c8f0->ContextPtr.Get<CombatBehaviorContextGun>();
    if (!attacker->CanRangedAttack(context->EquipIndex) || !context->CheckAmmo() || !context->CheckDetection()
        || (context->pAimController && !context->pAimController->CheckRange()) || !context->CheckAim()
        || !context->StartFiring())
    {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->SetFailed(true);
        thread->Ascend();
    }
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace f4m_140890c40
