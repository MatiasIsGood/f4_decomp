// src/f4staging/f4blk_1415c0000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x1415cf840
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415cf840 {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern const hkIntVector DAT_143830df0;
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
};
struct Codec3Axis5 : Codec3Axis {
  unsigned char m_hiData, m_loData;
  hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
  int branchOffset() const { return (((m_hiData & 127) << 8) | m_loData) * 2; }
};
struct Codec3Axis4;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  struct Slot {
    friend hkBool::CompileTimeTrueType operator==(const Slot &,
                                                   const hkTrait::TypeIsPod &);
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis5 *m_node;
  };
  void fetchChildren(const NodeContext &context,
                     NodeContext (&children)[2]) const {
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + context.m_node->branchOffset();
    hkVector4f scale;
    scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());
    children[0].m_node = this->m_nodes.begin() + children[0].m_index;
    children[1].m_node = this->m_nodes.begin() + children[1].m_index;
    const hkAabb &parent = context.m_aabb;
    const hkIntVector &mask = DAT_143830df0;
    hkVector4f hi0, lo0, hi1, lo1;
    hkIntVector packed0;
    packed0.loadNotAligned<1>(
        reinterpret_cast<const hkUint32 *>(children[0].m_node->m_xyz));
    packed0.setSplit8To32(packed0);
    hkIntVector packed1;
    packed1.loadNotAligned<1>(
        reinterpret_cast<const hkUint32 *>(children[1].m_node->m_xyz));
    packed1.setSplit8To32(packed1);
    hkIntVector highBits0;
    highBits0.setShiftRight32<4>(packed0);
    hkIntVector lowBits0;
    lowBits0.setAnd(packed0, mask);
    hkIntVector highBits1;
    highBits1.setShiftRight32<4>(packed1);
    hkIntVector lowBits1;
    lowBits1.setAnd(packed1, mask);
    highBits0.convertS32ToF32(hi0);
    lowBits0.convertS32ToF32(lo0);
    highBits1.convertS32ToF32(hi1);
    lowBits1.convertS32ToF32(lo1);
    hi0.mul(hi0);
    lo0.mul(lo0);
    hi1.mul(hi1);
    lo1.mul(lo1);
    children[0].m_aabb.m_min.setAddMul(parent.m_min, hi0, scale);
    children[0].m_aabb.m_max.setSubMul(parent.m_max, lo0, scale);
    children[1].m_aabb.m_min.setAddMul(parent.m_min, hi1, scale);
    children[1].m_aabb.m_max.setSubMul(parent.m_max, lo1, scale);
  }
  template <class OtherSlot>
  void setContextFromSlot(NodeContext &context, const OtherSlot &slot) const {
    context.m_index = slot.m_index;
    context.m_node = this->m_nodes.begin() + slot.m_index;
    context.m_aabb = slot.m_aabb;
  }
  template <class OtherSlot>
  static void setSlotFromContext(OtherSlot &slot, const NodeContext &context) {
    slot.m_aabb = context.m_aabb;
    slot.m_index = context.m_index;
  }
};
} // namespace hkcdStaticTree
struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    unsigned char m_indices[4];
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

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void
  setSection(const hkcdStaticMeshTreeBase::Section &section) {
    const hkcdStaticMeshTreeBase::Section *sections =
        m_mesh->m_sections.begin();
    const int index = static_cast<int>(&section - sections);
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = m_mesh->m_sections.begin() + index;
    m_sectionIndex = m_nodeSectionIndex = index;
    m_packedVertices =
        m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
    m_sharedVertices =
        m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() +
                          (hkUlong(m_section->m_dataRuns.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() +
                   (hkUlong(m_section->m_primitives.m_data) >> 8);
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex =
        m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
} // namespace hknpCompressedMeshShapeInternals
struct hknpCompressedMeshShapeData {
  char referenceHeader[16];
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape {
public:
  char m_compositeShape[96];
  hknpCompressedMeshShapeData *m_data;
};
namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
  const void *m_vtable;
  const hknpCompressedMeshShape *m_shape;
  hkArray<unsigned> m_filter;
  bool enabled(int node) const {
    int base = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
    return ((m_filter.begin()[hkLong(base) + node / 32] >> (node % 32)) & 1) !=
           0;
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const KeyMask *m_mask;
};
} // namespace hknpCompressedMeshShapeInternals
struct hknpCollisionQueryCollector : hkBaseObject {
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
namespace hknpCompressedMeshShapeInternals {
struct ShapeCastQueryBase : BaseUnaryQuery {
  hkTransformf m_queryToMesh;
  void *m_queryContext;
  const void *m_query, *m_queryShapeInfo, *m_targetShapeFilterData,
      *m_targetShapeTagCodec, *m_targetShapeInfo, *m_targetShape;
  bool m_queryAndTargetSwapped;
  hknpCollisionQueryCollector *m_collector;
};
struct ShapeCastQueryUnscaled : ShapeCastQueryBase {};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;
};
namespace hkcdTreeQueriesStacks {
template <int C, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct BaseWrapper {
    Q *m_query;
  };
  template <class Q> struct AabbCastWrapperExternal : BaseWrapper<Q> {
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
    static __forceinline void getInterval(const hkAabb &interval,
                                          hkSimdFloat32Parameter limit,
                                          hkSimdFloat32 &nearTime,
                                          hkSimdFloat32 &farTime) {
      hkVector4f lo, hi;
      lo.setMin(interval.m_min, interval.m_max);
      hi.setMax(interval.m_min, interval.m_max);
      nearTime.setMax(lo.horizontalMax<3>(),
                      hkSimdFloat32::getConstant<HK_QUADREAL_0>());
      farTime.setMin(hi.horizontalMin<3>(), limit);
    }
    template <typename NODE_CONTEXT>
    __forceinline int processChildren(const NODE_CONTEXT *children) {
      hkSimdFloat32 d0, d1, end0, end1;
      hkAabb left, right;
      left.m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
      left.m_max.setAdd(m_halfExtent, children[0].m_aabb.m_max);
      right.m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
      right.m_max.setAdd(m_halfExtent, children[1].m_aabb.m_max);
      left.m_min.sub(m_ray.m_origin);
      left.m_max.sub(m_ray.m_origin);
      left.m_min.mul(m_ray.m_invDirection);
      left.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold0 =
          this->m_query->m_collector->m_earlyOutThreshold;
      getInterval(left, threshold0, d0, end0);
      int bit0;
      if (d0.isLessEqual(end0))
        bit0 = 1;
      else
        bit0 = 0;
      right.m_min.sub(m_ray.m_origin);
      right.m_max.sub(m_ray.m_origin);
      right.m_min.mul(m_ray.m_invDirection);
      right.m_max.mul(m_ray.m_invDirection);
      const hkSimdFloat32 threshold1 =
          this->m_query->m_collector->m_earlyOutThreshold;
      getInterval(right, threshold1, d1, end1);
      int bit1;
      if (d1.isLessEqual(end1))
        bit1 = 2;
      else
        bit1 = 0;
      const int mask = bit0 | bit1;
      if (mask == 3)
        m_selectResult = d1.isLess(d0) != 0;
      return mask;
    }
  };
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;
typedef hkcdTreeQueriesStacks::Dynamic<64, StackSlot> MeshStack;
typedef Queries::AabbCastWrapperExternal<
    hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
    Cast;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef hknpCompressedMeshShapeTree Mesh;
// src: PC_PDB_2019 0x1415cf840
template <>
template <>
void Queries::unary<Mesh, MeshStack, Cast>(const Mesh &tree,
                                           MeshStack &stackInstance,
                                           Cast &query) {
  if (!tree.m_nodes.getSize())
    return;
  // Q14: references to invDirection and halfExtent before context setup keep context.m_node in r8 and halfExtent loaded once.
  const hkVector4f &invDir = query.m_ray.m_invDirection;
  const hkVector4f &halfExtent = query.m_halfExtent;
  const int stackBase = stackInstance.m_stack.getSize();
  Mesh::NodeContext context;
  context.m_index = 0;
  context.m_node = tree.m_nodes.begin();
  context.m_aabb = tree.m_domain;

  {
    hkSimdFloat32 nearTime, farTime;
    // Q14: local pointer to query.m_query before box setup and by-value limit before getInterval match the 0x141539b90 load-fold order so both loads reuse rcx.
    const hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled *q =
        query.m_query;
    hkAabb box;
    box.m_min.setSub(context.m_aabb.m_min, halfExtent);
    box.m_max.setAdd(halfExtent, context.m_aabb.m_max);
    box.m_min.sub(query.m_ray.m_origin);
    box.m_max.sub(query.m_ray.m_origin);
    // Q14: copy invDir and multiply box.m_min before interval.m_max so lowerTimes loads via rdi into xmm4 and upper stays a memory operand.
    hkVector4f lowerTimes = invDir;
    lowerTimes.mul(box.m_min);
    hkAabb interval;
    interval.m_min = lowerTimes;
    interval.m_max.setMul(box.m_max, invDir);
    const hkSimdFloat32 limit = q->m_collector->m_earlyOutThreshold;
    Cast::getInterval(interval, limit, nearTime, farTime);
    if (!nearTime.isLessEqual(farTime))
      return;
  }
  for (;;) {
    const hkcdStaticTree::Codec3Axis5 &node = *context.m_node;
    if (node.m_hiData & 128) {
      Mesh::NodeContext children[2];
      tree.fetchChildren(context, children);
      int mask = query.processChildren(children);
      switch (mask) {
      case 0:
        // A miss resumes with the next pending slot.
        goto nextSlot;
      case 1:
        context = children[0];
        continue;
      case 2:
        context = children[1];
        continue;
      case 3: {
        int first = query.m_selectResult;
        StackSlot &slot = stackInstance.m_stack.expandOne();
        tree.setSlotFromContext(slot, children[1 - first]);
        context = children[first];
        continue;
      }
      }
    } else {
      const Section &section = tree.m_sections.begin()[node.getData()];
      if (!query.m_query->m_mask ||
          query.m_query->m_mask->enabled(context.m_index)) {
        query.m_query->m_decoder.setSection(section);
        Queries::unary(section, stackInstance, query);
      }
    }
  nextSlot:
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    const StackSlot &slot = stackInstance.m_stack.back();
    stackInstance.m_stack.popBack();
    tree.setContextFromSlot(context, slot);
  }
}
}   // namespace f4m_1415cf840
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
