// src/f4staging/f4blk_141d90000_f_f4_mbsfixedstring-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include "NiTransform.h"

// @f4 0x141d9faf0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_141d9faf0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiTransform m_kLocal;
};
class bhkNPCollisionObject {
public:
    unsigned char collisionState[0x10];
    NiAVObject *m_pkSceneObject;
    const class hknpShape *GetShape() const;
};
class hkRefCountedProperties {
    hkArrayBase<void *> m_entries;
public:
    enum ReferenceCountHandling { ADD_REFERENCE };
    hkRefCountedProperties();
    void *operator new(size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
};
extern void FUN_1414d7750(hkRefCountedProperties *self, unsigned short propertyKey,
                          hkReferencedObject *propertyObject, hkRefCountedProperties::ReferenceCountHandling referenceHandling);
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    struct MassConfig;
    enum Type { CAPSULE = 3, COMPOUND = 8, SCALED_CONVEX = 11 };
    enum ScaleMode { SCALE_SURFACE };
    virtual Type getType() const;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties *m_properties;
    unsigned char padding[8];

    __forceinline void setMaterialProperties(hkReferencedObject *properties) {
        if (!m_properties)
            m_properties = new hkRefCountedProperties;
        FUN_1414d7750(m_properties, 0xf601, properties, hkRefCountedProperties::ADD_REFERENCE);
    }
};
class hknpCapsuleShape : public hknpShape {
public:
    unsigned char polytopeData[32];
    hkVector4f m_a, m_b;
};
class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape *m_coreShape;
    int m_coreShapeSize;
    hkVector4f m_scale, m_translation;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];

    __forceinline hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
          m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(0x40);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    hknpShapeInstance &operator=(const hknpShapeInstance &);
    void setShape(const hknpShape *);
    void setScale(const hkVector4f &, hknpShape::ScaleMode mode = hknpShape::SCALE_SURFACE);
    void setFlag(int mask, bool enabled) {
        int flags = m_transform.getColumn<0>().getInt24W();
        if (enabled)
            flags |= mask;
        else
            flags &= ~mask;
        m_transform.getColumn(0).setInt24W(flags);
    }
    bool isEmpty() const { return m_padding[4] != 0; }
};
typedef hkHandle<short, 0x7fff, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct ShapeInstances {
    hkArray<hknpShapeInstance> m_elements;
    int m_firstFree;
    struct Iterator {
        const ShapeInstances &instances;
        int index;
        Iterator(const ShapeInstances &source) : instances(source), index(-1) { next(); }
        __forceinline void next() {
            for (;;) {
                int slot = ++index;
                if (slot >= instances.m_elements.getSize()) {
                    index = -1;
                    return;
                }
                if (!instances.m_elements[hknpShapeInstanceId(index).value()].isEmpty())
                    return;
            }
        }
        const hknpShapeInstance &getValue() const {
            return instances.m_elements[hknpShapeInstanceId(index).value()];
        }
    };
};
class hknpCompoundShape : public hknpShape {
public:
    unsigned char compositeState[0x30];
    ShapeInstances m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkUint64 m_mutationSignals[3];
};
struct hknpCompoundShapeCinfo {
    const hknpShapeInstance *m_instances;
    int m_numInstances, m_capacity;
    bool m_isMutable;
    const hknpShape::MassConfig *m_massConfig;
    hknpShapeInstanceId *m_instanceIdsOut;
    hknpCompoundShapeCinfo(const hknpShapeInstance *, int, const hknpShape::MassConfig * = 0);
};
class hknpDynamicCompoundShape : public hknpCompoundShape {
    void *m_boundingVolumeData;
public:
    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo &);
};
class hknpBSMaterial : public hkReferencedObject {
public:
    unsigned m_uiFilterInfo, m_uiMaterialCRC;
    hknpBSMaterial(unsigned filter, unsigned crc) : m_uiFilterInfo(filter), m_uiMaterialCRC(crc) {}
    hknpBSMaterial(const hknpBSMaterial &other)
        : m_uiFilterInfo(other.m_uiFilterInfo), m_uiMaterialCRC(other.m_uiMaterialCRC) {}
};
class hknpBSMaterialProperties : public hkReferencedObject {
public:
    hkArray<hknpBSMaterial> m_MaterialA;
    virtual ~hknpBSMaterialProperties();
};

template<class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
public:
    __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
        this->m_data = hkAllocateStack<T>(count);
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hknpShapeInstance) == 128, "Shape instance layout");
static_assert(sizeof(hknpDynamicCompoundShape) == 208, "Compound shape layout");

class bhkCharacterControllerShapeManager {
public:
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &arVertA, const NiPoint3 &arVertB, float afRadius);
};
enum COL_LAYER { L_NONE = 0, L_CHARCONTROLLER = 30 };
class bhkCollisionFilter {
public:
    bool FindLayerByName(const BSFixedString &arName, COL_LAYER &areLayerValue) const;
};
extern bhkCharacterControllerShapeManager *DAT_146543e80;
extern bhkCollisionFilter *DAT_1458e0ad8;
extern COL_LAYER DAT_146543e6c;
extern unsigned DAT_146543de8;
extern bool DAT_143853308;
extern float DAT_1438532c8;
extern __declspec(align(16)) const float DAT_142e425e0[4], DAT_142e425f0[4], DAT_142e42610[4];
extern __m128 DAT_146543e40;

extern const char DAT_142e42d00[];  // L_CHARBUMPER
extern const float DAT_142c48d60;

static __forceinline float component(__m128 v, __m128 mask) {
    __m128 lane = _mm_and_ps(mask, v);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(lane, lane, 0x4e), lane);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

static __forceinline NiPoint3A transformVertex(const NiTransform &transf, const NiPoint3 &vertex) {
    const __m128 point = _mm_load_ps(&vertex.x);
    const NiPoint4 *rows = transf.m_Rotate.m_pEntry;
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), _mm_load_ps(rows[0].m_pt));
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), _mm_load_ps(rows[1].m_pt));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), _mm_load_ps(rows[2].m_pt));
    __m128 translated = _mm_load_ps(&transf.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translated, translated, 0xff);
    __m128 rotated = _mm_add_ps(_mm_add_ps(x, y), z);
    NiPoint4 result;
    _mm_store_ps(result.m_pt, _mm_add_ps(_mm_mul_ps(rotated, scale), translated));
    return NiPoint3A(_mm_load_ps(result.m_pt));
}

static __forceinline bool getBumperLayer(COL_LAYER &layer) {
    if (DAT_146543e6c == L_NONE) {
        bhkCollisionFilter *filter = DAT_1458e0ad8;
        bool found = filter->FindLayerByName(BSFixedString(DAT_142e42d00), DAT_146543e6c);
        if (!found)
            return false;
    }
    layer = DAT_146543e6c;
    return true;
}

// src: PC_PDB_2019 0x141d9faf0
hknpShape *AddBumperShape(bhkNPCollisionObject *apBumperObj, hknpShape *apCharConShape,
                          const hkVector4f &arRotCenter, float aScale) {
    if (!apBumperObj || !apBumperObj->GetShape() || !apCharConShape || !DAT_143853308)
        return apCharConShape;

    NiAVObject *scene = apBumperObj->m_pkSceneObject;
    hkRefPtr<const hknpShape> bumper = apBumperObj->GetShape();
    hkVector4f bumperScale;
    bumperScale.setAll(aScale);
    if (scene) {
        float x = component(arRotCenter.m_quad, _mm_load_ps(DAT_142e425e0)) * DAT_1438532c8;
        float y = component(arRotCenter.m_quad, _mm_load_ps(DAT_142e425f0)) * DAT_1438532c8;
        float z = component(arRotCenter.m_quad, _mm_load_ps(DAT_142e42610)) * DAT_1438532c8;
        if (bumper->getType() == hknpShape::SCALED_CONVEX)
            bumper = static_cast<const hknpScaledConvexShapeBase *>(bumper.val())->m_coreShape;
        if (bumper->getType() == hknpShape::CAPSULE) {
            const hknpCapsuleShape *capsule = static_cast<const hknpCapsuleShape *>(bumper.val());
            __declspec(align(16)) NiPoint3A vertA, vertB;
            vertA = _mm_mul_ps(capsule->m_a.m_quad, DAT_146543e40);
            vertB = _mm_mul_ps(capsule->m_b.m_quad, DAT_146543e40);
            NiTransform transf;
            transf.m_Rotate = scene->m_kLocal.m_Rotate;
            // The packed translation copy overwrites the initial scale with the scene scale.
            transf.m_fScale = DAT_142c48d60;
            _mm_store_ps(&transf.m_Translate.x, _mm_load_ps(&scene->m_kLocal.m_Translate.x));
            transf.m_Translate.x -= x;
            transf.m_Translate.y -= y;
            transf.m_Translate.z -= z;
            vertA = transformVertex(transf, vertA);
            vertB = transformVertex(transf, vertB);
            hknpCapsuleShape *replacement = DAT_146543e80->GetCapsuleShape(vertA, vertB, capsule->m_convexRadius);
            bumper.setAndDontIncrementRefCount(replacement);
            replacement->m_userData = capsule->m_userData;
        }
    }

    hkLocalArray<hknpShapeInstance> instanceA(5);
    if (apCharConShape->getType() == hknpShape::COMPOUND) {
        const ShapeInstances &instances = static_cast<hknpCompoundShape *>(apCharConShape)->m_instances;
        for (ShapeInstances::Iterator iter(instances); iter.index != -1; iter.next()) {
            hknpShapeInstance &instance = instanceA.expandOne();
            instance = iter.getValue();
            instance.m_shapeTag = 1;
        }
    } else {
        const hknpShape *controller = apCharConShape;
        hkVector4f charControllerScale = hkVector4f::getConstant<HK_QUADREAL_1>();
        if (apCharConShape->getType() == hknpShape::SCALED_CONVEX) {
            hknpScaledConvexShapeBase *scaled = static_cast<hknpScaledConvexShapeBase *>(apCharConShape);
            charControllerScale = scaled->m_scale;
            controller = scaled->m_coreShape;
        }
        hknpShapeInstance &instance = instanceA.expandOne();
        instance.setShape(controller);
        instance.setScale(charControllerScale);
        instance.m_shapeTag = 1;
    }
    hknpShapeInstance &extra = instanceA.expandOne();
    extra.setShape(bumper);
    extra.setFlag(0x40, false);
    extra.setScale(bumperScale);
    extra.m_shapeTag = 0;

    hknpCompoundShapeCinfo csInfo(instanceA.begin(), instanceA.getSize());
    hknpDynamicCompoundShape *result = new hknpDynamicCompoundShape(csInfo);
    hknpBSMaterialProperties *properties = new hknpBSMaterialProperties;
    // The caller assumes the bumper layer is registered and ignores lookup failure.
    COL_LAYER ebumperLayer;
    getBumperLayer(ebumperLayer);
    properties->m_MaterialA.pushBack(hknpBSMaterial(ebumperLayer, DAT_146543de8));
    properties->m_MaterialA.pushBack(hknpBSMaterial(L_CHARCONTROLLER, 0));
    result->setMaterialProperties(properties);
    properties->removeReference();
    return result;
}
}   // namespace f4m_141d9faf0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
