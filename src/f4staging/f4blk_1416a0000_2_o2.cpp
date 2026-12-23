// src/f4staging/f4blk_1416a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416a2080
namespace f4m_1416a2080 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1416a2080(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416a2080

// @f4 0x1416a20e0
namespace f4m_1416a20e0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1416a20e0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1416a20e0

// @f4 0x1416a2200
namespace f4m_1416a2200 {
extern "C" void FUN_1416a2240(void* self);

extern "C" void FUN_1416a2200(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x380;
    int count = 4;
    do {
        p -= 0xB0;
        FUN_1416a2240(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1416a2200

// @f4 0x1416a2240
namespace f4m_1416a2240 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;ArrayStorage first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;ArrayStorage second;void FUN_1416a2240();};void Object::FUN_1416a2240(){second.release(16);first.release(16);}
}   // namespace f4m_1416a2240

// @f4 0x1416a22e0
namespace f4m_1416a22e0 {
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator DAT_14382a4d0;
struct Array {__m128* data;int count,capacity;Array& FUN_1416a22e0(const Array&);};
Array& Array::FUN_1416a22e0(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)DAT_14382a4d0.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=DAT_14382a4d0.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1416a22e0

// @f4 0x1416a2390
namespace f4m_1416a2390 {
// Family reference: local matched task-0842. This target was independently reviewed; all four allocator RIP bindings resolve to 0x14382a4d0.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator DAT_14382a4d0;
struct Array {__m128* data;int count,capacity;Array& FUN_1416a2390(const Array&);};
Array& Array::FUN_1416a2390(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)DAT_14382a4d0.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=DAT_14382a4d0.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1416a2390

// @f4 0x1416a2440
namespace f4m_1416a2440 {
struct HavokAllocator
{
    virtual void* BlockAlloc(int bytes);
    virtual void BlockFree(void* memory, int bytes);
    virtual void* BufRealloc(void* memory, int oldBytes, int& bytes);
    virtual void* BufAlloc(int& bytes);
    virtual void BufFree(void* memory, int bytes);
};

extern HavokAllocator DAT_14382a4d0;

struct VectorArray
{
    __m128* data;
    int32_t size;
    int32_t capacityAndFlags;

    VectorArray& FUN_1416a2440(const VectorArray& source);
};

VectorArray& VectorArray::FUN_1416a2440(const VectorArray& source)
{
    HavokAllocator* allocator = &DAT_14382a4d0;
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < source.size)
    {
        if (capacityAndFlags >= 0)
            allocator->BufFree(data, capacity * static_cast<int>(sizeof(*data)));

        int bytes = source.size * static_cast<int>(sizeof(*data));
        data = static_cast<__m128*>(allocator->BufAlloc(bytes));
        capacityAndFlags = bytes / static_cast<int>(sizeof(*data));
    }

    const int32_t count = source.size;
    __m128* destination = data;
    size = count;
    const __m128* origin = source.data;
    for (int32_t i = 0; i < count; ++i)
        destination[i] = origin[i];
    return *this;
}
}   // namespace f4m_1416a2440

// @f4 0x1416a24f0
namespace f4m_1416a24f0 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;struct Array{__m128* data;int count,capacity;Array& operator=(const Array& rhs){if((capacity&0x3fffffff)<rhs.count){if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*16);int bytes=rhs.count*16;data=(__m128*)DAT_14382a4d0.Allocate(&bytes);capacity=bytes/16;}count=rhs.count;for(int i=0;i<count;++i)data[i]=rhs.data[i];return *this;}};static void Copy(__m128* dest,const __m128* src,int n){for(int i=0;i<n;++i)dest[i]=src[i];}struct Prefix{__m128 a,b,c;Prefix& operator=(const Prefix& other){a=other.a;b=other.b;c=other.c;return *this;}};struct Object{Prefix prefix;Array first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;Array second;Object& FUN_1416a24f0(const Object&);};Object& Object::FUN_1416a24f0(const Object& rhs){prefix=rhs.prefix;if((first.capacity&0x3fffffff)<rhs.first.count){if(first.capacity>=0)DAT_14382a4d0.Free(first.data,(first.capacity&0x3fffffff)*16);int bytes=rhs.first.count*16;first.data=(__m128*)DAT_14382a4d0.Allocate(&bytes);first.capacity=bytes/16;}first.count=rhs.first.count;Copy(first.data,rhs.first.data,first.count);if((second.capacity&0x3fffffff)<rhs.second.count){if(second.capacity>=0)DAT_14382a4d0.Free(second.data,(second.capacity&0x3fffffff)*16);int bytes=rhs.second.count*16;second.data=(__m128*)DAT_14382a4d0.Allocate(&bytes);second.capacity=bytes/16;}second.count=rhs.second.count;Copy(second.data,rhs.second.data,second.count);return *this;}
}   // namespace f4m_1416a24f0

// @f4 0x1416a2720
namespace f4m_1416a2720 {
// src: reasoned name
struct Element10 {
    char unknown00[0x10];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData10 {
    Element10* data;
    int size;
    int capacity;

    Element10* FUN_1416a2720(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void FUN_1414d7140(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element10* ArrayData10::FUN_1416a2720(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.FUN_1414d7140(heap, this, needed, sizeof(Element10));
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1416a2720

// @f4 0x1416a27c0
namespace f4m_1416a27c0 {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{__m128* data;int count,capacity;Array& FUN_1416a27c0(Allocator&,const Array&);};
Array& Array::FUN_1416a27c0(Allocator& allocator,const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)allocator.Free(data,cap*16);int bytes=other.count*16;data=(__m128*)allocator.Allocate(bytes);capacity=bytes/16;}
 int n=other.count;count=n;
 __m128* destination=data;const __m128* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace f4m_1416a27c0

// @f4 0x1416a2880
namespace f4m_1416a2880 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 16-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1416a2880
{
    char data[0x10];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1416a2880
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1416a2880<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1416a2880 : public hkArrayBase1416a2880<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(DAT_14382a4d0, n); }
};

template class hkArray1416a2880<Element1416a2880>;
}   // namespace f4m_1416a2880

// @f4 0x1416a2c50
namespace f4m_1416a2c50 {
extern const hkQuadFloat32 DAT_142db9e90;
extern const hkUint8 DAT_142dcab80[16];
extern const hkVector4f DAT_143828480;
extern const hkVector4f DAT_143828680;

namespace {

inline hkQuadFloat32 refinedReciprocal(hkQuadFloat32 value)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(value);
    const hkQuadFloat32 product = _mm_mul_ps(value, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(DAT_142db9e90, product);
    return _mm_mul_ps(estimate, correction);
}

}

namespace hkcdTriangleUtil {

// src: PC_PDB_2019 0x1416a2c50
void calcBarycentricCoordinates(const hkVector4f& point, const hkVector4f& a,
                                const hkVector4f& b, const hkVector4f& c,
                                hkVector4f& coordinates)
{
    hkVector4f ab, ac, normal, pa, pb, pc;
    ab.setSub(b, a);
    ac.setSub(c, a);
    normal.setCross(ab, ac);

    pa.setSub(a, point);
    pb.setSub(b, point);
    pc.setSub(c, point);

    hkVector4f pcCross, paCross, pbCross, areas;
    hkVector4fUtil::cross_3vs1(pc, pa, pb, normal, pcCross, paCross, pbCross);
    hkVector4fUtil::dot3_3vs3(pcCross, pb, paCross, pc, pbCross, pa, areas);
    const hkSimdFloat32 total = areas.horizontalAdd<3>();
    if (total.isNotEqualZero()) {
        const hkSimdFloat32 inverse = hkSimdFloat32::convert(refinedReciprocal(total.m_real));
        coordinates.setMul(inverse, areas);
    } else {
        // Project onto the longest edge of a degenerate triangle.
        hkVector4f bc, ca, ap, bp, cp;
        bc.setSub(c, b);
        ca.setSub(a, c);
        ap.setSub(point, a);
        bp.setSub(point, b);
        cp.setSub(point, c);

        hkVector4f projections, lengthsSquared;
        hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengthsSquared);

        const hkSimdFloat32 longest = lengthsSquared.horizontalMax<3>();
        hkVector4f longestVector;
        longestVector.setAll(longest);
        const int longestMask = lengthsSquared.equal(longestVector).getMask();
        const int edge = (longestMask & hkVector4ComparisonMask::MASK_XYZ) ? DAT_142dcab80[longestMask] : -1;

        hkVector4f denominators, fractions, complements, zero;
        denominators.setMax(lengthsSquared, DAT_143828680);
        const hkQuadFloat32 estimate = _mm_rcp_ps(denominators.m_quad);
        const hkQuadFloat32 correction = _mm_sub_ps(DAT_142db9e90, _mm_mul_ps(denominators.m_quad, estimate));
        fractions.m_quad = _mm_mul_ps(_mm_mul_ps(correction, estimate), projections.m_quad);
        complements.setSub(DAT_143828480, fractions);
        zero.setZero();

        hkVector4f lastEdge = zero;
        hkVector4fUtil::transpose(complements, fractions, lastEdge);
        hkVector4f yz, zx;
        yz.setPermutation<hkVectorPermutation::ZXYZ>(fractions);
        zx.setPermutation<hkVectorPermutation::YZXZ>(lastEdge);
        hkIntVector edgeCoordinates[3];
        edgeCoordinates[2].loadAsFloat32BitRepresentation(zx);
        edgeCoordinates[1].loadAsFloat32BitRepresentation(yz);
        edgeCoordinates[0].loadAsFloat32BitRepresentation(complements);
        hkVector4f edgeWeights;
        edgeCoordinates[edge].storeAsFloat32BitRepresentation(edgeWeights);
        coordinates.setSelect(longest.greaterZero(), edgeWeights, zero);
    }
}

}
}   // namespace f4m_1416a2c50
