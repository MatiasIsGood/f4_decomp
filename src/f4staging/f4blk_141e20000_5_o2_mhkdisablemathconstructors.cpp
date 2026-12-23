// src/f4staging/f4blk_141e20000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e25680
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e25680 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019, Havok shape hierarchy and collector layouts
class hknpShape : public hkReferencedObject
{
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    const hkReferencedObject* m_properties;
};

class hknpCompositeShape : public hknpShape
{
protected:
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hkUint8> m_edgeWeldingMap;
    hkAabb m_aabb;
};

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* vertices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
};

struct hknpExternMeshShapeData;
class hknpTriangleShape;

// src: reasoned fields for shape key path and tag path entries
struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numKeyBits;
};

struct __declspec(align(16)) hknpShapeTagPathEntry
{
    const hknpShape* m_parentShape;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
    hkUint16 m_shapeTag;
};

template <typename T, int Capacity>
struct hkFixedInplaceArray
{
    T m_elements[Capacity];
    int m_size;
};

struct hknpShapeCollector
{
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 0x141e25680
int hknpExternMeshShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
    const hkUint32 SCALE_OUTPUT = 8;
    const hkUint32 TRIANGLE_OUTPUT = 16;
    const hkUint16 TRIANGLE_SHAPE_FLAGS = 0x9c3;
    const int MAX_TRIANGLES = 10;

    // Q14: __restrict alias lets the scale reset load hoist above the collector flag and scalar stores.
    hknpShapeCollector* __restrict collectorOut = collector;
    collectorOut->m_flags &= ~SCALE_OUTPUT;
    collectorOut->m_flags |= TRIANGLE_OUTPUT;

    int triangle = 0;
    hkBool flipWinding = false;
    const hkVector4f scale = collector->m_scaleOut;
    collectorOut->m_parentShape = this;
    collectorOut->m_convexRadius = 0.0f;
    collectorOut->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();

    const hkVector4f identityScale = hkVector4f::getConstant<HK_QUADREAL_1>();
    if (identityScale.notEqual(scale).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        if (scale.horizontalMul<3>().isSignBitSet())
        {
            flipWinding = true;
        }
    }

    // Q14: __restrict alias separates the mesh geometry from the collector output buffer.
    const hknpExternMeshShapeGeometry* __restrict geometry = m_geometry;
    const int count = numKeys < MAX_TRIANGLES ? numKeys : MAX_TRIANGLES;
    for (; triangle < count; ++triangle)
    {
        const int triangleIndex = static_cast<int>(keys[triangle] >> static_cast<hkUint8>(32 - m_numShapeKeyBits));
        hkVector4f rawVertices[4];
        geometry->getTriangleVertices(triangleIndex, rawVertices);
        rawVertices[0].mul(scale);
        rawVertices[1].mul(scale);
        rawVertices[2].mul(scale);

        hkVector4f* vertices = &collector->m_vertices[4 * triangle];
        vertices[0] = rawVertices[0];
        vertices[3] = rawVertices[0];
        if (!flipWinding)
        {
            vertices[1] = rawVertices[1];
            vertices[2] = rawVertices[2];
        }
        else
        {
            vertices[1] = rawVertices[2];
            vertices[2] = rawVertices[1];
        }

        collector->m_trianglesFlags[triangle] = TRIANGLE_SHAPE_FLAGS;
        collector->m_shapeTags[triangle] = geometry->getTriangleShapeTag(triangleIndex);
    }

    return count;
}
}   // namespace f4m_141e25680
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
