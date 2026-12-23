// src/f4staging/f4blk_142480000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x14248c0d0
namespace f4m_14248c0d0 {
struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void* unknown010(uint32_t value);
};

extern Manager* DAT_145a05f90;

uint8_t FUN_14248c0d0(Source* object, void** result)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *result = DAT_145a05f90->unknown010(value);
    }
    else
    {
        *result = NULL;
    }
    return success;
}
}   // namespace f4m_14248c0d0

// @f4 0x14248c140
namespace f4m_14248c140 {
void FUN_14248c140(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_14248c140

// @f4 0x14248c1b0
namespace f4m_14248c1b0 {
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
    void FUN_14248c1b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14248c1b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14248c1b0

// @f4 0x14248c1f0
namespace f4m_14248c1f0 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshInfoPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(BSNavmeshInfo*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(BSNavmeshInfo*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14248c1f0

// @f4 0x14248c280
namespace f4m_14248c280 {
struct Connection;

struct ConnectionSource {
    virtual void Release();
    virtual uint32_t GetFlags();
    virtual void Attach(Connection*);
};

struct Connection {
    virtual void Release();
    virtual void Enable();
    virtual void Disable();
    virtual uint32_t GetFlags();
    virtual void SetFlags(uint32_t);

    bool FUN_14248c280(ConnectionSource* const& source);
};

bool Connection::FUN_14248c280(ConnectionSource* const& source)
{
    if (source) {
        const uint32_t flags = source->GetFlags();
        SetFlags(flags);
        source->Attach(this);
    } else {
        SetFlags(0);
    }
    return true;
}
}   // namespace f4m_14248c280

// @f4 0x14248c370
namespace f4m_14248c370 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void FUN_141b10d00(void*);
void FUN_141b10f40(void*, void*, int, int, int);

void* FUN_14248c370(Object* apArg1)
{
    StackObj30 tmp;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_141b10d00(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    FUN_141b10d00(&sub->m18);
    int value2 = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    FUN_141b10f40(&apArg1->m18, &tmp, value2, 0 + 0x20, 8);
    int value3 = sub->m10;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = sub;
    FUN_141b10f40(&sub->m18, &tmp, value3, 0 + 0x20, 8);
    return apArg1;
}
}   // namespace f4m_14248c370

// @f4 0x14248c5c0
namespace f4m_14248c5c0 {
extern unsigned char DAT_14302dec0[];

uint64_t FUN_14248c5c0(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<float*>(arg1 + 0xc) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302dec0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(arg2);
    if ((static_cast<uint8_t>(arg2) & 8) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0x7f7fffff;
    return arg1;
}
}   // namespace f4m_14248c5c0

// @f4 0x14248c6e0
namespace f4m_14248c6e0 {
class FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationTraversableFilter(float a, uint8_t flags, float b)
        : a(a), flags(flags), b(b)
    {
        if (flags & 8)
            this->a = 3.402823466e+38f;
    }

    virtual void Unk00();

    float a;                // 0x08
    float b;                // 0x0c
    uint8_t flags;          // 0x10
};

class FindTriangleForLocationWaterFilter : public FindTriangleForLocationTraversableFilter
{
public:
    FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b);

    virtual void Unk00();

    float height;           // 0x18
    uint8_t water;          // 0x1c
};

FindTriangleForLocationWaterFilter::FindTriangleForLocationWaterFilter(float height, uint8_t flags, float a, float b)
    : FindTriangleForLocationTraversableFilter(a, flags, b)
{
    this->height = height;
    water = (flags >> 3) & 1;
}
}   // namespace f4m_14248c6e0

// @f4 0x14248c7a0
namespace f4m_14248c7a0 {
struct Object;
struct Object2;
struct Object3;
struct Array;
struct Lock;

extern uint8_t DAT_142c49170[];
extern unsigned char DAT_14302df08[];
extern void* DAT_1458ceb18;
Object3* FUN_141b10910(void*) throw();
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
    __forceinline Object(const Object& rhs_) : m0(rhs_.m0), m8(rhs_.m8), m18(rhs_.m18), m28(rhs_.m28), m30(rhs_.m30) { memcpy(pad9, rhs_.pad9, sizeof(pad9)); memcpy(pad19, rhs_.pad19, sizeof(pad19)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); }
    Object() {}
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    Object2(const Object2& rhs_) { m0 = rhs_.m0; m8 = rhs_.m8; mc = rhs_.mc; }
    Object2() {}
};

struct Object3
{
    volatile uint64_t m0; // +0x0
};

struct Array
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    Array() { FUN_141b10fd0(this); FUN_141b10d00(&size); }
    ~Array();
};

struct Lock
{
    uint64_t value; // +0x0
    Lock() { *FUN_141b10910(this); }
};

Object* FUN_14248c7a0(Object* apArg1)
{
    unsigned char* hoist0 = &apArg1->m8;
    if (&apArg1->m8 != 0)
    {
        DAT_1458ceb18 = (uint8_t*)hoist0 - 8;
    }
    else
    {
        DAT_1458ceb18 = 0;
    }
    apArg1->m0 = DAT_14302df08;
    {
      Object2* sub;
      sub = (Object2*)hoist0;
      sub->m8 = 0x43340000;
      sub->m0 = DAT_142c49170;
      sub->mc = 0x42800000;
    }
    ((Array*)&apArg1->m18)->Array::Array();
    ((Lock*)&apArg1->m30)->Lock::Lock();
    return apArg1;
}
}   // namespace f4m_14248c7a0

// @f4 0x14248c830
namespace f4m_14248c830 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x8];
	Member18_Object k18;
};

extern unsigned __int64 DAT_1458ceb18;
extern void* DAT_14302df08[];
extern void* DAT_142c49158[];
void FUN_140787700(void*);

void FUN_14248c830(Object* apThis)
{
	apThis->pVtable = DAT_14302df08;
	FUN_140787700(&apThis->k18);
	apThis->pVtable8 = DAT_142c49158;
	DAT_1458ceb18 = 0;
}
}   // namespace f4m_14248c830

// @f4 0x14248ca40
namespace f4m_14248ca40 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

// Local helper object of 0x60 bytes: built, asked for one number, torn down.
struct Scratch_FUN_1425205c0 {
    Scratch_FUN_1425205c0(void* b, void* c) throw();
    int FUN_142520dd0() throw();
    void FUN_1425206a0() throw();
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
};

int FUN_14248ca40(void* a, void* b, void* c)
{
    ContextSave context(0x4a);
    Scratch_FUN_1425205c0 scratch(b, c);
    int result = scratch.FUN_142520dd0();
    scratch.FUN_1425206a0();
    context.Restore();
    return result;
}
}   // namespace f4m_14248ca40

// @f4 0x14248cac0
namespace f4m_14248cac0 {
// Inside the thread's memory context 0x4a: builds a temporary worker from `first` and `second` (FUN_1425205c0),
// runs it with `value` (FUN_142520df0), destroys it (FUN_1425206a0) and returns the result; the previous context is
// restored afterwards. The first argument isn't used. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope14248cac0
{
    MemoryContextScope14248cac0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope14248cac0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Worker14248cac0
{
    Worker14248cac0(void* first, void* second) { FUN_1425205c0(first, second); }
    ~Worker14248cac0() { FUN_1425206a0(); }

    void FUN_1425205c0(void* first, void* second) throw();
    void FUN_1425206a0() throw();
    uint32_t FUN_142520df0(uint32_t value) throw();

    char data[0x60];
};

uint32_t FUN_14248cac0(void* unused, void* first, void* second, uint32_t value)
{
    MemoryContextScope14248cac0 scope(0x4a);
    Worker14248cac0 worker(first, second);
    return worker.FUN_142520df0(value);
}
}   // namespace f4m_14248cac0

// @f4 0x14248cb50
namespace f4m_14248cb50 {
extern "C" void FUN_1425205c0(void* self);
extern "C" uint8_t FUN_142520750(void* self);
extern "C" void FUN_1425206a0(void* self);

extern "C" uint8_t FUN_14248cb50()
{
    uint8_t buf[0x60];
    FUN_1425205c0(buf);
    uint8_t result = FUN_142520750(buf);
    FUN_1425206a0(buf);
    return result;
}
}   // namespace f4m_14248cb50

// @f4 0x14248ccd0
namespace f4m_14248ccd0 {
void FUN_142497600(void* a, uint8_t b, uint32_t c, void* d, float e, void* f);

void FUN_14248ccd0(void* unused, void* a, uint8_t b, uint32_t c, void* d, float e, void* f)
{
    FUN_142497600(a, b, c, d, e, f);
}
}   // namespace f4m_14248ccd0

// @f4 0x14248cd20
namespace f4m_14248cd20 {
void FUN_142497c80(void* a, bool b, uint32_t c, void* d, float e, void* f);

struct Object_14248cd20
{
    void FUN_14248cd20(void* a, bool b, uint32_t c, void* d, float e, void* f);
};

// Forwards everything but the object.
void Object_14248cd20::FUN_14248cd20(void* a, bool b, uint32_t c, void* d, float e, void* f)
{
    FUN_142497c80(a, b, c, d, e, f);
}
}   // namespace f4m_14248cd20

// @f4 0x14248cf80
namespace f4m_14248cf80 {
// src: PC_PDB_2019 0x14248cf80
// Find the open navmesh edges intersecting a point and collect them for sorting.

class BSNavmesh;
struct BSNavmeshTriangle { unsigned char data[24]; };
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class A>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFastNavmeshEdgeLocation { unsigned char data[8]; };

template <class T>
class BSScrapArray {
public:
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

class BSPathing {
public:
    bool FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                   const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                   float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                   BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges);
};

struct EdgeLocation {
    void* vptr;
    void* heap;
    uint64_t allocSize;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
    uint32_t reserved2;
    BSScrapArray<BSFastNavmeshEdgeLocation>* ret;
    const NiPoint3* location;
    float radiusSquared;
    float heightBelow;
    float heightAbove;
    uint32_t reserved3;
};

typedef bool (*EdgeFilter)(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern unsigned char DAT_14302e090[];

extern "C" void FUN_142499470(void* self, const NiPoint3& location, float radius, float heightBelow,
                               float heightAbove, BSScrapArray<BSFastNavmeshEdgeLocation>* ret);
extern "C" bool FUN_1424986e0(EdgeFilter filter,
                               const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& mesh,
                               const NiPoint3& location, float radius, unsigned char flags, EdgeLocation* edges);
extern "C" bool FUN_14249b410(BSNavmesh*, unsigned short, int, const BSNavmeshTriangle&, unsigned char);
extern "C" void FUN_141b114b0(void* allocator);
extern "C" void FUN_141b10fc0(void* arrayBase);

struct ScrapContextGuard {
    uint32_t old;
    ScrapContextGuard() : old(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x47; }
    ~ScrapContextGuard() { DAT_146a8c9c0 = old; }
};


bool BSPathing::FindIntersectingOpenEdges(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspMesh,
                                          const NiPoint3& arLocation, float afMaxRadius, float afMaxHeightBelow,
                                          float afMaxHeightAbove, unsigned char aucActorTraversalFlags,
                                          BSScrapArray<BSFastNavmeshEdgeLocation>& arRetEdges)
{
    ScrapContextGuard contextGuard;

    EdgeLocation collectEdges;
    FUN_142499470(&collectEdges, arLocation, afMaxRadius, afMaxHeightBelow, afMaxHeightAbove, &arRetEdges);

    FUN_1424986e0(FUN_14249b410, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, &collectEdges);

    const bool found = arRetEdges.count != 0;
    collectEdges.vptr = DAT_14302e090;
    if (collectEdges.allocSize) {
        FUN_141b114b0(&collectEdges.heap);
        collectEdges.count = 0;
    }
    FUN_141b10fc0(&collectEdges.count);
    return found;
}
}   // namespace f4m_14248cf80
