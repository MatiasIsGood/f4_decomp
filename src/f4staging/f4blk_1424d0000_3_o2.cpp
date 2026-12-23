// src/f4staging/f4blk_1424d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1424d3000
namespace f4m_1424d3000 {
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* FUN_1424d3000(char* object)
{
    *reinterpret_cast<float*>(object) = -1.0f;
    memset(object + 8, 0, 0xA0);
    return object;
}
}   // namespace f4m_1424d3000

// @f4 0x1424d3120
namespace f4m_1424d3120 {
void FUN_141b10d00(void* apThis);

void** FUN_1424d3120(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3120

// @f4 0x1424d3150
namespace f4m_1424d3150 {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSNavmesh*>: a BSTArray<BSNavmesh*, BSScrapArrayAllocator>.
class BSNavmeshPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapArray* BSNavmeshPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSNavmesh*));
    return this;
}
}   // namespace f4m_1424d3150

// @f4 0x1424d31c0
namespace f4m_1424d31c0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AngleSinCosArc>: a BSTArray<AngleSinCosArc, BSScrapArrayAllocator>.
class AngleSinCosArcScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AngleSinCosArcScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AngleSinCosArcScrapArray* AngleSinCosArcScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 20  /* sizeof(AngleSinCosArc) */);
    return this;
}
}   // namespace f4m_1424d31c0

// @f4 0x1424d3230
namespace f4m_1424d3230 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1424d3230(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1424d3230

// @f4 0x1424d3260
namespace f4m_1424d3260 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct __declspec(align(8)) BSScrapArrayAllocator
{
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSScrapArray<BSPathSmootherPOVLink>  // src: PDB 1.10.155
struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void FUN_141b10d50(BSTArrayBase* apBase, ScrapAllocatorFunctor* apFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);

// BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray  // src: PDB 1.10.155
ScrapArray* FUN_1424d3260(ScrapArray* apArray, uint32_t auiReserveSize)
{
    apArray->allocator.pScrapHeap = nullptr;
    apArray->allocator.pBuffer = nullptr;
    apArray->allocator.uiAllocSize = 0;
    FUN_141b10d00(&apArray->base);

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = DAT_142c49db8;
    arFunctor.pAllocator = &apArray->allocator;
    FUN_141b10d50(&apArray->base, &arFunctor, auiReserveSize, 0x60);
    return apArray;
}
}   // namespace f4m_1424d3260

// @f4 0x1424d32d0
namespace f4m_1424d32d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSPathSmootherPOVNode>: a BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>.
class BSPathSmootherPOVNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapArray* BSPathSmootherPOVNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace f4m_1424d32d0

// @f4 0x1424d3340
namespace f4m_1424d3340 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<PathEdgeVert>: a BSTArray<PathEdgeVert, BSScrapArrayAllocator>.
class PathEdgeVertScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapArray* PathEdgeVertScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace f4m_1424d3340

// @f4 0x1424d33b0
namespace f4m_1424d33b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<StaticAvoidNode>: a BSTArray<StaticAvoidNode, BSScrapArrayAllocator>.
class StaticAvoidNodeScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapArray* StaticAvoidNodeScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace f4m_1424d33b0

// @f4 0x1424d3420
namespace f4m_1424d3420 {
void FUN_141b10d00(void* apThis);

void** FUN_1424d3420(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3420

// @f4 0x1424d3450
namespace f4m_1424d3450 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Sets the first field to 0x80000000 and constructs the array at +0x68; returns the object.
char* FUN_1424d3450(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    FUN_141b10d00(object + 0x68);
    return object;
}
}   // namespace f4m_1424d3450

// @f4 0x1424d3480
namespace f4m_1424d3480 {
class BSNavmesh;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSNavmesh*, BSScrapArrayAllocator>
class BSNavmeshPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSNavmeshPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSNavmeshPtrScrapBSTArray* BSNavmeshPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSNavmesh*));
    return this;
}
}   // namespace f4m_1424d3480

// @f4 0x1424d34f0
namespace f4m_1424d34f0 {
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct BSTArrayBaseInit_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBaseInit_FUN_141b10d00() throw();
    void FUN_141b10d50(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

class ScrapArray_FUN_1424d34f0 : public BSScrapArrayAllocator
{
public:
    ScrapArray_FUN_1424d34f0(uint32_t capacity) throw();

    BSTArrayBaseInit_FUN_141b10d00 base;    // 0x18
};

ScrapArray_FUN_1424d34f0::ScrapArray_FUN_1424d34f0(uint32_t capacity) throw()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    base.FUN_141b10d50(functor, capacity, 0x14);
}
}   // namespace f4m_1424d34f0

// @f4 0x1424d3560
namespace f4m_1424d3560 {
void FUN_141b10d00(void* apThis);

void** FUN_1424d3560(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1424d3560

// @f4 0x1424d3590
namespace f4m_1424d3590 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
class BSPathSmootherPOVLinkScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVLinkScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVLinkScrapBSTArray* BSPathSmootherPOVLinkScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 96  /* sizeof(BSPathSmootherPOVLink) */);
    return this;
}
}   // namespace f4m_1424d3590

// @f4 0x1424d3600
namespace f4m_1424d3600 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
class BSPathSmootherPOVNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSPathSmootherPOVNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSPathSmootherPOVNodeScrapBSTArray* BSPathSmootherPOVNodeScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSPathSmootherPOVNode) */);
    return this;
}
}   // namespace f4m_1424d3600

// @f4 0x1424d3670
namespace f4m_1424d3670 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<PathEdgeVert, BSScrapArrayAllocator>
class PathEdgeVertScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    PathEdgeVertScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
PathEdgeVertScrapBSTArray* PathEdgeVertScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 40  /* sizeof(PathEdgeVert) */);
    return this;
}
}   // namespace f4m_1424d3670

// @f4 0x1424d36e0
namespace f4m_1424d36e0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<StaticAvoidNode, BSScrapArrayAllocator>
class StaticAvoidNodeScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    StaticAvoidNodeScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
StaticAvoidNodeScrapBSTArray* StaticAvoidNodeScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 20  /* sizeof(StaticAvoidNode) */);
    return this;
}
}   // namespace f4m_1424d36e0

// @f4 0x1424d3770
namespace f4m_1424d3770 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424d3770
{
    void* entries[168];
    PoolBlock_1424d3770* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424d3770* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424d3770* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424d3770* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424d3770
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424d3770* FUN_1424d3770(PoolOwner_1424d3770* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424d3770

// @f4 0x1424d37d0
namespace f4m_1424d37d0 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* FUN_141b13790(Object* object, uint32_t size);

Object* FUN_1424d37d0(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = FUN_141b13790(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_1424d37d0

// @f4 0x1424d3820
namespace f4m_1424d3820 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock_1424d3820
{
    void* entries[168];
    PoolBlock_1424d3820* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock_1424d3820* FUN_141b13790(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock_1424d3820* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock_1424d3820* block = FUN_141b13790(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner_1424d3820
{
    void* header;
    BlockPool pool;
};

PoolOwner_1424d3820* FUN_1424d3820(PoolOwner_1424d3820* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace f4m_1424d3820

// @f4 0x1424d38a0
namespace f4m_1424d38a0 {
void FUN_141b10d00(void* array);  // the array base's constructor

// Marks the first field with 0x80000000, constructs the array at +0x68 and returns the object.
char* FUN_1424d38a0(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    FUN_141b10d00(object + 0x68);
    return object;
}
}   // namespace f4m_1424d38a0

// @f4 0x1424d3bb0
namespace f4m_1424d3bb0 {
// The class's vtable, installed while its members are torn down.
// src: RTTI (AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>)
extern "C" char DAT_14302e7b0[];

// Releases the small array's storage.  src: traced callee
extern "C" void FUN_141b11be0(void* array);

// Trivial array-base destructor.  src: traced callee
extern "C" void FUN_141b10fc0(void* base);

// Destroys the members at 0x50 and 0x10.  src: traced callee
extern "C" void FUN_1424d3f30(void* member);
extern "C" void FUN_1424d3ff0(void* member);

// A small array: flags at 0, an inline block or heap pointer at 8, and the
// element count at 0x68.  src: reasoned name
struct SmallArray {
    uint32_t flags;            // 0x000
    uint32_t capacity;         // 0x004
    void* data;                // 0x008
    uint8_t pad10[0x58];       // 0x010
    uint32_t count;            // 0x068
};

// The object being destroyed.  src: RTTI (AStarSearch)
struct SearchObject {
    void* vtable;              // 0x000
    uint8_t pad08[0x08];       // 0x008
    uint8_t member10[1];       // 0x010
    uint8_t pad11[0x3f];       // 0x011
    uint8_t member50[1];       // 0x050
    uint8_t pad51[0xe7];       // 0x051
    SmallArray array;          // 0x138
};

// Tears the object down, releasing its arrays and members.
// src: RTTI (AStarSearch)
void FUN_1424d3bb0(SearchObject* self)
{
    *(void**)self = DAT_14302e7b0;

    SmallArray* array = &self->array;
    void* data = (array->flags & 0x80000000u) != 0
        ? (void*)&array->data
        : array->data;
    if (data != NULL) {
        FUN_141b11be0(array);
        array->count = 0;
    }
    FUN_141b10fc0(&array->count);

    FUN_1424d3f30(self->member50);
    FUN_1424d3ff0(self->member10);
}
}   // namespace f4m_1424d3bb0

// @f4 0x1424d3c20
namespace f4m_1424d3c20 {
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

    void FUN_1424d3c20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3c20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3c20

// @f4 0x1424d3c50
namespace f4m_1424d3c50 {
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

    void FUN_1424d3c50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3c50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3c50

// @f4 0x1424d3c80
namespace f4m_1424d3c80 {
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

    void FUN_1424d3c80();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3c80()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3c80

// @f4 0x1424d3cb0
namespace f4m_1424d3cb0 {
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

    void FUN_1424d3cb0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3cb0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3cb0

// @f4 0x1424d3ce0
namespace f4m_1424d3ce0 {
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

    void FUN_1424d3ce0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3ce0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3ce0

// @f4 0x1424d3d10
namespace f4m_1424d3d10 {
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

    void FUN_1424d3d10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3d10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3d10

// @f4 0x1424d3d40
namespace f4m_1424d3d40 {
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

    void FUN_1424d3d40();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3d40()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3d40

// @f4 0x1424d3d70
namespace f4m_1424d3d70 {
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

    void FUN_1424d3d70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3d70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3d70

// @f4 0x1424d3da0
namespace f4m_1424d3da0 {
// FUN_1424d3da0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424d3da0 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1424d3da0 {
    void FUN_1424d3da0();

    SmallArrayAllocator_1424d3da0 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_1424d3da0::FUN_1424d3da0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1424d3da0

// @f4 0x1424d3de0
namespace f4m_1424d3de0 {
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

    void FUN_1424d3de0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3de0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3de0

// @f4 0x1424d3e10
namespace f4m_1424d3e10 {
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

    void FUN_1424d3e10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3e10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3e10

// @f4 0x1424d3e40
namespace f4m_1424d3e40 {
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

    void FUN_1424d3e40();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3e40()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3e40

// @f4 0x1424d3e70
namespace f4m_1424d3e70 {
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

    void FUN_1424d3e70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3e70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3e70

// @f4 0x1424d3ea0
namespace f4m_1424d3ea0 {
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

    void FUN_1424d3ea0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3ea0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3ea0

// @f4 0x1424d3ed0
namespace f4m_1424d3ed0 {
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

    void FUN_1424d3ed0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424d3ed0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424d3ed0

// @f4 0x1424d3f30
namespace f4m_1424d3f30 {
// One key/value slot of a tree node.
struct TreeEntry {
    uint64_t key;
    uint64_t value;
};

// Tree node: 84 entries, 85 children, entry count.
struct TreeNode {
    TreeEntry entries[84];
    TreeNode* children[85];  // +0x540; children[0] links free nodes
    uint32_t count;          // +0x7e8
};

// Empty visitor handed to the subtree release.
struct TreeClearVisitor {
};

// Ordered tree with a pool of free nodes.
struct NodeTree {
    uint32_t size;
    uint32_t unk04;
    TreeNode* root;       // +0x08
    TreeNode* freeNodes;  // +0x10

    void FUN_1424d1ce0(TreeNode** child, TreeClearVisitor& visitor, bool release);
    void FUN_141b137e0(TreeNode* node);
    void FUN_1424d3f30();
};

// Releases every node: the root's subtrees, the root, then the free-node list.
void NodeTree::FUN_1424d3f30() {
    TreeNode* node = root;
    if (node) {
        uint32_t count = node->count;
        if (count) {
            TreeClearVisitor visitor;
            TreeNode** child = node->children;
            do {
                FUN_1424d1ce0(child, visitor, true);
                ++child;
            } while (--count);
            FUN_1424d1ce0(child, visitor, true);
        }
        FUN_141b137e0(node);
        unk04 -= 0x54;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* freeNode = freeNodes;
    while (freeNode) {
        TreeNode* current = freeNode;
        freeNode = freeNode->children[0];
        FUN_141b137e0(current);
    }
    size = 0;
}
}   // namespace f4m_1424d3f30

// @f4 0x1424d3ff0
namespace f4m_1424d3ff0 {
struct Slot_1424d3ff0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18;
};

struct Block_1424d3ff0 {
    Slot_1424d3ff0 slots[512];
    Block_1424d3ff0* next;
};

struct BlockQueue_1424d3ff0 {
    Block_1424d3ff0* head;
    Block_1424d3ff0** tailPtr;
    Block_1424d3ff0* tail;
    Block_1424d3ff0* freeList;
    Slot_1424d3ff0* writeCur;
    Slot_1424d3ff0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_1424d3ff0* blk);
    void FUN_1424d3ff0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1424d3ff0::FUN_1424d3ff0() {
    while (count != 0) {
        ++readCur;
        Slot_1424d3ff0* end = reinterpret_cast<Slot_1424d3ff0*>(&head->next);
        if (readCur >= end) {
            Block_1424d3ff0* next = *reinterpret_cast<Block_1424d3ff0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1424d3ff0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1424d3ff0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1424d3ff0
