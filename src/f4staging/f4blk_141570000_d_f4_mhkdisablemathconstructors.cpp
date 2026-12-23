// src/f4staging/f4blk_141570000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157d790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157d790 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern float DAT_142cbf224;

class hknpShape : public hkReferencedObject
{
public:
    __declspec(align(16)) hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties* m_properties;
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
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
};

class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int UnknownVirtual01() const = 0;
    virtual void UnknownVirtual02() const = 0;
    virtual void getVertex(int index, hkVector4f& vertex) const = 0;
    virtual void getIndices(int index, int* indices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    virtual int getNumConvexShapes() const = 0;

    float m_convexRadius;
    hkBool m_mergeCoplanarTriangles;
    float m_mergeCoplanarTrianglesTolerance;
    hkBool m_flagInteriorTriangles;
    float m_triangleDegeneracyTolerance;
    float m_maxConvexShapeError;
    hkBool m_preserveVertexOrder;
    hkBool m_optimizeForSpeed;
    hkArray<unsigned int, hkContainerHeapAllocator>* m_triangleIndexToShapeKeyMap;
    hkArray<unsigned char, hkContainerHeapAllocator>* m_triangleIndexToVertexOrderMap;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache
        {
            hkAabb uiUnknown00; // meaning unknown
            hkArray<hkVector4> uiUnknown20; // meaning unknown

            __forceinline void operator delete(void* p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache));
            }
        };

        // @f4-second-body 0x1415d6290
        inline GeometryProvider(const hknpCompressedMeshShapeCinfo& cInfo)
            : uiUnknown00(&cInfo)
        {
            uiUnknown08.setSize(uiUnknown00->getNumConvexShapes(), 0);
        }

        __forceinline ~GeometryProvider()
        {
            for (int i = 0; i < uiUnknown08.getSize(); ++i)
            {
                delete uiUnknown08[i];
            }
        }

        const hknpCompressedMeshShapeCinfo* uiUnknown00; // meaning unknown
        hkArray<PrimitiveCache*> uiUnknown08; // meaning unknown
    };
}

namespace hkcdStaticTree
{
    struct Codec3Axis5;
}

struct hkcdStaticMeshTreeBase
{
    struct Section;
    struct Primitive;

    struct BuildConfig
    {
        __forceinline BuildConfig()
            : uiUnknown00(false)
            , uiUnknown01(true)
            , uiUnknown02(false)
            , uiUnknown03(false)
            , uiUnknown04(false)
            , uiUnknown08(0)
            , uiUnknown0C(0)
            , uiUnknown10(1)
            , uiUnknown14(0)
            , uiUnknown18(true)
            , uiUnknown1C(0.0f)
            , uiUnknown20(0.0f)
            , uiUnknown24(0.0f)
            , uiUnknown28(DAT_142cbf224)
        {
        }

        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkBool uiUnknown02; // meaning unknown
        hkBool uiUnknown03; // meaning unknown
        hkBool uiUnknown04; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
        hkUint32 uiUnknown0C; // meaning unknown
        hkUint32 uiUnknown10; // meaning unknown
        hkUint32 uiUnknown14; // meaning unknown
        hkBool uiUnknown18; // meaning unknown
        hkReal uiUnknown1C; // meaning unknown
        hkReal uiUnknown20; // meaning unknown
        hkReal uiUnknown24; // meaning unknown
        hkReal uiUnknown28; // meaning unknown
    };

    struct BuildMapping
    {
        hkArray<hkUint32> uiUnknown00; // meaning unknown
        hkArray<hkUint32> uiUnknown10; // meaning unknown
        hkArray<hkUint8> uiUnknown20; // meaning unknown
    };

    hkArray<hkcdStaticTree::Codec3Axis5> uiUnknown00; // meaning unknown
    hkAabb m_domain;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename KEY, typename RUN_KEY, int A, int B>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    template <typename GEOMETRY>
    bool build(const BuildConfig& config, const GEOMETRY& geometry, BuildMapping& mapping);

    hkArray<hkUint32> uiUnknown70; // meaning unknown
    hkArray<hkUint64> uiUnknown80; // meaning unknown
    hkArray<DATA_RUN> uiUnknown90; // meaning unknown
};

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                                hknpCompressedMeshShapeTreeDataRun>
{
};

struct hkcdSimdTree
{
    struct Node;

    virtual ~hkcdSimdTree();

    hkArray<Node> uiUnknown08; // meaning unknown
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
    hknpCompressedMeshShapeData();

    __forceinline hknpCompressedMeshShapeTree& getMesh() { return uiUnknown10; }

    hknpCompressedMeshShapeTree uiUnknown10; // meaning unknown
    hkcdSimdTree uiUnknownB0; // meaning unknown
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
protected:
    void buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo);

public:
    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157d790
void hknpCompressedMeshShape::buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo)
{
    m_data = new hknpCompressedMeshShapeData();

    hkcdStaticMeshTreeBase::BuildMapping mapping;
    {
        hknpCompressedMeshShapeInternals::GeometryProvider geometryProvider(cInfo);

        hkcdStaticMeshTreeBase::BuildConfig config;
        config.uiUnknown20 = m_convexRadius;
        config.uiUnknown24 = cInfo.m_triangleDegeneracyTolerance;
        config.uiUnknown03 = cInfo.m_preserveVertexOrder;
        m_data->getMesh().build(config, geometryProvider, mapping);

        m_numShapeKeyBits = static_cast<hkUint8>(m_data->getMesh().m_bitsPerKey);
    }

    hkArray<hkUint32>* map = cInfo.m_triangleIndexToShapeKeyMap;
    if (map)
    {
        map->setSize(mapping.uiUnknown00.getSize());
        for (int i = 0; i < mapping.uiUnknown00.getSize(); i++)
        {
            (*map)[i] = (mapping.uiUnknown00[i] << (sizeof(hkUint32) * 8 - m_numShapeKeyBits))
                | (0xffffffff >> m_numShapeKeyBits);
        }
    }

    if (cInfo.m_triangleIndexToVertexOrderMap)
    {
        const int numTriangles = mapping.uiUnknown20.getSize();
        cInfo.m_triangleIndexToVertexOrderMap->clear();
        cInfo.m_triangleIndexToVertexOrderMap->setSize(numTriangles, 0);
        for (int i = 0; i < numTriangles; ++i)
        {
            (*cInfo.m_triangleIndexToVertexOrderMap)[i] = mapping.uiUnknown20[i];
        }
    }
}
}   // namespace f4m_14157d790
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
