// src/f4staging/f4blk_141570000_e_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157e250
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14157e250 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun
{
    hkUint16 m_value;
    hkUint8 m_index;
    hkUint8 m_count;
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename Storage>
struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;
};

template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const
    {
        return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1;
    }
    __forceinline void set(int index) { m_storage.m_words[index >> 5] |= 1 << (index & 0x1f); }
    __forceinline void clearAndDeallocate()
    {
        m_storage.m_numBits = 0;
        m_storage.m_words.clearAndDeallocate();
    }

    void setSizeAndFill(int startBit, int newNumBits, int fillValue);

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > >
{
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline hkBool32 operator()(const T& a, const T& b) { return a < b; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }
}

struct hkcdStaticMeshTreeBase
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(hkUint32 key, hkUint32 idx) { m_key = key; m_idx = idx; }
        __forceinline bool isValid() const { return m_idx != 3; }

        hkUint32 m_key : 30;
        hkUint32 m_idx : 2;
    };

    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3
        };

        __forceinline Type getType() const
        {
            const int i3 = m_indices[3];
            const int i2 = m_indices[2];
            const int i1 = m_indices[1];
            if (i3 == i2)
            {
                if (i2 == i1)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            else if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == 0xad)
            {
                return INVALID;
            }
            else
            {
                return QUAD;
            }
        }

        hkUint8 m_indices[4];
    };

    struct DataRange
    {
        __forceinline int getCount() const { return m_data & 0xff; }
        __forceinline hkUint32 getOffset() const { return m_data >> 8; }

        hkUint32 m_data;
    };

    struct Section
    {
        hkUint8 m_tree[0x30];
        hkFloat32 m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        DataRange m_sharedVertices;
        DataRange m_primitives;
        DataRange m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    struct Connectivity
    {
        struct SectionHeader
        {
            hkUint32 m_baseLocal;
            hkUint32 m_baseGlobal;
        };

        __forceinline Connectivity() {}
        ~Connectivity();
        template <typename T>
        void build(const T& mesh);
        Edge link(const Edge& e) const;

        hkArray<SectionHeader> m_headers;
        hkArray<hkUint8> m_localLinks;
        hkArray<hkUint32> m_globalLinks;
    };

    hkArray<hkVector4f> m_nodes;
    hkVector4f m_domainMin;
    hkVector4f m_domainMax;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

extern const hkIntVector DAT_142dbe680;
extern const hkIntVector DAT_142dbe690;
extern const hkIntVector DAT_142dbe6a0;
extern const hkIntVector DAT_142dbe6b0;
extern const hkIntVector DAT_142dbe6c0;
extern const hkIntVector DAT_142dbe6d0;
extern const hkVector4f DAT_14382ab70;

// Q14: the named intermediate steps are needed for the operand order.
template <typename T>
__forceinline void unpackVertex(const T* p, const hkcdStaticMeshTreeBase::CodecParameters& parms, hkVector4f& out)
{
    if (sizeof(T) == 8)
    {
        hkIntVector v;
        const hkUint32* words = (const hkUint32*)p;
        v.loadNotAligned<2>(words);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<10>(v);
        z.setPermutation<hkVectorPermutation::YYYY>(zShifted);
        z.setAnd(z, DAT_142dbe6a0);
        hkIntVector y;
        hkIntVector yShifted;
        yShifted.setShiftRight128<2>(v);
        y.setShiftRight32<5>(yShifted);
        y.setAnd(y, DAT_142dbe690);
        hkIntVector x;
        x.setAnd(v, DAT_142dbe680);
        hkIntVector r;
        hkIntVector xz;
        xz.setOr(x, z);
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        hkVector4f g;
        g.setMul(f, parms.m_scale);
        out.setAdd(g, parms.m_offset);
    }
    else
    {
        hkIntVector v;
        v.loadNotAligned<1>((const hkUint32*)p);
        hkIntVector z;
        hkIntVector zShifted;
        zShifted.setShiftRight32<22>(v);
        z.setPermutation<hkVectorPermutation::XXXX>(zShifted);
        z.setAnd(z, DAT_142dbe6d0);
        hkIntVector y;
        y.setShiftRight32<11>(v);
        y.setPermutation<hkVectorPermutation::XXXX>(y);
        y.setAnd(y, DAT_142dbe6c0);
        hkIntVector x;
        x.setAnd(v, DAT_142dbe6b0);
        hkIntVector xz;
        xz.setOr(x, z);
        hkIntVector r;
        r.setOr(xz, y);
        hkVector4f f;
        r.convertS32ToF32(f);
        out.setMul(f, parms.m_scale);
        out.add(parms.m_offset);
    }
}

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        __forceinline Decoder()
        {
            m_sharedParms.m_offset.setZero();
            m_sharedParms.m_scale.setZero();
            m_packedParms.m_offset.setZero();
            m_packedParms.m_scale.setZero();
        }
        __forceinline void init(const hkcdStaticMeshTree* mesh)
        {
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_primitiveDataRuns = 0;
            m_firstSharedIndex = 0;
            m_sectionIndex = -1;
            m_nodeSectionIndex = -1;
            m_mesh = mesh;
            m_sharedParms.m_scale.setSub(mesh->m_domainMax, mesh->m_domainMin);
            m_sharedParms.m_offset = mesh->m_domainMin;
            m_sharedParms.m_scale.mul(DAT_14382ab70);
        }
        __forceinline void loadSection(int index)
        {
            const Section& section = m_mesh->m_sections[index];
            m_sectionIndex = m_nodeSectionIndex = index;
            m_section = &section;
            m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
            m_sharedVertices = m_mesh->m_sharedVertices.begin() + (section.m_page << 16);
            m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
            m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
            m_firstSharedIndex = section.m_sharedVertices.getCount();
            m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
            m_packedParms.m_offset.template load<4, HK_IO_NATIVE_ALIGNED>(section.m_codecParms);
            m_packedParms.m_scale.template load<3, HK_IO_NATIVE_ALIGNED>(section.m_codecParms + 3);
            m_packedParms.m_scale.zeroComponent<3>();
            m_sharedVerticesIndex -= section.m_sharedVertices.getCount();
        }

        __forceinline typename Primitive::Type getPrimitiveType(hkUint32 key)
        {
            const hkUint32 sectionIndex = key >> 8;
            const int primitiveIndex = (key >> 1) & 0x7f;
            if (sectionIndex != (hkUint32)m_sectionIndex)
            {
                loadSection(sectionIndex);
            }
            return m_primitives[primitiveIndex].getType();
        }

        __forceinline void decodeVertex(int index, hkVector4f& out) const
        {
            if (index >= m_firstSharedIndex)
            {
                const int sharedIndex = m_sharedVerticesIndex[index];
                unpackVertex(&m_sharedVertices[sharedIndex], m_sharedParms, out);
            }
            else
            {
                unpackVertex(&m_packedVertices[index], m_packedParms, out);
            }
        }
        template <typename K> __forceinline void decodeTriangle(const K& e, hkVector4f* vertices)
        {
            const hkUint32 key = e.m_key;
            const int sectionIndex = (int)key >> 8;
            if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
            {
                loadSection(sectionIndex);
            }
            const int primitiveIndex = (key >> 1) & 0x7f;
            const Primitive& primitive = m_primitives[primitiveIndex];
            decodeVertex(primitive.m_indices[0], vertices[0]);
            decodeVertex(primitive.m_indices[1], vertices[1]);
            decodeVertex(primitive.m_indices[2], vertices[2]);
            decodeVertex(primitive.m_indices[3], vertices[3]);
            if (e.m_key & 1)
            {
                vertices[1] = vertices[2];
                vertices[2] = vertices[3];
            }
        }

        CodecParameters m_sharedParms;
        CodecParameters m_packedParms;
        const hkcdStaticMeshTree* m_mesh;
        const Section* m_section;
        const Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DATARUN* m_primitiveDataRuns;
        int m_firstSharedIndex;
        int m_sectionIndex;
        int m_nodeSectionIndex;
    };

    __forceinline hkUint32 getFirstKey() const
    {
        if (m_sections.getSize())
        {
            return 0;
        }
        return 0xffffffffu;
    }
    hkUint32 getNextKey(hkUint32 key) const;

    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DATARUN> m_primitiveDataRuns;
};

static const int s_numTriangles[4] = { 0, 1, 2, 2 };

template <typename CONFIG, typename DATARUN>
hkUint32 hkcdStaticMeshTree<CONFIG, DATARUN>::getNextKey(hkUint32 key) const
{
    int sectionIndex = key >> 8;
    int primitiveIndex = (key >> 1) & 0x7f;
    int triangleIndex = key & 1;
    const Section& section = m_sections[sectionIndex];
    const typename Primitive::Type type = m_primitives[section.m_primitives.getOffset() + primitiveIndex].getType();
    if (triangleIndex++ >= s_numTriangles[type] - 1)
    {
        triangleIndex = 0;
        if (++primitiveIndex >= section.m_primitives.getCount())
        {
            primitiveIndex = 0;
            if (++sectionIndex >= m_sections.getSize())
            {
                return 0xffffffffu;
            }
        }
    }
    if (sectionIndex < 0)
    {
        return 0xffffffffu;
    }
    return (((sectionIndex << 7) | primitiveIndex) << 1) | triangleIndex;
}

struct hknpCompressedMeshShapeTree
    : public hkcdStaticMeshTree<
hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>,
hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData
{
    void* m_vtable;
    hkUint64 m_header;
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape
{
protected:
    void flagInteriorTriangles(float angleThreshold);

    hkUint8 m_base[0x60];
    hknpCompressedMeshShapeData* m_data;
    hkBitField m_quadIsFlat;
    hkBitField m_triangleIsInterior;
    int m_numTriangles;
    int m_numConvexShapes;
};

namespace
{
    struct InternalEdgeSortingStruct
    {
        __forceinline bool operator<(const InternalEdgeSortingStruct& other) const { return m_value < other.m_value; }

        int m_key;
        hkFloat32 m_value;
    };

    __forceinline void calcNormal(const hkVector4f* v, hkVector4f& normal)
    {
        hkVector4f e0;
        hkVector4f e1;
        e0.setSub(v[1], v[0]);
        e1.setSub(v[2], v[0]);
        normal.setCross(e0, e1);
    }
}

typedef hkcdStaticMeshTreeBase::Edge MeshEdge;
struct PlainKey { __forceinline PlainKey(hkUint32 k) : m_key(k) {} hkUint32 m_key; };

struct EdgeDirs { hkVector4f m_edge; hkVector4f m_cross; };

// src: PC_PDB_2019 0x14157e250
void hknpCompressedMeshShape::flagInteriorTriangles(float angleThreshold)
{
    m_triangleIsInterior.clearAndDeallocate();
    m_triangleIsInterior.setSizeAndFill(0, m_data->m_meshTree.m_maxKeyValue + 1, 0);

    hknpCompressedMeshShapeTree::Decoder decoder;
    decoder.init(&m_data->m_meshTree);
    hkcdStaticMeshTreeBase::Connectivity connectivity;
    connectivity.build(m_data->m_meshTree);

    hkArray<InternalEdgeSortingStruct> keys;
    keys.reserve(m_data->m_meshTree.m_numPrimitiveKeys * 2);

    for (hkUint32 key = m_data->m_meshTree.getFirstKey(); key != 0xffffffffu;)
    {
        hkUint32 nextKey = m_data->m_meshTree.getNextKey(key);
        const hkcdStaticMeshTreeBase::Primitive::Type type = decoder.getPrimitiveType(key);
        switch (type)
        {
            case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            case hkcdStaticMeshTreeBase::Primitive::QUAD:
            {
                int numVertices = 3;
                if (m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1))
                {
                    numVertices = 4;
                    nextKey = m_data->m_meshTree.getNextKey(nextKey);
                }

                hkVector4f verticesA[4];
                decoder.decodeTriangle(PlainKey(key), verticesA);
                hkVector4f normalA;
                calcNormal(verticesA, normalA);

                int numConcave = 0;

                for (int i = 0; i < numVertices; ++i)
                {
                    MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
                    MeshEdge l = connectivity.link(e);
                    if (!l.isValid())
                    {
                        numVertices = 0;
                        break;
                    }

                    hkVector4f verticesB[4];
                    decoder.decodeTriangle(l, verticesB);
                    hkVector4f normalB;
                    calcNormal(verticesB, normalB);
                    // Q14: edge and cross product grouped, and the dot product taken in place, for the register order.
                    EdgeDirs dirs;
                    const int next = (i + 1) % numVertices;
                    dirs.m_edge.setSub(verticesA[next], verticesA[i]);
                    hkVector4f unitNormalB = normalB;
                    unitNormalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    dirs.m_cross.setCross(normalA, unitNormalB);
                    dirs.m_edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    dirs.m_edge.mul(dirs.m_cross);
                    if (dirs.m_edge.horizontalAdd<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                    {
                        ++numConcave;
                    }
                }

                if (numVertices)
                {
                    InternalEdgeSortingStruct& s = keys.expandOne();
                    s.m_key = key;
                    s.m_value = normalA.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>().getReal() + hkFloat32(numConcave) * 10.0f;
                }
            }
            break;
            default:
            break;
        }
        key = nextKey;
    }

    hkAlgorithm::quickSort(keys.begin(), keys.getSize(), hkAlgorithm::less<InternalEdgeSortingStruct>());

    const hkSimdFloat32 cosThreshold = hkSimdFloat32::fromFloat(hkMath::cos(angleThreshold));

    for (int k = 0; k < keys.getSize(); ++k)
    {
        const int key = keys[k].m_key;
        int numVertices = 3;
        if (m_quadIsFlat.getSize() && m_quadIsFlat.get((hkUint32)key >> 1))
        {
            numVertices = 4;
        }

        hkVector4f verticesA[4];
        decoder.decodeTriangle(PlainKey(key), verticesA);
        hkVector4f normalA;
        calcNormal(verticesA, normalA);
        hkVector4f unitNormalA = normalA;
        unitNormalA.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normalA = unitNormalA;

        bool isInterior = true;

        for (int i = 0; i < numVertices; ++i)
        {
            MeshEdge e = (numVertices == 4 && i >= 2) ? MeshEdge(key + 1, i - 1) : MeshEdge(key, i);
            MeshEdge l = connectivity.link(e);

            hkVector4f verticesB[4];
            decoder.decodeTriangle(PlainKey(l.m_key), verticesB);
            hkVector4f normalB;
            hkVector4f edge;
            hkVector4f cross;
            calcNormal(verticesB, normalB);
            normalB.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            hkVector4f unitNormalB = normalB;
            // Q14: named end points give the load order.
            hkVector4f edgeEnd = verticesA[(i + 1) % numVertices];
            hkVector4f edgeStart = verticesA[i];
            edge.setSub(edgeEnd, edgeStart);
            cross.setCross(normalA, unitNormalB);
            edge.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
            if (edge.dot<3>(cross).isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                if (m_triangleIsInterior.get(l.m_key) || unitNormalB.dot<3>(normalA).isLess(cosThreshold))
                {
                    isInterior = false;
                    break;
                }
            }
        }

        if (isInterior)
        {
            m_triangleIsInterior.set(key);
        }
    }
}
}   // namespace f4m_14157e250
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
