// src/f4staging/f4blk_1428d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x1428dc000
namespace f4m_1428dc000 {
extern const char DAT_14309ea38[];

// The name of texture slot index (0 "Splatter", 1 "Flare").
const char* FUN_1428dc000(uint32_t index)
{
    switch (index) {
    case 0:
        return "Splatter";
    case 1:
        return "Flare";
    }
    return DAT_14309ea38;
}
}   // namespace f4m_1428dc000

// @f4 0x1428dc030
namespace f4m_1428dc030 {
extern const char DAT_14309be70[];

// The name of constant index (0 "WorldViewProj", 1 "LightLoc", 2 "Ctrl").
const char* FUN_1428dc030(uint32_t index)
{
    switch (index) {
    case 0:
        return "WorldViewProj";
    case 1:
        return "LightLoc";
    case 2:
        return "Ctrl";
    }
    return DAT_14309be70;
}
}   // namespace f4m_1428dc030

// @f4 0x1428dc070
namespace f4m_1428dc070 {
// 4 for 0, 1 for 1 or 2, 0 otherwise.
uint32_t FUN_1428dc070(uint32_t value)
{
    switch (value) {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    }
    return 0;
}
}   // namespace f4m_1428dc070

// @f4 0x1428dc0a0
namespace f4m_1428dc0a0 {
// FUN_1428dc0a0: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* FUN_1428dc0a0(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "Alpha";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}
}   // namespace f4m_1428dc0a0

// @f4 0x1428dc0c0
namespace f4m_1428dc0c0 {
// FUN_1428dc0c0: returns 1 when a_value is zero, otherwise 0.

int FUN_1428dc0c0(int a_value)
{
    return a_value == 0;
}
}   // namespace f4m_1428dc0c0

// @f4 0x1428dc0d0
namespace f4m_1428dc0d0 {
extern const char DAT_14309ead0[];

// The name of texture index (0 "BloodColor", 1 "BloodAlpha", 2 "FlareColor", 3 "FlareHDR").
const char* FUN_1428dc0d0(uint32_t index)
{
    switch (index) {
    case 0:
        return "BloodColor";
    case 1:
        return "BloodAlpha";
    case 2:
        return "FlareColor";
    case 3:
        return "FlareHDR";
    }
    return DAT_14309ead0;
}
}   // namespace f4m_1428dc0d0

// @f4 0x1428dc110
namespace f4m_1428dc110 {
extern char DAT_142c4bb83[];
struct Names_1428dc110 {
    const char* name;
    const char* detail;
    void* a;
    void* b;
};

// The names of decal pass index (0 SPLATTER, 1 FLARE; empty otherwise).
Names_1428dc110* FUN_1428dc110(uint32_t index, Names_1428dc110* names)
{
    const char* name;
    switch (index) {
    case 0:
        name = "SPLATTER";
        break;
    case 1:
        name = "FLARE";
        break;
    default:
        names->name = DAT_142c4bb83;
        names->detail = DAT_142c4bb83;
        names->a = 0;
        names->b = 0;
        return names;
    }
    names->name = name;
    names->detail = DAT_142c4bb83;
    names->a = 0;
    names->b = 0;
    return names;
}
}   // namespace f4m_1428dc110

// @f4 0x1428dc170
namespace f4m_1428dc170 {
// Returns the value it was given unchanged.
int FUN_1428dc170(int value)
{
    return value;
}
}   // namespace f4m_1428dc170

// @f4 0x1428dc180
namespace f4m_1428dc180 {
// Returns the handle it was given unchanged.
int FUN_1428dc180(int handle)
{
    return handle;
}
}   // namespace f4m_1428dc180

// @f4 0x1428dc190
namespace f4m_1428dc190 {
int FUN_1428dc190(void* self) { return 1; }
}   // namespace f4m_1428dc190

// @f4 0x1428dc1a0
namespace f4m_1428dc1a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c6b140[];
extern unsigned char DAT_14309eb30[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b114f0(void*);

void* FUN_1428dc1a0(Object* apArg1)
{
    StackObj20 tmp;
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_14309eb30;
    FUN_141b114f0(&apArg1->m10);
    Object2* sub = (Object2*)&apArg1->m10;
    FUN_141b10d00(&sub->m10);
    tmp.m0 = DAT_142c6b140;
    tmp.m8 = sub;
    FUN_141b10d50(&sub->m10, &tmp, 0x90 + 0x70, 0x90);
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_1428dc1a0

// @f4 0x1428dc2c0
namespace f4m_1428dc2c0 {
// FUN_1428dc2c0: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object_1428dc2c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool FUN_1428dc2c0();
};

bool Object_1428dc2c0::FUN_1428dc2c0()
{
    return value == 0;
}
}   // namespace f4m_1428dc2c0

// @f4 0x1428dc2d0
namespace f4m_1428dc2d0 {
// src: reasoned (the callable inside a VS2012 std::function: call in slot 2, delete in slot 4)
class FuncImpl_1428dc2d0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Call(void* argument);      // slot 2
    virtual void Unk03();
    virtual void DeleteThis(bool deallocate); // slot 4
};

// src: reasoned (VS2012 std::function layout: small-object space, then the callable at 0x18)
struct Function_1428dc2d0
{
    uint8_t             space[0x18];
    FuncImpl_1428dc2d0* impl; // 0x18
};

// src: reasoned
struct Task_1428dc2d0
{
    int32_t FUN_1428dc2d0(Function_1428dc2d0* function);

    uint8_t unk00[0x10];
    uint8_t argument[0x10]; // 0x10
    int32_t result;         // 0x20
};

// Runs the function on the argument and returns the result; the function (passed by value) is destroyed.
int32_t Task_1428dc2d0::FUN_1428dc2d0(Function_1428dc2d0* function)
{
    if (!function->impl)
        std::_Xbad_function_call();
    function->impl->Call(argument);
    int32_t value = result;
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl_1428dc2d0*>(function));
        function->impl = NULL;
    }
    if (function->impl)
    {
        function->impl->DeleteThis(function->impl != reinterpret_cast<FuncImpl_1428dc2d0*>(function));
        function->impl = NULL;
    }
    return value;
}
}   // namespace f4m_1428dc2d0

// @f4 0x1428dc350
namespace f4m_1428dc350 {
class DispatchInterface1428dc350_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1428dc350_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};
class DispatchInterface1428dc350_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(bool) = 0;
};

void FUN_1428dc350(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
    if (!(value121 != 0)) {
        std::_Xbad_function_call();
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value121);
        reinterpret_cast<DispatchInterface1428dc350_23*>(value121)->Invoke((arg1 + 16));
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value381 == 0)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1428dc350_38*>(value381)->Invoke(value381 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        if (!(value671 == 0)) {
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface1428dc350_55*>(value671)->Invoke(value671 != arg2);
            *reinterpret_cast<uint64_t*>(arg2 + 0x18) = 0;
        }
        return;
    }
}
}   // namespace f4m_1428dc350

// @f4 0x1428dc3c0
namespace f4m_1428dc3c0 {
class DispatchInterface1428dc3c0_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t FUN_1428dc5e0(uint64_t, uint64_t);
class DispatchInterface1428dc3c0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1428dc3c0(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value191 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0;
        }
        const uint64_t callResult391 = FUN_1428dc5e0(value61, arg1);
        const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value));
        if (!(atomicValue441 != 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61);
            return reinterpret_cast<DispatchInterface1428dc3c0_3d*>(value61)->Invoke();
        } else {
            return callResult391;
        }
    } else {
        const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg1);
        return reinterpret_cast<DispatchInterface1428dc3c0_4e*>(arg1)->Invoke(1);
    }
}
}   // namespace f4m_1428dc3c0

// @f4 0x1428dc420
namespace f4m_1428dc420 {
// NVFlex::DebrisInstanceDataOwner's constructor: the base part, its vtable and an empty BSTArray.
// src: RTTI (??_7DebrisInstanceDataOwner@NVFlex@@6B@)
// The base constructor (0x141bb0bc0) and the array constructors are not bound yet, so they are called by
// placeholder and the vtable is stored explicitly in the order the game's constructor does it.

void FUN_141bb0bc0(void* base);                         // the base class constructor
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase's constructor

extern const uint8_t DAT_14309eb48[];   // NVFlex::DebrisInstanceDataOwner's vtable

struct Array1428dc420
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline void Construct1428dc420(Array1428dc420* array)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
}

namespace NVFlex
{
    struct DebrisInstanceDataOwner
    {
        DebrisInstanceDataOwner();

        const void* vtbl;
        uint8_t unk008[0x160 - 0x08];
        Array1428dc420 instances;
    };

    DebrisInstanceDataOwner::DebrisInstanceDataOwner()
    {
        FUN_141bb0bc0(this);
        vtbl = DAT_14309eb48;
        Construct1428dc420(&instances);
    }
}
}   // namespace f4m_1428dc420

// @f4 0x1428dc470
namespace f4m_1428dc470 {
struct Member160
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x158];
	Member160 k160;
};
extern void* DAT_14309eb48[];
void FUN_1428dc820(void* apThis);
void FUN_141bb0ca0(Object* apThis);

void FUN_1428dc470(Object* apThis)
{
	apThis->pVtable = DAT_14309eb48;
	FUN_1428dc820(&apThis->k160);
	FUN_141bb0ca0(apThis);
}
}   // namespace f4m_1428dc470

// @f4 0x1428dc4b0
namespace f4m_1428dc4b0 {
// src: PC_PDB_2019 0x1428dc4b0

template <class T> class NiPointer {
public:
    T* object;

    NiPointer() : object(0) {}
    NiPointer(const NiPointer& other) : object(other.object) {
        if (object)
            object->IncRefCount();
    }
    NiPointer& operator=(T* other) {
        T* old = object;
        if (old != other) {
            if (other)
                other->IncRefCount();
            object = other;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return object; }
    T* operator->() const { return object; }
};

struct Transform {
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct Bound {
    float center[3];
    float radius;
};

struct BSGeometry : NiRefObject { // src: RTTI
    const char* name;
    void* controller;
    void* extraData;
    void* parent;
    Transform local;
    Transform world;
    Bound worldBound;
    Transform previousWorld;
    void* collision;
    uint64_t flags;
    uint64_t userData;
    float fade;
    uint32_t updateState;
    Bound modelBound;
    void* properties[2];
    void* skin;
    void* renderData;
    uint64_t vertexDescriptor;
    uint16_t geometryType;
};

struct AlignedHeapStorage {
    void* data;
    uint32_t capacity;
};

struct InstanceBuffer : AlignedHeapStorage, BSTArrayBase {};

namespace NVFlex {
struct DebrisInstanceDataOwner;

class DebrisInstanceData : public NiRefObject { // src: RTTI
public:
    InstanceBuffer instances;
    NiPointer<DebrisInstanceDataOwner> owner;
};

struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
    DebrisInstanceData* Back() const {
        return static_cast<DebrisInstanceData**>(data)[size - 1];
    }
    void PopBack() {
        DebrisInstanceData* entry = Back();
        if (entry)
            entry->DecRefCount();
        --size;
    }
};

struct DebrisInstanceDataOwner : BSGeometry { // src: RTTI
    DebrisArray available;
protected:
    NiPointer<DebrisInstanceData> CreateInstanceData();
public:
};
}

static_assert(sizeof(BSGeometry) == 0x160, "geometry size");
static_assert(sizeof(NVFlex::DebrisInstanceData) == 0x30, "debris instance size");

struct MemoryManager;
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager*, int*);
extern "C" void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern "C" NVFlex::DebrisInstanceData* FUN_1428dc1a0(void*);

NiPointer<NVFlex::DebrisInstanceData> NVFlex::DebrisInstanceDataOwner::CreateInstanceData()
{
    NiPointer<DebrisInstanceData> instance;
    if (available.size) {
        instance = available.Back();
        available.PopBack();
    } else {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(DebrisInstanceData), 0, false);
        instance = storage ? FUN_1428dc1a0(storage) : 0;
    }

    if (instance)
        instance->owner = this;
    return instance;
}
}   // namespace f4m_1428dc4b0

// @f4 0x1428dc5e0
namespace f4m_1428dc5e0 {
extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(void*, void*, int, int);

struct DebrisData
{
    uint8_t pad0[0x8];
    int refCount;
    uint8_t padc[0x1c];
    void* field28;
};

struct RefCounted
{
    virtual void vf0();
    virtual void vf1(DebrisData*);
    int refCount;
};

struct DebrisInstanceDataOwner
{
    uint8_t pad0[0x160];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t allocator;
};

struct AllocatorFunctor
{
    void* vtbl;
    DebrisInstanceDataOwner* owner;
};

void FUN_1428dc5e0(DebrisInstanceDataOwner* owner, DebrisData* data)
{
    if (data != 0)
    {
        RefCounted* old = (RefCounted*)data->field28;
        if (old != 0)
        {
            data->field28 = 0;
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
            {
                old->vf1(data);
            }
        }

        uint8_t* pool = (uint8_t*)owner + 0x160;
        AllocatorFunctor functor;
        functor.vtbl = DAT_142c4a948;
        functor.owner = (DebrisInstanceDataOwner*)pool;
        uint32_t index = FUN_141b10d80((void*)(pool + 0x10), &functor, *(uint32_t*)(pool + 8), 8);
        if (index != 0xffffffff)
        {
            void** slot = (void**)((uint8_t*)owner->data + (uint64_t)index * 8);
            if (slot != 0)
            {
                *slot = data;
                _InterlockedIncrement((long*)&data->refCount);
            }
        }
    }
}
}   // namespace f4m_1428dc5e0

// @f4 0x1428dc670
namespace f4m_1428dc670 {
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
unsigned int FUN_1428dc670(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1428dc670

// @f4 0x1428dc710
namespace f4m_1428dc710 {
struct AlignedArray;
struct ArrayStorage;

struct AlignedAllocator
{
    void* allocation;
    size_t capacity;
};

struct AllocatorBinding
{
    const void* dispatch;
    AlignedAllocator* allocator;
};

extern const char DAT_142c6b140;
void FUN_141b114f0(AlignedAllocator* allocator);
void FUN_141b10d00(ArrayStorage* storage);
void FUN_141b10d50(ArrayStorage* storage, AllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct AlignedArray
{
    AlignedAllocator allocator;

    ArrayStorage* Storage()
    {
        return reinterpret_cast<ArrayStorage*>(this + 1);
    }

    AlignedArray(uint32_t capacity)
    {
        FUN_141b114f0(&allocator);
        FUN_141b10d00(Storage());
        AllocatorBinding binding = { &DAT_142c6b140, &allocator };
        FUN_141b10d50(Storage(), &binding, capacity, 0x90);
    }

    AlignedArray* FUN_1428dc710(uint32_t capacity);
};

AlignedArray* AlignedArray::FUN_1428dc710(uint32_t capacity)
{
    this->AlignedArray::AlignedArray(capacity);
    return this;
}
}   // namespace f4m_1428dc710

// @f4 0x1428dc770
namespace f4m_1428dc770 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1428dc770(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1428dc770

// @f4 0x1428dc7e0
namespace f4m_1428dc7e0 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_1428dc7e0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_1428dc7e0

// @f4 0x1428dc820
namespace f4m_1428dc820 {
struct RefBase_1428dc820 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1428dc820 { RefBase_1428dc820* obj; };

struct ScrapArr_1428dc820 {
    Elem_1428dc820* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1428dc820();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1428dc820::FUN_1428dc820() {
    Elem_1428dc820* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1428dc820

// @f4 0x1428dc8b0
namespace f4m_1428dc8b0 {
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
RefCell42a* FUN_1428dc8b0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1428dc8b0

// @f4 0x1428dc910
namespace f4m_1428dc910 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_1428dc910(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428dc910

// @f4 0x1428dc930
namespace f4m_1428dc930 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_1428dc930(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_1428dc930

// @f4 0x1428dc950
namespace f4m_1428dc950 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1428dc950(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1428dc950

// @f4 0x1428dc9c0
namespace f4m_1428dc9c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428dc240(void*, int);

void* FUN_1428dc9c0(void* apArg1, int apArg2)
{
    FUN_1428dc240(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428dc9c0

// @f4 0x1428dca20
namespace f4m_1428dca20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x158];
    unsigned char m160; // +0x160
};

extern int DAT_1438cce00;
extern unsigned char DAT_14309eb48[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141bb0ca0(void*);
void* FUN_1428dc820(void*, int);

void* FUN_1428dca20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14309eb48;
    FUN_1428dc820(&apArg1->m160, apArg2);
    FUN_141bb0ca0(apArg1);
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
}   // namespace f4m_1428dca20

// @f4 0x1428dcab0
namespace f4m_1428dcab0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1428dcab0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1428dcab0

// @f4 0x1428dcaf0
namespace f4m_1428dcaf0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_1428dcaf0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_1428dcaf0

// @f4 0x1428dcb20
namespace f4m_1428dcb20 {
struct RefBase_1428dcb20 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1428dcb20 {
    RefBase_1428dcb20* obj;
};
struct Elem16_1428dcb20 {
    RefBase_1428dcb20* obj;
    uint64_t unk08;
};

struct ScrapArr_1428dcb20 {
    Elem8_1428dcb20* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1428dcb20(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1428dcb20::FUN_1428dcb20(bool freeMem) {
    Elem8_1428dcb20* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1428dcb20

// @f4 0x1428dcbb0
namespace f4m_1428dcbb0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1428dcbb0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1428dcbb0

// @f4 0x1428dcc10
namespace f4m_1428dcc10 {
extern char DAT_146733698;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1428dcc10() const;
};

const void* BGSProcedureRangeExecState::FUN_1428dcc10() const
{
    return &DAT_146733698;
}
}   // namespace f4m_1428dcc10

// @f4 0x1428dcc20
namespace f4m_1428dcc20 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x90 bytes through a temporary allocator functor.
void FUN_1428dcc20(AlignedHeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x90);
}
}   // namespace f4m_1428dcc20

// @f4 0x1428dcc80
namespace f4m_1428dcc80 {
class Ref_1428dcc80 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack_1428dcc80 {
    Ref_1428dcc80** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void FUN_1428dcc80(Stack_1428dcc80* stack)
{
    Ref_1428dcc80* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace f4m_1428dcc80

// @f4 0x1428dccb0
namespace f4m_1428dccb0 {
extern "C" {
    extern long DAT_145c08e70;
    extern char DAT_1438ca420;
}

class BSIStream;

class NiRefObject {
public:
    virtual ~NiRefObject();
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    volatile unsigned int m_uiRefCount;
};

class BSReloadShaderI {
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSShaderManager {
public:
    static void RegisterShaderLoader(char const* apFXPFilename, BSReloadShaderI* apLoader);
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t padAlloc;
    void* pEntries;
    BSTScatterTableBase() throw() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_1438ca420), pEntries(0) {}
};

namespace BSGraphics {
    class ComputeShader;
}

namespace BSShaderTechniqueIDMap {
    template <class T>
    struct MapType {
        void* pad00;
        BSTScatterTableBase table;
    };
}

class BSComputeShader : public NiRefObject, public BSReloadShaderI {
public:
    virtual ~BSComputeShader();
    virtual void Run(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    virtual void ReloadShaders(BSIStream* apStream);

    BSComputeShader(char const* apFXPFilename) throw();

    const char* pFXPFilename;
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;
};

// src: PC_PDB_2019 0x1428dccb0
BSComputeShader::BSComputeShader(char const* apFXPFilename) throw()
    : pFXPFilename(apFXPFilename)
{
    if (pFXPFilename) {
        BSShaderManager::RegisterShaderLoader(pFXPFilename, this);
    }
}
}   // namespace f4m_1428dccb0

// @f4 0x1428dcd30
namespace f4m_1428dcd30 {
// Releases the shader object held at self+0x18.  src: reasoned name
extern "C" void FUN_1427d6ee0(void* shader);

// Destroys the member embedded at self+0x28.  src: reasoned name
extern "C" void FUN_1428939d0(void* member);

// The BSComputeShader vtable and its BSReloadShaderI secondary vtable.  src: RTTI (class keys)
extern "C" uint8_t DAT_14309ed78[];
extern "C" uint8_t DAT_14309ed98[];

// The NiRefObject base vtable.  src: RTTI (class key)
extern "C" uint8_t DAT_142c4cc38[];

// The live BSComputeShader count.  src: reasoned name
extern "C" volatile long DAT_145c08e70;

// A compute shader: base vtable at 0x00, reload interface at 0x10, shader pointer at 0x18 and the
// member at 0x28.  src: reasoned name
struct BSComputeShaderObject {
    void* vtable;        // 0x00
    char pad08[8];       // 0x08
    void* reloadVtable;  // 0x10
    void* shader;        // 0x18
    char pad20[8];       // 0x20
    char member28[1];    // 0x28
};

// Tears down the shader, its member, and the reload interface, then returns to the NiRefObject base and
// drops the live-instance count.  src: reasoned name
void BSComputeShader_Destroy(BSComputeShaderObject* self)
{
    *(void**)self = DAT_14309ed78;
    self->reloadVtable = DAT_14309ed98;

    if (self->shader != NULL)
        FUN_1427d6ee0(self->shader);

    FUN_1428939d0(self->member28);

    *(void**)self = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1428dcd30

// @f4 0x1428dcd90
namespace f4m_1428dcd90 {
// Target: FUN_1428dcd90 (100 bytes)
namespace BSGraphics {
class ComputeShader { public: unsigned int id; };
struct Renderer {
    void RunComputeShader(ComputeShader* shader, unsigned int x, unsigned int y, unsigned int z);
};
}

extern "C" BSGraphics::Renderer DAT_1461e0900;

struct Entry {
    BSGraphics::ComputeShader* value;
    Entry* next;
};

struct ShaderSet {
    char pad0[0x2c];
    unsigned int capacity;
    char pad30[0x8];
    Entry* sentinel;
    char pad40[0x8];
    Entry* entries;

    Entry* Find(unsigned int key) {
        Entry* found = nullptr;
        if (entries) {
            Entry* e = &entries[(unsigned long long)((capacity - 1) & key)];
            if (e && e->next) {
                do {
                    if (e->value->id == key) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    void Dispatch(unsigned int key, unsigned int x, unsigned int y, unsigned int z);
};

// src: reasoned name (looks up compute shader by id and dispatches it)
void ShaderSet::Dispatch(unsigned int key, unsigned int x, unsigned int y, unsigned int z) {
    BSGraphics::ComputeShader* shader = nullptr;
    Entry* p = Find(key);
    if (p) shader = p->value;
    DAT_1461e0900.RunComputeShader(shader, x, y, z);
}
}   // namespace f4m_1428dcd90

// @f4 0x1428dce00
namespace f4m_1428dce00 {
struct CacheStream {
  void *resource;
  bool available;
};
struct CacheInput {
  void *owner;
  CacheStream stream;
};
struct ShaderRecord {
  unsigned id;
};
struct ShaderSlot {
  ShaderRecord *value;
  ShaderSlot *next;
  void set(ShaderRecord *record, ShaderSlot *link) {
    value = record;
    next = link;
  }
};
struct ShaderTable {
  unsigned state, capacity, available, cursor;
  ShaderSlot *end;
  void *allocator;
  ShaderSlot *entries;
};
struct ShaderCache {
  unsigned char header[0x28];
  ShaderTable shaders;
};
struct ShaderManager;
extern ShaderManager DAT_1461e0900;
extern ShaderRecord *FUN_141d10fb0(ShaderManager *, CacheInput *);
extern void FUN_141cc5a20(CacheStream *, void *, unsigned);
extern void FUN_142894e10(ShaderTable *);

inline bool insertRecord(ShaderTable &table, ShaderRecord *record,
                         unsigned hash) {

  ShaderSlot *entries = table.entries;
  if (!entries)
    return false;
  unsigned mask = table.capacity - 1;
  ShaderSlot *bucket = entries + (size_t(hash) & mask);
  if (!bucket->next) {
    bucket->set(record, table.end);
    --table.available;
    return true;
  }
  ShaderSlot *slot = bucket;
  do {
    if (slot->value->id == record->id) {
      slot->value = record;
      return true;
    }
    slot = slot->next;
  } while (slot != table.end);
  unsigned remaining = table.available;
  ShaderSlot *freeSlot = 0;
  if (!remaining)
    return false;
  do {
    table.cursor = (table.cursor - 1) & mask;
    ShaderSlot *probe = entries + table.cursor;
    if (!probe->next)
      freeSlot = probe;
  } while (!freeSlot);
  table.available = static_cast<unsigned>(remaining - 1);
  ShaderSlot *home = entries + (size_t(table.capacity - 1) & bucket->value->id);
  if (bucket == home) {
    freeSlot->set(record, bucket->next);
    bucket->next = freeSlot;
  } else {
    while (home->next != bucket)
      home = home->next;
    memcpy_s(freeSlot, sizeof(*freeSlot), bucket, sizeof(*bucket));
    home->next = freeSlot;
    bucket->next = table.end;
    bucket->value = record;
  }
  return true;
}

unsigned FUN_1428dce00(ShaderCache *cache, CacheInput *input) {

  if (input->stream.available) {
    unsigned version = 0, flags = 0, platform = 0, type = 0, count = 0;
    FUN_141cc5a20(&input->stream, &version, sizeof(version));
    FUN_141cc5a20(&input->stream, &flags, sizeof(flags));
    FUN_141cc5a20(&input->stream, &platform, sizeof(platform));
    FUN_141cc5a20(&input->stream, &type, sizeof(type));
    FUN_141cc5a20(&input->stream, &count, sizeof(count));
    for (unsigned i = 0; i < count; ++i) {
      ShaderRecord *record = FUN_141d10fb0(&DAT_1461e0900, input);
      if (!record)
        continue;
      ShaderTable &table = cache->shaders;
      unsigned hash = record->id;
      while (!insertRecord(table, record, hash))
        FUN_142894e10(&table);
    }
  }
  return cache->shaders.capacity - cache->shaders.available;
}
}   // namespace f4m_1428dce00
