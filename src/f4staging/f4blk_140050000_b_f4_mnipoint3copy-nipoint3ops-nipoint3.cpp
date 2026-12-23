// src/f4staging/f4blk_140050000_b_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14005b7e0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14005b7e0 {
#define g_vectorfConstants DAT_143828450
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;   // thread memory context

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class hkRefCountedProperties {
public:
    void* operator new(hk_size_t) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkRefCountedProperties)); }
    enum ReferenceCountHandling { REFERENCE_COUNT_INCREMENT, REFERENCE_COUNT_IGNORE };
    hkRefCountedProperties();
    void addProperty(hkUint16 propertyKey, hkReferencedObject* propertyObject) { addPropertyInternal(propertyKey, propertyObject, REFERENCE_COUNT_INCREMENT); }

protected:
    void addPropertyInternal(hkUint16 propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

    hkArray<char> m_entries;
};

template <class T>
class hknpSparseCompactMap {
public:
    ~hknpSparseCompactMap();
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpMinMaxQuadTree {
public:
    ~hknpMinMaxQuadTree();
    hkArray<char> m_coarseTreeData;
    hkVector4f m_offset;
    hkReal m_multiplier;
    hkReal m_invMultiplier;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    virtual ~hknpShape();
    virtual void ShapeVirtual4();
    virtual void ShapeVirtual5();
    virtual void ShapeVirtual6();
    virtual void ShapeVirtual7();
    virtual void ShapeVirtual8();
    virtual void ShapeVirtual9();
    virtual void ShapeVirtual10();
    virtual void ShapeVirtual11();
    virtual void ShapeVirtual12();
    virtual void ShapeVirtual13();
    virtual void ShapeVirtual14();
    virtual void ShapeVirtual15();
    virtual void ShapeVirtual16();
    virtual void ShapeVirtual17();
    virtual void ShapeVirtual18();
    virtual void ShapeVirtual19();
    virtual void ShapeVirtual20();
    virtual void ShapeVirtual21();
    virtual void ShapeVirtual22();
    virtual void ShapeVirtual23();
    virtual void ShapeVirtual24();
    virtual void ShapeVirtual25();
    virtual void ShapeVirtual26();
    virtual void ShapeVirtual27();
    virtual void ShapeVirtual28();
    virtual void ShapeVirtual29();
    virtual void ShapeVirtual30();

    void setProperty(hkUint16 propertyKey, hkReferencedObject* propertyObject)
    {
        if (!m_properties)
            m_properties = new hkRefCountedProperties();
        m_properties->addProperty(propertyKey, propertyObject);
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUlong m_alignmentPadding;
};

class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShapeCinfo {
public:
    hknpHeightFieldShapeCinfo();

    int m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    hkReal m_minHeight;
    hkReal m_maxHeight;
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;
    void buildMinMaxTree();

    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo, const hknpHeightFieldShape* source);
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;

    hkArray<hkUint16> m_storage;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    hkReal m_offset;
    hkReal m_scale;
};

namespace {
class hknpBSHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpBSHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo, const float* apfHeightData,
                           const unsigned short* apShapeTags, float afOffset)
        : hknpHeightFieldShape(cinfo), pfHeightData(apfHeightData), pShapeTags(apShapeTags), fOffset(afOffset)
    {
        m_xRes = cinfo.m_xRes;
        invZRes = cinfo.m_zRes - 1;
        buildMinMaxTree();
    }
    virtual ~hknpBSHeightFieldShape() {}
    virtual int calcSize() const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;

    const float* pfHeightData;
    const unsigned short* pShapeTags;
    int invZRes;
    float fOffset;
    int m_xRes;
};
}

struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpBodyCinfo {
public:
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkFlags<hknpBodySpuFlags, hkUint8> m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

class hknpMaterial {
public:
    hknpMaterial();
    hknpMaterial(const hknpMaterial& other);

    void setStaticFriction(hkReal friction) { m_staticFriction.setReal<false>(friction); }

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUint8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    char materialState[0x3a];
};

class hknpBSMaterialProperties : public hkReferencedObject {
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : ptr(object)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    NiPointer& operator=(T* object)
    {
        if (ptr != object) {
            T* previous = ptr;
            if (object)
                object->IncRefCount();
            ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

class NiAVObject;
class NiCollisionObject : public NiRefObject {
public:
    virtual void ObjectVirtual2();
    virtual void ObjectVirtual3();
    virtual void ObjectVirtual4();
    virtual void ObjectVirtual5();
    virtual void ObjectVirtual6();
    virtual void ObjectVirtual7();
    virtual void ObjectVirtual8();
    virtual void ObjectVirtual9();
    virtual void ObjectVirtual10();
    virtual void ObjectVirtual11();
    virtual void ObjectVirtual12();
    virtual void ObjectVirtual13();
    virtual void ObjectVirtual14();
    virtual void ObjectVirtual15();
    virtual void ObjectVirtual16();
    virtual void ObjectVirtual17();
    virtual void ObjectVirtual18();
    virtual void ObjectVirtual19();
    virtual void ObjectVirtual20();
    virtual void ObjectVirtual21();
    virtual void ObjectVirtual22();
    virtual void ObjectVirtual23();
    virtual void ObjectVirtual24();
    virtual void ObjectVirtual25();
    virtual void ObjectVirtual26();
    virtual void ObjectVirtual27();
    virtual void ObjectVirtual28();
    virtual void ObjectVirtual29();
    virtual void ObjectVirtual30();
    virtual void ObjectVirtual31();
    virtual void ObjectVirtual32();
    virtual void ObjectVirtual33();
    virtual void ObjectVirtual34();
    virtual void ObjectVirtual35();
    virtual void ObjectVirtual36();
    virtual void ObjectVirtual37();
    virtual void ObjectVirtual38();
    virtual void ObjectVirtual39();
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);

    NiAVObject* m_pkSceneObject;
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);

    char objectState[0x18];
};

class NiAVObject {
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->m_pkSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char objectState[0x100];
    NiPointer<NiCollisionObject> spCollisionObject;
};
class BSGeometry : public NiAVObject {
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
class BSTArray {
public:
    T* Data() const { return static_cast<T*>(allocator.data); }
    unsigned Size() const { return base.size; }

    template <class Arg>
    void Add(const Arg& arg)
    {
        HeapArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (&Data()[index]) T(arg);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern __declspec(align(16)) const __m128 DAT_1458cf180;    // world to physics scale, all lanes
extern __declspec(align(16)) const __m128 DAT_142c49380;    // xyz mask
extern float DAT_1458cf160;                                 // world to physics scale
extern float DAT_1458cf164;

struct __declspec(align(16)) PhysicsPoint {
    PhysicsPoint(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    PhysicsPoint(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    hkVector4f ToHavok() const
    {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), DAT_1458cf180), DAT_142c49380);
        return result;
    }
    float x, y, z;
};

struct NiPoint2 {
    float x, y;
};

struct CFilter {
    unsigned uiFilter;
};

class CellHfCollision : public NiRefObject {
public:
    struct CreateData {
        NiPoint3 Scale;
        NiPoint3 Translation;
        NiPoint2 Width;
        const float* pfHeightData;
        const unsigned short* pShapeTagData;
        BSGeometry** ppGeometry;
        unsigned int iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };

    bool Create(const CreateData& arData, hknpBSMaterialProperties* apMaterialProperties);

    BSTArray<NiPointer<bhkNPCollisionObject> > CollisionA;
};

typedef unsigned Index;
// src: PC_PDB_2019 0x14005b7e0
bool CellHfCollision::Create(const CreateData& arData, hknpBSMaterialProperties* apMaterialProperties)
{
    MemoryContextScope memoryContext(0x37);

    if (CollisionA.Size() == 0) { if (arData.ppGeometry) {

    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);

    hknpBodyCinfo bodyCInfo;
    bodyCInfo.m_collisionFilterInfo = arData.CollisionFilter.uiFilter;
    bodyCInfo.m_motionId = hknpMotionId::invalid();

    hknpMaterial mat;
    mat.setStaticFriction(arData.fFriction);
    data->m_materials.pushBack(mat);

    int blockCount = arData.iBlockSize * arData.iBlockSize;
    for (unsigned int i = 0; i < arData.iGeometryCount; ++i) {
        BSGeometry* geometry = arData.ppGeometry[i];
        hknpBodyCinfo geomCInfo(bodyCInfo);
        if (geometry) {
            hknpHeightFieldShapeCinfo hfCinfo;
            hfCinfo.m_zRes = arData.iBlockSize;
            hfCinfo.m_xRes = arData.iBlockSize;
            hfCinfo.m_dispatchType = 2;
            hfCinfo.m_scale.set(arData.Scale.x * DAT_1458cf160, arData.Scale.y * DAT_1458cf160,
                                arData.Scale.z * DAT_1458cf160, 0.0f);
            hfCinfo.m_minMaxTreeCoarseness = 1;

            unsigned int offset = i * blockCount;
            const float* heights = arData.pfHeightData + offset;
            const unsigned short* shapeTags = arData.pShapeTagData ? arData.pShapeTagData + offset : 0;
            hknpBSHeightFieldShape npCustomHF(hfCinfo, heights, shapeTags, arData.fOffset); 

            hknpCompressedHeightFieldShape* shape = new hknpCompressedHeightFieldShape(hfCinfo, &npCustomHF);
            shape->buildMinMaxTree();
            shape->setProperty(0xf601, apMaterialProperties);

            geomCInfo.m_shape = shape;
            data->m_bodyCinfos.pushBack(geomCInfo);
            data->m_referencedObjects.pushBack(shape);
            shape->removeReference();

            bhkNPCollisionObject* collisionObject = new bhkNPCollisionObject(i, *system);
            CollisionA.Add(collisionObject);
            geometry->SetCollisionObject(collisionObject);
        } else {
            geomCInfo.m_shape = 0;
            data->m_bodyCinfos.pushBack(geomCInfo);
        }
    }

    float halfAngle = DAT_1458cf164 * 0.5f;
    float s = sinf(halfAngle);
    float c = cosf(halfAngle);
    float y = 0.0f;
    Index index = 0;
    for (Index row = 0; row < 2; ++row) {
        float x = -arData.Width.x;
        for (Index column = 0; column < 2; ++column) {
            hknpBodyCinfo& body = data->m_bodyCinfos[index++];
            if (body.m_shape) {
                PhysicsPoint pos(arData.Translation);
                pos.x += x;
                pos.y += y;
                body.m_position = pos.ToHavok();
                body.m_orientation.m_quad.m128_f32[0] = s;
                body.m_orientation.m_quad.m128_f32[1] = 0.0f;
                body.m_orientation.m_quad.m128_f32[2] = 0.0f;
                body.m_orientation.m_quad.m128_f32[3] = c;
            }
            x += arData.Width.x;
        }
        y += arData.Width.y;
    }
    data->removeReference();
    } return true; } return false;
}
}   // namespace f4m_14005b7e0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")
