// src/f4staging/f4blk_1415b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415bc040
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bc040 {
// src: PC_PDB_2019 0x1415bc040
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled1>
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
    struct GetClosestPointsToHeightFieldQueryScaled1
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
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1 QueryT;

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
}   // namespace f4m_1415bc040
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc1d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bc1d0 {
// src: PC_PDB_2019 0x1415bc1d0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled2>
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
    struct GetClosestPointsToHeightFieldQueryScaled2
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
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2 QueryT;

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
}   // namespace f4m_1415bc1d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bc360 {
// src: PC_PDB_2019 0x1415bc360
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryUnscaled>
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
    struct GetClosestPointsToHeightFieldQueryUnscaled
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
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled QueryT;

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
}   // namespace f4m_1415bc360
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc4f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415bc4f0 {
// src: PC_PDB_2019 0x1415bc4f0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, ShapeCastQueryScaled>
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
    struct ShapeCastQueryScaled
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
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled QueryT;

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
}   // namespace f4m_1415bc4f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc680
namespace f4m_1415bc680 {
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
        template <class TreeA, class TreeB, class SubTreeA, class SubTreeB, class Stack, class Query>
        static void
        processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB, const SubTreeA& a, const SubTreeB& b, Stack& stack, Query& query,
                      const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
                      const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void FUN_141585fc0(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          ScaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415bc680
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processSubTrees<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section, MeshPairStack, ScaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    const hkcdStaticMeshTreeBase::Section& a, const hkcdStaticMeshTreeBase::Section& b,
    MeshPairStack& stack, ScaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    FUN_141585fc0(self, a, b, stack, query, 0, 0);
}
}   // namespace f4m_1415bc680

// @f4 0x1415bc910
namespace f4m_1415bc910 {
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
        template <class TreeA, class TreeB, class SubTreeA, class SubTreeB, class Stack, class Query>
        static void processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB,
            const SubTreeA& subTreeA, const SubTreeB& subTreeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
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

// src: PC_PDB_2019 0x1415bc910
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processSubTrees<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticMeshTreeBase::Section, MeshPairStack, UnscaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    const hkcdStaticMeshTreeBase::Section& subTreeA, const hkcdStaticMeshTreeBase::Section& subTreeB,
    MeshPairStack& stack, UnscaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    query.m_decoders[0].setSection(subTreeA);
    query.m_decoders[1].setSection(subTreeB);
    FUN_141587000(self, subTreeA, subTreeB, stack, query, 0, 0);
}
}   // namespace f4m_1415bc910

// @f4 0x1415bcba0
namespace f4m_1415bcba0 {
// src: PC_PDB_2019 0x1415bcba0

// The comparison helper the mesh-tree sorting uses is a nested class of the tree template; it
// is only passed through here, so the type stays opaque.
struct DataSorter
{
    void* m_pTree;
};

// The recursive pass, which the shared headers do not declare.
void FUN_1415bcc80(int* pArr, int iLo, int iHi, DataSorter cmpLess);

// Sorts the array through the recursive pass when there is more than one element.
void FUN_1415bcba0(int* pArr, int iSize, DataSorter cmpLess)
{
    if (iSize > 1)
        FUN_1415bcc80(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1415bcba0

// @f4 0x1415bcbe0
namespace f4m_1415bcbe0 {
// src: REASONED 0x1415bcbe0

template <typename T>
class less
{
};

struct HalfEdge;

void FUN_1415bcd60(void* array, int low, int high, less<HalfEdge> lessOp);

void quickSortHalfEdges(void* array, int size, less<HalfEdge> lessOp)
{
    if (size > 1)
        FUN_1415bcd60(array, 0, size - 1, lessOp);
}
}   // namespace f4m_1415bcbe0

// @f4 0x1415bcc20
namespace f4m_1415bcc20 {
// src: PC_PDB_2019 0x1415bcc20

struct InternalEdgeSortingStruct;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void FUN_1415bced0(InternalEdgeSortingStruct* pArr, int lo, int hi, hkAlgorithm::less<InternalEdgeSortingStruct> cmpLess);

void FUN_1415bcc20(InternalEdgeSortingStruct* pArr, int iSize, hkAlgorithm::less<InternalEdgeSortingStruct> cmpLess)
{
    if (iSize > 1)
    {
        FUN_1415bced0(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace f4m_1415bcc20

// @f4 0x1415bcc60
namespace f4m_1415bcc60 {
// src: PC_PDB_2019 0x1415bcc60
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// One quad of the compressed mesh tree the sort orders.
struct Quad;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void FUN_1415bcfb0(Quad* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void FUN_1415bcc60(Quad* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        FUN_1415bcfb0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1415bcc60

// @f4 0x1415bcd60
namespace f4m_1415bcd60 {
// src: PDB 1.10.155

struct HalfEdge_1415bcd60 {
    int32_t a;
    int32_t b;
    uint32_t c;
};
struct LessHE_1415bcd60 {
    __forceinline bool operator()(const HalfEdge_1415bcd60& a, const HalfEdge_1415bcd60& b) const {
        return (a.a < b.a) || (a.a <= b.a && a.b < b.b);
    }
};

void quickSortRecursive_1415bcd60(
    HalfEdge_1415bcd60* pArr,
    int d,
    int h,
    LessHE_1415bcd60 cmpLess)
{
    int i, j;
    __declspec(align(16)) HalfEdge_1415bcd60 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                HalfEdge_1415bcd60& a = pArr[i];
                HalfEdge_1415bcd60& b = pArr[j];
                __declspec(align(16)) HalfEdge_1415bcd60 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_1415bcd60(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1415bcd60
