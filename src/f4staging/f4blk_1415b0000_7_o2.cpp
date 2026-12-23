// src/f4staging/f4blk_1415b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x1415b70b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b70b0 {
// src: PC_PDB_2019 0x1415b70b0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, RayCastWrapperExternal<RayCastQuery<0>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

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
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace f4m_1415b70b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b7270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b7270 {
// src: PC_PDB_2019 0x1415b7270
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, VisibilityWrapper<RayCastQuery<1>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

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
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace f4m_1415b7270
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b7430
namespace f4m_1415b7430 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct GetClosestPointsToConvexQueryScaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415cc290(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415cc290(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7430
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b7430

// @f4 0x1415b75e0
namespace f4m_1415b75e0 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct GetClosestPointsToHeightFieldQueryScaled0 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415cc6f0(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415cc6f0(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b75e0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b75e0

// @f4 0x1415b7790
namespace f4m_1415b7790 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct GetClosestPointsToHeightFieldQueryScaled1 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415ccb50(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415ccb50(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7790
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b7790

// @f4 0x1415b7940
namespace f4m_1415b7940 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct GetClosestPointsToHeightFieldQueryScaled2 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415ccf50(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415ccf50(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7940
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b7940

// @f4 0x1415b7af0
namespace f4m_1415b7af0 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct GetClosestPointsToHeightFieldQueryUnscaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415cd3c0(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415cd3c0(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7af0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b7af0

// @f4 0x1415b7ca0
namespace f4m_1415b7ca0 {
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

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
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

struct ShapeCastQueryScaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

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

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void FUN_1415cd7c0(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            FUN_1415cd7c0(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7ca0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_1415b7ca0
