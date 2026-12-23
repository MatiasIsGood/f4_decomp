// src/f4staging/f4blk_140890000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140891030
namespace f4m_140891030 {
struct CombatBehaviorStackFrame_140891030
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140891030
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140891030* pHeap;
        CombatBehaviorStackFrame_140891030 kLocal[1];
    };

    CombatBehaviorStackFrame_140891030* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140891030
{
    CombatBehaviorStack_140891030* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140891030 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140891030 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct CombatTarget_140891030
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140891030
{
    uint8_t pad00[0x10];
    CombatTarget_140891030* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140891030
{
    uint8_t pad00[0x10];
    CombatAim_140891030* pAim;
    CombatAim_140891030* pFire;
    CombatAim_140891030* pPrevFire;
};

class CombatBehaviorGunFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891030
void CombatBehaviorGunSuppressiveFire::Enter()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    GunData_140891030* pData = pThread->GetCurrentObject().Get<GunData_140891030>();
    CombatAim_140891030* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140891030

// @f4 0x1408910f0
namespace f4m_1408910f0 {
// src: PC_PDB_2019 0x1408910f0
struct CombatObjectEntry_1408910f0
{
    void* pType;
    unsigned int uiOffset;
    unsigned int pad;
};

struct CombatBehaviorStack_1408910f0
{
    char* pBuffer;                 // +0x00
    char pad08[8];
    unsigned int uiCapacityAndFlag; // +0x10
    unsigned int pad14;
    union
    {
        CombatObjectEntry_1408910f0* pHeap;           // +0x18
        CombatObjectEntry_1408910f0 aLocal[1];
    };
    CombatObjectEntry_1408910f0* GetEntries() { return (uiCapacityAndFlag & 0x80000000) ? aLocal : pHeap; }
};

class CombatAimController
{
public:
    void ClearAim();
    char pad[0x34];
    unsigned int uiFlags; // +0x34
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    char pad[0x10];
    CombatAimController* pAimController;   // +0x10
    CombatAimController* pFireController;  // +0x18
    CombatAimController* pLastController;  // +0x20
};

class CombatBehaviorThread
{
public:
    char pad[0x128];
    CombatBehaviorStack_1408910f0* pContextStack; // +0x128
    unsigned int uiContextIndex;                  // +0x130
    template <class T> T* GetContext()
    {
        CombatBehaviorStack_1408910f0* pStack = pContextStack;
        return (T*)(pStack->pBuffer + pStack->GetEntries()[uiContextIndex].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0; // the running behaviour thread

class CombatBehaviorGunFire {};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    char pad[8];
    void Exit();
};

void CombatBehaviorGunSuppressiveFire::Exit()
{
    DAT_146a8c8f0->GetContext<CombatBehaviorContextGun>()->StopFiring();
    CombatBehaviorContextGun* pContext = DAT_146a8c8f0->GetContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pFireController)
    {
        pContext->pAimController->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pContext->pFireController;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pContext->pLastController = pContext->pAimController;
    }
}
}   // namespace f4m_1408910f0

// @f4 0x1408911b0
namespace f4m_1408911b0 {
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
  bool StartCharge() throw();
  float CalcFireChargeTime() const throw();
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
class CombatBehaviorGunFire {
  void *vtbl;
};
class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
  AITimer ChargeTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408911b0
void CombatBehaviorGunFireCharge::Enter() throw() {
  ActorRef spattacker(
      DAT_146a8c8f0->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = DAT_146a8c8f0->Context();
  bool bStarted = false;
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() &&
      (context->pCurrentAimController != context->spAimController.ptr ||
       DAT_146a8c8f0->pController->pCombatController->pTargetState
           ->bTargetDetected) &&
      context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange())) {
    bStarted = context->StartCharge();
    ChargeTimer.Start(context->CalcFireChargeTime());
  }
  if (!bStarted) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1408911b0

// @f4 0x140891360
namespace f4m_140891360 {
// src: PC_PDB_2019 0x140891360

struct AITimer {
    float m_start;
    float m_end;
};

class CombatProjectileAimController {
public:
    bool CheckRange();
};

class CombatBehaviorGunFire {
public:
    char m_pad00[8];
    void Update();
};

class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
public:
    AITimer ChargeTimer;
    void Update();
};

struct CombatBehaviorStack {
    void* m_base;
    char m_pad00[8];
    unsigned int m_flags;
    unsigned int m_pad01;
    void* m_storage;
};

struct ContextHandle {
    CombatBehaviorStack* m_stack;
    unsigned int m_index;
};

struct CombatBehaviorThread {
    char m_pad00[0x128];
    ContextHandle m_context;
};

class CombatBehaviorContextGun {
public:
    char m_pad00[0x20];
    CombatProjectileAimController* pCurrentAimController;
    bool CheckDetection() const;
    bool CheckAim() const;
    bool ShouldStartSuppression() const;
    bool StartFiring();
};

class CombatBehaviorAccessors {
public:
    static void Fail();
};

extern "C" __declspec(thread) char tls_pad_0[0x8f0];
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern "C" const float DAT_142c4b1f4;
extern "C" const float DAT_145ac7a08;
extern "C" const float DAT_14371dfa8;

static __forceinline bool TimerIsSet(const AITimer& timer)
{
    return timer.m_end > DAT_142c4b1f4;
}

static __forceinline bool TimerIsExpired(const AITimer& timer)
{
    return (DAT_145ac7a08 - timer.m_start) >= timer.m_end;
}

void CombatBehaviorGunFireCharge::Update()
{
    if (TimerIsSet(ChargeTimer))
    {
        if (TimerIsExpired(ChargeTimer))
        {
            CombatBehaviorThread* thread = DAT_146a8c8f0;
            ContextHandle handle = thread->m_context;
            CombatBehaviorStack* stack = handle.m_stack;
            unsigned int index = handle.m_index;
            char* elems = (stack->m_flags & 0x80000000u) ? (char*)&stack->m_storage : (char*)stack->m_storage;
            unsigned int offset = *(unsigned int*)(elems + (unsigned long long)index * 16 + 8);
            CombatBehaviorContextGun* context = (CombatBehaviorContextGun*)((char*)stack->m_base + offset);

            if (context->CheckDetection() &&
                (!context->pCurrentAimController || context->pCurrentAimController->CheckRange()) &&
                context->CheckAim())
            {
                if (context->StartFiring())
                {
                    ChargeTimer.m_start = -3.402823466e+38f;
                    ChargeTimer.m_end = -3.402823466e+38f;
                    return;
                }
                return CombatBehaviorAccessors::Fail();
            }

            if (context->ShouldStartSuppression())
                return CombatBehaviorAccessors::Fail();

            ChargeTimer.m_end = DAT_145ac7a08 + DAT_14371dfa8 - ChargeTimer.m_start;
            return;
        }
    }

    if (!TimerIsSet(ChargeTimer))
        CombatBehaviorGunFire::Update();
}
}   // namespace f4m_140891360

// @f4 0x140891490
namespace f4m_140891490 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void FUN_140e8f060(void* object, void* data);

void FUN_140891490(Object* object, void* data)
{
    FUN_140e8f060(object, data);
    FUN_140e8f060(&object->unknown008, data);
}
}   // namespace f4m_140891490

// @f4 0x1408914d0
namespace f4m_1408914d0 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_140e8f110(NiObject* object, void* arg);

void FUN_1408914d0(NiObject* object, void* arg)
{
    FUN_140e8f110(object, arg);
    FUN_140e8f110(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace f4m_1408914d0

// @f4 0x140891510
namespace f4m_140891510 {
struct CombatBehaviorStackFrame_140891510
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack_140891510
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame_140891510* pHeap;
        CombatBehaviorStackFrame_140891510 kLocal[1];
    };

    CombatBehaviorStackFrame_140891510* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr_140891510
{
    CombatBehaviorStack_140891510* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr_140891510 GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr_140891510 kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct CombatTarget_140891510
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim_140891510
{
    uint8_t pad00[0x10];
    CombatTarget_140891510* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData_140891510
{
    uint8_t pad00[0x10];
    CombatAim_140891510* pAim;
    CombatAim_140891510* pFire;
    CombatAim_140891510* pPrevFire;
};

class CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891510
void CombatBehaviorGunSuppressiveFireCharge::Enter()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    GunData_140891510* pData = pThread->GetCurrentObject().Get<GunData_140891510>();
    CombatAim_140891510* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFireCharge::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_140891510

// @f4 0x1408915d0
namespace f4m_1408915d0 {
// src: PC_PDB_2019 0x1408915d0
// CombatBehaviorGunSuppressiveFireCharge::Exit() (Game/AI/Combat/CombatBehaviorRangedGun.cpp): stops firing and, when
// a charge aim controller was swapped in, hands aiming back to the regular aim controller.

// src: PC_PDB_2019 (CombatAimController, reduced)
class CombatAimController
{
public:
    void ClearAim();

    char unk00[0x34];
    unsigned int uiFlags;   // 34
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, reduced)
class CombatBehaviorContextGun
{
public:
    void StopFiring();

    char unk00[0x10];
    CombatAimController* pAimController;          // 10
    CombatAimController* pChargeAimController;    // 18
    CombatAimController* pCurrentAimController;   // 20
};

// One frame of the behavior stack: the object and the offset of its data in the stack buffer.
struct CombatBehaviorStackEntry
{
    void* pObject;          // 00
    unsigned int uiOffset;  // 08
};

// src: PC_PDB_2019 (CombatBehaviorStack, reduced): the data buffer and its frames (small array, local storage when the
// top bit of the capacity word is set)
class CombatBehaviorStack
{
public:
    CombatBehaviorStackEntry* GetEntries() { return (uiCapacity & 0x80000000) ? (CombatBehaviorStackEntry*)&pEntries : pEntries; }

    template <class T>
    T* GetData(unsigned int auiIndex) { return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset); }

    char* pBuffer;                         // 00
    char unk08[0x10 - 0x08];
    unsigned int uiCapacity;               // 10
    CombatBehaviorStackEntry* pEntries;    // 18
};

// src: PC_PDB_2019 (CombatBehaviorThread, reduced)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() { return pStack->GetData<T>(uiCurrentFrame); }

    char unk000[0x128];
    CombatBehaviorStack* pStack;   // 128
    unsigned int uiCurrentFrame;   // 130
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the running combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorGunFireCharge / CombatBehaviorGunSuppressiveFireCharge)
class CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

void CombatBehaviorGunSuppressiveFireCharge::Exit()
{
    DAT_146a8c8f0->GetCurrentContext<CombatBehaviorContextGun>()->StopFiring();

    CombatBehaviorContextGun* pContext = DAT_146a8c8f0->GetCurrentContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pChargeAimController) {
        pContext->pAimController->uiFlags &= ~0x4000;
        CombatAimController* pChargeAimController = pContext->pChargeAimController;
        pChargeAimController->uiFlags |= 2;
        pChargeAimController->ClearAim();
        pContext->pCurrentAimController = pContext->pAimController;
    }
}
}   // namespace f4m_1408915d0

// @f4 0x140891880
namespace f4m_140891880 {
class Actor;
struct BGSEquipIndex {
  unsigned int uiIndex;
};

class Actor {
public:
  unsigned int GetCurrentAmmoCount(BGSEquipIndex aIndex);
};

namespace ActionInput {
struct Data {
  float fValue;
  Data(float a = 0.0f) : fValue(a) {}
};
}

class CombatAnimation {
public:
  enum ANIM { ANIM_RELOAD = 0x1a };
  static bool Execute(Actor *apActor, ANIM aAnim, ActionInput::Data aData);
};

namespace BSRandom {
float Float0To1();
}

struct WeaponData {
  char pad0[0x110];
  unsigned int uiFlags;
  char pad114[0x130 - 0x114];
  unsigned short usAmmoCapacity;

  bool GetChargingReload() const { return (uiFlags >> 3) & 1; }
};

struct TESObjectWEAP {
  char pad0[0x198];
  WeaponData weapData;
};

struct CombatBehaviorContextGun {
  char pad0[0x28];
  TESObjectWEAP *pWeapon;
  WeaponData *pInstanceData;
  BGSEquipIndex EquipIndex;

  bool GetChargingReload() const {
    return pInstanceData ? pInstanceData->GetChargingReload()
                         : pWeapon->weapData.GetChargingReload();
  }
  unsigned short GetAmmoCapacity() const {
    return pInstanceData ? pInstanceData->usAmmoCapacity
                         : pWeapon->weapData.usAmmoCapacity;
  }
};

struct CombatBehaviorStackEntry {
  void *pNode;
  unsigned int uiContextOffset;
};

struct CombatBehaviorStack {
  char *pContextData;
  char pad8[8];
  struct EntryArray {
    unsigned int uiFlags;
    union {
      CombatBehaviorStackEntry *pEntries;
      CombatBehaviorStackEntry InlineEntries[1];
    };
    CombatBehaviorStackEntry *GetEntries() {
      return (uiFlags & 0x80000000) ? InlineEntries : pEntries;
    }
    CombatBehaviorStackEntry &operator[](unsigned int i) { return GetEntries()[i]; }
  } Entries;
};

struct CombatBehaviorStackPos {
  CombatBehaviorStack *pStack;
  unsigned int uiIndex;

  template <class T> T *GetContext() const {
    return (T *)(pStack->pContextData + pStack->Entries[uiIndex].uiContextOffset);
  }
};

struct CombatBehaviorThread {
  char pad0[0x128];
  CombatBehaviorStackPos CurrentPos;

  CombatBehaviorStackPos GetCurrentPos() const { return CurrentPos; }
};

extern "C" __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class CombatAnimationEvent {
public:
  Actor &rActor;
  BSFixedString Event;
  BSFixedString Payload;
};

extern "C" BSFixedString DAT_1458d53d0;
extern "C" float DAT_14371e0e0;

class CombatBehaviorGunReload {
public:
  void ProcessEvent(CombatAnimationEvent const &arEvent);
};

// src: PC_PDB_2019 0x140891880
void CombatBehaviorGunReload::ProcessEvent(CombatAnimationEvent const &arEvent) {
  if (arEvent.Event.pData == DAT_1458d53d0.pData) {
    CombatBehaviorContextGun *pContext =
        DAT_146a8c8f0->GetCurrentPos().GetContext<CombatBehaviorContextGun>();
    float fChance = DAT_14371e0e0;
    if (!(BSRandom::Float0To1() > fChance) &&
        pContext->GetChargingReload()) {
      unsigned short usCapacity = pContext->GetAmmoCapacity();
      if (arEvent.rActor.GetCurrentAmmoCount(pContext->EquipIndex) < usCapacity)
        CombatAnimation::Execute(&arEvent.rActor, CombatAnimation::ANIM_RELOAD,
                                 ActionInput::Data(0.0f));
    }
  }
}
}   // namespace f4m_140891880
