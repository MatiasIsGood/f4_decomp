// src/f4staging/f4blk_140fe0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140fef050
namespace f4m_140fef050 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fef050(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fef050

// @f4 0x140fef0a0
namespace f4m_140fef0a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fef0a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fef0a0

// @f4 0x140fef280
namespace f4m_140fef280 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void FUN_1408a0170(void* ptr, void* self);
extern "C" void FUN_14108a530(void* self);

extern "C" void FUN_140fef280(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        FUN_1408a0170(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    FUN_14108a530(self);
}
}   // namespace f4m_140fef280

// @f4 0x140fef450
namespace f4m_140fef450 {
class CombatAimController;

bool FUN_140fef450(const CombatAimController*)
{
    return true;
}
}   // namespace f4m_140fef450

// @f4 0x140fef460
namespace f4m_140fef460 {
class CombatAimController;

bool FUN_140fef460(const CombatAimController*)
{
    return true;
}
}   // namespace f4m_140fef460

// @f4 0x140fef470
namespace f4m_140fef470 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9(unsigned __int64);
};



void FUN_140fef470(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->V9(auiArg2);
}
}   // namespace f4m_140fef470

// @f4 0x140fef480
namespace f4m_140fef480 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned __int64);
};



void FUN_140fef480(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	apThis->V8(auiArg2, auiArg3);
}
}   // namespace f4m_140fef480

// @f4 0x140fef4a0
namespace f4m_140fef4a0 {
class Object;
struct Arg3;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, void*);
};

struct Memberd0_Arg3
{
	char data[0x8];
};

struct Arg3
{
	char pad00[0xd0];
	Memberd0_Arg3 kd0;
};



void FUN_140fef4a0(Object* apThis, void*, unsigned __int64 auiArg2, Arg3* apArg3)
{
	apThis->V8(auiArg2, &apArg3->kd0);
}
}   // namespace f4m_140fef4a0

// @f4 0x140fef4c0
namespace f4m_140fef4c0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned __int64, unsigned __int64);
};



void FUN_140fef4c0(Object* apThis, void*, unsigned __int64 auiArg2, void*, unsigned __int64 auiArg4)
{
	apThis->V8(auiArg2, auiArg4);
}
}   // namespace f4m_140fef4c0

// @f4 0x140fef4e0
namespace f4m_140fef4e0 {
extern float DAT_145ac7a08;

struct MoveTarget {
    void FUN_140fef4e0(const NiPoint3& position);

    uint8_t unk00[0x18];
    NiPoint3 position;
    uint8_t unk24[0x10];
    volatile uint32_t flags;
    float startTime;
    float elapsed;
};

// Sets a new target position and restarts the timer.
void MoveTarget::FUN_140fef4e0(const NiPoint3& target) {
    position = target;
    float now = DAT_145ac7a08;
    elapsed = 0.0f;
    startTime = now;
    flags |= 1;
}
}   // namespace f4m_140fef4e0

// @f4 0x140fef510
namespace f4m_140fef510 {
// Clears the low bit of the flag word at +0x34.

class FlagWordHolder
{
public:
    void FUN_140fef510();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int flags;
};

void FlagWordHolder::FUN_140fef510()
{
    flags &= 0xfffffffe;
}
}   // namespace f4m_140fef510

// @f4 0x140fef520
namespace f4m_140fef520 {
class CombatAimControllerBase
{
public:
    uint8_t base[0x10];
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int
    {
        VERY_LOW = 1
    };

    void* pCombatController;
    float AimLocation[3];
    uint32_t hTarget;
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    uint32_t uiOwnerID;
    uint32_t Flags;
    uint8_t pad3c[4];
    uint64_t UpdateTimer;

    unsigned int CalculatePriority(PRIORITY aePriority) const;
};

// src: PC_PDB_2019 0x140fef520
unsigned int CombatAimController::CalculatePriority(PRIORITY aePriority) const
{
    unsigned int flags = Flags;
    bool bonus = ((unsigned char)(flags >> 6) & 1) && !((unsigned char)(flags >> 13) & 1);
    unsigned int result;
    if (aePriority > 0)
    {
        unsigned int bit2 = (unsigned char)(flags >> 2) & 1;
        unsigned char bit8 = (unsigned char)(flags >> 8) & 1;
        unsigned int both = (flags & 0xc) == 0xc;
        result = (both << 2) + (bit8 << 1) + bit2 + (((unsigned char)bonus) << 24) + (aePriority << 16);
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140fef520

// @f4 0x140fef590
namespace f4m_140fef590 {
struct Object;

struct Object
{
	char pad00[0x38];
	float f38;
	unsigned int u3c;
};

extern float DAT_145ac7a08;

void FUN_140fef590(Object* apThis)
{
	float v0 = DAT_145ac7a08;
	apThis->u3c = 0;
	apThis->f38 = v0;
}
}   // namespace f4m_140fef590

// @f4 0x140fef5b0
namespace f4m_140fef5b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm() throw();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  bool Request360LOS(Actor *apTarget, DETECTION_PRIORITY aePriority) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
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
class CombatTargetPtrProxy {
public:
  ActorSource attacker;
  TESObjectREFR *reference;
  unsigned referenceHandle;
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct TargetInfo {
  char infoData[0x27];
  bool bLOS;
};
struct CombatController {
  char controllerData[0x48];
  TargetInfo *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  bool HasTargetLOS() const;
};
// src: PC_PDB_2019 0x140fef5b0
bool CombatAimController::HasTargetLOS() const {
  bool los;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.actor && sptarget.ref && sptarget.pActor)
      los = spattacker.actor->Request360LOS(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    else
      los = true;
  } else {
    los = pCombatController->pTargetInfo->bLOS;
  }
  return los;
}
}   // namespace f4m_140fef5b0

// @f4 0x140fefc90
namespace f4m_140fefc90 {
struct Actor;
struct ActorHandle;
struct TESObjectREFR;

extern "C" {
extern unsigned char DAT_1438cce04[];  // null handle bits  // src: PDB 1.10.155
void FUN_140023870(ActorHandle* handle, void* result);  // GetSmartPointer
bool FUN_140daa4c0(Actor* self, Actor* target, int priority);  // Request360LOS
}

// 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned int iBits;
};

// Refcounted subobject embedded 0x20 bytes into the game's handle objects.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

// Handle plus its resolved object.  // src: PDB 1.10.155
struct AttackerProxy
{
    Actor* pObject;
    ActorHandle hObject;
};

struct TargetProxyPart
{
    TESObjectREFR* pObject;
    ActorHandle hObject;
};

class CombatTargetPtrProxy
{
public:
    AttackerProxy actorPart;
    TargetProxyPart refrPart;
};

// Smart pointer to a combat target.  // src: PDB 1.10.155
class CombatTargetPtr
{
public:
    TESObjectREFR* spObject;
    TESObjectREFR* pObject;
    Actor* pActor;

    CombatTargetPtr(const CombatTargetPtrProxy& proxy);
};

// Attacker handle with its cached smart pointer.  // src: PDB 1.10.155
struct CombatHandlePtrActor
{
    Actor* spObject;
    Actor* pObject;
};

// Resolved attacker and the handle used to look it up.  // src: reasoned
struct AttackerState
{
    Actor* savedAttacker;
    ActorHandle handle;
};

struct CombatState
{
    char pad0[0x28];
    bool bTargetObstructed;  // src: PDB 1.10.155
};

struct CombatController
{
    char pad0[0x48];
    CombatState* pCombatState;  // src: PDB 1.10.155
    char pad1[0x68 - 0x50];
    ActorHandle hAttacker;  // src: PDB 1.10.155
    ActorHandle hTarget;    // src: PDB 1.10.155
    char pad2[0x178 - 0x70];
    Actor* spCachedAttacker;  // src: PDB 1.10.155
};

struct CombatAimController
{
    char pad0[0x10];
    CombatController* pCombatController;  // src: PDB 1.10.155
    char pad1[0x24 - 0x18];
    ActorHandle hTarget;  // src: PDB 1.10.155
    char pad2[0x40 - 0x28];

    CombatTargetPtrProxy GetTarget() const;  // src: PDB 1.10.155
    bool IsTargetObstructed() const;         // src: PC_PDB_2019 0x140fefc90
};

bool CombatAimController::IsTargetObstructed() const  // src: PC_PDB_2019 0x140fefc90
{
    CombatTargetPtr sptarget(GetTarget());

    unsigned int iBits = hTarget.iBits;
    bool bTargetObstructed;
    if (iBits == 0 ||
        (pCombatController != nullptr && pCombatController->hTarget.iBits == iBits))
    {
        bTargetObstructed = pCombatController->pCombatState->bTargetObstructed;
    }
    else
    {
        CombatHandlePtrActor spattacker;
        Actor* heldActor = nullptr;
        AttackerProxy* pProxy;
        if (pCombatController != nullptr)
        {
            ActorHandle attackerHandle = pCombatController->hAttacker;
            Actor* cached = pCombatController->spCachedAttacker;
            ActorHandle* pHandle = cached != nullptr ? (ActorHandle*)DAT_1438cce04 : &attackerHandle;
            AttackerProxy first;
            first.pObject = cached;
            first.hObject.iBits = pHandle->iBits;
            pProxy = &first;
        }
        else
        {
            AttackerProxy second;
            second.pObject = heldActor;
            second.hObject.iBits = 0;
            pProxy = &second;
        }

        spattacker.spObject = nullptr;
        AttackerState state;
        state.savedAttacker = pProxy->pObject;
        state.handle.iBits = pProxy->hObject.iBits;
        Actor* attacker = state.savedAttacker;
        unsigned int handleBits = state.handle.iBits;
        Actor* current = state.savedAttacker;
        if (handleBits != 0)
        {
            FUN_140023870(&state.handle, &spattacker);
            heldActor = spattacker.spObject;
            current = heldActor;
            spattacker.pObject = heldActor;
        }
        else
        {
            spattacker.pObject = current;
        }

        if (current != nullptr && sptarget.pObject != nullptr && sptarget.pActor != nullptr)
            bTargetObstructed = !FUN_140daa4c0(current, sptarget.pActor, 3);
        else
            bTargetObstructed = false;

        if (heldActor != nullptr)
        {
            RefCountedObject* ref = (RefCountedObject*)((char*)heldActor + 0x20);
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }

    if (sptarget.spObject != nullptr)
    {
        RefCountedObject* ref = (RefCountedObject*)((char*)sptarget.spObject + 0x20);
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return bTargetObstructed;
}
}   // namespace f4m_140fefc90
