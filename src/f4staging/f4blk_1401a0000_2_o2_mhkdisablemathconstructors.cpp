// src/f4staging/f4blk_1401a0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1401a2bd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1401a2bd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

struct hknpShapeType
{
    enum Enum
    {
        CONVEX,
        CONVEX_POLYTOPE,
        SPHERE,
        CAPSULE,
        TRIANGLE
    };
};

class hknpShape : public hkReferencedObject
{
public:
    __forceinline hknpShape(hkUint16 flags, hkUint8 dispatchType)
        : m_flagsAndBits(hkUint32(flags) | hkUint32(dispatchType) << 24)
    {
        m_properties = 0;
        m_userData = 0;
    }

    virtual hknpShapeType::Enum getType() const = 0;

    union
    {
        hkUint32 m_flagsAndBits;
        struct
        {
            hkUint16 m_flags;
            hkUint8 m_numShapeKeyBits;
            hkUint8 m_dispatchType;
        };
    };
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hknpConvexShape(hkUint16 flags, int numVertices, hkReal radius, int sizeOfBaseClass)
        : hknpShape(flags, 1)
    {
        m_convexRadius = radius;
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - offsetof(hknpConvexShape, m_vertices));
        m_vertices.m_size = hkUint16(numVertices);
    }

    virtual hknpShapeType::Enum getType() const;

    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
        : hknpConvexShape(1, 4, radius, sizeof(hknpSphereShape))
    {
        init(center);
    }

    virtual hknpShapeType::Enum getType() const;

    static hknpSphereShape* createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize);

protected:
    __forceinline void init(hkVector4fParameter center)
    {
        m_flags = 0x111;
        hkcdVertex* vertices = getVertices();
        vertices[0] = (const hkcdVertex&)center;
        vertices[1] = (const hkcdVertex&)center;
        vertices[2] = (const hkcdVertex&)center;
        vertices[3] = (const hkcdVertex&)center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
};

// src: PC_PDB_2019 0x1401a2bd0
hknpSphereShape* hknpSphereShape::createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize)
{
    hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
    shape->setMemorySizeAndFlags(0);
    return shape;
}
}   // namespace f4m_1401a2bd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1401a2d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1401a2d90 {
// src: PC_PDB_2019 0x1401a2d90 (hknpConvexShape::getSupportingVertex)
// src: Havok 2014.1.0 hkRelArray.h / hkRelArray.inl, hkcdVertex.h, hkcdSupportingVertex.inl
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const { return m_size; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f
{
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned long long m_userData;
    hkRefCountedProperties* m_properties;
};

class __declspec(align(16)) hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* svOut) const;
};

__forceinline void hkcdSupportingVertexPoints(const hkcdVertex* __restrict vertices, int numVertices, hkVector4fParameter direction, hkcdVertex* __restrict vertexOut)
{
    const hkVector4f* __restrict fvA = vertices;

    hk4xVector4 bestVertA;
    bestVertA.moveLoad(fvA);
    fvA += 4;
    int mainLoopVectors = numVertices - 4;

    // Q14: set directionAVec after loading bestVertA so stack spill order matches original
    hk4xSingle directionAVec;
    directionAVec.setVector(direction);

    hk4xReal bestDotA;
    bestDotA.setDot<3>(directionAVec, bestVertA);

    while (mainLoopVectors > 0)
    {
        hk4xVector4 vertA;
        vertA.moveLoad(fvA);
        hk4xReal curDotA;
        curDotA.setDot<3>(directionAVec, vertA);
        hk4xVector4 cmp;
        cmp.setBroadcast(curDotA);
        hk4xMask compA;
        bestDotA.less(cmp, compA);

        bestDotA.setSelect(compA, curDotA, bestDotA);
        bestVertA.setSelect(compA, vertA, bestVertA);

        fvA += 4;
        mainLoopVectors -= 4;
    }

    hkVector4f bestA;
    {
        hkVector4fComparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
        hkVector4fComparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

        hkSimdFloat32 bestDotA01;
        bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
        hkVector4f bestVertA01;
        bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
        hkSimdFloat32 bestDotA23;
        bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
        hkVector4f bestVertA23;
        bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

        hkVector4fComparison a01GTa23 = bestDotA01.greater(bestDotA23);
        bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
    }
    *(hkVector4f*)vertexOut = bestA;
}

void hknpConvexShape::getSupportingVertex(const hkVector4f& direction, hkcdVertex* svOut) const
{
    hkcdSupportingVertexPoints(m_vertices.begin(), m_vertices.getSize(), direction, svOut);
}
}   // namespace f4m_1401a2d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
