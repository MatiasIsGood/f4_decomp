// src/f4staging/f4blk_141f40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f401e0
namespace f4m_141f401e0 {
extern DWORD DAT_145b02960;

struct SimdFloat_141f401e0 {
    float v[4];                       
};

struct RayData_141f401e0 {
    SimdFloat_141f401e0 origin;       
    SimdFloat_141f401e0 direction;    
    SimdFloat_141f401e0 extra;        
};

struct LifoAllocator_141f401e0 {
    uint8_t unk00[0x10];              
    int32_t slabSize;                 
    uint8_t unk14[4];                 
    uint8_t* stackTop;                
    uint8_t* stackEnd;                
    void* lastBlock;                  
};

void* FUN_141506f20(LifoAllocator_141f401e0* allocator, int32_t size);
void FUN_141507190(LifoAllocator_141f401e0* allocator, void* ptr, int32_t size);

struct QueryStack_141f401e0 {
    void* base;                       
    uint32_t count;                   
    int32_t flags;                    
    void* current;                    
    int32_t capacity;                 
};

struct WrappedQuery_141f401e0 {
    void* callback;                   
    uint8_t unk08[8];                 
    RayData_141f401e0 ray;            
    int32_t result;                   
};

void FUN_141f41420(void* tree, QueryStack_141f401e0* stack, WrappedQuery_141f401e0* query);

struct VTable_141f401e0 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void (*unk20)(void* self, void* buffer, int32_t byteCount); 
};

struct HitProcessor_141f401e0 {
    VTable_141f401e0* vtable;         
};

extern uint32_t DAT_14382a4d0;

SimdFloat_141f401e0* FUN_141f401e0(SimdFloat_141f401e0* output, void* tree,
                                   const RayData_141f401e0* ray, void* callback)
{
    QueryStack_141f401e0 stack;
    WrappedQuery_141f401e0 query;

    query.callback = callback;
    query.result = -1;
    stack.flags = 0x80000000;
    _mm_store_ps(query.ray.origin.v, _mm_load_ps(ray->origin.v));
    _mm_store_ps(query.ray.direction.v, _mm_load_ps(ray->direction.v));
    stack.base = 0;
    stack.count = 0;
    stack.capacity = 0x40;
    _mm_store_ps(query.ray.extra.v, _mm_load_ps(ray->extra.v));

    LifoAllocator_141f401e0* allocator =
        (LifoAllocator_141f401e0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&DAT_145b02960)));
    uint8_t* top = allocator->stackTop;
    uint8_t* newTop = top + 0xc00;
    if (allocator->slabSize < 0xc00 || newTop > allocator->stackEnd)
        top = (uint8_t*)FUN_141506f20(allocator, 0xc00);
    else
        allocator->stackTop = newTop;
    stack.base = top;
    stack.current = top;
    stack.flags = 0x80000040;

    FUN_141f41420(tree, &stack, &query);

    uint32_t count = stack.count;
    void* current = stack.current;
    if (current == stack.base)
        count = 0;
    stack.count = count;

    int32_t freeSize = (stack.capacity * 48 + 127) & ~127;
    LifoAllocator_141f401e0* allocator2 =
        (LifoAllocator_141f401e0*)TlsGetValue((*reinterpret_cast<uint32_t*>(&DAT_145b02960)));
    int32_t alignedSize = (freeSize + 15) & ~15;
    if (freeSize <= allocator2->slabSize &&
        (uint8_t*)current + alignedSize == allocator2->stackTop &&
        allocator2->lastBlock != current)
        allocator2->stackTop = (uint8_t*)current;
    else
        FUN_141507190(allocator2, current, alignedSize);

    int32_t flags = stack.flags;
    stack.count = 0;
    if (flags >= 0) {
        int32_t index = flags & 0x3fffffff;
        (*reinterpret_cast<HitProcessor_141f401e0*>(&DAT_14382a4d0)).vtable->unk20(reinterpret_cast<HitProcessor_141f401e0*>(&DAT_14382a4d0), stack.base, index * 48);
    }

    __m128 d = _mm_load_ps(query.ray.direction.v);
    _mm_store_ps(output->v, _mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 3, 3, 3)));
    return output;
}
}   // namespace f4m_141f401e0

// @f4 0x141f40360
namespace f4m_141f40360 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to, Query& query,
                                 const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f40360
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = from;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    return rayCast(tree, ray, query);
}

template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdStaticTree::DefaultTreeStorage6, WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >(
    const hkcdStaticTree::DefaultTreeStorage6&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>&, const hkSimdFloat32&);
}   // namespace f4m_141f40360

// @f4 0x141f40450
namespace f4m_141f40450 {
struct hkMemoryAllocator_141f40450 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_141f418f0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141f40450 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141f40450 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f40450 {
    Elem_141f40450* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f40450* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f40450(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f40450* lifo = static_cast<hkLifoAllocator_141f40450*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f40450))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f40450* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f40450*>(cur);
        } else {
            mem = static_cast<Elem_141f40450*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f40450() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f40450* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f40450))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f40450* lifo = static_cast<hkLifoAllocator_141f40450*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f40450*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f40450)));
        }
    }
};

struct Ray_141f40450 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct hkSimdFloat32_141f40450 {
    __m128 m_real;
};

struct Wrapper_141f40450 {
    void* collector;
    uint64_t pad08;
    Ray_141f40450 ray;
    __m128 v3;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: reasoned name
hkSimdFloat32_141f40450 hkcdTreeQueries_rayCast_141f40450(const void* tree, const Ray_141f40450& ray, const __m128& v3, void* collector) {
    Wrapper_141f40450 w;
    w.collector = collector;
    w.ray = ray;
    w.v3 = v3;
    w.pad50 = 0xffffffffu;
    {
        hkLocalArray_141f40450 stack(0x40);
        FUN_141f418f0(tree, &stack, &w);
    }
    hkSimdFloat32_141f40450 res;
    res.m_real = _mm_shuffle_ps(w.ray.v1, w.ray.v1, _MM_SHUFFLE(3, 3, 3, 3));
    return res;
}
}   // namespace f4m_141f40450

// @f4 0x141f405e0
namespace f4m_141f405e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f405e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f405e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f405e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f405e0 { uint8_t data[48]; };

struct DynamicStack_141f405e0 {
    Slot_141f405e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f405e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f405e0(int32_t cap);
    __forceinline ~DynamicStack_141f405e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f405e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f405e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f405e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f405e0(hkLifoAllocator_141f405e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f405e0(hkLifoAllocator_141f405e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f405e0::DynamicStack_141f405e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f405e0* alloc = (hkLifoAllocator_141f405e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f405e0) + 0x7f) & ~0x7f;
    Slot_141f405e0* p = (Slot_141f405e0*)FastBlockAlloc_141f405e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f405e0::~DynamicStack_141f405e0() {
    Slot_141f405e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f405e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f405e0* alloc = (hkLifoAllocator_141f405e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f405e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f405e0));
    }
}

extern "C" void FUN_141f40970(const void* tree, DynamicStack_141f405e0& stack, void* query);

// src: PC_PDB_2019 0x141f405e0
void unary_141f405e0(const void* tree, void* query) {
    DynamicStack_141f405e0 stack(64);
    FUN_141f40970(tree, stack, query);
}
}   // namespace f4m_141f405e0

// @f4 0x141f40710
namespace f4m_141f40710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f40710 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f40710 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f40710*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f40710 { uint8_t data[48]; };

struct DynamicStack_141f40710 {
    Slot_141f40710* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f40710* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f40710(int32_t cap);
    __forceinline ~DynamicStack_141f40710();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f40710 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f40710* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f40710* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f40710(hkLifoAllocator_141f40710* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f40710(hkLifoAllocator_141f40710* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f40710::DynamicStack_141f40710(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f40710* alloc = (hkLifoAllocator_141f40710*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f40710) + 0x7f) & ~0x7f;
    Slot_141f40710* p = (Slot_141f40710*)FastBlockAlloc_141f40710(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f40710::~DynamicStack_141f40710() {
    Slot_141f40710* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f40710) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f40710* alloc = (hkLifoAllocator_141f40710*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f40710(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f40710));
    }
}

extern "C" void FUN_141f40c90(const void* tree, DynamicStack_141f40710& stack, void* query);

// src: PC_PDB_2019 0x141f40710
void unary_141f40710(const void* tree, void* query) {
    DynamicStack_141f40710 stack(64);
    FUN_141f40c90(tree, stack, query);
}
}   // namespace f4m_141f40710

// @f4 0x141f40840
namespace f4m_141f40840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f40840 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f40840 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f40840*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f40840 { uint8_t data[48]; };

struct DynamicStack_141f40840 {
    Slot_141f40840* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f40840* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f40840(int32_t cap);
    __forceinline ~DynamicStack_141f40840();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f40840 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f40840* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f40840* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f40840(hkLifoAllocator_141f40840* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f40840(hkLifoAllocator_141f40840* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f40840::DynamicStack_141f40840(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f40840* alloc = (hkLifoAllocator_141f40840*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f40840) + 0x7f) & ~0x7f;
    Slot_141f40840* p = (Slot_141f40840*)FastBlockAlloc_141f40840(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f40840::~DynamicStack_141f40840() {
    Slot_141f40840* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f40840) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f40840* alloc = (hkLifoAllocator_141f40840*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f40840(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f40840));
    }
}

extern "C" void FUN_141f40fc0(const void* tree, DynamicStack_141f40840& stack, void* query);

// src: PC_PDB_2019 0x141f40840
void unary_141f40840(const void* tree, void* query) {
    DynamicStack_141f40840 stack(64);
    FUN_141f40fc0(tree, stack, query);
}
}   // namespace f4m_141f40840
