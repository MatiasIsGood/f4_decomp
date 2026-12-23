// src/f4staging/f4blk_141900000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141901310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141901310 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;
};
template <class T> class hkRelArray {
public:
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class __declspec(align(16)) hknpConvexShape : public hknpShape {};
class hknpTriangleShape : public hknpConvexShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b,
                                  const hkVector4f &c, const hkVector4f &d) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();

    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = d;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(3);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }

  
  char m_convexData[8];
  hkRelArray<hkVector4f> m_vertices;
  char m_polytopeData[0xc];
  hkRelArray<hkVector4f> m_planes;
};

struct hknpBody { hkTransformf m_transform; };
struct hknpBodyQuality; struct hknpMotion; class hknpMaterial;
struct hknpCdBodyBase {
    const hknpBody *m_body;
    const hknpBodyQuality *m_quality;
    const hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const hknpMaterial *m_material;
    unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape *m_leafShape;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    __forceinline void reset() { m_key = ~0u; m_size = 0; }
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[256];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}
};
struct hknpManifoldCollisionCache { union { unsigned m_bodyIdA; unsigned m_shapeKey; }; };
struct hkcdManifold4 {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};
struct hknpManifold : hkcdManifold4 {
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial *m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    const struct hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hkcdVertex : public hkVector4f {};
class hkcdWeldingUtil {
public:
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;
        hkVector4f m_velocityDirection, m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity, m_maxAllowedTotalCastDistance, m_gskDistance, m_extraConvexRadius,
            m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
};



class hknpWeldingUtil {
public:
    enum motionWeldSetupResult { READY, PENETRATING, SEPARATING, BEYOND_CAST };
    static motionWeldSetupResult setupMotionWeldConfigBodyB(const hknpCdBody&, const hknpCdBodyBase&,
        const hknpManifold&, const hkSimdFloat32&, hkcdWeldingUtil::MotionWeldConfig*, hkcdVertex*, hknpShapeCollector*);
};

// src: PC_PDB_2019 0x141901310
hknpWeldingUtil::motionWeldSetupResult hknpWeldingUtil::setupMotionWeldConfigBodyB(const hknpCdBody& cdBodyA,
    const hknpCdBodyBase& cdBodyB, const hknpManifold& manifold, const hkSimdFloat32& accuracy,
    hkcdWeldingUtil::MotionWeldConfig* config, hkcdVertex* vertexBufferB, hknpShapeCollector* leafShapeCollector)
{
    const hkSimdFloat32 tolerance = accuracy;
    const hkSimdFloat32 distance = manifold.m_gskPosition.getComponent<3>();
    if (distance.isLess(-tolerance))
        return PENETRATING;
    const hkSimdFloat32 approach = -config->m_velocityDirection.dot<3>(manifold.m_normal);
    if ((config->m_relLinearVelocity * approach).isLess(config->m_allowedApproachingVelocity))
        return SEPARATING;
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(approach);
    if ((distance * inverse + tolerance).isGreater(config->m_maxAllowedTotalCastDistance))
        return BEYOND_CAST;
    const hknpShape* shape = cdBodyB.m_rootShape;
    const hkTransformf* transform;
    if (shape->m_dispatchType == 2) {
        const hkTransformf& bodyTransform = cdBodyB.m_body->m_transform;
        unsigned key = manifold.m_collisionCache->m_shapeKey;
        hknpShapeCollector& collector = *leafShapeCollector;
        collector.m_shapeOut = 0;
        collector.m_parentShape = 0;
        collector.m_parentShapeKeyPath.reset();
        collector.m_transformOut = bodyTransform;
        collector.m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        collector.m_numShapeTags = 0;
        collector.m_flags = 8;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (bodyTransform.getRotation().isApproximatelyEqualSimd(hkMatrix3f::getIdentity(), epsilon)) {
            collector.m_flags |= 4;
            if (bodyTransform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                collector.m_flags |= 1;
        }
        for (int i=0; i<10; ++i)
            collector.m_shapeTags[i] = 0xffff;
        cdBodyB.m_rootShape->getLeafShapes(&key, 1, &collector);
        if (collector.m_flags & 16) {
            hknpTriangleShape* triangle = collector.m_triangleShapePrototype;
            unsigned short flags = collector.m_trianglesFlags[0];
            triangle->_setVertices(collector.m_vertices[0], collector.m_vertices[1], collector.m_vertices[2], collector.m_vertices[3]);
            triangle->m_flags = flags;
            triangle->m_convexRadius = collector.m_convexRadius;
            triangle->m_userData = collector.m_parentShape->m_userData;
            if (!(flags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            collector.m_shapeOut = triangle;
        }
        collector.m_shapeTagOut = collector.m_shapeTags[0];
        shape = collector.m_shapeOut;
        transform = &collector.m_transformOut;
    } else {
        transform = &cdBodyB.m_body->m_transform;
    }
    config->m_aTb._setMulInverseMul(config->m_transformA, *transform);
    hkSimdFloat32 radius = hkSimdFloat32::fromFloat(cdBodyA.m_leafShape->m_convexRadius) +
                           hkSimdFloat32::fromFloat(shape->m_convexRadius);
    hkSimdFloat32 penetration;
    penetration.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -(distance - radius));
    hkSimdFloat32 remaining = tolerance - penetration;
    const int count = shape->getNumberOfSupportVertices();
    const hkcdVertex* vertices = shape->getSupportVertices(vertexBufferB, 256);
    config->m_numVerticesB = count;
    config->m_verticesB = vertices;
    hkSimdFloat32 used;
    used.setMin(remaining, radius);
    remaining.sub(used);
    config->m_extraConvexRadius.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), radius - remaining);
    config->m_allowedPenetration = remaining;
    config->m_gskDistance = distance;
    return READY;
}
}   // namespace f4m_141901310
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
