// src/f4staging/f4blk_1415d0000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415dcd70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415dcd70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : public hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    virtual ~hkGeometry();
    hkResult appendGeometry(const hkGeometry&, const hkMatrix4f*);
};
class hknpShape {
public:
    enum ConvexRadiusDisplayMode { NONE, PLANAR, ROUNDED };
};
class hknpShapeUtil {
public:
    static hkResult createConvexHullGeometry(const hkVector4f*, int, float,
                                             hknpShape::ConvexRadiusDisplayMode, hkGeometry*, int);
};
class hkGeometryUtils {
public:
    static void createCapsuleGeometry(const hkVector4f&, const hkVector4f&, float, int, int,
                                      const hkTransformf&, hkGeometry&);
    static void createSphere(const hkVector4f&, float, int, hkGeometry*, int);
};

namespace hkcdStaticTree {
struct Codec3Axis4 { hkUint8 m_xyz[3], m_data; };
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
    };
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
        unsigned char m_indices[4];
        Type getType() const {
            const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
            if (d == c) {
                if (c == b)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
                return INVALID;
            return QUAD;
        }
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
};

template<class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRunData { hkUint16 m_data; };
struct hknpCompressedMeshShapeTreeDataRun {
    hknpCompressedMeshShapeTreeDataRunData m_value;
    hkUint8 m_index, m_count;
};
template<class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
    struct Decoder {
        CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree *m_mesh;
        const Section *m_section;
        const Primitive *m_primitives;
        const unsigned *m_packedVertices;
        const hkUint64 *m_sharedVertices;
        const unsigned short *m_sharedVerticesIndex;
        const DataRun *m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

extern const hkQuadReal DAT_14382ab80;
extern const hkQuadReal DAT_14382ab90;
extern const __m128i DAT_142dbe680;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6d0;
extern const char DAT_142dbe0b0[], DAT_142dbe138[], DAT_142dbe150[];

// Packed vertices are stored in 64-bit words. Narrower vertices run in reverse order within each word.
static __forceinline int swap16(int i) { return (i & 0xfffffffc) - (i & 3) + 3; }
static __forceinline int swap32(int i) { return (i & 0xfffffffe) - (i & 1) + 1; }

static __forceinline int findLeaf(const MeshTree::Section* tree, int data)
{
    for (int i = 0; i < tree->m_nodes.getSize(); ++i) {
        const hkcdStaticTree::Codec3Axis4& node = tree->m_nodes[i];
        if (!(node.m_data & 1) && data == (node.m_data >> 1)) {
            return i;
        }
    }
    return -1;
}

static __forceinline void decode16(hkUint16 packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i xyz = _mm_setr_epi32(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode32(const hkUint32* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float*>(packed)));
    const __m128i maskZ = DAT_142dbe6d0, maskY = DAT_142dbe6c0, maskX = DAT_142dbe6b0;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 22), 0), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 11), 0), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline void decode64(const hkUint64* packed, const hkVector4f& origin, const hkVector4f& scale, hkVector4f& out)
{
    const __m128i v = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(packed)));
    const __m128i maskZ = DAT_142dbe6a0, maskY = DAT_142dbe690, maskX = DAT_142dbe680;
    const __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(v, 10), 0x55), maskZ);
    const __m128i x = _mm_and_si128(v, maskX);
    const __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(v, 2), 5), maskY);
    const __m128i xyz = _mm_or_si128(_mm_or_si128(z, x), y);
    out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(xyz), scale.m_quad), origin.m_quad);
}

static __forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(const MeshTree::Decoder& decoder, int primitiveIndex)
{
    const hknpCompressedMeshShapeTreeDataRun* runs = decoder.m_primitiveDataRuns;
    const hknpCompressedMeshShapeTreeDataRun* run = 0;
    int first = 0;
    int last = int(decoder.m_section->m_dataRuns.m_data & 255) - 1;
    int count = last - first + 1;
    while (count > 4) {
        const int middle = (last + first) >> 1;
        const int offset = primitiveIndex - runs[middle].m_index;
        if (offset >= 0) {
            if (offset < runs[middle].m_count) {
                run = &runs[middle];
                return run;
            }
            first = middle + 1;
        } else {
            last = middle;
        }
        count = last - first + 1;
    }
    {
        const hknpCompressedMeshShapeTreeDataRun* current = runs + first;
        for (int i = 0; i < count; ++i, ++current) {
            const int offset = primitiveIndex - current->m_index;
            if (offset >= 0 && offset < current->m_count) {
                run = current;
                break;
            }
        }
    }
    return run;
}

namespace {
class CustomGeometryConverter {
    hknpShape::ConvexRadiusDisplayMode m_radiusMode;
    float m_convexRadius;
public:
    virtual void appendCustomPrimitiveToGeometry(const MeshTree::Decoder&, int, hkGeometry&) const;
};

// src: PC_PDB_2019 0x1415dcd70
void CustomGeometryConverter::appendCustomPrimitiveToGeometry(const MeshTree::Decoder& decoder,
                                                              int primitiveIndex, hkGeometry& geometry) const
{
    const int material = getPrimitiveData(decoder, primitiveIndex)->m_value.m_data;
    hkVector4f origin, maximum;
    {
        hkAabb aabb;
        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        if (primitive.getType() == MeshTree::Primitive::CUSTOM)
            decoder.m_section->getNodeAabb(decoder.m_primitives[primitiveIndex].m_indices[1], aabb);
        else
            decoder.m_section->getNodeAabb(findLeaf(decoder.m_section, primitiveIndex), aabb);

        origin = aabb.m_min;
        maximum = aabb.m_max;
    }

    // The first word holds the vertex count, radius flags, compression method and shape type.
    const hkUint16* header = decoder.m_sharedVerticesIndex + decoder.m_primitives[primitiveIndex].m_indices[0];
    const hkUint16 info = header[0];
    float convexRadius = m_convexRadius;
    if (info & 0xc0)
        convexRadius = reinterpret_cast<const hkHalf*>(header + 2)->getFloat32();
    const int numVertices = hkMath::min2(int(info >> 8), 112);
    const hkUint16 firstPackedVertex = header[1];
    hkVector4f vertices[112];
    switch ((info >> 4) & 3) {
    case 0: {
        const hkUint64* packed = decoder.m_sharedVertices + firstPackedVertex;
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[0]);
            decode64(&packed[i + 1], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode64(&packed[i], decoder.m_sharedParms.offset, decoder.m_sharedParms.scale, vertices[i]);
        }
    } break;
    case 1: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, DAT_14382ab80);
        const hkUint32* packed =
            reinterpret_cast<const hkUint32*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode32(&packed[swap32(i)], origin, scale, out[0]);
            decode32(&packed[swap32(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode32(&packed[swap32(i)], origin, scale, vertices[i]);
        }
    } break;
    case 2: {
        hkVector4f scale;
        scale.setSub(maximum, origin);
        scale.m_quad = _mm_mul_ps(scale.m_quad, DAT_14382ab90);
        const hkUint16* packed =
            reinterpret_cast<const hkUint16*>(decoder.m_sharedVertices + firstPackedVertex);
        int i = 0;
        for (; i < numVertices - 1; i += 2) {
            hkVector4f* out = &vertices[i];
            decode16(packed[swap16(i)], origin, scale, out[0]);
            decode16(packed[swap16(i + 1)], origin, scale, out[1]);
        }
        for (; i < numVertices; ++i) {
            decode16(packed[swap16(i)], origin, scale, vertices[i]);
        }
    } break;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << DAT_142dbe138
             << ((decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] >> 4) & 3)
             << DAT_142dbe150;
        if (hkError::messageError(0x902f09ed, assertBuf, DAT_142dbe0b0, 499)) {
            __debugbreak();
        }
    } break;
    }

    const int type = decoder.m_sharedVerticesIndex[decoder.m_primitives[primitiveIndex].m_indices[0]] & 15;
    switch (type) {
    case 0:
        hkGeometryUtils::createSphere(vertices[0], convexRadius, 12, &geometry, material);
        break;
    case 1: {
        hkGeometry geometryTmp;
        hkGeometryUtils::createCapsuleGeometry(vertices[0], vertices[1], convexRadius, 1, 8,
                                               hkTransformf::getIdentity(), geometryTmp);
        geometry.appendGeometry(geometryTmp, 0);
        break;
    }
    case 2: {
        hkResult result = hknpShapeUtil::createConvexHullGeometry(vertices, numVertices, convexRadius,
                                                                  m_radiusMode, &geometry, material);
        (void)result;
        break;
    }
    }
}
}
}   // namespace f4m_1415dcd70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
