// src/f4staging/f4blk_140400000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140406b50
namespace f4m_140406b50 {
class TESObjectCELL;
class bhkWorld;
class NiAVObject;
class BSFixedString;

class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        kBox = 1,
        kSphere = 2,
        kPlane = 3
    };

    void* vtable;
    PRIMITIVE_TYPE type;
    NiPoint3 bounds;
};

class CollisionData
{
public:
    unsigned int layer;
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    CollisionData* GetCollisionData() const;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct NiUpdateData
{
    float time;
    void* controllerContext;
    void* updateContext;
    unsigned int traversalState;
};

class NiAVObject
{
public:
    char sceneObjectData[0x6c];
    float localScale;

    inline void SetLocalScale(float scale)
    {
        localScale = static_cast<float>(fabs(static_cast<double>(scale)));
    }
};

void ProcessForwardableRequest(void* object, void* data);

class Handler_140421f00
{
public:
    void Dispatch(void* name, void* result);
};

class hknpShape : public hkReferencedObject {};

class hknpConvexShape : public hknpShape
{
public:
    struct BuildConfig
    {
        BuildConfig();
        hkUint64 settings[7];
    };

    static hknpConvexShape* createFromHalfExtents(const hkVector4f& halfExtents, float convexRadius,
        const BuildConfig& config);
};

class hknpSphereShape : public hknpConvexShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius);
};

class hknpMaterial
{
public:
    hknpMaterial();
    hkUint64 properties[10];
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    int m_reservedBodyId;
    int m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionProperties;
struct hknpMotionCinfo;
struct hknpConstraintCinfo;

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<hkReferencedObject>> m_referencedObjects;
    hkStringPtr m_name;
};

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* instance, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// Only the virtual members used here are named in these layout views.
template <unsigned int Slot>
class SceneVirtualSlots : public SceneVirtualSlots<Slot - 1>
{
    virtual void ReservedSlot(SceneVirtualSlots<Slot>*);
};

template <>
class SceneVirtualSlots<0>
{
    virtual void ReservedFirstSlot();
};

class bhkPhysicsSystem
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char physicsSystemData[0x28];
};

class NiCollisionObject : public SceneVirtualSlots<39>
{
public:
    virtual void SetSceneGraphObject(NiAVObject* object);
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    bhkNPCollisionObject(unsigned int bodyIndex, bhkPhysicsSystem& system);
    void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    virtual void UpdateWorldData(NiUpdateData& data);
    virtual void ReservedCollisionSlot42();
    virtual void ReservedCollisionSlot43();
    virtual void ReservedCollisionSlot44();
    virtual void CreateInstance(bhkWorld& world);
    virtual void AddToWorld(bhkWorld& world);

private:
    char collisionObjectData[0x28];
};

class TESObjectREFR : public SceneVirtualSlots<139>
{
public:
    virtual NiAVObject* Get3D() const;
    void SetScale(float scale);
    void InitHavokForCollisionObject();

private:
    char referenceFormData[0xb0];
    TESObjectCELL* parentCell;
    char referenceRuntimeData[0x40];
    ExtraDataList* extraList;
};

enum MemoryContext
{
    kInitializeCollision = 0x36,
    kBuildCollisionShape = 0x37,
    kAttachCollision = 0x41
};

extern __declspec(thread) MemoryContext DAT_146a8c9c0;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(MemoryContext context) : savedContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = savedContext;
    }

private:
    MemoryContext savedContext;
};

extern float DAT_1459d6ff8; // Game units to Havok units.
extern const hkVector4f DAT_143828470;
extern BSFixedString DAT_145fff0f8; // BSXFlags extra-data key.

// src: PC_PDB_2019 0x140406b50
void TESObjectREFR::InitHavokForCollisionObject()
{
    ScopedMemoryContext memoryContext(kInitializeCollision);
    BGSPrimitive* primitive = extraList->GetPrimitive();
    bhkWorld* world = parentCell ? parentCell->GetHavokWorld() : 0;
    if (world && primitive) {
        hknpShape* shape = 0;
        SetScale(1.0f);
        Get3D()->SetLocalScale(1.0f);
        NiUpdateData update = { 0.0f, 0, 0, 0 };
        ProcessForwardableRequest(Get3D(), &update);

        {
            ScopedMemoryContext shapeMemoryContext(kBuildCollisionShape);
            hkVector4f extents;
            const float convexRadius = 0.01f;
            switch (primitive->type) {
            case BGSPrimitive::kBox: {
                extents(0) = primitive->bounds.x;
                extents(1) = primitive->bounds.y;
                extents(2) = primitive->bounds.z;
                const float scale = DAT_1459d6ff8;
                extents(3) = 0.0f;
                extents(0) *= scale;
                extents(1) *= scale;
                extents(2) *= scale;
                shape = hknpConvexShape::createFromHalfExtents(extents, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            case BGSPrimitive::kSphere:
                shape = hknpSphereShape::createSphereShape(DAT_143828470, DAT_1459d6ff8 * primitive->bounds.x);
                break;
            case BGSPrimitive::kPlane: {
                float width = primitive->bounds.x;
                float height = primitive->bounds.z;
                if (!(width >= 0.001f))
                    width = 1.0f;
                if (!(height >= 0.001f))
                    height = 1.0f;
                const float scale = DAT_1459d6ff8;
                extents(0) = scale * width;
                extents(1) = scale * convexRadius;
                extents(2) = scale * height;
                extents(3) = 0.0f;
                shape = hknpConvexShape::createFromHalfExtents(extents, convexRadius, hknpConvexShape::BuildConfig());
                break;
            }
            }
        }

        hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
        hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
        const CollisionData* collisionData = extraList->GetCollisionData();
        const unsigned int collisionFilterInfo = (collisionData ? collisionData->layer : 3) | 0x30000;
        unsigned int& filterInfo = body.m_collisionFilterInfo;
        filterInfo = collisionFilterInfo;
        body.m_motionId = 0x7fffffff;
        body.m_shape = shape;
        body.m_materialId = static_cast<hkUint16>(systemData->m_materials.getSize());
        systemData->m_materials.expandOne();
        systemData->m_referencedObjects.pushBack(hkRefPtr<hkReferencedObject>(shape));
        shape->removeReference();

        bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
        systemData->removeReference();
        unsigned int extraFlags;
        reinterpret_cast<Handler_140421f00*>(Get3D())->Dispatch(&DAT_145fff0f8, &extraFlags);
        ScopedMemoryContext collisionMemoryContext(kAttachCollision);
        bhkNPCollisionObject* collision = new bhkNPCollisionObject(0, *system);
        collision->SetSceneGraphObject(Get3D());
        collision->AddToWorld(*world);
    }
}
}   // namespace f4m_140406b50
