// src/f4staging/f4blk_140dc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dc81e0
namespace f4m_140dc81e0 {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
struct TESForm {
    void* vtable;
    uint64_t formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t changeFlags;
    uint8_t formType;
    uint8_t loadOrder;
    uint32_t formState;
};
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;
};
template<class T> struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
};
struct Actor : TESObjectREFR {
    bool CanHeadTrack(const TESObjectREFR&, bool);
    float FUN_140dc1460(TESObjectREFR*);
};
struct TargetSelection {
    Actor* actor;
    float* bestDesirability;
    NiPointer<TESObjectREFR>* bestTarget;
};
extern float DAT_142c49180;
extern "C" bool FUN_14000ab60(void*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140dc81e0
uint32_t FUN_140dc81e0(TargetSelection* selection, void*, void* handle) {
    NiPointer<TESObjectREFR> reference;
    FUN_14000ab60(handle, reference);
    TESObjectREFR* target = reference.object;
    if (target) {
        if (selection->actor->CanHeadTrack(*target, false)) {
            float desirability = selection->actor->FUN_140dc1460(target);
            Actor* targetActor = target->formType == 0x41 ? static_cast<Actor*>(target) : 0;
            if (!targetActor) desirability *= DAT_142c49180;
            if (desirability > *selection->bestDesirability) {
                *selection->bestDesirability = desirability;
                NiPointer<TESObjectREFR>* destination = selection->bestTarget;
                TESObjectREFR* previous = destination->object;
                if (previous != target) {
                    target->handleRef.IncRef();
                    target = reference.object;
                    destination->object = target;
                    if (previous) {
                        previous->handleRef.DecRef();
                        target = reference.object;
                    }
                }
            }
        }
        target->handleRef.DecRef();
    }
    return 1;
}
}   // namespace f4m_140dc81e0

// @f4 0x140dc8410
namespace f4m_140dc8410 {
typedef unsigned char (*Callback)(void);
typedef void (*Callback2)(__int64);
extern unsigned char DAT_143828470[];
extern __declspec(thread) unsigned char DAT_146a8d539;
void FUN_141d6d890(__int64);
void FUN_141d6d8b0(__int64);
void FUN_141d6d8f0(__int64);
__int64 FUN_141d7f860(__int64);
void FUN_141d7f930(__int64, __int64);
void FUN_141d7fa50(__int64, __int64);
unsigned char FUN_141d993a0(__int64);

void FUN_140dc8410(__int64 obj)
{
    __int64 value;
    unsigned int value2;
    __int64 value3;
    if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x230))() == 0) {
        value = FUN_141d7f860(obj);
        value2 = 1;
        if (DAT_146a8d539 == 0) {
            if (value == 0) goto done;
            FUN_141d6d890(value);
            goto done;
        }
        value = 0;
        value2 = (unsigned int)value + 2;
        done:
        ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x238))(obj);
        if (FUN_141d993a0(obj) != 0) {
            FUN_141d7f930(obj, (__int64)DAT_143828470);
            FUN_141d7fa50(obj, (__int64)DAT_143828470);
        }
        if (value != 0) {
            value3 = value;
            if (value2 == 0) {
                FUN_141d6d8f0(value3);
                return;
            }
            FUN_141d6d8b0(value3);
        }
    }
}
}   // namespace f4m_140dc8410

// @f4 0x140dc84f0
namespace f4m_140dc84f0 {
extern unsigned DAT_1467347b4;                        // _tls_index
extern "C" __declspec(thread) unsigned char DAT_146a8d539;  // per-thread physics lock state

extern "C" void* FUN_141d7f860(void* apController);    // bhkNPCollisionObject::GetWorld
extern "C" void FUN_141d6d890(void* apWorld);          // hknpBSWorld::markForWrite
extern "C" void FUN_141d6d8b0(void* apWorld);          // hknpBSWorld::unmarkForWrite
extern "C" void FUN_141d6d8f0(void* apWorld);          // hknpBSWorld::unmarkForRead

// The character-controller vtable up to the physics-step subscription hooks.  // src: PDB 1.10.155
struct bhkCharacterController
{
    virtual void dtrNiRefObject() = 0;                 // 00
    virtual void deleteThis() = 0;                     // 01
    virtual void getRTTI() = 0;                        // 02
    virtual void isNode() = 0;                         // 03
    virtual void isNode2() = 0;                        // 04
    virtual void isSwitchNode() = 0;                   // 05
    virtual void isFadeNode() = 0;                     // 06
    virtual void isMultiBoundNode() = 0;               // 07
    virtual void isGeometry() = 0;                     // 08
    virtual void isTriStrips() = 0;                    // 09
    virtual void isTriShape() = 0;                     // 0a
    virtual void isDynamicTriShape() = 0;              // 0b
    virtual void isSegmentedTriShape() = 0;            // 0c
    virtual void isSubIndexTriShape() = 0;             // 0d
    virtual void isNiGeometry() = 0;                   // 0e
    virtual void isNiTriBasedGeom() = 0;               // 0f
    virtual void isNiTriShape() = 0;                   // 10
    virtual void isParticlesGeom() = 0;                // 11
    virtual void isParticleSystem() = 0;               // 12
    virtual void isLinesGeom() = 0;                    // 13
    virtual void isLight() = 0;                        // 14
    virtual void isBhkNiCollisionObject() = 0;         // 15
    virtual void isBhkBlendCollisionObject() = 0;      // 16
    virtual void isBhkRigidBody() = 0;                 // 17
    virtual void isBhkLimitedHingeConstraint() = 0;    // 18
    virtual void isbhkNPCollisionObject() = 0;         // 19
    virtual void createClone() = 0;                    // 1a
    virtual void loadBinary() = 0;                     // 1b
    virtual void linkObject() = 0;                     // 1c
    virtual void registerStreamables() = 0;            // 1d
    virtual void saveBinary() = 0;                     // 1e
    virtual void isEqual() = 0;                        // 1f
    virtual void processClone() = 0;                   // 20
    virtual void postLinkObject() = 0;                 // 21
    virtual void streamCanSkip() = 0;                  // 22
    virtual void getStreamableRTTI() = 0;              // 23
    virtual void getBlockAllocationSize() = 0;         // 24
    virtual void getGroup() = 0;                       // 25
    virtual void setGroup() = 0;                       // 26
    virtual void isNiControllerManager() = 0;          // 27
    virtual void setSceneGraphObject() = 0;            // 28
    virtual void updateWorldData() = 0;                // 29
    virtual void initialize() = 0;                     // 2a
    virtual void convert() = 0;                        // 2b
    virtual void lockMotionImpl() = 0;                 // 2c
    virtual void createInstance() = 0;                 // 2d
    virtual void addToWorld() = 0;                     // 2e
    virtual void removeFromWorld() = 0;                // 2f
    virtual void setCollisionFilterInfo() = 0;         // 30
    virtual void getKeepDistanceImpl() = 0;            // 31
    virtual void initPhysicsSystemImpl() = 0;          // 32
    virtual void getPositionImpl() = 0;                // 33
    virtual void setPositionImpl() = 0;                // 34
    virtual void getPredictedPositionImpl() = 0;       // 35
    virtual void clearPreviousStepCachedDataImpl() = 0;// 36
    virtual void getTransformImpl() = 0;               // 37
    virtual void setTransformImpl() = 0;               // 38
    virtual void getLinearVelocityImpl() = 0;          // 39
    virtual void setLinearVelocityImpl() = 0;          // 3a
    virtual void checkPenetrationImpl() = 0;           // 3b
    virtual void integrateStepImpl() = 0;              // 3c
    virtual void finishMoveImpl() = 0;                 // 3d
    virtual void checkSupportImpl() = 0;               // 3e
    virtual void setWorldImpl() = 0;                   // 3f
    virtual void getWorldImpl() = 0;                   // 40
    virtual void getBodyIdImpl() = 0;                  // 41
    virtual void getBodyImpl() = 0;                    // 42
    virtual void setShapeImpl() = 0;                   // 43
    virtual void getVDBAlpha() = 0;                    // 44
    virtual void getCurrentCollisionsImpl() = 0;       // 45
    virtual bool hasPhysicsStepSubscriptionsImpl() = 0;// 46 (0x230)
    virtual void addPhysicsStepSubscriptionsImpl() = 0;// 47
    virtual void removePhysicsStepSubscriptionsImpl()= 0;// 48 (0x240)
};

// `anonymous namespace'::UnsubscribeControllerFromWorld: unsubscribes a character controller from the
// physics world's step subscriptions.  // src: PDB 1.10.155
void FUN_140dc84f0(bhkCharacterController* apController)
{
    if (!apController->hasPhysicsStepSubscriptionsImpl())
        return;

    void* world = FUN_141d7f860(apController);
    int unlockMode = 1;
    if (DAT_146a8d539 == 0)
    {
        if (world != nullptr)
            FUN_141d6d890(world);
    }
    else
    {
        world = nullptr;
        unlockMode = 2;
    }

    apController->removePhysicsStepSubscriptionsImpl();

    if (world != nullptr)
    {
        if (unlockMode == 0)
        {
            FUN_141d6d8f0(world);
            return;
        }
        FUN_141d6d8b0(world);
    }
}
}   // namespace f4m_140dc84f0

// @f4 0x140dc8e80
namespace f4m_140dc8e80 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc8e80(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[19](value1);
    char* value4 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value4) = result3;
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint8_t value6 = *reinterpret_cast<uint8_t*>(value5);
    bool value7 = value6 == 0;
    return value7;
}
}   // namespace f4m_140dc8e80

// @f4 0x140dc8fe0
namespace f4m_140dc8fe0 {
class Actor;
class TESObjectWEAP;
class BGSEquipIndex { public: uint32_t value; };
class TaskQueueInterface
{
public:
  void QueueReparentWeapon(Actor *,const TESObjectWEAP *,BGSEquipIndex,bool);
};

extern TaskQueueInterface *DAT_145ac64f0;

uint64_t FUN_140dc8fe0(uint64_t *argument1,int64_t *argument2)
{
  if (*argument2 != 0) {
    BGSEquipIndex index = { (uint32_t)((int)argument2[3]) };
    DAT_145ac64f0->QueueReparentWeapon((Actor *)*argument1,(const TESObjectWEAP *)*argument2,index,*(bool *)argument1[1]);
  }
  return 1;
}
}   // namespace f4m_140dc8fe0
