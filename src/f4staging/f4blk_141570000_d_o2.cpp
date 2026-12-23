// src/f4staging/f4blk_141570000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14157db80
#pragma push_macro("g_vectorfConstants")
namespace f4m_14157db80 {
#define g_vectorfConstants DAT_143828450

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;
};
struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask* m_mask;
    int m_levelOfDetail;
    GetShapeKeysConfig() : m_mask(0), m_levelOfDetail(0) {}
};

struct hknpShapeKeyIterator {
    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned m_keys[256];
    int m_numKeys, m_index;
    explicit hknpShapeKeyIterator(const hknpShape* shape, const hknpShape::GetShapeKeysConfig& config = hknpShape::GetShapeKeysConfig())
        : m_shape(shape), m_config(config) { fetch(~0u); }
    void fetch(unsigned previous) {
        m_keys[0] = ~0u;
        m_numKeys = m_shape->getShapeKeys(m_keys, 256, previous, m_config);
        m_index = 0;
    }
    void next() {
        ++m_index;
        if (m_numKeys == 256 && m_index >= m_numKeys)
            fetch(m_keys[255]);
    }
};

extern const __m128i DAT_142dbe6d0;
extern const __m128i DAT_142dbe6c0;
extern const __m128i DAT_142dbe6b0;
extern const __m128i DAT_142dbe6a0;
extern const __m128i DAT_142dbe690;
extern const __m128i DAT_142dbe680;

extern const hkVector4f DAT_14382ab70;
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void setDomain(const hkAabb& domain) {
      offset.load<4, HK_IO_SIMD_ALIGNED>(&domain.m_min(0));
      scale.setSub(domain.m_max, domain.m_min);
      scale.mul(DAT_14382ab70);
    }
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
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
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

template <class Packed, class Shared, int PackedBits, int SharedBits>
struct hkcdStaticMeshTreeCommonConfig {};
struct hknpCompressedMeshShapeTreeDataRun;

template <class Config, class DataRun> struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<DataRun> m_primitiveDataRuns;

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

    __forceinline void setSection(int sectionIndex) {
      if (sectionIndex != m_sectionIndex) {
        m_section = m_mesh->m_sections.begin() + sectionIndex;
        m_sectionIndex = sectionIndex;
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                                (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        m_packedParms.load(m_section->m_codecParms);
        m_sharedVerticesIndex -= int(m_section->m_sharedVertices.m_data & 255u);
      }
    }
    __forceinline void decodeVertex(int index, hkVector4f &out) const {
      if (index >= m_firstSharedIndex) {
        const __m128i bits = _mm_castpd_si128(_mm_load_sd(
            reinterpret_cast<const double *>(m_sharedVertices + m_sharedVerticesIndex[index])));
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 10), 0x55), DAT_142dbe6a0);
        __m128i y = _mm_and_si128(_mm_srli_epi32(_mm_slli_si128(bits, 2), 5), DAT_142dbe690);
        __m128i x = _mm_and_si128(bits, DAT_142dbe680);
        out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                           m_sharedParms.scale.m_quad),
                                m_sharedParms.offset.m_quad);
      } else {
        const __m128i bits =
            _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(m_packedVertices + index)));
        __m128i z = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 22), 0), DAT_142dbe6d0);
        __m128i y = _mm_and_si128(_mm_shuffle_epi32(_mm_srli_epi32(bits, 11), 0), DAT_142dbe6c0);
        __m128i x = _mm_and_si128(bits, DAT_142dbe6b0);
        out.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_or_si128(_mm_or_si128(z, x), y)),
                                           m_packedParms.scale.m_quad),
                                m_packedParms.offset.m_quad);
      }
    }
  };
};
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, hkUint64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>
    MeshTree;

template<class Words> struct hkBitFieldStorage {
    Words m_words;
    int m_numBits;
};
template<class Storage> class hkBitFieldBase {
public:
    Storage m_storage;
    void setSizeAndFill(int startBit, int numNewBits, int fillValue);
    void set(int bit) { m_storage.m_words[hkLong(bit) >> 5] |= 1u << (bit & 31); }
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
    MeshTree m_meshTree;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape {
    const hknpCompressedMeshShapeData* m_data;
    hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned> > > m_quadIsFlat;
protected:
    void mergeCoplanarTriangles(float tolerance);
};
namespace hkcdTriangleUtil {
    unsigned checkForFlatConvexQuad(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, float);
}
// src: REASONED, merge coplanar triangle pairs in a compressed mesh
void hknpCompressedMeshShape::mergeCoplanarTriangles(float tolerance) {
    m_quadIsFlat.setSizeAndFill(0, (int(m_data->m_meshTree.m_maxKeyValue) + 2) >> 1, 0);
    for (hknpShapeKeyIterator it(this); it.m_index < it.m_numKeys; it.next()) {
        const MeshTree& tree = m_data->m_meshTree;
        unsigned primitiveKey = it.m_keys[it.m_index] >> (hkUlong(32) - m_numShapeKeyBits);
        int sectionIndex = primitiveKey >> 8;
        int primitiveIndex = (primitiveKey >> 1) & 127;
        MeshTree::Decoder decoder;
        decoder.m_packedParms.offset.setZero();
        decoder.m_packedParms.scale.setZero();
        decoder.m_primitives = 0;
        decoder.m_packedVertices = 0;
        decoder.m_sharedVertices = 0;
        decoder.m_sharedVerticesIndex = 0;
        decoder.m_mesh = &tree;
        decoder.m_sectionIndex = -1;
        decoder.m_firstSharedIndex = 0;
        decoder.m_sharedParms.setDomain(tree.m_domain);
        decoder.setSection(sectionIndex);

        const MeshTree::Primitive& primitive = decoder.m_primitives[primitiveIndex];
        const unsigned char* v = primitive.m_indices;
        if (primitive.getType() != MeshTree::Primitive::QUAD)
            continue;
        hkVector4f vertices[4];
        vertices[0].setZero();
        vertices[1].setZero();
        vertices[2].setZero();
        vertices[3].setZero();
        decoder.decodeVertex(v[0], vertices[0]);
        decoder.decodeVertex(v[1], vertices[1]);
        decoder.decodeVertex(v[2], vertices[2]);
        decoder.decodeVertex(v[3], vertices[3]);
        if (hkcdTriangleUtil::checkForFlatConvexQuad(vertices[0], vertices[1], vertices[2], vertices[3], tolerance))
            m_quadIsFlat.set(primitiveKey >> 1);
        it.next();
    }
}
}   // namespace f4m_14157db80
#pragma pop_macro("g_vectorfConstants")
