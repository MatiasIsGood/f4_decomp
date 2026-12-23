// src/f4staging/f4blk_142830000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14283a000
namespace f4m_14283a000 {
struct MemoryManager;
struct Allocator;
struct RenderPassCapture
{
    void* shaderProperty;
    void* renderContext;
    void* renderPasses;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline RenderPassCapture* AllocateCaptures(size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<RenderPassCapture*>(
        FUN_141b0efd0(&DAT_1438cc980, count * sizeof(RenderPassCapture), 0, false));
}

RenderPassCapture* FUN_14283a000(Allocator*, size_t count)
{
    RenderPassCapture* captures = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / sizeof(RenderPassCapture) ||
            !(captures = AllocateCaptures(count)))
        {
            std::_Xbad_alloc();
        }
    }
    return captures;
}
}   // namespace f4m_14283a000

// @f4 0x14283a070
namespace f4m_14283a070 {
// FUN_14283a070: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14283a070 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14283a070(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14283a070 {
    Item_14283a070* FUN_14283a070(size_t a_count);
};

Item_14283a070* Allocator_14283a070::FUN_14283a070(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14283a070) < a_count ||
               (block = HeapAllocate_14283a070(a_count * sizeof(Item_14283a070))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14283a070*>(block);
}
}   // namespace f4m_14283a070

// @f4 0x14283a0e0
namespace f4m_14283a0e0 {
// FUN_14283a0e0: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14283a0e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14283a0e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14283a0e0 {
    Item_14283a0e0* FUN_14283a0e0(size_t a_count);
};

Item_14283a0e0* Allocator_14283a0e0::FUN_14283a0e0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14283a0e0) < a_count ||
               (block = HeapAllocate_14283a0e0(a_count * sizeof(Item_14283a0e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14283a0e0*>(block);
}
}   // namespace f4m_14283a0e0

// @f4 0x14283a170
namespace f4m_14283a170 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a170(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a170

// @f4 0x14283a1b0
namespace f4m_14283a1b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a1b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a1b0

// @f4 0x14283a1f0
namespace f4m_14283a1f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a1f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a1f0

// @f4 0x14283a230
namespace f4m_14283a230 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a230(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a230

// @f4 0x14283a270
namespace f4m_14283a270 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a270(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a270

// @f4 0x14283a2b0
namespace f4m_14283a2b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a2b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a2b0

// @f4 0x14283a2f0
namespace f4m_14283a2f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a2f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a2f0

// @f4 0x14283a330
namespace f4m_14283a330 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14283a330(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14283a330

// @f4 0x14283a430
namespace f4m_14283a430 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1430978d8[];
extern unsigned char DAT_146723118[];
void* FUN_141b10d00(void*);
int FUN_141b10d80(void*, void*, int, int);
void* FUN_141b10fd0(void*);
void* FUN_141b965e0(void*, void*);
void* FUN_141b966c0(void*, void*);
void* FUN_14283a6d0(Object2*, int, int, void*);

void* FUN_14283a430(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    FUN_141b965e0(apArg1, apArg2);
    apArg1->m0 = DAT_1430978d8;
    FUN_141b10fd0(&apArg1->m18);
    Object2* sub = (Object2*)&apArg1->m18;
    FUN_141b10d00(&sub->m10);
    apArg1->m30 = 0;
    FUN_141b966c0(apArg1, DAT_146723118);
    int value6 = sub->m8;
    tmp.m8 = sub;
    tmp.m0 = DAT_142c4a948;
    int result5 = FUN_141b10d80(&sub->m10, &tmp, value6, 0xe0);
    if (result5 != -1)
    {
        FUN_14283a6d0(sub, result5, 1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14283a430

// @f4 0x14283a4e0
namespace f4m_14283a4e0 {
struct ShaderPartition;
struct ExtraData;

struct PartitionStorage
{
    ShaderPartition* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern const void* const DAT_1430978d8[];

void FUN_141b111f0(PartitionStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(PartitionStorage* storage);
void FUN_141b96670(ExtraData* data);

struct PartitionArray
{
    PartitionStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
        {
            FUN_141b111f0(&storage);
            count = 0;
        }
    }

    void Release()
    {
        Clear();
        FUN_141b10fc0(&count);
        FUN_141b11250(&storage);
    }
};

struct ExtraData
{
    const void* dispatch;
    uint32_t referenceCount;
    const char* name;
};

struct ShaderDismembermentExtraData : ExtraData
{
    PartitionArray partitions;

    void FUN_14283a4e0();
};

void ShaderDismembermentExtraData::FUN_14283a4e0()
{
    dispatch = DAT_1430978d8;
    partitions.Clear();
    partitions.Release();
    FUN_141b96670(this);
}
}   // namespace f4m_14283a4e0

// @f4 0x14283a550
namespace f4m_14283a550 {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];

// BSDismember::Blade  // src: PDB 1.10.155
struct Blade;

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BladeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArray<BSDismember::Blade,BSTArrayHeapAllocator>::ConstructItems<BSDismember::Blade const &>  // src: PDB 1.10.155
void FUN_14283a6d0(BladeArray* array, uint32_t index, uint32_t count, const Blade* items);

// BSDismember::BSShaderDismembermentExtraData  // src: PDB 1.10.155
struct ShaderDismembermentExtraData
{
    char reserved[0x18];  // 0x00
    BladeArray kHitData;  // 0x18
};

// BSDismember::BSShaderDismembermentExtraData::AddHitData  // src: PDB 1.10.155
void FUN_14283a550(ShaderDismembermentExtraData* self, const Blade* arHitData)
{
    BladeArray* pArray = &self->kHitData;
    uint32_t capacity = pArray->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pArray->allocator);
    uint32_t index = pArray->base.AddUninitialized(functor, capacity, 0xE0u);
    if (index != 0xFFFFFFFFu)
        FUN_14283a6d0(pArray, index, 1u, arHitData);
}
}   // namespace f4m_14283a550

// @f4 0x14283a5c0
namespace f4m_14283a5c0 {
struct Entry_14283a5c0 {
    char pad00[0xc0];
    void* value;  // C0
    char padc8[0x18];
};
struct Object_14283a5c0 {
    char pad00[0x18];
    Entry_14283a5c0* entries;  // 18
};

// Stores the value in entry index (0xe0 bytes each) at +0xc0.
void FUN_14283a5c0(Object_14283a5c0* object, uint32_t index, void* value)
{
    object->entries[index].value = value;
}
}   // namespace f4m_14283a5c0

// @f4 0x14283a5e0
namespace f4m_14283a5e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14283a5e0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14283a5e0

// @f4 0x14283a5f0
namespace f4m_14283a5f0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14283a5f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14283a5f0

// @f4 0x14283a680
namespace f4m_14283a680 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14283a680(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14283a680

// @f4 0x14283a6a0
namespace f4m_14283a6a0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14283a6a0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14283a6a0

// @f4 0x14283a6d0
namespace f4m_14283a6d0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
class NiAVObject;
namespace BSDismember {
struct Blade {
    NiTransform localTransform, worldTransform;
    NiPoint3 origin, direction, normal, start, end;
    NiAVObject* object;
    NiPoint3 dimensions;
    bool active;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x14283a6d0
void BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>::ConstructItems<const BSDismember::Blade&>(
    unsigned aiStartIndex, unsigned aiCount, const BSDismember::Blade& aP0)
{
    BSDismember::Blade* next = static_cast<BSDismember::Blade*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSDismember::Blade(aP0);
}
}   // namespace f4m_14283a6d0

// @f4 0x14283a830
namespace f4m_14283a830 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14283a830: construct the array allocator and base, then return it.
void* FUN_14283a830(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283a830

// @f4 0x14283a9a0
namespace f4m_14283a9a0 {
struct BSDismember_Blade;  // BSDismember::Blade
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14283a9a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSDismember_BladeArray::FUN_14283a9a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14283a9a0

// @f4 0x14283a9f0
namespace f4m_14283a9f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14283a4e0(void*, int);

void* FUN_14283a9f0(void* apArg1, int apArg2)
{
    FUN_14283a4e0(apArg1, apArg2);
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
}   // namespace f4m_14283a9f0

// @f4 0x14283aa50
namespace f4m_14283aa50 {
extern void FUN_14283a6d0(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeE0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xe0);
    if (index != UINT32_MAX) {
        FUN_14283a6d0(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_14283aa50

// @f4 0x14283aac0
namespace f4m_14283aac0 {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_BladeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 224  /* sizeof(BSDismember::Blade) */);
}
}   // namespace f4m_14283aac0

// @f4 0x14283ab00
namespace f4m_14283ab00 {
struct BSDismember_Blade;  // BSDismember::Blade

// BSTArray<BSDismember::Blade, BSTArrayHeapAllocator>
struct BSDismember_BladeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSDismember_BladeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14283ab00

// @f4 0x14283ab40
namespace f4m_14283ab40 {
extern char DAT_146723108;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14283ab40() const;
};

const void* BGSProcedureRangeExecState::FUN_14283ab40() const
{
    return &DAT_146723108;
}
}   // namespace f4m_14283ab40

// @f4 0x14283ab50
namespace f4m_14283ab50 {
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

// A point or a size in 2D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint2 {
    float x;
    float y;
};

// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// The settings a shader draws with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    BSShaderMaterial();

    virtual ~BSShaderMaterial();
    NiPoint2 texCoordOffset[2];
    NiPoint2 texCoordScale[2];
    int32_t hashKey;
    uint32_t uniqueCode;
};

// src: modding community (Buffout 4 PDB)
BSShaderMaterial::BSShaderMaterial() : hashKey(-1), uniqueCode(0)
{
    texCoordOffset[0].x = 0.0f;
    texCoordOffset[0].y = 0.0f;
    texCoordOffset[1].x = 0.0f;
    texCoordOffset[1].y = 0.0f;
    texCoordScale[0].x = 1.0f;
    texCoordScale[1].x = 1.0f;
    texCoordScale[0].y = 1.0f;
    texCoordScale[1].y = 1.0f;
}
}   // namespace f4m_14283ab50

// @f4 0x14283aba0
namespace f4m_14283aba0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143097a68[];
}

void FUN_14283aba0(void* self)
{
    *(void**)self = DAT_143097a68;
}
}   // namespace f4m_14283aba0

// @f4 0x14283ac80
namespace f4m_14283ac80 {
// src: PC_PDB_2019 0x14283ac80 (BSShaderMaterial::Create, BSShader/BSShaderMaterial.cpp): makes a new default material.

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();   // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();   // MemoryManager::Allocate

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: modding community (NiPoint2)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* p);

    BSShaderMaterial() : uiHashKey(0xffffffff), uiUniqueCode(0)
    {
        kTexCoordOffset[0].x = 0.0f;
        kTexCoordOffset[0].y = 0.0f;
        kTexCoordOffset[1].x = 0.0f;
        kTexCoordOffset[1].y = 0.0f;
        kTexCoordScale[0].x = 1.0f;
        kTexCoordScale[1].x = 1.0f;
        kTexCoordScale[0].y = 1.0f;
        kTexCoordScale[1].y = 1.0f;
    }

    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;

    NiPoint2 kTexCoordOffset[2];   // 0c
    NiPoint2 kTexCoordScale[2];    // 1c
    unsigned int uiHashKey;        // 2c
    unsigned int uiUniqueCode;     // 30
};

BSShaderMaterial* BSShaderMaterial::Create() const
{
    MemoryContextScope scope(0x1c);
    return new BSShaderMaterial;
}
}   // namespace f4m_14283ac80

// @f4 0x14283ad60
namespace f4m_14283ad60 {
struct RecordPayload
{
    uint32_t firstWordPair[2];
    uint32_t secondWordPair[2];
    uint32_t thirdWordPair[2];
    uint32_t fourthWordPair[2];
};

struct Record
{
    uint32_t header[3];
    RecordPayload payload;
};

void FUN_14283ad60(Record* destination, const Record& source)
{
    memcpy(destination->payload.firstWordPair, source.payload.firstWordPair, sizeof(source.payload.firstWordPair));
    memcpy(destination->payload.secondWordPair, source.payload.secondWordPair, sizeof(source.payload.secondWordPair));
    memcpy(destination->payload.thirdWordPair, source.payload.thirdWordPair, sizeof(source.payload.thirdWordPair));
    memcpy(destination->payload.fourthWordPair, source.payload.fourthWordPair, sizeof(source.payload.fourthWordPair));
}
}   // namespace f4m_14283ad60

// @f4 0x14283ad90
namespace f4m_14283ad90 {
class Object;
struct Localm28;

#pragma pack(push, 1)
class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual unsigned int V6();
	char pad08[0x4];
	unsigned __int64 uc;
	char pad14[0x8];
	unsigned __int64 u1c;
};
#pragma pack(pop)

struct Localm28
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

void FUN_141b107a0(void*, unsigned int, unsigned int);
void FUN_141b10740(void*, void*, unsigned int, unsigned int);

unsigned int FUN_14283ad90(Object* apThis, unsigned int auiArg1)
{
	Localm28 kLocalm28;
	kLocalm28.u10 = auiArg1;
	kLocalm28.u14 = 0;
	kLocalm28.u0 = apThis->uc;
	kLocalm28.u8 = apThis->u1c;
	unsigned int r0 = apThis->V6();
	unsigned int uiHash;
	FUN_141b107a0(&uiHash, r0, 0);
	unsigned int uiResult;
	FUN_141b10740(&uiResult, &kLocalm28, 0x18, uiHash);
	return uiResult;
}
}   // namespace f4m_14283ad90

// @f4 0x14283adf0
namespace f4m_14283adf0 {
extern void* DAT_146723120;

void* FUN_14283adf0()
{
    return DAT_146723120;
}
}   // namespace f4m_14283adf0

// @f4 0x14283ae00
namespace f4m_14283ae00 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    int m30; // +0x30
};

extern unsigned char DAT_143097a68[];
extern void* DAT_1459d96a0;
extern void* DAT_146723120;
void* FUN_14285fb00(void*, void*, int, int);

void FUN_14283ae00()
{
    StackObj20 tmp;
    if (DAT_146723120 == 0)
    {
        tmp.m8 = 0;
        tmp.m30 = 0;
        tmp.m10 = 0;
        tmp.m0 = DAT_143097a68;
        tmp.m18 = 0;
        tmp.m2c = 0xffffffff;
        tmp.m1c = 0x3f800000;
        tmp.m24 = 0x3f800000;
        tmp.m20 = 0x3f800000;
        tmp.m28 = 0x3f800000;
        DAT_146723120 = FUN_14285fb00(DAT_1459d96a0, &tmp, 0, 0);
    }
}
}   // namespace f4m_14283ae00

// @f4 0x14283ae80
namespace f4m_14283ae80 {
extern void* DAT_1459d96a0;
extern void* DAT_146723120;
void FUN_14285ffa0(void*, void*);

void FUN_14283ae80()
{
    FUN_14285ffa0(DAT_1459d96a0, DAT_146723120);
    DAT_146723120 = 0;
}
}   // namespace f4m_14283ae80

// @f4 0x14283aeb0
namespace f4m_14283aeb0 {
class BSShaderMaterial;

bool FUN_14283aeb0(const BSShaderMaterial*)
{
    return true;
}
}   // namespace f4m_14283aeb0

// @f4 0x14283aec0
namespace f4m_14283aec0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-24 handle for the object and value.
uint32_t FUN_14283aec0(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 24, value);
    return handle.value;
}
}   // namespace f4m_14283aec0

// @f4 0x14283aef0
namespace f4m_14283aef0 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x18-byte object, continuing from seed.
uint32_t FUN_14283aef0(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x18, seed);
    return result;
}
}   // namespace f4m_14283aef0

// @f4 0x14283af20
namespace f4m_14283af20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSShaderMaterial, vtable slot 0 is its scalar deleting destructor)
class BSShaderMaterial
{
public:
	virtual ~BSShaderMaterial() {}

	void* FUN_14283af20(unsigned int flags);
};

void* BSShaderMaterial::FUN_14283af20(unsigned int flags)
{
	this->BSShaderMaterial::~BSShaderMaterial();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14283af20

// @f4 0x14283afa0
namespace f4m_14283afa0 {
class BSShaderMaterial;

int FUN_14283afa0(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace f4m_14283afa0

// @f4 0x14283afb0
namespace f4m_14283afb0 {
class BSShaderMaterial;

int FUN_14283afb0(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace f4m_14283afb0

// @f4 0x14283afc0
namespace f4m_14283afc0 {
class BSShaderProperty;

class BSShaderMaterial {
public:
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* property);
};

// src: RTTI identifies the owner. The modding community documents this BSShaderMaterial slot.
void BSShaderMaterial::ReceiveValuesFromRootMaterial(BSShaderProperty* property)
{
}
}   // namespace f4m_14283afc0

// @f4 0x14283afd0
namespace f4m_14283afd0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_146723140;
extern char DAT_143097ad8[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1428dccb0(unsigned __int64, void*);
void FUN_1428dce00(unsigned __int64, unsigned __int64);

void FUN_14283afd0(unsigned __int64 auiArg0)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	unsigned __int64 v0;
	v0 = r1;
	if (r1)
	{
	unsigned __int64 r2 = FUN_1428dccb0(r1, DAT_143097ad8);
	v0 = r2;
	}
	DAT_146723140 = v0;
	FUN_1428dce00(v0, auiArg0);
}
}   // namespace f4m_14283afd0
