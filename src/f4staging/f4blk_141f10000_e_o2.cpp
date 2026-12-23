// src/f4staging/f4blk_141f10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f1e460
namespace f4m_141f1e460 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f1e460
template <>
void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(const hkcdPlanarGeometryPrimitives::Plane& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(e);
    ++m_size;
}
}   // namespace f4m_141f1e460

// @f4 0x141f1e570
namespace f4m_141f1e570 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f1e570 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f1e570 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f1e570
template <>
hkResult hkArray<Elem_141f1e570, Alloc_141f1e570>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f1e570::get(), this, newCap, static_cast<int>(sizeof(Elem_141f1e570)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f1e570

// @f4 0x141f1ef30
namespace f4m_141f1ef30 {
struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        __m128d m_val;
        __m128d m_err;
        void setAdd(Scalar const& vA, Scalar const& vB);
    };
};

// src: PC_PDB_2019 0x141f1ef30
void hkcdMathErrorBoundsCalculator::Scalar::setAdd(hkcdMathErrorBoundsCalculator::Scalar const& vA, hkcdMathErrorBoundsCalculator::Scalar const& vB)
{
    __m128d sum = _mm_add_pd(vA.m_val, vB.m_val);
    this->m_val = sum;

    __declspec(align(32)) double buf[2];
    _mm_store_sd(buf, sum);
    uint64_t mag;
    memcpy(&mag, buf, sizeof(mag));
    mag &= 0x7ff0000000000000ULL;
    mag -= 0x340000000000000ULL;
    if ((int64_t)mag < 0) mag = 0;
    memcpy(buf, &mag, sizeof(mag));
    __m128d err = _mm_shuffle_pd(_mm_load_sd(buf), _mm_load_sd(buf), 0);
    this->m_err = err;
    this->m_err = _mm_add_pd(vA.m_err, this->m_err);
    this->m_err = _mm_add_pd(vB.m_err, this->m_err);
}
}   // namespace f4m_141f1ef30

// @f4 0x141f1efb0
namespace f4m_141f1efb0 {
// src: PC_PDB_2019 0x141f1efb0

// hkcdMathErrorBoundsCalculator::Vector::setAdd
void FUN_141f1efb0(hkcdMathErrorBoundsCalculator::Vector& result,
                   const hkcdMathErrorBoundsCalculator::Vector& vA,
                   const hkcdMathErrorBoundsCalculator::Vector& vB)
{
	result.m_val.setAdd(vA.m_val, vB.m_val);
	hkcdMathErrorBoundsCalculator::ulp(result.m_val, result.m_err);
	result.m_err.add(vA.m_err);
	result.m_err.add(vB.m_err);
}
}   // namespace f4m_141f1efb0
