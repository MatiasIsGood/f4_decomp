// src/f4staging/f4blk_141510000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1415170e0
namespace f4m_1415170e0 {
// src: Havok (hkVector4f: one SIMD quad)
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex: a hkVector4f with the vertex id in w)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkPadSpu<T>)
template <class T> class hkPadSpu
{
public:
    void operator=(const T& t) { m_storage = t; }
    operator T() const { return m_storage; }

    T m_storage;
};

namespace hkcdGsk
{
    // src: Havok (hkcdGsk::Cache: the simplex vertex ids, then the packed dimensions)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 00
        unsigned char m_dimAb;          // 04
    };
}

// src: reasoned (the shapes this interface reads are vertex arrays)
struct hkcdGskVertexShape
{
    const hkcdVertex* m_vertices;   // 00
};

namespace hkcdGskBase
{
    // src: PC_PDB_2019 (hkcdGskBase::ShapeInterface)
    struct ShapeInterface
    {
        virtual ~ShapeInterface();
    };
}

// src: PC_PDB_2019 (hkcdGsk_Vector4ShapeInterface)
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
    void _unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
                      hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

// src: PC_PDB_2019 0x1415170e0
void hkcdGsk_Vector4ShapeInterface::_unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
                                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const
{
    const hkcdGsk::Cache* cache = static_cast<const hkcdGsk::Cache*>(gskCache);
    const hkcdGskVertexShape* a = static_cast<const hkcdGskVertexShape*>(shapeA);
    const hkcdGskVertexShape* b = static_cast<const hkcdGskVertexShape*>(shapeB);

    const unsigned int dims = cache->m_dimAb;
    dimA = dims >> 6;
    dimB = dims & 3;
    {
        int n = dimA;
        hkcdVertex* dst = verticesOfAinA;
        const unsigned char* ids = cache->m_vertexIds;
        do
        {
            int id = *ids++;
            *dst++ = a->m_vertices[id];
        } while (--n);
    }
    {
        const unsigned char* ids = cache->m_vertexIds + (dims >> 6);
        hkcdVertex* dst = verticesOfBinB;
        int n = dimB;
        do
        {
            int id = *ids++;
            *dst++ = b->m_vertices[id];
        } while (--n);
    }
}
}   // namespace f4m_1415170e0

// @f4 0x141517240
namespace f4m_141517240 {
// src: PC_PDB_2019 0x140060630 (twin 0x141517240)

struct hkMemoryAllocator_141517240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141517240 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141517240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141517240*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141517240<Elem_141517240>;
}   // namespace f4m_141517240

// @f4 0x1415178b0
namespace f4m_1415178b0 {
extern const unsigned char DAT_142dcab80[];

class hkcdGskBase
{
protected:
    static int findClosestTriangleBackup(const hkVector4f& point, const hkVector4f* vertices,
                                         const hkVector4f& edgeTests, const hkSimdFloat32& tolerance);
};

// src: PC_PDB_2019 0x1415178b0
int hkcdGskBase::findClosestTriangleBackup(const hkVector4f& point, const hkVector4f* vertices,
                                          const hkVector4f& edgeTests, const hkSimdFloat32&)
{
    const hkLong vertexStride = sizeof(hkVector4f);
    int mask = edgeTests.greaterEqualZero().getMask();
    unsigned secondBit = 2;
    hkLong thirdOffset = 2 * vertexStride;
    unsigned firstBit = 1;
    unsigned thirdBit = 4;
    hkLong secondOffset = vertexStride;
    hkLong firstOffset = 0;

    for (int pass = 0; pass != 3; ++pass)
    {
        if ((mask & firstBit) && (mask & secondBit))
        {
            const hkVector4f& origin = *hkAddByteOffsetConst(vertices, thirdOffset);
            hkVector4f firstEdge;
            firstEdge.setSub(*hkAddByteOffsetConst(vertices, firstOffset), origin);
            hkVector4f secondEdge;
            secondEdge.setSub(*hkAddByteOffsetConst(vertices, secondOffset), origin);
            hkVector4f toPoint;
            toPoint.setSub(point, origin);
            hkVector4f toOpposite;
            toOpposite.setSub(vertices[3], origin);

            // Compare the projected directions without dividing by either projection.
            const hkSimdFloat32 firstPoint = toPoint.dot<3>(firstEdge);
            const hkSimdFloat32 secondPoint = toPoint.dot<3>(secondEdge);
            const hkSimdFloat32 firstOpposite = toOpposite.dot<3>(firstEdge);
            const hkSimdFloat32 secondOpposite = toOpposite.dot<3>(secondEdge);
            hkSimdFloat32 firstProduct;
            firstProduct.setMul(firstPoint, secondOpposite);
            hkSimdFloat32 secondProduct;
            secondProduct.setMul(firstOpposite, secondPoint);
            if (firstProduct.isLess(secondProduct))
                mask &= ~secondBit;
            else
                mask &= ~firstBit;
        }

        secondBit = thirdBit;
        thirdBit = firstBit;
        firstBit = _rotl(firstBit, 1);
        secondOffset = thirdOffset;
        thirdOffset = firstOffset;
        firstOffset += vertexStride;
    }

    if (mask & 7)
        return DAT_142dcab80[mask];
    return -1;
}
}   // namespace f4m_1415178b0
