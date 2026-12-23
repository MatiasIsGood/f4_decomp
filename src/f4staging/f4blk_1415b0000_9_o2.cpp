// src/f4staging/f4blk_1415b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415b9ae0
namespace f4m_1415b9ae0 {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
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
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryScaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class Stack, class Query>
        static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
    template <class TreeA, class TreeB, class Stack, class Query>
    static void binary(bool self, const TreeA&, const TreeB&, Stack&, Query&,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void FUN_141587000(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          ScaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415b9ae0
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processLeaves<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, MeshPairStack, ScaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    MeshPairStack& stack, ScaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    const hkcdStaticTree::Codec3Axis5* nodeB = contextB.m_node;
    const hkcdStaticTree::Codec3Axis5* nodeA = contextA.m_node;
    const hkcdStaticMeshTreeBase::Section& a = treeA.m_sections.begin()[nodeA->getData()];
    const hkcdStaticMeshTreeBase::Section& b = treeB.m_sections.begin()[nodeB->getData()];
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    MeshTreeQueries::binary(self, a, b, stack, query, 0, 0);
}
}   // namespace f4m_1415b9ae0

// @f4 0x1415b9dd0
namespace f4m_1415b9dd0 {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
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
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryUnscaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class Stack, class Query>
        static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
    template <class TreeA, class TreeB, class Stack, class Query>
    static void binary(bool self, const TreeA&, const TreeB&, Stack&, Query&,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled UnscaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void FUN_141587000(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          UnscaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415b9dd0
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processLeaves<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, MeshPairStack, UnscaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    MeshPairStack& stack, UnscaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    const hkcdStaticTree::Codec3Axis5* nodeB = contextB.m_node;
    const hkcdStaticTree::Codec3Axis5* nodeA = contextA.m_node;
    const hkcdStaticMeshTreeBase::Section& a = treeA.m_sections.begin()[nodeA->getData()];
    const hkcdStaticMeshTreeBase::Section& b = treeB.m_sections.begin()[nodeB->getData()];
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    MeshTreeQueries::binary(self, a, b, stack, query, 0, 0);
}
}   // namespace f4m_1415b9dd0
