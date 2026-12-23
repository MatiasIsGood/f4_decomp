// src/f4staging/f4blk_1415a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415ae170
namespace f4m_1415ae170 {
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { AABB = 5 };
}
class hknpBody;
class hknpShape {};
class hknpWorld;
struct hknpBodyIdPair;
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned key, bool enabled);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned key) const;
};
struct hknpMaterialId {
  unsigned short m_value;
  hknpMaterialId() : m_value(0xffff) {}
  explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUint64> m_userData;
};
struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  struct ShapeKeyPath {
    unsigned m_key;
    int m_size;
  } m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const void *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
struct hknpAabbQuery {
  const hknpCollisionFilter *m_filter;
  hknpQueryFilterData m_filterData;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_shapeData[0x68];
  struct {
    hkArray<unsigned> m_words;
    int m_numBits;
    bool get(int i) const {
      return ((m_words.begin()[hkLong(int(i)) >> 5] >> (i & 31)) & 1) != 0;
    }
  } m_quadIsFlat;
};
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_xyz[3], m_data;
};
class DynamicStorage4 {};
template <class Storage> class Tree {
public:
  struct Slot {
    hkAabb m_aabb;
    int m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis4 *m_node;
  };
  template <class Query>
  void processLeaf(Query &q, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> Tree4;
class hkcdStaticMeshTreeBase {
public:
  char m_volumeTree[0x30];
  int m_numPrimitiveKeys, m_bitsPerKey;
  struct Section {
    char m_geometry[0x54];
    unsigned m_dataRuns;
  };
  struct Primitive {
    unsigned char m_indices[4];
  };
};
struct hknpCompressedMeshShapeTreeDataRun {
  unsigned short m_value;
  unsigned char m_index, m_count;
};
struct MeshDecoder {
  hkVector4f m_sharedParms[2], m_packedParms[2];
  const hkcdStaticMeshTreeBase *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const void *m_packedVertices, *m_sharedVertices, *m_sharedVerticesIndex;
  const hknpCompressedMeshShapeTreeDataRun *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
};
class hkcdSimdTree {
public:
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *leaves, int count) = 0;
  };
};
class hknpCompressedMeshShapeInternals {
public:
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const void *m_mask;
  };
  template <class Collector>
  struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery {
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    Collector *m_collector;

    unsigned processLeafNmp(const Tree4::NodeContext &leaf, hkAabb *nmpAabb);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct AabbOverlapsNearMissAabbWrapper {
    Q &m_query;
    hkAabb m_aabb, m_nearMissAabb;
    template <class Leaf> void processLeaf(const Leaf &leaf);
  };
  template <class Q, int Mode> struct UnaryTrampoline {
    template <class Tree, class S, class Wrapper>
    static void processLeaf(const Tree &tree, S &stack, Wrapper &query,
                            const Tree4::NodeContext &context);
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::AabbOverlapsNearMissAabbWrapper<MeshQuery> NearMissWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64, Tree4::Slot> QueryStack;
// src: PC_PDB_2019 0x1415ae170
template <>
template <>
template <>
void Queries::UnaryTrampoline<Queries, 0>::processLeaf<
    hkcdStaticMeshTreeBase::Section, QueryStack, NearMissWrapper>(
    const hkcdStaticMeshTreeBase::Section &tree, QueryStack &stack,
    NearMissWrapper &query, const Tree4::NodeContext &context) {
  MeshQuery &q = query.m_query;
  const Tree4::NodeContext &leaf = context;
  unsigned index = leaf.m_node->m_data >> 1;
  const hkcdStaticMeshTreeBase::Primitive &primitive =
      q.m_decoder.m_primitives[index];
  int d = primitive.m_indices[3], c = primitive.m_indices[2],
      b = primitive.m_indices[1];
  int type;
  if (d == c)
    type = c == b ? 3 : 1;
  else {
    if (primitive.m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
      return;
    type = 2;
  }
  unsigned primitiveKey =
      (unsigned(q.m_decoder.m_sectionIndex) << 8) | (index * 2);
  int count = 1;
  if (type == 2 && (!q.m_targetShape->m_quadIsFlat.m_numBits ||
                    !q.m_targetShape->m_quadIsFlat.get(primitiveKey >> 1)))
    count = 2;
  for (int i = 0; i < count; ++i, ++primitiveKey) {
    unsigned subKey = primitiveKey;
    if (q.m_targetShapeInfo->m_shapeKeyMask &&
        !q.m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(
            subKey << q.m_bitsShift))
      continue;
    const hknpShapeQueryInfo &target = *q.m_targetShapeInfo;
    int newSize =
        target.m_shapeKeyPath.m_size + q.m_decoder.m_mesh->m_bitsPerKey;
    unsigned key = (((subKey + 1) << (sizeof(unsigned) * 8 - newSize)) - 1) |
                   (DAT_142dbe8c0[target.m_shapeKeyPath.m_size] &
                    target.m_shapeKeyPath.m_key);
    if (q.m_queryContext->m_shapeTagCodec) {
      const hknpShapeTagCodec *codec = q.m_shapeTagCodec;
      const hknpCompressedMeshShapeTreeDataRun *runs =
          q.m_decoder.m_primitiveDataRuns;
      const hknpCompressedMeshShapeTreeDataRun *found = 0;
      int lo = 0, hi = (q.m_decoder.m_section->m_dataRuns & 255) - 1;
      int span;
      while ((span = hi - lo + 1) > 4) {
        int mid = (lo + hi) >> 1;
        const hknpCompressedMeshShapeTreeDataRun &run = runs[mid];
        int offset = index - run.m_index;
        if (offset >= 0) {
          if (offset < run.m_count) {
            found = runs + mid;
            goto haveRun;
          }
          lo = mid + 1;
        } else
          hi = mid;
      }
      {
        const hknpCompressedMeshShapeTreeDataRun *run = runs + lo;
        for (int j = 0; j < span; ++j, ++run) {
          int offset = index - run->m_index;
          if (offset >= 0 && offset < run->m_count) {
            found = run;
            break;
          }
        }
      }
    haveRun:
      unsigned short tag = found->m_value;
      hknpQueryFilterData data = *q.m_targetShapeFilterData;
      codec->decode(
          tag, hknpCollisionQueryType::AABB, q.m_targetShapeInfo->m_body,
          q.m_targetShapeInfo->m_rootShape, q.m_targetShape, key, 0, &data);
      const hknpCollisionFilter *filter = q.m_query->m_filter;
      if (filter) {
        hknpCollisionFilter::FilterInput a;
        a.m_filterData.m_materialId = q.m_query->m_filterData.m_materialId;
        a.m_filterData.m_collisionFilterInfo =
            q.m_query->m_filterData.m_collisionFilterInfo;
        a.m_filterData.m_userData = q.m_query->m_filterData.m_userData;
        a.m_body = q.m_queryShapeInfo->m_body;
        a.m_rootShape = q.m_queryShapeInfo->m_rootShape;
        a.m_parentShape = q.m_queryShapeInfo->m_parentShape;
        a.m_shapeKey = q.m_queryShapeInfo->m_shapeKeyPath.m_key;
        a.m_shape = 0;
        hknpCollisionFilter::FilterInput b;
        b.m_filterData.m_materialId = data.m_materialId;
        b.m_filterData.m_collisionFilterInfo = data.m_collisionFilterInfo;
        b.m_filterData.m_userData = data.m_userData;
        b.m_body = q.m_targetShapeInfo->m_body;
        b.m_rootShape = q.m_targetShapeInfo->m_rootShape;
        b.m_shapeKey = key;
        b.m_parentShape = q.m_targetShape;
        b.m_shape = 0;
        if (!q.m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::AABB, true, a, b))
          continue;
      }
    }
    q.m_collector->pushBack(key);
  }
}
}   // namespace f4m_1415ae170

// @f4 0x1415ae530
namespace f4m_1415ae530 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}


namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x1415ae530
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void FUN_1415ae530(const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_1415ae530

// @f4 0x1415aea50
namespace f4m_1415aea50 {
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { AABB = 5 };
}
class hknpBody;
class hknpShape {};
class hknpWorld;
struct hknpBodyIdPair;
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned key, bool enabled);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned key) const;
};
struct hknpMaterialId {
  unsigned short m_value;
  hknpMaterialId() : m_value(0xffff) {}
  explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUint64> m_userData;
};
struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  struct ShapeKeyPath {
    unsigned m_key;
    int m_size;
  } m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const void *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
struct hknpAabbQuery {
  const hknpCollisionFilter *m_filter;
  hknpQueryFilterData m_filterData;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_shapeData[0x68];
  struct {
    hkArray<unsigned> m_words;
    int m_numBits;
    bool get(int i) const {
      return ((m_words.begin()[hkLong(int(i)) >> 5] >> (i & 31)) & 1) != 0;
    }
  } m_quadIsFlat;
};
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_xyz[3], m_data;
};
class DynamicStorage4 {};
template <class Storage> class Tree {
public:
  struct Slot {
    hkAabb m_aabb;
    int m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis4 *m_node;
  };
  template <class Query>
  void processLeaf(Query &q, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> Tree4;
class hkcdStaticMeshTreeBase {
public:
  char m_volumeTree[0x30];
  int m_numPrimitiveKeys, m_bitsPerKey;
  struct Section {
    char m_geometry[0x54];
    unsigned m_dataRuns;
  };
  struct Primitive {
    unsigned char m_indices[4];
  };
};
struct hknpCompressedMeshShapeTreeDataRun {
  unsigned short m_value;
  unsigned char m_index, m_count;
};
struct MeshDecoder {
  hkVector4f m_sharedParms[2], m_packedParms[2];
  const hkcdStaticMeshTreeBase *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const void *m_packedVertices, *m_sharedVertices, *m_sharedVerticesIndex;
  const hknpCompressedMeshShapeTreeDataRun *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
};
class hkcdSimdTree {
public:
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *leaves, int count) = 0;
  };
};
class hknpCompressedMeshShapeInternals {
public:
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const void *m_mask;
  };
  template <class Collector>
  struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery {
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    Collector *m_collector;

    unsigned processLeafNmp(const Tree4::NodeContext &leaf, hkAabb *nmpAabb);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct AabbOverlapsNoEarlyExitWrapper {
    Q &m_query;
    hkAabb m_aabb;
    template <class Leaf> void processLeaf(const Leaf &leaf);
  };
  template <class Q, int Mode> struct UnaryTrampoline {
    template <class Tree, class S, class Wrapper>
    static void processLeaf(const Tree &tree, S &stack, Wrapper &query,
                            const Tree4::NodeContext &context);
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::AabbOverlapsNoEarlyExitWrapper<MeshQuery> OverlapWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64, Tree4::Slot> QueryStack;
// src: PC_PDB_2019 0x1415aea50
template <>
template <>
template <>
void Queries::UnaryTrampoline<Queries, 0>::processLeaf<
    hkcdStaticMeshTreeBase::Section, QueryStack, OverlapWrapper>(
    const hkcdStaticMeshTreeBase::Section &tree, QueryStack &stack,
    OverlapWrapper &query, const Tree4::NodeContext &context) {
  MeshQuery &q = query.m_query;
  const Tree4::NodeContext &leaf = context;
  unsigned index = leaf.m_node->m_data >> 1;
  const hkcdStaticMeshTreeBase::Primitive &primitive =
      q.m_decoder.m_primitives[index];
  int d = primitive.m_indices[3], c = primitive.m_indices[2],
      b = primitive.m_indices[1];
  int type;
  if (d == c)
    type = c == b ? 3 : 1;
  else {
    if (primitive.m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
      return;
    type = 2;
  }
  unsigned primitiveKey =
      (unsigned(q.m_decoder.m_sectionIndex) << 8) | (index * 2);
  int count = 1;
  if (type == 2 && (!q.m_targetShape->m_quadIsFlat.m_numBits ||
                    !q.m_targetShape->m_quadIsFlat.get(primitiveKey >> 1)))
    count = 2;
  for (int i = 0; i < count; ++i, ++primitiveKey) {
    unsigned subKey = primitiveKey;
    if (q.m_targetShapeInfo->m_shapeKeyMask &&
        !q.m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(
            subKey << q.m_bitsShift))
      continue;
    const hknpShapeQueryInfo &target = *q.m_targetShapeInfo;
    int newSize =
        target.m_shapeKeyPath.m_size + q.m_decoder.m_mesh->m_bitsPerKey;
    unsigned key = (((subKey + 1) << (sizeof(unsigned) * 8 - newSize)) - 1) |
                   (DAT_142dbe8c0[target.m_shapeKeyPath.m_size] &
                    target.m_shapeKeyPath.m_key);
    if (q.m_queryContext->m_shapeTagCodec) {
      const hknpShapeTagCodec *codec = q.m_shapeTagCodec;
      const hknpCompressedMeshShapeTreeDataRun *runs =
          q.m_decoder.m_primitiveDataRuns;
      const hknpCompressedMeshShapeTreeDataRun *found = 0;
      int lo = 0, hi = (q.m_decoder.m_section->m_dataRuns & 255) - 1;
      int span;
      while ((span = hi - lo + 1) > 4) {
        int mid = (lo + hi) >> 1;
        const hknpCompressedMeshShapeTreeDataRun &run = runs[mid];
        int offset = index - run.m_index;
        if (offset >= 0) {
          if (offset < run.m_count) {
            found = runs + mid;
            goto haveRun;
          }
          lo = mid + 1;
        } else
          hi = mid;
      }
      {
        const hknpCompressedMeshShapeTreeDataRun *run = runs + lo;
        for (int j = 0; j < span; ++j, ++run) {
          int offset = index - run->m_index;
          if (offset >= 0 && offset < run->m_count) {
            found = run;
            break;
          }
        }
      }
    haveRun:
      unsigned short tag = found->m_value;
      hknpQueryFilterData data = *q.m_targetShapeFilterData;
      codec->decode(
          tag, hknpCollisionQueryType::AABB, q.m_targetShapeInfo->m_body,
          q.m_targetShapeInfo->m_rootShape, q.m_targetShape, key, 0, &data);
      const hknpCollisionFilter *filter = q.m_query->m_filter;
      if (filter) {
        hknpCollisionFilter::FilterInput a;
        a.m_filterData.m_materialId = q.m_query->m_filterData.m_materialId;
        a.m_filterData.m_collisionFilterInfo =
            q.m_query->m_filterData.m_collisionFilterInfo;
        a.m_filterData.m_userData = q.m_query->m_filterData.m_userData;
        a.m_body = q.m_queryShapeInfo->m_body;
        a.m_rootShape = q.m_queryShapeInfo->m_rootShape;
        a.m_parentShape = q.m_queryShapeInfo->m_parentShape;
        a.m_shapeKey = q.m_queryShapeInfo->m_shapeKeyPath.m_key;
        a.m_shape = 0;
        hknpCollisionFilter::FilterInput b;
        b.m_filterData.m_materialId = data.m_materialId;
        b.m_filterData.m_collisionFilterInfo = data.m_collisionFilterInfo;
        b.m_filterData.m_userData = data.m_userData;
        b.m_body = q.m_targetShapeInfo->m_body;
        b.m_rootShape = q.m_targetShapeInfo->m_rootShape;
        b.m_shapeKey = key;
        b.m_parentShape = q.m_targetShape;
        b.m_shape = 0;
        if (!q.m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::AABB, true, a, b))
          continue;
      }
    }
    q.m_collector->pushBack(key);
  }
}
}   // namespace f4m_1415aea50

// @f4 0x1415aee10
namespace f4m_1415aee10 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 DAT_142dbe8c0[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}


namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x1415aee10
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>,0>::processLeaf<
//     hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>,
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void FUN_1415aee10(const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>& stack,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace f4m_1415aee10
