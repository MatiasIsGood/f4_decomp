// src/f4staging/f4blk_141090000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x141093470
namespace f4m_141093470 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_141093470 {
    uint8_t unk00[0x10];
    uint64_t val10;
    uint8_t unk18[0x58];
    BSSpinLock lock;
};

void FUN_141093470(Obj_141093470* self) {
    LockGuard guard(&self->lock);
    self->val10 = 0;
}
}   // namespace f4m_141093470

// @f4 0x1410934d0
namespace f4m_1410934d0 {
// The larger of two scaled values of the object: FUN_140d864d0 times the constant DAT_142c49180 and the setting at
// DAT_143720060, or FUN_140d86590 times the setting at DAT_143720078. Real names unknown.

extern float DAT_143720060;
extern float DAT_143720078;
extern const float DAT_142c49180;

struct Object1410934d0;
float FUN_140d864d0(Object1410934d0* object);
float FUN_140d86590(Object1410934d0* object);

float FUN_1410934d0(Object1410934d0* object)
{
    float firstScale = DAT_143720060;
    float first = FUN_140d864d0(object) * DAT_142c49180 * firstScale;
    float secondScale = DAT_143720078;
    float second = FUN_140d86590(object) * secondScale;
    return first > second ? first : second;
}
}   // namespace f4m_1410934d0

// @f4 0x1410938e0
namespace f4m_1410938e0 {
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) { LoadDataEndian(&value, sizeof(T), sizeof(T)); }
  void Read(NiPoint3 &value) { LoadDataEndian(&value, sizeof(value), sizeof(float)); }
};
class HandleManager;
extern TESForm *FUN_140152c90(unsigned);
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
extern unsigned DAT_1438cce04;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> __forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>(DAT_1438cce04);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(FUN_140152c90(formID));
  out = MakeHandle<T>(form);
}

class CombatObject : public NiRefObject {};
class CombatTargetLocationSearchResult : public CombatObject {};
extern CombatObject *FUN_14108b190(BGSLoadGameBuffer *);
struct CombatTargetLocationAngle {
  float fAngle, fWidth, fStart, fEnd;
  void LoadGame(BGSLoadGameBuffer *b) {
    b->Read(fAngle);
    b->Read(fWidth);
    b->Read(fStart);
    b->Read(fEnd);
  }
};
struct CombatTargetLocationData {
  unsigned uiKey;
  CombatTargetLocationAngle Angle;
  NiPoint3 Location;
};
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  bool SetSize(unsigned count) {
    if (!count) {
      if (data)
        size = 0;
    } else if (count != size && count > capacity) {
      bool ok = !capacity ? Allocate(count, sizeof(T)) : Reallocate(count, size, 0, 0, sizeof(T));
      if (!ok)
        return false;
    }
    size = count;
    return true;
  }
};
template <> bool BSTArray<unsigned>::SetSize(unsigned);
class CombatTargetLocationSearch : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  CombatTargetLocationSearchResult *pTargetLocationSearchResult;
  BSTArray<unsigned> GoalTriangleKeyArray;
  BSTArray<CombatTargetLocationData> GoalLocationArray;
  ActorHandle hActor, hTarget;
  unsigned uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  unsigned eState, uiGoalLocationIndex;
  BSSpinLock ResultLock;
};
// src: PC_PDB_2019 0x1410938e0
void CombatTargetLocationSearch::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  pTargetLocationSearchResult =
      static_cast<CombatTargetLocationSearchResult *>(FUN_14108b190(apLoadGameBuffer));
  unsigned keys = apLoadGameBuffer->LoadVariableSizedValue();
  GoalTriangleKeyArray.SetSize(keys);
  for (unsigned i = 0; i < keys; ++i)
    apLoadGameBuffer->Read(GoalTriangleKeyArray[i]);
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  GoalLocationArray.SetSize(locations);
  for (unsigned i = 0; i < locations; ++i) {
    CombatTargetLocationData &loc = GoalLocationArray[i];
    apLoadGameBuffer->Read(loc.uiKey);
    loc.Angle.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(loc.Location);
  }
  LoadHandle(apLoadGameBuffer, hActor);
  LoadHandle(apLoadGameBuffer, hTarget);
  apLoadGameBuffer->LoadFormID(uiTargetID);
  apLoadGameBuffer->Read(TargetLocation);
  apLoadGameBuffer->Read(fDistance);
  apLoadGameBuffer->Read(fActorSize);
  apLoadGameBuffer->Read(eState);
  apLoadGameBuffer->Read(uiGoalLocationIndex);
}
}   // namespace f4m_1410938e0

// @f4 0x141093be0
namespace f4m_141093be0 {
extern uint32_t DAT_145ad865c, DAT_145ad8658;
extern const char DAT_142d64190[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t FUN_141093be0() {
    if (!(DAT_145ad865c & 1)) {
        DAT_145ad865c |= 1;
        return DAT_145ad8658 = FUN_14108a550(DAT_142d64190);
    }
    return DAT_145ad8658;
}
}   // namespace f4m_141093be0

// @f4 0x141093c20
namespace f4m_141093c20 {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char DAT_142c4cc38[];

// CombatTargetLocationSearchResult vtable.  src: RTTI
extern "C" char DAT_142d641b8[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long DAT_145c08e70;

// The reference-counted argument.  src: reasoned name
struct RefObject {
    uint8_t m_pad000[8];
    volatile long m_lCount;   // +0x08
    uint8_t m_pad00c[4];
    void* m_pBack10;          // +0x10
};

// The search result.  src: RTTI (CombatTargetLocationSearchResult)
struct CombatTargetLocationSearchResult {
    void* m_pVTable;         // +0x00
    uint32_t m_uField08;     // +0x08
    uint32_t m_pad00c;
    RefObject* m_pField10;   // +0x10
    uint64_t m_uField18;     // +0x18
};

// Constructs the search result.  src: RTTI (CombatTargetLocationSearchResult)
CombatTargetLocationSearchResult* FUN_141093c20(
    CombatTargetLocationSearchResult* self, RefObject* arg)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = DAT_142c4cc38;
    self->m_uField08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);

    *pVTable = DAT_142d641b8;
    self->m_pField10 = arg;
    if (arg)
        _InterlockedIncrement(&arg->m_lCount);

    uint64_t* pField18 = &self->m_uField18;
    *pField18 = 0;

    self->m_pField10->m_pBack10 = self;
    return self;
}
}   // namespace f4m_141093c20

// @f4 0x141093c70
namespace f4m_141093c70 {
// Keeps the decrement result in a local, as the engine's DecRefCount does.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

// Holds the spin lock for its scope.
struct BSAutoLock_141093c70
{
    explicit BSAutoLock_141093c70(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_141093c70() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

// Reference-counted object released through virtual slot 1.
class RefCounted_141093c70
{
public:
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

// Smart pointer member: releases its object when destroyed.
template <class T>
struct RefPtr_141093c70
{
    ~RefPtr_141093c70() throw()
    {
        T* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    T* object;
};

class CombatTargetLocationSearchResult;

// The search the result belongs to: it points back at the result under its lock.
class CombatTargetLocationSearch_141093c70 : public RefCounted_141093c70
{
public:
    CombatTargetLocationSearchResult* result;   // 0x10
    char pad18[0x70 - 0x18];
    BSSpinLock lock;                            // 0x70
};

// Base class stand-in; its destructor is FUN_14108a530.
class Base_FUN_14108a530
{
public:
    virtual ~Base_FUN_14108a530() throw();

    void* data08;
};

// src: RTTI (class name)
class CombatTargetLocationSearchResult : public Base_FUN_14108a530
{
public:
    virtual ~CombatTargetLocationSearchResult() throw();

    RefPtr_141093c70<CombatTargetLocationSearch_141093c70> search;     // 0x10
    RefPtr_141093c70<RefCounted_141093c70> other;                       // 0x18
};

// Detaches the result from its search under the search's lock, then releases both references.
CombatTargetLocationSearchResult::~CombatTargetLocationSearchResult() throw()
{
    CombatTargetLocationSearch_141093c70* owner = search.object;
    BSAutoLock_141093c70 guard(&owner->lock);
    owner->result = 0;
}
}   // namespace f4m_141093c70

// @f4 0x141093df0
namespace f4m_141093df0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_141093df0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u10);
	FUN_14108bbf0(auiArg1, apThis->u18);
}
}   // namespace f4m_141093df0

// @f4 0x141093e30
namespace f4m_141093e30 {
extern "C" void* FUN_14108b190(void* self);

struct Cls_141093e30 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
};

struct RefCounted_141093e30 {
    volatile long refCount;
};

static inline void AssignRef_141093e30(void** slot, void* obj)
{
    void* old = *slot;
    if (old == obj) {
        return;
    }
    if (obj != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_141093e30*>(reinterpret_cast<uint8_t*>(obj) + 8)->refCount);
    }
    *slot = obj;
    if (old != nullptr) {
        long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_141093e30*>(reinterpret_cast<uint8_t*>(old) + 8)->refCount);
        if (v == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
        }
    }
}

extern "C" void FUN_141093e30(Cls_141093e30* self, void* arg)
{
    void* rbx = FUN_14108b190(arg);
    AssignRef_141093e30(&self->unk10, rbx);
    void* rsi = FUN_14108b190(arg);
    AssignRef_141093e30(&self->unk18, rsi);
}
}   // namespace f4m_141093e30

// @f4 0x141093ec0
namespace f4m_141093ec0 {
extern uint32_t DAT_145ad8664, DAT_145ad8660;
extern const char DAT_142d641e0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t FUN_141093ec0() {
    if (!(DAT_145ad8664 & 1)) {
        DAT_145ad8664 |= 1;
        return DAT_145ad8660 = FUN_14108a550(DAT_142d641e0);
    }
    return DAT_145ad8660;
}
}   // namespace f4m_141093ec0

// @f4 0x141093f00
namespace f4m_141093f00 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The actors that reserved one combat target.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatTargetReservation {
public:
    CombatTargetReservation(uint32_t targetHandle);

    uint32_t targetHandle;
    BSTArray reservations;
};

// src: modding community (Buffout 4 PDB)
CombatTargetReservation::CombatTargetReservation(uint32_t targetHandle) : targetHandle(targetHandle)
{
}
}   // namespace f4m_141093f00
