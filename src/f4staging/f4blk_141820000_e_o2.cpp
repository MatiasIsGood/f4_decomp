// src/f4staging/f4blk_141820000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14182e110
namespace f4m_14182e110 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator DAT_14382a4d0;
extern __m128 DAT_143828470;

extern hkResult FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    struct VertexInfo
    {
        int field00;
        uint8_t field04[0x2c];
    };
}

template <class T, class A>
class hkArray
{
public:
    void setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14182e110
template <>
void hkArray<VertexInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, this, size < doubled ? doubled : size, 0x30);
    }
    int count = size - m_size;
    __int64 remaining = count;
    VertexInfo* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->field00 = 0;
                *(__m128*)((uint8_t*)dst + 0x10) = DAT_143828470;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace f4m_14182e110

// @f4 0x14182ec10
namespace f4m_14182ec10 {
void FUN_14169cf10(__m128* diffs, void* object);

void* FUN_14182ec10(void* object, __m128* base, __m128* a, __m128* b, __m128* d)
{
    __m128 diffs[3];
    diffs[0] = _mm_sub_ps(*a, *base);
    diffs[1] = _mm_sub_ps(*b, *base);
    diffs[2] = _mm_sub_ps(*d, *base);
    FUN_14169cf10(diffs, object);
    return object;
}
}   // namespace f4m_14182ec10

// @f4 0x14182ee10
namespace f4m_14182ee10 {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct PackedVector314169cd60;
void AccumulateScaledPackedVector3_14169cd60(PackedVector314169cd60* apOut, const __m128* apScale, const PackedVector314169cd60* apIn);

class hkMatrix3f
{
public:
	void setCrossSkewSymmetric(const hkVector4f& r);
	void setMul(const hkMatrix3f& a, const hkMatrix3f& b);
	void transpose();
	void FUN_14169ce20(const hkMatrix3f& m);  // subtract
	hkVector4f m_col0, m_col1, m_col2;
};

class hkgpConvexHullImpl
{
public:
	static void translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x14182ee10
void hkgpConvexHullImpl::translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia)
{
	hkMatrix3f b, q, a, w;
	a.setCrossSkewSymmetric(oldcom);
	b.setCrossSkewSymmetric(newcom);
	q.setMul(a, a);
	w.setMul(b, b);
	w.transpose();
	q.FUN_14169ce20(w);
	AccumulateScaledPackedVector3_14169cd60(reinterpret_cast<PackedVector314169cd60*>(&inertia), &mass.m_real, reinterpret_cast<const PackedVector314169cd60*>(&q));
}
}   // namespace f4m_14182ee10
