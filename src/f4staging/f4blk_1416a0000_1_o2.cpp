// src/f4staging/f4blk_1416a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <xmmintrin.h>
#include <limits.h>

// @f4 0x1416a1090
namespace f4m_1416a1090 {
extern const hkReal DAT_142c4caf0;
extern const hkReal DAT_142c4b194;

hkSimdReal FUN_1416a0700(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes);
void FUN_1416a0900(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                  hkSimdRealParameter FDstep, hkVector4* gradient);
void FUN_1416a0b80(const hkMatrix3& axes, const hkVector4* gradient, hkSimdRealParameter stepSize,
                  hkMatrix3& axesOut);
hkSimdReal FUN_1416a0d20(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                       hkSimdRealParameter stepSize, const hkVector4* gradient, int maxIter);

// src: PC_PDB_2019 0x1416a1090
hkSimdReal doSteepestDescent(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axesIn,
                            hkMatrix3& axesOut, int maxIter)
{
    hkSimdReal stepSize;
    hkSimdReal FDstep;
    const hkReal finiteDifferenceStep = DAT_142c4caf0;
    FDstep.setFromFloat(finiteDifferenceStep);
    const hkReal initialStep = DAT_142c4b194;
    stepSize.setFromFloat(initialStep);
    hkSimdReal volume = FUN_1416a0700(vertexArray, numVertices, striding, axesIn);
    axesOut = axesIn;

    hkVector4 gradient[2];
    for (int iteration = 0; iteration < maxIter; ++iteration)
    {
        const hkMatrix3 previousAxes = axesOut;
        FUN_1416a0900(vertexArray, numVertices, striding, axesOut, FDstep, gradient);

        stepSize = FUN_1416a0d20(vertexArray, numVertices, striding, axesOut, stepSize, gradient, maxIter);
        const hkSimdReal acceptedStep = stepSize;
        if (acceptedStep.isLessZero())
            break;

        FUN_1416a0b80(axesOut, gradient, stepSize, axesOut);
        const hkSimdReal previousVolume = volume;
        volume = FUN_1416a0700(vertexArray, numVertices, striding, axesOut);
        if (previousVolume.isLess(volume))
        {
            volume = previousVolume;
            axesOut = previousAxes;
            break;
        }
        if (acceptedStep.isLess(hkSimdReal::fromFloat(10.0f * FLT_EPSILON)))
            break;
    }

    return volume;
}
}   // namespace f4m_1416a1090

// @f4 0x1416a12c0
namespace f4m_1416a12c0 {
// Common/Base/Types/Geometry/Sphere/hkSphere.h: a center, with the radius in w.
class hkSphere {
public:
    hkSphere() {}
    hkSphere(const hkVector4& pt, hkReal radius) { m_pos = pt; m_pos(3) = radius; }

    hkVector4 m_pos;
};

extern const hkSimdReal DAT_145b02f20;   // radius tolerance added to the result

namespace {

// Welzl's minimum bounding sphere search over a point set.
struct MinBoundingSphereFinder {
    // The sphere through up to four support points: center in xyz, squared radius in w. Only m_sphere is read
    // here; the other members are sized from the 0xb0 stride of m_simplex.
    struct SimplexBoundingSphere {
        hkVector4 m_sphere;
        hkVector4 m_support[4];
        hkVector4 m_basis[4];
        hkVector4 m_scratch;
        int m_numSupport;
    };

    void FindRecurse(hkVector4f* points, int numPoints, int numSupport);
    hkSphere Find();

    hkVector4f* m_points;
    int m_numPoints;
    int m_current;
    SimplexBoundingSphere m_simplex[5];
};

// src: PC_PDB_2019 0x1416a12c0
// The smallest sphere around the points, its radius widened by the tolerance; an empty set gives radius -1.
hkSphere MinBoundingSphereFinder::Find()
{
    hkSphere result;
    if (m_numPoints > 0) {
        FindRecurse(m_points, m_numPoints, 0);
        const hkVector4& sphere = m_simplex[m_current].m_sphere;
        hkSimdReal radius = sphere.getComponent<3>().sqrt() + DAT_145b02f20;
        result.m_pos.setXYZ_W(sphere, radius);
    } else {
        result.m_pos.setZero();
        result.m_pos(3) = -1.0f;
    }
    return result;
}

}
}   // namespace f4m_1416a12c0

// @f4 0x1416a1b50
namespace f4m_1416a1b50 {
extern hkSimdFloat32 DAT_143828660;

namespace {
struct MinBoundingSphereFinder {
    struct SimplexBoundingSphere {
        hkVector4f m_center;
        hkVector4f unk10;
        hkSimdFloat32 m_radiusSq;

        int GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const;
    };
};

// src: PC_PDB_2019 0x1416a1b50
int MinBoundingSphereFinder::SimplexBoundingSphere::GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const
{
    hkSimdFloat32 best = DAT_143828660;
    int result = -1;
    for (int i = 0; i < verts.getSize(); i++) {
        hkVector4f d;
        d.setSub(verts[i], m_center);
        hkSimdFloat32 distSq = d.lengthSquared<3>();
        if (distSq.isGreaterEqual(m_radiusSq)) {
            hkSimdFloat32 score = verts[i].dot<3>(orientation);
            if (score.isLess(best)) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1416a1b50

// @f4 0x1416a1c30
namespace f4m_1416a1c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ThreadContext_1416a1c30 {
    char unk00[0x58];
    void* allocator;  // 58
};

void* FUN_1414ae960(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 16-byte items with the alignment from this thread allocator. Name unknown.
void* FUN_1416a1c30(unsigned int alignment, unsigned int count)
{
    ThreadContext_1416a1c30* context = static_cast<ThreadContext_1416a1c30*>(TlsGetValue(DAT_145b02960));
    return FUN_1414ae960(context->allocator, count << 4, alignment);
}
}   // namespace f4m_1416a1c30

// @f4 0x1416a1c70
namespace f4m_1416a1c70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414ae9c0(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_1416a1c70(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414ae9c0(r->m_heap, p);
}
}   // namespace f4m_1416a1c70

// @f4 0x1416a1ca0
namespace f4m_1416a1ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* FUN_1416a1ca0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_1416a1ca0

// @f4 0x1416a1cf0
namespace f4m_1416a1cf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long DAT_145b02960;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

// src: reasoned name
struct Entry16 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void FUN_1416a1cf0(Entry16* block, int count)
{
    int size = (count * (int)sizeof(Entry16) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        FUN_141507190(heap, block, aligned);
}
}   // namespace f4m_1416a1cf0

// @f4 0x1416a1e50
namespace f4m_1416a1e50 {
// Reference: saved FNV Havok typed array allocation/copy helper; target initializes an inline four-element buffer before copying.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator DAT_14382a4d0;
struct SmallArray_FUN_1416a1e50 {__m128* data;int count,capacity;__m128 inlineData[4];SmallArray_FUN_1416a1e50(const SmallArray_FUN_1416a1e50&);};
SmallArray_FUN_1416a1e50::SmallArray_FUN_1416a1e50(const SmallArray_FUN_1416a1e50& other):data(inlineData),count(0),capacity(0x80000004){if(other.count>4){int n=other.count;data=DAT_14382a4d0.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];}
}   // namespace f4m_1416a1e50

// @f4 0x1416a1f10
namespace f4m_1416a1f10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

struct StackAllocator
{
    void* vtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

void* FUN_141506f20(StackAllocator* allocator, int32_t bytes);

struct ScratchEntry
{
    uint64_t first;
    uint64_t second;
};

inline void* AllocateStackEntries(int32_t count)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t bytes = (count * static_cast<int32_t>(sizeof(ScratchEntry)) + 127) & ~127;
    char* start = allocator->cursor;
    char* end = start + bytes;
    if (bytes > allocator->slabSize || end > allocator->end)
        return FUN_141506f20(allocator, bytes);
    allocator->cursor = end;
    return start;
}

struct ScratchArray
{
    ScratchEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;
    ScratchEntry* localStorage;
    int32_t localCapacity;

    ScratchArray* FUN_1416a1f10(int32_t capacity);
};

ScratchArray* ScratchArray::FUN_1416a1f10(int32_t capacity)
{
    const int32_t kExternalStorage = INT_MIN;
    capacityAndFlags = kExternalStorage;
    localCapacity = capacity;
    entries = 0;
    count = 0;
    ScratchEntry* storage = capacity ? static_cast<ScratchEntry*>(AllocateStackEntries(capacity)) : 0;
    entries = storage;
    localStorage = storage;
    capacityAndFlags = capacity | kExternalStorage;
    return this;
}
}   // namespace f4m_1416a1f10
