// src/f4staging/f4blk_141800000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141809380
namespace f4m_141809380 {
// src: PC_PDB_2019 0x141809380
hkSimdFloat32 FUN_141809380(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_141809380

// @f4 0x1418094c0
namespace f4m_1418094c0 {
struct Context_1418094c0;

struct Range_1418094c0
{
    __m128 start;
    __m128 end;
};

struct PointArray_1418094c0
{
    __m128* data;
    int32_t count;
    int32_t capacityFlags;
};

extern "C"
{
    extern __m128 DAT_143828480;
    extern uint8_t DAT_14382a4d0;
}

void FUN_141947ba0(Context_1418094c0* context, Range_1418094c0* range);
void FUN_141892040(void* generator, __m128* out);
void FUN_14194aa10(Context_1418094c0* context, __m128* out1, const __m128* point, __m128* out2, __m128* mask);
void FUN_1414d7200(void* allocator, PointArray_1418094c0* array, uint32_t itemSize);

// src: PC_PDB_2019 0x1418094c0
bool generateRandomDistribution(Context_1418094c0* context, int32_t count, PointArray_1418094c0* array, void* generator)
{
    Range_1418094c0 range;
    __m128 out1;
    __m128 out2;
    __m128 mask;
    __m128 sample;

    FUN_141947ba0(context, &range);

    __m128 start = _mm_load_ps(reinterpret_cast<const float*>(&range.start));
    __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&range.end)), start);

    int32_t failures = 0;
    const int32_t maxFailures = count * 8;

    while (count != 0)
    {
        sample = _mm_setzero_ps();
        FUN_141892040(generator, &sample);

        sample = _mm_add_ps(_mm_mul_ps(sample, delta), start);

        FUN_14194aa10(context, &out1, &sample, &out2, &mask);

        if (_mm_movemask_ps(mask) != 0)
        {
            int32_t capacity = array->capacityFlags & 0x3fffffff;
            __m128 current = sample;
            __m128 unpacked = _mm_unpackhi_ps(current, DAT_143828480);
            current = _mm_shuffle_ps(current, unpacked, 0xc4);
            sample = current;

            if (array->count == capacity)
                FUN_1414d7200(&DAT_14382a4d0, array, 16);

            _mm_store_ps((float*)((char*)array->data + (uint64_t)array->count * 16), sample);
            ++array->count;
            failures = 0;
            --count;
        }
        else
        {
            if (++failures > maxFailures)
                break;
        }
    }

    return count == 0;
}
}   // namespace f4m_1418094c0

// @f4 0x141809690
namespace f4m_141809690 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141809690 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141809690 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141809690*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141809690;

struct DynamicStack_141809690 {
    Slot_141809690* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141809690* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141809690(int32_t cap);
    __forceinline ~DynamicStack_141809690();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141809690 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141809690* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141809690* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141809690(hkLifoAllocator_141809690* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141809690(hkLifoAllocator_141809690* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141809690::DynamicStack_141809690(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141809690* alloc = (hkLifoAllocator_141809690*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141809690) + 0x7f) & ~0x7f;
    Slot_141809690* p = (Slot_141809690*)FastBlockAlloc_141809690(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141809690::~DynamicStack_141809690() {
    Slot_141809690* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141809690) + 0x7f) & ~0x7f;
    hkLifoAllocator_141809690* alloc = (hkLifoAllocator_141809690*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141809690(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141809690));
    }
}

struct hkAabb_141809690 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141809690 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141809690 aabb;
};

extern "C" void FUN_14180b420(const void* tree, DynamicStack_141809690& stack, AabbEarlyExitWrap_141809690& wrap);

// src: PC_PDB_2019 0x141809690
void aabbOverlapsWithEarlyExit_141809690(const void* tree, const hkAabb_141809690& aabb, void* query) {
    AabbEarlyExitWrap_141809690 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141809690 stack(64);
    FUN_14180b420(tree, stack, wrap);
}
}   // namespace f4m_141809690

// @f4 0x141809c90
namespace f4m_141809c90 {
struct hkMemoryAllocator_141809c90 {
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
void __fastcall FUN_14180b920(const void* tree, void* stack, void* wrapper);
}

struct Elem_141809c90 {
    uint8_t raw[8];
};

struct hkLifoAllocator_141809c90 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141809c90 {
    Elem_141809c90* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141809c90* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141809c90(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141809c90* lifo = static_cast<hkLifoAllocator_141809c90*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141809c90))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141809c90* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141809c90*>(cur);
        } else {
            mem = static_cast<Elem_141809c90*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141809c90() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141809c90* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141809c90))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141809c90* lifo = static_cast<hkLifoAllocator_141809c90*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141809c90*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141809c90)));
        }
    }
};

struct Simd_141809c90 {
    __m128 v;
};

struct Wrapper_141809c90 {
    void* collector;
    uint64_t pad08;
    __m128 point;
    Simd_141809c90 maxDist;
    uint32_t pad30;
};

// Allocates a LIFO-backed traversal stack and runs a closest-point tree query.
// src: PC_PDB_2019 0x141809c90
Simd_141809c90 hkcdTreeQueries_closest_141809c90(const void* tree, const __m128& point, void* collector, const __m128& maxDist) {
    Wrapper_141809c90 w;
    w.collector = collector;
    w.point = point;
    w.maxDist.v = maxDist;
    w.pad30 = 0;
    {
        hkLocalArray_141809c90 stack(0x40);
        FUN_14180b920(tree, &stack, &w);
    }
    return w.maxDist;
}
}   // namespace f4m_141809c90

// @f4 0x141809e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141809e00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkcdDynamicTree {
template<class T> struct CodecRaw {hkAabb m_aabb;T m_parent,m_children[2];};
struct CodecRawUint:CodecRaw<hkUint32>{};
struct DynamicStorage32 {hkArray<CodecRawUint> m_nodes;};
template<class Storage> struct Tree:Storage {
 __forceinline hkUint32 getNext(hkUint32 node,hkUint32 root)const {
  if(!node)return 0;
  hkUint32 child=this->m_nodes.begin()[node].m_children[0];
  if(child)return child;
  hkUint32 parent=this->m_nodes.begin()[node].m_parent;
  hkUint32 previous=node;
  while(parent!=root && this->m_nodes.begin()[parent].m_children[1]==previous){
   previous=parent;parent=this->m_nodes.begin()[parent].m_parent;
  }
  hkUint32 sibling=parent?this->m_nodes.begin()[parent].m_children[1]:previous;
  if(parent==root && sibling==previous)return 0;
  return sibling;
 }
 __forceinline void collectLeaves(hkUint32 node,hkArray<hkUint32>& data)const {
  if(node){
   hkUint32 child=this->m_nodes.begin()[node].m_children[0];
   if(child){
    do {
     if(!this->m_nodes.begin()[child].m_children[0])data.pushBack(child);
     child=getNext(child,node);
    }while(child);
   }else data.pushBack(node);
  }
 }
 template<class T> void collectLeavesData(hkUint32 node,hkArray<T>& data)const;
};
// src: PC_PDB_2019 0x141809e00
template<> template<>
void Tree<DynamicStorage32>::collectLeavesData<int>(hkUint32 node,hkArray<int>& data)const {
 int first=data.getSize();
 collectLeaves(node,reinterpret_cast<hkArray<hkUint32>&>(data));
 for(int i=first;i<data.getSize();++i)data[i]=this->m_nodes.begin()[hkUint32(data[i])].m_children[1];
}// src: PC_PDB_2019 0x141809e00

}





}   // namespace f4m_141809e00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
