// src/f4staging/f4blk_141100000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411080c0
namespace f4m_1411080c0 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_1411080c0(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_1411080c0

// @f4 0x141108110
namespace f4m_141108110 {
// A reference-counted engine object: vtable first, reference count second.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    long DecRefCount() { return _InterlockedDecrement((long*)&refCount); }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old) {
                long count = old->DecRefCount();
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

struct Target {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t m_third;
};

extern NiRefObject* FUN_14108b190(void* object);
extern void FUN_140e8f110(void* dest, void* object);

// src: none; placeholder name.
void FUN_141108110(Target* self, void* object)
{
    self->m_first = FUN_14108b190(object);
    self->m_second = FUN_14108b190(object);
    FUN_140e8f110(&self->m_third, object);
}
}   // namespace f4m_141108110

// @f4 0x141108260
namespace f4m_141108260 {
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned id) : value(id) {}
  ActorHandle() : value(0) {}
  ActorHandle(const ActorHandle &src) : value(src.value) {}
};
extern ActorHandle DAT_1438cce04;
struct HandleReferences {
  virtual ~HandleReferences();
  virtual void DeleteThis() throw();
  long count;
  void release() throw() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      DeleteThis();
  }
};
struct Point3 {
  float x, y, z;
  Point3 operator-(const Point3 &right) const {
    Point3 p = {x - right.x, y - right.y, z - right.z};
    return p;
  }
};
struct AimQuery {
  unsigned short slot;
  unsigned char mode;
};
struct CombatActor {
  struct Methods {
    void *objectMethods[0x898 / 8];
    Point3 *(*getPoint)(CombatActor *, Point3 *, unsigned);
  } *methods;
  char form[0x18];
  HandleReferences references;
  char actorState[0xd0 - 0x30];
  Point3 position;
  bool FUN_140e04ce0(void *, AimQuery &, Point3 &) throw();
};
extern bool FUN_140023870(const ActorHandle &, CombatActor *&) throw();
struct ActorSource {
  CombatActor *cached;
  ActorHandle selected;
  ActorSource() : cached(0), selected() {}
  ActorSource(const ActorSource &src)
      : cached(src.cached), selected(src.selected) {}
  ActorSource(CombatActor *actor, ActorHandle handle)
      : cached(actor), selected(actor ? DAT_1438cce04 : handle) {}
};
struct ResolvedActor {
  struct HeldActor {
    CombatActor *ptr;
    HeldActor() : ptr(0) {}
    ~HeldActor() throw() {
      CombatActor *previous = ptr;
      if (previous) {
        previous->references.release();
      }
    }
  } retained;
  CombatActor *actor;
  explicit ResolvedActor(const ActorSource &src) throw() { resolve(src); }
  CombatActor *resolve(const ActorSource &source) {
    if (source.selected.value) {
      FUN_140023870(source.selected, retained.ptr);
      actor = retained.ptr;
    } else {
      actor = source.cached;
    }
    return actor;
  }
};

struct ActorSlot {
  CombatActor *actor;
  void assign(CombatActor *const &value) throw() {
    CombatActor *old = actor;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->references.count);
      actor = value;
      if (old)
        old->references.release();
    }
  }
};
struct CombatController {
  char controllerData[0x68];
  ActorHandle owner;
  char runtimeData[0x178 - 0x6c];
  CombatActor *cachedOwner;
};
struct TargetSelection {
  ActorSource primary, fallback;
};
struct CombatTarget {
  char targetData[0x10];
  CombatController *controller;
  TargetSelection FUN_140898120() throw();
  ActorSource owner() const {
    return controller ? ActorSource(controller->cachedOwner, controller->owner)
                      : ActorSource();
  }
};
struct CombatRuntime {
  char settings[0x170];
  void *request;
  char runtimeData[0x1c8 - 0x178];
  unsigned status;
};
struct AimState {
  CombatRuntime *runtime;
  char requestData[0x20];
  CombatTarget *target;
  char selection[0x10];
  ActorSlot owner, opponent;
  Point3 offset;
  void FUN_1411ec750(void *) throw();
};
void FUN_141108260(AimState *state, CombatRuntime *runtime) {
  state->runtime = runtime;
  state->FUN_1411ec750(runtime->request);
  {
    ResolvedActor resolved(state->target->owner());
    state->owner.assign(resolved.actor);
  }
  {
    ResolvedActor resolved(state->target->FUN_140898120().primary);
    state->opponent.assign(resolved.actor);
  }
  if (!state->owner.actor) {
    runtime->status = 2;
  } else {
    AimQuery query = {0, 0};
    if (!state->owner.actor->FUN_140e04ce0(0, query, state->offset)) {
      CombatActor *actor = state->owner.actor;
      Point3 point;
      state->offset =
          *actor->methods->getPoint(actor, &point, true) - actor->position;
    }
  }
}
}   // namespace f4m_141108260

// @f4 0x141108490
namespace f4m_141108490 {
struct Object;

struct Member30_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	Member30_Object k30;
	Member38_Object k38;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1408aaa50(void*, unsigned __int64);

void FUN_141108490(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u28);
	FUN_1408aaa50(&apThis->k30, auiArg1);
	FUN_1408aaa50(&apThis->k38, auiArg1);
}
}   // namespace f4m_141108490

// @f4 0x1411084e0
namespace f4m_1411084e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

struct LoadedValue
{
	void* m_data;  // 00
};

void FUN_1408aaae0(LoadedValue* a_value, LoadSource* a_source);

// Loads the object pointer at +0x28 from the source, then the values at +0x30 and +0x38.
struct PointerThenTwoValues
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	LoadedValue            m_first;   // 30
	LoadedValue            m_second;  // 38

	void FUN_1411084e0(LoadSource* a_source);
};

void PointerThenTwoValues::FUN_1411084e0(LoadSource* a_source)
{
	m_object = FUN_14108b190(a_source);
	FUN_1408aaae0(&m_first, a_source);
	FUN_1408aaae0(&m_second, a_source);
}
}   // namespace f4m_1411084e0

// @f4 0x141108550
namespace f4m_141108550 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct CopiedValue
{
	void* m_data;  // 00
};

// Copies the first field, the object pointer at +0x28 (NiPointer assignment) and the values at +0x30 and +0x38 from
// another instance; the fields between +8 and +0x20 are left as they are.
struct PointerAndTwoValues
{
	void*                  m_head;    // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	CopiedValue            m_first;   // 30
	CopiedValue            m_second;  // 38

	void FUN_141108550(const PointerAndTwoValues& a_other);
};

void PointerAndTwoValues::FUN_141108550(const PointerAndTwoValues& a_other)
{
	m_head = a_other.m_head;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_first = a_other.m_first;
	m_second = a_other.m_second;
}
}   // namespace f4m_141108550

// @f4 0x1411085c0
namespace f4m_1411085c0 {
extern "C" void FUN_1410b8990(float* out, float* a, float* b);
extern "C" float DAT_1437d2824;
extern "C" float DAT_142c48d60;
extern "C" float DAT_1437228b0;

struct Cls_1411085c0 {
    uint8_t unk00[0x28];
    uint8_t* unk28;
};

extern "C" int FUN_1411085c0(Cls_1411085c0* self, float* vec)
{
    uint8_t* rax = self->unk28;
    float z = vec[2];
    float y = vec[1];
    float out0 = 0.0f;
    float out1 = 0.0f;
    z -= *reinterpret_cast<float*>(rax + 0x20);
    y -= *reinterpret_cast<float*>(rax + 0x1c);
    float x = vec[0];
    x -= *reinterpret_cast<float*>(rax + 0x18);
    float in[3];
    in[0] = x;
    in[1] = y;
    in[2] = z;
    FUN_1410b8990(in, &out0, &out1);
    float scale = DAT_142c48d60 / DAT_1437228b0;
    float q = DAT_1437d2824;
    float a = q * out0 * scale;
    float b = q * out1 * scale;
    int ic = static_cast<int>(b);
    int ia = static_cast<int>(a);
    return (ia << 0x10) + ic;
}
}   // namespace f4m_1411085c0

// @f4 0x141108e90
namespace f4m_141108e90 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_141108e90(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_141108e90

// @f4 0x141108ee0
namespace f4m_141108ee0 {
// A reference-counted engine object: vtable first, reference count second.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&refCount); }
    long DecRefCount() { return _InterlockedDecrement((long*)&refCount); }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old) {
                long count = old->DecRefCount();
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

struct Target {
    NiPointer<NiRefObject> m_first;
    NiPointer<NiRefObject> m_second;
    uint64_t m_third;
};

extern NiRefObject* FUN_14108b190(void* object);
extern void FUN_140e8f110(void* dest, void* object);

// src: none; placeholder name.
void FUN_141108ee0(Target* self, void* object)
{
    self->m_first = FUN_14108b190(object);
    self->m_second = FUN_14108b190(object);
    FUN_140e8f110(&self->m_third, object);
}
}   // namespace f4m_141108ee0
