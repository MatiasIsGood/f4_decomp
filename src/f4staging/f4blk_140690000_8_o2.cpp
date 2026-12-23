// src/f4staging/f4blk_140690000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x140698010
namespace f4m_140698010 {
// src: PC_PDB_2019 0x140698010 (declaration types; members are read and written at byte offsets)

void FUN_1406968e0(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float);
void FUN_141ba3c40(uint8_t*, uint8_t*);

struct Acce0_uint64_t_140698010 {
    uint8_t pad[0xe0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void FUN_140698010(uint8_t* self, uint8_t* a1)
{
    uint64_t l28[4];
    uint64_t v0;
    uint64_t t0;
    if (((uint64_t)a1 != (uint64_t)0)) {
            v0 = (*(uint64_t*)(a1 + 0x110) != (uint64_t)0) ? ((const Acce0_uint64_t_140698010*)(*(uint64_t*)(a1 + 0x110)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x108);
            if ((t0 != (uint64_t)0)) {
                *(float*)(a1 + 0x1cc) = (*(float*)(a1 + 0x1cc) + *(float*)(self));
                FUN_1406968e0(a1, (uint8_t*)(v0 + (uint64_t)0xd8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20), *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10) + 0x78));
                *(uint64_t*)(a1 + 0x108) = (*(uint64_t*)(a1 + 0x108) | (uint64_t)0x10);
                *(float*)((uint8_t*)l28) = 0.0f;
                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
                *(uint64_t*)((uint8_t*)l28 + 0x14) = (uint64_t)0;
                *(uint32_t*)((uint8_t*)l28 + 0x10) = 0x200;
                FUN_141ba3c40(a1, ((uint8_t*)l28));
                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) + 1);
            }
        }
    }
}
}   // namespace f4m_140698010

// @f4 0x140698150
namespace f4m_140698150 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140698150(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140698150

// @f4 0x1406981c0
namespace f4m_1406981c0 {
struct NiCullingProcess;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141bc4a40(NiCullingProcess* process);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NiCullingProcess* FUN_1406981c0(NiCullingProcess* process, uint32_t deletionFlags)
{
    FUN_141bc4a40(process);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, process, false);
    }
    return process;
}
}   // namespace f4m_1406981c0

// @f4 0x140698230
namespace f4m_140698230 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140698230(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140698230

// @f4 0x140698290
namespace f4m_140698290 {
// Row data of a 3x3 rotation matrix, stored as three 16-byte rows.  src: PC_PDB_2019 layout
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&other.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&other.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&other.m_pEntry[2].x));
    }
};

// Private array template until the shared BSTArray lands.  src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aValue);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140698290
template <>
uint32_t BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(const NiMatrix3& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t count = capacity;
    uint32_t index = BSTArrayBase::AddUninitialized(functor, count, sizeof(NiMatrix3));
    if (index != 0xFFFFFFFF) {
        new (&(*this)[index]) NiMatrix3(aValue);
    }
    return index;
}
}   // namespace f4m_140698290

// @f4 0x140698320
namespace f4m_140698320 {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTreeNode*));
}
}   // namespace f4m_140698320

// @f4 0x140698360
namespace f4m_140698360 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLeafAnimNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_140698360

// @f4 0x1406983a0
namespace f4m_1406983a0 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTreeNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_1406983a0

// @f4 0x1406983e0
namespace f4m_1406983e0 {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiMatrix3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NiMatrix3) */);
}
}   // namespace f4m_1406983e0

// @f4 0x140698420
namespace f4m_140698420 {
extern void (*DAT_142c17140)(void);

void FUN_140698420(void)
{
    DAT_142c17140();
    return;
}
}   // namespace f4m_140698420

// @f4 0x140698430
namespace f4m_140698430 {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140698430

// @f4 0x140698460
namespace f4m_140698460 {
struct RefBase_140698460 {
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

struct Elem8_140698460 {
    RefBase_140698460* obj;
};
struct Elem16_140698460 {
    RefBase_140698460* obj;
    uint64_t unk08;
};

struct ScrapArr_140698460 {
    Elem8_140698460* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140698460(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140698460::FUN_140698460(bool freeMem) {
    Elem8_140698460* p = data;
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
}   // namespace f4m_140698460

// @f4 0x1406984e0
namespace f4m_1406984e0 {
struct RefBase_1406984e0 {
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

struct Elem8_1406984e0 {
    RefBase_1406984e0* obj;
};
struct Elem16_1406984e0 {
    RefBase_1406984e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1406984e0 {
    Elem8_1406984e0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1406984e0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1406984e0::FUN_1406984e0(bool freeMem) {
    Elem8_1406984e0* p = data;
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
}   // namespace f4m_1406984e0

// @f4 0x140698580
namespace f4m_140698580 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140698580(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_140698580

// @f4 0x1406985d0
namespace f4m_1406985d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406985d0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1406985d0

// @f4 0x140698620
namespace f4m_140698620 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern float DAT_143845854;
unsigned __int64 FUN_141b158f0();

float FUN_140698620(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b158f0();
	return (float)((__int64)(r0 - apThis->u0)) * DAT_143845854;
}
}   // namespace f4m_140698620

// @f4 0x140698690
namespace f4m_140698690 {
extern void* DAT_146732c90;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x146732c90.
void* FUN_140698690()
{
    return &DAT_146732c90;
}
}   // namespace f4m_140698690

// @f4 0x1406986a0
namespace f4m_1406986a0 {
struct Obj {
    char m_pad[0x110];
    int m_value;
};

int FUN_1406986a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1406986a0

// @f4 0x1406986b0
namespace f4m_1406986b0 {
// src: Havok hkVector4
struct hkVector4_1406986b0
{
    __m128 quad;
};

// Reasoned: an object with four floats at 0xa0 (not 16-byte aligned).
struct FUN_1406986b0_Object
{
    uint8_t unk00[0xa0];
    float   values[4]; // 0xa0
};

void FUN_1406986b0(hkVector4_1406986b0& out, const FUN_1406986b0_Object& object)
{
    out.quad = _mm_loadu_ps(object.values);
}
}   // namespace f4m_1406986b0

// @f4 0x1406986c0
namespace f4m_1406986c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1406986c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1406986c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 64);
}
}   // namespace f4m_1406986c0

// @f4 0x140698700
namespace f4m_140698700 {
extern const void* const DAT_142c4a948[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {DAT_142c4a948, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x40) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140698700

// @f4 0x140698760
namespace f4m_140698760 {
class BSFadeNodeCuller;

int FUN_140698760(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698760

// @f4 0x140698770
namespace f4m_140698770 {
class BSFadeNodeCuller;

int FUN_140698770(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698770

// @f4 0x140698780
namespace f4m_140698780 {
class BSFadeNodeCuller;

int FUN_140698780(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698780

// @f4 0x140698790
namespace f4m_140698790 {
class BSFadeNodeCuller;

int FUN_140698790(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698790

// @f4 0x1406987a0
namespace f4m_1406987a0 {
class BSFadeNodeCuller;

int FUN_1406987a0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987a0

// @f4 0x1406987b0
namespace f4m_1406987b0 {
class BSFadeNodeCuller;

int FUN_1406987b0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987b0

// @f4 0x1406987c0
namespace f4m_1406987c0 {
class BSFadeNodeCuller;

int FUN_1406987c0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987c0

// @f4 0x1406987d0
namespace f4m_1406987d0 {
class BSFadeNodeCuller;

int FUN_1406987d0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987d0

// @f4 0x1406987e0
namespace f4m_1406987e0 {
class BSFadeNodeCuller;

int FUN_1406987e0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987e0

// @f4 0x1406987f0
namespace f4m_1406987f0 {
class BSFadeNodeCuller;

int FUN_1406987f0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406987f0

// @f4 0x140698800
namespace f4m_140698800 {
class BSFadeNodeCuller;

int FUN_140698800(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698800

// @f4 0x140698810
namespace f4m_140698810 {
class BSFadeNodeCuller;

int FUN_140698810(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698810

// @f4 0x140698820
namespace f4m_140698820 {
class BSFadeNodeCuller;

int FUN_140698820(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698820

// @f4 0x140698830
namespace f4m_140698830 {
class BSFadeNodeCuller;

int FUN_140698830(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698830

// @f4 0x140698840
namespace f4m_140698840 {
class BSFadeNodeCuller;

int FUN_140698840(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698840

// @f4 0x140698850
namespace f4m_140698850 {
class BSFadeNodeCuller;

int FUN_140698850(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698850

// @f4 0x140698860
namespace f4m_140698860 {
class BSFadeNodeCuller;

int FUN_140698860(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698860

// @f4 0x140698870
namespace f4m_140698870 {
class BSFadeNodeCuller;

int FUN_140698870(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698870

// @f4 0x140698880
namespace f4m_140698880 {
class BSFadeNodeCuller;

int FUN_140698880(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698880

// @f4 0x140698890
namespace f4m_140698890 {
class BSFadeNodeCuller;

int FUN_140698890(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_140698890

// @f4 0x1406988a0
namespace f4m_1406988a0 {
class BSFadeNodeCuller;

int FUN_1406988a0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988a0

// @f4 0x1406988b0
namespace f4m_1406988b0 {
class BSFadeNodeCuller;

int FUN_1406988b0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988b0

// @f4 0x1406988c0
namespace f4m_1406988c0 {
class BSFadeNodeCuller;

int FUN_1406988c0(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace f4m_1406988c0

// @f4 0x1406988d0
namespace f4m_1406988d0 {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLeafAnimNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace f4m_1406988d0

// @f4 0x140698900
namespace f4m_140698900 {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTreeNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace f4m_140698900

// @f4 0x1406989d0
namespace f4m_1406989d0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSLeafAnimNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1406989d0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLeafAnimNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLeafAnimNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLeafAnimNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLeafAnimNode>));
        size -= count;
    }
}
}   // namespace f4m_1406989d0

// @f4 0x140698ab0
namespace f4m_140698ab0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTreeNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140698ab0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTreeNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTreeNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTreeNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTreeNode>));
        size -= count;
    }
}
}   // namespace f4m_140698ab0

// @f4 0x140698e50
namespace f4m_140698e50 {
// src: PC_PDB_2019 0x140698e50
// DirectX::XMVectorSinCosEst reduces to [-pi, pi], folds to [-pi/2, pi/2],
// then evaluates the 7/6-degree minimax sine and cosine polynomials.

namespace {
__declspec(align(16)) struct Vec4F { union { float f[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
__declspec(align(16)) struct Vec4I { union { int i[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
}
extern const Vec4F DAT_142cebcc0;
extern const Vec4I DAT_142cebcb0;
extern const Vec4F DAT_142c48f60;
extern const Vec4F DAT_142cebca0;
extern const Vec4I DAT_142cebc90;
extern const Vec4F DAT_143734300;
extern const Vec4F DAT_1437342f0;
extern const Vec4F DAT_1437342e0;
extern const Vec4F DAT_1437342d0;
extern const Vec4F DAT_142cebc70;
extern const Vec4F DAT_142cebc80;

inline __m128 Round(__m128 V)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DAT_142cebcb0);
    vTest = _mm_cmplt_epi32(vTest, DAT_142cebcc0);
    __m128i vInt = _mm_cvtps_epi32(V);
    __m128 vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult, _mm_castsi128_ps(vTest));
    vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
    return _mm_or_ps(vResult, _mm_castsi128_ps(vTest));
}
inline __m128 ModAngles(__m128 Angles)
{
    __m128 vResult = _mm_mul_ps(Angles, DAT_143734300);
    vResult = Round(vResult);
    vResult = _mm_mul_ps(vResult, DAT_1437342f0);
    return _mm_sub_ps(Angles, vResult);
}
namespace DirectX {
void XMVectorSinCosEst(__m128* pSin, __m128* pCos, const __m128& V)
{
    __m128 x = ModAngles(V);
    __m128 sign = _mm_and_ps(x, (__m128)DAT_142cebc90);
    __m128 c = _mm_or_ps(DAT_1437342e0, sign);
    __m128 absx = _mm_andnot_ps(sign, x);
    __m128 rflx = _mm_sub_ps(c, x);
    __m128 comp = _mm_cmple_ps(absx, DAT_1437342d0);
    __m128 select0 = _mm_and_ps(comp, x);
    __m128 select1 = _mm_andnot_ps(comp, rflx);
    x = _mm_or_ps(select0, select1);
    select0 = _mm_and_ps(comp, DAT_142c48f60);
    select1 = _mm_andnot_ps(comp, DAT_142cebca0);
    sign = _mm_or_ps(select0, select1);
    __m128 x2 = _mm_mul_ps(x, x);
    const __m128 SEC = DAT_142cebc70;
    __m128 k = _mm_shuffle_ps(SEC, SEC, 0xff);
    __m128 r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DAT_142c48f60); r = _mm_mul_ps(r, x); *pSin = r;
    const __m128 CEC = DAT_142cebc80;
    k = _mm_shuffle_ps(CEC, CEC, 0xff); r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DAT_142c48f60); r = _mm_mul_ps(r, sign); *pCos = r;
}
}
}   // namespace f4m_140698e50
