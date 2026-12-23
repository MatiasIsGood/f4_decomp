// src/f4staging/f4blk_1407d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1407d8760
namespace f4m_1407d8760 {
struct hknpEventHandlerInput;
struct hknpEvent;
struct bhkWorld;

struct hkBool
{
    char m_bool;
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

template <class P0, class P1>
class hkSignal2;

class hknpWorld
{
public:
    hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>* FUN_1414c1bb0(int32_t eventType, hknpBodyId bodyId);
};

class bhkNPCollisionObject
{
public:
    hknpBodyId FUN_141d7f7c0();
    bhkWorld* FUN_141d7f860();
    hknpWorld* FUN_141d7f880();
};

struct BSIntrusiveRefCounted
{
    uint32_t refCount;
};

class BGSWaterCollisionManager
{
public:
    class BGSWaterUpdateI : public BSIntrusiveRefCounted
    {
    public:
        virtual ~BGSWaterUpdateI();

        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        bhkNPCollisionObject* collisionObject;
    };

    class bhkWaterfall : public BGSWaterUpdateI
    {
    public:
        virtual ~bhkWaterfall();
        void FUN_1407d7ac0(const hknpEventHandlerInput& input, const hknpEvent& event);
    };
};

template <class P0, class P1>
class hkSignal2
{
public:
    hkBool FUN_1407d9e30(BGSWaterCollisionManager::bhkWaterfall* object, void (BGSWaterCollisionManager::BGSWaterUpdateI::*method)(P0, P1));
};

BGSWaterCollisionManager::bhkWaterfall::~bhkWaterfall()  // src: RTTI
{
    if (collisionObject && collisionObject->FUN_141d7f860())
    {
        bhkNPCollisionObject* object = collisionObject;
        object->FUN_141d7f880()->FUN_1414c1bb0(0, object->FUN_141d7f7c0())
            ->FUN_1407d9e30(this, static_cast<void (BGSWaterUpdateI::*)(const hknpEventHandlerInput&, const hknpEvent&)>(&bhkWaterfall::FUN_1407d7ac0));
    }
}
}   // namespace f4m_1407d8760

// @f4 0x1407d8950
#pragma push_macro("g_vectorfConstants")
namespace f4m_1407d8950 {
#define g_vectorfConstants DAT_143828450

extern __declspec(thread) bool DAT_146a8d539;       // thread is inside a physics step

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);

static inline void* AllocateFromManager(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void FUN_141d6d890(hknpBSWorld const* self);
extern void FUN_141d6d8f0(hknpBSWorld const* self);
extern void FUN_141d6d8b0(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!DAT_146a8d539) {
            world = owner ? owner->world : 0;
            if (world)
                FUN_141d6d890(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape* createFromAabb(const hkAabb&, float, const BuildConfig&);
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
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

struct hknpMaterial {
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    char materialState[0x3f];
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
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct hknpBodyId {
    hkUint32 m_value;
};

class bhkNPCollisionObject {
public:
    struct VTable {
        void* destructor;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* methods[0x170 / 8 - 2];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    long refCount;
    char objectState[0x24];
};

struct hknpEventHandlerInput;
struct hknpEvent;
struct hknpEventSignal;
extern hknpEventSignal& FUN_1414c1bb0(hknpBSWorld*, int, hknpBodyId);

class BSIntrusiveRefCounted { protected: unsigned refCount; };
namespace BGSWaterCollisionManager { class BGSWaterUpdateI; }
typedef void (BGSWaterCollisionManager::BGSWaterUpdateI::*WaterHandler)(const hknpEventHandlerInput&,const hknpEvent&);
namespace BGSWaterCollisionManager {
    class BGSWaterUpdateI : public BSIntrusiveRefCounted {
    public:
        BGSWaterUpdateI();
        virtual ~BGSWaterUpdateI();
        void onTriggerEvent(const hknpEventHandlerInput&, const hknpEvent&);
        unsigned uiFlags;
        char ObjectA[24];
        BGSWaterUpdateI* pNext;
        void* pWaterType;
        void* pCurrents;
        bhkNPCollisionObject* spColObj;
        char RemovePostUpdate[48];
    };
    class AutoWater : public BGSWaterUpdateI {
    public:
        AutoWater(const hkAabb&, bhkWorld&);
        virtual ~AutoWater();
        hkAabb Aabb;
    };
}

extern void* FUN_1407d9c40(hknpEventSignal*, BGSWaterCollisionManager::AutoWater*, WaterHandler, const char*);

// src: PC_PDB_2019 0x1407d8950
BGSWaterCollisionManager::AutoWater::AutoWater(const hkAabb& arAabb, bhkWorld& arPhysicsWorld) : Aabb(arAabb) {
    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    hknpBodyCinfo& body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 0x2000b;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = hknpConvexShape::createFromAabb(arAabb, 0.01f, hknpConvexShape::BuildConfig());
    body.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    hknpMaterial& material = data->m_materials.expandOne();
    material.m_triggerType = 2;
    material.synchronizeFlags();
    data->m_referencedObjects.pushBack(body.m_shape);
    body.m_shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
    data->removeReference();
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0,*system);
    bhkNPCollisionObject* previous = spColObj;
    if (previous != object) {
        if (object) _InterlockedIncrement(&object->refCount);
        spColObj = object;
        if (previous) {
            unsigned count = _InterlockedDecrement(&previous->refCount);
            if (!count) previous->vtable->DeleteThis(previous);
        }
    }
    spColObj->vtable->SetWorld(spColObj, &arPhysicsWorld);
    WorldLock lock(&arPhysicsWorld);
    hknpBSWorld* world = arPhysicsWorld.world;
    FUN_1407d9c40(&FUN_1414c1bb0(world,0,spColObj->GetBodyId()),this,&BGSWaterUpdateI::onTriggerEvent,"AutoWater");
}
}   // namespace f4m_1407d8950
#pragma pop_macro("g_vectorfConstants")
