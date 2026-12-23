// src/f4staging/f4blk_141d90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d93ed0
namespace f4m_141d93ed0 {
struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void *m_node;
    int m_index;
};

template <class T> class hkRelArray {
  public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
  public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();
    virtual void unresolved_vfunc_0b();
    virtual void unresolved_vfunc_0c();
    virtual void unresolved_vfunc_0d();
    virtual void unresolved_vfunc_0e();
    virtual void unresolved_vfunc_0f();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;
};

class hknpConvexShape : public hknpShape {
  public:
    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
};

class hknpScaledConvexShapeBase : public hknpShape {
  public:
    char m_padding[8];
    const hknpConvexShape *m_childShape;
    hkVector4f m_scale;
};

struct hknpShapeInstance {
    hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
          m_shape(0), m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(64);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    bool isEmpty() const { return m_freeSlot.m_isFree != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape *m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    union {
        hkUint8 m_padding[30];
        struct {
            hkUint32 m_next;
            hkUint8 m_isFree;
        } m_freeSlot;
    };
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
  public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId> &instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
  public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &d) {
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

class hknpInplaceTriangleShape {
  public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(
                hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1],
                                   m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f *vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape *getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
          m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T *m_localMemory;
    int m_initialCapacity;
};

struct MaterialData {
    hkUint32 m_material;
    hkUint32 m_filterInfo;
};

struct CombinedData {
    struct Triangle {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
        int m_a, m_b, m_c, m_material;
    };
    hkArray<MaterialData> m_materials;
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkArray<hknpShapeInstance> m_instances;
};

// The last argument points to the material that the recursive call copies by value.
extern void FUN_141d90aa0(class hknpShape const *apParentShape, class hknpShape const *apChildShape,
                          unsigned short aShapeTag, unsigned int aRootFilterInfo,
                          MaterialData &arMaterialOut);
extern void FUN_141659c40(hknpShapeInstance const *self, class hkTransformf &transformOut);
// The index lookup receives the combined data and the address of that same material.
extern unsigned short FUN_141d94c70(CombinedData *self, const MaterialData &arMaterial);
// The scale mode travels as a 32-bit integer in the third argument.
extern void FUN_141659bc0(hknpShapeInstance *self, class hkVector4f const &scale, int mode);
extern void FUN_141659af0(hknpShapeInstance *self, class hkTransformf const &transform);
extern void FUN_141659a30(hknpShapeInstance *self, class hknpShape const *shape);

void FUN_141d93ed0(CombinedData *data, const hknpShape *apShape, const hkTransformf &arTransform,
                   unsigned aRootFilterInfo, MaterialData material) {
    if (!apShape)
        return;

    enum ShapeType {
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        SCALED_CONVEX = 11
    };
    switch (apShape->getType()) {
    case COMPRESSED_MESH: {
        hknpShapeKey shapeKey = 0xffffffff;
        for (int more =
                 apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
             more && shapeKey != 0xffffffff;
             more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.reset(arTransform, 10);
            apShape->getLeafShapes(&shapeKey, 1, &collector);
            const hknpShape *child = collector.getShape(0);
            FUN_141d90aa0(apShape, child, collector.m_shapeTagOut, aRootFilterInfo, material);
            FUN_141d93ed0(data, collector.m_shapeOut, collector.m_transformOut, aRootFilterInfo,
                          material);
        }
        break;
    }
    case STATIC_COMPOUND:
    case DYNAMIC_COMPOUND: {
        hkLocalArray<hknpShapeInstanceId> instanceIds(16);
        const hknpCompoundShape *compound = static_cast<const hknpCompoundShape *>(apShape);
        compound->getAllInstanceIds(instanceIds);
        for (hknpShapeInstanceId id : instanceIds) {
            const hknpShapeInstance &instance = compound->m_instances[id.value()];
            hkTransformf local, world;
            FUN_141659c40(&instance, local);
            world.setMul(arTransform, local);
            FUN_141d90aa0(apShape, instance.m_shape, instance.m_shapeTag, aRootFilterInfo, material);
            FUN_141d93ed0(data, instance.m_shape, world, aRootFilterInfo, material);
        }
        break;
    }
    case TRIANGLE: {
        const hknpConvexShape *triangle = static_cast<const hknpConvexShape *>(apShape);
        int base = data->m_vertices.getSize();
        for (int i = 0; i < 4; ++i) {
            data->m_vertices.expandOne().setTransformedPos(arTransform,
                                                           triangle->m_vertices.begin()[i]);
        }
        int materialIndex = FUN_141d94c70(data, material);
        CombinedData::Triangle &face = data->m_triangles.expandOne();
        face.m_a = base;
        face.m_b = base + 1;
        face.m_c = base + 2;
        face.m_material = materialIndex;
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case SCALED_CONVEX: {
        hknpShapeInstance &instance = data->m_instances.expandOne();
        hkVector4f scale = hkVector4f::getConstant<HK_QUADREAL_1>();
        if (!arTransform.getRotation().isOrthonormal()) {
            hkTransformf rigid;
            rigid.setTranslation(arTransform.getTranslation());
            hkVector4f x = arTransform.getColumn(0), y = arTransform.getColumn(1),
                       z = arTransform.getColumn(2);
            scale(0) = x.normalizeWithLength<3>().getReal();
            {
                hkSimdFloat32 squared;
                squared.setDot<3>(y, y);
                const hkSimdFloat32 inverse = squared.sqrtInverse();
                y.mul(inverse);
                scale(1) = _mm_cvtss_f32(_mm_mul_ps(squared.m_real, inverse.m_real));
            }
            scale(2) = z.normalizeWithLength<3>().getReal();
            rigid.getRotation().setCols(x, y, z);
            scale.setBroadcast<0>(scale);
            FUN_141659bc0(&instance, scale, 0);
            FUN_141659af0(&instance, rigid);
        } else {
            FUN_141659af0(&instance, arTransform);
        }
        instance.m_shapeTag = FUN_141d94c70(data, material);
        if (apShape->getType() == SCALED_CONVEX) {
            const hknpScaledConvexShapeBase *scaled =
                static_cast<const hknpScaledConvexShapeBase *>(apShape);
            hkVector4f combinedScale;
            combinedScale.setMul(scaled->m_scale, scale);
            FUN_141659bc0(&instance, combinedScale, 1);
            FUN_141659a30(&instance, scaled->m_childShape);
        } else {
            FUN_141659a30(&instance, apShape);
        }
        break;
    }
    }
}
}   // namespace f4m_141d93ed0
