// src/f4staging/f4blk_1409b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1409b5490
namespace f4m_1409b5490 {
uint64_t FUN_14108b4d0();
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_14001de60(uint64_t, uint64_t);
uint64_t FUN_1408ab020(uint64_t, uint64_t);
uint64_t FUN_140e8f110(uint64_t, uint64_t);

uint64_t FUN_1409b5490(uint64_t arg1, uint64_t arg2)
{
    FUN_14108b4d0();
    FUN_140d06e20(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    FUN_14001de60(arg2, arg1 + 0x1c);
    FUN_14001de60(arg2, arg1 + 0x20);
    FUN_140d06e20(arg2, arg1 + 0x2c, 4, 4);
    FUN_1408ab020(arg1 + 0x30, arg2);
    return FUN_140e8f110(arg1 + 0x24, arg2);
}
}   // namespace f4m_1409b5490

// @f4 0x1409b5510
namespace f4m_1409b5510 {
extern uint32_t DAT_145a5d104;
extern const char DAT_142d0fe08[];
extern uint32_t DAT_145a5d100;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409b5510()
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = FUN_14108a550(DAT_142d0fe08);
    }
    return DAT_145a5d100;
}
}   // namespace f4m_1409b5510

// @f4 0x1409b5a70
namespace f4m_1409b5a70 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

class Actor;

template <class T>
class CombatFlagsT
{
public:
	T value;
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
	enum TYPE
	{
		kNone = 0
	};
	CombatSuppressiveFireBehavior(Actor* a_suppressor, Actor* a_actor, const NiPoint3& a_threat, TYPE a_type, CombatFlagsT<int> a_flags) throw();
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				_InterlockedIncrement(&a_object->m_refCount);
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

class CombatSuppressiveFireRequest
{
public:
	NiPointer<CombatSuppressiveFireBehavior> const& CreateSuppressiveFireBehavior(Actor* apSuppressor);

	void*                                    unk00;           // 00
	void*                                    unk08;           // 08
	void*                                    unk10;           // 10
	Actor*                                   pActor;          // 18
	float                                    unk20;           // 20
	float                                    unk24;           // 24
	float                                    unk28;           // 28
	NiPoint3                                 threatLocation;  // 2C
	float                                    unk38;           // 38
	float                                    unk3c;           // 3C
	NiPointer<CombatSuppressiveFireBehavior> spBehavior;      // 40
	CombatSuppressiveFireBehavior::TYPE      eType;           // 48
	CombatFlagsT<int>                        flags;           // 4C
};

// src: PC_PDB_2019 0x1409b5a70
NiPointer<CombatSuppressiveFireBehavior> const& CombatSuppressiveFireRequest::CreateSuppressiveFireBehavior(Actor* apSuppressor)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = DAT_1438cc980.Allocate(0x38, 0, false);
	CombatSuppressiveFireBehavior* behavior = new (memory) CombatSuppressiveFireBehavior(apSuppressor, pActor, threatLocation, eType, flags);
	spBehavior = behavior;
	return spBehavior;
}
}   // namespace f4m_1409b5a70

// @f4 0x1409b5b20
namespace f4m_1409b5b20 {
// src: PC_PDB_2019 0x1409b5b20
class CombatSuppressiveFireBehavior {
public:
    char state[8];
    unsigned participants;
    char targets[16];
    unsigned first, second;
};
template<class T> class CombatBlackboardKey {};
class CombatBlackboard {
public:
    template<class T> bool Get(const CombatBlackboardKey<T>& key, T& value) const;
};
extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> DAT_145a5d0b0;
struct CombatController { char state[0x58]; CombatBlackboard* blackboard; };
class Actor { public: char state[0x328]; CombatController* combatController; };
class CombatTacticalUtilities {
public:
    static bool IsSuppressing(Actor*);
};
bool CombatTacticalUtilities::IsSuppressing(Actor* actor) {
    CombatSuppressiveFireBehavior* behavior = 0;
    return actor->combatController &&
        actor->combatController->blackboard->Get(DAT_145a5d0b0, behavior) &&
        behavior && behavior->first && behavior->participants >= (behavior->first == behavior->second ? 1u : 2u);
}
}   // namespace f4m_1409b5b20

// @f4 0x1409b5b90
namespace f4m_1409b5b90 {
struct Inner
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Middle
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
    Inner* unknown040;
};

struct Object
{
    uint8_t unknown000[0x328];
    Middle* unknown328;
};

extern uint32_t DAT_145a5c970;

bool FUN_1409b5b90(Object* object)
{
    Middle* middle = object->unknown328;
    return middle != nullptr &&
           (middle->unknown040->unknown030 > 1 ||
            (middle->unknown038 & (1 << DAT_145a5c970)) > 0);
}
}   // namespace f4m_1409b5b90

// @f4 0x1409b5bd0
namespace f4m_1409b5bd0 {
extern "C" void FUN_1409b7bb0(void* a, void* b, uint32_t c);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);

struct Cls_1409b5bd0 {
    uint8_t unk00[0x18];
    void* ptr18;
    uint8_t unk20[0x2c];
    uint32_t flags4c;
};

extern "C" bool FUN_1409b5bd0(Cls_1409b5bd0* self)
{
    self->flags4c |= 0x80000000U;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr18) + 0x328);
    FUN_1409b7bb0(p, self, 0);
    bool result = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) > 0;
    if (*reinterpret_cast<void**>(self) != nullptr) {
        FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(self));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    self->flags4c &= 0x7FFFFFFFU;
    return result;
}
}   // namespace f4m_1409b5bd0

// @f4 0x1409b5c40
namespace f4m_1409b5c40 {
class HandleManager;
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
  char pad08[0x8];
  unsigned flags;
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }

};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x2d0 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  unsigned uiFlags;   // 2d0
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    unsigned bits = handle.value;
    if (bits) {
      unsigned index = bits & 0x1fffff;
      unsigned age = bits & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle &handle) throw() {
    ActorManager::GetSmartPointer(handle, held);
    actor = held.ptr;
  }
};

class CombatDialogueManager {
public:
  bool StartDialogue(Actor *apSpeaker, TESObjectREFR *apTarget, int aiDialogueType,
                     int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const throw();
};
extern CombatDialogueManager *DAT_145a5c978;

class CombatSuppressiveFireBehavior {
public:
  char behaviorState[0x1c];
  ActorHandle hTarget;        // 1c
  ActorHandle hLastTarget;    // 20
  char pad24[0x2c - 0x24];
  int eDialogueType;          // 2c
  unsigned uiFlags;           // 30
  bool TestFlag(unsigned auiBit) const throw() { return (uiFlags >> auiBit) & 1; }
};
class CombatSuppressiveFireRequest {
public:
  char requestState[0x18];
  Actor *pActor;              // 18
};

class CombatTacticalUtilities {
protected:
  static CombatSuppressiveFireBehavior *FindSuppressor(CombatSuppressiveFireRequest &arRequest) throw();
public:
  static CombatSuppressiveFireBehavior *RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest);
};

// src: PC_PDB_2019 0x1409b5c40
CombatSuppressiveFireBehavior *CombatTacticalUtilities::RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &arRequest) {
  CombatSuppressiveFireBehavior *pSuppressor = FindSuppressor(arRequest);
  if (pSuppressor) {
    pSuppressor->uiFlags |= 8;
    if (pSuppressor->hTarget.value != pSuppressor->hLastTarget.value && !pSuppressor->TestFlag(1) &&
        !arRequest.pActor->TestFlag(14)) {
      bool bStarted;
      {
        const int eType = pSuppressor->eDialogueType;
        const int edialogueTopicArray[5] = {0x2a, 0x2a, 0x2a, 0x29, 0x2a};
        ActorHandle hTarget(pSuppressor->hTarget.value);
        ActorRef sptarget(hTarget);
        bStarted = DAT_145a5c978->StartDialogue(arRequest.pActor, sptarget.actor, 3,
                                                edialogueTopicArray[eType], false, -1.0f);
      }
      if (bStarted)
        pSuppressor->uiFlags |= 4;
      else
        pSuppressor->uiFlags &= ~4u;
    }
  }
  return pSuppressor;
}
}   // namespace f4m_1409b5c40

// @f4 0x1409b5d90
namespace f4m_1409b5d90 {
struct ScratchContext_1409b5d90
{
    void* arg1;                
    void* arg2;                
    void* arg3;                
    float* floatSlot;          
    void** resultSlot;         
};

struct ScratchManager_1409b5d90
{
    uint8_t unk00[0x10];       
    void* unk10;               
    uint8_t unk18[0x290];      
};

struct GlobalState_1409b5d90
{
    uint8_t unk000[0x2a0];                 
    ScratchManager_1409b5d90 scratch;      
};

extern GlobalState_1409b5d90* DAT_1459d64c8;

void FUN_141b10930(ScratchManager_1409b5d90* manager, void* arg2, void* arg3);
void FUN_1409b76d0(void* worker, ScratchContext_1409b5d90** context);
void FUN_141b10bf0(ScratchManager_1409b5d90* manager);

void* FUN_1409b5d90(void* arg1, void* arg2, void* arg3)
{
    ScratchManager_1409b5d90* manager = &DAT_1459d64c8->scratch;
    float zero = 0.0f;
    void* result = 0;
    ScratchContext_1409b5d90 context = { arg1, arg2, arg3, &zero, &result };

    FUN_141b10930(manager, arg2, arg3);

    ScratchContext_1409b5d90* contextPtr = &context;
    FUN_1409b76d0(&manager->unk10, &contextPtr);

    if (manager)
        FUN_141b10bf0(manager);

    return result;
}
}   // namespace f4m_1409b5d90

// @f4 0x1409b5e20
namespace f4m_1409b5e20 {
extern "C" float FUN_1409b6040();

extern "C" bool FUN_1409b5e20()
{
    float val = FUN_1409b6040();
    return (val > 0.0f);
}
}   // namespace f4m_1409b5e20
