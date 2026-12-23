// src/f4staging/f4blk_141580000_a_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14158a6e0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14158a6e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// The number of triangles for each primitive type (g_typeToNumTriangles).
extern const int DAT_142dcc0f0[];

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename ArrayType>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage() : m_numBits(0) {}
    __forceinline void resize(int startBit, int numBits)
    {
        (void)startBit;
        m_numBits = numBits;
        m_words.setSize((numBits + 31) >> 5);
    }
    __forceinline int getOffset() const { return 0; }

    ArrayType m_words;
    int m_numBits;
};

// src: Havok 2014.1.0 SDK, hkBitField.h / hkBitField.inl
template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase() {}
    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }
    __forceinline void resize(int startBit, int numBits) { m_storage.resize(startBit, numBits); }
    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    __forceinline void clear(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] &= ~(1 << (index & 31));
    }

    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
public:
    __forceinline hkBitField() {}
};

// src: PDB 1.10.155 (class and layout)
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CODEC>
    class DynamicStorage
    {
    public:
        typedef CODEC Node;
        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
    {
    };

    class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
    {
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        hkAabb m_domain;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
namespace hkcdDynamicTree
{
    struct AnisotropicMetric
    {
    };

    template <typename DATA>
    struct CodecRaw
    {
        hkAabb m_aabb;
        DATA m_parent;
        DATA m_children[2];
    };

    struct CodecRawUlong : public CodecRaw<unsigned __int64>
    {
    };

    template <int FLAGS, typename METRIC, typename CODEC>
    struct DynamicStorage : public METRIC
    {
        __forceinline DynamicStorage()
        {
        }

        __forceinline void releaseAll()
        {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }

        hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };

    template <typename CODEC>
    struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
    {
        __forceinline DefaultDynamicStorage()
        {
        }
    };

    struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
    {
        __forceinline DynamicStoragePtr()
        {
        }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        __forceinline Tree()
        {
            clear();
        }

        __forceinline void clear()
        {
            releaseAll();
            m_root = 0;
            m_numLeaves = 0;
            m_path = 0;
        }

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}

// src: PDB 1.10.155 (class and layout)
class hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpCompressedMeshShapeCinfo();
    virtual int getNumVertices() const = 0;
    virtual int getNumTriangles() const = 0;
    virtual void getVertex(int, hkVector4f&) const = 0;
    virtual void getIndices(int, int*) const = 0;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual int getNumConvexShapes() const = 0;
    virtual const struct hknpShapeInstance& getConvexShape(int) const = 0;
    virtual unsigned short getConvexShapeTag(int) const;
};

// src: PDB 1.10.155 (class, members and layouts)
namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        struct PrimitiveCache;

        int getNumVertices() const { return m_cInfo.getNumVertices(); }
        int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
        void getVertex(int index, hkVector4f& vertexOut) const;

        const hknpCompressedMeshShapeCinfo& m_cInfo;
        hkArray<PrimitiveCache*, hkContainerHeapAllocator> m_primitiveCaches;
    };
}

// src: PDB 1.10.155 (namespace and class)
namespace hkGeometryUtils
{
    class IVertices
    {
    public:
        virtual ~IVertices();
        virtual int getNumVertices() const = 0;
        virtual void getVertex(int, hkVector4f&) const = 0;
        virtual bool isWeldingAllowed(int, int) const;
    };
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

        static __forceinline Type getType(int i0, int i1, int i2, int i3)
        {
            if (i3 == i2)
            {
                if (i2 == i1)
                    return CUSTOM;
                return TRIANGLE;
            }
            if (i0 == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
                return INVALID;
            return QUAD;
        }

        __forceinline Type getType() const
        {
            return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]);
        }

        __forceinline int getNumTriangles() const
        {
            return DAT_142dcc0f0[getType()];
        }

        unsigned char m_indices[4];
        static const int g_typeToNumTriangles[4];
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int getFirstShared() const { return m_data >> 8; }
            unsigned int getFirstLocal() const { return (unsigned char)m_data; }

            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int getFirst() const { return m_data >> 8; }
            unsigned int getCount() const { return m_data & 0xff; }

            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    template <typename VALUETYPE>
    struct PrimitiveDataRunBase
    {
        VALUETYPE m_value;
        unsigned char m_index;
        unsigned char m_count;
    };

    struct CodecParameters
    {
        CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
        void load(const float* const data)
        {
            m_origin.load<4, HK_IO_BYTE_ALIGNED>(data);
            m_scale.load<3, HK_IO_BYTE_ALIGNED>(data + 3);
            m_scale.zeroComponent<3>();
        }

        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct BuildConfig
    {
        enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
        enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

        hkBool m_globalOptimizations;
        hkBool m_compactData;
        hkBool m_forceConvexQuads;
        hkBool m_preserveVertexOrder;
        hkBool m_vertexHasFlags;
        int m_balanceThreshold;
        Vrp m_vrp;
        Pbd m_pbd;
        int m_verbosity;
        hkBool m_weldVertices;
        float m_weldTolerance;
        float m_convexRadius;
        float m_degenerateTolerance;
        float m_maxCompressionError;
    };

    struct BuildMapping
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_triangleIndexToKey;
        hkArray<unsigned int, hkContainerHeapAllocator> m_customIndexToKey;
        hkArray<unsigned char, hkContainerHeapAllocator> m_triangleVertexRotations;
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int key) { setPrimitiveKey(key); }
        ExpandedPrimitiveKey() {}
        void setPrimitiveKey(unsigned int key)
        {
            m_section = (int)(key >> 8);
            m_primitive = (int)((key >> 1) & 0x7f);
            m_triangle = (int)(key & 1);
        }
        unsigned int getPrimitiveKey() const { return (m_section << 8) | (m_primitive << 1) | m_triangle; }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct MemoryStatistics
    {
        int m_collisionSize;
        int m_geometrySize;
        int m_dataSize;
        int m_totalSize;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (classes, bases, members and layouts)
struct hknpCompressedMeshShapeTreeDataRunData
{
    unsigned short m_data;
};

// src: PDB 1.10.155 (class, base and layout)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (class and layout)
template <typename KEYTYPE, typename PLAYER, int NUMBITS0, int NUMBITS1>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PC_PDB_2019 0x1416a2a20
namespace hkcdTriangleUtil
{
    unsigned int isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

// src: PDB 1.10.155 (classes, bases, members and layouts)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct EdgeBase
    {
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        Quad() {}
        unsigned int operator<(const Quad&) const;

        EdgeBase m_edges[2];
        float m_value;
    };

    struct SubTree
    {
        SubTree() {}
        SubTree(const struct DynamicTree&, unsigned __int64, int);

        unsigned __int64 m_node;
        int m_layer;
        int m_numLeaves;
        int m_numVertices;
    };

    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
    {
        DynamicTree() {}
        ~DynamicTree() {}
    };

    struct Decoder
    {
        __forceinline void initialize(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
        }

        __forceinline void setSection(int section, bool requireSectionTree = false)
        {
            if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
            {
                m_section = &m_mesh->m_sections[section];
                m_nodeSectionIndex = section;
                m_sectionIndex = section;
                m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
                m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
                m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
                m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
                m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
                m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
                m_packedParms.load(m_section->m_codecParms);
                m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
            }
        }

        void setSection(const hkcdStaticMeshTreeBase::Section*& section)
        {
            setSection((int)(section - m_mesh->m_sections.begin()), true);
        }

        __forceinline int getSection() const { return m_sectionIndex; }
        __forceinline int getPrimitiveTriangleCount(int primitiveIndex) const { return m_primitives[primitiveIndex].getNumTriangles(); }
        __forceinline unsigned int getPrimitiveKey(int primitive, int triangle) const { return (((unsigned int)m_sectionIndex) << 8) | (primitive << 1) | triangle; }

        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
        hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
        const hkcdStaticMeshTree<CONFIG, DATARUN>* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned int* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    struct Iterator : public Decoder
    {
        enum Action { ACTION_INVALID = 0, ACTION_NEXT_TRIANGLE = 1, ACTION_NEXT_PRIMITIVE = 2, ACTION_NEXT_SECTION = 3 };

        __forceinline Iterator(const hkcdStaticMeshTree<CONFIG, DATARUN>* mesh)
            : m_currentSection(0)
            , m_currentPrimitive(0)
            , m_currentTriangle(0)
            , m_valid(false)
        {
            initialize(mesh);
            if (mesh->m_sections.getSize() != 0)
            {
                m_valid = true;
                setSection(0, false);
            }
        }

        __forceinline hkBool isValid() const { return m_valid; }
        __forceinline unsigned int getKey() const { return getPrimitiveKey(m_currentPrimitive, m_currentTriangle); }

        __forceinline Action nextTriangle()
        {
            if (++m_currentTriangle < getPrimitiveTriangleCount(m_currentPrimitive))
                return ACTION_NEXT_TRIANGLE;
            m_currentTriangle = 0;
            if (++m_currentPrimitive < (int)m_section->m_primitives.getCount())
                return ACTION_NEXT_PRIMITIVE;
            m_currentPrimitive = 0;
            if (++m_currentSection >= m_mesh->m_sections.getSize())
            {
                m_currentSection = -1;
                m_valid = false;
                return ACTION_INVALID;
            }
            setSection(m_currentSection, true);
            return ACTION_NEXT_SECTION;
        }

        __forceinline hkBool nextPrimitive()
        {
            while (nextTriangle() == ACTION_NEXT_TRIANGLE && m_valid)
            {
            }
            return m_valid;
        }

        int m_currentSection;
        int m_currentPrimitive;
        int m_currentTriangle;
        hkBool m_valid;
    };

    template <typename PROVIDER>
    struct BuildGeometryProvider : public hkGeometryUtils::IVertices
    {
        __forceinline BuildGeometryProvider(const PROVIDER& provider) : m_provider(provider)
        {
            m_vMap.setSize(provider.getNumVertices());
            for (int i = 0; i < m_vMap.getSize(); ++i)
                m_vMap[i] = i;
            m_validTriangles.resize(0, provider.getNumTriangles());
            m_validTriangles.assignAll(1);
        }

        virtual ~BuildGeometryProvider();
        int getNumVertices() const { return m_provider.getNumVertices(); }
        void getVertex(int index, hkVector4f& vertexOut) const { m_provider.getVertex(index, vertexOut); }
        int isValid(int index) const { return m_validTriangles.get(index); }
        void clrValid(int index) { m_validTriangles.clear(index); }

        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
        hkBitField m_validTriangles;
    };

    struct Utilities
    {
        struct QuantizersInfos
        {
            QuantizersInfos() : m_numTags(0)
            {
                for (int i = 0; i < 3; ++i)
                {
                    m_count[i] = 0;
                    m_size[i] = 0;
                }
            }

            int m_size[3];
            int m_count[3];
            int m_numTags;
        };

        template <typename PROVIDER>
        static bool buildStep12(const hkcdStaticMeshTreeBase::BuildConfig& config, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree);
        template <typename PROVIDER>
        static bool buildStep3(const hkcdStaticMeshTreeBase::BuildConfig& config, QuantizersInfos& qInfos, PROVIDER& provider, hkcdStaticMeshTreeBase::BuildMapping& mapping, hkArray<Quad, hkContainerHeapAllocator>& quads, hkArray<SubTree, hkContainerHeapAllocator>& roots, DynamicTree& masterTree, hkcdStaticMeshTree<CONFIG, DATARUN>& mesh);
    };

    template <typename PROVIDER>
    bool build(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const PROVIDER& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping);

    void clear();
    unsigned int getFirstKey() const
    {
        if (m_sections.getSize() == 0)
            return 0xffffffff;
        return 0;
    }
    unsigned int getNextKey(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Section& sec = m_sections[expKey.m_section];
        const hkcdStaticMeshTreeBase::Primitive& prim = m_primitives[sec.m_primitives.getFirst() + expKey.m_primitive];
        if (expKey.m_triangle < prim.getNumTriangles() - 1)
        {
            ++expKey.m_triangle;
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        }
        expKey.m_triangle = 0;
        if (++expKey.m_primitive < (int)sec.m_primitives.getCount())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        expKey.m_primitive = 0;
        if (++expKey.m_section < m_sections.getSize())
            return expKey.m_section >= 0 ? expKey.getPrimitiveKey() : 0xffffffff;
        return 0xffffffff;
    }
    void getTriangleVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getQuadVertices(unsigned int primitiveKey, hkVector4f* verticesOut) const;
    int getMemoryFootPrint(hkcdStaticMeshTreeBase::MemoryStatistics& stats) const
    {
        stats.m_collisionSize = m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis5);
        for (int i = 0; i < m_sections.getSize(); ++i)
            stats.m_collisionSize += m_sections[i].m_nodes.getSize() * sizeof(hkcdStaticTree::Codec3Axis4);
        stats.m_geometrySize = sizeof(*this);
        stats.m_geometrySize += m_sections.getSize() * sizeof(hkcdStaticMeshTreeBase::Section);
        stats.m_geometrySize += m_primitives.getSize() * sizeof(hkcdStaticMeshTreeBase::Primitive);
        stats.m_geometrySize += m_packedVertices.getSize() * sizeof(unsigned int);
        stats.m_geometrySize += m_sharedVertices.getSize() * sizeof(unsigned __int64);
        stats.m_geometrySize += m_sharedVerticesIndex.getSize() * sizeof(unsigned short);
        stats.m_dataSize = m_primitiveDataRuns.getSize() * sizeof(DATARUN);
        stats.m_totalSize = stats.m_collisionSize + stats.m_geometrySize + stats.m_dataSize;
        return stats.m_totalSize;
    }

    hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
    hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
    hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x14158a6e0
template <>
template <>
bool hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::build<hknpCompressedMeshShapeInternals::GeometryProvider>(const hkcdStaticMeshTreeBase::BuildConfig& baseConfig, const hknpCompressedMeshShapeInternals::GeometryProvider& baseProvider, hkcdStaticMeshTreeBase::BuildMapping& mapping)
{
    typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
    typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> BuildProvider;
    typedef MeshTree::Utilities::QuantizersInfos QuantizersInfos;

    BuildProvider provider(baseProvider);
    hkcdStaticMeshTreeBase::BuildConfig config = baseConfig;
    QuantizersInfos qInfos;

    for (;;)
    {
        clear();
        bool rebuild = false;
        {
            hkArray<MeshTree::Quad, hkContainerHeapAllocator> quads;
            MeshTree::DynamicTree masterTree;
            hkArray<MeshTree::SubTree, hkContainerHeapAllocator> roots;
            if (!MeshTree::Utilities::buildStep12<BuildProvider>(config, provider, mapping, quads, roots, masterTree))
                return false;
            if (!MeshTree::Utilities::buildStep3<BuildProvider>(config, qInfos, provider, mapping, quads, roots, masterTree, *this))
                return false;
        }

        m_numPrimitiveKeys = 0;
        for (int i = 0; i < m_primitives.getSize(); ++i)
            m_numPrimitiveKeys += m_primitives[i].getType() == hkcdStaticMeshTreeBase::Primitive::QUAD ? 2 : 1;

        unsigned int maxKey = 0;
        for (unsigned int key = getFirstKey(); key != 0xffffffff; key = getNextKey(key))
        {
            maxKey = hkMath::max2(key, maxKey);
        }
        m_maxKeyValue = maxKey;

        m_bitsPerKey = 0;
        {
            unsigned int key = maxKey + 1;
            while (key != 0)
            {
                ++m_bitsPerKey;
                key >>= 1;
            }
        }
        m_bitsPerKey = (m_bitsPerKey == 0 && m_numPrimitiveKeys != 0) ? 1 : m_bitsPerKey;

        if (config.m_vrp != hkcdStaticMeshTreeBase::BuildConfig::VRP_EXTERN)
        {
            hkSimdFloat32 tolerance;
            tolerance.setFromFloat(config.m_degenerateTolerance);
            int numDegenerated = 0;

            switch (config.m_pbd)
            {
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_MARK:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextPrimitive())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    hkcdStaticMeshTreeBase::Primitive& primitive = const_cast<hkcdStaticMeshTreeBase::Primitive&>(m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive]);
                    const int numTriangles = primitive.getNumTriangles();
                    if (numTriangles != 0)
                    {
                        hkVector4f vertices[4];
                        getQuadVertices(key, vertices);
                        if (numTriangles > 1 && hkcdTriangleUtil::isDegenerate(vertices[0], vertices[2], vertices[3], tolerance))
                        {
                            primitive.m_indices[3] = primitive.m_indices[2];
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key + 1);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                        if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                        {
                            if (primitive.m_indices[2] == primitive.m_indices[3])
                            {
                                *reinterpret_cast<unsigned int*>(primitive.m_indices) = 0xaddeadde;
                            }
                            else
                            {
                                primitive.m_indices[1] = primitive.m_indices[2];
                                primitive.m_indices[2] = primitive.m_indices[3];
                            }
                            ++numDegenerated;
                            const int index = mapping.m_triangleIndexToKey.indexOf(key);
                            mapping.m_triangleIndexToKey[index] = 0xffffffff;
                        }
                    }
                }
                if ((config.m_verbosity & 1) != 0 && numDegenerated != 0)
                {
                    char reportBuf[512];
                    {
                        hkErrStream ostr(reportBuf, sizeof(reportBuf));
                        ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, marking them as invalid.";
                        hkError::messageReport(0, reportBuf, 0, 0);
                    }
                }
            }
            break;
            case hkcdStaticMeshTreeBase::BuildConfig::PBD_REMOVE:
            {
                for (MeshTree::Iterator iterator(this); iterator.isValid(); iterator.nextTriangle())
                {
                    const unsigned int key = iterator.getKey();
                    hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
                    const int numTriangles = m_primitives[m_sections[expKey.m_section].m_primitives.getFirst() + expKey.m_primitive].getNumTriangles();
                    if (numTriangles != 0)
                    {
                        const int index = mapping.m_triangleIndexToKey.indexOf(key);
                        if (provider.isValid(index))
                        {
                            hkVector4f vertices[3];
                            getTriangleVertices(key, vertices);
                            if (hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance))
                            {
                                provider.clrValid(index);
                                ++numDegenerated;
                            }
                        }
                    }
                }
                if (numDegenerated != 0)
                {
                    config.m_weldVertices = false;
                    if (config.m_verbosity & 1)
                    {
                        char reportBuf[512];
                        {
                            hkErrStream ostr(reportBuf, sizeof(reportBuf));
                            ostr << "Found " << numDegenerated << " degenerated triangle(s) after build, rebuilding.";
                            hkError::messageReport(0, reportBuf, 0, 0);
                        }
                    }
                    rebuild = true;
                }
            }
            break;
            }
        }
        if (!rebuild)
            break;
    }

    if (config.m_verbosity & 2)
    {
        char reportBuf[512];
        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "==== Statistics for " << static_cast<const void*>(this) << " =====\n";
            hkError::messageReport(0, reportBuf, 0, 0);
        }

        hkcdStaticMeshTreeBase::MemoryStatistics stats;
        getMemoryFootPrint(stats);

        hkStringBuf text;
        text.appendPrintf("Total size: %d Kb\n", (stats.m_totalSize + 0x200) >> 10);
        text.appendPrintf("Collision: %d (%d%%)\n", stats.m_collisionSize, (stats.m_collisionSize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Geometry: %d (%d%%)\n", stats.m_geometrySize, (stats.m_geometrySize * 100 + 50) / stats.m_totalSize);
        text.appendPrintf("Data: %d (%d%%)\n", stats.m_dataSize, (stats.m_dataSize * 100 + 50) / stats.m_totalSize);

        int csum = hkMath::max2(1, qInfos.m_count[0] + qInfos.m_count[1] + qInfos.m_count[2]);
        text.appendPrintf("Compression 'CM_GLOBAL' : %d (%d%%)\n", qInfos.m_count[0], (qInfos.m_count[0] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_4' : %d (%d%%)\n", qInfos.m_count[1], (qInfos.m_count[1] * 100 + 50) / csum);
        text.appendPrintf("Compression 'CM_LOCAL_2' : %d (%d%%)\n", qInfos.m_count[2], (qInfos.m_count[2] * 100 + 50) / csum);
        text.appendPrintf("Tags: %d (%d bytes)\n", qInfos.m_numTags, qInfos.m_numTags * sizeof(unsigned short));

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int minLeavesPerSection = 256;
        int maxLeavesPerSection = 0;
        int avgLeavesPerSection = 0;
        if (m_sections.getSize() != 0)
        {
            for (int i = 0; i < m_sections.getSize(); ++i)
            {
                const int numLeaves = (m_sections[i].m_nodes.getSize() + 1) >> 1;
                minLeavesPerSection = hkMath::min2(minLeavesPerSection, numLeaves);
                maxLeavesPerSection = hkMath::max2(maxLeavesPerSection, numLeaves);
                avgLeavesPerSection += numLeaves;
            }
            avgLeavesPerSection /= m_sections.getSize();
        }

        text.appendPrintf("Number of pages: %u\n", (unsigned int)(m_sections.back().m_page + 1));
        text.appendPrintf("Number of sections: %d\n", m_sections.getSize());
        text.appendPrintf("Number of primitives: %d\n", m_primitives.getSize());
        text.appendPrintf("Number of shared indices: %d\n", m_sharedVerticesIndex.getSize());
        text.appendPrintf("Number of shared vertices: %d\n", m_sharedVertices.getSize());
        text.appendPrintf("Number of packed vertices: %d\n", m_packedVertices.getSize());
        text.appendPrintf("Number of data-runs: %d\n", m_primitiveDataRuns.getSize());
        text.appendPrintf("Number of keys: %d\n", m_numPrimitiveKeys);
        text.appendPrintf("Min. keys per section: %d\n", minLeavesPerSection);
        text.appendPrintf("Max. keys per section: %d\n", maxLeavesPerSection);
        text.appendPrintf("Avg. keys per section: %d\n", avgLeavesPerSection);
        text.appendPrintf("Data to primitive ratio: %f\n", (double)((float)m_primitiveDataRuns.getSize() / (float)m_primitives.getSize()));
        text.appendPrintf("Bits per key: %d\n", m_bitsPerKey);
        text.appendPrintf("Max key value: %u\n", m_maxKeyValue);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        int totalPrims = m_primitives.getSize();
        int numInvalids = 0;
        int numQuads = 0;
        int numTris = 0;
        int numCustoms = 0;
        for (int i = 0; i < totalPrims; ++i)
        {
            switch (m_primitives[i].getType())
            {
            case hkcdStaticMeshTreeBase::Primitive::INVALID:
                ++numInvalids;
                break;
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
                ++numTris;
                break;
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
                ++numQuads;
                break;
            case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
                ++numCustoms;
                break;
            }
        }
        text.appendPrintf("Quads: %d(%d%%) Triangles: %d(%d%%) Customs: %d(%d%%) Invalids: %d(%d%%)\n",
            numQuads, (numQuads * 100 + 50) / totalPrims,
            numTris, (numTris * 100 + 50) / totalPrims,
            numCustoms, (numCustoms * 100 + 50) / totalPrims,
            numInvalids, (numInvalids * 100 + 50) / totalPrims);

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "" << text.cString();
            hkError::messageReport(0, reportBuf, 0, 0);
        }
        text.clear();

        {
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << "=====================";
            hkError::messageReport(0, reportBuf, 0, 0);
        }
    }

    return true;
}
}   // namespace f4m_14158a6e0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
