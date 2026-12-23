// src/f4staging/f4blk_1415b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415b65f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b65f0 {
// src: PC_PDB_2019 0x1415b65f0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbCastWrapperExternal<ShapeCastQueryUnscaled>>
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace f4m_1415b65f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b67b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b67b0 {
// src: PC_PDB_2019 0x1415b67b0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNearMissAabbWrapper<AabbOverlaps<hkArray<hkUint32>>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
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
    template <typename COLLECTOR>
    struct AabbOverlaps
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

        hkVector4 m_aabbMin;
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
    struct AabbOverlapsNearMissAabbWrapper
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
template <typename T, typename A> class hkArray;
struct hkContainerHeapAllocator;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace f4m_1415b67b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6980
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b6980 {
// src: PC_PDB_2019 0x1415b6980
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNearMissAabbWrapper<AabbOverlaps<hknpCollisionQueryCollector>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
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
    template <typename COLLECTOR>
    struct AabbOverlaps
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

        hkVector4 m_aabbMin;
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
    struct AabbOverlapsNearMissAabbWrapper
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
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace f4m_1415b6980
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6b50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b6b50 {
// src: PC_PDB_2019 0x1415b6b50
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNoEarlyExitWrapper<AabbOverlaps<hkArray<hkUint32>>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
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
    template <typename COLLECTOR>
    struct AabbOverlaps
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

        hkVector4 m_aabbMin;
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
    struct AabbOverlapsNoEarlyExitWrapper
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
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace f4m_1415b6b50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6d20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b6d20 {
// src: PC_PDB_2019 0x1415b6d20
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNoEarlyExitWrapper<AabbOverlaps<hknpCollisionQueryCollector>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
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
    template <typename COLLECTOR>
    struct AabbOverlaps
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

        hkVector4 m_aabbMin;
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
    struct AabbOverlapsNoEarlyExitWrapper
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
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace f4m_1415b6d20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6ef0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415b6ef0 {
// src: PC_PDB_2019 0x1415b6ef0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, ClosestFromAabbWrapper<GetClosestPointsToConvexQueryUnscaled>>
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
typedef hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace f4m_1415b6ef0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
