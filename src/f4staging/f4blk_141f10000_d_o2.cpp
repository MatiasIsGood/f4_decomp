// src/f4staging/f4blk_141f10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f1d000
namespace f4m_141f1d000 {
class hkQuadDouble64
{
public:
    __m128d m_lo;
    __m128d m_hi;
};

class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d real) : m_real(real) {}
    __m128d m_real;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;

    hkSimdDouble64 distanceToSquared(const hkVector4d& p) const;
};

// src: PC_PDB_2019 0x141f1d000
hkSimdDouble64 hkVector4d::distanceToSquared(const hkVector4d& p) const
{
    __declspec(align(32)) double w[4];
    w[0] = 0.0;
    w[1] = 0.0;
    w[2] = 0.0;
    w[3] = 0.0;
    __m128d lo = _mm_sub_pd(m_quad.m_lo, p.m_quad.m_lo);
    __m128d hi = _mm_sub_pd(m_quad.m_hi, p.m_quad.m_hi);
    lo = _mm_mul_pd(lo, lo);
    hi = _mm_mul_pd(hi, hi);
    __m128d r = _mm_unpacklo_pd(lo, lo);
    __m128d y = _mm_unpackhi_pd(lo, lo);
    __m128d z = _mm_unpacklo_pd(hi, hi);
    r = _mm_add_pd(r, y);
    r = _mm_add_pd(r, z);
    return hkSimdDouble64(r);
}
}   // namespace f4m_141f1d000

// @f4 0x141f1d150
namespace f4m_141f1d150 {
// src: placeholder name FUN_141f1d150 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub_141f1d150 { char bytes[4]; };
struct hkArrayStub_141f1d150 {
    hkElemStub_141f1d150 *data; int size; int capacityAndFlags;
    hkElemStub_141f1d150 *FUN_141f1d150(int n);
};
hkElemStub_141f1d150 *hkArrayStub_141f1d150::FUN_141f1d150(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub_141f1d150 *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace f4m_141f1d150

// @f4 0x141f1d1c0
namespace f4m_141f1d1c0 {
struct Entry_141f1d1c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray_141f1d1c0
{
    Entry_141f1d1c0* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, EntryArray_141f1d1c0* array, uint32_t count);

Entry_141f1d1c0* FUN_141f1d1c0(EntryArray_141f1d1c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    return array->data + array->size++;
}
}   // namespace f4m_141f1d1c0

// @f4 0x141f1d680
namespace f4m_141f1d680 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell_141f1d680(CellId cell);
};

// src: PC_PDB_2019 0x141f1d680
void hkcdConvexCellsCollection::freeCell_141f1d680(CellId cell)
{
    const unsigned first = cell.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace f4m_141f1d680

// @f4 0x141f1db20
namespace f4m_141f1db20 {
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.inl:13
// getPlane. Types from the shared hkPlanarPrelude.h; the collection class is not in any shared header, so only what getPlane
// touches is declared here, at the offsets the game uses: the planes array at +0x20 (the game's `add rax, [rcx + 0x20]`).
// Written as a free function taking the object pointer: the same call a const member makes (this in rcx, the plane id in edx,
// the output reference in r8), and it keeps the target out of line, which the game's copy is.

typedef hkcdPlanarGeometryPrimitives::Plane Plane;

class hkcdPlanarGeometryPlanesCollection
{
public:
    typedef hkHandle<hkUint32, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

    char m_pad[0x20];          // hkReferencedObject (0x10) and m_offsetAndScale (0x10), untouched by getPlane
    hkArray<Plane> m_planes;   // +0x20
};

void FUN_141f1db20(const hkcdPlanarGeometryPlanesCollection* self, hkcdPlanarGeometryPlanesCollection::PlaneId planeId,
                   Plane& planeOut)
{
    const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
    const Plane& p = self->m_planes[idx];

    if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
    {
        planeOut.setOpposite(p);
    }
    else
    {
        planeOut = p;
    }
}
}   // namespace f4m_141f1db20

// @f4 0x141f1dfc0
namespace f4m_141f1dfc0 {
extern const __m128i DAT_142c49190;

void FUN_141f1dfc0(__m128i* value)
{
    __m128i sign = DAT_142c49190;
    __m128i v = *value;

    __m128i carry = _mm_srli_si128(sign, 12);
    carry = _mm_srli_epi32(carry, 31);
    carry = _mm_add_epi64(carry, v);

    __m128i xored = _mm_xor_si128(v, sign);
    __m128i carryXor = _mm_xor_si128(carry, sign);

    __m128i gt1 = _mm_cmpgt_epi32(xored, carryXor);
    __m128i gt2 = _mm_cmpgt_epi32(carryXor, xored);

    __m128i shuffled2 = _mm_shuffle_epi32(gt2, 0xf5);
    __m128i shuffled1 = _mm_shuffle_epi32(gt1, 0xb1);
    __m128i combined = _mm_or_si128(shuffled1, gt1);
    __m128i masked = _mm_andnot_si128(shuffled2, combined);

    __m128i shifted = _mm_srli_epi64(masked, 0x3f);
    shifted = _mm_slli_si128(shifted, 8);
    __m128i result = _mm_add_epi64(shifted, carry);

    *value = result;
}
}   // namespace f4m_141f1dfc0
