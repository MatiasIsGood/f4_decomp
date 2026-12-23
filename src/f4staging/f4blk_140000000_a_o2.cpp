// src/f4staging/f4blk_140000000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14000a030
namespace f4m_14000a030 {
extern "C" {
    void FUN_141b109b0(void*);
}

struct Holder {
    void* ptr;
};

Holder* FUN_14000a030(Holder* self, void* p)
{
    self->ptr = p;
    FUN_141b109b0(p);
    return self;
}
}   // namespace f4m_14000a030

// @f4 0x14000a080
namespace f4m_14000a080 {
extern "C" {
    void FUN_14000ab60(void*, void*);
}

struct Holder {
    void* ptr;
};

Holder* FUN_14000a080(Holder* self, void* arg)
{
    self->ptr = nullptr;
    FUN_14000ab60(arg, self);
    return self;
}
}   // namespace f4m_14000a080

// @f4 0x14000a0b0
namespace f4m_14000a0b0 {
void FUN_14000ac90(void* obj, void* out);

struct Holder0b0 {
    void* ptr;
};

Holder0b0* FUN_14000a0b0(Holder0b0* self, void* obj)
{
    self->ptr = nullptr;
    FUN_14000ac90(obj, self);
    return self;
}
}   // namespace f4m_14000a0b0

// @f4 0x14000a2c0
namespace f4m_14000a2c0 {
struct HandleReference
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct ObjectReference
{
    HandleReference* GetHandleReference()
    {
        const size_t handleReferenceOffset = 0x20;
        return reinterpret_cast<HandleReference*>(
            reinterpret_cast<char*>(this) + handleReferenceOffset);
    }
};

void FUN_14000a2c0(ObjectReference* const* reference)
{
    ObjectReference* object = *reference;
    if (object)
    {
        HandleReference* handle = object->GetHandleReference();
        const long countMask = 0x3ff;
        long state = _InterlockedExchangeAdd(&handle->referenceState, -1) - 1;
        if ((state & countMask) == 0)
            return handle->DeleteThis();
    }
}
}   // namespace f4m_14000a2c0

// @f4 0x14000a2f0
namespace f4m_14000a2f0 {
extern "C" void FUN_140001060(void* self);

// src: PC_PDB_2019 0x14000a2f0
void FUN_14000a2f0(void* self)
{
    FUN_140001060(self);
}
}   // namespace f4m_14000a2f0

// @f4 0x14000a300
namespace f4m_14000a300 {
struct RefObj_a300 {
    virtual void vfunc0();
    virtual void vfunc1();
    volatile long refCount;
};

struct Holder_a300 {
    void* pad;
    RefObj_a300* obj;
};

void FUN_14000a300(Holder_a300* self)
{
    RefObj_a300* ref = self->obj;
    if (!ref)
        return;
    long n = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
    if ((n & 0x3ff) != 0)
        return;
    ref->vfunc1();
}
}   // namespace f4m_14000a300

// @f4 0x14000a330
namespace f4m_14000a330 {
// The destructor of FindTriangleForLocationFilter: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual ~FindTriangleForLocationFilter();
};

FindTriangleForLocationFilter::~FindTriangleForLocationFilter()
{
}
}   // namespace f4m_14000a330

// @f4 0x14000a340
namespace f4m_14000a340 {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const DAT_142c49158[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter_14000a340(FindTriangleForLocationFilter* object)
{
    object->vtable = DAT_142c49158;
}
}   // namespace f4m_14000a340

// @f4 0x14000a350
namespace f4m_14000a350 {
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* FUN_14000a350(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14000a350

// @f4 0x14000a360
namespace f4m_14000a360 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class BSHandleRefObjectPtr
{
public:
    BSHandleRefObjectPtr& operator=(BSHandleRefObject* object);

    BSHandleRefObject* object;
};

// src: reasoned name (smart-pointer assignment; the handle count lives in the low 10 bits of the reference count)
BSHandleRefObjectPtr& BSHandleRefObjectPtr::operator=(BSHandleRefObject* newObject)
{
    BSHandleRefObject* oldObject = object;
    if (oldObject != newObject) {
        if (newObject) {
            newObject->IncRefCount();
        }
        object = newObject;
        if (oldObject) {
            oldObject->DecRefCount();
        }
    }
    return *this;
}
}   // namespace f4m_14000a360

// @f4 0x14000a3b0
namespace f4m_14000a3b0 {
struct Ref3b0 {
    virtual void f0() {}
    virtual void f1() {}
    long refcount;
};

struct Big3b0 {
    char pad[0x20];
    Ref3b0 ref;
};

struct Holder3b0 {
    Big3b0* ptr;
};

Holder3b0* FUN_14000a3b0(Holder3b0* self, Big3b0* obj)
{
    Big3b0* old = self->ptr;
    if (old == obj)
        return self;
    if (obj)
        _InterlockedIncrement(&obj->ref.refcount);
    self->ptr = obj;
    if (!old)
        return self;
    Ref3b0* r = &old->ref;
    long n = _InterlockedDecrement(&r->refcount);
    if ((n & 0x3ff) == 0)
        r->f1();
    return self;
}
}   // namespace f4m_14000a3b0

// @f4 0x14000a490
namespace f4m_14000a490 {
// src: RTTI (NiMatrix3Array allocates 0x30-byte elements); three rows of
// four floats, the fourth lane padding each row to a 16-byte stride.
struct NiMatrix3
{
    float row0[4];
    float row1[4];
    float row2[4];

    NiPoint3 operator*(const NiPoint3& v) const;
};

// Matrix times column vector.
NiPoint3 NiMatrix3::operator*(const NiPoint3& v) const
{
    NiPoint3 out;
    out.x = row0[0] * v.x + row1[0] * v.y + row2[0] * v.z;
    out.y = row0[1] * v.x + row1[1] * v.y + row2[1] * v.z;
    out.z = row0[2] * v.x + row1[2] * v.y + row2[2] * v.z;
    return out;
}
}   // namespace f4m_14000a490

// @f4 0x14000a540
namespace f4m_14000a540 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    float x;
    float y;
    float z;
};

// A point padded and aligned for packed arithmetic.
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& akPoint) : NiPoint3(akPoint.x, akPoint.y, akPoint.z) {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const __m128& akQuad) { _mm_store_ps(&x, akQuad); }

    __m128 Quad() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& akOther) const { return NiPoint3A(_mm_add_ps(Quad(), akOther.Quad())); }
    NiPoint3A operator*(float afScale) const { return NiPoint3A(_mm_mul_ps(_mm_set1_ps(afScale), Quad())); }
};

class NiMatrix3 {
public:
    NiPoint3A operator*(const NiPoint3& akPoint) const
    {
        NiPoint3A kResult;
        kResult.x = akPoint.x * m_pEntry[0][0] + akPoint.y * m_pEntry[1][0] + akPoint.z * m_pEntry[2][0];
        kResult.y = akPoint.x * m_pEntry[0][1] + akPoint.y * m_pEntry[1][1] + akPoint.z * m_pEntry[2][1];
        kResult.z = akPoint.x * m_pEntry[0][2] + akPoint.y * m_pEntry[1][2] + akPoint.z * m_pEntry[2][2];
        return kResult;
    }

    __declspec(align(16)) float m_pEntry[3][4];
};

class NiTransform {
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 0x14000a540
NiPoint3A NiTransform::operator*(const NiPoint3& arPoint) const
{
    return NiPoint3A(m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}
}   // namespace f4m_14000a540

// @f4 0x14000a6a0
namespace f4m_14000a6a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000a6a0(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000a6a0

// @f4 0x14000a700
namespace f4m_14000a700 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140001060(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14000a700(void* object, uint32_t flags)
{
    FUN_140001060(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14000a700

// @f4 0x14000a760
namespace f4m_14000a760 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49158;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14000a760(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49158;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14000a760

// @f4 0x14000a7b0
namespace f4m_14000a7b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49158;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14000a7b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49158;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14000a7b0

// @f4 0x14000a800
namespace f4m_14000a800 {
typedef void (*ElementConstructor)(void* element);

void FUN_14000a800(void* storage, size_t elementSize, int32_t count,
                   ElementConstructor construct)
{
    char* current = static_cast<char*>(storage);
    while (--count >= 0)
    {
        construct(current);
        current += elementSize;
    }
}
}   // namespace f4m_14000a800

// @f4 0x14000a8a0
namespace f4m_14000a8a0 {
struct VolU32_14000a8a0 {
    volatile uint32_t v;
};

struct HandleEntry_14000a8a0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_14000a8a0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_14000a8a0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_14000a8a0 kRefObj;
};

struct BSPointerHandle_14000a8a0 {
    uint32_t uiHandle;
    BSPointerHandle_14000a8a0() : uiHandle(0) {}
    BSPointerHandle_14000a8a0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_14000a8a0 FUN_1438cd020;
extern uint32_t FUN_1438cd024;
extern uint8_t FUN_1438cd028[];
extern HandleEntry_14000a8a0 FUN_1438cd030[];
extern BSPointerHandle_14000a8a0 FUN_1438cce04;
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);
void __fastcall FUN_14000a360(void** dst, BSHandleRefObject_14000a8a0* obj);
}

__forceinline BSPointerHandle_14000a8a0 GetHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = FUN_1438cd030[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x14000a8a0
BSPointerHandle_14000a8a0 __fastcall CreateHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 outHandle;
    if (apObject) {
        outHandle = GetHandle_14000a8a0(apObject);
        if (outHandle == FUN_1438cce04) {
            FUN_141b109b0(FUN_1438cd028);

            outHandle = GetHandle_14000a8a0(apObject);
            if (outHandle == FUN_1438cce04) {
                if (FUN_1438cd020.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_14000a8a0& entry = FUN_1438cd030[FUN_1438cd020.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = FUN_1438cd020.v | age;
                    FUN_14000a360(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(FUN_1438cd020.v);
                    uint32_t nextFree = FUN_1438cd030[FUN_1438cd020.v].GetNextFree();
                    if (nextFree == FUN_1438cd020.v) {
                        FUN_1438cd020.v = 0xFFFFFFFFu;
                        FUN_1438cd024 = 0xFFFFFFFFu;
                    } else {
                        FUN_1438cd020.v = nextFree;
                    }
                }
            }

            FUN_141b10c00(FUN_1438cd028);
        }
    }
    return outHandle;
}
}   // namespace f4m_14000a8a0

// @f4 0x14000aac0
namespace f4m_14000aac0 {
extern "C" uint32_t DAT_1438cce04;

struct RefObjAac0 {
    char pad[0x28];
    uint32_t ref;
};

struct SelfAac0 {
    uint32_t field;
};

void FUN_14000a8a0(SelfAac0* self);

SelfAac0* FUN_14000aac0(SelfAac0* self, RefObjAac0* obj)
{
    if (!obj || (obj->ref & 0x3ff)) {
        FUN_14000a8a0(self);
        return self;
    }
    self->field = DAT_1438cce04;
    return self;
}
}   // namespace f4m_14000aac0

// @f4 0x14000ab60
namespace f4m_14000ab60 {
// src: PC_PDB_2019 0x14000ab60

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry DAT_1438cd030[];

// Owns the slot table DAT_1438cd030; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_14000ab60

// @f4 0x14000ac90
namespace f4m_14000ac90 {
struct RefBase_14000ac90 {
    virtual ~RefBase_14000ac90();
    virtual void DeleteThis();
    volatile long refCount;

    void IncRef() {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_14000ac90 {
    uint8_t pad[0x20];
    RefBase_14000ac90 ref;
};

struct HandleEntry_14000ac90 {
    uint32_t flags;
    uint32_t pad;
    RefBase_14000ac90* objRef;
};

extern HandleEntry_14000ac90 DAT_1438cd030[];

struct SmartPtr_14000ac90 {
    TargetObj_14000ac90* ptr;

    void Assign(TargetObj_14000ac90* p) {
        TargetObj_14000ac90* old = ptr;
        if (old != p) {
            if (p) {
                p->ref.IncRef();
            }
            ptr = p;
            if (old) {
                old->ref.DecRef();
            }
        }
    }

    void Clear() {
        TargetObj_14000ac90* old = ptr;
        ptr = NULL;
        if (old) {
            old->ref.DecRef();
        }
    }
};

// Resolves a handle into a ref-counted smart pointer and clears stale entries.
// src: reasoned name
bool __fastcall ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out) {
    uint32_t id = *handle;
    if (id != 0) {
        uint32_t index = id & 0x1FFFFF;
        uint32_t age = id & 0x3E00000;
        HandleEntry_14000ac90* entry = &DAT_1438cd030[index];
        RefBase_14000ac90* r = entry->objRef;
        TargetObj_14000ac90* target = r ? reinterpret_cast<TargetObj_14000ac90*>(reinterpret_cast<uintptr_t>(r) - 0x20) : NULL;
        out.Assign(target);
        uint32_t flags = entry->flags;
        if ((flags & 0x4000000) == 0 || (flags & 0x3E00000) != age || (static_cast<uint32_t>(out.ptr->ref.refCount) >> 11) != index) {
            out.Assign(NULL);
        }
    } else {
        if (out.ptr) {
            out.Clear();
        }
    }
    return out.ptr != NULL;
}
}   // namespace f4m_14000ac90

// @f4 0x14000aef0
namespace f4m_14000aef0 {
extern "C" char DAT_1438cd030[];

struct HandleEntry_aef0 {
    uint32_t flags;
    uint32_t pad;
    void* ptr;
};

bool FUN_14000aef0(uint32_t* handlePtr)
{
    uint32_t h = *handlePtr;
    uint32_t idx = h & 0x1fffff;
    HandleEntry_aef0* entry = (HandleEntry_aef0*)(DAT_1438cd030 + (uint64_t)idx * 16);
    uint32_t flags = entry->flags;
    if ((flags & (1u << 26)) == 0 || ((flags ^ h) & 0x3e00000) != 0)
        return false;
    uint32_t v = *(uint32_t*)((char*)entry->ptr + 8);
    return (v >> 11) == idx ? true : false;
}
}   // namespace f4m_14000aef0

// @f4 0x14000af40
namespace f4m_14000af40 {
bool FUN_14000af40(uint32_t* handlePtr, uint32_t idx)
{
    uint32_t v = *handlePtr;
    if ((v & (1u << 26)) == 0 || (v & 0x3e00000) != idx)
        return false;
    return true;
}
}   // namespace f4m_14000af40

// @f4 0x14000af90
namespace f4m_14000af90 {
class BSReadWriteLock
{
public:
    void LockForWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy;

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock>
{
    static void Lock(BSReadWriteLock& aLock);
};

// src: PC_PDB_2019 0x14000af90
void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock& aLock)
{
    aLock.LockForWrite();
}
}   // namespace f4m_14000af90

// @f4 0x14000afb0
namespace f4m_14000afb0 {
// A 32-bit flags word.
struct Flags14000afb0 {
    uint32_t flags;

    uint32_t FUN_14000afb0() const;
};

// Returns bits 21-25 of the flags word, left in place.
uint32_t Flags14000afb0::FUN_14000afb0() const
{
    return flags & 0x3E00000;
}
}   // namespace f4m_14000afb0

// @f4 0x14000afc0
namespace f4m_14000afc0 {
// Returns bits 21-25 of a 32-bit flags word, left in place.
uint32_t FUN_14000afc0(const uint32_t* flags)
{
    return *flags & 0x3E00000;
}
}   // namespace f4m_14000afc0

// @f4 0x14000afd0
namespace f4m_14000afd0 {
// Returns the pointer stored at offset 0x100 of an object.
void* FUN_14000afd0(void* const* object)
{
    return object[0x100 / sizeof(void*)];
}
}   // namespace f4m_14000afd0

// @f4 0x14000afe0
namespace f4m_14000afe0 {
struct Self14000afe0 {
    void* f000;
    unsigned int value;
};

// src: reasoned - shift of the dword at 0x8
unsigned int FUN_14000afe0(Self14000afe0* self)
{
    return self->value >> 0xb;
}
}   // namespace f4m_14000afe0

// @f4 0x14000aff0
namespace f4m_14000aff0 {
// Returns the low 21 bits of a 32-bit flags word.
uint32_t FUN_14000aff0(const uint32_t* flags)
{
    return *flags & 0x1FFFFF;
}
}   // namespace f4m_14000aff0
