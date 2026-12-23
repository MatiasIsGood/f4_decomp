// src/f4staging/f4blk_140e90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e94150
namespace f4m_140e94150 {
extern "C" void FUN_14000ac90(void* self, void** out);
extern "C" void FUN_1400995b0(void* self, void* arg);

struct Cls_140e94150 {
    uint8_t unk00[0x14];
    uint8_t unk14[0xec];
    void* unk100;
};

struct RefCounted_140e94150 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140e94150(Cls_140e94150* self, void* arg)
{
    void* result = nullptr;
    FUN_14000ac90(self->unk14, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        FUN_1400995b0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100), arg);
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x68 / 8])(ptr, 0x80000000U);
        RefCounted_140e94150* rc = reinterpret_cast<RefCounted_140e94150*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140e94150

// @f4 0x140e946d0
namespace f4m_140e946d0 {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData[0x18];
  ExtraDataList *spExtraList;
  bool IsAnOwner(const Actor *, bool, bool) const throw();
  TESForm *GetOwner() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList {
public:
  bool GetOwnedNoCrime() const throw();
  TBO_InstanceData *GetInstanceData() const throw();
};
class MovementControl {
public:
  virtual ~MovementControl();
  virtual void SetSpeed(float) throw();
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Shutdown();
  virtual MovementControl *GetInterface(const void *);
  void SetControlsDriven() throw();
  void SetAIDriven() throw();
};
class Actor : public TESObjectREFR {
public:
  float GetLooking() const throw();
  void SetLooking(float) throw();
  void StealAlarm(TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *,
                  bool) throw();
  ActorHandle GetActorHandle() throw();
  bool QSupportsMountDirectControl() const throw();
};
extern MovementControllerNPC *const &FUN_140dadbf0(const Actor *) throw();
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[284];
    void (PlayerCharacter::*SetLastRiddenMount)(ActorHandle) throw();
    ActorHandle (PlayerCharacter::*QLastRiddenMount)() const throw();
  } *methods;
  ActorHandle FUN_140d89690() throw();
};
extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern float DAT_1437956a8;
extern const char DAT_1458e1b20;
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager *DAT_1458d0888;
extern bool FUN_14018c160(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *, bool) throw();
extern bool FUN_14018bf80(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *) throw();
class PlayerCamera {
public:
  char cameraState[0x64];
  ActorHandle hCameraTarget;
  void StartMountMode(const NiPointer<Actor> &) throw();
};
extern PlayerCamera *DAT_1458ceb28;
class RefrInteraction {
public:
  char syncState[0x10];
  ActorHandle hActor;
  bool GetTargetAsActor(NiPointer<Actor> &) const throw();
};
class MountInteraction : public RefrInteraction {
  void BeginMountState() throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
// src: PC_PDB_2019 0x140e946d0
void MountInteraction::BeginMountState() throw() {
  NiPointer<Actor> spactor;
  ActorHandles::GetSmartPointer(hActor, spactor);
  NiPointer<Actor> spmount;
  if (!spactor.ptr || !GetTargetAsActor(spmount))
    return;
  ExtraDataList *extra = spmount.ptr->spExtraList;
  TESForm *base = spmount.ptr->pObjectReference;
  BGSObjectInstance objInstance(base, extra->GetInstanceData());
  bool owned = spmount.ptr->IsAnOwner(spactor.ptr, true, false);
  if (!owned && !spmount.ptr->spExtraList->GetOwnedNoCrime()) {
    Actor *mount = spmount.ptr;
    spactor.ptr->StealAlarm(mount, &objInstance, 1, 0, mount->GetOwner(),
                            false);
  }
  if (spactor.ptr == DAT_1459d6fd0) {
    if (owned) {
      NiPointer<Actor> pprev(
          (DAT_145aa4388->*DAT_145aa4388->methods->QLastRiddenMount)());
      if (pprev.ptr != spmount.ptr) {
        if (pprev.ptr)
          FUN_14018c160(DAT_1458d0888, pprev.ptr, DAT_145aa4388, false);
        FUN_14018bf80(DAT_1458d0888, spmount.ptr, DAT_145aa4388);
      }
      PlayerCharacter *player = DAT_145aa4388;
      (player->*player->methods->SetLastRiddenMount)(
          spmount.ptr->GetActorHandle());
    }
    PlayerCamera *camera = DAT_1458ceb28;
    if (DAT_145aa4388->FUN_140d89690().value == camera->hCameraTarget.value)
      DAT_1458ceb28->StartMountMode(spmount);
    if (FUN_140dadbf0(spmount.ptr) &&
        spmount.ptr->QSupportsMountDirectControl()) {
      FUN_140dadbf0(spmount.ptr)->SetControlsDriven();
      MovementControl *control =
          FUN_140dadbf0(spmount.ptr)->GetInterface(&DAT_1458e1b20);
      if (control)
        control->SetSpeed(DAT_1437956a8);
    }
  } else
    FUN_140dadbf0(spactor.ptr)->SetAIDriven();
  Actor *mount = spmount.ptr;
  mount->SetLooking(spactor.ptr->GetLooking());
}
}   // namespace f4m_140e946d0

// @f4 0x140e94b40
namespace f4m_140e94b40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e94b40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e94b40

// @f4 0x140e94b70
namespace f4m_140e94b70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e94b70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e94b70

// @f4 0x140e94ba0
namespace f4m_140e94ba0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e94ba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e94ba0

// @f4 0x140e94c20
namespace f4m_140e94c20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e94c20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e94c20

// @f4 0x140e94cb0
namespace f4m_140e94cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e94cb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e94cb0

// @f4 0x140e94cd0
namespace f4m_140e94cd0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e94cd0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e94cd0

// @f4 0x140e94d20
namespace f4m_140e94d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e94d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e94d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e94d20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140e94d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e94d20(void* context, Entry140e94d20** item)
{
    EntryManager140e94d20* manager = DAT_1438ccfd0;
    Entry140e94d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e94d20

// @f4 0x140e94d70
namespace f4m_140e94d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e94d70(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e94d70

// @f4 0x140e94e10
namespace f4m_140e94e10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e94e10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e94e10

// @f4 0x140e94e50
namespace f4m_140e94e50 {
void FUN_1400115b0(void* apArg1);

int FUN_140e94e50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e94e50

// @f4 0x140e94e90
namespace f4m_140e94e90 {
struct Form_140e94e90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e94e90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e94e90** form);

struct Functor_140e94e90
{
    const uint8_t* formType;
    Collector_140e94e90** collector;

    uint32_t operator()(Form_140e94e90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e94e90(Functor_140e94e90* self, Form_140e94e90** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e94e90

// @f4 0x140e94f40
namespace f4m_140e94f40 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140e94f40(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140e94f40

// @f4 0x140e94fb0
namespace f4m_140e94fb0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140e94fb0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140e94fb0
