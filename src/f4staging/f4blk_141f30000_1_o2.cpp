// src/f4staging/f4blk_141f30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141f318a0
namespace f4m_141f318a0 {
// src: PC_PDB_2019 0x141f318a0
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

struct CellLike_141f318a0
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

// src: PC_PDB_2019 0x141f318a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_141f318a0>(CellLike_141f318a0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141f318a0

// @f4 0x141f31970
namespace f4m_141f31970 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // (The overload with hkAlgorithm::less / eq comparators, inlined.)
    // src: PC_PDB_2019 0x141f31970
    template<typename T>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB)
    {
        less<T> cmpLess;
        eq<T> cmpEq;
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId>(const PlaneId* __restrict elementsA, int numElementsA, const PlaneId* __restrict elementsB,
                                                    int numElementsB, PlaneId* __restrict elementsAB);
}
}   // namespace f4m_141f31970

// @f4 0x141f319f0
namespace f4m_141f319f0 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // src: PC_PDB_2019 0x141f319f0
    template<typename T, typename L, typename E>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB, L cmpLess, E cmpEq)
    {
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId, less<PlaneId>, eq<PlaneId> >(const PlaneId* __restrict elementsA, int numElementsA,
        const PlaneId* __restrict elementsB, int numElementsB, PlaneId* __restrict elementsAB, less<PlaneId> cmpLess, eq<PlaneId> cmpEq);
}
}   // namespace f4m_141f319f0

// @f4 0x141f31af0
namespace f4m_141f31af0 {
// src: PC_PDB_2019 0x141f31af0
// hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkcdPlanarGeometryPolygonCollection
{
public:
	struct PolygonIdDiscriminant
	{
	};
};

template <typename T, int N, class D>
struct hkHandle
{
};

template void hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* pArr, int iSize, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>> cmpLess);
}   // namespace f4m_141f31af0

// @f4 0x141f31b30
namespace f4m_141f31b30 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }

    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141f31b30
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    template void quickSortRecursive<PolygonId, less<PolygonId> >(PolygonId* pArr, int d, int h, less<PolygonId> cmpLess);
}
}   // namespace f4m_141f31b30

// @f4 0x141f31c00
namespace f4m_141f31c00 {
// src: PC_PDB_2019 0x141f31c00

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdBspImpl { struct MatPoly { uint32_t m_matId; hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; }; }
typedef unsigned int (*CmpFn)(const hkcdBspImpl::MatPoly&, const hkcdBspImpl::MatPoly&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdBspImpl::MatPoly, CmpFn>(hkcdBspImpl::MatPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdBspImpl::MatPoly str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdBspImpl::MatPoly zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_141f31c00
