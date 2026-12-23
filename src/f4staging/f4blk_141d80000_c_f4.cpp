// src/f4staging/f4blk_141d80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d8c620
namespace f4m_141d8c620 {
// A 3x3 rotation stored as three rows of four floats.  src: modding community (NiMatrix3)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            float w = other.entry[i][3];
            float z = other.entry[i][2];
            float y = other.entry[i][1];
            float x = other.entry[i][0];
            entry[i][0] = x;
            entry[i][1] = y;
            entry[i][2] = z;
            entry[i][3] = w;
        }
        return *this;
    }

    float entry[3][4];
};

// Rotation, translation and scale.  src: modding community (NiTransform)
class NiTransform {
public:
    NiTransform() : scale(1.0f) {}
    NiTransform& operator=(const NiTransform& other)
    {
        rotate = other.rotate;
        translate.x = other.translate.x;
        translate.y = other.translate.y;
        translate.z = other.translate.z;
        scale = other.scale;
        return *this;
    }

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

void FUN_141b8fdd0(NiTransform* transform);

// The scene object; its world transform sits at 0x70.  src: modding community (NiAVObject::world)
class Unknown141d8c620Node {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    NiTransform world;
};

class Unknown141d8c620 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Unknown141d8c620Node* node;
};

class Unknown141d8c620Data;
void FUN_141d6d8f0(Unknown141d8c620Data* data);
void FUN_141d6d8b0(Unknown141d8c620Data* data);

// Owns a data block until it is released; the state picks how it is released (2: nothing held).
class Unknown141d8c620Holder {
public:
    Unknown141d8c620Holder(Unknown141d8c620Holder* other) : data(nullptr), state(2)
    {
        if (other && other->data) {
            data = other->data;
            state = other->state;
            other->data = nullptr;
            other->state = 2;
        }
    }
    ~Unknown141d8c620Holder()
    {
        if (data) {
            if (state == 0) {
                FUN_141d6d8f0(data);
            } else {
                FUN_141d6d8b0(data);
            }
        }
    }

    Unknown141d8c620Data* data;
    int state;
};

void FUN_141d90840(Unknown141d8c620* object, NiTransform* transform, Unknown141d8c620Holder* holder);

// Hands the object, its node's world transform (identity without a node) and the held data on.
void FUN_141d8c620(Unknown141d8c620* object, Unknown141d8c620Holder* source)
{
    Unknown141d8c620Holder holder(source);
    NiTransform transform;
    if (object && object->node) {
        transform = object->node->world;
    } else {
        FUN_141b8fdd0(&transform);
    }
    FUN_141d90840(object, &transform, &holder);
}
}   // namespace f4m_141d8c620

// @f4 0x141d8c7c0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d8c7c0 {
#define g_vectorfConstants DAT_143828450

struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void* m_node;
    int m_index;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void* m_properties;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int calcSize() const;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    char m_padding[8];
    const hknpConvexShape* m_childShape;
};

struct hknpShapeInstance {
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId>& instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    const hknpShape* getInstanceShape(hknpShapeInstanceId id) const { return m_instances[id.value()].m_shape; }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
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

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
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

    __forceinline const hknpShape* getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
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
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};


namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

// src: PC_PDB_2019 0x141d8c7c0
bool bhkUtilFunctions::CanAddToCombinedShape(const hknpShape* apShape)
{
    bool bResult = true;
    if (apShape) {
        switch (apShape->getType()) {
        case 5: {
            hknpShapeKey shapeKey = 0xffffffff;
            for (int more = apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
                 more && shapeKey != 0xffffffff && bResult;
                 more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
                hknpShapeCollectorWithInplaceTriangle collector;
                collector.reset(hkTransformf::getIdentity(), 10);
                apShape->getLeafShapes(&shapeKey, 1, &collector);
                bResult = CanAddToCombinedShape(collector.getShape(0));
            }
            break;
        }
        case 7:
        case 8: {
            hkLocalArray<hknpShapeInstanceId> instanceIds(16);
            const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(apShape);
            compound->getAllInstanceIds(instanceIds);
            for (int i = 0; i < instanceIds.getSize() && bResult; ++i) {
                bResult = CanAddToCombinedShape(compound->getInstanceShape(instanceIds[i]));
            }
            break;
        }
        case 11:
            bResult = CanAddToCombinedShape(static_cast<const hknpScaledConvexShapeBase*>(apShape)->m_childShape);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
            bResult = apShape->calcSize() <= 0x800;
            break;
        case 1:
            bResult = static_cast<const hknpConvexShape*>(apShape)->hknpConvexShape::calcSize() <= 0x800;
            break;
        }
    }
    return bResult;
}
}   // namespace f4m_141d8c7c0
#pragma pop_macro("g_vectorfConstants")
