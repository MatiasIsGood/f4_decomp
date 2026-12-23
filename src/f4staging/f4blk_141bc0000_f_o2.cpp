// src/f4staging/f4blk_141bc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bcf130
namespace f4m_141bcf130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bda520(void*, int);

void* FUN_141bcf130(void* apArg1, int apArg2)
{
    FUN_141bda520(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bcf130

// @f4 0x141bcf1d0
namespace f4m_141bcf1d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a430;

class NiSkinInstance {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinInstance::GetRTTI() const
{
    return &DAT_145c0a430;
}
}   // namespace f4m_141bcf1d0

// @f4 0x141bcf1e0
namespace f4m_141bcf1e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_141bcf1e0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141bcf1e0

// @f4 0x141bcf1f0
namespace f4m_141bcf1f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141bcf1f0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141bcf1f0

// @f4 0x141bcf200
namespace f4m_141bcf200 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_141bcf200(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141bcf200

// @f4 0x141bcf210
namespace f4m_141bcf210 {
// FUN_141bcf210: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bcf210 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bcf210 {
    uint64_t unk00;  // 00

    void FUN_141bcf210(Inner_141bcf210* a_object);
};

void Object_141bcf210::FUN_141bcf210(Inner_141bcf210* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141bcf210

// @f4 0x141bcf230
namespace f4m_141bcf230 {
// FUN_141bcf230: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bcf230 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bcf230 {
    uint64_t unk00;  // 00

    void FUN_141bcf230(Inner_141bcf230* a_object);
};

void Object_141bcf230::FUN_141bcf230(Inner_141bcf230* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141bcf230

// @f4 0x141bcf250
namespace f4m_141bcf250 {
// Reference: FNV nibound.inl, NiBound::Update; adapted to target in-place operation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(__m128 packed){x=packed.m128_f32[0];y=packed.m128_f32[1];z=packed.m128_f32[2];return *this;}Vector& operator+=(const Vector& b){x=b.x+x;y=b.y+y;z=b.z+z;return *this;}};
struct __declspec(align(16)) PackedVector:Vector {PackedVector(float a,float b,float c):Vector(a,b,c){}__m128 operator*(float f)const{return _mm_mul_ps(_mm_load_ps(&x),_mm_set1_ps(f));}};
struct Matrix {Vector a;float pa;Vector b;float pb;Vector c;float pc;PackedVector operator*(const Vector& v)const{return PackedVector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Transform {Matrix rotation;Vector translation;float scale;};
struct Bound {Vector center;float radius;void FUN_141bcf250(const Transform& t);};
void Bound::FUN_141bcf250(const Transform& t){center=(t.rotation*center)*t.scale;center+=t.translation;_mm_store_ss(&radius,_mm_mul_ss(_mm_load_ss(&t.scale),_mm_load_ss(&radius)));}
}   // namespace f4m_141bcf250

// @f4 0x141bcf340
namespace f4m_141bcf340 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e19308[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141b97f10(void* mem);
void FUN_141baaee0(void* self, void* prop, void* arg);
}

struct _141bcf340_Tls {
    uint32_t prev;
    _141bcf340_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_141bcf340_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _141bcf340_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_141bcf340(void* self, void* arg) {
    _141bcf340_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _141bcf340_Obj* obj = (_141bcf340_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
    if (obj) {
        FUN_141b97f10(obj);
        obj->vtbl = DAT_142e19308;
    } else {
        obj = 0;
    }
    FUN_141baaee0(self, obj, arg);
    return obj;
}
}   // namespace f4m_141bcf340

// @f4 0x141bcf410
namespace f4m_141bcf410 {
void FUN_141baaee0();

void FUN_141bcf410(void)
{
    FUN_141baaee0();
    return;
}
}   // namespace f4m_141bcf410

// @f4 0x141bcf420
namespace f4m_141bcf420 {
void FUN_141baaef0();

void FUN_141bcf420(void)
{
    FUN_141baaef0();
    return;
}
}   // namespace f4m_141bcf420

// @f4 0x141bcf430
namespace f4m_141bcf430 {
void FUN_141baaf00();

void FUN_141bcf430(void)
{
    FUN_141baaf00();
    return;
}
}   // namespace f4m_141bcf430

// @f4 0x141bcf440
namespace f4m_141bcf440 {
void FUN_141baaf10();

void FUN_141bcf440(void)
{
    FUN_141baaf10();
    return;
}
}   // namespace f4m_141bcf440

// @f4 0x141bcf450
namespace f4m_141bcf450 {
void FUN_141baaf20();

void FUN_141bcf450(void)
{
    FUN_141baaf20();
    return;
}
}   // namespace f4m_141bcf450

// @f4 0x141bcf460
namespace f4m_141bcf460 {
void FUN_141baaf30();

void FUN_141bcf460(void)
{
    FUN_141baaf30();
    return;
}
}   // namespace f4m_141bcf460

// @f4 0x141bcf470
namespace f4m_141bcf470 {
struct MemoryManager;

struct ShadeProperty
{
    const void* dispatch;
    uint32_t refCount;
    const void* name;
    void* controllers;
    void* extraData;
};

extern const char DAT_142e19308;
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b97f10(ShadeProperty* property);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

ShadeProperty* FUN_141bcf470()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ShadeProperty* property = static_cast<ShadeProperty*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ShadeProperty), 0, false));
    if (property)
    {
        FUN_141b97f10(property);
        property->dispatch = &DAT_142e19308;
        context.Leave();
        return property;
    }
    context.Leave();
    return property;
}
}   // namespace f4m_141bcf470

// @f4 0x141bcf520
namespace f4m_141bcf520 {
class NiShadeProperty;

bool FUN_141bcf520(const NiShadeProperty*)
{
    return true;
}
}   // namespace f4m_141bcf520

// @f4 0x141bcf530
namespace f4m_141bcf530 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" void FUN_141b97f10(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145c0a450;
extern "C" void* DAT_142e19308;

struct RefCounted_141bcf530 {
    void** vtbl;
    volatile long refCount;
};

extern "C" void FUN_141bcf530()
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    RefCounted_141bcf530* obj = static_cast<RefCounted_141bcf530*>(FUN_141b0efd0(&DAT_1438cc980, 0x28, false, false));
    if (obj != nullptr) {
        FUN_141b97f10(obj);
        obj->vtbl = reinterpret_cast<void**>(&DAT_142e19308);
    } else {
        obj = nullptr;
    }
    RefCounted_141bcf530* old = static_cast<RefCounted_141bcf530*>(DAT_145c0a450);
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        DAT_145c0a450 = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = old->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}
}   // namespace f4m_141bcf530

// @f4 0x141bcf5d0
namespace f4m_141bcf5d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145c0a450;

void FUN_141bcf5d0()
{
	RefCounted* pObject = DAT_145c0a450;
	if (pObject)
	{
		DAT_145c0a450 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141bcf5d0

// @f4 0x141bcf600
namespace f4m_141bcf600 {
void FUN_141bcf470();

void FUN_141bcf600(void)
{
    FUN_141bcf470();
    return;
}
}   // namespace f4m_141bcf600

// @f4 0x141bcf610
namespace f4m_141bcf610 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141bcf610(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141bcf610

// @f4 0x141bcf620
namespace f4m_141bcf620 {
struct DispatchObject141bcf620 { const void* dispatch; };
extern const char DAT_142e19308[];
void FUN_141b97f10(DispatchObject141bcf620* self);

DispatchObject141bcf620* FUN_141bcf620(DispatchObject141bcf620* self)
{
    FUN_141b97f10(self);
    self->dispatch = DAT_142e19308;
    return self;
}
}   // namespace f4m_141bcf620

// @f4 0x141bcf680
namespace f4m_141bcf680 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bcf680(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bcf680

// @f4 0x141bcf6c0
namespace f4m_141bcf6c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiShadeProperty;

void FUN_141b977b0(NiShadeProperty* object);  // NiShadeProperty's destructor

// src: RTTI (slot 0 of NiShadeProperty's vtable, .?AVNiShadeProperty@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiShadeProperty* object, unsigned int flags)
{
    FUN_141b977b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bcf6c0

// @f4 0x141bcf730
namespace f4m_141bcf730 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a440;

class NiShadeProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiShadeProperty::GetRTTI() const
{
    return &DAT_145c0a440;
}
}   // namespace f4m_141bcf730

// @f4 0x141bcf740
namespace f4m_141bcf740 {
// FUN_141bcf740: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bcf740 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bcf740 {
    uint64_t unk00;  // 00

    void FUN_141bcf740(Inner_141bcf740* a_object);
};

void Object_141bcf740::FUN_141bcf740(Inner_141bcf740* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141bcf740

// @f4 0x141bcf760
namespace f4m_141bcf760 {
class NiShadeProperty;

unsigned int FUN_141bcf760(const NiShadeProperty*)
{
    return 0x1u;
}
}   // namespace f4m_141bcf760

// @f4 0x141bcf860
namespace f4m_141bcf860 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

void FUN_141bda800();

void FUN_141bcf860(Object* apThis, Arg1* apArg1)
{
	FUN_141bda800();
	apArg1->u50 = (unsigned char)apThis->u50;
	unsigned char v0 = apThis->u51;
	apArg1->u51 = (unsigned char)v0;
}
}   // namespace f4m_141bcf860

// @f4 0x141bcf8a0
namespace f4m_141bcf8a0 {
void FUN_141bda810();

void FUN_141bcf8a0(void)
{
    FUN_141bda810();
    return;
}
}   // namespace f4m_141bcf8a0

// @f4 0x141bcf8b0
namespace f4m_141bcf8b0 {
void FUN_141bda820();

void FUN_141bcf8b0(void)
{
    FUN_141bda820();
    return;
}
}   // namespace f4m_141bcf8b0

// @f4 0x141bcf8c0
namespace f4m_141bcf8c0 {
void FUN_141bda830();

void FUN_141bcf8c0(void)
{
    FUN_141bda830();
    return;
}
}   // namespace f4m_141bcf8c0

// @f4 0x141bcf8d0
namespace f4m_141bcf8d0 {
void FUN_141bda840();

void FUN_141bcf8d0(void)
{
    FUN_141bda840();
    return;
}
}   // namespace f4m_141bcf8d0

// @f4 0x141bcf8e0
namespace f4m_141bcf8e0 {
unsigned char FUN_141bda850();

bool FUN_141bcf8e0()
{
    unsigned char result = FUN_141bda850();
    return result != 0;
}
}   // namespace f4m_141bcf8e0

// @f4 0x141bcf900
namespace f4m_141bcf900 {
struct MemoryManager;
struct AlphaAccumulatorDispatch;

struct NiAlphaAccumulator {
    const AlphaAccumulatorDispatch* dispatch;
    unsigned char accumulationState[0x48];
    bool observeNoSortHint;
    bool sortByClosestPoint;
    bool interfaceSorting;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const AlphaAccumulatorDispatch DAT_142e19488;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141bda940(NiAlphaAccumulator* accumulator);

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

inline NiAlphaAccumulator* CreateAccumulator(void* memory)
{
    NiAlphaAccumulator* accumulator = static_cast<NiAlphaAccumulator*>(memory);
    FUN_141bda940(accumulator);
    accumulator->dispatch = &DAT_142e19488;
    accumulator->observeNoSortHint = true;
    accumulator->sortByClosestPoint = false;
    accumulator->interfaceSorting = false;
    return accumulator;
}

NiAlphaAccumulator* FUN_141bcf900()
{
    AllocationContext allocation;
    allocation.Enter(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiAlphaAccumulator), 0, false);
    NiAlphaAccumulator* result = memory ? CreateAccumulator(memory) : 0;
    allocation.Leave();
    return result;
}
}   // namespace f4m_141bcf900

// @f4 0x141bcf9c0
namespace f4m_141bcf9c0 {
// Constructs the base accumulator.  src: reasoned name
extern "C" void* FUN_141bda940(void* aSelf);

// The NiAlphaAccumulator virtual table.  src: symbol map
extern "C" char DAT_142e19488[];

// The accumulator object.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0x48];
    unsigned char m_b50;        // 0x50
    unsigned char m_b51;        // 0x51
    unsigned char m_b52;        // 0x52
};

// Constructs the alpha accumulator.  src: reasoned name
Self* FUN_141bcf9c0(Self* self)
{
    FUN_141bda940(self);
    self->m_pVtbl = DAT_142e19488;
    self->m_b50 = 1;
    self->m_b51 = 0;
    self->m_b52 = 0;
    return self;
}
}   // namespace f4m_141bcf9c0

// @f4 0x141bcfa00
namespace f4m_141bcfa00 {
struct DispatchObject141bcfa00 { const void* dispatch; };
extern const char DAT_142e19488[];
void FUN_141bda990(DispatchObject141bcfa00* self);

void FUN_141bcfa00(DispatchObject141bcfa00* self)
{
    self->dispatch = DAT_142e19488;
    FUN_141bda990(self);
}
}   // namespace f4m_141bcfa00

// @f4 0x141bcfa20
namespace f4m_141bcfa20 {
class NiAlphaAccumulator;

void FUN_141bcfa20(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfa20

// @f4 0x141bcfa30
namespace f4m_141bcfa30 {
class NiAlphaAccumulator;

bool FUN_141bcfa30(const NiAlphaAccumulator*)
{
    return false;
}
}   // namespace f4m_141bcfa30

// @f4 0x141bcfa40
namespace f4m_141bcfa40 {
void FUN_141bcf900();

void FUN_141bcfa40(void)
{
    FUN_141bcf900();
    return;
}
}   // namespace f4m_141bcfa40

// @f4 0x141bcfa50
namespace f4m_141bcfa50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141bda990(void* object);

// src: RTTI (NiAlphaAccumulator, vtable slot 0 is its scalar deleting destructor)
class NiAlphaAccumulator
{
public:
	virtual ~NiAlphaAccumulator() { FUN_141bda990(this); }

	void* FUN_141bcfa50(unsigned int flags);
};

void* NiAlphaAccumulator::FUN_141bcfa50(unsigned int flags)
{
	this->NiAlphaAccumulator::~NiAlphaAccumulator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bcfa50

// @f4 0x141bcfab0
namespace f4m_141bcfab0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a460;

class NiAlphaAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaAccumulator::GetRTTI() const
{
    return &DAT_145c0a460;
}
}   // namespace f4m_141bcfab0

// @f4 0x141bcfac0
namespace f4m_141bcfac0 {
class NiAlphaAccumulator;

void FUN_141bcfac0(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfac0

// @f4 0x141bcfad0
namespace f4m_141bcfad0 {
class NiAlphaAccumulator;

void FUN_141bcfad0(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfad0

// @f4 0x141bcfae0
namespace f4m_141bcfae0 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bb5ae0 {
    void** vtable;
    char unknown008[0x168];
};

void FUN_141bb5ae0(ObjectBase141bb5ae0* base) throw();

// src: RTTI NiAmbientLight
extern void* DAT_142e19628[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase141bb5ae0 {
    NiAmbientLight()
    {
        FUN_141bb5ae0(this);
        vtable = DAT_142e19628;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// src: reasoned name
struct ObjectStream;
void FUN_141bb57d0(ObjectStream* stream, NiAmbientLight* object, void* arg) throw();

// Creates a NiAmbientLight with the thread context set to 0x3b and loads it from the stream.
NiAmbientLight* FUN_141bcfae0(ObjectStream* stream, void* arg)
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiAmbientLight), 0x10, true);
    NiAmbientLight* object = memory ? new (memory) NiAmbientLight() : nullptr;
    FUN_141bb57d0(stream, object, arg);
    return object;
}
}   // namespace f4m_141bcfae0

// @f4 0x141bcfbc0
namespace f4m_141bcfbc0 {
void FUN_141bb58b0();

void FUN_141bcfbc0(void)
{
    FUN_141bb58b0();
    return;
}
}   // namespace f4m_141bcfbc0

// @f4 0x141bcfbd0
namespace f4m_141bcfbd0 {
void FUN_141bb5930();

void FUN_141bcfbd0(void)
{
    FUN_141bb5930();
    return;
}
}   // namespace f4m_141bcfbd0

// @f4 0x141bcfbe0
namespace f4m_141bcfbe0 {
void FUN_141bb5940();

void FUN_141bcfbe0(void)
{
    FUN_141bb5940();
    return;
}
}   // namespace f4m_141bcfbe0

// @f4 0x141bcfbf0
namespace f4m_141bcfbf0 {
void FUN_141bb5950();

void FUN_141bcfbf0(void)
{
    FUN_141bb5950();
    return;
}
}   // namespace f4m_141bcfbf0

// @f4 0x141bcfc00
namespace f4m_141bcfc00 {
void FUN_141bb59d0();

void FUN_141bcfc00(void)
{
    FUN_141bb59d0();
    return;
}
}   // namespace f4m_141bcfc00

// @f4 0x141bcfc10
namespace f4m_141bcfc10 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase141bb5ae0 {
    void** vtable;
    char unknown008[0x168];
};

void FUN_141bb5ae0(ObjectBase141bb5ae0* base) throw();

// src: RTTI NiAmbientLight
extern void* DAT_142e19628[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase141bb5ae0 {
    NiAmbientLight()
    {
        FUN_141bb5ae0(this);
        vtable = DAT_142e19628;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a NiAmbientLight (16-byte aligned) with the thread context set to 0x3b.
NiAmbientLight* FUN_141bcfc10()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiAmbientLight), 0x10, true);
    if (memory)
        return new (memory) NiAmbientLight();
    return nullptr;
}
}   // namespace f4m_141bcfc10

// @f4 0x141bcfcc0
namespace f4m_141bcfcc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e19628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141bcfcc0();
};
// Base class constructor.
void FUN_141bb5ae0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141bcfcc0()
{
    FUN_141bb5ae0(this);
    vftable = DAT_142e19628;
    return this;
}
}   // namespace f4m_141bcfcc0

// @f4 0x141bcfd10
namespace f4m_141bcfd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb5c10(void*, int);

void* FUN_141bcfd10(void* apArg1, int apArg2)
{
    FUN_141bb5c10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bcfd10

// @f4 0x141bcfd70
namespace f4m_141bcfd70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a478;

class NiAmbientLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAmbientLight::GetRTTI() const
{
    return &DAT_145c0a478;
}
}   // namespace f4m_141bcfd70

// @f4 0x141bcfea0
namespace f4m_141bcfea0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

void FUN_141b963c0();
unsigned __int64 FUN_141b3d6c0(unsigned __int64);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141bcfea0(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	unsigned int v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 r1 = FUN_141b3d6c0(v0);
	apArg1->u18 = r1;
	memcpy_s((void*)r1, apThis->u20, (const void*)apThis->u18, apThis->u20);
	unsigned int v1 = apThis->u20;
	apArg1->u20 = v1;
	return;
	}
	apArg1->u18 = 0;
	apArg1->u20 = 0;
}
}   // namespace f4m_141bcfea0

// @f4 0x141bcff10
namespace f4m_141bcff10 {
struct NiStream;
struct Entry;
struct NiBinaryExtraData;

struct NiStream
{
    uint8_t unknown000[0x398];
    Entry* unknown398;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int64_t unknown028(void*, int);

    int64_t unknown008;
};

struct NiBinaryExtraData
{
    void LoadBinary(NiStream*);

    uint8_t unknown000[0x18];
    void* unknown018;
    uint32_t m_uiSize;
};

void* FUN_141b3d6c0(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void FUN_141b96400(NiBinaryExtraData*, NiStream*);  // NiExtraData::LoadBinary (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiBinaryExtraData::LoadBinary(NiStream* stream)
{
    Entry* entry;
    int64_t value;
    void* object;

    FUN_141b96400(this, stream);
    entry = stream->unknown398;
    value = entry->unknown028(&this->m_uiSize, 4);
    entry->unknown008 = entry->unknown008 + value;
    if (this->m_uiSize != 0)
    {
        object = FUN_141b3d6c0((uint64_t)this->m_uiSize);
        this->unknown018 = object;
        entry = stream->unknown398;
        value = entry->unknown028(object, this->m_uiSize);
        entry->unknown008 = entry->unknown008 + value;
    }
}
}   // namespace f4m_141bcff10

// @f4 0x141bcffa0
namespace f4m_141bcffa0 {
void FUN_141b96440();

void FUN_141bcffa0(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141bcffa0

// @f4 0x141bcffb0
namespace f4m_141bcffb0 {
void FUN_141b96450();

void FUN_141bcffb0(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141bcffb0

// @f4 0x141bcffc0
namespace f4m_141bcffc0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBinaryExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct BinaryExtraDataStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    char* binaryData;   // 18
    uint32_t size;      // 20
};

void FUN_141b964a0(BinaryExtraDataStreamView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBinaryExtraData) and RTTI. Saves the base
// part, the size, and then the bytes themselves when there are any.
void SaveBinary(BinaryExtraDataStreamView* data, PairStream& stream)
{
    FUN_141b964a0(data, stream);
    PairSaveBinary(stream, data->size);
    if (data->size) {
        PairBinaryStream* output = stream.output;
        output->bytesDone += output->Write(data->binaryData, data->size);
    }
}
}   // namespace f4m_141bcffc0
