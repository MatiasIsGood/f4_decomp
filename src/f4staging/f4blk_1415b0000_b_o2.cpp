// src/f4staging/f4blk_1415b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x1415bb060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bb060 {
// src: PC_PDB_2019 0x1415bb060
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, AabbCastWrapperExternal<ShapeCastQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct ShapeCastQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bb060
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bb1f0
namespace f4m_1415bb1f0 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNearMissAabbWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415c4e50(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    FUN_1415c4e50(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb1f0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415bb1f0

// @f4 0x1415bb390
namespace f4m_1415bb390 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNearMissAabbWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415c5580(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    FUN_1415c5580(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb390
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415bb390

// @f4 0x1415bb530
namespace f4m_1415bb530 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator>  > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNoEarlyExitWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415c5de0(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    FUN_1415c5de0(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb530
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415bb530

// @f4 0x1415bb6d0
namespace f4m_1415bb6d0 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNoEarlyExitWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415c6400(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    FUN_1415c6400(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb6d0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415bb6d0

// @f4 0x1415bb870
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bb870 {
// src: PC_PDB_2019 0x1415bb870
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, ClosestFromAabbWrapper<GetClosestPointsToConvexQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToConvexQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct ClosestFromAabbWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bb870
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bba00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bba00 {
// src: PC_PDB_2019 0x1415bba00
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, RayCastWrapperExternal<RayCastQuery<0>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct RayCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bba00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbb90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bbb90 {
// src: PC_PDB_2019 0x1415bbb90
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, VisibilityWrapper<RayCastQuery<1>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct VisibilityWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bbb90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbd20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bbd20 {
// src: PC_PDB_2019 0x1415bbd20
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToConvexQueryScaled>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToConvexQueryScaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bbd20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbeb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bbeb0 {
// src: PC_PDB_2019 0x1415bbeb0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled0>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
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
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToHeightFieldQueryScaled0
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0 QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace f4m_1415bbeb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
