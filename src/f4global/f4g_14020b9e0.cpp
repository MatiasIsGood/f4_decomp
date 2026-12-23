#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
extern const float DAT_142c66a48;
extern const float DAT_142c66a4c;
extern const float DAT_142c66a5c;
extern const float DAT_142c66a58;
#include <xmmintrin.h>
#include <math.h>
extern hkAabb DAT_1458dfe00;
static inline __m128 xmVec3Dot(__m128 V1, __m128 V2) {
    __m128 vDot = _mm_mul_ps(V1, V2);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
}
inline float workshopSquaredLength3(__m128 v) {
    return _mm_cvtss_f32(xmVec3Dot(v, v));
}
inline bool workshopBoundsValid() {
    return !DAT_1458dfe00.isEmpty();
}
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "Actor.h"
#include "NiTransform.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "Workshop_ContextData.h"
#include "hknpSolverInfo.h"
#include <intrin.h>

class AIProcess;
class ActorMagicCaster;
class ActorMover;
struct BGSDecalManager;
class BGSDialogueBranch;
struct BGSEncounterZone;
class BGSInventoryList;
class BGSKeyword;
struct BGSLightingTemplate;
struct BGSLocalizedString;
class BGSLocation;
struct BGSLocationRefType;
struct BGSMod__Template__Items;
struct BGSMusicType;
struct BGSNavmeshableObject;
class BGSPreviewTransform;
class BGSSoundTagComponent;
struct BGSTransform;
struct BGSWaterCollisionManager__AutoWater;
struct BSConnectPoint__Parent;
class BSFixedStringCS;
struct BSJobs__JobList;
struct BSModelDB__HandleListHead;
struct BSModelDB__HandleListHead__HandleList;
struct BSNavmeshMath__OrientedBoundingBox;
struct BSPerformanceTimer;
struct BSPointerHandle_Actor_BSUntypedPointerHandle_21_5___;
struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___;
struct BSResource__Entry_BSTSmartPointer_BSPrecomputedVisibility__CellVisibilityData_BSTSmartPointerIntrusiveRefCount__BSResource__EntryDBTraits_BSPrecomputedVisibility__BSVisDB__DBTraits_BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits_____CArgs_;
struct BSResource__RHandleType_BSResource__Entry_BSTSmartPointer_BSPrecomputedVisibility__CellVisibilityData_BSTSmartPointerIntrusiveRefCount__BSResource__EntryDBTraits_BSPrecomputedVisibility__BSVisDB__DBTraits_BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits_____CArgs__BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits___;
struct BSStringPool__Entry;
struct BSTArray_BGSDecalEmitter___BSTArrayHeapAllocator_;
struct BSTArray_BGSLocation__KEYWORD_DATA_BSTArrayHeapAllocator_;
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_;
struct BSTArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5____BSTArrayHeapAllocator_;
struct BSTArray_BSTArray_NiPointer_bhkNPCollisionObject__BSTArrayHeapAllocator__BSTArrayHeapAllocator_;
struct BSTArray_BSTEventSink_ActorCPMEvent____BSTArrayHeapAllocator_;
struct BSTArray_BSTEventSink_ActorValueEvents__ActorValueChangedEvent____BSTArrayHeapAllocator_;
struct BSTArray_BSTEventSink_MovementMessageUpdateRequestImmediate____BSTArrayHeapAllocator_;
struct BSTArray_BSTEventSink_PerkValueEvents__PerkEntryUpdatedEvent____BSTArrayHeapAllocator_;
struct BSTArray_BSTEventSink_PerkValueEvents__PerkValueChangedEvent____BSTArrayHeapAllocator_;
struct BSTArray_BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount__BSTArrayHeapAllocator_;
struct BSTArray_BSTTuple_BGSLocationRefType___unsigned_int__BSTArrayHeapAllocator_;
struct BSTArray_BSTTuple_unsigned_int_Modifiers__BSTArrayHeapAllocator_;
struct BSTArray_BSTTuple_unsigned_int_float__BSTArrayHeapAllocator_;
struct BSTArray_DynamicNavmesh__OperationRecord_BSTArrayHeapAllocator_;
struct BSTArray_DynamicNavmesh__PrecutActivationRecord_BSTArrayHeapAllocator_;
struct BSTArray_NiPointer_BGSDecalNode__BSTArrayHeapAllocator_;
struct BSTArray_NiPointer_BSNavmeshObstacleData__BSTArrayHeapAllocator_;
struct BSTArray_NiPointer_BSTempEffect__BSTArrayHeapAllocator_;
struct BSTArray_NiPointer_TESObjectREFR__BSTArrayHeapAllocator_;
struct BSTArray_ObstacleTaskData___BSTArrayHeapAllocator_;
struct BSTArray_PowerUtils__GridSaveLoadData_BSTArrayHeapAllocator_;
struct BSTArray_PowerUtils__PowerGrid___BSTArrayHeapAllocator_;
struct BSTArray_SpecialRefData_BSTArrayHeapAllocator_;
struct BSTArray_TESObjectREFR___BSTArrayHeapAllocator_;
struct BSTArray_UniqueNPCData_BSTArrayHeapAllocator_;
struct BSTArray_Workshop__DeletedItemInfo___BSTArrayHeapAllocator_;
struct BSTArray_bhkCharProxyController___BSTArrayHeapAllocator_;
struct BSTArray_bhkCharProxyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_;
struct BSTArray_bhkCharRigidBodyController___BSTArrayHeapAllocator_;
struct BSTArray_bhkCharRigidBodyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_;
struct BSTArray_bhkIWorldStepListener___BSTArrayHeapAllocator_;
struct BSTArray_bhkNPCollisionObject___BSTArrayHeapAllocator_;
struct BSTArray_bhkNPCollisionObject_const___BSTArrayHeapAllocator_;
struct BSTArray_hknpShape___BSTArrayHeapAllocator_;
struct BSTArray_unsigned_int_BSTArrayHeapAllocator_;
struct BSTCommonStaticMessageQueue_BGSDecalManager__PendingSkinnedDecal_128_;
struct BSTHashMap_bhkCharProxyController___unsigned_int_BSTDefaultScatterTable_;
struct BSTHashMap_bhkCharRigidBodyController___unsigned_int_BSTDefaultScatterTable_;
struct BSTHashMap_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTDefaultScatterTable_;
struct BSTHashMap_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTDefaultScatterTable_;
struct BSTHashMap_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTDefaultScatterTable_;
struct BSTHashMap_unsigned_int_ObstacleTaskData___BSTDefaultScatterTable_;
struct BSTLocklessQueue__ObjMultiProdCons_BGSDecalManager__PendingSkinnedDecal_128_0_;
struct BSTObjectArenaScrapAllocBase;
struct BSTScatterTableEntry_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSetKeyValuePolicy_;
struct BSTScatterTableEntry_bhkCharProxyController___unsigned_int_BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_bhkCharRigidBodyController___unsigned_int_BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_bhkNPCollisionObject_const___bhkNPCollisionObject_const___BSTSetKeyValuePolicy_;
struct BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_;
struct BSTScatterTableEntry_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_unsigned_int_ObstacleTaskData___BSTScatterTableDefaultKVStorage_;
struct BSTScatterTableEntry_unsigned_int_unsigned_int_BSTSetKeyValuePolicy_;
struct BSTSet_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTScatterTableDefaultHashPolicy_;
struct BSTSet_bhkNPCollisionObject_const___BSTScatterTableDefaultHashPolicy_;
struct BSTSet_hknpBodyId_BSTScatterTableDefaultHashPolicy_;
struct BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_;
struct BSTSmallArrayHeapAllocatorCore;
union BSTSmallArrayHeapAllocatorCore___unnamed_type_Buffer_;
union BSTSmallArrayHeapAllocator_8____unnamed_type_ExtendedBuffer_;
struct BSTSmallArray_SpellItem___1_;
struct BSTSmartPointer_BGSWaterCollisionManager__AutoWater_BSTSmartPointerIntrusiveRefCount_;
struct BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount_;
struct BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount_;
struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_;
struct BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiveRefCount_;
struct BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_;
struct BSTaskJobber;
struct BSTaskJobber__Task;
struct BaseExtraList;
class BipedAnim;
struct CastPowerItem;
class CombatController;
struct DynamicNavmesh;
struct DynamicNavmesh__BuildThread;
class ExtraDataList;
struct LOADED_CELL_DATA;
struct LOADED_REF_DATA;
class MagicItem;
struct MagicTarget__SpellDispelData;
class MovementControllerNPC;
struct NavMesh;
struct NavMeshArray;
struct NavMeshObstacleManager;
struct NiAVObject;
struct NiBound;
struct NiCollisionObject;
struct NiExtraDataContainer;
struct NiNPShortPoint3;
struct NiNode;
struct NiPoint4__NiPoint4Struct;
struct NiPointer_NiAVObject_;
struct NiPointer_NiCollisionObject_;
struct NiPointer_NiTimeController_;
struct NiPointer_QueuedPromoteLocationReferencesTask_;
struct NiPointer_TESObjectREFR_;
struct NiTFlags_unsigned___int64_NiAVObject_;
struct NiTFlags_unsigned_int_Actor_;
struct NiTimeController;
struct OverrideData;
class Perks;
struct PowerUtils__PowerGrid;
struct QueuedPromoteLocationReferencesTask;
struct ScrapHeap;
class TESBoundObject;
struct TESBoundObject__BOUND_DATA;
class TESFaction;
class TESFileArray;
class TESObjectCELL;
struct TESObjectLAND;
class TESPackage;
class TESRace;
struct TESWaterForm;
class TESWorldSpace;
struct Workshop__ExtraData;
struct Workshop__ItemGrabbedEvent;
struct Workshop__ItemMovedEvent;
struct Workshop__PlacementItemData;
typedef Workshop::ContextData Workshop__ContextData;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct bhkCharProxyManager;
struct bhkCharRigidBodyManager;
struct bhkTrapListener;
struct bhkWorld;
struct hclBSWorld;
struct hkAabb16;
struct hkArray_hkAabb16_hkContainerHeapAllocator_;
struct hkArray_hkStringPtr_hkContainerHeapAllocator_;
struct hkArray_hknpBodyId_hkContainerHeapAllocator_;
struct hkArray_hknpBodyManager__ScheduledBodyChange_hkContainerHeapAllocator_;
struct hkArray_hknpBody_hkContainerHeapAllocator_;
struct hkArray_hknpMotionManager__CellData_hkContainerHeapAllocator_;
struct hkArray_hknpMotion_hkContainerHeapAllocator_;
struct hkArray_hknpShapeManager__MutableShapeInfo___hkContainerHeapAllocator_;
struct hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_;
struct hkArray_hknpSolverVelocity_hkContainerHeapAllocator_;
struct hkArray_unsigned_char_hkContainerHeapAllocator_;
struct hkArray_unsigned_int_hkContainerHeapAllocator_;
struct hkBitField;
struct hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator___;
struct hkBlockStreamAllocator;
struct hkBlockStreamBase__Stream;
struct hkBlockStream_char_;
class hkCriticalSection;
struct hkEnum_enum_hknpWorldCinfo__LeavingBroadPhaseBehavior_unsigned_char_;
struct hkEnum_enum_hknpWorldCinfo__SimulationType_unsigned_char_;
struct hkEnum_enum_hknpWorld__SimulationStage_unsigned_int_;
struct hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_;
struct hkInplaceArrayAligned16_hkBlockStreamBase__Block___24_hkContainerHeapAllocator_;
struct hkIntSpaceUtil;
struct hkMapBase_unsigned_short_hknpBodyManager__PropertyBuffer___hkMapOperations_unsigned_short_____Pair;
struct hkMap_unsigned_short_hknpBodyManager__PropertyBuffer___hkMapOperations_unsigned_short__hkContainerHeapAllocator_;
struct hkMultiMap_unsigned_int_unsigned_int_hkMultiMapOperations_unsigned_int__hkContainerHeapAllocator_;
struct hkMultiMap_unsigned_int_unsigned_int_hkMultiMapOperations_unsigned_int__hkContainerHeapAllocator___Pair;
struct hkPrimaryCommandDispatcher;
struct hkPtrAndInt_hkSlot_unsigned_int_3_;
struct hkRefPtr_hclBSWorld_;
struct hkRefPtr_hkBlockStreamAllocator_;
struct hkRefPtr_hkReferencedObject_;
struct hkRefPtr_hkSecondaryCommandDispatcher_;
struct hkRefPtr_hkTaskQueue_;
struct hkRefPtr_hkbnpPhysicsInterface_;
struct hkRefPtr_hknpBSWorld_;
struct hkRefPtr_hknpBodyQualityLibrary_;
struct hkRefPtr_hknpEventDispatcher_;
struct hkRefPtr_hknpInternalCommandProcessor_;
struct hkRefPtr_hknpMaterialLibrary_;
struct hkRefPtr_hknpMotionPropertiesLibrary_;
struct hkRefPtr_hknpShapeTagCodec_;
class hkReferencedObject;
struct hkSecondaryCommandDispatcher;
class hkStringPtr;
struct hkTaskQueue;
struct hkbnpPhysicsInterface;
struct hknpActionManager;
struct hknpBSWorld;
struct hknpBody;
struct hknpBodyId;
struct hknpBodyManager;
struct hknpBodyManager__ScheduledBodyChange;
struct hknpBodyQualityLibrary;
struct hknpBroadPhase;
struct hknpCollisionCacheManager;
struct hknpCollisionDispatcher;
struct hknpCollisionQueryDispatcherBase;
struct hknpConstraint;
struct hknpConstraintAtomSolver;
struct hknpConstraintManager;
struct hknpContactConstraintSolver;
struct hknpDeactivationManager;
struct hknpEventDispatcher;
struct hknpInternalCommandProcessor;
struct hknpMaterialLibrary;
struct hknpModifierManager;
struct hknpMotion;
struct hknpMotionId;
struct hknpMotionManager;
struct hknpMotionManager__CellData;
struct hknpMotionPropertiesLibrary;
struct hknpNullShapeTagCodec;
struct hknpPostCollideTask;
struct hknpPostSolveTask;
struct hknpShapeManager;
struct hknpShapeManager__MutableShapeInfo;
struct hknpShapeTagCodec;
struct hknpSimulation;
struct hknpSimulationContext;
struct hknpSolverSumVelocity;
struct hknpSolverVelocity;
struct hknpSpaceSplitter;
struct hknpThreadSafetyCheck;
struct hknpThreadSafetyCheck__State;
struct hknpWorld;
struct hknpWorldSignals;
struct hknpWorldSignals__BodyAddedSignal;
struct hknpWorldSignals__BodyAttachToCompoundSignal;
struct hknpWorldSignals__BodyBufferChangedSignal;
struct hknpWorldSignals__BodyBufferFullSignal;
struct hknpWorldSignals__BodyChangedSignal;
struct hknpWorldSignals__BodyCreatedSignal;
struct hknpWorldSignals__BodyDestroyedSignal;
struct hknpWorldSignals__BodyDetachToCompoundSignal;
struct hknpWorldSignals__BodyRemovedSignal;
struct hknpWorldSignals__BodyShapeSetSignal;
struct hknpWorldSignals__BodySwitchStaticDynamicSignal;
struct hknpWorldSignals__ConstraintBufferChangedSignal;
struct hknpWorldSignals__ConstraintBufferFullSignal;
struct hknpWorldSignals__ConstraintCreatedSignal;
struct hknpWorldSignals__ConstraintDestroyedSignal;
struct hknpWorldSignals__ConstraintDisabledSignal;
struct hknpWorldSignals__ConstraintEnabledSignal;
struct hknpWorldSignals__ImmediateConstraintAddedSignal;
struct hknpWorldSignals__MotionBufferChangedSignal;
struct hknpWorldSignals__MotionBufferFullSignal;
struct hknpWorldSignals__MotionCreatedSignal;
struct hknpWorldSignals__MotionDestroyedSignal;
struct hknpWorldSignals__PostCollideSignal;
struct hknpWorldSignals__PostSolveSignal;
struct hknpWorldSignals__PreCollideSignal;
struct hknpWorldSignals__PreSolveSignal;
struct hknpWorldSignals__StaticBodyMovedSignal;
struct hknpWorldSignals__WorldDestroyedSignal;
struct hknpWorldSignals__WorldShiftedSignal;

struct BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_ {
    ExtraDataList *pPtr;
};
static_assert(sizeof(NiPoint3) == 12, "size of NiPoint3");
static_assert(offsetof(NiPoint3, x) == 0, "x offset");
static_assert(offsetof(NiPoint3, y) == 4, "y offset");
static_assert(offsetof(NiPoint3, z) == 8, "z offset");
struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___ {
    uint32_t iBits;
};
static_assert(sizeof(BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___) == 4, "size of BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___");
struct BSTCommonStaticMessageQueue_BGSDecalManager__PendingSkinnedDecal_128_ {
    uint8_t pad_0[128];
    char QueueBuffer[8192];
    BSTLocklessQueue__ObjMultiProdCons_BGSDecalManager__PendingSkinnedDecal_128_0_ *pLLQueue;
    uint8_t pad_2088[120];
};
struct BSTArray_BGSDecalEmitter___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_NiPointer_BGSDecalNode__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_NiPointer_BSTempEffect__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BGSDecalManager {
    uint8_t pad_0[4];
    uint32_t uiDecalsThisFrame;
    uint32_t uiSkinnedDecalsThisFrame;
    uint32_t uiDecalCount;
    uint32_t uiSkinnedDecalCount;
    uint8_t pad_14[108];
    BSTCommonStaticMessageQueue_BGSDecalManager__PendingSkinnedDecal_128_ PendingSkinnedDecalAttachQueue;
    BSTArray_BGSDecalEmitter___BSTArrayHeapAllocator_ DecalEmitterA;
    BSTArray_NiPointer_BGSDecalNode__BSTArrayHeapAllocator_ DecalNodeA;
    uint32_t uiDecalNodeARemoveIter;
    uint8_t pad_21b4[4];
    BSTArray_NiPointer_BSTempEffect__BSTArrayHeapAllocator_ kDecalA;
    uint32_t uiNextDecalWriteIdx;
    uint8_t pad_21d4[4];
    BSTArray_NiPointer_BSTempEffect__BSTArrayHeapAllocator_ kPermanentDecalA;
    uint32_t uiDynamicObjects[63];
    uint8_t pad_22ec[20];
};
static_assert(sizeof(BGSDecalManager) == 8960, "size of BGSDecalManager");
class BGSKeyword {
public:
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    BSFixedString cFormEditorID;
};
static_assert(sizeof(BGSKeyword) == 40, "size of BGSKeyword");
static_assert(offsetof(BGSKeyword, iFormID) == 20, "iFormID offset");
static_assert(offsetof(BGSKeyword, cFormType) == 26, "cFormType offset");
class BSFixedStringCS {
public:
    BSStringPool__Entry *pData;
};
struct BGSLocalizedString {
    BSFixedStringCS StringData;
};
struct BSTArray_SpecialRefData_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_UniqueNPCData_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_unsigned_int_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_BSTTuple_BGSLocationRefType___unsigned_int__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct NiPointer_QueuedPromoteLocationReferencesTask_ {
    QueuedPromoteLocationReferencesTask *m_pObject;
};
struct BSTArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5____BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_BGSLocation__KEYWORD_DATA_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
class BGSLocation {
public:
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[13];
    BGSLocalizedString strFullName;
    uint8_t pad_30[16];
    BGSKeyword **pKeywordsA;
    uint32_t uiNumKeywords;
    uint8_t pad_4c[4];
    BGSLocation *pParentLoc;
    TESFaction *pUnreportedCrimeFaction;
    BGSMusicType *pMusicType;
    BGSEncounterZone *pZone;
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___ hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___ hHorseLocMarker;
    BSTArray_SpecialRefData_BSTArrayHeapAllocator_ SpecialRefsA;
    BSTArray_UniqueNPCData_BSTArrayHeapAllocator_ UniqueNPCsA;
    OverrideData *pOverrideData;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ NewUnloadedRefsA;
    BSTArray_BSTTuple_BGSLocationRefType___unsigned_int__BSTArrayHeapAllocator_ NewSpecialRefsA;
    NiPointer_QueuedPromoteLocationReferencesTask_ spPromoteRefsTask;
    BSTArray_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5____BSTArrayHeapAllocator_ PromotedRefsArray;
    int32_t iLoadedCount;
    uint32_t uiFileOffset;
    BSTArray_BGSLocation__KEYWORD_DATA_BSTArrayHeapAllocator_ KeywordDataA;
    BSSpinLock LocLoadedLock;
    uint32_t uiLastChecked;
    bool bCleared;
    bool bEverCleared;
    uint8_t pad_136[2];
    BSReadWriteLock kLocker;
};
static_assert(sizeof(BGSLocation) == 320, "size of BGSLocation");
static_assert(offsetof(BGSLocation, iFormID) == 20, "iFormID offset");
static_assert(offsetof(BGSLocation, cFormType) == 26, "cFormType offset");
struct BGSLocationRefType {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    BSFixedString cFormEditorID;
};
static_assert(sizeof(BGSLocationRefType) == 40, "size of BGSLocationRefType");
static_assert(offsetof(BGSLocationRefType, iFormID) == 20, "iFormID offset");
static_assert(offsetof(BGSLocationRefType, cFormType) == 26, "cFormType offset");
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BGSMod__Template__Items {
    uint8_t pad_0[8];
    BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ ItemA;
};
struct BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ {
    NavMesh *pPtr;
};
struct BGSNavmeshableObject {
    BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ spEmbeddedNavmesh;
};
static_assert(sizeof(BGSNavmeshableObject) == 8, "size of BGSNavmeshableObject");
class BGSPreviewTransform {
public:
    uint8_t pad_0[8];
    BGSTransform *pTransform;
};
class BGSSoundTagComponent {
public:
    uint8_t pad_0[8];
};
struct BSModelDB__HandleListHead {
    BSModelDB__HandleListHead__HandleList *pHead;
};
struct __declspec(align(16)) LocalNiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    LocalNiTransform() : m_fScale(1.0f) {}
    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128 &v) { _mm_store_ps(&m_Translate.x, v); }
    LocalNiTransform(const LocalNiTransform &o) : m_Rotate(o.m_Rotate), m_fScale(1.0f) {
        SetTranslateScale(o.QTranslateScale());
    }

};
struct __declspec(align(16)) BSNavmeshMath__OrientedBoundingBox {
    LocalNiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
};
static_assert(sizeof(BSNavmeshMath__OrientedBoundingBox) == 96, "size of BSNavmeshMath__OrientedBoundingBox");
static_assert(offsetof(BSNavmeshMath__OrientedBoundingBox, Transform) == 0, "Transform offset");
static_assert(offsetof(BSNavmeshMath__OrientedBoundingBox, MinLocalPos) == 64, "MinLocalPos offset");
static_assert(offsetof(BSNavmeshMath__OrientedBoundingBox, MaxLocalPos) == 76, "MaxLocalPos offset");
struct BSPerformanceTimer {
    uint8_t pad_0[1];
};
struct BSResource__RHandleType_BSResource__Entry_BSTSmartPointer_BSPrecomputedVisibility__CellVisibilityData_BSTSmartPointerIntrusiveRefCount__BSResource__EntryDBTraits_BSPrecomputedVisibility__BSVisDB__DBTraits_BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits_____CArgs__BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits___ {
    BSResource__Entry_BSTSmartPointer_BSPrecomputedVisibility__CellVisibilityData_BSTSmartPointerIntrusiveRefCount__BSResource__EntryDBTraits_BSPrecomputedVisibility__BSVisDB__DBTraits_BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits_____CArgs_ *pEntry;
};
struct BSTArray_BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_DynamicNavmesh__OperationRecord_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_DynamicNavmesh__PrecutActivationRecord_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_NiPointer_BSNavmeshObstacleData__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_NiPointer_TESObjectREFR__BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_ObstacleTaskData___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_PowerUtils__GridSaveLoadData_BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_PowerUtils__PowerGrid___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_TESObjectREFR___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_Workshop__DeletedItemInfo___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkCharProxyController___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkCharProxyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_ {
    void *pBuffer;
    uint32_t iAllocSize;
    uint8_t pad_c[4];
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkCharRigidBodyController___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkCharRigidBodyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_ {
    void *pBuffer;
    uint32_t iAllocSize;
    uint8_t pad_c[4];
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkIWorldStepListener___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkNPCollisionObject___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_bhkNPCollisionObject_const___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTArray_hknpShape___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
struct BSTHashMap_bhkCharProxyController___unsigned_int_BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_bhkCharProxyController___unsigned_int_BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_bhkCharProxyController___unsigned_int_BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTHashMap_bhkCharRigidBodyController___unsigned_int_BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_bhkCharRigidBodyController___unsigned_int_BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_bhkCharRigidBodyController___unsigned_int_BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTHashMap_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTHashMap_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTHashMap_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTHashMap_unsigned_int_ObstacleTaskData___BSTDefaultScatterTable_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_ObstacleTaskData___BSTScatterTableDefaultKVStorage_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_unsigned_int_ObstacleTaskData___BSTScatterTableDefaultKVStorage_ *pTable;
};
struct BSTObjectArenaScrapAllocBase {
    ScrapHeap *pScrapHeap;
};
static_assert(sizeof(BSTObjectArenaScrapAllocBase) == 8, "size of BSTObjectArenaScrapAllocBase");
struct BSTSet_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTScatterTableDefaultHashPolicy_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSetKeyValuePolicy_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTSetKeyValuePolicy_ *pTable;
};
struct BSTSet_bhkNPCollisionObject_const___BSTScatterTableDefaultHashPolicy_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_bhkNPCollisionObject_const___bhkNPCollisionObject_const___BSTSetKeyValuePolicy_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_bhkNPCollisionObject_const___bhkNPCollisionObject_const___BSTSetKeyValuePolicy_ *pTable;
};
struct BSTSet_hknpBodyId_BSTScatterTableDefaultHashPolicy_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_ *pTable;
};
struct BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_ {
    uint8_t pad_0[12];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_unsigned_int_BSTSetKeyValuePolicy_ *pTerminator;
    uint8_t pad_20[8];
    BSTScatterTableEntry_unsigned_int_unsigned_int_BSTSetKeyValuePolicy_ *pTable;
};
struct BSTSmartPointer_BGSWaterCollisionManager__AutoWater_BSTSmartPointerIntrusiveRefCount_ {
    BGSWaterCollisionManager__AutoWater *pPtr;
};
struct BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount_ {
    BSConnectPoint__Parent *pPtr;
};
struct BSTaskJobber {
    uint8_t pad_0[8];
    BSJobs__JobList *pJobListA[2];
    BSTaskJobber__Task **pJobListAddingHeads;
    void ***ppJobListAddingTails;
    BSTaskJobber__Task *pYieldingTaskHead;
    BSTaskJobber__Task **ppYieldingTaskTail;
    uint32_t uiMaxJobs;
    uint32_t uiWhichJoblistAdding;
    uint32_t uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;
    uint8_t pad_51[7];
};
struct BaseExtraList {
    BSExtraData *pHead;
    BSExtraData **ppTail;
    uint8_t *pFlags;
};
static_assert(sizeof(BaseExtraList) == 24, "size of BaseExtraList");
struct DynamicNavmesh {
    uint8_t pad_0[8];
    BSTArray_DynamicNavmesh__PrecutActivationRecord_BSTArrayHeapAllocator_ PrecutTogglesA;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ NewNavmeshesToPrecutA;
    BSTSet_unsigned_int_BSTScatterTableDefaultHashPolicy_ ActivePrecutIDsA;
    BSTArray_DynamicNavmesh__OperationRecord_BSTArrayHeapAllocator_ OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    DynamicNavmesh__BuildThread *pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
    uint8_t pad_9e[2];
};
static_assert(sizeof(DynamicNavmesh) == 160, "size of DynamicNavmesh");
struct PowerLinkVisitor;
struct StackedTransformVisitor;
struct RevertCaptureVisitor;
class ExtraDataList {
public:
    void FUN_140227a60(const PowerLinkVisitor &);
    bool FUN_140098530(uint32_t) const;
    void FUN_140225d00(const StackedTransformVisitor &, BGSKeyword *) const;
    void FUN_140225c30(const RevertCaptureVisitor &, BGSKeyword *) const;
    void FUN_140225ea0(const void *, BGSKeyword *) const;
    uint32_t uiRefCount;
    uint8_t pad_4[4];
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};
static_assert(sizeof(ExtraDataList) == 40, "size of ExtraDataList");
static_assert(offsetof(ExtraDataList, ExtraData) == 8, "ExtraData offset");
static_assert(offsetof(ExtraDataList, ExtraRWLock) == 32, "ExtraRWLock offset");
struct NiPointer_NiAVObject_ {
    NiAVObject *m_pObject;
};
struct LOADED_REF_DATA {
    BSModelDB__HandleListHead HandleList;
    NiPointer_NiAVObject_ m_spData3D;
    TESWaterForm *pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
    int16_t iUnderwaterCount;
    uint8_t pad_24[4];
};
static_assert(sizeof(LOADED_REF_DATA) == 40, "size of LOADED_REF_DATA");
struct NavMeshObstacleManager {
    uint8_t pad_0[1];
    bool bUpdateAllObstacles;
    uint8_t pad_2[6];
    BSTHashMap_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTDefaultScatterTable_ FormIDMap;
    BSTArray_TESObjectREFR___BSTArrayHeapAllocator_ QueuedRefsToAddA;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ QueuedRefsToRemoveA;
    BSTArray_NiPointer_BSNavmeshObstacleData__BSTArrayHeapAllocator_ ObstaclesUpdateA;
    BSTArray_bhkNPCollisionObject_const___BSTArrayHeapAllocator_ ObstaclesToAddToUpdateA;
    BSTArray_bhkNPCollisionObject_const___BSTArrayHeapAllocator_ ObstaclesToRemoveFromUpdateA;
    BSTHashMap_bhkNPCollisionObject_const___NiPointer_BSNavmeshObstacleData__BSTDefaultScatterTable_ ColObjToObstacleMap;
    BSTSet_bhkNPCollisionObject_const___BSTScatterTableDefaultHashPolicy_ RemoveSignalSet;
    BSTSet_bhkNPCollisionObject_const___BSTScatterTableDefaultHashPolicy_ LostCollisionObjectSet;
    BSTArray_TESObjectREFR___BSTArrayHeapAllocator_ QueuedClosedDoorA;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ QueuedOpenDoorA;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ QueuedRemovedDoorA;
    BSTHashMap_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTDefaultScatterTable_ OpenDoorMap;
    BSTHashMap_unsigned_int_NiPointer_BSNavmeshReferenceObstacleArray__BSTDefaultScatterTable_ ClosedDoorMap;
    BSTaskJobber ObstacleTaskletJobber;
    BSTHashMap_unsigned_int_ObstacleTaskData___BSTDefaultScatterTable_ CurrentNavMeshTaskMap;
    BSTArray_ObstacleTaskData___BSTArrayHeapAllocator_ BackgroundTasks;
    BSTArray_ObstacleTaskData___BSTArrayHeapAllocator_ ProcessedTasks;
    BSSpinLock ProcessedTaskLock;
    uint32_t eState;
    bool bRequestedPathManagerPause;
    uint8_t pad_2ad[3];
    float fTimeToNextSwap;
    BSPerformanceTimer MainThreadPerformaceTimer;
    BSPerformanceTimer TaskletsPerformaceTimer;
    uint8_t pad_2b6[2];
};
static_assert(sizeof(NavMeshObstacleManager) == 696, "size of NavMeshObstacleManager");
struct NiPointer_NiTimeController_ {
    NiTimeController *m_pObject;
};
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};
struct NiPointer_NiCollisionObject_ {
    NiCollisionObject *m_pObject;
};
struct NiTFlags_unsigned___int64_NiAVObject_ {
    uint64_t Flags;
};
struct NiAVObject {
    uint8_t pad_0[8];
    uint32_t m_uiRefCount;
    uint8_t pad_c[4];
    BSFixedString m_kName;
    NiPointer_NiTimeController_ m_spControllers;
    NiExtraDataContainer *pExtra;
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer_NiCollisionObject_ m_spCollisionObject;
    NiTFlags_unsigned___int64_NiAVObject_ m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};
static_assert(sizeof(NiAVObject) == 288, "size of NiAVObject");
static_assert(offsetof(NiAVObject, m_uiRefCount) == 8, "m_uiRefCount offset");
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};
struct NiPointer_TESObjectREFR_ {
    TESObjectREFR *m_pObject;
};
struct PowerUtils__PowerGrid {
    BSTHashMap_unsigned_int_BSTSet_PowerUtils__GridConnection_BSTScatterTableDefaultHashPolicy____BSTDefaultScatterTable_ AdjacencyMap;
    BSTArray_PowerUtils__GridSaveLoadData_BSTArrayHeapAllocator_ LoadGameDataA;
    uint32_t LoadElement;
    uint8_t pad_4c[4];
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};
static_assert(sizeof(PowerUtils__PowerGrid) == 112, "size of PowerUtils__PowerGrid");
struct TESBoundObject__BOUND_DATA {
    NiNPShortPoint3 BoundMin;
    NiNPShortPoint3 BoundMax;
};
class TESBoundObject {
public:
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    TESBoundObject__BOUND_DATA BoundData;
    uint8_t pad_2c[4];
    BGSMod__Template__Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};
static_assert(sizeof(TESBoundObject) == 104, "size of TESBoundObject");
static_assert(offsetof(TESBoundObject, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESBoundObject, cFormType) == 26, "cFormType offset");
class TESObjectCELL {
public:
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[13];
    BGSLocalizedString strFullName;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    uint8_t pad_47[1];
    BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_ spExtraList;
    void *pCellData;
    TESObjectLAND *pCellLand;
    float fWaterHeight;
    uint8_t pad_64[4];
    NavMeshArray *pNavMeshes;
    BSTArray_NiPointer_TESObjectREFR__BSTArrayHeapAllocator_ ReferencesA;
    BSTSmartPointer_BGSWaterCollisionManager__AutoWater_BSTSmartPointerIntrusiveRefCount_ spAutoWater;
    BSTSet_BSTSmartPointer_BGSWaterCollisionManager__BGSWaterUpdateI_BSTSmartPointerIntrusiveRefCount__BSTScatterTableDefaultHashPolicy_ WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;
    LOADED_CELL_DATA *pLoadedData;
    BGSLightingTemplate *pLightingTemplate;
    BSResource__RHandleType_BSResource__Entry_BSTSmartPointer_BSPrecomputedVisibility__CellVisibilityData_BSTSmartPointerIntrusiveRefCount__BSResource__EntryDBTraits_BSPrecomputedVisibility__BSVisDB__DBTraits_BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits_____CArgs__BSResource__EntryDB_BSPrecomputedVisibility__BSVisDB__DBTraits___ hVisibilityData;
    bhkWorld *FUN_1403b49a0();
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};
static_assert(sizeof(TESObjectCELL) == 240, "size of TESObjectCELL");
static_assert(offsetof(TESObjectCELL, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESObjectCELL, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESObjectCELL, spExtraList) == 72, "spExtraList offset");
static_assert(offsetof(TESObjectCELL, pLoadedData) == 208, "pLoadedData offset");
struct PlayerCharacter {
    uint8_t pad_0[0xb1c];
    uint32_t hActorDoingPlayerCommand;
};
struct NavMeshHashEntry {
    uint32_t key;
    uint32_t pad;
    NavMeshHashEntry *next;
};
struct Workshop__ExtraData {
    uint8_t pad_0[8];
    BSExtraData *pNext;
    uint16_t usFlags;
    uint8_t cEtype;
    uint8_t pad_13[5];
    PowerUtils__PowerGrid *pCurrentPowerGrid;
    BSTArray_PowerUtils__PowerGrid___BSTArrayHeapAllocator_ PowerGridA;
    BSTArray_Workshop__DeletedItemInfo___BSTArrayHeapAllocator_ DeletedItemA;
    int32_t PowerRating;
    bool OffGridItems;
    uint8_t pad_55[3];
};
static_assert(sizeof(Workshop__ExtraData) == 88, "size of Workshop__ExtraData");
static_assert(offsetof(Workshop__ExtraData, pNext) == 8, "pNext offset");
struct Workshop__ItemGrabbedEvent {
    NiPointer_TESObjectREFR_ spWorkshop;
    NiPointer_TESObjectREFR_ spGrabbedItem;
};
static_assert(sizeof(Workshop__ItemGrabbedEvent) == 16, "size of Workshop__ItemGrabbedEvent");
static_assert(offsetof(Workshop__ItemGrabbedEvent, spWorkshop) == 0, "spWorkshop offset");
static_assert(offsetof(Workshop__ItemGrabbedEvent, spGrabbedItem) == 8, "spGrabbedItem offset");
struct Workshop__ItemMovedEvent {
    NiPointer_TESObjectREFR_ spWorkshop;
    NiPointer_TESObjectREFR_ spMovedItem;
};
static_assert(sizeof(Workshop__ItemMovedEvent) == 16, "size of Workshop__ItemMovedEvent");
static_assert(offsetof(Workshop__ItemMovedEvent, spWorkshop) == 0, "spWorkshop offset");
static_assert(offsetof(Workshop__ItemMovedEvent, spMovedItem) == 8, "spMovedItem offset");
struct Workshop__PlacementItemData {
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___ hPlacementItem;
    uint8_t pad_4[4];
    BSTArray_hknpShape___BSTArrayHeapAllocator_ DropProxyA;
    BSTArray_bhkNPCollisionObject___BSTArrayHeapAllocator_ BodyA;
    BSTArray_BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount__BSTArrayHeapAllocator_ SnapPointsA;
    BSTSmartPointer_BSConnectPoint__Parent_BSTSmartPointerIntrusiveRefCount_ spRecenterPoint;
    uint8_t pad_58[8];
    hkAabb DropProxyExtents;
    float SinkDepth;
    float ZOffset;
    float IntersectTolerance;
    float SnapPointQueryRadius;
    float ForwardCastZRot;
    float XYBoundOverride;
    float XBoundMinOverride;
    float XBoundMaxOverride;
    float YBoundMinOverride;
    float YBoundMaxOverride;
    float ZBoundMinOverride;
    float ZBoundMaxOverride;
    uint32_t DropProxyIndex;
    bool AnythingIsGround;
    bool ClampUp;
    bool ForwardCast;
    bool Recenter;
    bool IgnoreSimpleIntersection;
    bool AllowUnsupportedStacking;
    bool IsSet;
    bool MustSnap;
    bool StacksWhenSnapped;
    uint8_t pad_bd[3];
};
static_assert(sizeof(Workshop__PlacementItemData) == 192, "size of Workshop__PlacementItemData");
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG *DebugInfo;
    int32_t LockCount;
    int32_t RecursionCount;
    void *OwningThread;
    void *LockSemaphore;
    uint64_t SpinCount;
};
struct bhkCharProxyManager {
    uint8_t pad_0[8];
    BSTArray_BSTArray_NiPointer_bhkNPCollisionObject__BSTArrayHeapAllocator__BSTArrayHeapAllocator_ *pDeferredReleaseColObjs;
    BSTArray_bhkCharProxyController___BSTArrayHeapAllocator_ ProxyControllersA;
    BSTHashMap_bhkCharProxyController___unsigned_int_BSTDefaultScatterTable_ mProxyControllerIndex;
    BSTArray_bhkCharProxyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_ DeferredCommandsA;
};
struct bhkCharRigidBodyManager {
    uint8_t pad_0[8];
    BSTArray_BSTArray_NiPointer_bhkNPCollisionObject__BSTArrayHeapAllocator__BSTArrayHeapAllocator_ *pDeferredReleaseColObjs;
    BSTArray_bhkCharRigidBodyController___BSTArrayHeapAllocator_ RigidBodyControllersA;
    BSTHashMap_bhkCharRigidBodyController___unsigned_int_BSTDefaultScatterTable_ mRigidBodyControllerIndex;
    BSTArray_bhkCharRigidBodyManager__ThreadLocalCharRBDeferredCmds_BSTAlignedHeapArrayAllocator_16___Allocator_ DeferredCommandsA;
};
struct hkRefPtr_hkTaskQueue_ {
    hkTaskQueue *m_pntr;
};
struct hkRefPtr_hkbnpPhysicsInterface_ {
    hkbnpPhysicsInterface *m_pntr;
};
struct hkRefPtr_hknpBSWorld_ {
    hknpBSWorld *m_pntr;
};
struct hkRefPtr_hclBSWorld_ {
    hclBSWorld *m_pntr;
};
struct bhkWorld {
    uint8_t pad_0[8];
    uint32_t m_uiRefCount;
    uint8_t pad_c[4];
    hkRefPtr_hkTaskQueue_ spTaskQueue;
    BSTArray_bhkIWorldStepListener___BSTArrayHeapAllocator_ StepListenerA;
    hkRefPtr_hkbnpPhysicsInterface_ spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr_hknpBSWorld_ spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr_hclBSWorld_ spClothWorld;
    char *pClothStepBuffer;
    int32_t iClothStepBufferSize;
    uint32_t eAdditionMode;
    bhkTrapListener *pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
    uint8_t pad_173[13];
};
static_assert(sizeof(bhkWorld) == 384, "size of bhkWorld");
static_assert(offsetof(bhkWorld, m_uiRefCount) == 8, "m_uiRefCount offset");
static_assert(offsetof(bhkWorld, spWorldNP) == 96, "spWorldNP offset");
struct hkArray_hkAabb16_hkContainerHeapAllocator_ {
    hkAabb16 *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hkStringPtr_hkContainerHeapAllocator_ {
    hkStringPtr *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpBodyId_hkContainerHeapAllocator_ {
    hknpBodyId *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpBodyManager__ScheduledBodyChange_hkContainerHeapAllocator_ {
    hknpBodyManager__ScheduledBodyChange *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpBody_hkContainerHeapAllocator_ {
    hknpBody *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpMotionManager__CellData_hkContainerHeapAllocator_ {
    hknpMotionManager__CellData *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpMotion_hkContainerHeapAllocator_ {
    hknpMotion *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpShapeManager__MutableShapeInfo___hkContainerHeapAllocator_ {
    hknpShapeManager__MutableShapeInfo **m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_ {
    hknpSolverSumVelocity *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_hknpSolverVelocity_hkContainerHeapAllocator_ {
    hknpSolverVelocity *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_unsigned_char_hkContainerHeapAllocator_ {
    uint8_t *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkArray_unsigned_int_hkContainerHeapAllocator_ {
    uint32_t *m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};
struct hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator___ {
    hkArray_unsigned_int_hkContainerHeapAllocator_ m_words;
    int32_t m_numBits;
    uint8_t pad_14[4];
};
struct hkBitField {
    hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator___ m_storage;
};
struct hkInplaceArrayAligned16_hkBlockStreamBase__Block___24_hkContainerHeapAllocator_ {
    void **m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t m_padding;
    uint8_t pad_14[12];
    uint8_t m_storage[192];
};
struct hkBlockStream_char_ {
    hkBlockStreamAllocator *m_allocator;
    int32_t m_numTotalElements;
    uint8_t pad_c[4];
    hkBlockStreamBase__Stream *m_blockStreamPpu;
    hkBool m_partiallyFreed;
    hkBool m_zeroNewBlocks;
    hkBool m_isLocked;
    hkBool m_spuWronglySentConsumedBlockStreamBack;
    uint8_t pad_1c[4];
    hkInplaceArrayAligned16_hkBlockStreamBase__Block___24_hkContainerHeapAllocator_ m_blocks;
};
class hkCriticalSection {
public:
    _RTL_CRITICAL_SECTION m_section;
};
struct hkEnum_enum_hknpWorldCinfo__LeavingBroadPhaseBehavior_unsigned_char_ {
    uint8_t m_storage;
};
struct hkEnum_enum_hknpWorldCinfo__SimulationType_unsigned_char_ {
    uint8_t m_storage;
};
struct hkEnum_enum_hknpWorld__SimulationStage_unsigned_int_ {
    uint32_t m_storage;
};
struct hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_ {
    uint32_t m_value;
};
struct hkIntSpaceUtil {
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};
struct hkMap_unsigned_short_hknpBodyManager__PropertyBuffer___hkMapOperations_unsigned_short__hkContainerHeapAllocator_ {
    hkMapBase_unsigned_short_hknpBodyManager__PropertyBuffer___hkMapOperations_unsigned_short_____Pair *m_elem;
    int32_t m_numElems;
    int32_t m_hashMod;
};
struct hkMultiMap_unsigned_int_unsigned_int_hkMultiMapOperations_unsigned_int__hkContainerHeapAllocator_ {
    hkMultiMap_unsigned_int_unsigned_int_hkMultiMapOperations_unsigned_int__hkContainerHeapAllocator___Pair *m_elem;
    int32_t m_numElems;
    int32_t m_hashMod;
};
struct hkPtrAndInt_hkSlot_unsigned_int_3_ {
    uint64_t m_ptrAndInt;
};
struct hkRefPtr_hkBlockStreamAllocator_ {
    hkBlockStreamAllocator *m_pntr;
};
struct hkRefPtr_hkReferencedObject_ {
    hkReferencedObject *m_pntr;
};
struct hkRefPtr_hkSecondaryCommandDispatcher_ {
    hkSecondaryCommandDispatcher *m_pntr;
};
struct hkRefPtr_hknpBodyQualityLibrary_ {
    hknpBodyQualityLibrary *m_pntr;
};
struct hkRefPtr_hknpEventDispatcher_ {
    hknpEventDispatcher *m_pntr;
};
struct hkRefPtr_hknpInternalCommandProcessor_ {
    hknpInternalCommandProcessor *m_pntr;
};
struct hkRefPtr_hknpMaterialLibrary_ {
    hknpMaterialLibrary *m_pntr;
};
struct hkRefPtr_hknpMotionPropertiesLibrary_ {
    hknpMotionPropertiesLibrary *m_pntr;
};
struct hkRefPtr_hknpShapeTagCodec_ {
    hknpShapeTagCodec *m_pntr;
};
struct hknpBodyId {
    uint32_t m_value;
};
struct hknpBodyManager {
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray_hknpBody_hkContainerHeapAllocator_ m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    uint8_t pad_21[3];
    hknpBodyId m_firstFreeBodyId;
    hkArray_hkAabb16_hkContainerHeapAllocator_ m_previousAabbs;
    hkArray_hkStringPtr_hkContainerHeapAllocator_ m_bodyNames;
    hkMap_unsigned_short_hknpBodyManager__PropertyBuffer___hkMapOperations_unsigned_short__hkContainerHeapAllocator_ m_propertyMap;
    uint32_t m_numAllocatedBodies;
    uint32_t m_numMarkedBodies;
    uint32_t m_peakBodyIndex;
    uint8_t pad_64[4];
    hkArray_hknpBodyId_hkContainerHeapAllocator_ m_activeBodyIds;
    hkArray_unsigned_char_hkContainerHeapAllocator_ m_bodyIdToCellIndexMap;
    hkArray_hknpBodyManager__ScheduledBodyChange_hkContainerHeapAllocator_ m_scheduledBodyChanges;
    hkArray_unsigned_int_hkContainerHeapAllocator_ m_scheduledBodyChangeIndices;
    hkArray_hknpBodyId_hkContainerHeapAllocator_ m_bodiesToAddAsActive;
    hkArray_hknpBodyId_hkContainerHeapAllocator_ m_bodiesToAddAsInactive;
};
struct hknpMotionId {
    uint32_t m_value;
};
struct hknpMotionManager {
    hknpBodyManager *m_bodyManager;
    hkArray_hknpMotion_hkContainerHeapAllocator_ m_motions;
    hkBool m_motionBufferIsUserOwned;
    uint8_t pad_19[3];
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    uint32_t m_numAllocatedMotions;
    uint32_t m_numMarkedMotions;
    uint32_t m_peakMotionIndex;
    hkArray_hknpMotionManager__CellData_hkContainerHeapAllocator_ m_activeMotionGrid;
    hkBool m_isLocked;
    uint8_t pad_41[7];
};
struct hknpConstraintManager {
    hknpWorld *m_world;
    hknpConstraint *m_constraintBuffer;
    uint32_t m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    uint8_t pad_15[3];
    hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_ m_firstDestroyedConstraintId;
    hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_ m_firstFreeConstraintId;
    uint32_t m_numAllocatedConstraints;
    uint32_t m_numDestroyedConstraints;
    hkHandle_unsigned_int_2147483647_hknpConstraintIdDiscriminant_ m_peakConstraintId;
    uint8_t pad_2c[4];
};
struct hknpWorldSignals__WorldDestroyedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__WorldShiftedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyBufferFullSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyBufferChangedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyCreatedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyAddedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyRemovedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyDestroyedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__MotionBufferFullSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__MotionBufferChangedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__MotionCreatedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__MotionDestroyedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__StaticBodyMovedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodySwitchStaticDynamicSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyAttachToCompoundSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyDetachToCompoundSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyShapeSetSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__BodyChangedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintBufferFullSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintBufferChangedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintCreatedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintDestroyedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintEnabledSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ConstraintDisabledSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__ImmediateConstraintAddedSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__PreCollideSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__PostCollideSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__PreSolveSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals__PostSolveSignal {
    hkPtrAndInt_hkSlot_unsigned_int_3_ m_slots;
};
struct hknpWorldSignals {
    hknpWorldSignals__WorldDestroyedSignal m_worldDestroyed;
    hknpWorldSignals__WorldShiftedSignal m_worldShifted;
    hknpWorldSignals__BodyBufferFullSignal m_bodyBufferFull;
    hknpWorldSignals__BodyBufferChangedSignal m_bodyBufferChanged;
    hknpWorldSignals__BodyCreatedSignal m_bodyCreated;
    hknpWorldSignals__BodyAddedSignal m_bodyAdded;
    hknpWorldSignals__BodyRemovedSignal m_bodyRemoved;
    hknpWorldSignals__BodyDestroyedSignal m_bodyDestroyed;
    hknpWorldSignals__MotionBufferFullSignal m_motionBufferFull;
    hknpWorldSignals__MotionBufferChangedSignal m_motionBufferChanged;
    hknpWorldSignals__MotionCreatedSignal m_motionCreated;
    hknpWorldSignals__MotionDestroyedSignal m_motionDestroyed;
    hknpWorldSignals__StaticBodyMovedSignal m_staticBodyMoved;
    hknpWorldSignals__BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    hknpWorldSignals__BodyAttachToCompoundSignal m_bodyAttached;
    hknpWorldSignals__BodyDetachToCompoundSignal m_bodyDetached;
    hknpWorldSignals__BodyShapeSetSignal m_bodyShapeChanged;
    hknpWorldSignals__BodyChangedSignal m_bodyChanged;
    hknpWorldSignals__ConstraintBufferFullSignal m_constraintBufferFull;
    hknpWorldSignals__ConstraintBufferChangedSignal m_constraintBufferChanged;
    hknpWorldSignals__ConstraintCreatedSignal m_constraintCreated;
    hknpWorldSignals__ConstraintDestroyedSignal m_constraintDestroyed;
    hknpWorldSignals__ConstraintEnabledSignal m_constraintEnabled;
    hknpWorldSignals__ConstraintDisabledSignal m_constraintDisabled;
    hknpWorldSignals__ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    hknpWorldSignals__PreCollideSignal m_preCollide;
    hknpWorldSignals__PostCollideSignal m_postCollide;
    hknpWorldSignals__PreSolveSignal m_preSolve;
    hknpWorldSignals__PostSolveSignal m_postSolve;
};
struct hknpShapeManager {
    hkArray_hknpShapeManager__MutableShapeInfo___hkContainerHeapAllocator_ m_mutableShapeInfos;
    hkArray_hknpShapeManager__MutableShapeInfo___hkContainerHeapAllocator_ m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
    uint8_t pad_21[7];
};
struct hknpThreadSafetyCheck__State {
    uint32_t bits_0x0;
};
struct hknpThreadSafetyCheck {
    hknpThreadSafetyCheck__State m_state;
    uint8_t pad_4[4];
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;
    uint8_t pad_31[7];
};
struct hknpBSWorld {
    uint8_t pad_0[8];
    uint32_t m_memSizeAndRefCount;
    uint8_t pad_c[4];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr_hkBlockStreamAllocator_ m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    uint8_t pad_209[7];
    hkBlockStream_char_ m_lastFrameContactData;
    uint32_t m_contactSolverType;
    uint8_t pad_314[4];
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    uint8_t pad_328[8];
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    uint8_t pad_471[7];
    hkArray_hknpSolverVelocity_hkContainerHeapAllocator_ m_solverVelocities;
    hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_ m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    uint8_t pad_499[7];
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    uint8_t pad_4a9[7];
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr_hkSecondaryCommandDispatcher_ m_traceDispatcher;
    uint64_t m_userData;
    hkVector4f m_gravity;
    hkRefPtr_hkReferencedObject_ m_defaultModifierSet;
    hkRefPtr_hknpMaterialLibrary_ m_materialLibrary;
    hkRefPtr_hknpMotionPropertiesLibrary_ m_motionPropertiesLibrary;
    hkRefPtr_hknpBodyQualityLibrary_ m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr_hknpShapeTagCodec_ m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr_hknpEventDispatcher_ m_eventDispatcher;
    hkRefPtr_hknpInternalCommandProcessor_ m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    uint8_t pad_659[7];
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum_enum_hknpWorld__SimulationStage_unsigned_int_ m_simulationStage;
    uint8_t pad_674[4];
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum_enum_hknpWorldCinfo__SimulationType_unsigned_char_ m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum_enum_hknpWorldCinfo__LeavingBroadPhaseBehavior_unsigned_char_ m_leavingBroadPhaseBehavior;
    uint8_t pad_68b[5];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t pad_6c8[8];
    void *m_userData_0x6d0;
    BSReadWriteLock WorldLock;
    BSTSet_hknpBodyId_BSTScatterTableDefaultHashPolicy_ ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    hkMultiMap_unsigned_int_unsigned_int_hkMultiMapOperations_unsigned_int__hkContainerHeapAllocator_ ConstrainedBodyFromBody;
    uint8_t pad_728[8];
};
static_assert(sizeof(hknpBSWorld) == 1840, "size of hknpBSWorld");
struct hknpWorld {
    uint8_t pad_0[8];
    uint32_t m_memSizeAndRefCount;
    uint8_t pad_c[4];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager *m_modifierManager;
    hkRefPtr_hkBlockStreamAllocator_ m_persistentStreamAllocator;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    hknpSimulation *m_simulation;
    hknpSpaceSplitter *m_spaceSplitter;
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager *m_collisionCacheManager;
    hknpCollisionDispatcher *m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    uint8_t pad_209[7];
    hkBlockStream_char_ m_lastFrameContactData;
    uint32_t m_contactSolverType;
    uint8_t pad_314[4];
    hknpContactConstraintSolver *m_contactSolver;
    hknpConstraintAtomSolver *m_constraintAtomSolver;
    uint8_t pad_328[8];
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    uint8_t pad_471[7];
    hkArray_hknpSolverVelocity_hkContainerHeapAllocator_ m_solverVelocities;
    hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_ m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    uint8_t pad_499[7];
    hknpDeactivationManager *m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    uint8_t pad_4a9[7];
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher *m_commandDispatcher;
    hkRefPtr_hkSecondaryCommandDispatcher_ m_traceDispatcher;
    uint64_t m_userData;
    hkVector4f m_gravity;
    hkRefPtr_hkReferencedObject_ m_defaultModifierSet;
    hkRefPtr_hknpMaterialLibrary_ m_materialLibrary;
    hkRefPtr_hknpMotionPropertiesLibrary_ m_motionPropertiesLibrary;
    hkRefPtr_hknpBodyQualityLibrary_ m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr_hknpShapeTagCodec_ m_shapeTagCodec;
    hknpNullShapeTagCodec *m_nullShapeTagCodec;
    hkRefPtr_hknpEventDispatcher_ m_eventDispatcher;
    hkRefPtr_hknpInternalCommandProcessor_ m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    uint8_t pad_659[7];
    hknpPostCollideTask *m_postCollideTask;
    hknpPostSolveTask *m_postSolveTask;
    hkEnum_enum_hknpWorld__SimulationStage_unsigned_int_ m_simulationStage;
    uint8_t pad_674[4];
    hknpSimulationContext *m_simulationContext;
    hknpActionManager *m_actionManager;
    hkEnum_enum_hknpWorldCinfo__SimulationType_unsigned_char_ m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum_enum_hknpWorldCinfo__LeavingBroadPhaseBehavior_unsigned_char_ m_leavingBroadPhaseBehavior;
    uint8_t pad_68b[5];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint8_t pad_6c8[8];
};
static_assert(sizeof(hknpWorld) == 1744, "size of hknpWorld");

typedef uint64_t (*Callback0R)(void);
typedef void (*Callback0V)(void);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern float DAT_142c48d60;
extern float DAT_142c4b198;
extern float DAT_142c5442c;
extern float DAT_142c5bf74;
extern float DAT_142c66a50;
extern float DAT_142c66a54;
extern float DAT_142c66a68;
extern float DAT_1436dbc48;
extern float DAT_1436dbc60;
extern float DAT_1436dbc78;
extern uint8_t DAT_1436dbc90;
extern uint8_t DAT_1436dbca8;
extern float DAT_1436dbcc0;
extern float DAT_1436dbcd8;
extern uint32_t DAT_1436dbd84;
extern uint64_t DAT_1436dbd90;
extern uint64_t DAT_1436dbda0;
extern uint32_t DAT_1438cce04;
extern uint64_t DAT_1458d0af8;
extern uint64_t DAT_1458d4660;
extern bool DAT_1458df5f0;
extern bool DAT_1458df5f1;
extern bool DAT_1458df5f3;
extern uint32_t DAT_1458df5f4;
extern uint32_t DAT_1458df5f8;
extern uint32_t DAT_1458df600;
extern float DAT_1458df604;
extern uint8_t DAT_1458df615;
extern BGSKeyword *DAT_1458df790;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458df96c;
extern BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___ DAT_1458dfda8;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdac;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdb0;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdb8;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458dfdbc;
extern float DAT_1458dfe20;
extern float DAT_1458dfe24;
extern float DAT_1458dfe28;
extern float DAT_1458dfe30;
extern float DAT_1458dfe34;
extern float DAT_1458dfe38;
extern float DAT_1458dfe40;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;
extern Workshop__PlacementItemData DAT_1458dfe60;
extern uint8_t DAT_1458dff16;
extern uint8_t DAT_1458dff1c;
extern BGSKeyword *DAT_1458dff40;
extern DynamicNavmesh *DAT_1458e0ae8;
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_145c08da0;
extern float DAT_145c08da8;
extern float DAT_1467230d0;
extern __declspec(thread) bool DAT_146a8d539;

class HandleManager;
extern void* g_HandleEntries;
extern BSReadWriteLock g_HandleLock;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) {
        if ((aHandle.iBits & 0x3FFFFFF) == 0) {
            spSmartPointerOut = 0;
            return false;
        }
        BSAutoReadLock lock(g_HandleLock);
        unsigned int idx = aHandle.iBits & 0x1FFFFF;
        unsigned int age = (aHandle.iBits >> 21) & 0x1F;
        uint64_t* entries = static_cast<uint64_t*>(g_HandleEntries);
        uint32_t meta = static_cast<uint32_t>(entries[idx * 2]);
        if ((meta & 0x40000000) && ((meta >> 21) & 0x1F) == age) {
            T* obj = reinterpret_cast<T*>(entries[idx * 2 + 1]);
            if (obj) {
                spSmartPointerOut = obj;
                return spSmartPointerOut != 0;
            }
        }
        aHandle.iBits = 0;
        spSmartPointerOut = 0;
        return false;
    }
};

extern bool FUN_14000ac90(void*, void*);
extern BSExtraData* FUN_140080680(BaseExtraList*, uint8_t);
extern bool FUN_140153cc0(TESForm*);
extern void FUN_1401547a0(TESForm*, uint16_t, bool);
extern void FUN_140181c20(BGSDecalManager*, void*);
extern void FUN_1401e82a0(bool);
extern bool FUN_1401f2e00(TESObjectREFR*);
extern bool FUN_1401f2f60(TESObjectREFR*);
extern uint8_t FUN_1401f3100(TESObjectREFR*);
extern bool FUN_1401f4a60(TESObjectREFR*, bool);
extern bool FUN_1401f4c00(TESObjectREFR*, TESObjectREFR*);
extern void FUN_1401f69c0(Workshop__ExtraData*, TESObjectREFR*);
extern void FUN_1401f7440(Workshop__ExtraData*, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*, bool);
extern PowerUtils__PowerGrid* FUN_1401f7950(Workshop__ExtraData*, TESObjectREFR*);
extern void FUN_1401fb390(TESObjectREFR*);
extern bool FUN_1401fc140(TESObjectREFR*);
extern void FUN_1401fe530(TESObjectREFR*, NiPoint3*);
extern void FUN_140200f50(TESObjectREFR*);
extern bool FUN_1402011b0(TESObjectREFR*);
extern void FUN_1402013c0(bool, const Workshop__ContextData&);
extern void FUN_140203f90(TESObjectREFR*);
extern void FUN_140207a30(TESObjectREFR*);
extern void FUN_1402084c0(const Workshop__ContextData&, void*, void*);
extern void FUN_140208b30(TESObjectCELL*);
extern void FUN_14020a7d0(NiPoint3*, const Workshop__ContextData&);
extern void FUN_14020d990(TESObjectREFR*, bool);
extern void FUN_14020da30(Workshop__ExtraData*, TESObjectREFR*);
extern void FUN_14020eb00(void);
extern void FUN_14020eb30(void);
extern void FUN_14020ecf0(const Workshop__ContextData&, TESObjectREFR*);
extern void FUN_14020f9b0(void);
extern void FUN_14020fb20(TESObjectREFR&, BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5___&, bool);
extern void FUN_140218320(TESObjectREFR*);
extern void FUN_140218740(const Workshop__ContextData&, TESObjectREFR&, const Workshop__PlacementItemData&);
extern void FUN_140219120(Workshop__ExtraData*, TESObjectREFR*, void*, void*);
struct RevertEmptyLambda {};
struct RevertCaptureVisitor {
    const RevertEmptyLambda *flag;
    uint32_t *count;
    RevertCaptureVisitor(const RevertEmptyLambda &f, uint32_t &c) : flag(&f), count(&c) {}
};
struct ParentTransformVisitor { const NiPoint3& parentLocation; float& parentZRotation; ParentTransformVisitor(const NiPoint3& l, float& r) : parentLocation(l), parentZRotation(r) {} };
struct StackedTransformVisitor { const ParentTransformVisitor& visitor; unsigned& depth; };
extern uint64_t FUN_140229f80(void);
extern uint64_t FUN_14022a020(void);
struct TraverseVisitor {};
extern void FUN_14022b600(uint64_t, const TraverseVisitor&);
extern void FUN_1402394e0(void*);
extern void FUN_140241160(Workshop__PlacementItemData*);
extern void FUN_140245dc0(void*, Workshop__ItemGrabbedEvent*);
extern void FUN_1402460c0(void*, Workshop__ItemMovedEvent*);
extern BGSNavmeshableObject* FUN_1402f7880(TESBoundObject*);
extern void FUN_1402f78f0(BGSNavmeshableObject*, void*);
extern void FUN_140380450(BGSLocation*, TESObjectREFR*, BGSLocationRefType*);
extern bool FUN_1403f38d0(TESObjectREFR*);
extern void FUN_1403f3900(TESObjectREFR*, bool);
extern bool FUN_1403f4070(TESObjectREFR*);
extern bool FUN_1403f8980(TESObjectREFR*);
extern void FUN_140408850(TESObjectREFR*, LocalNiTransform*);
extern TESBoundObject* FUN_14040bc80(TESObjectREFR*);
extern void FUN_14040be70(TESObjectREFR*, float);
extern void FUN_14040bf00(TESObjectREFR*, float);
extern BGSLocation* FUN_14040eff0(TESObjectREFR*);
extern uint64_t FUN_140411410(uint64_t, uint64_t);
extern BGSLocationRefType* FUN_140480c40(TESObjectREFR*);
extern void FUN_140481020(TESObjectREFR*, TESObjectREFR*, BGSKeyword*);
extern void FUN_140757710(NavMeshObstacleManager*, TESObjectREFR*);
extern void FUN_140d74000(Actor*, bool);
extern void FUN_140d89f50(Actor*, bool);
extern void FUN_140d8c870(Actor*, bool, bool);
extern void FUN_1414c0960(hknpWorld*, hkAabb*);
extern bool FUN_141655110(hkAabb*);
extern void FUN_141b107a0(uint32_t*, uint32_t, uint32_t);
extern void FUN_141b10930(BSReadWriteLock*);
extern void FUN_141b10bf0(BSReadWriteLock*);
extern void FUN_141b13830(BSTObjectArenaScrapAllocBase*);
extern void FUN_141b92840(NiMatrix3*, float, float, float);
extern void FUN_141d6d890(hknpBSWorld*);
extern void FUN_141d6d8b0(hknpBSWorld*);
extern void FUN_141d6d8d0(hknpBSWorld*);
extern void FUN_141d6d8f0(hknpBSWorld*);
extern bool FUN_141d70d60(NiAVObject*, bool, NiAVObject*);
extern void FUN_1424d6c20(DynamicNavmesh*, TESObjectREFR*, void*, BSNavmeshMath__OrientedBoundingBox*, uint8_t);
extern void FUN_1424d75d0(DynamicNavmesh*, TESObjectREFR*, LocalNiTransform*, uint8_t);
extern void FUN_1424d7f60(DynamicNavmesh*, uint32_t, BSNavmeshMath__OrientedBoundingBox*, bool);
extern void FUN_1428340f0(float, float, float);
extern uint64_t FUN_142834180(void);

static NiAVObject* workshopGet3D(TESObjectREFR* object)
{
    typedef NiAVObject* (*Get3D)(TESObjectREFR*);
    return ((Get3D)(*(void***)object)[0x460 / sizeof(void*)])(object);
}

struct BSAutoReadLock {
    BSReadWriteLock *pLock;
    BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) {
        FUN_141b10930(pLock);
    }
    ~BSAutoReadLock() {
        if (pLock) {
            FUN_141b10bf0(pLock);
        }
    }
};

struct bhkAutoWorldMark {
    enum MarkType {
        Read = 0,
        Write = 1,
        Empty = 2
    };
    const hknpBSWorld *pWorld;
    MarkType eMark;
    bhkAutoWorldMark(const hknpBSWorld *apWorld, MarkType aeMark)
        : pWorld(apWorld), eMark(aeMark)
    {
        if (!DAT_146a8d539) {
            if (eMark == Read) {
                FUN_141d6d8d0(const_cast<hknpBSWorld *>(pWorld));
            } else if (eMark == Write) {
                FUN_141d6d890(const_cast<hknpBSWorld *>(pWorld));
            }
        } else {
            pWorld = 0;
            eMark = Empty;
        }
    }
    ~bhkAutoWorldMark() {
        if (pWorld) {
            if (eMark == Read) {
                FUN_141d6d8f0(const_cast<hknpBSWorld *>(pWorld));
            } else {
                FUN_141d6d8b0(const_cast<hknpBSWorld *>(pWorld));
            }
        }
    }
};

struct __declspec(align(16)) AlignedPoint3 {
    float x;
    float y;
    float z;
    float w;
};

static inline float workshopPoint3ADiffSqrLen(const NiPoint3 &a, const NiPoint3A &b) {
    AlignedPoint3 d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
    return workshopSquaredLength3(_mm_load_ps(&d.x));
}

static inline void ForEachStackedItem1(const TESObjectREFR &arRef, const ParentTransformVisitor &aFunc, unsigned int uiDepth = 0) {
    BGSKeyword *pKeyword = DAT_1458df790;
    if (pKeyword) {
        ExtraDataList *edl = (arRef.spExtraList).pPtr;
        StackedTransformVisitor outer = { aFunc, uiDepth };
        edl->FUN_140225d00(outer, pKeyword);
    }
}
static inline void ForEachStackedItem2(const TESObjectREFR &arRef, const RevertEmptyLambda &aFunc, unsigned int uiDepth = 0) {
    BGSKeyword *pKeyword = DAT_1458df790;
    if (pKeyword) {
        ExtraDataList *edl = (arRef.spExtraList).pPtr;
        edl->FUN_140225c30(RevertCaptureVisitor(aFunc, uiDepth), pKeyword);
    }
}
struct TESObjectREFRBoundsVtbl {
    virtual void _pad_v0() = 0;
    virtual void _pad_v1() = 0;
    virtual void _pad_v2() = 0;
    virtual void _pad_v3() = 0;
    virtual void _pad_v4() = 0;
    virtual void _pad_v5() = 0;
    virtual void _pad_v6() = 0;
    virtual void _pad_v7() = 0;
    virtual void _pad_v8() = 0;
    virtual void _pad_v9() = 0;
    virtual void _pad_v10() = 0;
    virtual void _pad_v11() = 0;
    virtual void _pad_v12() = 0;
    virtual void _pad_v13() = 0;
    virtual void _pad_v14() = 0;
    virtual void _pad_v15() = 0;
    virtual void _pad_v16() = 0;
    virtual void _pad_v17() = 0;
    virtual void _pad_v18() = 0;
    virtual void _pad_v19() = 0;
    virtual void _pad_v20() = 0;
    virtual void _pad_v21() = 0;
    virtual void _pad_v22() = 0;
    virtual void _pad_v23() = 0;
    virtual void _pad_v24() = 0;
    virtual void _pad_v25() = 0;
    virtual void _pad_v26() = 0;
    virtual void _pad_v27() = 0;
    virtual void _pad_v28() = 0;
    virtual void _pad_v29() = 0;
    virtual void _pad_v30() = 0;
    virtual void _pad_v31() = 0;
    virtual void _pad_v32() = 0;
    virtual void _pad_v33() = 0;
    virtual void _pad_v34() = 0;
    virtual void _pad_v35() = 0;
    virtual void _pad_v36() = 0;
    virtual void _pad_v37() = 0;
    virtual void _pad_v38() = 0;
    virtual void _pad_v39() = 0;
    virtual void _pad_v40() = 0;
    virtual void _pad_v41() = 0;
    virtual void _pad_v42() = 0;
    virtual void _pad_v43() = 0;
    virtual void _pad_v44() = 0;
    virtual void _pad_v45() = 0;
    virtual void _pad_v46() = 0;
    virtual void _pad_v47() = 0;
    virtual void _pad_v48() = 0;
    virtual void _pad_v49() = 0;
    virtual void _pad_v50() = 0;
    virtual void _pad_v51() = 0;
    virtual void _pad_v52() = 0;
    virtual void _pad_v53() = 0;
    virtual void _pad_v54() = 0;
    virtual void _pad_v55() = 0;
    virtual void _pad_v56() = 0;
    virtual void _pad_v57() = 0;
    virtual void _pad_v58() = 0;
    virtual void _pad_v59() = 0;
    virtual void _pad_v60() = 0;
    virtual void _pad_v61() = 0;
    virtual void _pad_v62() = 0;
    virtual void _pad_v63() = 0;
    virtual void _pad_v64() = 0;
    virtual void _pad_v65() = 0;
    virtual void _pad_v66() = 0;
    virtual void _pad_v67() = 0;
    virtual void _pad_v68() = 0;
    virtual void _pad_v69() = 0;
    virtual void _pad_v70() = 0;
    virtual void _pad_v71() = 0;
    virtual void _pad_v72() = 0;
    virtual void _pad_v73() = 0;
    virtual void _pad_v74() = 0;
    virtual void _pad_v75() = 0;
    virtual void _pad_v76() = 0;
    virtual void _pad_v77() = 0;
    virtual void _pad_v78() = 0;
    virtual void _pad_v79() = 0;
    virtual void _pad_v80() = 0;
    virtual void _pad_v81() = 0;
    virtual void _pad_v82() = 0;
    virtual void _pad_v83() = 0;
    virtual void _pad_v84() = 0;
    virtual void _pad_v85() = 0;
    virtual void _pad_v86() = 0;
    virtual void _pad_v87() = 0;
    virtual void _pad_v88() = 0;
    virtual void _pad_v89() = 0;
    virtual void _pad_v90() = 0;
    virtual void _pad_v91() = 0;
    virtual void _pad_v92() = 0;
    virtual void _pad_v93() = 0;
    virtual void _pad_v94() = 0;
    virtual void _pad_v95() = 0;
    virtual void _pad_v96() = 0;
    virtual void _pad_v97() = 0;
    virtual void _pad_v98() = 0;
    virtual void _pad_v99() = 0;
    virtual void _pad_v100() = 0;
    virtual void _pad_v101() = 0;
    virtual void _pad_v102() = 0;
    virtual void _pad_v103() = 0;
    virtual void _pad_v104() = 0;
    virtual void _pad_v105() = 0;
    virtual void _pad_v106() = 0;
    virtual void _pad_v107() = 0;
    virtual void _pad_v108() = 0;
    virtual void _pad_v109() = 0;
    virtual void _pad_v110() = 0;
    virtual void _pad_v111() = 0;
    virtual void _pad_v112() = 0;
    virtual void _pad_v113() = 0;
    virtual void _pad_v114() = 0;
    virtual void _pad_v115() = 0;
    virtual void _pad_v116() = 0;
    virtual void _pad_v117() = 0;
    virtual void _pad_v118() = 0;
    virtual void _pad_v119() = 0;
    virtual void _pad_v120() = 0;
    virtual void _pad_v121() = 0;
    virtual void _pad_v122() = 0;
    virtual void _pad_v123() = 0;
    virtual void _pad_v124() = 0;
    virtual void _pad_v125() = 0;
    virtual void _pad_v126() = 0;
    virtual void _pad_v127() = 0;
    virtual void _pad_v128() = 0;
    virtual void _pad_v129() = 0;
    virtual void _pad_v130() = 0;
    virtual void _pad_v131() = 0;
    virtual void _pad_v132() = 0;
    virtual void _pad_v133() = 0;
    virtual void _pad_v134() = 0;
    virtual void _pad_v135() = 0;
    virtual void _pad_v136() = 0;
    virtual void _pad_v137() = 0;
    virtual void _pad_v138() = 0;
    virtual void _pad_v139() = 0;
    virtual void _pad_v140() = 0;
    virtual void _pad_v141() = 0;
    virtual void _pad_v142() = 0;
    virtual void _pad_v143() = 0;
    virtual void _pad_v144() = 0;
    virtual void _pad_v145() = 0;
    virtual void _pad_v146() = 0;
    virtual NiPoint3 GetBoundMin() const = 0;
    virtual NiPoint3 GetBoundMax() const = 0;
};
static inline ExtraDataList &workshopQExtra(TESObjectREFR *apRef) { return *(apRef->spExtraList).pPtr; }
static inline TESObjectCELL *workshopGetParentCell(TESObjectREFR *apRef) { return apRef->pParentCell; }
static inline bool workshopIs3DLoaded(const TESObjectREFR *apRef) {
    if (apRef->pLoadedData) return (apRef->pLoadedData->iFlags & 1) != 0;
    return false;
}

static inline Actor *workshopAsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

struct WorkshopItemGrabbedEvent {
    NiPointer<TESObjectREFR> spWorkshop;
    NiPointer<TESObjectREFR> spGrabbedItem;
    WorkshopItemGrabbedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem)
        : spWorkshop(apWorkshop), spGrabbedItem(apItem) {}
};

struct WorkshopItemMovedEvent {
    NiPointer<TESObjectREFR> spWorkshop;
    NiPointer<TESObjectREFR> spMovedItem;
    WorkshopItemMovedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem)
        : spWorkshop(apWorkshop), spMovedItem(apItem) {}
};

struct PowerLinkVisitor {
    uint32_t *attach1;
    uint32_t *linkTypeField1;
    uint32_t *attach2;
    uint32_t *linkTypeField2;
    PowerLinkVisitor(uint32_t &a1, uint32_t &lt1, uint32_t &a2, uint32_t &lt2)
        : attach1(&a1), linkTypeField1(&lt1), attach2(&a2), linkTypeField2(&lt2) {}
};

enum VS_COLOR {
    VS_DEFAULT = 0,
    VS_HIGHLIGHT = 1,
    VS_GENERATOR = 2,
    VS_BAD_PLACEMENT = 3,
    VS_CONNECT_WIRE = 4,
    VS_SCRAP = 5
};

static void SetVATShaderColor(VS_COLOR aeColor) {
    if (DAT_145aa4388->hActorDoingPlayerCommand != DAT_1438cce04) {
        aeColor = VS_HIGHLIGHT;
    }
    if (DAT_1436dbca8) {
        DAT_1467230d0 = DAT_1436dbcc0;
    } else {
        DAT_1467230d0 = DAT_1436dbcd8;
    }
    switch (aeColor) {
    case VS_HIGHLIGHT:
        if (DAT_1436dbca8) {
            DAT_1467230d0 = DAT_1436dbcd8;
        } else {
            DAT_1467230d0 = DAT_1436dbcc0;
        }
    case VS_DEFAULT:
        if (DAT_1436dbc90 == '\0') {
            FUN_142834180();
        } else {
            FUN_1428340f0(DAT_142c66a54, DAT_142c5bf74, DAT_142c66a50);
        }
        break;
    case VS_GENERATOR:
        FUN_1428340f0(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
        break;
    case VS_CONNECT_WIRE:
        FUN_1428340f0(DAT_1436dbc48 - DAT_142c5442c, DAT_1436dbc60 - DAT_142c5442c, DAT_1436dbc78 - DAT_142c5442c);
        break;
    case VS_BAD_PLACEMENT:
        FUN_1428340f0(DAT_142c66a5c, DAT_142c66a4c, DAT_142c66a48);
        break;
    case VS_SCRAP:
        FUN_1428340f0(DAT_142c48d60, DAT_142c66a58, 0.0f);
        break;
    default:
        FUN_142834180();
        break;
    }
}



struct WorkshopArenaPage { char cBuffer[256]; WorkshopArenaPage *pNext; };
struct WorkshopArenaIterator {
    TESObjectREFR **pCurrPos;
    WorkshopArenaPage *pCurrPage;
    WorkshopArenaIterator(TESObjectREFR **e, WorkshopArenaPage *p) : pCurrPos(e), pCurrPage(p) {}
    bool operator==(const WorkshopArenaIterator &o) const { return pCurrPos == o.pCurrPos; }
    bool operator!=(const WorkshopArenaIterator &o) const { return !(*this == o); }
    TESObjectREFR *&operator*() const { return *pCurrPos; }
    WorkshopArenaIterator &operator++() {
        ++pCurrPos;
        if (pCurrPos >= reinterpret_cast<TESObjectREFR **>(pCurrPage->cBuffer + sizeof(pCurrPage->cBuffer))) {
            pCurrPage = pCurrPage->pNext;
            if (pCurrPage) pCurrPos = reinterpret_cast<TESObjectREFR **>(pCurrPage->cBuffer);
        }
        return *this;
    }
};
struct WorkshopDeleteArena : public BSTObjectArenaScrapAllocBase {
    WorkshopArenaPage *pHead;
    WorkshopArenaPage **ppTail;
    WorkshopArenaPage *pCurr;
    WorkshopArenaPage *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    uint32_t Size;

    WorkshopDeleteArena() {
        FUN_141b13830(this);
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }
    ~WorkshopDeleteArena() {
        FUN_1402394e0(this);
    }
    static const char *PageEnd(const WorkshopArenaPage *p) { return p->cBuffer + sizeof(p->cBuffer); }
    WorkshopArenaIterator End() const {
        char *e = pCurrAddPos;
        if (pCurr && e >= PageEnd(pCurr)) {
            if (pCurr->pNext) e = pCurr->pNext->cBuffer;
        }
        return WorkshopArenaIterator(reinterpret_cast<TESObjectREFR **>(e), 0);
    }
    WorkshopArenaIterator Begin() const {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : WorkshopArenaIterator(pHead ? reinterpret_cast<TESObjectREFR **>(pCurrHeadPos) : 0, pHead);
    }
    WorkshopArenaIterator begin() const { return Begin(); }
    WorkshopArenaIterator end() const { return End(); }
};
struct DeleteArenaCapture {
    WorkshopDeleteArena *arena;
    DeleteArenaCapture(WorkshopDeleteArena &a) : arena(&a) {}
};
struct DeleteArenaOuterCapture {
    const DeleteArenaCapture *inner;
    uint32_t *depth;
    DeleteArenaOuterCapture(const DeleteArenaCapture &i, uint32_t &d) : inner(&i), depth(&d) {}
};

static inline void ForEachStackedItem3(TESObjectREFR *apRef, const DeleteArenaCapture &aFunc, unsigned int uiDepth = 0) {
    BGSKeyword *keyword = DAT_1458df790;
    if (apRef && keyword) {
        ExtraDataList *edl = (apRef->spExtraList).pPtr;
        edl->FUN_140225ea0(&DeleteArenaOuterCapture(aFunc, uiDepth), keyword);
    }
}

namespace Workshop {

// src: PC_PDB_2019 0x14020b9e0
void UpdateActiveEdit(const ContextData& arContext, bool aMultiSelect)
{
  NiPointer<TESObjectREFR> spworkshop;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
  if (!spworkshop) {
    return;
  }
  Workshop__ExtraData *arExtra;
  {
    ExtraDataList *extraList = (spworkshop->spExtraList).pPtr;
    BSAutoReadLock lock(extraList->ExtraRWLock);
    arExtra = (Workshop__ExtraData *)FUN_140080680((BaseExtraList*)(&extraList->ExtraData), (uint8_t)(0xbf));
  }
  if (DAT_1458df96c.iBits == DAT_1438cce04) {
    return;
  }
  DAT_1458df5f0 = !DAT_1458df5f0;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spref);
  if (DAT_1458df5f0) {
    if (!spref) {
      return;
    }
    TESBoundObject *baseObj = (spref->data).pObjectReference;
    if ((baseObj != 0) && (baseObj->cFormType == 0x20)) {
      FUN_140757710((NavMeshObstacleManager*)(DAT_1458d0af8), spref);
    }
    if (FUN_1403f4070(spref)) {
      uint32_t linkType1 = 0;
      uint32_t linkType2 = 0;
      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hsplineAttachPoint2; hsplineAttachPoint2.iBits = DAT_1438cce04;
      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hsplineAttachPoint1; hsplineAttachPoint1.iBits = DAT_1438cce04;
      ExtraDataList *edl = (spref->spExtraList).pPtr;
      edl->FUN_140227a60(PowerLinkVisitor(hsplineAttachPoint1.iBits, linkType1, hsplineAttachPoint2.iBits, linkType2));
      if (!FUN_140153cc0(spref) &&
         (hsplineAttachPoint1.iBits == DAT_1438cce04 || hsplineAttachPoint2.iBits == DAT_1438cce04) &&
         !workshopQExtra(spref).FUN_140098530(0x40)) {
        FUN_140219120(arExtra, spref, (void*)(&hsplineAttachPoint1), (void*)(&hsplineAttachPoint2));
      }
      NiPointer<TESObjectREFR> spendPoint1;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hsplineAttachPoint1, spendPoint1);
      NiPointer<TESObjectREFR> spendPoint2;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hsplineAttachPoint2, spendPoint2);
      if (spendPoint1 && spendPoint2) {
        float d1 = workshopPoint3ADiffSqrLen(arContext.LookPos, spendPoint1->data.Location);
        float d2 = workshopPoint3ADiffSqrLen(arContext.LookPos, spendPoint2->data.Location);
        if (d1 < d2) {
          DAT_1458dfdac = hsplineAttachPoint2;
          DAT_1458df5f4 = linkType2;
          DAT_1458dfdb0 = hsplineAttachPoint1;
          DAT_1458df5f8 = linkType1;
        } else {
          DAT_1458dfdac = hsplineAttachPoint1;
          DAT_1458df5f4 = linkType1;
          DAT_1458dfdb0 = hsplineAttachPoint2;
          DAT_1458df5f8 = linkType2;
        }
        DAT_1458dfdb8 = DAT_1458dfdac;
        DAT_1458df600 = DAT_1458df5f4;
        FUN_1401f69c0(arExtra, spref);
        FUN_140200f50(spref);
        if (FUN_1401f7950(arExtra, spendPoint1) && FUN_1401f7950(arExtra, spendPoint2)) {
          FUN_1401f7440(arExtra, spendPoint1, spendPoint2, spref, true);
        }
        NiPointer<TESObjectREFR> spconnection;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdb8, spconnection);
        if (spconnection && FUN_1401f2f60(spconnection)) {
          FUN_1402013c0(true, arContext);
        }
        FUN_1401e82a0(true);
        SetVATShaderColor(VS_GENERATOR);
        FUN_140208b30(spref->pParentCell);
      }
    } else {
      if (FUN_1402011b0(spref) && !FUN_140153cc0(spref) &&
         !workshopQExtra(spref).FUN_140098530(0x40)) {
        FUN_14020da30(arExtra, spref);
      }
    }
    FUN_140203f90(spref);
    NiAVObject *p3D = workshopGet3D(spref);
    FUN_141d70d60(workshopGet3D(spref), true, 0);
    if (!FUN_1401fc140(spref)) {
      p3D->m_uFlags.Flags &= ~8ULL;
    }
    NiPoint3 grabPtWS;
    FUN_1401fe530(spref, &grabPtWS);
    DAT_1458df604 = (spref->data).Angle.z - arContext.fZAngle;
    if (!FUN_1401f2e00(spref)) {
      FUN_14040be70(spref, 0.0f);
      FUN_14040bf00(spref, 0.0f);
    }
    if (!FUN_1403f8980(spref)) {
      FUN_1401547a0(spref, 0x100, true);
      ((Callback2V)(*(uint64_t *)(*(int64_t *)((TESObjectREFR *)spref) + 0x68)))((uint64_t)((TESObjectREFR *)spref), 0x2000);
    }
    FUN_14020d990(spref, true);
    if (!aMultiSelect) {
      FUN_14020eb00();
      NiPoint3 parentLocation = spref->data.Location;
      float parentZRotation = spref->data.Angle.z;
      ForEachStackedItem1(*spref, ParentTransformVisitor(parentLocation, parentZRotation));
      FUN_14020f9b0();
    }
    DAT_1458df5f3 = false;
    if (workshopIs3DLoaded(spref)) {
      TESObjectCELL *pCell = spref->pParentCell;
      if (pCell) {
        bhkWorld *pBhkWorld = pCell->FUN_1403b49a0();
        if (pBhkWorld) {
          hknpBSWorld *pWorld = (pBhkWorld->spWorldNP).m_pntr;
          if (pWorld) {
            bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::Read);
            DAT_1458dfe00.setEmpty();
            FUN_14022b600((uint64_t)workshopGet3D(spref), TraverseVisitor());
            DAT_1458df5f3 = true;
          }
        }
      }
    }
    Actor *pActor = workshopAsActor(spref);
    if (pActor) {
      FUN_140d8c870(pActor, false, false);
      FUN_140d74000(pActor, true);
      FUN_140d89f50(pActor, true);
    }
    if (FUN_1403f38d0(spref)) {
      FUN_1403f3900(spref, false);
    }
    if (!FUN_1403f4070(spref)) {
      FUN_14020a7d0(&grabPtWS, arContext);
    } else {
      DAT_1458dfe40 = DAT_145c08da0;
      DAT_1458dfe48 = DAT_145c08da8;
      DAT_1458dfe44 = DAT_142c66a68;
    }
    FUN_140181c20((BGSDecalManager*)(DAT_1458d4660), (void*)(&spref));
    if (!aMultiSelect) {
      FUN_140218320(spref);
    }
    {
      WorkshopItemGrabbedEvent ev(spworkshop, spref);
      void *src = (void *)FUN_140229f80();
      FUN_140245dc0(src, reinterpret_cast<Workshop__ItemGrabbedEvent *>(&ev));
    }
  }
  else {
    int *pNavMeshRefCount;
    DynamicNavmesh *pDynNavmesh;
    bool bFlag;
    uint8_t uNavFlag;
    uint32_t uBaseFormID;
    bhkWorld *pBhkWorld;
    void *pTmpPtr;
    TESBoundObject *pBaseObj;
    TESObjectREFR *pRef;
    BGSLocationRefType *apLRT;
    BGSLocation *pLocation;
    BGSNavmeshableObject *pNavmeshable;
    NavMeshHashEntry *pHashEntry;
    TESObjectREFR *pChildRef;
    hknpBSWorld *pWorld;
    uint32_t uHashCRC;
    uint64_t *pEmbeddedNavmesh;
    uint32_t handleBuf;

    if (DAT_1458df5f3) {
      bFlag = FUN_141655110(&DAT_1458dfe00);
      if ((((bFlag) &&
           workshopBoundsValid()) &&
          (pBhkWorld = workshopGetParentCell(spref)->FUN_1403b49a0(), pBhkWorld != (bhkWorld *)0x0)) &&
         (pWorld = (pBhkWorld->spWorldNP).m_pntr, pWorld != (hknpBSWorld *)0x0)) {
        bhkAutoWorldMark writeMark(pWorld, bhkAutoWorldMark::Write);
        FUN_1414c0960((hknpWorld*)((hknpWorld *)pWorld), &DAT_1458dfe00);
      }
      DAT_1458dfe00.setEmpty();
      DAT_1458df5f3 = false;
    }
    DAT_1458dfe40 = DAT_145c08da0;
    DAT_1458dfe48 = DAT_145c08da8;
    DAT_1458dfe44 = DAT_142c66a68;
    if (!spref) {
      return;
    }
    if (!DAT_1458df5f1) {
      FUN_1401fb390(spref);
    }
    const __m128 current = _mm_load_ps(&spref->data.Location.x);
    AlignedPoint3 previous;
    previous.x = DAT_1458dfe20;
    previous.y = DAT_1458dfe24;
    previous.z = DAT_1458dfe28;
    __m128 difference = _mm_sub_ps(current, _mm_load_ps(&previous.x));
    float x = difference.m128_f32[0], y = difference.m128_f32[1], z = difference.m128_f32[2];
    if (((y*y + x*x) + z*z > DAT_142c5442c) ||
       (fabsf((spref->data).Angle.z - DAT_1458dfe38) > DAT_142c4b198)) {
      WorkshopDeleteArena deleteItems;
      DeleteArenaCapture inner(deleteItems);
      ForEachStackedItem3(spref, inner);
      for (TESObjectREFR *pChildRef : deleteItems) {
        if (pChildRef != (TESObjectREFR *)0x0) {
          if (DAT_1458df790 != (BGSKeyword *)0x0) {
            FUN_140481020(pChildRef, 0, DAT_1458df790);
          }
          TESObjectREFR *const actorRef = pChildRef->cFormType == 0x41 ? pChildRef : nullptr;
          pBaseObj = actorRef ? FUN_14040bc80(pChildRef) : pChildRef->data.pObjectReference;
          uBaseFormID = pBaseObj->iFormID;
          FUN_141b107a0(&uHashCRC, uBaseFormID, 0);
          bool bInSet = false;
          if (((DAT_1436dbda0 != 0) &&
              (pHashEntry = (NavMeshHashEntry *)((uint64_t)(DAT_1436dbd84 - 1U & uHashCRC) * 0x10 +
                                 DAT_1436dbda0), pHashEntry != 0)) &&
             (pHashEntry->next != 0)) {
            do {
              if (pHashEntry->key == uBaseFormID) {
                bInSet = true;
                break;
              }
              pHashEntry = pHashEntry->next;
            } while ((pHashEntry != 0) && (pHashEntry != (NavMeshHashEntry *)DAT_1436dbd90));
          }
          if (bInSet) {
            pTmpPtr = (void *)FUN_140411410((uint64_t)(pChildRef), (uint64_t)(&handleBuf));
            NiPointer<TESObjectREFR> spchild;
            FUN_14000ac90(pTmpPtr, (void*)(&spchild));
            FUN_1402084c0(arContext, (void*)(&spchild), 0);
          } else {
            FUN_140207a30(pChildRef);
          }
        }
      }
      FUN_14020ecf0(arContext, spworkshop);
    }
    else {
      ForEachStackedItem2(*spref, RevertEmptyLambda());
      FUN_14020eb30();
    }
    if (DAT_1458df790 != (BGSKeyword *)0x0) {
      FUN_140481020(spref, 0, DAT_1458df790);
    }
    FUN_14020fb20(*spref, DAT_1458dfda8, (DAT_1458dff16 != '\0') || (DAT_1458dff1c != '\0'));
    FUN_140218740(arContext, *spref, DAT_1458dfe60);
    if (!DAT_1458df5f1) {
      Actor *const actor = workshopAsActor(spref);
      if (!actor) {
        bFlag = FUN_1401f2e00(spref);
        if (bFlag) {
          LocalNiTransform parentXF1;
          FUN_140408850(spref, &parentXF1);
          pRef = spref;
          pDynNavmesh = DAT_1458e0ae8;
          uNavFlag = FUN_1401f3100(spref);
          FUN_1424d75d0(pDynNavmesh, pRef, &parentXF1, uNavFlag);
        }
        else {
          pRef = spref;
          pChildRef = spworkshop;
          FUN_140481020(pRef, pChildRef, DAT_1458dff40);
          apLRT = FUN_140480c40(pRef);
          if (apLRT != (BGSLocationRefType *)0x0) {
            pLocation = FUN_14040eff0(pChildRef);
            FUN_140380450(pLocation, pRef, apLRT);
          }
          LocalNiTransform parentXF2;
          FUN_140408850(spref, &parentXF2);
          BSNavmeshMath__OrientedBoundingBox obb;
          obb.Transform = parentXF2;
          obb.MinLocalPos = reinterpret_cast<const TESObjectREFRBoundsVtbl *>((TESObjectREFR *)spref)->GetBoundMin();
          obb.MaxLocalPos = reinterpret_cast<const TESObjectREFRBoundsVtbl *>((TESObjectREFR *)spref)->GetBoundMax();
          pEmbeddedNavmesh = (uint64_t *)0x0;
          if ((spref != 0) &&
              (pBaseObj = (spref->data).pObjectReference, pBaseObj != 0) &&
              (pNavmeshable = FUN_1402f7880(pBaseObj), pNavmeshable != 0)) {
            FUN_1402f78f0(pNavmeshable, (void*)(&pEmbeddedNavmesh));
          }
          pRef = spref;
          pDynNavmesh = DAT_1458e0ae8;
          uNavFlag = FUN_1401f3100(spref);
          FUN_1424d6c20(pDynNavmesh, pRef, (void*)(&pEmbeddedNavmesh), &obb, uNavFlag);
          if (FUN_1401f4a60(spref, false) || FUN_1401f4c00(spworkshop, spref)) {
            BSNavmeshMath__OrientedBoundingBox originalObb(obb);
            originalObb.Transform.m_Translate.x = DAT_1458dfe20;
            originalObb.Transform.m_Translate.y = DAT_1458dfe24;
            originalObb.Transform.m_Translate.z = DAT_1458dfe28;
            FUN_141b92840(&originalObb.Transform.m_Rotate, DAT_1458dfe38, DAT_1458dfe30, DAT_1458dfe34);
            FUN_1424d7f60(DAT_1458e0ae8, spref->iFormID, &originalObb, false);
          }
          uint64_t *navmesh = pEmbeddedNavmesh;
          if (navmesh != (uint64_t *)0x0) {
            pNavMeshRefCount = (int *)(navmesh + 6);
            if (_InterlockedDecrement((long *)(pNavMeshRefCount)) == 0) {
              ((void (*)(void*, unsigned))(*(void***)navmesh)[0])(navmesh, 1);
            }
          }
        }
      }
      FUN_14020d990(spref, false);
      DAT_1458df615 = !FUN_1403f4070(spref);
      {
        WorkshopItemMovedEvent ev(spworkshop, spref);
        pTmpPtr = (void *)FUN_14022a020();
        FUN_1402460c0(pTmpPtr, reinterpret_cast<Workshop__ItemMovedEvent *>(&ev));
      }
    }
    DAT_1458df5f1 = false;
    FUN_140241160(&DAT_1458dfe60);
  }
}

} // namespace Workshop
