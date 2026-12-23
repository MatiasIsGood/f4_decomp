// src/f4staging/f4blk_141dd0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dd71f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dd71f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int { TRIANGLE = 4 };
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
    hkUint64 m_padding;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;
    enum { IS_COMPOSITE = 4, IS_QUAD = 0x1000 };
};

template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(hkAddByteOffset(this, m_offset)); }
    const T *begin() const { return reinterpret_cast<const T *>(hkAddByteOffset(this, m_offset)); }
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
  public:
    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_paddingVertices[3];
};
class hknpConvexPolytopeShape : public hknpConvexShape {
  public:
    hkRelArray<hkVector4f> m_planes;
    struct Face;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
  public:
    __forceinline void setVertices(const hkVector4f *vertices) {
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1], vertices[0]);
        ac.setSub(vertices[2], vertices[0]);
        plane.setCross(ab, ac);
        // Normalize all four plane coefficients by the length of the three-component normal.
        const hkSimdFloat32 invLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(invLength);
        hkcdVertex *verts = m_vertices.begin();
        hkVector4f *planes = m_planes.begin();
        for (int i = 0; i < 4; ++i)
            static_cast<hkVector4f &>(verts[i]) = vertices[i];
        for (int i = 0; i < 4; ++i)
            verts[i].setInt24W(i);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};
struct hknpInplaceTriangleShape {
    __declspec(align(16)) hkUint8 m_buffer[240];
};
struct hknpBody {
    hkTransformf m_transform;
};
struct hknpCdBodyBase {
    const hknpBody *m_body;
    const struct hknpBodyQuality *m_quality;
    const struct hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const class hknpMaterial *m_material;
    unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape *m_leafShape;
    const hkTransformf *m_transform;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void reset() {
        m_key = ~0u;
        m_size = 0;
    }
};
struct hknpShapeTagPathEntry {
    hkUint16 m_shapeTag;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
};
template <class T, int N> struct hkFixedInplaceArray {
    T m_data[N];
    int m_size;
};

// The in-place constructor receives the triangle buffer and convex radius.
extern void FUN_14151ea40(hknpInplaceTriangleShape *self, float convexRadius);
extern bool FUN_14169c4c0(hkMatrix3f const *self, const hkMatrix3f &t, const hkSimdFloat32 &sZ);
extern void FUN_1416540a0(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b);

struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    enum { TRANSFORM_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, HAS_TRIANGLES = 16 };

    __forceinline void reset(const hkTransformf &transform) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath.m_size = 0;
        m_flags = SCALE_IDENTITY;
        if (FUN_14169c4c0(&transform.getRotation(), hkMatrix3f::getIdentity(),
                          hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                m_flags |= TRANSFORM_IDENTITY;
        }
        for (int i = 0; i < 10; ++i)
            m_shapeTags[i] = 0xffff;
    }
    __forceinline const hknpShape *getShape() {
        if ((m_flags & HAS_TRIANGLES) && !m_shapeOut) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 flags = m_trianglesFlags[0];
            triangle->setVertices(m_vertices);
            triangle->m_flags = flags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(flags & hknpShape::IS_QUAD)) {
                // A triangle closes on its first vertex in the fourth slot.
                hkcdVertex *verts = triangle->m_vertices.begin();
                verts[3] = verts[0];
            }
            m_shapeOut = triangle;
            m_shapeTagOut = m_shapeTags[0];
        }
        return m_shapeOut;
    }
};
class hknpBackfaceCollisionModifier {
  public:
    static unsigned CheckBackface(const hknpCdBody *, const hkVector4f &, bool);
};

// src: PC_PDB_2019 0x141dd71f0
unsigned hknpBackfaceCollisionModifier::CheckBackface(const hknpCdBody *apCdBody,
                                                      const hkVector4f &arContactNorm, bool abFlip) {
    if (apCdBody) {
        const hknpShape *leafShape = apCdBody->m_leafShape;
        const hkTransformf *transform = apCdBody->m_transform;
        hknpShapeCollector leafShapeCollector;
        hknpInplaceTriangleShape prototype;
        leafShapeCollector.m_triangleShapePrototype =
            reinterpret_cast<hknpTriangleShape *>(prototype.m_buffer);
        leafShapeCollector.m_parentShapeKeyPath.reset();
        leafShapeCollector.m_shapeTagPath.m_size = 0;
        FUN_14151ea40(&prototype, 0.01f);
        if (!apCdBody->m_leafShape && apCdBody->m_rootShape &&
            (apCdBody->m_rootShape->m_flags & hknpShape::IS_COMPOSITE) && apCdBody->m_shapeKey != ~0u &&
            apCdBody->m_body) {
            leafShapeCollector.reset(apCdBody->m_body->m_transform);
            apCdBody->m_rootShape->getLeafShapes(&apCdBody->m_shapeKey, 1, &leafShapeCollector);
            leafShape = leafShapeCollector.getShape();
            transform = &leafShapeCollector.m_transformOut;
        }
        if (leafShape && leafShape->getType() == hknpShapeType::TRIANGLE && transform) {
            const hknpTriangleShape *triangle = static_cast<const hknpTriangleShape *>(leafShape);
            hkVector4f normal;
            FUN_1416540a0(&normal, transform->getRotation(), triangle->m_planes.begin()[0]);
            const hkSimdFloat32 dot = normal.dot<3>(arContactNorm);
            if (abFlip)
                return dot.isGreaterZero();
            return dot.isLessZero();
        }
    }
    return 0;
}
}   // namespace f4m_141dd71f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
