// src/f4staging/f4blk_141570000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157cd30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157cd30 {
// hknpCompressedMeshShape::castRayImpl: cast the query ray through the mesh, using the SIMD tree when it has nodes
// and the compressed mesh tree otherwise (the visibility variants when the collector only wants to know whether
// anything is hit).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Scale that turns the tree domain's extent into quantization units of the compressed vertices.
extern "C" const hkQuadReal DAT_14382ab70;

class hknpCollisionQueryCollector;
class hknpShapeKeyMask;
class hknpShapeTagCodec;

struct hknpCollisionQueryContext
{
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpQueryFilterData;

struct hknpShapeQueryInfo
{
    hkUint8 m_pad0[0x28];
    const hknpShapeKeyMask* m_shapeKeyMask;
};

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: the ray at +0x20 and the ray flags at +0x50.
struct hknpRayCastQuery
{
    hkUint8 m_pad0[0x20];
    hkcdRay m_ray;
    hkUint32 m_flags;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
};

struct hknpCompressedMeshShapeTree
{
    hkUint8 m_pad0[0x10];
    hkAabb m_domain;
    hkUint8 m_pad30[0x4];
    int m_bitsPerKey;
};

// Private stand-in for the SIMD tree: nodes of four SoA child AABBs (lx, hx, ly, hy, lz, hz, data).
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4 m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
        hkUint32 m_data[4];
    };


    template <typename QUERY>
    void rayCast(const hkcdRay& ray, QUERY& query, bool visibility, hkUint32 flags) const;

    hkUint64 m_pad0;
    Node* m_nodes;
};

// Private stand-in for the shape data: the compressed mesh tree at +0x10, the SIMD tree at +0xb0.
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x10];
    hknpCompressedMeshShapeTree m_meshTree;
    hkUint8 m_pad50[0x60];
    hkcdSimdTree m_simdTree;
};

class hknpCompressedMeshShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;

    hkUint8 m_pad8[0x58];
    hknpCompressedMeshShapeData* m_data;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the compressed-mesh decoder state.
    struct DecoderStandIn
    {
        __forceinline void clear()
        {
            m_offset.setZero();
            m_scale.setZero();
            m_v20.setZero();
            m_v30.setZero();
            m_tree = 0;
            m_section = 0;
            m_primitives = 0;
            m_sharedVertices = 0;
            m_packedVertices = 0;
            m_dataRuns = 0;
            m_sectionData = 0;
            m_numPrimitives = 0;
            m_sectionIndex = -1;
            m_primitiveIndex = -1;
        }

        __forceinline void initStandIn(const hknpCompressedMeshShapeTree* tree, const hknpShapeKeyMask* shapeKeyMask)
        {
            m_section = 0;
            m_primitives = 0;
            m_sharedVertices = 0;
            m_packedVertices = 0;
            m_dataRuns = 0;
            m_sectionData = 0;
            m_numPrimitives = 0;
            m_tree = tree;
            m_sectionIndex = -1;
            m_primitiveIndex = -1;
            m_scale.setSub(tree->m_domain.m_max, tree->m_domain.m_min);
            m_offset = tree->m_domain.m_min;
            m_scale.mul((const hkVector4&)DAT_14382ab70);
            m_keyShift = 32 - tree->m_bitsPerKey;
            m_shapeKeyMask = shapeKeyMask;
        }

        hkVector4 m_offset;
        hkVector4 m_scale;
        hkVector4 m_v20;
        hkVector4 m_v30;
        const hknpCompressedMeshShapeTree* m_tree;
        const void* m_section;
        const void* m_primitives;
        const void* m_sharedVertices;
        const void* m_packedVertices;
        const void* m_dataRuns;
        const void* m_sectionData;
        int m_numPrimitives;
        int m_sectionIndex;
        int m_primitiveIndex;
        hkUint8 m_pad84[0xc];
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;
    };

    template <int FLAGS>
    struct RayCastQuery
    {
        __forceinline RayCastQuery(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
            const hknpCompressedMeshShape* shape, const hknpCompressedMeshShapeTree* tree,
            const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
            hknpCollisionQueryCollector* collector)
        {
            m_decoder.clear();
            m_decoder.initStandIn(tree, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_shape = shape;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_collector = collector;
            m_flags = m_query->m_flags;
        }

        DecoderStandIn m_decoder;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpCompressedMeshShape* m_shape;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hkUint32 m_flags;
    };
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void rayCastExternal(const TREE& tree, const hkcdRay& ray, QUERY& query);

    template <typename TREE, typename QUERY>
    static hkUint32 visible(const TREE& tree, const hkcdRay& ray, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14157cd30
void hknpCompressedMeshShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    const hknpCompressedMeshShapeData* data = m_data;
    hknpCompressedMeshShapeInternals::RayCastQuery<0> cmsQuery(queryContext, query, this, &data->m_meshTree, targetShapeFilterData, targetShapeInfo, collector);
    const hkcdRay& ray = query.m_ray;
    hknpCompressedMeshShapeInternals::RayCastQuery<1>& cmsVisibilityQuery = reinterpret_cast<hknpCompressedMeshShapeInternals::RayCastQuery<1>&>(cmsQuery);
    if (data->m_simdTree.m_nodes[1].m_lx.lessEqual(data->m_simdTree.m_nodes[1].m_hx).anyIsSet())
    {
        if (collector->m_hints & 1)
        {
            data->m_simdTree.rayCast(ray, cmsVisibilityQuery, true, 1);
        }
        else
        {
            data->m_simdTree.rayCast(ray, cmsQuery, false, 1);
        }
    }
    else
    {
        if (collector->m_hints & 1)
        {
            hkcdDynamicQueries64::visible(data->m_meshTree, ray, cmsVisibilityQuery);
        }
        else
        {
            hkcdDynamicQueries64::rayCastExternal(data->m_meshTree, ray, cmsQuery);
        }
    }
}
}   // namespace f4m_14157cd30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14157cea0
namespace f4m_14157cea0 {
extern void* DAT_142dbe090[];

struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    void clear();

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkGeometryUtils {
    static void weldVertices(hkGeometry& geometry, float threshold);
};

class hknpShapeKeyMask;

class hknpShape {
public:
    enum ConvexRadiusDisplayMode {
        CONVEX_RADIUS_DISPLAY_NONE = 0
    };

    struct BuildSurfaceGeometryConfig {
        ConvexRadiusDisplayMode m_radiusMode;
        hkBool m_storeShapeKeyInTriangleMaterial;
        hknpShapeKeyMask* m_shapeKeyMask;
        int m_levelOfDetail;
    };
};

template <typename T1, typename T2, int A, int B>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun {};

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree {
    struct CustomGeometryConverter {
        void* m_vtable;
        int m_radiusMode;
        float m_convexRadius;

        CustomGeometryConverter(int radiusMode, float convexRadius)
            : m_vtable(DAT_142dbe090)
            , m_radiusMode(radiusMode)
            , m_convexRadius(convexRadius)
        {}
    };

    enum TriangleMaterial {
        MATERIAL_NONE = 0,
        MATERIAL_SHAPE_KEY = 1
    };

    void convertToGeometry(
        int sectionIndex,
        hkGeometry& geometryOut,
        const CustomGeometryConverter& converter,
        bool useSectionTransform,
        bool append,
        TriangleMaterial material) const;

    void convertToGeometry(
        hkGeometry& geometryOut,
        const CustomGeometryConverter& converter,
        bool useSectionTransform,
        bool append,
        TriangleMaterial material) const
    {
        geometryOut.clear();
        geometryOut.m_triangles.reserve(geometryOut.m_triangles.getSize() + m_numPrimitives);
        geometryOut.m_vertices.reserve(geometryOut.m_vertices.getSize() + m_numPrimitives * 3);
        for (int i = 0; i < m_numSections; ++i) {
            convertToGeometry(i, geometryOut, converter, useSectionTransform, append, material);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int m_numPrimitives;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    int m_numSections;
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeData {
    uint64_t unk00;
    uint64_t unk08;
    hknpCompressedMeshShapeTree m_meshTree;

    const hknpCompressedMeshShapeTree& getMesh() const { return m_meshTree; }
};

class hknpCompressedMeshShape {
public:
    virtual hkResult buildSurfaceGeometry(
        const hknpShape::BuildSurfaceGeometryConfig& config,
        hkGeometry* geometryOut) const;

    uint64_t unk08;
    uint32_t unk10;
    float m_convexRadius;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157cea0
hkResult hknpCompressedMeshShape::buildSurfaceGeometry(
    const hknpShape::BuildSurfaceGeometryConfig& config,
    hkGeometry* geometryOut) const
{
    hknpCompressedMeshShapeTree::CustomGeometryConverter converter(config.m_radiusMode, m_convexRadius);
    hknpCompressedMeshShapeTree::TriangleMaterial triangleMaterial =
        hknpCompressedMeshShapeTree::MATERIAL_NONE;
    if (config.m_storeShapeKeyInTriangleMaterial) {
        triangleMaterial = hknpCompressedMeshShapeTree::MATERIAL_SHAPE_KEY;
    }
    const hknpCompressedMeshShapeTree& mesh = m_data->getMesh();
    geometryOut->clear();
    geometryOut->m_triangles.reserve(geometryOut->m_triangles.getSize() + mesh.m_numPrimitives);
    geometryOut->m_vertices.reserve(geometryOut->m_vertices.getSize() + mesh.m_numPrimitives * 3);
    for (int i = 0; i < mesh.m_numSections; ++i) {
        mesh.convertToGeometry(i, *geometryOut, converter, true, false, triangleMaterial);
    }
    hkGeometryUtils::weldVertices(*geometryOut, 0.0f);
    return HK_SUCCESS;
}
}   // namespace f4m_14157cea0
