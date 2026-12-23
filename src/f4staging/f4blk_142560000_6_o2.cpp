// src/f4staging/f4blk_142560000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x142566060
namespace f4m_142566060 {
class BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>
class BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray* BSScrapArrayBSFastNavmeshVertHandlePtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
    return this;
}
}   // namespace f4m_142566060

// @f4 0x1425660d0
namespace f4m_1425660d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>
class BSFastNavmeshVertHandleScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshVertHandleScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshVertHandleScrapBSTArray* BSFastNavmeshVertHandleScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSFastNavmeshVertHandle) */);
    return this;
}
}   // namespace f4m_1425660d0

// @f4 0x142566140
namespace f4m_142566140 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d18d38[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >, its vtable set by hand.
struct Unknown142566140Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown142566140Functor& functor, uint32_t count, uint32_t itemSize);

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aCopy) : x(aCopy.x), y(aCopy.y), z(aCopy.z) {}

    float x;
    float y;
    float z;
};

// A BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> >.  src: PC_PDB_2019 BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<120> >
class Unknown142566140Array {
public:
    NiPoint3* Data() const
    {
        NiPoint3* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<NiPoint3*>(const_cast<uint8_t*>(local));
        } else {
            pData = static_cast<NiPoint3*>(heap);
        }
        return pData;
    }
    const NiPoint3* begin() const
    {
        const NiPoint3* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    const NiPoint3* end() const
    {
        const NiPoint3* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown142566140Functor functor;
        functor.vtable = DAT_142d18d38;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(NiPoint3));
    }

    void Add(const NiPoint3& item)
    {
        Unknown142566140Functor functor;
        functor.vtable = DAT_142d18d38;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(NiPoint3));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) NiPoint3(item);
        }
    }

    // Builds the array as a copy of another.
    Unknown142566140Array* FUN_142566140(const Unknown142566140Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[120];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x142566140
Unknown142566140Array* Unknown142566140Array::FUN_142566140(const Unknown142566140Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (const NiPoint3* it = aCopy.begin(), *last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace f4m_142566140

// @f4 0x142566280
namespace f4m_142566280 {
extern "C" {
    void FUN_141b10d00(void* param);
}

void* FUN_142566280(void* self) {
    *(int32_t*)self = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_142566280

// @f4 0x1425662e0
namespace f4m_1425662e0 {
void FUN_142566140(void* apThis);

void* FUN_1425662e0(void* apThis)
{
	FUN_142566140(apThis);
	return apThis;
}
}   // namespace f4m_1425662e0

// @f4 0x142566300
namespace f4m_142566300 {
extern "C" {
    void FUN_141b10d00(void* param);
}

void* FUN_142566300(void* self) {
    *(int32_t*)self = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_142566300

// @f4 0x1425663e0
namespace f4m_1425663e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1425663e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1425663e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1425663e0

// @f4 0x142566410
namespace f4m_142566410 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142566410();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142566410()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142566410

// @f4 0x142566440
namespace f4m_142566440 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142566440();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142566440()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142566440

// @f4 0x142566470
namespace f4m_142566470 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142566470();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142566470()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142566470

// @f4 0x1425664a0
namespace f4m_1425664a0 {
// FUN_1425664a0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1425664a0 {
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

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1425664a0 {
    void FUN_1425664a0();

    SmallArrayAllocator_1425664a0 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_1425664a0::FUN_1425664a0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1425664a0

// @f4 0x142566500
namespace f4m_142566500 {
// FUN_142566500: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_142566500 {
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

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_142566500 {
    void FUN_142566500();

    SmallArrayAllocator_142566500 allocator;  // 00
    BSTArrayBase              base;       // 80
};

void SmallArray_142566500::FUN_142566500()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_142566500

// @f4 0x142566550
namespace f4m_142566550 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, void* data, uint32_t size);

extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_142566550(void* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* result = FUN_141b13f70(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace f4m_142566550

// @f4 0x142566b10
namespace f4m_142566b10 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b14580(void* self, void* ptr);

struct Cls_142566b10 {
    uint8_t unk00[8];
    void* ptr08;
    uint8_t unk10[8];
    uint32_t count18;
};

extern "C" Cls_142566b10* FUN_142566b10(Cls_142566b10* self, uint32_t flags)
{
    if (self->ptr08 != nullptr) {
        FUN_141b114b0(self);
        self->count18 = 0;
    }
    FUN_141b10fc0(&self->count18);
    if (flags & 1) {
        FUN_141b14580(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 8),
                      reinterpret_cast<uint8_t*>(self) - 8);
    }
    return self;
}
}   // namespace f4m_142566b10

// @f4 0x142566b60
namespace f4m_142566b60 {
// The event sink's virtual table.
extern const void* const DAT_142c496c8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_142566b60(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142c496c8;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_142566b60

// @f4 0x142566bb0
namespace f4m_142566bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424919a0(void*, int);

void* FUN_142566bb0(void* apArg1, int apArg2)
{
    FUN_1424919a0(apArg1, apArg2);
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
}   // namespace f4m_142566bb0

// @f4 0x142566c10
namespace f4m_142566c10 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_142566c10(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_142566c10

// @f4 0x142566c70
namespace f4m_142566c70 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
};



unsigned int FUN_142566c70(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = (unsigned short)apArg1->u8;
	}
	}
	return r0;
}
}   // namespace f4m_142566c70

// @f4 0x142566ce0
namespace f4m_142566ce0 {
extern void* DAT_142d18d38;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uSize, uint32_t uElemSize);

struct AllocatorFunctor_142566ce0 {
    void* m_o0;
    void* m_o8;
};

struct Elem12_142566ce0 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
};

uint32_t FUN_142566ce0(void* pThis, const Elem12_142566ce0* pSrc) {
    uint32_t uSize = *(uint32_t*)pThis & 0x7FFFFFFF;
    AllocatorFunctor_142566ce0 functor;
    functor.m_o0 = &DAT_142d18d38;
    functor.m_o8 = pThis;

    uint32_t uIdx = FUN_141b10d80((char*)pThis + 0x80, &functor, uSize, 0xC);
    if (uIdx != 0xFFFFFFFF) {
        void* pData = (*(uint32_t*)pThis & 0x80000000) ? (void*)((char*)pThis + 8) : *(void**)((char*)pThis + 8);
        Elem12_142566ce0* pElem = (Elem12_142566ce0*)((char*)pData + (uint64_t)uIdx * 0xC);
        if (pElem) {
            pElem->m_o0 = pSrc->m_o0;
            pElem->m_o4 = pSrc->m_o4;
            pElem->m_o8 = pSrc->m_o8;
        }
    }
    return uIdx;
}
}   // namespace f4m_142566ce0

// @f4 0x142566d70
namespace f4m_142566d70 {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>  src: modding community (Buffout 4 PDB)
struct ObstaclePolygonArraySmall672 : BSTSmallArrayHeapAllocator<672>, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)

    // BSTArray::ConstructDefaultItems(uint,uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14254ac90(uint32_t first, uint32_t count);
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ObstaclePolygonArraySmall672::Add()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672> > allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, 0xA8  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
    if (index != (uint32_t)-1) {
        FUN_14254ac90(index, 1);
    }
    return index;
}
}   // namespace f4m_142566d70

// @f4 0x142566de0
namespace f4m_142566de0 {
extern const void* const DAT_142c49db8[];
extern void FUN_142567120(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {DAT_142c49db8, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        FUN_142567120(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_142566de0

// @f4 0x142566e40
namespace f4m_142566e40 {
extern const void* const DAT_142c4a948[];
extern void FUN_1425671c0(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSizeA8(uint8_t* fields) {
    const void* callback[] = {DAT_142c4a948, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xa8);
    if (index != UINT32_MAX) {
        FUN_1425671c0(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_142566e40

// @f4 0x142566ea0
namespace f4m_142566ea0 {
struct BSScrapArrayBSFastNavmeshVertHandle;  // BSScrapArray<BSFastNavmeshVertHandle>
class ScrapHeap;

// BSTArray<BSScrapArray<BSFastNavmeshVertHandle>*, BSScrapArrayAllocator>
struct BSScrapArrayBSFastNavmeshVertHandlePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScrapArrayBSFastNavmeshVertHandlePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScrapArrayBSFastNavmeshVertHandle*));
}
}   // namespace f4m_142566ea0

// @f4 0x142566ee0
namespace f4m_142566ee0 {
struct BSFastNavmeshVertHandle;  // BSFastNavmeshVertHandle
class ScrapHeap;

// BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>
struct BSFastNavmeshVertHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshVertHandleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSFastNavmeshVertHandle) */);
}
}   // namespace f4m_142566ee0

// @f4 0x142566f20
namespace f4m_142566f20 {
extern const void* const DAT_142d18d38[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t FUN_142566f20(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142d18d38, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x80)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}
}   // namespace f4m_142566f20

// @f4 0x142566f60
namespace f4m_142566f60 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x2a0>, public BSTArrayBase {
public:
    uint32_t FUN_142566f60();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_142566f60()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x2a0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 168);
}
}   // namespace f4m_142566f60

// @f4 0x142566fa0
namespace f4m_142566fa0 {
struct VelocityObstacle_ObstaclePolygon;  // VelocityObstacle::ObstaclePolygon
class ScrapHeap;

// BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>
struct VelocityObstacle_ObstaclePolygonArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VelocityObstacle_ObstaclePolygonArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 168  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
}
}   // namespace f4m_142566fa0

// @f4 0x142566fe0
namespace f4m_142566fe0 {
struct VelocityObstacle_ObstaclePolygon;  // VelocityObstacle::ObstaclePolygon

// BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>
struct VelocityObstacle_ObstaclePolygonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VelocityObstacle_ObstaclePolygonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 168  /* sizeof(VelocityObstacle::ObstaclePolygon) */);
}
}   // namespace f4m_142566fe0
