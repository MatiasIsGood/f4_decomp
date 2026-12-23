// src/f4staging/f4blk_141810000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x14181fae0
namespace f4m_14181fae0 {
// src: PC_PDB_2019 0x14181fae0

typedef float hkReal;

class hkSimdFloat32
{
public:
    void setZero() { m_real = _mm_setzero_ps(); }
    void store1(hkReal* p) const { _mm_store_ss(p, m_real); }

    void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }

    void setMin(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_min_ps(a.m_real, b.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    void setAbs(const hkSimdFloat32& a)
    {
        m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a.m_real), 1), 1));
    }

    hkReal getReal() const { hkReal r; _mm_store_ss(&r, m_real); return r; }

    int operator<(const hkSimdFloat32& r) const { return _mm_ucomilt_ss(m_real, r.m_real); }
    int operator>(const hkSimdFloat32& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

class hkVector4f
{
public:
    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    void setXYZ_W(const hkVector4f& xyz, const hkVector4f& w)
    {
        m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }

    hkSimdFloat32 horizontalAdd4() const
    {
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1)), sum0);
        return r;
    }

    // plane . (p.x, p.y, p.z, 1)
    hkSimdFloat32 dot4xyz1(const hkVector4f& p) const
    {
        hkVector4f t;
        t.setMul(p, *this);
        t.setXYZ_W(t, *this);
        return t.horizontalAdd4();
    }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    // Names reasoned from the classification logic below.
    enum Side
    {
        INPLANE  = 0,
        ABOVE    = 1,
        BELOW    = 2,
        CROSSING = 3
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* next() const { return m_next; }
        Vertex* prev() const { return m_prev; }

        Vertex*        m_next;      // 0x00
        Vertex*        m_prev;      // 0x08
        hkVector4f     m_source;    // 0x10
        int            iUnknown20;  // 0x20
        int            iUnknown24;  // 0x24
        int            iUnknown28;  // 0x28
        mutable hkReal m_scratch;   // 0x2C
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const Vertex* v) { return v->m_source; }
    };

    template <typename POSITION>
    hkgpConvexHull::Side classify(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const;

    void*   pConfig00;      // 0x00
    void*   pConfig08;      // 0x08
    void*   m_hull;         // 0x10
    void*   pMesh18;        // 0x18
    void*   pMesh20;        // 0x20
    void*   pMesh28;        // 0x28
    Vertex* m_firstVertex;  // 0x30 (m_mesh vertex list head)
};

template <>
hkgpConvexHull::Side hkgpConvexHullImpl::classify<hkgpConvexHullImpl::PositionAsSource>(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const
{
    hkSimdFloat32 tmpbounds[2];
    if (!bounds)
        bounds = tmpbounds;
    counts[0] = counts[1] = 0;
    bounds[0].setZero();
    bounds[1].setZero();

    for (const Vertex* v = m_firstVertex; v; v = v->next())
    {
        const hkSimdFloat32 d = plane.dot4xyz1(PositionAsSource::get(v));
        if (!v->prev())
        {
            bounds[0] = d;
            bounds[1] = d;
        }
        else
        {
            bounds[0].setMin(d, bounds[0]);
            bounds[1].setMax(d, bounds[1]);
        }

        hkSimdFloat32 absD;
        absD.setAbs(d);
        if (absD < thickness)
        {
            v->m_scratch = 0.0f;
        }
        else
        {
            d.store1(&v->m_scratch);
            hkSimdFloat32 zero;
            zero.setZero();
            if (d > zero)
                counts[0]++;
            else
                counts[1]++;
        }
    }

    if (counts[0] && counts[1])
        return hkgpConvexHull::CROSSING;
    if (counts[1] > counts[0])
        return hkgpConvexHull::BELOW;
    return counts[0] ? hkgpConvexHull::ABOVE : hkgpConvexHull::INPLANE;
}
}   // namespace f4m_14181fae0

// @f4 0x14181fe90
namespace f4m_14181fe90 {
// src: PC_PDB_2019 0x14181fe90
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_14181fe90
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181fe90
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_14181fe90>(CellLike_14181fe90* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14181fe90

// @f4 0x14181ff10
namespace f4m_14181ff10 {
// src: PC_PDB_2019 0x14181ff10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct hkVector4f
{
	char m_pad[16];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181ff10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator> >(
	hkArray<hkVector4f, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14181ff10

// @f4 0x14181ffc0
namespace f4m_14181ffc0 {
// src: PC_PDB_2019 0x14181ffc0

void __cdecl f4_14181ffc0(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace f4m_14181ffc0
