// src/f4staging/f4blk_140270000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"

// @f4 0x14027a0a0
namespace f4m_14027a0a0 {
struct QuantizedBounds
{
    uint16_t minimum[4];
    uint16_t maximum[4];
};

bool FUN_14027a0a0(const QuantizedBounds& bounds)
{
    return bounds.maximum[0] < bounds.minimum[0] ||
           bounds.maximum[1] < bounds.minimum[1] ||
           bounds.maximum[2] < bounds.minimum[2];
}
}   // namespace f4m_14027a0a0

// @f4 0x14027a0d0
namespace f4m_14027a0d0 {
struct Object
{
    __m128 unknown000;
    __m128 unknown010;
};

bool FUN_14027a0d0(const Object* object)
{
    __m128 second = object->unknown010;
    __m128 first = object->unknown000;
    return _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0), _mm_shuffle_ps(first, first, 0))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0x55), _mm_shuffle_ps(first, first, 0x55))
        || _mm_ucomilt_ss(_mm_shuffle_ps(second, second, 0xaa), _mm_shuffle_ps(first, first, 0xaa));
}
}   // namespace f4m_14027a0d0

// @f4 0x14027a330
namespace f4m_14027a330 {
struct BoundsBox_14027a330 {
    uint16_t minX;  
    uint16_t minY;  
    uint16_t minZ;  
    uint16_t unk06; 
    uint16_t maxX;  
    uint16_t maxY;  
    uint16_t maxZ;  
};

int FUN_14027a330(const BoundsBox_14027a330* box)
{
    return printf("[(%i, %i, %i), (%i, %i, %i)]",
                  box->minX, box->minY, box->minZ,
                  box->maxX, box->maxY, box->maxZ);
}
}   // namespace f4m_14027a330

// @f4 0x14027a380
#pragma push_macro("g_vectorfConstants")
namespace f4m_14027a380 {
#define g_vectorfConstants DAT_143828450


class hkRefCountedProperties;
class hkcdVertex;
class hknpShapeSignals;

// src: PC_PDB_2019, shape type and dispatch names from the shape declarations.
struct hknpShapeType
{
    enum Enum { CONVEX };
};

struct hknpCollisionDispatchType
{
    enum Enum : unsigned char;
};

// src: PC_PDB_2019 0x14027a380
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;

    enum FlagsEnum : unsigned short;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: reasoned name for the relative array of convex support vertices.
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;
    unsigned short m_offset;
};

// src: PC_PDB_2019, convex shape class named in the shape utilities.
class hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};

extern const char DAT_142c684c8[];
extern const char DAT_142c684d8[];
extern const char DAT_142c684e8[];
extern const char DAT_142c684f0[];
extern const char DAT_142c684f8[];
extern const char DAT_142c68508[];
extern const char DAT_142c68518[];
extern const char DAT_142c68528[];
extern const char DAT_142c68538[];

namespace NVFlex
{
// src: PC_PDB_2019 0x14027a380
void printHknpShapeInfo(const hknpShape& s)
{
    printf(DAT_142c684c8, s.getNumberOfFaces());
    printf(DAT_142c684d8, s.m_convexRadius);

    hkAabb aabb;
    s.calcAabb(hkTransformf::getIdentity(), aabb);

    const float minX = aabb.m_min.getComponent<0>().getReal();
    const float minY = aabb.m_min.getComponent<1>().getReal();
    const float maxX = aabb.m_max.getComponent<0>().getReal();
    const float maxY = aabb.m_max.getComponent<1>().getReal();
    const float maxZ = aabb.m_max.getComponent<2>().getReal();
    const float minZ = aabb.m_min.getComponent<2>().getReal();
    const float x = maxX - minX;
    const float y = maxY - minY;
    const float minXY = !(x >= y) ? x : y;
    const float z = maxZ - minZ;
    float minExtent = !(z >= minXY) ? z : (!(x >= y) ? x : y);
    float maxExtent = z > (x > y ? x : y) ? z : (x > y ? x : y);
    const float diameter = 2.0f * s.m_convexRadius;
    minExtent -= diameter;
    maxExtent -= diameter;
    printf(DAT_142c684e8, minExtent);
    printf(DAT_142c684f0, maxExtent);
    printf(DAT_142c684f8, maxExtent / minExtent);

    if (s.getType() == hknpShapeType::CONVEX)
    {
        const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(s);
        const hkTransformf& transform = hkTransformf::getIdentity();
        hkAabb coreAabb;
        coreAabb.setEmpty();
        const int count = convex.m_vertices.getSize();
        const hkVector4f* vertices = convex.m_vertices.begin();

        for (int i = 0; i < count; i += 4, vertices += 4)
        {
            const hkMatrix3f rotation = transform.getRotation();
            const hkVector4f vertex0 = vertices[0];
            const hkVector4f vertex1 = vertices[1];
            const hkVector4f vertex2 = vertices[2];
            const hkVector4f vertex3 = vertices[3];
            hkVector4f point0, point1, point2, point3;
            point0._setRotatedDir(rotation, vertex0);
            point1._setRotatedDir(rotation, vertex1);
            point2._setRotatedDir(rotation, vertex2);
            point3._setRotatedDir(rotation, vertex3);
            coreAabb.includePoint(point0);
            coreAabb.includePoint(point1);
            coreAabb.includePoint(point2);
            coreAabb.includePoint(point3);
        }

        coreAabb.m_min.add(transform.getTranslation());
        coreAabb.m_max.add(transform.getTranslation());

        printf(DAT_142c68508, count);

        hkVector4f extent;
        coreAabb.getExtents(extent);
        const hkSimdFloat32 minVertexExtent =
            extent.getComponent<0>().isLess(extent.getComponent<1>().isLess(extent.getComponent<2>())
                                                ? extent.getComponent<1>()
                                                : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isLess(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                          : extent.getComponent<2>());
        const hkSimdFloat32 maxVertexExtent =
            extent.getComponent<0>().isGreater(extent.getComponent<1>().isGreater(extent.getComponent<2>())
                                                   ? extent.getComponent<1>()
                                                   : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isGreater(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                             : extent.getComponent<2>());
        printf(DAT_142c68518, minVertexExtent.getReal());
        printf(DAT_142c68528, maxVertexExtent.getReal());
        printf(DAT_142c68538, maxVertexExtent.getReal() / minVertexExtent.getReal());
    }
}
}
}   // namespace f4m_14027a380
#pragma pop_macro("g_vectorfConstants")
