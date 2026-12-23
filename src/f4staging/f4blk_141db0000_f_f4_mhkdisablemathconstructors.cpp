// src/f4staging/f4blk_141db0000_f_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dbf230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dbf230 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpBody;

template <typename T>
class hkLocalArray : public hkArray<T>
{
};

template <typename T>
struct hkRelArray
{
    hkUint16 m_size;     // 0x0
    hkUint16 m_offset;   // 0x2, from this field

    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};

// src: reasoned (hknp shape base layout from the stores below)
class hknpShape : public hkReferencedObject
{
public:
    hknpShape(float convexRadius)
    {
        m_convexRadius = convexRadius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
    }

    hkUint16 m_flags;              // 0x10
    hkUint8 m_numShapeKeyBits;     // 0x12
    hkUint8 m_dispatchType;        // 0x13
    float m_convexRadius;          // 0x14
    hkUint64 m_userData;           // 0x18
    void* m_properties;            // 0x20
    hkUint64 m_reserved;           // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, float convexRadius, int sizeOfBaseClass) : hknpShape(convexRadius)
    {
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - 0x30);
        m_vertices.m_size = hkUint16(numVertices);
    }

    hkRelArray<hkVector4f> m_vertices;   // 0x30
    hkUint32 m_reserved34;               // 0x34
    hkUint64 m_reserved38;               // 0x38
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(const hkVector4f& center, float radius) : hknpConvexShape(4, radius, sizeof(hknpConvexShape))
    {
        m_flags = 0x111;
        hkVector4f* vertices = m_vertices.begin();
        vertices[0] = center;
        vertices[1] = center;
        vertices[2] = center;
        vertices[3] = center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }

    hkVector4f m_storage[4];   // 0x40
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float convexRadius, int sizeOfBaseClass)
        : hknpConvexShape(numVertices, convexRadius, sizeOfBaseClass)
    {
        m_flags = 0x103;
        m_planes.m_size = hkUint16(numFaces + 2);
        m_planes.m_offset = 0xb0;
        m_faces.m_size = hkUint16(numFaces);
        m_faces.m_offset = 0x12c;
        m_indices.m_size = hkUint16(numIndices);
        m_indices.m_offset = 0x148;
    }

    static int __cdecl calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hkUint32> m_faces;      // 0x44
    hkRelArray<hkUint8> m_indices;     // 0x48
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius)
        : hknpConvexPolytopeShape(8, 6, 0x18, radius, sizeof(hknpCapsuleShape))
    {
        init(a, b);
    }

protected:
    void init(const hkVector4f& a, const hkVector4f& b);

public:
    hkVector4f m_a;   // 0x50
    hkVector4f m_b;   // 0x60
};

struct hknpCollisionQuery
{
    hkUint8 m_header[12];     // 0x00
    hkUint32 m_filterData;    // 0x0c
    hkUint8 m_filter[16];     // 0x10
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

class bhkCollisionQueryRequest
{
public:
    bool InitializeCommand(hknpClosestPointsQuery& arQuery, hkTransformf& arQueryShapeTransform,
                           hkLocalArray<const hknpShape*>& arLocalQueryObjectA) const;

    hkVector4f From;                     // 0x00
    hkVector4f To;                       // 0x10
    hkVector4f Vec;                      // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    hkRefPtr<const hknpShape> spShape;   // 0x38
    unsigned int uiFilter;               // 0x40
    unsigned int uiFlags;                // 0x44
    unsigned int uiResultIdx;            // 0x48
};

// src: PC_PDB_2019 0x141dbf230
bool bhkCollisionQueryRequest::InitializeCommand(hknpClosestPointsQuery& arQuery, hkTransformf& arQueryShapeTransform,
                                                 hkLocalArray<const hknpShape*>& arLocalQueryObjectA) const
{
    if ((uiFlags & 7) == 2)
    {
        arQuery.m_filterData = uiFilter;
        if (!((uiFlags >> 16) & 1))
        {
            arQuery.m_shape = spShape;
            arQueryShapeTransform.setTranslation(From);
            arQuery.m_maxDistance = To(0);
            hkQuaternionf rot;
            rot.m_vec = Vec;
            arQueryShapeTransform.getRotation().set(rot);
            return true;
        }

        if (To(3) <= 0.0f)
        {
            void* buffer = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().temp(), sizeof(hknpSphereShape));
            const float radius = To(0);
            hknpShape* shape = new (buffer) hknpSphereShape(From, radius);
            shape->setMemorySizeAndFlags(0);
            arQuery.m_shape = shape;
        }
        else
        {
            int size = hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(8, 6, 0x18, sizeof(hknpCapsuleShape));
            void* buffer = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().temp(), size);
            const hkVector4f& capsuleEnd = To;
            const float radius = capsuleEnd(3);
            hknpShape* shape = new (buffer) hknpCapsuleShape(From, capsuleEnd, radius);
            shape->setMemorySizeAndFlags(0);
            arQuery.m_shape = shape;
        }
        arLocalQueryObjectA.pushBack(arQuery.m_shape);

        arQueryShapeTransform.setIdentity();
        arQuery.m_maxDistance = 0.0f;
        return true;
    }
    return false;
}
}   // namespace f4m_141dbf230
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
