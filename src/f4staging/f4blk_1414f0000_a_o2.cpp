// src/f4staging/f4blk_1414f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1414fa250
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414fa250 {
// src: PC_PDB_2019 0x1414fa250
#define HK_MASKTOCMP_F DAT_142dcb6d0

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 1>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setBroadcast<1>(top().m_min);
    hkVector4f maxY;
    maxY.setBroadcast<1>(top().m_max);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace f4m_1414fa250
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414fa4b0
namespace f4m_1414fa4b0 {
class hknpHeightFieldShape
{
public:
    virtual void unk00_1414fa4b0();
    virtual void unk08_1414fa4b0();
    virtual void unk10_1414fa4b0();
    virtual void unk18_1414fa4b0();
    virtual void unk20_1414fa4b0();
    virtual void unk28_1414fa4b0();
    virtual void unk30_1414fa4b0();
    virtual void unk38_1414fa4b0();
    virtual void unk40_1414fa4b0();
    virtual void unk48_1414fa4b0();
    virtual void unk50_1414fa4b0();
    virtual void unk58_1414fa4b0();
    virtual void unk60_1414fa4b0();
    virtual void unk68_1414fa4b0();
    virtual void unk70_1414fa4b0();
    virtual void unk78_1414fa4b0();
    virtual void unk80_1414fa4b0();
    virtual void unk88_1414fa4b0();
    virtual void unk90_1414fa4b0();
    virtual void unk98_1414fa4b0();
    virtual void unkA0_1414fa4b0();
    virtual void unkA8_1414fa4b0();
    virtual void unkB0_1414fa4b0();
    virtual void unkB8_1414fa4b0();
    virtual void unkC0_1414fa4b0();
    virtual void unkC8_1414fa4b0();
    virtual void unkD0_1414fa4b0();
    virtual void unkD8_1414fa4b0();
    virtual void unkE0_1414fa4b0();
    virtual void unkE8_1414fa4b0();
    virtual void get4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;
};

namespace hknpHeightFieldShapeUtils {

template <int T>
struct HeightCacheT;

template <>
struct HeightCacheT<3>
{
    struct CacheEntry
    {
        int32_t x;
        int32_t z;
    };

    CacheEntry keys[8][8];
    hkVector4f heights[8][8];
    unsigned short shapeTags[8][8];
    unsigned char triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        if (keys[xIndex][zIndex].x != x || keys[xIndex][zIndex].z != z)
        {
            return false;
        }

        *heightOut = heights[xIndex][zIndex];
        *shapeTagOut = shapeTags[xIndex][zIndex];
        *triangleFlipOut = triangleFlips[xIndex][zIndex] != 0;
        return true;
    }

    void put(int x, int z, const hkVector4f& height, unsigned short tag, unsigned int flip)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        keys[xIndex][zIndex].x = x;
        keys[xIndex][zIndex].z = z;
        heights[xIndex][zIndex] = height;
        shapeTags[xIndex][zIndex] = tag;
        triangleFlips[xIndex][zIndex] = flip != 0;
    }
};

template <class Shape, class Cache>
struct QuadCollector;

template <>
struct QuadCollector<hknpHeightFieldShape, HeightCacheT<3> >
{
    const hknpHeightFieldShape* m_obj;
    uint64_t unk08;
    HeightCacheT<3> m_cache;

    void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut);
};

}

// src: PC_PDB_2019 0x1414fa4b0
void hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> >::collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
{
    if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
    {
        m_obj->get4Heights(x, z, heightOut, shapeTagOut, triangleFlipOut);
        m_cache.put(x, z, *heightOut, *shapeTagOut, *triangleFlipOut);
    }
}
}   // namespace f4m_1414fa4b0

// @f4 0x1414fa890
namespace f4m_1414fa890 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa890
template <>
ENodeEval QuadTreeWalker<0, 1>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace f4m_1414fa890

// @f4 0x1414faa30
namespace f4m_1414faa30 {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa30
template <>
hkGeometry::Triangle& hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkGeometry::Triangle));
    return m_data[m_size++];
}
}   // namespace f4m_1414faa30

// @f4 0x1414faa80
namespace f4m_1414faa80 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace f4m_1414faa80

// @f4 0x1414faad0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1414faad0 {
// Havok's HK_FORCE_INLINE is __forceinline on MSVC (hkBaseDefs.h 1.10.155-era Havok).
#define HK_FORCE_INLINE __forceinline

class hknpHeightFieldShape
{
public:
    virtual void dtr_hkBaseObject() = 0;                     // 0x00
    virtual void firstVirtualTableFunction() = 0;            // 0x08
    virtual void getClassType() = 0;                         // 0x10
    virtual void deleteThisReferencedObject() = 0;           // 0x18
    virtual void getType() = 0;                              // 0x20
    virtual void calcSize() = 0;                             // 0x28
    virtual void calcAabb() = 0;                             // 0x30
    virtual void getMutationSignals() = 0;                   // 0x38
    virtual void getNumberOfSupportVertices() = 0;           // 0x40
    virtual void getSupportVertices() = 0;                   // 0x48
    virtual void getSupportingVertex() = 0;                  // 0x50
    virtual void convertVertexIdsToVertices() = 0;           // 0x58
    virtual void getNumberOfFaces() = 0;                     // 0x60
    virtual void getFaceInfo() = 0;                          // 0x68
    virtual void getFaceVertices() = 0;                      // 0x70
    virtual void getSupportingFace() = 0;                    // 0x78
    virtual void calcMinAngleBetweenFaces() = 0;             // 0x80
    virtual void getSignedDistances() = 0;                   // 0x88
    virtual void getSignedDistanceContacts() = 0;            // 0x90
    virtual void createShapeKeyMask() = 0;                   // 0x98
    virtual void getShapeKeys() = 0;                         // 0xA0
    virtual void getLeafShapes() = 0;                        // 0xA8
    virtual void castRayImpl() = 0;                          // 0xB0
    virtual void queryPointImpl() = 0;                       // 0xB8
    virtual void queryAabbImpl() = 0;                        // 0xC0
    virtual void queryAabbImpl_2() = 0;                      // 0xC8
    virtual void selectLevelOfDetail() = 0;                  // 0xD0
    virtual void buildMassProperties() = 0;                  // 0xD8
    virtual void buildSurfaceGeometry() = 0;                 // 0xE0
    virtual void checkConsistency() = 0;                     // 0xE8
    // src: PDB 1.10.155
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                               unsigned int* triangleFlipOut) = 0;  // 0xF0
};

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155
template <int N>
struct HeightCacheT
{
    struct CacheElement
    {
        int m_x;
        int m_z;
    };

    CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    unsigned short m_shapeTags[8][8];
    hkBool m_triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int ix = x & 7;
        int iz = z & 7;
        if (m_elements[ix][iz].m_x != x || m_elements[ix][iz].m_z != z)
            return false;
        heightOut->m_quad = m_heights[ix][iz].m_quad;
        *shapeTagOut = m_shapeTags[ix][iz];
        *triangleFlipOut = (bool)m_triangleFlips[ix][iz] ? 1u : 0u;
        return true;
    }

    void set(int x, int z, const hkVector4f* heights, unsigned short shapeTag, unsigned int triangleFlip)
    {
        int ix = x & 7;
        int iz = z & 7;
        m_elements[ix][iz].m_x = x;
        m_elements[ix][iz].m_z = z;
        m_heights[ix][iz].m_quad = heights->m_quad;
        m_shapeTags[ix][iz] = shapeTag;
        m_triangleFlips[ix][iz] = hkBool(triangleFlip != 0);
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct QuadCollector
{
    SHAPE* m_obj;
    CACHE m_cache;

    // src: PC_PDB_2019 0x1414fac00
    HK_FORCE_INLINE void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                                         unsigned int* triangleFlipOut)
    {
        if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
        {
            m_obj->getQuadInfoAt(x, z, heightOut, shapeTagOut, triangleFlipOut);
            m_cache.set(x, z, heightOut, *shapeTagOut, *triangleFlipOut);
        }
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct __declspec(align(16)) TriangleEvaluator : QuadCollector<SHAPE, CACHE>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z);
};

// src: PC_PDB_2019 0x1414faad0
void TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::gatherHeightsAndInfo(int x, int z)
{
    this->collect4Heights(x, z, &this->m_heights, &this->m_shapeTag, &this->m_triangleFlip);
}

}  // namespace hknpHeightFieldShapeUtils
}   // namespace f4m_1414faad0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414fac00
namespace f4m_1414fac00 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1414fac00(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  ((Callback6V)(*(uint64_t *)(*(int64_t *)*argument1 + 0xf0)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1 + 2), (uint64_t)(argument1 + 4), (uint64_t)((int64_t)argument1 + 0x24));
  return;
}
}   // namespace f4m_1414fac00

// @f4 0x1414fac40
namespace f4m_1414fac40 {
struct __declspec(align(16)) Vec4
{
    __m128 m_quad;
};

struct __declspec(align(16)) HeightCache
{
    struct Key
    {
        int m_iKey0;
        int m_iKey1;
    };

    Key m_keys[8][8];               // 0x000
    Vec4 m_values[8][8];            // 0x200
    unsigned short m_words[8][8];   // 0x600
    unsigned char m_flags[8][8];    // 0x680
};

// src: PC_PDB_2019 0x1414fac40
bool FUN_1414fac40(HeightCache* apCache, int aiKey0, int aiKey1, Vec4& arValue,
                   unsigned short& arusWord, int& aiFlag)
{
    int iRow = aiKey0 & 7;
    int iCol = aiKey1 & 7;

    if (apCache->m_keys[iRow][iCol].m_iKey0 != aiKey0 || apCache->m_keys[iRow][iCol].m_iKey1 != aiKey1)
        return false;

    arValue.m_quad = _mm_load_ps((const float*)&apCache->m_values[iRow][iCol]);
    arusWord = apCache->m_words[iRow][iCol];
    aiFlag = apCache->m_flags[iRow][iCol] != 0;
    return true;
}
}   // namespace f4m_1414fac40
