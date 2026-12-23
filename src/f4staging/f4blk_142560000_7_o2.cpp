// src/f4staging/f4blk_142560000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142567020
namespace f4m_142567020 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_142567020(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 672); }
}   // namespace f4m_142567020

// @f4 0x142567030
namespace f4m_142567030 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142567030(bool enable);
};

void NiCamera::FUN_142567030(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142567030

// @f4 0x142567060
namespace f4m_142567060 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142567060(bool enable);
};

void NiCamera::FUN_142567060(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142567060

// @f4 0x142567090
namespace f4m_142567090 {
// FUN_142567090: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142567090 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
};

struct SmallArray_142567090 {
    void FUN_142567090(bool a_freeMemory);

    SmallArrayAllocator_142567090 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_142567090::FUN_142567090(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_142567090

// @f4 0x142567260
namespace f4m_142567260 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_142567260();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_142567260()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_142567260

// @f4 0x142567270
namespace f4m_142567270 {
// Does nothing (an empty override or callback).
void FUN_142567270()
{
}
}   // namespace f4m_142567270

// @f4 0x142567280
namespace f4m_142567280 {
// Does nothing (an empty override or callback).
void FUN_142567280()
{
}
}   // namespace f4m_142567280

// @f4 0x142567290
namespace f4m_142567290 {
// Does nothing (an empty override or callback).
void FUN_142567290()
{
}
}   // namespace f4m_142567290

// @f4 0x1425672a0
namespace f4m_1425672a0 {
struct ValueHolder {
    void* unk00;  // 00
    void* value;  // 08

    void* FUN_1425672a0();
};

// Returns the held value.
void* ValueHolder::FUN_1425672a0()
{
    return value;
}
}   // namespace f4m_1425672a0

// @f4 0x1425672b0
namespace f4m_1425672b0 {
struct Elem16_1425672b0 { char data[16]; };

struct Array_1425672b0
{
    char pad00[8];
    Elem16_1425672b0* items;
    char pad10[8];
    uint32_t count;
};

Elem16_1425672b0* FUN_1425672b0(Array_1425672b0* self)
{
    return &self->items[self->count - 1];
}
}   // namespace f4m_1425672b0

// @f4 0x1425672c0
namespace f4m_1425672c0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1425672c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1425672c0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1425672c0::FUN_1425672c0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1425672c0

// @f4 0x142567300
namespace f4m_142567300 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_142567300(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142567300(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_142567300

// @f4 0x142567340
namespace f4m_142567340 {
extern const void* const DAT_142d18d38[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayForCByteEntries_142567340(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142d18d38, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0xc);
}
}   // namespace f4m_142567340

// @f4 0x142567380
namespace f4m_142567380 {
extern unsigned char DAT_142c49db8[];
__int64 FUN_141b10e10(__int64, __int64, __int64, int, int, int);

__int64 FUN_142567380(__int64 obj, int value, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    unsigned int value2 = *(int*)((char*)obj + 0x10);
    __int64 value3 = *(__int64*)((char*)obj + 8);
    locals.second = obj;
    __int64 value4 = (__int64)&locals;
    __int64 value5 = obj + 24;
    locals.first = (__int64)DAT_142c49db8;
    __int64 result = FUN_141b10e10(value5, value4, value3, value2, (unsigned int)value, 16);
    if ((unsigned char)result != 0) {
        ptr = ((__int64)(unsigned int)value << 4) + *(__int64*)((char*)obj + 8);
        if (ptr != 0) {
            *(__int64*)ptr = *(__int64*)obj2;
            *(unsigned short*)((char*)ptr + 8) = (unsigned short)(unsigned int)*(unsigned short*)((char*)obj2 + 8);
        }
    }
    return result;
}
}   // namespace f4m_142567380

// @f4 0x142567400
namespace f4m_142567400 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_142567400(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_142567400

// @f4 0x142567440
namespace f4m_142567440 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_142567440(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_142567440

// @f4 0x1425674e0
namespace f4m_1425674e0 {
// src: modding community (BSTArray of 8-byte elements)
class BSTArray_1425674e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned
struct Owner_1425674e0
{
    void FUN_1425674e0(uint32_t index, uint32_t count);

    uint64_t           unk00;
    BSTArray_1425674e0 items; // 0x08
};

// Removes count elements at the index by moving elements from the end into the gap (order not kept).
void Owner_1425674e0::FUN_1425674e0(uint32_t index, uint32_t count)
{
    uint32_t size = items.size;
    uint32_t tail = size - index - count;
    uint32_t move = tail < count ? tail : count;
    items.MoveItems(items.data, index, size - move, move, 8);
    items.size -= count;
}
}   // namespace f4m_1425674e0

// @f4 0x142567540
namespace f4m_142567540 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_142567540(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142567540(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_142567540

// @f4 0x142567580
namespace f4m_142567580 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_142567580 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 12-byte items with a 0x78-byte inline buffer to `count` items (FUN_141b10f40).
void FUN_142567580(Array_142567580* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x78> > functor(array);
    FUN_141b10f40(array, functor, capacity, count, 0xC);
}
}   // namespace f4m_142567580

// @f4 0x1425675c0
namespace f4m_1425675c0 {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_1425675c0 : public BSTSmallArrayHeapAllocator<0x2A0>, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 0xA8-byte items with a 0x2A0-byte inline buffer to `count` items (FUN_141b10f40).
void FUN_1425675c0(Array_1425675c0* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x2A0> > functor(array);
    FUN_141b10f40(array, functor, capacity, count, 0xA8);
}
}   // namespace f4m_1425675c0

// @f4 0x142567600
namespace f4m_142567600 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_142567600(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142567600(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 168);
}
}   // namespace f4m_142567600

// @f4 0x142567640
namespace f4m_142567640 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142567640(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142567640(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 168);
}
}   // namespace f4m_142567640

// @f4 0x142567680
namespace f4m_142567680 {
struct NiPoint3;  // NiPoint3

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b119a0(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return FUN_141b119a0(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>
struct NiPoint3ArraySmall120 : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3ArraySmall120::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 12  /* sizeof(NiPoint3) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_142567680

// @f4 0x142567810
namespace f4m_142567810 {
struct DispatchObject142567810 { const void* dispatch; };
extern const char DAT_143036668[];

DispatchObject142567810* FUN_142567810(DispatchObject142567810* self)
{
    self->dispatch = DAT_143036668;
    return self;
}
}   // namespace f4m_142567810

// @f4 0x142567830
namespace f4m_142567830 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143036668[];
}

void FUN_142567830(void* self)
{
    *(void**)self = DAT_143036668;
}
}   // namespace f4m_142567830

// @f4 0x142567850
namespace f4m_142567850 {
struct Arg1;
struct Type1_0;
struct Object;
struct Arg2;
struct Type4_0;
class Arg3;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x8];
	volatile long u8;
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Type1_0* p20;
	Type4_0* p28;
	Arg3* p30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	float f48;
	float f4c;
	float f50;
};

struct Arg2
{
	Type4_0* p0;
};

struct Type4_0
{
	volatile long u0;
};

class Arg3
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(Object*);
	virtual void V4(void*);
};



Object* FUN_142567850(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, float afArg6, float afArg7, float afArg8)
{
	apThis->p20 = apArg1->p0;
	Type1_0* v0 = (Type1_0*)apArg1->p0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	apThis->p28 = apArg2->p0;
	Type4_0* v1 = (Type4_0*)apArg2->p0;
	if (v1)
	{
	_InterlockedIncrement(&v1->u0);
	}
	apThis->u38 = auiArg4;
	apThis->p30 = apArg3;
	apThis->f48 = afArg6;
	apThis->f4c = afArg7;
	apThis->u40 = auiArg5;
	apThis->f50 = afArg8;
	apArg3->V3(apThis);
	apThis->p30->V4(&apThis->k10);
	return apThis;
}
}   // namespace f4m_142567850

// @f4 0x1425678e0
namespace f4m_1425678e0 {
struct DispatchObject1425678e0 { const void* dispatch; };
extern const char DAT_143036690[];

DispatchObject1425678e0* FUN_1425678e0(DispatchObject1425678e0* self)
{
    self->dispatch = DAT_143036690;
    return self;
}
}   // namespace f4m_1425678e0

// @f4 0x142567900
namespace f4m_142567900 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143036690[];
}

void FUN_142567900(void* self)
{
    *(void**)self = DAT_143036690;
}
}   // namespace f4m_142567900

// @f4 0x142567920
namespace f4m_142567920 {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 2 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_142567920(CheckStoppedMovingFunctor* object)
{
}
}   // namespace f4m_142567920

// @f4 0x142567930
namespace f4m_142567930 {
struct CheckStoppedMovingFunctor;

// src: RTTI (slot 3 of CheckStoppedMovingFunctor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_142567930(CheckStoppedMovingFunctor* object)
{
}
}   // namespace f4m_142567930

// @f4 0x142567940
namespace f4m_142567940 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030760[];
}

void FUN_142567940(void* self)
{
    *(void**)self = DAT_143030760;
}
}   // namespace f4m_142567940

// @f4 0x1425679a0
namespace f4m_1425679a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ICheckEndReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class ICheckEndReachedFunctor
{
public:
	virtual ~ICheckEndReachedFunctor() {}

	void* FUN_1425679a0(unsigned int flags);
};

void* ICheckEndReachedFunctor::FUN_1425679a0(unsigned int flags)
{
	this->ICheckEndReachedFunctor::~ICheckEndReachedFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425679a0

// @f4 0x1425679f0
namespace f4m_1425679f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathFollowerState, vtable slot 0 is its scalar deleting destructor)
class IPathFollowerState
{
public:
	virtual ~IPathFollowerState() {}

	void* FUN_1425679f0(unsigned int flags);
};

void* IPathFollowerState::FUN_1425679f0(unsigned int flags)
{
	this->IPathFollowerState::~IPathFollowerState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425679f0

// @f4 0x142567a40
namespace f4m_142567a40 {
uint64_t FUN_142537170(uint64_t);
uint64_t FUN_1424f4530(uint64_t, uint64_t);
class DispatchInterface142567a40_36 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142567a40_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface142567a40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_142567a40(uint64_t arg1, uint64_t arg2)
{
    FUN_142537170((arg1 + 4));
    FUN_1424f4530(arg1 + 0xa0, arg2);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x180);
    reinterpret_cast<DispatchInterface142567a40_36*>(arg2)->Invoke(value4);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(arg1 + 0x184);
    reinterpret_cast<DispatchInterface142567a40_46*>(arg2)->Invoke(static_cast<uint32_t>(value7));
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg1 + 0x185);
    return reinterpret_cast<DispatchInterface142567a40_60*>(arg2)->Invoke(static_cast<uint32_t>(value10));
}
}   // namespace f4m_142567a40

// @f4 0x142567ab0
namespace f4m_142567ab0 {
struct BSPathingStreamRead {
    virtual void vf0() = 0;
    virtual void DoRead_2(float* out) = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void DoRead_11(bool* out) = 0;
};

void FUN_142537250(unsigned char* correction, BSPathingStreamRead* stream); // MovementCorrection::Read // src: PDB 1.10.155
void FUN_1424f4570(unsigned char* idleData, BSPathingStreamRead* stream);   // IdleResultMovementData::Read // src: PDB 1.10.155

struct PathIdleData { // src: PDB 1.10.155
    unsigned int m_uiRefCount;       // 0x0, BSIntrusiveRefCounted
    unsigned char Correction[0x9c];  // 0x4
    unsigned char IdleData[0xe0];    // 0xa0
    float StrafingZAngle;            // 0x180
    bool UsingGoalAngle;             // 0x184
    bool StrafingIdle;               // 0x185
};

void FUN_142567ab0(PathIdleData* self, BSPathingStreamRead* arStream) { // PathIdleData::Read // src: PDB 1.10.155
    FUN_142537250(self->Correction, arStream);
    FUN_1424f4570(self->IdleData, arStream);
    arStream->DoRead_2(&self->StrafingZAngle);
    arStream->DoRead_11(&self->UsingGoalAngle);
    arStream->DoRead_11(&self->StrafingIdle);
}
}   // namespace f4m_142567ab0

// @f4 0x142567b20
namespace f4m_142567b20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_1430366c8[];
void FUN_142567810(Object* apThis);

Object* FUN_142567b20(Object* apThis)
{
	FUN_142567810(apThis);
	apThis->pVtable = DAT_1430366c8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_142567b20

// @f4 0x142567b50
namespace f4m_142567b50 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_142536d40(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_142567830(void* self);
extern "C" void* DAT_1430366c8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct PathFollowerStatePlayIdle_142567b50 {
    void* vtable;
    long* ref;
};

extern "C" void FUN_142567b50(PathFollowerStatePlayIdle_142567b50* self)
{
    long* ref = self->ref;
    self->vtable = &DAT_1430366c8;
    if (ref != nullptr) {
        if (_InterlockedDecrement(ref) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(ref) + 0x170);
            FUN_142536d40(reinterpret_cast<uint8_t*>(ref) + 4);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ref, false);
        }
    }
    FUN_142567830(self);
}
}   // namespace f4m_142567b50

// @f4 0x142567bd0
namespace f4m_142567bd0 {
extern const float DAT_145c08da0[3];  // the zero point

void FUN_142567c00(void* object, void* first, void* second, const float* offset, float radius, void* third);

// Calls FUN_142567c00 with the zero point DAT_145c08da0 as the offset and a radius of 0.
void FUN_142567bd0(void* object, void* first, void* second, void* third)
{
    FUN_142567c00(object, first, second, DAT_145c08da0, 0.0f, third);
}
}   // namespace f4m_142567bd0

// @f4 0x142567df0
namespace f4m_142567df0 {
struct Counted_142568a00 {
    volatile long refCount;
};

void FUN_14250c270(Counted_142568a00* object);  // drops one reference

// Moves the state at +0x10 on (4 becomes 5, anything else 3) and drops the reference held at +0x8.
void FUN_142567df0(char* object)
{
    uint32_t& state = *reinterpret_cast<uint32_t*>(object + 0x10);
    state = state == 4 ? 5 : 3;
    Counted_142568a00* held = *reinterpret_cast<Counted_142568a00**>(object + 8);
    if (held) {
        *reinterpret_cast<Counted_142568a00**>(object + 8) = 0;
        FUN_14250c270(held);
    }
}
}   // namespace f4m_142567df0

// @f4 0x142567e30
namespace f4m_142567e30 {
class PathFollowerStatePlayIdle;

// src: reasoned layout: the interface the idle player is asked for; slot 6 reports whether the idle still plays
class PlayIdleInterface {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual bool IsPlaying();  // slot 6
};

extern char DAT_146594690;  // the identifier of the interface asked for

// src: reasoned layout: an object that hands out interfaces by identifier (slot 3)
class PlayIdleInterfaceSource {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual PlayIdleInterface* GetInterface(const void* id);  // slot 3
};

// src: reasoned layout from this function: the path-following context, its idle source at +0x38
struct PlayIdleContextView {
    uint8_t unk00[0x38];
    PlayIdleInterfaceSource* idleSource;  // 38
};

// src: RTTI (.?AVPathFollowerStatePlayIdle@@); fields from this function
struct PathFollowerStatePlayIdleView {
    void* vtable;
    void* unk08;
    int state;  // 10
};

// src: RTTI (slot 1 of PathFollowerStatePlayIdle's vtable); the function's name is not known. Steps the idle
// state: 5 moves to 3; 3 waits while the context's idle still plays, then moves to 2; 2 reports 1.
int FUN_142567e30(PathFollowerStatePlayIdleView* follower, PlayIdleContextView* context)
{
    switch (follower->state) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        if (context->idleSource) {
            PlayIdleInterface* idle = context->idleSource->GetInterface(&DAT_146594690);
            if (idle && idle->IsPlaying()) {
                return 0;
            }
        }
        follower->state = 2;
        return 1;
    case 5:
        follower->state = 3;
        return 0;
    }
    return 0;
}
}   // namespace f4m_142567e30

// @f4 0x142567eb0
namespace f4m_142567eb0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);

void FUN_142567eb0(int64_t argument1,int64_t *argument2)



{

  bool value1;

  

  value1 = *(int64_t *)(argument1 + 8) != 0;

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x50)))((uint64_t)(argument2), (uint64_t)(value1));

  if (value1) {

    (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(*(int64_t *)(argument1 + 8) + 0x178)));

  }

                    

                    

  (*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x20)))((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x10)));

  return;

}
}   // namespace f4m_142567eb0

// @f4 0x142567f20
namespace f4m_142567f20 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* manager, int* state);

struct TargetData_142567f20;

TargetData_142567f20* FUN_141b0efd0(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);
TargetData_142567f20* FUN_14250b590(TargetData_142567f20* data);
void FUN_14250c270(TargetData_142567f20* data);

struct TargetData_142567f20
{
    long refCount;                 
    uint8_t unk04[0x174];          
    uint8_t unk178;                
};

struct TargetObject_142567f20
{
    uint8_t unk00[8];              
    TargetData_142567f20* data;    
    uint32_t result;               
};

struct SourceObject_142567f20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t* value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool* needed);
    virtual void unk58();
    virtual void unk60(void* data);
};

void FUN_142567f20(TargetObject_142567f20* target, SourceObject_142567f20* source)
{
    bool needed = false;
    source->unk50(&needed);
    if (needed) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        TargetData_142567f20* fresh = FUN_141b0efd0(&DAT_1438cc980, 0x190, 0, false);
        if (fresh)
            fresh = FUN_14250b590(fresh);
        TargetData_142567f20* old = target->data;
        if (fresh != old) {
            if (fresh)
                _InterlockedIncrement(&fresh->refCount);
            target->data = fresh;
            FUN_14250c270(old);
        }
        source->unk60(&target->data->unk178);
    }
    uint32_t value;
    source->unk20(&value);
    target->result = value;
}
}   // namespace f4m_142567f20

// @f4 0x142567fe0
namespace f4m_142567fe0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142567fe0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142567fe0(Source142567fe0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142567fe0
