// src/f4staging/f4blk_1417b0000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417bdd30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417bdd30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkSphere
{
public:
    hkSphere(hkVector4fParameter pos, hkReal radius)
    {
        m_pos = pos;
        m_pos(3) = radius;
    }
    const hkVector4& getPosition() const { return m_pos; }
    void setPosition(hkVector4fParameter pos) { m_pos.setXYZ(pos); }
    hkReal getRadius() const { return m_pos(3); }
    void setRadius(hkReal r) { m_pos(3) = r; }

    hkVector4 m_pos;                         // 0x00
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;                             // 0x00
        int m_b;                             // 0x04
        int m_c;                             // 0x08
        int m_material;                      // 0x0c
    };

    hkGeometry() {}

    hkArray<hkVector4> m_vertices;           // 0x10
    hkArray<Triangle> m_triangles;           // 0x20
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4>& lines, hkMemoryAllocator& a);

    void setTransform(const hkTransform& transform) { m_transform = transform; }

    int m_type;                              // 0x10
    hkTransform m_transform;                 // 0x20
    hkGeometry* m_geometry;                  // 0x60
};

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    hkDisplaySphere(const hkSphere& sphere, int xRes);

    hkSphere m_sphere;                       // 0x70
    int m_xRes;                              // 0x80
    int m_yRes;                              // 0x84
};

class hkDisplayCapsule : public hkDisplayGeometry
{
public:
    hkDisplayCapsule(const hkVector4& top, const hkVector4& bottom, hkReal radius, int numSides = 8, int numHeightSegments = 1);

    hkVector4 m_top;                         // 0x70
    hkVector4 m_bottom;                      // 0x80
    hkReal m_radius;                         // 0x90
    int m_numSides;                          // 0x94
    int m_numHeightSegments;                 // 0x98
};

class hkDisplayConvex : public hkDisplayGeometry
{
public:
    hkDisplayConvex(hkGeometry* geom);
};

class hkDisplayAABB : public hkDisplayGeometry
{
public:
    hkDisplayAABB(const hkVector4& min, const hkVector4& max);

    hkVector4 m_minExtent;                   // 0x70
    hkVector4 m_maxExtent;                   // 0x80
};

class hkDisplayWireframe : public hkDisplayGeometry
{
public:
    hkDisplayWireframe();

    hkArray<hkVector4> m_lines;              // 0x70
};

class hknpConvexShape;

class hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };

    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
    };

    struct BuildSurfaceGeometryConfig
    {
        BuildSurfaceGeometryConfig()
            : m_radiusMode(CONVEX_RADIUS_DISPLAY_NONE), m_storeShapeKeyInTriangleMaterial(false), m_unk08(0), m_unk10(0)
        {
        }

        ConvexRadiusDisplayMode m_radiusMode;     // 0x00
        hkBool m_storeShapeKeyInTriangleMaterial; // 0x04
        void* m_unk08;                            // 0x08
        int m_unk10;                              // 0x10
    };

    virtual int getType() const;
    virtual void unk28();
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;

    const hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const hknpConvexShape*>(this) : 0;
    }

    hkUint16 m_flags;                        // 0x10
    hkUint8 m_numShapeKeyBits;               // 0x12
    hkUint8 m_dispatchType;                  // 0x13
    hkReal m_convexRadius;                   // 0x14
    hkUint64 m_userData;                     // 0x18
    void* m_properties;                      // 0x20
    hkUint64 m_unk28;                        // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
    const hkVector4* getVertices() const
    {
        return reinterpret_cast<const hkVector4*>(reinterpret_cast<const hkUint8*>(&m_numVertices) + m_verticesOffset);
    }

    hkUint16 m_numVertices;                  // 0x30
    hkUint16 m_verticesOffset;               // 0x32
};

class hknpSphereShape : public hknpConvexShape
{
};

class hknpCapsuleShape : public hknpConvexShape
{
public:
    hkVector4 unk40;                         // 0x40
    hkVector4 m_a;                         // 0x50
    hkVector4 m_b;                           // 0x60
};

class hknpScaledConvexShapeBase : public hknpShape
{
public:
    hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4& scale, hknpShape::ScaleMode mode);

    const hknpConvexShape* m_childShape;     // 0x30
    hkUint64 unk38;                          // 0x38
    hkVector4 m_scale;                       // 0x40
    hkVector4 m_translation;                 // 0x50
};

struct hknpShapeInstance
{
    enum Flags
    {
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    int getFlags() const { return m_transform.getRotation().getColumn<0>().getInt24W(); }
    hkBool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }

    hkTransform m_transform;                 // 0x00
    hkVector4 m_scale;                       // 0x40
    const hknpShape* m_shape;                // 0x50
    hkUint16 m_shapeTag;                     // 0x58
    hkUint16 m_destructionTag;               // 0x5a
    hkUint32 unk5c;                          // 0x5c
    hkUint8 m_isEmpty;                       // 0x60
    hkUint8 unk61;                           // 0x61
    hkUint16 unk62;                          // 0x62
    hkUint32 unk64;                          // 0x64
    hkUint64 unk68;                          // 0x68
    hkUint64 unk70;                          // 0x70
    hkUint64 unk78;                          // 0x78
};

struct hknpShapeInstanceId
{
    explicit hknpShapeInstanceId(int i) : m_value((hkInt16)i) {}
    hkInt16 value() const { return m_value; }
    hkInt16 m_value;
};

struct hknpShapeInstanceArray
{
    struct Iterator
    {
        Iterator(const hknpShapeInstanceArray& a) : m_array(a), m_index(-1) { next(); }

        void next()
        {
            while (++m_index < m_array.m_elements.getSize())
            {
                if (!m_array.m_elements[getIndex().value()].m_isEmpty)
                    return;
            }
            m_index = -1;
        }

        bool isValid() const { return m_index != -1; }
        hknpShapeInstanceId getIndex() const { return hknpShapeInstanceId(m_index); }
        const hknpShapeInstance& getValue() const { return m_array.m_elements[getIndex().value()]; }

        const hknpShapeInstanceArray& m_array;
        int m_index;
    };

    hkArray<hknpShapeInstance> m_elements;   // 0x00
};

class hknpCompoundShape : public hknpShape
{
public:
    hkUint64 unk30;                          // 0x30
    hkUint64 unk38;                          // 0x38
    hkUint64 unk40;                          // 0x40
    hkUint64 unk48;                          // 0x48
    hkUint64 unk50;                          // 0x50
    hkUint64 unk58;                          // 0x58
    hknpShapeInstanceArray m_instances;      // 0x60
};

namespace
{

// src: PC_PDB_2019 0x1417bdd30
void _buildShapeDisplayGeometriesRecursive(const hknpShape* shape, const hkTransform& transform, hkVector4fParameter scale,
                                           hknpShape::ConvexRadiusDisplayMode radiusMode, hkBool flipOrientation,
                                           hkArray<hkDisplayGeometry*>& displayGeometriesOut)
{
    const int type = shape->getType();
    switch (type)
    {
    case 2:
        {
            const hknpSphereShape* sphereShape = static_cast<const hknpSphereShape*>(shape);
            hkSphere sphere(sphereShape->getVertices()[0], sphereShape->m_convexRadius);
            hkVector4 pos;
            pos.setMul(sphere.getPosition(), scale.getComponent<0>());
            sphere.setPosition(pos);
            sphere.setRadius(sphere.getRadius() * scale(0));
            hkDisplaySphere* displaySphere = new hkDisplaySphere(sphere, 2);
            displaySphere->setTransform(transform);
            displayGeometriesOut.pushBack(displaySphere);
        }
        return;

    case 3:
        {
            const hknpCapsuleShape* capsuleShape = static_cast<const hknpCapsuleShape*>(shape);
            hkVector4 a = capsuleShape->m_a;
            hkVector4 b = capsuleShape->m_b;
            a.mul(scale.getComponent<0>());
            b.mul(scale.getComponent<0>());
            hkReal radius = capsuleShape->m_convexRadius * scale(0);
            hkDisplayCapsule* displayCapsule = new hkDisplayCapsule(a, b, radius);
            displayCapsule->setTransform(transform);
            displayGeometriesOut.pushBack(displayCapsule);
        }
        return;

    case 7:
    case 8:
        {
            const hknpCompoundShape* compoundShape = static_cast<const hknpCompoundShape*>(shape);
            for (hknpShapeInstanceArray::Iterator it(compoundShape->m_instances); it.isValid(); it.next())
            {
                const hknpShapeInstance& instance = it.getValue();
                if (instance.isEnabled())
                {
                    hkTransform instanceTransform;
                    instanceTransform.getRotation() = instance.m_transform.getRotation();
                    instanceTransform.getTranslation().setMul(instance.m_transform.getTranslation(), scale);
                    hkTransform newTransform;
                    newTransform.setMul(transform, instanceTransform);

                    hkVector4 newScale;
                    newScale.setMul(instance.m_scale, scale);
                    hkBool flip = (instance.getFlags() & hknpShapeInstance::FLIP_ORIENTATION) != 0;
                    const hknpShape* childShape = instance.m_shape;
                    __declspec(align(16)) hkUint8 scaledShapeBuffer[sizeof(hknpScaledConvexShapeBase)];
                    if (childShape->m_dispatchType == 1 && !newScale.allExactlyEqual<3>(hkVector4::getConstant<HK_QUADREAL_1>()))
                    {
                        hknpShape::ScaleMode mode = (instance.getFlags() & hknpShapeInstance::SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
                        hknpScaledConvexShapeBase* scaledShape = new (scaledShapeBuffer) hknpScaledConvexShapeBase(childShape->asConvexShape(), newScale, mode);
                        scaledShape->setMemorySizeAndFlags(0);
                        childShape = scaledShape;
                        newScale = hkVector4::getConstant<HK_QUADREAL_1>();
                    }
                    _buildShapeDisplayGeometriesRecursive(childShape, newTransform, newScale, radiusMode, flip, displayGeometriesOut);
                }
            }
        }
        return;

    default:
        if (type == 0xb)
        {
            const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(shape);
            const hknpConvexShape* childShape = scaledShape->m_childShape;
            if (childShape)
            {
                int childType = childShape->getType();
                if (childType == 2 || childType == 3)
                {
                    hkTransform offset;
                    offset.getRotation().setIdentity();
                    offset.getTranslation().setMul(scaledShape->m_translation, scale);
                    hkTransform newTransform;
                    newTransform.setMul(transform, offset);
                    hkVector4 newScale;
                    newScale.setMul(scaledShape->m_scale, scale);
                    _buildShapeDisplayGeometriesRecursive(scaledShape->m_childShape, newTransform, newScale, radiusMode, flipOrientation, displayGeometriesOut);
                    return;
                }
            }
        }

        {
            hkGeometry* geometry = new hkGeometry();
            hknpShape::BuildSurfaceGeometryConfig config;
            config.m_radiusMode = radiusMode;
            if (shape->buildSurfaceGeometry(config, geometry) == HK_SUCCESS)
            {
                if (flipOrientation)
                {
                    const int numTriangles = geometry->m_triangles.getSize();
                    for (int i = 0; i < numTriangles; i++)
                    {
                        int tmp = geometry->m_triangles[i].m_a;
                        geometry->m_triangles[i].m_a = geometry->m_triangles[i].m_b;
                        geometry->m_triangles[i].m_b = tmp;
                    }
                }
                const int numVertices = geometry->m_vertices.getSize();
                for (int i = 0; i < numVertices; i++)
                {
                    hkVector4& v = geometry->m_vertices[i];
                    v.mul(scale);
                }
                hkDisplayConvex* displayConvex = new hkDisplayConvex(geometry);
                displayConvex->setTransform(transform);
                displayGeometriesOut.pushBack(displayConvex);
            }
            else
            {
                delete geometry;
                hkAabb aabb;
                shape->calcAabb(transform, aabb);
                hkDisplayAABB displayAabb(aabb.m_min, aabb.m_max);
                hkDisplayWireframe* wireframe = new hkDisplayWireframe();
                // Q14: called through the base pointer, a virtual call as in the original
                hkDisplayGeometry* aabbGeometry = &displayAabb;
                aabbGeometry->getWireframeGeometry(wireframe->m_lines, hkContainerHeapAllocator::s_alloc);
                displayGeometriesOut.pushBack(wireframe);
            }
        }
        return;
    }
}

}
}   // namespace f4m_1417bdd30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
