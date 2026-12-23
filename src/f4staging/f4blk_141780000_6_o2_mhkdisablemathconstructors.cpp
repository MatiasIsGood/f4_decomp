// src/f4staging/f4blk_141780000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141786760
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141786760 {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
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
    enum Flag { QUAD = 0x1000 };
    hkFlags<Flag, hkUint16> m_flags;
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

    static __forceinline hkVector4f getPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c) {
        hkVector4f ab = b;
        hkVector4f ac = c;
        ac.sub(a);
        ab.sub(a);
        hkVector4f normal;
        normal.setCross(ab, ac);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        normal.setPlaneConstant(a);
        normal.mul(invLength);
        return normal;
    }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        const hkVector4f plane = getPlane(a, b, c);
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

struct hknpShapeCollector {
    enum Flag { IS_IDENTITY = 1, TRANSFORM_CHANGED = 2, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut.setColumn<0>(transform.getColumn<0>());
        m_transformOut.setColumn<1>(transform.getColumn<1>());
        m_transformOut.setColumn<2>(transform.getColumn<2>());
        m_transformOut.setColumn<3>(transform.getColumn<3>());
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags.setAll(SCALE_IDENTITY);
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags.orWith(ROTATION_IDENTITY);
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags.orWith(IS_IDENTITY);
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareTriangle(int index, int first) {
        hknpTriangleShape* triangle = m_triangleShapePrototype;
        const hkUint16 triangleFlags = m_trianglesFlags[index];
        triangle->_setVertices(m_vertices[first], m_vertices[first + 1], m_vertices[first + 2], m_vertices[first + 3]);
        triangle->m_flags.setAll(triangleFlags);
        triangle->m_convexRadius = m_convexRadius;
        triangle->m_userData = m_parentShape->m_userData;
        if (triangle->m_flags.noneIsSet(hknpShape::QUAD)) {
            hkVector4f* vertices = triangle->getVertices();
            vertices[3] = vertices[0];
        }
        m_shapeOut = triangle;
    }

    __forceinline void prepareShape(int index) {
        if (m_flags.anyIsSet(TRIANGLES)) {
            prepareTriangle(index, index * 4);
            m_shapeTagOut = m_shapeTags[index];
        } else {
            m_shapeTagOut = m_shapeTags[0];
        }
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkFlags<Flag, hkUint32> m_flags;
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

namespace {
struct ShapeKeyBuffer {
    hknpShapeKey* m_keys;
    int m_first, m_last;
    int m_capacity, m_size;
    bool hasSpace() const { return m_size < m_capacity; }
};

class LeafShapeIterator {
public:
    __forceinline void relativeTransform(const hkTransformf& aToWorld, hkTransformf* __restrict aTb) {
        aTb->_setMulInverseMul(aToWorld, m_collector.m_transformOut);
    }

    void getNextLeafShape(const hknpShapeKey* key, const hkTransformf& aToWorld,
                          const hkTransformf& bToWorld, hkTransformf* __restrict aTb, unsigned* __restrict recalcATB);

    const hknpShape* m_shape;
    ShapeKeyBuffer* m_buffer;
    hknpShapeKey* m_keys;
    int m_numKeys;
    hknpShapeCollector m_collector;
    int m_numShapes;
    int m_index;
};

// src: PC_PDB_2019 0x141786760
void LeafShapeIterator::getNextLeafShape(const hknpShapeKey* key, const hkTransformf& aToWorld,
                                         const hkTransformf& bToWorld, hkTransformf* __restrict aTb, unsigned* __restrict recalcATB)
{
    if (m_numKeys > 0 && *key == *m_keys) {
        if (m_numShapes <= 0) {
            m_collector.reset(bToWorld, 10);
            m_numShapes = m_shape->getLeafShapes(m_keys, m_numKeys, &m_collector);
            *recalcATB |= m_collector.m_flags.get(hknpShapeCollector::TRANSFORM_CHANGED);
            if (*recalcATB) {
                relativeTransform(aToWorld, aTb);
                *recalcATB &= ~1u;
            }
            m_index = 0;
        }
        ++m_keys;
        --m_numKeys;
        --m_numShapes;
        m_collector.prepareShape(m_index++);
    } else {
        const unsigned savedFlags = m_collector.m_flags.get();
        m_collector.reset(bToWorld, 1);
        m_shape->getLeafShapes(key, 1, &m_collector);
        m_collector.prepareShape(0);
        *recalcATB |= m_collector.m_flags.get(hknpShapeCollector::TRANSFORM_CHANGED);
        if (*recalcATB) {
            relativeTransform(aToWorld, aTb);
            *recalcATB &= ~1u;
        }
        if (m_buffer && m_buffer->hasSpace()) {
            if (m_numKeys > 0) {
                hknpShapeKey* end = m_keys + m_numKeys;
                hknpShapeKey* src = end - 1;
                for (int i = 0; i < m_numKeys; ++i) {
                    *end = *src;
                    --src;
                    --end;
                }
            }
            *m_keys++ = *key;
            ++m_buffer->m_size;
        }
        m_collector.m_flags.setAll(savedFlags);
    }
}
}
}   // namespace f4m_141786760
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
