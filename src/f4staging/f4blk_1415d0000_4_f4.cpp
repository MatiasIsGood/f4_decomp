// src/f4staging/f4blk_1415d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415d4f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d4f10 {
// src: PC_PDB_2019 0x1415d4f10
// hkcdStaticMeshTree<...>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> constructor:
// keeps the source geometry, starts with the identity triangle remap and marks every vertex as used.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-in for hkBitField (hkArray<hkUint32> words + bit count).
class hkBitFieldStandIn
{
public:
    __forceinline hkBitFieldStandIn() : m_numBits(0) {}

    __forceinline int getNumWords() const { return (m_numBits + 31) >> 5; }

    __forceinline void setSizeAndFill(int numBits, int value)
    {
        m_numBits = numBits;
        const int numWords = getNumWords();
        m_words.setSize(numWords);
        const hkUint32 fill = value ? 0xffffffff : 0;
        hkUint32* words = m_words.begin();
        for (int i = numWords - 1; i >= 0; i--)
        {
            *words++ = fill;
        }
    }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

// Private stand-in: the source geometry interface (triangle count in slot 1, vertex count in slot 2).
class hknpCompressedMeshShapeGeometryStandIn
{
public:
    virtual ~hknpCompressedMeshShapeGeometryStandIn();
    virtual int getNumTriangles() const = 0;
    virtual int getNumVertices() const = 0;
};

namespace hknpCompressedMeshShapeInternals
{
    struct GeometryProvider
    {
        hknpCompressedMeshShapeGeometryStandIn* m_geometry;
    };
}

struct hknpCompressedMeshShapeTreeDataRun;

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree
{
    struct GeometryProvider
    {
        virtual ~GeometryProvider() {}
        virtual int getNumTriangles() const = 0;
    };

    template <typename GEOMETRY>
    struct BuildGeometryProvider : public GeometryProvider
    {
        BuildGeometryProvider(const GEOMETRY& geometry);
        virtual ~BuildGeometryProvider();
        virtual int getNumTriangles() const;

        const GEOMETRY* m_geometry;
        hkArray<int> m_triangleRemap;
        hkBitFieldStandIn m_usedVertices;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> CmsMeshTree;

template <>
template <>
CmsMeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>::BuildGeometryProvider(
    const hknpCompressedMeshShapeInternals::GeometryProvider& geometry)
    : m_geometry(&geometry)
{
    const int numTriangles = geometry.m_geometry->getNumTriangles();
    m_triangleRemap.setSize(numTriangles);
    for (int i = 0; i < m_triangleRemap.getSize(); i++)
    {
        m_triangleRemap[i] = i;
    }
    m_usedVertices.setSizeAndFill(geometry.m_geometry->getNumVertices(), 1);
}
}   // namespace f4m_1415d4f10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
