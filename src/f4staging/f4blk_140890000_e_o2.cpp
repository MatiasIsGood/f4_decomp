// src/f4staging/f4blk_140890000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14089e230
namespace f4m_14089e230 {
// src: reasoned name. The object tested: a flag at +0x6d.
struct TestedState230 {
    char unk00[0x6d];
    bool blocked;  // 6D
};

bool FUN_14108e4b0(TestedState230* state);  // the further test

// src: reasoned name. An object holding the state at +0x48.
struct StateOwner230 {
    char unk00[0x48];
    TestedState230* state;  // 48
};

// src: reasoned name. True when the state is not blocked and fails 0x14108e4b0.
bool FUN_14089e230(StateOwner230* owner)
{
    TestedState230* state = owner->state;
    if (!state->blocked && !FUN_14108e4b0(state)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14089e230

// @f4 0x14089e260
namespace f4m_14089e260 {
// src: reasoned name. The fields this function touches.
struct Record_14089e260 {
    char unk0[0x6d];
    bool flag;  // 6d
};

// src: reasoned name. Returns the flag at +0x6d of the object at +0x48.
bool FUN_14089e260(void* const* holder)
{
    return reinterpret_cast<const Record_14089e260*>(holder[9])->flag;
}
}   // namespace f4m_14089e260

// @f4 0x14089e270
namespace f4m_14089e270 {
struct Counter {
    uint64_t unk00;
};

struct CounterOwner;

inline Counter* GetCounter(CounterOwner* owner) {
    return *reinterpret_cast<Counter**>(reinterpret_cast<char*>(owner) + 0x40);
}

inline uint32_t GetCount(Counter* counter) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(counter) + 0x98);
}

// True when the owner has a counter that is above zero.
bool FUN_14089e270(CounterOwner* owner) {
    Counter* counter = GetCounter(owner);
    bool result = false;
    if (counter) {
        result = GetCount(counter) > 0;
    }
    return result;
}
}   // namespace f4m_14089e270

// @f4 0x14089e7d0
namespace f4m_14089e7d0 {
class Actor;
class CombatController;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class Actor : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  T *object;
  void *pReserved;
  NiPointer() : object(0) {}
  operator T *() const { return object; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(ActorHandle &arHandle, NiPointer<T> &arOut);
};

class CombatTargetSelector : public NiRefObject {
public:
  virtual void FUN_vfunc2();
  virtual void FUN_vfunc3();
  virtual void FUN_vfunc4();
  virtual void Update();
  virtual ActorHandle &SelectTarget(ActorHandle &arHandle);
  CombatController *pController;
  ActorHandle hTarget;
  float fScore;
  unsigned uiFlags;
  bool IsEnabled() const { return (uiFlags & 1) != 0; }
  bool IsUnblocked() const { return (~(uiFlags >> 1) & 1) != 0; }
};

extern int FUN_1408a3270(const CombatTargetSelector *, const CombatTargetSelector *);

template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator> &, const Order &, unsigned, unsigned) throw();
template <class T, class Order, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &, const Order &, unsigned, unsigned) throw();

class CombatEventSource {
public:
  char pad[0x40];
};

class CombatController : public CombatEventSource {
public:
  void UpdateTarget();
  bool CanChangeTarget() const;
  void SetTarget(Actor *apTarget);

  char padFields[0x2c];
  ActorHandle hTarget;
  char padMore[0x90];
  BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> TargetSelectorArray;
  char padSel[8];
  CombatTargetSelector *pActiveTargetSelector;
};

typedef int (*SelectorCompare)(const CombatTargetSelector *, const CombatTargetSelector *);

typedef BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> SelectorArray;

static inline void SortSelectors(SelectorArray &arArray, const SelectorCompare &arCompare) {
  if (arArray.size > 1) {
    unsigned uiHigh = arArray.size - 1;
    if (uiHigh) {
      unsigned uiPivot = ArrayPartitionRecursive(arArray, arCompare, 0, uiHigh);
      if (uiPivot)
        ArrayQuickSortRecursive(arArray, arCompare, 0, uiPivot - 1);
      if (uiPivot < arArray.size - 1)
        ArrayQuickSortRecursive(arArray, arCompare, uiPivot + 1, uiHigh);
    }
  }
}

// src: PC_PDB_2019 0x14089e7d0
void CombatController::UpdateTarget() {
  for (unsigned i = 0; i < TargetSelectorArray.size; ++i) {
    CombatTargetSelector *pSelector = TargetSelectorArray[i];
    if (pSelector->IsUnblocked())
      pSelector->Update();
  }
  SortSelectors(TargetSelectorArray, FUN_1408a3270);
  ActorHandle hNewTarget = DAT_1438cce04;
  pActiveTargetSelector = 0;
  for (unsigned i = 0; i < TargetSelectorArray.size; ++i) {
    CombatTargetSelector *pSelector = TargetSelectorArray[i];
    if (pSelector->IsEnabled() && pSelector->IsUnblocked()) {
      ActorHandle hSelected;
      hNewTarget = pSelector->SelectTarget(hSelected);
      if (hNewTarget.value) {
        pActiveTargetSelector = TargetSelectorArray[i];
        break;
      }
    }
  }
  if (hNewTarget.value != hTarget.value && CanChangeTarget()) {
    ActorHandle hSmartTarget = hNewTarget;
    NiPointer<Actor> spTarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hSmartTarget, spTarget);
    Actor *pTarget = spTarget.object;
    SetTarget(pTarget);
    if (pTarget)
      pTarget->DecRefCount();
  }
}
}   // namespace f4m_14089e7d0

// @f4 0x14089e960
namespace f4m_14089e960 {
class CombatTargetSelector;

struct SelectorArray
{
    BSTArrayHeapAllocator kAlloc;
    BSTArrayBase kBase;

    void push_back(CombatTargetSelector* apItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kAlloc);
        uint32_t uiIndex = kBase.AddUninitialized(kFunctor, kAlloc.capacity, sizeof(CombatTargetSelector*));
        if (uiIndex != 0xFFFFFFFF)
            new (&((CombatTargetSelector**)kAlloc.data)[uiIndex]) CombatTargetSelector*(apItem);
    }
};

class CombatController
{
public:
    void AddTargetSelector(CombatTargetSelector* apTargetSelector);

    char pad0[0x100];
    SelectorArray kTargetSelectors;
};

// src: PC_PDB_2019 0x14089e960
void CombatController::AddTargetSelector(CombatTargetSelector* apTargetSelector)
{
    kTargetSelectors.push_back(apTargetSelector);
}
}   // namespace f4m_14089e960

// @f4 0x14089e9d0
namespace f4m_14089e9d0 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x20];
    void* unknown120;
};

void FUN_1408a6590(void* object, void** element);

void FUN_14089e9d0(Object* object, void* element)
{
    void* original = element;
    FUN_1408a6590(&object->unknown100, &element);
    if (original == object->unknown120)
        object->unknown120 = 0;
}
}   // namespace f4m_14089e9d0

// @f4 0x14089ea20
namespace f4m_14089ea20 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x118.  src: reasoned name
struct Holder {
    char unknown000[0x118];
    RefObject* object;

    void FUN_14089ea20(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_14089ea20(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_14089ea20

// @f4 0x14089ed40
namespace f4m_14089ed40 {
// Stand-in for the class this setter belongs to; only the field this
// function touches is known. Fields are named at their offsets.
struct Unk_14089ed40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int   unk78;
};
static_assert(offsetof(Unk_14089ed40, unk78) == 0x78, "unk78 offset");

bool FUN_14089ed70(Unk_14089ed40* obj);

// FUN_14089ed40: store the value, then hand off to the update routine.
bool FUN_14089ed40(Unk_14089ed40* obj, int value) {
    obj->unk78 = value;
    return FUN_14089ed70(obj);
}
}   // namespace f4m_14089ed40

// @f4 0x14089ed50
namespace f4m_14089ed50 {
// Stand-in for the object that keeps two copies of the same value.
struct TwoField_14089ed50
{
    uint8_t unk00[0x74];
    uint32_t unk74;                 // 0x74
    uint32_t unk78;                 // 0x78
};

// Stores the value in both slots.
void FUN_14089ed50(TwoField_14089ed50* self, uint32_t value)
{
    self->unk78 = value;
    self->unk74 = value;
}
}   // namespace f4m_14089ed50

// @f4 0x14089ed60
namespace f4m_14089ed60 {
struct Obj {
    char m_pad_0x0[0x78];
    int m_value;
};

void FUN_14089ed60(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14089ed60

// @f4 0x14089ef30
namespace f4m_14089ef30 {
extern "C" void FUN_1411f8bf0(void* a, void* b);
extern "C" void FUN_14089ed70(void* self);

struct Param_14089ef30 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_14089ef30(void* self, Param_14089ef30* param)
{
    if (param->unk14 == 2 && param->unk10 != 4) {
        FUN_1411f8bf0(param->unk00, param->unk08);
        FUN_14089ed70(self);
    }
}
}   // namespace f4m_14089ef30

// @f4 0x14089ef90
namespace f4m_14089ef90 {
struct RuntimeObject
{
    int16_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x1e8;
        return *reinterpret_cast<int16_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }
};

struct ObjectController
{
    RuntimeObject* Object() const
    {
        const size_t objectOffset = 0x50;
        return *reinterpret_cast<RuntimeObject* const*>(reinterpret_cast<const char*>(this) + objectOffset);
    }

    void FUN_14089ef90(bool enabled);
};

void ObjectController::FUN_14089ef90(bool enabled)
{
    RuntimeObject* object = Object();
    const uint16_t enabledFlag = 1;
    if (enabled)
    {
        object->StateFlags() |= enabledFlag;
    }
    else
    {
        object->StateFlags() &= ~enabledFlag;
    }
}
}   // namespace f4m_14089ef90
