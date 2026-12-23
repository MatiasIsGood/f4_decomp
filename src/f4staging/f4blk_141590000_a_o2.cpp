// src/f4staging/f4blk_141590000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x14159a430
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159a430 {
// src: PC_PDB_2019 0x14159a430
// hkcdStaticMeshTree<CommonConfig<hkUint32,hkUint64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::
//   decompressCustomPrimitiveVertices<VertexCODEC<hkUint16,5,5>,hkUint16>: decode 5:5:6 packed vertices
//   (four per qword, stored high to low) two at a time, then the odd one.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdStaticMeshTreeBase
{
    // Private stand-in: per-section dequantization, offset then scale.
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    template <typename T>
    static __forceinline const T& getPackedData(const T* data, int index)
    {
        const int numPerQword = sizeof(hkUint64) / sizeof(T);
        const hkUint32 u = hkUint32(index);
        index = int((u & ~hkUint32(numPerQword - 1)) + (numPerQword - 1) - (u & (numPerQword - 1)));
        return data[index];
    }

    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
    };
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>
{
    static __forceinline void decode(const hkUint16& packed, hkVector4fParameter scale, hkVector4fParameter offset,
        hkVector4f& vertexOut)
    {
        const hkUint32 value = packed;
        hkIntVector xyz;
        xyz.set(value & 0x1f, (value >> 5) & 0x1f, value >> 10, 0);
        hkVector4f v;
        xyz.convertS32ToF32(v);
        v.mul(scale);
        v.add(offset);
        vertexOut = v;
    }
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        template <typename CODEC, typename T>
        void decompressCustomPrimitiveVertices(const CodecParameters& params, int numVertices, const T* data,
            hkVector4f* __restrict vertices) const;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hkcdStaticMeshTreeCms;

template <>
template <>
void hkcdStaticMeshTreeCms::Decoder::decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(
    const CodecParameters& parms, int numVertices, const hkUint16* inputs, hkVector4f* __restrict verticesOut) const
{
    typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> CODEC;
    int i = 0;
    for (; i < numVertices - 1; i += 2)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
        CODEC::decode(getPackedData(inputs, i + 1), parms.m_scale, parms.m_offset, verticesOut[i + 1]);
    }
    for (; i < numVertices; i++)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
    }
}
}   // namespace f4m_14159a430
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159a9e0
namespace f4m_14159a9e0 {
class Allocator_14159a9e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct ItemList_14159a9e0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern char DAT_14382a4d0;

static inline Allocator_14159a9e0* GlobalAllocator_14159a9e0()
{
    return reinterpret_cast<Allocator_14159a9e0*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_14159a9e0(ItemList_14159a9e0* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_14159a9e0& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14159a9e0()->Free(list.data, (capacity & 0x3fffffff) * 4);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_14159a9e0

// @f4 0x14159aac0
namespace f4m_14159aac0 {
// src: PC_PDB_2019 0x14159aac0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct BuildEdge_14159aac0
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14159aac0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<BuildEdge_14159aac0, hkContainerHeapAllocator> >(
	hkArray<BuildEdge_14159aac0, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14159aac0

// @f4 0x14159ab40
namespace f4m_14159ab40 {
extern char DAT_14382a4d0;

void FUN_1416dc710(void* entry, const char* arg);
void FUN_1416dc570(void* entry);

struct Object_14159ab40 {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_14159ab40(Object_14159ab40* entries, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        Object_14159ab40* entry = &entries[index];
        FUN_1416dc710(entry, &DAT_14382a4d0);
        FUN_1416dc570(entry);
    }
}
}   // namespace f4m_14159ab40

// @f4 0x14159abe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159abe0 {
// src: PC_PDB_2019 0x14159abe0
// hkcdTreeQueries<Dynamic,64,0>::BaseWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32>>>::enterSubTree
//   <hknpCompressedMeshShapeTree, Section, Tree<DynamicStorage5>::NodeContext>: forwards to the query; key-mask section test,
//   then the section cache refresh (J011 store-order recipe).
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
        __forceinline hkBool32 enterSubTree(const hknpCompressedMeshShapeTree& unusedTree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(subTree - tree->m_sections.begin());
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
    template <typename QUERY>
    struct BaseWrapper
    {
        template <typename TREE, typename SUBTREE, typename CONTEXT>
        hkBool32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const CONTEXT& context) const;

        QUERY* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > QueryT;

template <>
template <>
template <>
hkBool32 hkcdDynamicQueries64::BaseWrapper<QueryT>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hknpCompressedMeshShapeTree& parentTree,
    const hkcdStaticMeshTreeBase::Section*& subTree, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
{
    return m_query->enterSubTree(parentTree, subTree, context);
}
}   // namespace f4m_14159abe0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159ad70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159ad70 {
// src: PC_PDB_2019 0x14159ad70
// hkcdTreeQueries<Dynamic,64,0>::BaseWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>>::enterSubTree
//   <hknpCompressedMeshShapeTree, Section, Tree<DynamicStorage5>::NodeContext>: forwards to the query; key-mask section test,
//   then the section cache refresh (J011 store-order recipe).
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
        __forceinline hkBool32 enterSubTree(const hknpCompressedMeshShapeTree& unusedTree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(subTree - tree->m_sections.begin());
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
    template <typename QUERY>
    struct BaseWrapper
    {
        template <typename TREE, typename SUBTREE, typename CONTEXT>
        hkBool32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const CONTEXT& context) const;

        QUERY* m_query;
    };
};

class hknpCollisionQueryCollector;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> QueryT;

template <>
template <>
template <>
hkBool32 hkcdDynamicQueries64::BaseWrapper<QueryT>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hknpCompressedMeshShapeTree& parentTree,
    const hkcdStaticMeshTreeBase::Section*& subTree, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
{
    return m_query->enterSubTree(parentTree, subTree, context);
}
}   // namespace f4m_14159ad70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159af00
namespace f4m_14159af00 {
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
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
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

struct RayCastQueryBase : BaseUnaryQuery {};
struct ShapeCastQueryBase : BaseUnaryQuery {};

template <int MODE>
struct RayCastQuery : RayCastQueryBase {};

template <int MODE>
struct ShapeCastQuery : ShapeCastQueryBase {};
struct GetClosestPointsToConvexQueryUnscaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

struct hkcdRay {
    __m128 m_origin;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct BaseWrapper {
        template <class TREE, class SUBTREE, class CONTEXT>
        unsigned int enterSubTree(const TREE& parentTree, const SUBTREE*& subTree, const CONTEXT& context)
        {
            QUERY& query = *this->m_query;
            if (query.m_mask) {
                const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                const int bit = context.m_index;
                if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                    return 0;
            }
            const hknpCompressedMeshShapeTree* tree = query.m_tree;
            const int32_t index = static_cast<int32_t>(subTree - tree->m_sections.m_data);
            if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                query.m_section = tree->m_sections.m_data + index;
                query.m_lastIndex = index;
                query.m_sectionIndex = index;
                const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                query.m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                query.m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
                query.m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                query.m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                query.m_numShared = sec->m_sharedVertices & 0xff;
                query.m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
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
            return 1;
        }

        QUERY* m_query;
    };
};

// src: PC_PDB_2019 0x14159af00
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hknpCompressedMeshShapeTree& parentTree, const hkcdStaticMeshTreeBase::Section*& subTree,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace f4m_14159af00
