// src/f4staging/f4blk_141d80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141d89040
namespace f4m_141d89040 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

enum COL_LAYER : int;

class bhkCollisionFilter {
public:
    bool FindLayerByName(const BSFixedString& name, COL_LAYER& layer) const;

private:
    char filterData[0x3B0];
    BSFixedString layerNames[64];
};

// src: PC_PDB_2019 0x141d89040
bool bhkCollisionFilter::FindLayerByName(const BSFixedString& name, COL_LAYER& layer) const
{
    bool found = false;
    for (unsigned int i = 0; i < 64 && !found; ++i) {
        if (name == layerNames[i]) {
            found = true;
            layer = static_cast<COL_LAYER>(i);
        }
    }
    return found;
}
}   // namespace f4m_141d89040

// @f4 0x141d890b0
namespace f4m_141d890b0 {
// src: Reasoned representation of the 32-bit body index.
struct hknpBodyId
{
    int m_value;
};

// src: PC_PDB_2019 0x141d890b0
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

// src: PC_PDB_2019 0x141d88e60
class CFilter
{
public:
    unsigned int m_value;  // src: Reasoned name for the packed collision filter.
};

// src: Reasoned layout of the transform and collision filter within a physics body.
class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    CFilter m_collisionFilterInfo;
    std::aligned_storage<72, 8>::type m_broadPhaseAndMotionState;
};

static_assert(sizeof(hknpBody) == 144, "Unexpected body size");

class hknpWorld;

// src: Reasoned partial layout of the body manager and its body storage.
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    int m_numAllocatedBodies;
    int m_peakBodyIndex;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyManagementState;
};

// src: PC_PDB_2019 0x1414b2500 and 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: Reasoned scope for the world read-access protocol.
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpModifierManager;
class hkBlockStreamAllocator;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;

// src: PC_PDB_2019 0x141d890b0
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.m_value];
    }

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 16>::type m_lastFrameContactData;
    int m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    __declspec(align(8)) mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d890b0
class bhkCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    bool IsCollisionEnabled(CFilter bodyA, CFilter bodyB) const;  // src: PC_PDB_2019 0x141d88e60
};

extern bhkCollisionFilter* DAT_1458e0ad8;  // src: PC_PDB_2019 pinstanceS

// src: PC_PDB_2019 0x141d890b0
int bhkCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* output = pairs;
    const hknpBodyIdPair* input = pairs;
    for (int index = 0; index < numPairs; ++index, ++input)
    {
        const CFilter& filterA = world.getBody(input->m_bodyA).m_collisionFilterInfo;
        const CFilter& filterB = world.getBody(input->m_bodyB).m_collisionFilterInfo;

        if (DAT_1458e0ad8->IsCollisionEnabled(filterA, filterB))
        {
            output->m_bodyA = input->m_bodyA;
            output->m_bodyB = input->m_bodyB;
            ++output;
        }
    }
    return static_cast<int>(output - pairs);
}
}   // namespace f4m_141d890b0

// @f4 0x141d891a0
namespace f4m_141d891a0 {
class bhkCollisionFilter;

bool FUN_141d891a0(const bhkCollisionFilter*)
{
    return true;
}
}   // namespace f4m_141d891a0

// @f4 0x141d891b0
namespace f4m_141d891b0 {
class bhkCollisionFilter;

// src: RTTI (slot 6 of bhkCollisionFilter's vtable); the function's name is not known. It returns true.
bool FUN_141d891b0(bhkCollisionFilter* object)
{
    return true;
}
}   // namespace f4m_141d891b0

// @f4 0x141d891c0
namespace f4m_141d891c0 {
struct Arg2;
struct Arg3;

struct Arg2
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg3
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 DAT_1458e0ad8;
void FUN_141d88e60(unsigned __int64, unsigned int, unsigned int);

void FUN_141d891c0(void*, void*, Arg2* apArg2, Arg3* apArg3)
{
	FUN_141d88e60(DAT_1458e0ad8, apArg2->u4, apArg3->u44);
}
}   // namespace f4m_141d891c0

// @f4 0x141d891e0
namespace f4m_141d891e0 {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg4
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 DAT_1458e0ad8;
void FUN_141d88e60(unsigned __int64, unsigned int, unsigned int);

void FUN_141d891e0(void*, void*, void*, Arg3* apArg3, Arg4* apArg4)
{
	FUN_141d88e60(DAT_1458e0ad8, apArg3->u4, apArg4->u4);
}
}   // namespace f4m_141d891e0

// @f4 0x141d89200
namespace f4m_141d89200 {
enum BodyPart {
    Other = 0,
    Head = 1,
    Body = 2,
    Spine1 = 3,
    Spine2 = 4,
    LeftUpperArm = 5,
    LeftForearm = 6,
    LeftHand = 7,
    LeftThigh = 8,
    LeftCalf = 9,
    LeftFoot = 10,
    RightUpperArm = 11,
    RightForearm = 12,
    RightHand = 13,
    RightThigh = 14,
    RightCalf = 15,
    RightFoot = 16,
    Tail = 17,
    Shield = 18,
    Quiver = 19,
    Weapon = 20,
    Ponytail = 21,
    Wing = 22,
    Pack = 23,
    Chain = 24,
    AddonHead = 25,
    AddonChest = 26,
    AddonArm = 27,
    AddonLeg = 28
};

enum CollisionLayer {
    Unidentified = 0,
    Static = 1,
    AnimStatic = 2,
    Transparent = 3,
    Clutter = 4,
    WeaponLayer = 5,
    Projectile = 6,
    Spell = 7,
    Biped = 8,
    Trees = 9,
    Props = 10,
    Water = 11,
    Trigger = 12,
    Terrain = 13,
    Trap = 14,
    NonCollidable = 15,
    CloudTrap = 16,
    Ground = 17,
    Portal = 18,
    DebrisSmall = 19,
    DebrisLarge = 20,
    AcousticSpace = 21,
    ActorZone = 22,
    ProjectileZone = 23,
    GasTrap = 24,
    ShellCasing = 25,
    TransparentSmall = 26,
    InvisibleWall = 27,
    TransparentSmallAnim = 28,
    ClutterLarge = 29,
    CharacterController = 30,
    StairHelper = 31,
    DeadBiped = 32,
    BipedWithoutController = 33,
    AvoidBox = 34,
    CollisionBox = 35,
    CameraSphere = 36,
    DoorDetection = 37,
    ConeProjectile = 38,
    CameraPick = 39,
    ItemPick = 40,
    LineOfSight = 41,
    PathPick = 42,
    UnusedLayer0 = 43,
    UnusedLayer1 = 44,
    SpellExplosion = 45,
    DroppingPick = 46
};

inline uint32_t PartBit(BodyPart part) { return uint32_t(1) << part; }
inline uint64_t LayerBit(CollisionLayer layer) { return uint64_t(1) << layer; }

struct CollisionFilter {
    std::aligned_storage<0x18, 8>::type baseFilter;
    uint32_t systemGroup;
    uint32_t nextSystemGroup;
    uint32_t partContacts[32];
    uint32_t layerResponse[64];
    uint64_t layerContacts[64];

    void SetPartPair(BodyPart first, BodyPart second, bool enabled)
    {
        uint32_t& firstMask = partContacts[first];
        uint32_t& secondMask = partContacts[second];
        if (enabled) {
            firstMask |= PartBit(second);
            secondMask |= PartBit(first);
        } else {
            firstMask &= ~PartBit(second);
            secondMask &= ~PartBit(first);
        }
    }

    void SetLayerPair(CollisionLayer first, CollisionLayer second, bool enabled)
    {
        uint64_t& firstMask = layerContacts[first];
        uint64_t& secondMask = layerContacts[second];
        if (enabled) {
            firstMask |= LayerBit(second);
            secondMask |= LayerBit(first);
        } else {
            firstMask &= ~LayerBit(second);
            secondMask &= ~LayerBit(first);
        }
    }
};

void FUN_141d8b620(CollisionFilter* filter, CollisionLayer first, CollisionLayer second, bool enabled);
void FUN_141d8b6a0(CollisionFilter* filter, CollisionLayer layer, uint64_t mask);

void FUN_141d89200(CollisionFilter* filter)
{
    memset(filter->partContacts, 0, sizeof(filter->partContacts));
    memset(filter->layerContacts, 0xff, sizeof(filter->layerContacts));
    memset(filter->layerResponse, 0, sizeof(filter->layerResponse));
    filter->SetPartPair(BodyPart::Head, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Head, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Body, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Spine1, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Spine2, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::LeftForearm, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::LeftHand, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Shield, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::LeftThigh, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftCalf, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::LeftFoot, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::LeftFoot, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::RightForearm, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::RightHand, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::RightCalf, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightCalf, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::RightFoot, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftHand, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftUpperArm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftForearm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightHand, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightUpperArm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightForearm, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Head, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Spine2, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Spine1, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Body, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Shield, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Weapon, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Ponytail, true);
    filter->SetPartPair(BodyPart::Wing, BodyPart::Tail, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Spine2, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Spine1, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftThigh, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftCalf, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::LeftFoot, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightThigh, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightCalf, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::RightFoot, true);
    filter->SetPartPair(BodyPart::Chain, BodyPart::Body, true);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Portal, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraSphere, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::DroppingPick, false);
    filter->SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Portal, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Ground, false);
    filter->layerContacts[CollisionLayer::AcousticSpace] &= 0xffffffffffdeffffull;
    filter->layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::AcousticSpace);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CharacterController, true);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraSphere, true);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Water, true);
    filter->SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Unidentified, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::Ground, false);
    filter->layerContacts[CollisionLayer::Portal] &= 0xfffffffffffaffffull;
    filter->layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::Portal);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::Portal, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::Biped, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trap, false);
    filter->layerContacts[CollisionLayer::NonCollidable] &= 0xfffffffffffd7fffull;
    filter->layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::NonCollidable);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Water, true);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trap, false);
    filter->layerContacts[CollisionLayer::CameraSphere] &= 0xffffffeffffdffffull;
    filter->layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::CameraSphere);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Trigger, false);
    filter->layerContacts[CollisionLayer::CameraPick] &= 0xffffff7ffffff7ffull;
    filter->layerContacts[CollisionLayer::Water] &= ~LayerBit(CollisionLayer::CameraPick);
    filter->SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::AvoidBox, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CharacterController, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trigger, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trap, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::PathPick, CollisionLayer::LineOfSight, false);
    filter->layerContacts[CollisionLayer::AvoidBox] &= 0xfffffffbfffffffdull;
    filter->layerContacts[CollisionLayer::Static] &= ~LayerBit(CollisionLayer::AvoidBox);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Clutter, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::LineOfSight, false);
    filter->layerContacts[CollisionLayer::CollisionBox] &= 0xfffffff7ffffffefull;
    filter->layerContacts[CollisionLayer::Clutter] &= ~LayerBit(CollisionLayer::CollisionBox);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::WeaponLayer, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Projectile, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Biped, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::DeadBiped, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Terrain, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraSphere, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::CameraPick, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::PathPick, false);
    filter->layerContacts[CollisionLayer::SpellExplosion] &= ~LayerBit(CollisionLayer::SpellExplosion);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Spell, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CameraSphere, false);
    FUN_141d8b6a0(filter, CollisionLayer::BipedWithoutController, 0x40400004f0ull);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Static, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::AnimStatic, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Transparent, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmall, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmallAnim, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Trees, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Props, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Water, false);
    filter->layerContacts[CollisionLayer::Trigger] &= 0xffffffffffffcfffull;
    filter->layerContacts[CollisionLayer::Terrain] &= ~LayerBit(CollisionLayer::Trigger);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::NonCollidable, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CloudTrap, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Ground, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ActorZone, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CollisionBox, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::PathPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::DroppingPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::LineOfSight, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ItemPick, false);
    filter->SetLayerPair(CollisionLayer::Trigger, CollisionLayer::SpellExplosion, false);
    filter->SetLayerPair(CollisionLayer::Unidentified, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Static, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Trees, CollisionLayer::Water, false);
    filter->layerContacts[CollisionLayer::Props] &= ~LayerBit(CollisionLayer::Water);
    filter->layerContacts[CollisionLayer::Water] &= 0xfffffffffffff3ffull;
    filter->SetLayerPair(CollisionLayer::Terrain, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CloudTrap, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::Ground, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::InvisibleWall, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::StairHelper, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    filter->SetLayerPair(CollisionLayer::DoorDetection, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Static, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::AnimStatic, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Transparent, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::TransparentSmall, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Clutter, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::WeaponLayer, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Projectile, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Spell, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Biped, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Trees, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Props, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Trigger, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Terrain, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Trap, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::NonCollidable, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::CloudTrap, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Ground, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::Portal, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::DebrisSmall, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::DebrisLarge, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::ActorZone, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::ProjectileZone, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::ShellCasing, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::CollisionBox, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::CameraSphere, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::ItemPick, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::PathPick, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::SpellExplosion, false);
    FUN_141d8b620(filter, CollisionLayer::ActorZone, CollisionLayer::DroppingPick, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Static, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::AnimStatic, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Transparent, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmall, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmallAnim, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Clutter, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::WeaponLayer, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Spell, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Biped, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::DeadBiped, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trees, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Props, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trigger, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Terrain, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Trap, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::NonCollidable, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::CloudTrap, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Ground, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::Portal, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::DebrisSmall, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::DebrisLarge, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::ActorZone, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::ProjectileZone, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::ShellCasing, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::CharacterController, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::CollisionBox, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::CameraSphere, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::ItemPick, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::PathPick, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::SpellExplosion, false);
    FUN_141d8b620(filter, CollisionLayer::ProjectileZone, CollisionLayer::DroppingPick, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Static, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::AnimStatic, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Transparent, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::TransparentSmall, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::TransparentSmallAnim, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Clutter, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::WeaponLayer, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Spell, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Biped, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::DeadBiped, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Trees, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Props, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Trigger, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Terrain, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Trap, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::NonCollidable, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::CloudTrap, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Ground, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::Portal, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::DebrisSmall, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::DebrisLarge, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::AcousticSpace, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::ActorZone, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::ProjectileZone, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::GasTrap, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::ShellCasing, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::CollisionBox, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::CameraSphere, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::ItemPick, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::PathPick, false);
    FUN_141d8b620(filter, CollisionLayer::GasTrap, CollisionLayer::DroppingPick, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Transparent, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmall, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmallAnim, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Projectile, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Spell, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Biped, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Trigger, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::NonCollidable, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::CloudTrap, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Portal, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::CharacterController, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::ItemPick, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::PathPick, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::DroppingPick, false);
    FUN_141d8b620(filter, CollisionLayer::ShellCasing, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::Spell, CollisionLayer::Spell, false);
    FUN_141d8b620(filter, CollisionLayer::Spell, CollisionLayer::CloudTrap, false);
    FUN_141d8b620(filter, CollisionLayer::Spell, CollisionLayer::Transparent, false);
    FUN_141d8b620(filter, CollisionLayer::Spell, CollisionLayer::TransparentSmall, false);
    FUN_141d8b620(filter, CollisionLayer::Spell, CollisionLayer::TransparentSmallAnim, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::Clutter, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::Projectile, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::WeaponLayer, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::Water, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::DeadBiped, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::PathPick, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::SpellExplosion, false);
    FUN_141d8b620(filter, CollisionLayer::DroppingPick, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::DebrisSmall, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::ShellCasing, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::AvoidBox, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::CollisionBox, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::CameraSphere, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::CameraPick, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::LineOfSight, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::DroppingPick, false);
    FUN_141d8b620(filter, CollisionLayer::InvisibleWall, CollisionLayer::WeaponLayer, false);
    FUN_141d8b6a0(filter, CollisionLayer::DoorDetection, 0x10000004ull);
    FUN_141d8b6a0(filter, CollisionLayer::StairHelper, 0x40000000ull);
    filter->layerResponse[CollisionLayer::Terrain] = 3;
    filter->layerResponse[CollisionLayer::Trees] = 4;
    filter->layerResponse[CollisionLayer::Water] = 2;
}
}   // namespace f4m_141d89200
