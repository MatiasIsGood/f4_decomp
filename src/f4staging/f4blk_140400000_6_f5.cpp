// src/f4staging/f4blk_140400000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESObjectREFR.h"

// @f4 0x1404064a0
namespace f4m_1404064a0 {
extern __declspec(thread) unsigned DAT_146a8c9c0; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class hknpShape : public hkReferencedObject
{
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo
{
  public:
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
        m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
};
class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

struct hknpBodyId
{
    unsigned value;
};
class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace ActiveTriggers
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
class NiExtraData : public EngineAllocated
{
    char state[24];
};
struct BSXFlags : NiExtraData
{
    BSXFlags(int);
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
struct CollisionData
{
    unsigned layer;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float DAT_1459d6ff8; // World units to physics units.
extern hkVector4f DAT_143828470;

extern double DAT_142c5ac18;
extern BGSPrimitive* FUN_140093a10(const ExtraDataList*);
extern bhkWorld* FUN_1403b49a0(const TESObjectCELL*);
extern void FUN_1403f85b0(TESObjectREFR*, float);
extern void FUN_141ba3be0(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* FUN_14164de00(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);
class hknpSphereShape : public hknpConvexShape
{
};
extern hknpSphereShape* FUN_141578260(const hkVector4f&, float);
extern CollisionData* FUN_140091fe0(const ExtraDataList*);
extern bool FUN_141b978c0(NiObjectNET*, NiExtraData*);
// Event type zero selects the contact signal.
extern hknpEventSignal& FUN_1414c1bb0(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The signal passes the same two-argument callback to both subscription operations.
extern bool FUN_1404246e0(hknpEventSignal*, void*, ContactHandler);
// The subscription slot returned here is unused.
extern void* FUN_140424750(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld*);
extern void FUN_141d6d8f0(const hknpBSWorld*);
extern void FUN_141d6d8b0(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!DAT_146a8d539)
        {
            world = owner->world;
            if (world)
                FUN_141d6d890(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404064a0
void InitHavokForPrimitiveTrigger(TESObjectREFR* self)
{
    MemoryContextScope context(50);
    BGSPrimitive* primitive = FUN_140093a10(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = FUN_1403b49a0(self->pParentCell);
    if (!world || !primitive)
        return;
    FUN_1403f85b0(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(DAT_142c5ac18);
    NiUpdateData UpdateData;
    FUN_141ba3be0(GetMethods(self)->Get3D(self), UpdateData);
    hknpShape* shape = 0;
    bool box = false;
    {
        MemoryContextScope shapeContext(55);
        const NiPoint3& bounds = primitive->Radii;
        if (primitive->eType == BGSPrimitive::Box && bounds.x > 0.0f && bounds.y > 0.0f && bounds.z > 0.0f)
        {
            hkVector4f halfExt;
            const NiPoint3& radii = primitive->Radii;
            halfExt(0) = radii.x * DAT_1459d6ff8;
            halfExt(1) = radii.y * DAT_1459d6ff8;
            halfExt(2) = radii.z * DAT_1459d6ff8;
            halfExt(3) = 0;
            shape = FUN_14164de00(halfExt, 0.01f, hknpConvexShape::BuildConfig());
            box = true;
        }
        else if (primitive->eType == BGSPrimitive::Sphere && bounds.x > 0.0f)
        {
            shape = FUN_141578260(DAT_143828470, primitive->Radii.x * DAT_1459d6ff8);
        }
        if (!shape)
            shape = FUN_141578260(DAT_143828470, DAT_1459d6ff8);
    }
    CollisionData* collision = FUN_140091fe0(self->spExtraList.pPtr);
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = (collision ? collision->layer : 22) | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());
    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (!box || NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();
    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();
    {
        MemoryContextScope flagContext(60);
        BSXFlags* flags = new BSXFlags(2);
        FUN_141b978c0(GetMethods(self)->Get3D(self), flags);
    }
    MemoryContextScope objectContext(65);
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0, *system);
    object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
    object->methods->SetWorld(object, world);
    WorldLock lock(world);
    hknpBSWorld* physicsWorld = world->world;
    hknpEventSignal& event = FUN_1414c1bb0(physicsWorld, 0, object->GetBodyId());
    if (!FUN_1404246e0(&event, 0, ActiveTriggers::ContactEvent))
        FUN_140424750(&event, ActiveTriggers::ContactEvent, "TrapListener");
}
}   // namespace f4m_1404064a0
