// src/f4staging/f4blk_1414f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1414fdb00
namespace f4m_1414fdb00 {
struct hkcdRay  // src: PC_PDB_2019 0x1414fdb00
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x1414fdb00
int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3, dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFar0, dFar1, dFar2, dFar3, dNear0, dNear1, dNear2, dNear3;

    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dFarTemp0.mul(ray.m_invDirection);

    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dFarTemp1.mul(ray.m_invDirection);

    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dFarTemp2.mul(ray.m_invDirection);

    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dFarTemp3.mul(ray.m_invDirection);


    dNear0.setMin(dNearTemp0, dFarTemp0);
    dFar0.setMax(dNearTemp0, dFarTemp0);
    dNear1.setMin(dNearTemp1, dFarTemp1);
    dFar1.setMax(dNearTemp1, dFarTemp1);
    dNear2.setMin(dNearTemp2, dFarTemp2);
    dFar2.setMax(dNearTemp2, dFarTemp2);
    dNear3.setMin(dNearTemp3, dFarTemp3);
    dFar3.setMax(dNearTemp3, dFarTemp3);

    hkVector4f hitFraction;
    hitFraction.setAll(earlyOutHitFraction);

    hkVector4Util::transpose(dNear0, dNear1, dNear2, dNear3);

    hkVector4Util::transpose(dFar0, dFar1, dFar2, dFar3);

    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, DAT_143828470);
    dNear0.setMax(dNear0, dNear2);

    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, hitFraction);
    dFar0.setMin(dFar0, dFar2);

    return dNear0.lessEqual(dFar0).getMask();
}
}   // namespace f4m_1414fdb00

// @f4 0x1414fdcf0
namespace f4m_1414fdcf0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h and hkString.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

namespace hkString
{
    // src: PC_PDB_2019 0x1414fdcf0
    void memSet16(void* dst, const void* value, int numQuads);
}

// src: PC_PDB_2019 0x1414fdcf0 (function name)
void hkString::memSet16(void* dst, const void* value, int numQuads)
{
    const hkQuadFloat32* valueQuad = reinterpret_cast<const hkQuadFloat32*>(value);
    hkQuadFloat32* dstQuad = reinterpret_cast<hkQuadFloat32*>(dst);
    {
        hkQuadFloat32 v = *(valueQuad);
        for (int i = numQuads - 1; i >= 0; i--)
        {
            *(dstQuad++) = v;
        }
    }
}
}   // namespace f4m_1414fdcf0

// @f4 0x1414fdda0
namespace f4m_1414fdda0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414fdda0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const& e);
}   // namespace f4m_1414fdda0

// @f4 0x1414fddf0
namespace f4m_1414fddf0 {
// Record one sample of a height field into the shape's lookup cache. The cache is indexed by the
// low three bits of each grid coordinate, so samples that fall outside the cached window share a
// slot with the window entry they map onto. The element stores the raw grid coordinates it was
// written under, which lets a lookup tell a genuine hit from a wrap-around collision. The height
// is taken from the wider row of the height array, offset by four columns from the element row.
// The shape tag and the triangle-flip flag travel with the sample so a lookup can rebuild the
// triangle orientation without consulting the shape.
// src: PC_PDB_2019 0x1414fddf0

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& arOther) {
        m_quad = arOther.m_quad;
        return *this;
    }
};

class hkBool {
public:
    char m_bool;
};

class hknpHeightFieldShapeUtils {
public:
    struct CacheElement {
        int m_x;
        int m_z;
    };

    template<int tShapeTag>
    struct HeightCacheT {
        CacheElement m_elements[8][8];
        hkVector4f m_heights[8][8];
        unsigned short m_shapeTags[8][8];
        hkBool m_triangleFlips[8][8];
    };
};

extern "C" void FUN_1414fddf0(hknpHeightFieldShapeUtils::HeightCacheT<2>* pCache, int x, int z, const hkVector4f& arHeight, unsigned short shapeTag, unsigned int triangleFlip) {
    const int iX = x & 7;
    const int iZ = z & 7;

    pCache->m_elements[iX][iZ].m_x = x;
    pCache->m_elements[iX][iZ].m_z = z;
    pCache->m_heights[iX][iZ] = arHeight;
    pCache->m_shapeTags[iX][iZ] = shapeTag;
    pCache->m_triangleFlips[iX][iZ].m_bool = (triangleFlip != 0);
}
}   // namespace f4m_1414fddf0

// @f4 0x1414fdf90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414fdf90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMinMaxQuadTree::setMinMax (0x1414fdf90, 419 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMinMax@hknpMinMaxQuadTree@@QEAAXHHAEBVhkSimdFloat32@@0@Z
// signature:  public: void __cdecl hknpMinMaxQuadTree::setMinMax(int,int,class hkSimdFloat32 const &,class hkSimdFloat32 const &)
// params:     int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max
// locals:     coarseLevel, invMultiplier, floatMin, index, floatMax  (names only: the PDB facts carry no local types)
// inlined:    storeSaturateUint16, operator+, operator*, operator-, getComponent, fromFloat, operator[]
// lines:      35 statement groups from the dev PDB line table (1.10.155 rva 0x14fdf80, relocations only)
//   +0x00..+0x09 hknpminmaxquadtree.inl:76  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x0a..+0x11 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12..+0x16 hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17..+0x1e hknpminmaxquadtree.inl:78  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x1f..+0x27 hknpminmaxquadtree.inl:80  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x28..+0x2b hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x2c..+0x2f hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x30..+0x31 hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x32..+0x35 hknpminmaxquadtree.inl:92  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x36..+0x38 hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x39..+0x3a hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x3b..+0x44 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x45..+0x4b hknpminmaxquadtree.inl:80  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x4c..+0x57 hknpminmaxquadtree.inl:92  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x58..+0x5a hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5b..+0x5c hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5d..+0x61 hknpminmaxquadtree.inl:89  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x62..+0x68 hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x69..+0x6b hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x6c..+0x74 hknpminmaxquadtree.inl:86  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x75..+0x84 hknpminmaxquadtree.inl:89  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x85..+0x96 hknpminmaxquadtree.inl:90  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x97..+0xb2 hknpminmaxquadtree.inl:92  8 ins  INLINED from hknpminmaxquadtree.inl
//   +0xb3..+0xc9 hknpminmaxquadtree.inl:106  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0xca..+0xe6 hknpminmaxquadtree.inl:107  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0xe7..+0xf1 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0xf2..+0x10b hknpminmaxquadtree.inl:102  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x10c..+0x121 hknpminmaxquadtree.inl:103  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x122..+0x12c hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12d..+0x144 hknpminmaxquadtree.inl:98  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x145..+0x15a hknpminmaxquadtree.inl:99  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x15b..+0x165 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x166..+0x17b hknpminmaxquadtree.inl:94  5 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17c..+0x197 hknpminmaxquadtree.inl:95  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0x198..+0x1a2 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   statement order: 76 85 82 78 80 85 82 77 92 85 77 85 80 92 86 80 89 86 80 86 89 90 92 106 107 110 102 103 110 98 99 110 94 95 110
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpHeightFieldShape.obj  (module hknpHeightFieldShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Collide/Shape/Composite/HeightField/hknpHeightFieldShape.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpMinMaxQuadTree;
// havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21  (size 0x30)
struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    // havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:26  (size 0x18)
    struct MinMaxLevel
    {
        hkArray<unsigned int,hkContainerHeapAllocator> m_minMaxData;   // 0x0
        unsigned short m_xRes;   // 0x10
        unsigned short m_zRes;   // 0x12
    };
    void setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max);   // the target
    hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator> m_coarseTreeData;   // 0x0
    hkVector4f m_offset;   // 0x10
    float m_multiplier;   // 0x20
    float m_invMultiplier;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpMinMaxQuadTree hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_coarseTreeData[offsetof(hkl_t0, m_coarseTreeData) == 0 ? 1 : -1];
typedef char hkl_off0_m_offset[offsetof(hkl_t0, m_offset) == 16 ? 1 : -1];
typedef char hkl_off0_m_multiplier[offsetof(hkl_t0, m_multiplier) == 32 ? 1 : -1];
typedef char hkl_off0_m_invMultiplier[offsetof(hkl_t0, m_invMultiplier) == 36 ? 1 : -1];
typedef hknpMinMaxQuadTree::MinMaxLevel hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_minMaxData[offsetof(hkl_t1, m_minMaxData) == 0 ? 1 : -1];
typedef char hkl_off1_m_xRes[offsetof(hkl_t1, m_xRes) == 16 ? 1 : -1];
typedef char hkl_off1_m_zRes[offsetof(hkl_t1, m_zRes) == 18 ? 1 : -1];
void hknpMinMaxQuadTree::setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max)
{
	hknpMinMaxQuadTree::MinMaxLevel& coarseLevel = m_coarseTreeData[0];
	const int index = (coarseLevel.m_zRes * (x / 2) + (z / 2)) * 4;
	hkSimdFloat32 invMultiplier = hkSimdFloat32::fromFloat(m_invMultiplier);
	hkSimdFloat32 offset = m_offset.getComponent<0>();
	hkSimdFloat32 floatMin = (min - offset) * invMultiplier - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkSimdFloat32 floatMax = (max - offset) * invMultiplier + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkUint16 vmin;
	hkUint16 vmax;
	floatMin.storeSaturateUint16(&vmin);
	floatMax.storeSaturateUint16(&vmax);
	switch ((x & 1) + (z & 1) * 2)
	{
	case 0:
		coarseLevel.m_minMaxData[index + 0] = (coarseLevel.m_minMaxData[index + 0] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 2] = (coarseLevel.m_minMaxData[index + 2] & 0xffff0000u) | vmax;
		break;
	case 1:
		coarseLevel.m_minMaxData[index + 0] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 0] & 0xffffu);
		coarseLevel.m_minMaxData[index + 2] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 2] & 0xffffu);
		break;
	case 2:
		coarseLevel.m_minMaxData[index + 1] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 1] & 0xffffu);
		coarseLevel.m_minMaxData[index + 3] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 3] & 0xffffu);
		break;
	case 3:
		coarseLevel.m_minMaxData[index + 1] = (coarseLevel.m_minMaxData[index + 1] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 3] = (coarseLevel.m_minMaxData[index + 3] & 0xffff0000u) | vmax;
		break;
	}
}
}   // namespace f4m_1414fdf90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
