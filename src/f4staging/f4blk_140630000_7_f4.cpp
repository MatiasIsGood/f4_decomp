// src/f4staging/f4blk_140630000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1406372c0
namespace f4m_1406372c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1406372c0
{
    explicit ScopedMemoryContext_1406372c0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1406372c0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

extern hkReferencedObject* DAT_1459db760;   // spUnitBoxShapeS

class LoadedAreaBound
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1406372c0
void LoadedAreaBound::KillSDM()
{
    ScopedMemoryContext_1406372c0 context(0x32);
    if (DAT_1459db760)
        DAT_1459db760->removeReference();
    DAT_1459db760 = 0;
}
}   // namespace f4m_1406372c0

// @f4 0x140637360
#pragma push_macro("g_vectorfConstants")
namespace f4m_140637360 {
#define g_vectorfConstants DAT_143828450

extern __declspec(thread) unsigned DAT_146a8c9c0;   // thread memory context
extern __declspec(thread) bool DAT_146a8d539;       // thread is inside a physics step

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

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
};
class hknpScaledConvexShape : public hknpShape {
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, ScaleMode mode);
    char shapeState[0x60];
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
        void* methods[0x170 / 8];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    char objectState[0x28];
};

struct hknpEventHandlerInput;
struct hknpEvent;
struct hknpEventSignal;
typedef void (*hknpEventHandler)(const hknpEventHandlerInput&, const hknpEvent&);

extern hknpEventSignal& FUN_1414c1bb0(hknpBSWorld* self, int eventType, hknpBodyId id);
extern hknpEventSignal& FUN_1414c1b50(hknpBSWorld* self, int eventType);
extern bool FUN_1404246e0(hknpEventSignal* self, void* object, hknpEventHandler method);
extern void* FUN_140424750(hknpEventSignal* self, hknpEventHandler method, char const* name);
extern void FUN_140639230(const hknpEventHandlerInput&, const hknpEvent&);

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char formState[0x40];
    unsigned char cellFlags;
};

extern bhkNPCollisionObject* DAT_1459db700[6];
extern const hknpConvexShape* DAT_1459db760;

class LoadedAreaBound {
public:
    void* vtable;
    unsigned refCount;
    hkAabb LoadedBounds;
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;

protected:
    void Create(TESObjectCELL& arCell, const hkAabb& arboundAABB);
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
};

static const float fBoundScale = 1.0f;
static const float fBoundThickness = 0.5f;
static const float fExteriorExtraHeight = 5.0f;

// src: PC_PDB_2019 0x140637360
void LoadedAreaBound::Create(TESObjectCELL& arCell, const hkAabb& arboundAABB)
{
    MemoryContextScope memoryContext(0x32);

    LoadedBounds.setEmpty();

    hkVector4f maxExtent;
    hkVector4f minExtent;
    const float boundScale = fBoundScale;
    maxExtent.set(arboundAABB.m_max(0) + boundScale, arboundAABB.m_max(1) + boundScale,
                  arboundAABB.m_max(2) + boundScale, 0.0f);
    minExtent.set(arboundAABB.m_min(0) - boundScale, arboundAABB.m_min(1) - boundScale,
                  arboundAABB.m_min(2) - boundScale, 0.0f);
    LoadedBounds.m_max = maxExtent;
    LoadedBounds.m_min = minExtent;

    bhkWorld* cellWorld = arCell.GetHavokWorld();
    if (!pWorld)
        pWorld = cellWorld ? cellWorld->world : 0;

    if (pWorld) {
        WorldLock lock(pWorld->pOwner);

        for (unsigned int i = 0; i < 6; ++i) {
            ClearBound(i);

            float extraHeight = arCell.IsInterior() ? 0.0f : fExteriorExtraHeight;
            hkVector4f wallMax;
            hkVector4f wallMin;
            switch (i) {
            case 0:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale - fBoundThickness, 0.0f);
                break;
            case 1:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + fBoundScale + fBoundThickness + extraHeight, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                break;
            case 2:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundScale,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_min(1) - fBoundScale - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 3:
                wallMax.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 4:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 5:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_max(1) + fBoundScale + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundScale,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            }

            hknpPhysicsSystemData* data = new hknpPhysicsSystemData();

            hkVector4f halfExtents;
            halfExtents.setSub(wallMax, wallMin);
            halfExtents.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f center;
            center.setAdd(wallMin, wallMax);
            center.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());

            hknpScaledConvexShape* shape =
                new hknpScaledConvexShape(DAT_1459db760, halfExtents, hknpShape::SCALE_SURFACE);

            hknpBodyCinfo& bodyCinfo = data->m_bodyCinfos.expandOne();
            bodyCinfo.m_qualityId = hknpBodyQualityId(0);
            bodyCinfo.m_collisionFilterInfo = 0;
            bodyCinfo.m_shape = shape;
            bodyCinfo.m_position = center;
            bodyCinfo.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
            bodyCinfo.m_motionId = hknpMotionId::invalid();
            bodyCinfo.m_materialId = hknpMaterialId(data->m_materials.getSize());

            hknpMaterial& material = data->m_materials.expandOne();
            material.m_triggerType = 1;
            material.synchronizeFlags();

            data->m_referencedObjects.pushBack(shape);
            shape->removeReference();

            bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
            data->removeReference();

            bhkNPCollisionObject* collisionObject = new bhkNPCollisionObject(0, *system);
            if (arCell.GetHavokWorld())
                collisionObject->vtable->SetWorld(collisionObject, arCell.GetHavokWorld());
            DAT_1459db700[i] = collisionObject;

            hknpEventSignal& contactSignal = FUN_1414c1bb0(pWorld, 0, collisionObject->GetBodyId());
            if (!FUN_1404246e0(&contactSignal, 0, &LoadedAreaBound::ContactEvent))
                FUN_140424750(&contactSignal, &LoadedAreaBound::ContactEvent, "BoundListener");

            hknpEventSignal& exitSignal = FUN_1414c1b50(pWorld, 0xc);
            if (!FUN_1404246e0(&exitSignal, 0, &FUN_140639230))
                FUN_140424750(&exitSignal, &FUN_140639230, "LoadedAreaBound::BroadphaseExit");
        }
    }
}
}   // namespace f4m_140637360
#pragma pop_macro("g_vectorfConstants")
