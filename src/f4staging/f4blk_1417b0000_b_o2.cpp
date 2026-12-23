// src/f4staging/f4blk_1417b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417bb470
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417bb470 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class hkcdVertex : public hkVector4f {};
struct hknpShapeType {
  enum Enum { SPHERE = 2, CAPSULE = 3 };
};
class hknpShape {
public:
  enum ScaleMode { SCALE_SURFACE = 0 };
};
class hknpShapeUtil {
public:
  static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex *__restrict, int,
                                    hknpShape::ScaleMode, hkVector4f *__restrict, float *__restrict,
                                    hkVector4f *__restrict);
};

// src: PC_PDB_2019 0x1417bb470
void hknpShapeUtil::calcScalingParameters(hknpShapeType::Enum shapeType,
                                          const hkcdVertex *__restrict vertices, int numVertices,
                                          hknpShape::ScaleMode mode, hkVector4f *__restrict scaleInOut,
                                          float *__restrict radiusInOut, hkVector4f *__restrict offsetOut) {
  hkVector4f minimumScale, scale;
  minimumScale.setAll(0.001f);
  scale.setMax(*scaleInOut, minimumScale);
  if (shapeType == hknpShapeType::SPHERE || shapeType == hknpShapeType::CAPSULE) {
    *radiusInOut *= scale(0);
    scale.setBroadcast<0>(scale);
    offsetOut->setZero();
  } else if (mode == hknpShape::SCALE_SURFACE && !hkMath::equal(*radiusInOut, 0.0f) &&
             !scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(),
                                hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    hkAabb bounds;
    bounds.setEmpty();
    for (int left = numVertices; left > 0; left -= 4, vertices += 4) {
      const hkVector4f &v0 = vertices[0];
      const hkVector4f &v1 = vertices[1];
      const hkVector4f &v2 = vertices[2];
      const hkVector4f &v3 = vertices[3];
      bounds.m_min.setMin(bounds.m_min, v0);
      bounds.m_min.setMin(bounds.m_min, v1);
      bounds.m_min.setMin(bounds.m_min, v2);
      bounds.m_min.setMin(bounds.m_min, v3);
      bounds.m_max.setMax(bounds.m_max, v0);
      bounds.m_max.setMax(bounds.m_max, v1);
      bounds.m_max.setMax(bounds.m_max, v2);
      bounds.m_max.setMax(bounds.m_max, v3);
    }
    hkVector4f center, halfExtents;
    bounds.getHalfExtents(halfExtents);
    bounds.getCenter(center);
    hkVector4f absScale, radius, scaled;
    absScale.setAbs(scale);
    radius.setAll(*radiusInOut);
    scaled.setAdd(radius, halfExtents);
    scaled.mul(absScale);
    hkVector4f newRadius;
    if (!radius.less(scaled).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
      newRadius.setAll(scaled.horizontalMin<3>());
    else
      newRadius = radius;
    hkVector4f &correction = absScale;
    correction.mul(radius);
    correction.setSub(correction, newRadius);
    correction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(correction, halfExtents);
    *radiusInOut = newRadius(0);
    hkVector4f cap;
    cap.setAll(100.0f);
    correction.setMin(correction, cap);
    scale.add(correction);
    scale.setMax(scale, minimumScale);
    center.setNeg<3>(center);
    offsetOut->setMul(center, correction);
  } else {
    offsetOut->setZero();
  }
  scaleInOut->setXYZ(scale);
}
}   // namespace f4m_1417bb470
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417bbb00
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417bbb00 {
#define g_vectorfConstants DAT_143828450

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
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
class hknpConvexShape : public hknpShape {};
class hknpTriangleShape : public hknpConvexShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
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

    
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};


class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    hknpInplaceTriangleShape m_inplaceTriangle;
};


struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask* m_mask;
    int m_levelOfDetail;
    GetShapeKeysConfig() : m_mask(0), m_levelOfDetail(0) {}
};

struct hknpShapeKeyIterator {
    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned m_keys[256];
    int m_numKeys, m_index;
    explicit hknpShapeKeyIterator(const hknpShape* shape, const hknpShape::GetShapeKeysConfig& config = hknpShape::GetShapeKeysConfig())
        : m_shape(shape), m_config(config) { fetch(~0u); }
    void fetch(unsigned previous) {
        m_keys[0] = ~0u;
        m_numKeys = m_shape->getShapeKeys(m_keys, 256, previous, m_config);
        m_index = 0;
    }
    void next() {
        ++m_index;
        if (m_numKeys == 256 && m_index >= m_numKeys)
            fetch(m_keys[255]);
    }
};

class hknpShapeUtil {
public:
    static void flattenIntoConvexShapes(const hknpShape*, const hkTransformf&,
                                        hkArray<const hknpConvexShape*>&, hkArray<hkTransformf>&);
};

void hknpShapeUtil::flattenIntoConvexShapes(const hknpShape* shape, const hkTransformf& transform,
                                            hkArray<const hknpConvexShape*>& shapes, hkArray<hkTransformf>& transforms) {
    if (shape->m_flags & 1) {
        shapes.pushBack(static_cast<const hknpConvexShape*>(shape));
        transforms.pushBack(transform);
        return;
    }
    hknpShapeCollectorWithInplaceTriangle collector;
    for (hknpShapeKeyIterator it(shape); it.m_index < it.m_numKeys; it.next()) {
        collector.reset(transform, 10);
        shape->getLeafShapes(&it.m_keys[it.m_index], 1, &collector);
        collector.prepareShape(0);
        const hknpShape* leaf = collector.m_shapeOut;
        shapes.pushBack((leaf->m_flags & 1) ? static_cast<const hknpConvexShape*>(leaf) : 0);
        transforms.pushBack(collector.m_transformOut);
    }
}
}   // namespace f4m_1417bbb00
#pragma pop_macro("g_vectorfConstants")
