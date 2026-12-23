// src/f4staging/f4blk_140e80000_3_f4_mbssimplelist-bsspinlock-bstarray-hkvolatile-hkdisablemathconstructors-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTEventSource.h"
#include "ActorPackage.h"
#include "AITimeStamp.h"
#include "BSSimpleList.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <new>
#include <float.h>
#include <string.h>

// @f4 0x140e83fb0
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140e83fb0 {
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { DEFAULT_SCALE = 0 };
};

class hknpConvexShape : public hknpShape {
public:
    struct BuildConfig {
        BuildConfig();
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        bool m_buildFaces;
        bool m_buildMassProperties;
        unsigned int m_massConfig[4];
        hkTransformf* m_extraTransform;
        unsigned int m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
    };
    static hknpConvexShape* createFromHalfExtents(const hkVector4f&, float, const BuildConfig&);
};

class hknpScaledConvexShape : public hknpConvexShape {
public:
    hknpScaledConvexShape(const hknpConvexShape*, const hkVector4f&, ScaleMode);
    unsigned char scaleData[0x60];
};

struct hknpBodyCinfo {
    hknpBodyCinfo();
    const hknpShape* m_shape;
    unsigned int m_reservedBodyId, m_motionId;
    unsigned short m_qualityId, m_materialId;
    unsigned int m_collisionFilterInfo;
    enum Flag : unsigned int;
    hkFlags<Flag, unsigned int> m_flags;
    unsigned char transformAndProperties[0x44];
};

class hknpMaterial {
public:
    hknpMaterial();
    unsigned char nameAndFlags[0x10];
    unsigned char m_triggerType;
    unsigned char surfaceProperties[0x3f];
};

class hknpMotionCinfo {
public:
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
    unsigned short m_motionPropertiesId;
    unsigned char motionParameters[0x6e];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();
    hkArray<hknpMaterial> m_materials;
    hkArray<class hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<struct hknpConstraintCinfo> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    explicit bhkPhysicsSystem(hknpPhysicsSystemData&);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char systemData[0x28];
};

class bhkNPCollisionObject : public NiRefObject {};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
    bhkNPCollisionObjectUnlinked(unsigned int, bhkPhysicsSystem&);
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char collisionData[0x20];
};

extern hkRefPtr<hknpConvexShape> DAT_145ac79b8;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern const unsigned int DAT_1438cce04;

struct MemoryContextScope {
    unsigned int saved;
    explicit MemoryContextScope(unsigned int context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};

struct ActorInventoryEvent;
struct InventorySource : BSTEventSource<ActorInventoryEvent> {
    InventorySource() { cNotifying = 0; }
};

struct ActiveEffectList {
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
    ActiveEffectList() : ucIterating(0) {}
};

extern ActorPackage* FUN_140e21720(ActorPackage*);
extern void FUN_140e218b0(ActorPackage*);

// The package constructor runs out of line and initializes its own lock.
struct PackageStorage {
    __declspec(align(8)) unsigned char storage[sizeof(ActorPackage)];
    ActorPackage* get() { return reinterpret_cast<ActorPackage*>(storage); }
    PackageStorage() { FUN_140e21720(get()); }
};

// The identifier initializer is a separate call with the destination as its sole argument.
struct SubgraphIdentifier;
extern void FUN_1414a5bd0(SubgraphIdentifier*);
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
    SubgraphIdentifier() { FUN_1414a5bd0(this); }
};
struct SubgraphHandle { uint64_t ulHandle; };

struct SubgraphStorage : BSTSmallArrayHeapAllocator<16> {
    SubgraphStorage() { *reinterpret_cast<unsigned int*>(ExtendedBuffer) = 0x80000000; }
};
template<class T> struct SubgraphList : BSTArray<T, SubgraphStorage> {};

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];
// InitialReserve borrows the heap allocator and leaves the base dispatch table on return.
struct ReserveFunctor {
    const void** vtable;
    BSTArrayHeapAllocator* allocator;
};

struct SubgraphHandles : BSTArray<SubgraphList<SubgraphHandle>, BSTArrayHeapAllocator> {
    __forceinline explicit SubgraphHandles(unsigned int count) {
        typedef SubgraphList<SubgraphHandle> List;
        size = 0;
        ReserveFunctor reserve = { DAT_142c4a948, this };
        bool allocated = InitialReserve(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(reserve), count, sizeof(List));
        reserve.vtable = DAT_142c496c8;
        if (allocated) {
            List* next = static_cast<List*>(data);
            for (size_t i = count; i; --i, ++next)
                new (next) List;
            size = count;
        }
    }
};

class Actor;
class NiNode;
class NiAVObject;
class BSFaceGenNiNode;
class BSLightingShaderProperty : public NiRefObject {};
struct QueuedItem;
struct HitData;
struct DeferredHideLimb;
struct CommandedActorData;
struct SubGraphIdleRootData;
struct EquippedItem;
class BSClothExtraData;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class IAnimationStanceData;
class TESIdleForm;
class BSFaceGenAnimationData;
class MagicItem;
class TESObjectWEAP;
class bhkCharacterController : public bhkNPCollisionObjectUnlinked {};
class bhkRagdollPenetrationUtil;
class QueuedFile {
public:
    void DecRefCount();
};
struct AIPerkData;

struct AnimationResponse;
struct StanceNodeEntry;

template<class T> struct ProcessHandle : BSPointerHandle<T, BSUntypedPointerHandle<21,5> > {
    explicit ProcessHandle(unsigned int bits) { iBits = bits; }
};
struct ProcessTime : AITimeStamp {
    explicit ProcessTime(float time) { fTimeStamp = time; }
};

struct MiddleHighProcessData {
    MiddleHighProcessData();
    InventorySource InventoryEventSource;
    NiPointer<bhkNPCollisionObject> spPoseBound;
    PackageStorage RunOncePackage;
    BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> DeadDetectList;
    BSSimpleList<TESObjectREFR *> RefListChairBed;
    NiPoint3 Rotation;
    NiPoint3 RotationSpeed;
    NiPoint3 ActorMountPosition;
    NiPoint3 FurniturePathPoint;
    NiPoint3 lastSeenPosition;
    ProcessHandle<Actor> hBleedoutAttacker;
    unsigned int eWardState;
    AnimationResponse* spAnimResponse;
    BSTArray<CommandedActorData,BSTArrayHeapAllocator> CommandedActorsA;
    NiNode* pDamageRootNode[26];
    NiNode* pWeaponBone;
    NiAVObject* pHeadNode;
    NiAVObject* pTorsoNode;
    NiAVObject* pFaceTargetSourceNode;
    BSFaceGenNiNode* pFaceNodeSkinned;
    NiPointer<BSLightingShaderProperty> pLightingProperty;
    QueuedItem* pListItemstoEquipUnequip;
    HitData* pLastHitData;
    DeferredHideLimb* pHeadDeferredHideLimb;
    ActiveEffectList ActiveEffects;
    BSAnimationGraphManager* spAnimationGraphManager;
    BSAnimationGraphVariableCache* pAnimationVariableCache;
    BSTArray<SubGraphIdleRootData,BSTArrayHeapAllocator> SubGraphIdleManagerRootA;
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem,BSTArrayHeapAllocator> EquippedItems;
    BSTArray<BSClothExtraData *,BSTArrayHeapAllocator> ClothExtraDataCacheA;
    SubgraphHandles SubGraphHandleA;
    SubgraphList<SubgraphIdentifier> CurrentDefaultSubGraphID;
    SubgraphList<SubgraphIdentifier> RequestedDefaultSubGraphID;
    SubgraphList<SubgraphIdentifier> CurrentWeaponSubGraphID;
    SubgraphList<SubgraphIdentifier> RequestedWeaponSubGraphID;
    IAnimationStanceData* spStanceData;
    BSTArray<StanceNodeEntry, BSTArrayHeapAllocator> NodeLocationArray;
    float fStanceHeightArray[6][2];
    float fHeadHeightOffset;
    ProcessHandle<TESObjectREFR> hCurrentFurniture;
    ProcessHandle<TESObjectREFR> hOccupiedFurniture;
    TESIdleForm* pCurrentIdle;
    ProcessHandle<Actor> hCommandingActor;
    const TESIdleForm* pFurnitureIdle;
    BSFaceGenAnimationData* pFaceAnimationData;
    MagicItem* pCurrentPackageSpell;
    TESObjectWEAP* pLastBoundWeapon;
    NiPointer<bhkCharacterController> spCharController;
    bhkRagdollPenetrationUtil* spPenetrationDetectUtil;
    NiPointer<QueuedFile> spBodyPartPreload;
    TESIdleForm* pLastIdlePlayed;
    AIPerkData* pPerkData;
    NiPoint3 LookAtLocation;
    float fPursueTimer;
    float fFurnitureAngle;
    float fFurnitureEntryFootstepDeltaTarget;
    float fPackageIdleTimer;
    float fEquippedWeight;
    float fDesiredSpeed;
    float fAnimationSpeed;
    float fBleedoutTimer;
    float fBleedoutRate;
    float fBleedoutMaxHealth;
    float fMaxWardPower;
    float fAnimGraphEventTimeout;
    float fTorchEvalTimer;
    float fAlphaMult;
    float fScriptRefractPower;
    float fSleepingTimer;
    float fDeferredKillTimer;
    float fKillMoveTimer;
    float fStaggerTimer;
    float fMountDismountSafetyTimer;
    ProcessTime RangeWaypointIdleTimer;
    int iPackageIdleNumber;
    int iReservationSlot;
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    unsigned int iCurrentFurnitureMarkerId;
    unsigned int iOccupiedFurnitureMarkerId;
    unsigned __int64 uiNextExtraArrow3DUpdate;
    unsigned int uiDeferredKill;
    unsigned int uiFlareFlags;
    unsigned int eUseItem;
    short iAnimActionSuccess;
    unsigned short usUpdate3DModel;
    unsigned char ucWeaponCullCounter;
    unsigned char eArchetypeChangeType;
    bool bAnimWeaponCull;
    bool bAimingTarget;
    bool bDoneClothesChange;
    bool bPickPackIdle;
    bool bDoneOnce;
    bool bRefreshFlareFlags;
    bool bPickPocketed;
    bool bSummonedCreature;
    bool bForceNextUpdate;
    bool bPlayedBeginIdles;
    bool bPlayedEndIdles;
    bool bQuickPlacement;
    bool bBeenAttacked;
    bool bAlwaysHit;
    bool bDoNoDamage;
    bool bSoulTrapped;
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};
static_assert(sizeof(MiddleHighProcessData) == 0x4c0, "Process data size");

// src: PC_PDB_2019 0x140e83fb0
MiddleHighProcessData::MiddleHighProcessData()
    : RefListChairBed(0),
      Rotation(NiPoint3::ZERO),
      RotationSpeed(NiPoint3::ZERO),
      ActorMountPosition(NiPoint3::ZERO),
      FurniturePathPoint(NiPoint3::ZERO),
      lastSeenPosition(NiPoint3::ZERO),
      hBleedoutAttacker(DAT_1438cce04),
      eWardState(0),
      spAnimResponse(0),
      pWeaponBone(0),
      pHeadNode(0),
      pTorsoNode(0),
      pFaceTargetSourceNode(0),
      pFaceNodeSkinned(0),
      pListItemstoEquipUnequip(0),
      pLastHitData(0),
      pHeadDeferredHideLimb(0),
      spAnimationGraphManager(0),
      pAnimationVariableCache(0),
      SubGraphHandleA(7),
      spStanceData(0),
      fHeadHeightOffset(0.0f),
      hCurrentFurniture(DAT_1438cce04),
      hOccupiedFurniture(0),
      pCurrentIdle(0),
      hCommandingActor(DAT_1438cce04),
      pFurnitureIdle(0),
      pFaceAnimationData(0),
      pCurrentPackageSpell(0),
      pLastBoundWeapon(0),
      spPenetrationDetectUtil(0),
      pLastIdlePlayed(0),
      pPerkData(0),
      LookAtLocation(NiPoint3::ZERO),
      fPursueTimer(0.0f),
      fFurnitureAngle(0.0f),
      fFurnitureEntryFootstepDeltaTarget(-1.0f),
      fPackageIdleTimer(-1.0f),
      fEquippedWeight(0.0f),
      fDesiredSpeed(0.0f),
      fAnimationSpeed(0.0f),
      fBleedoutTimer(0.0f),
      fBleedoutRate(0.0f),
      fBleedoutMaxHealth(0.0f),
      fMaxWardPower(-1.0f),
      fAnimGraphEventTimeout(0.0f),
      fTorchEvalTimer(0.0f),
      fAlphaMult(1.0f),
      fScriptRefractPower(0.0f),
      fSleepingTimer(0.0f),
      fDeferredKillTimer(0.0f),
      fKillMoveTimer(0.0f),
      fStaggerTimer(0.0f),
      fMountDismountSafetyTimer(-FLT_MAX),
      RangeWaypointIdleTimer(-FLT_MAX),
      iPackageIdleNumber(-1),
      iReservationSlot(-1),
      iCurrentFurnitureMarkerId(0xffffffff),
      iOccupiedFurnitureMarkerId(0xffffffff),
      uiNextExtraArrow3DUpdate(0),
      uiDeferredKill(0),
      uiFlareFlags(0),
      eUseItem(0),
      iAnimActionSuccess(2),
      usUpdate3DModel(0),
      ucWeaponCullCounter(2),
      eArchetypeChangeType(0),
      bAnimWeaponCull(false),
      bAimingTarget(false),
      bDoneClothesChange(false),
      bPickPackIdle(false),
      bDoneOnce(false),
      bRefreshFlareFlags(false),
      bPickPocketed(false),
      bSummonedCreature(false),
      bForceNextUpdate(false),
      bPlayedBeginIdles(false),
      bPlayedEndIdles(false),
      bQuickPlacement(false),
      bBeenAttacked(false),
      bAlwaysHit(false),
      bDoNoDamage(false),
      bSoulTrapped(false),
      bLookAt(false),
      bEating(false),
      bCalcLight(false),
      bPreventCombat(false),
      bDyingFromBleedout(false),
      bFleeing(false),
      bInstantGetOut(false),
      bHostileGuard(false),
      bStopIdleFailed(false),
      bKillQueued(false),
      bRagdollInstant(false),
      bScriptDeferredKill(false),
      bFurnitureEntryLeftFootFirst(false),
      bFurnitureAnimationPlayed(false),
      bQueuedInstantInteractionAnimation(false),
      bQueuedModifyInitialAnimationPose(false),
      bAvoidPlayer(true),
      bUsingPathingFaceTargetWhileTrackingOutOfRange(false)
{
    FUN_140e218b0(RunOncePackage.get());
    memset(pDamageRootNode, 0, sizeof(pDamageRootNode));
    memset(static_cast<void*>(fStanceHeightArray), 0, sizeof(fStanceHeightArray));

    const hkVector4f& unit = hkVector4f::getConstant<HK_QUADREAL_1>();
    if (!DAT_145ac79b8) {
        hknpConvexShape::BuildConfig shapeBuildConfig;
        shapeBuildConfig.m_buildFaces = true;
        shapeBuildConfig.m_buildMassProperties = false;
        DAT_145ac79b8.setAndDontIncrementRefCount(
            hknpConvexShape::createFromHalfExtents(unit, 0.01f, shapeBuildConfig));
    }
    hknpScaledConvexShape* shape = new hknpScaledConvexShape(DAT_145ac79b8, unit, hknpShape::DEFAULT_SCALE);
    hknpPhysicsSystemData* system = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = system->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 0x50008;
    body.m_flags.orWith(0x80100);
    body.m_shape = shape;
    body.m_materialId = static_cast<unsigned short>(system->m_materials.getSize());
    system->m_materials.expandOne().m_triggerType = 2;
    body.m_motionId = system->m_motionCinfos.getSize();
    hknpMotionCinfo& motion = system->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    system->m_referencedObjects.pushBack(shape);
    shape->removeReference();

    bhkPhysicsSystem* physics = new bhkPhysicsSystem(*system);
    system->removeReference();

    MemoryContextScope context(0x41);
    spPoseBound = new bhkNPCollisionObjectUnlinked(0, *physics);
}
}   // namespace f4m_140e83fb0
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
