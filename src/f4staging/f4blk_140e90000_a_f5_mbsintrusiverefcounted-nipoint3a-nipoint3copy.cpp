// src/f4staging/f4blk_140e90000_a_f5_mbsintrusiverefcounted-nipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "AITimeStamp.h"
#include "OBJ_REFR.h"
#include <float.h>
#include <intrin.h>
#include <windows.h>
#include "NiPointer.h"

// @f4 0x140e9ac60
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace f4m_140e9ac60 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

class Actor;
class ActorPackage;
class AIProcess;
class BGSGrassManager;
class BGSKeyword;
class BGSLocation;
class BGSSaveLoadManager;
class BGSStoryTeller;
class BSAnimationGraphManager;
class BSNavmeshInfo;
class BSPathingCell;
class DoorTeleportData;
class ExtraDataList;
class HandleManager;
class IOManager;
class NiAVObject;
class Pathing;
class PathingLockData;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class TESPackage;
class TESWaterSystem;
class TESWorldSpace;
struct BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace BSJobs { class JobList; }
template <class T> class BSTEventSource;
template <class T, class Manager> class BSPointerHandleManagerInterface;

class NiAVObject : public NiRefObject
{
};

enum DifficultyLevel
{
    DifficultyLevelUnknown6 = 6
};

enum PACK_MAX_SPEED
{
    PACK_MAX_SPEED_UNKNOWN = 0
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_UNKNOWN5 = 5
};

enum MEM_CONTEXT
{
    MC_HAVOK = 50
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
extern uint32_t DAT_14372bbb0;
extern float DAT_142c48d68;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
    BSPointerHandle& operator=(const Handle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
    bool operator!=(const Handle& rhs) const
    {
        return this->iBits != rhs.iBits;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        Policy<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    template <class T>
    void VisitActiveGraph(const T& arFunctorC) const;
};

namespace BShkbUtils
{
    struct GraphInspectionConfiguration
    {
        GraphInspectionConfiguration() :
            fOffsetTime(0.0f),
            bCheckClips(false),
            bCheckStateMachines(false),
            bUpdateBehavior(false),
            bRecurseAllBlenderChildren(false),
            bCheckModifiers(false),
            bInitiallyInactive(false),
            bCheckAllMSGChildren(false),
            bActivateWhileRecursing(false),
            bRestoring(false)
        {}

        float fOffsetTime;
        bool bCheckClips;
        bool bCheckStateMachines;
        bool bUpdateBehavior;
        bool bRecurseAllBlenderChildren;
        bool bCheckModifiers;
        bool bInitiallyInactive;
        bool bCheckAllMSGChildren;
        bool bActivateWhileRecursing;
        bool bRestoring;
    };
}

namespace
{
    inline float FloatTrim(float afVal)
    {
        return static_cast<float>(static_cast<int>(afVal));
    }

    inline float FloatFloor(float afVal)
    {
        float fTrim = FloatTrim(afVal);
        if (afVal - fTrim < 0.0f)
            return fTrim - 1.0f;
        return fTrim;
    }

    inline int FloatToIntFloor(float afVal)
    {
        return static_cast<int>(FloatFloor(afVal));
    }

    inline int WorldToCellCoord(float afVal)
    {
        return FloatToIntFloor(afVal) >> 12;
    }

    inline float CellToWorldCoord(short asCoord)
    {
        return static_cast<float>(static_cast<int>(asCoord) << 12);
    }

    inline void BSSleep(unsigned long auiMilliseconds)
    {
        Sleep(auiMilliseconds);
    }

    template <class T>
    inline T* GetFormAsTypeChecked(TESForm* apForm)
    {
        return (apForm && apForm->cFormType == T::eFormType) ? static_cast<T*>(apForm) : 0;
    }

    struct ResetGraphJigglerModifiersFunctor
    {
        ResetGraphJigglerModifiersFunctor() : JigglerInspectionConfig()
        {
            JigglerInspectionConfig.bCheckModifiers = true;
        }

        BShkbUtils::GraphInspectionConfiguration JigglerInspectionConfig;
    };

    void ClearAllWaterEffects();
}

namespace AnimationSystemUtils
{
    template <class T>
    struct VisithkbGraphFunctor
    {
        VisithkbGraphFunctor(T& arFunctor) : rFunctor(arFunctor) {}

        T& rFunctor;
    };
}

extern uint32_t DAT_145ac8ad0;
extern ResetGraphJigglerModifiersFunctor DAT_145ac8ac0;
extern AnimationSystemUtils::VisithkbGraphFunctor<ResetGraphJigglerModifiersFunctor> DAT_145ac8ad8;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arGraphManager) const;
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arGraphManager);
    }

    template <class T>
    void VisitActiveGraph(T& arFunctor)
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->VisitActiveGraph(arFunctor);
    }
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);

    BSSpinLock mLock;
    uint8_t unknown008[0x50];
};

struct PositionPlayerEvent
{
    enum EVENT_TYPE
    {
        PRE_POSITION_PLAYER = 0,
        POSITION_PLAYER_PRE_UPDATE_PACKAGES = 1,
        POSITION_PLAYER_POST_UPDATE_PACKAGES = 2,
        POST_POSITION_PLAYER = 3,
        FINISH_POSITION_PLAYER = 4
    };

    PositionPlayerEvent(EVENT_TYPE aeType, bool abNoLoadScreen)
        : eType(aeType)
        , bNoLoadScreen(abNoLoadScreen)
    {
    }

    EVENT_TYPE eType;
    bool bNoLoadScreen;
};

class BGSKeyword : public TESForm
{
public:
    static const unsigned char eFormType = 4;
};

class bhkWorld;
class hknpBSWorld;

class TESObjectCELL : public TESForm
{
public:
    BGSLocation* GetLocation();
    int GetDataX() const;
    int GetDataY() const;
    bhkWorld* GetbhkWorld() const;
    static void PerformQueuedChildAttaches();

    bool GetInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return GetInterior() ? 0 : pWorldSpace; }

    uint8_t unknown020[0x20];
    unsigned short cCellFlags;
    uint8_t unknown042[0x86];
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainManager
{
public:
    enum UPDATE_TYPE
    {
        NONE = 0,
        PARTIAL = 1,
        FULL = 2,
        CELL_GRID_SHIFT = 3
    };

    void Update(const NiPoint3& arPos, const UPDATE_TYPE& aeUpdateType, bool abForce);
};

class TESWorldSpace : public TESForm
{
public:
    bool IsCoordValidForFixedWorld(const NiPoint3& arCoord) const;
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& arCoord) const;
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arCoord) const;
    BGSTerrainManager* GetTerrainManager(bool abCreateIfNull);
    short QFixedCenterX() const { return sFixedCenterX; }
    short QFixedCenterY() const { return sFixedCenterY; }

    uint8_t unknown020[0x6e];
    short sFixedCenterX;
    short sFixedCenterY;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    bool IsFurniture() const;
    BGSLocation* GetCurrentLocation() const;
    TESWorldSpace* GetWorldSpace() const;
    void ReenableInputForPlayer();

    TESObjectCELL* GetParentCell() const { return pParentCell; }
    void SetLocationOnReferenceSimple(const NiPoint3A& arLocation) { data.Location = arLocation; }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t unknown0f0[0x10];
    ExtraDataList* spExtraList;
    uint8_t unknown108[0x8];
};

class DoorTeleportData
{
public:
    TESWorldSpace* GetTeleportWorldSpace();
    const NiPoint3& GetTeleportPosition();
    TESObjectCELL* GetTeleportCell();
};

class ActorPackage
{
public:
    void ResetFlagsFromBasePackage();
    void SetUseMaxSpeed() { iModifiedPackageFlag |= 0x2000; }

    uint8_t unknown000[0x24];
    unsigned int iModifiedPackageFlag;
};

class TESPackage
{
public:
    void FUN_140718fd0(PACK_MAX_SPEED aeSpeed); // TESPackage::SetMaxSpeed (src: PC_PDB_2019 0x140718fd0)
    void SetUseMaxSpeed() { uiPackFlags |= 0x2000; }
    void SetFlyProceduralFastTravelLand() { usPackFlags2 |= 0x4000; }

    uint8_t unknown000[0x20];
    unsigned int uiPackFlags;
    uint8_t unknown024[0x6];
    unsigned short usPackFlags2;
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    TESPackage* FUN_140e2a710(); // AIProcess::GetPackageThatIsRunning (src: PC_PDB_2019 0x140e2a710)
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahFurniture);
    bool CalculateFurnitureEntryPointandAnimation(Actor& arActor, bool abInstant);
    unsigned int GetFurnitureIndex() const;
    void ClearQueueofGreetings();
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150)
    VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160)
    VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170)
    VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180)
    VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199) VSLOT(200)
    VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204)
    virtual bool PutActorInChairBedQuick(TESObjectREFR* apFurniture, unsigned int auiIndex);
    VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209) VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215)
    VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219) VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224) VSLOT(225)
    VSLOT(226) VSLOT(227) VSLOT(228) VSLOT(229) VSLOT(230) VSLOT(231) VSLOT(232) VSLOT(233) VSLOT(234) VSLOT(235)
    VSLOT(236) VSLOT(237) VSLOT(238) VSLOT(239) VSLOT(240) VSLOT(241) VSLOT(242) VSLOT(243) VSLOT(244) VSLOT(245)
    VSLOT(246) VSLOT(247) VSLOT(248)
    virtual void InitiateGetUpPackage();

    bool IsOnMount() const;
    bool GetMount(NiPointer<Actor>& arspMount) const;
    bool ReserveFurniture(TESObjectREFR* apFurniture);
    void InitiateLandingPackage(TESObjectREFR* apDest, bool abFirst, bool abSecond, bool abThird, const bool abFourth);
    void StopInteractingQuick(bool abFirst, bool abSecond, bool abThird);
    void ClearAttackStates();

    bool IsInFlyMoveState() const { return (uiActorState & 0x1c000) == 0x8000; }
    AIProcess* GetCurrentAIProcess() const { return pCurrentProcess; }

    uint8_t unknown110[0x20];
    unsigned int uiActorState;
    uint8_t unknown134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x490 - 0x308];
};

struct PLAYER_TARGET_LOC
{
    friend class PlayerCharacter;
private:
    void Reset()
    {
        pWorld = 0;
        pInterior = 0;
        pTransitionTel = 0;
        Location = NiPoint3::ZERO;
        Angle = NiPoint3::ZERO;
        pWalkThroughDoor = 0;
        pfnArrivalFunc = 0;
        iArrivalFuncData = 0;
        hFurnitureRef = DAT_1438cce04;
        hFastTravelMarker = DAT_1438cce04;
        fFastTravelDist = 0.0f;
        bResetWeather = false;
        bAllowAutoSave = true;
        bSkyTransition = false;
        bIsValid = false;
        bPreventLoadMenu = false;
    }
public:
    PLAYER_TARGET_LOC() :
        pWorld(0),
        pInterior(0),
        pTransitionTel(0),
        Location(NiPoint3::ZERO),
        Angle(NiPoint3::ZERO),
        pWalkThroughDoor(0),
        pfnArrivalFunc(0),
        iArrivalFuncData(0),
        hFurnitureRef(),
        hFastTravelMarker(),
        fFastTravelDist(0.0f),
        bResetWeather(false),
        bAllowAutoSave(true),
        bPreventLoadMenu(false),
        bSkyTransition(false),
        bIsValid(false)
    {
        hFurnitureRef = DAT_1438cce04;
        hFastTravelMarker = DAT_1438cce04;
    }

    bool QIsValid() const { return bIsValid; }

    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void (*pfnArrivalFunc)(int64_t);
    int64_t iArrivalFuncData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurnitureRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
};

class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abRespectMinUse);
    virtual ~PathingLockData();

    uint8_t unknown010[0x38];
};

class BSPathing
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
        DOOR_LOCK_DISPOSITION_UNKNOWN0 = 0
    };
};

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    float ComputeTeleportDoorPathLength(const BSPathingLocation& arFromLocation, const BSPathingLocation& arToLocation, float afMaxLength, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition);
};

class Sky
{
public:
    void Update(float afDelta);
    void StartSkyBlend();
    void ForceNextRoom() { uiFlags |= 0x100; }

    uint8_t unknown000[0x394];
    unsigned int uiFlags;
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abFlag);
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiX, int aiY);
    void ShowLoadingMenu(BGSLocation* apLocation, bool abFirst, bool abSecond);
    void HideLoadingMenu(BGSLocation* apLocation, bool abFirst, float afFade, bool abSecond);
    void ClearAllCells(bool abFirst, bool abSecond);
    void PreloadWorld(TESWorldSpace* apWorldSpace, int aiX, int aiY, bool abFlag);
    void PreloadInterior(TESObjectCELL* apCell);
    void UpdateFadeNodesForAttachedCells();
    void UpdateCellAnimations(BSJobs::JobList* apJobs);
    Sky* GetSky() const { return pSky; }

    uint8_t unknown000[0x98];
    Sky* pSky;
};

class ProcessLists : public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void StopCombatandAlarmonActor(Actor* apActor, bool abFlag);
    void ChangeProcessLevelTempList();
    bool InitPackageLocationsStillWaitingP() const;
    void ProcessInitPackageLocationsQueue();
    void RebuildActorsCloseToPlayer();
    void SkipHighListFadeIn();
};

class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RunStartUpQuests();
    void FindQuestsForAllEventsInQueue();
    void UpdateRunningQuests(BSJobs::JobList* apJobs);
};

class BGSSaveLoadManager
{
public:
    enum QUEUED_TASK
    {
        QUEUED_TASK_UNKNOWN1 = 1
    };

    void Autosave();
    void QueueSaveLoadTask(QUEUED_TASK aeTask);
};

class TaskQueueInterface
{
public:
    void FlushQueues();
};

class Main
{
public:
    static void DoBeforeNewOrLoad();
    static void ForceDegradeAllTextures();
    static void ForceUpdateTextures();
};

class VertibirdMenu
{
public:
    static void OnBeginFastTravel();
};

class IOManager
{
public:
    void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
    void LoadAllQueuedPriorities() { LoadQueuedPriority(IO_TASK_PRIORITY_UNKNOWN5); }
};

class TESWaterSystem : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SetUnderwaterVariables(bool abFirst, float afValue);
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ProcessAttachQueue();
};

class MemoryLevelManager
{
public:
    void FreeReleasedObjects() const;
};

class TESTrapListener
{
public:
    static TESTrapListener* GetListener(TESObjectREFR* apRef);
    void ForceUpdateAll() { bForceUpdateAll = true; }

    uint8_t unknown000[0x20];
    bool bForceUpdateAll;
};

class ExtraDataList
{
public:
    void RemoveTrespassPackage();
};

struct GlobalFlagsObject
{
    uint8_t unknown000[0x360];
    unsigned int uiFlags;
};

class UI : public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QMessageBoxMenu();
    const BSFixedString& QFaderMenu();
}

struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

// src: PC_PDB_2019 0x14000ab60
// proven body, kept copy 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = DAT_1438cd030[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}

template <class Manager>
class BSPointerHandleSmartPointer;

template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    using NiPointer<TESObjectREFR>::operator=;
};

class PlayerCharacter : public Actor
{
public:
    bool HandlePositionPlayerRequest();
    void GoToInteriorPrison();
    void GoToOutsidePrisonMarker();
    bool GetCanTravelToDestByFlyingMount(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDest) const;
    DifficultyLevel GetDifficultyLevel() const;
    void FastTravel(TESObjectREFR* apDest, PLAYER_TARGET_LOC& arTargetLoc);
    void InitiateWalkThroughDoor(TESObjectREFR* apDoor);
    void CheckForQuestTargetUpdate(TESObjectREFR* apRef);
    void SetSleeping(bool abSleeping) { bIsSleeping = abSleeping; }
    void SetIdleChatter(bool abIdleChatter) { bIdleChatter = abIdleChatter; }
protected:
    void PositionPlayer(const NiPoint3& arPosition, const NiPoint3& arRotation, TESObjectCELL* apCell, bool abInstant);
    void PositionPlayerExterior(const NiPoint3& arPosition, const NiPoint3& arRotation, TESWorldSpace* apWorldSpace, bool abInstant);
public:
    uint8_t unknown490[0x578 - 0x490];
    BSTEventSource<PositionPlayerEvent> PositionPlayerEventSource;
    uint8_t unknown5d0[0x8e8 - 0x5d0];
    PLAYER_TARGET_LOC kQueuedTargetLoc;
    PLAYER_TARGET_LOC QueuedFlightLoc;
    uint8_t unknown9a8[0xa1c - 0x9a8];
    AITimeStamp UsingTeleportDoorTimeStamp;
    uint8_t unknowna20[0xa30 - 0xa20];
    unsigned int iJailSentence;
    uint8_t unknowna34[0xb6c - 0xa34];
    unsigned int uiSleepSeconds;
    uint8_t unknownb70[0xc70 - 0xb70];
    NiPointer<NiAVObject> spTargeted3D;
    uint8_t unknownc78[0xdfc - 0xc78];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
};

extern UI* DAT_1458d0898;
extern ProcessLists* DAT_1458cee98;
extern bool DAT_143795db0;
extern TESForm* DAT_1458df120;
extern TaskQueueInterface* DAT_145ac64f0;
extern TES* DAT_145aa4288;
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern BGSStoryTeller* DAT_1458d0778;
extern BGSSaveLoadManager* DAT_145a735c8;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;
extern Pathing* DAT_1458cd038;
extern bool DAT_145aa425c;
extern bool DAT_1458d08c0;
extern bool DAT_1437825f8;
extern IOManager* DAT_145fff088;
extern BGSGrassManager* DAT_1458d0a98;
extern TESWaterSystem* DAT_1458d0ab0;
extern GlobalFlagsObject* DAT_145a73360;
extern bool DAT_1438c4e44;
extern uint32_t DAT_1467219a4;
extern bool DAT_1438c4e45;

inline UI& GetUIInstance() { return *DAT_1458d0898; }
inline ProcessLists& GetProcessListsInstance() { return *DAT_1458cee98; }
inline Pathing& GetPathingInstance() { return *DAT_1458cd038; }
inline BGSStoryTeller& GetStoryTellerInstance() { return *DAT_1458d0778; }
inline BGSGrassManager& GetGrassManagerInstance() { return *DAT_1458d0a98; }
inline TESWaterSystem& GetWaterSystemInstance() { return *DAT_1458d0ab0; }

class hknpWorld
{
public:
    void commitAddBodies();
};

class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d6d890() const; // hknpBSWorld::markForWrite (src: PC_PDB_2019 0x141d6d890)
    void FUN_141d6d8b0() const; // hknpBSWorld::unmarkForWrite (src: PC_PDB_2019 0x141d6d8b0)
    void FUN_141d6d8d0() const; // hknpBSWorld::markForRead (src: PC_PDB_2019 0x141d6d8d0)
    void FUN_141d6d8f0() const; // hknpBSWorld::unmarkForRead (src: PC_PDB_2019 0x141d6d8f0)
};

class bhkWorld
{
public:
    hknpBSWorld* AccessNPWorld() { return pWorld; }

    uint8_t unknown000[0x60];
    hknpBSWorld* pWorld;
};

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        Read = 0,
        Write = 1,
        Empty = 2
    };

    bhkAutoWorldMark(const hknpBSWorld* apWorld, MarkType aeMark)
        : pWorld(apWorld)
        , eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            MarkWorld();
        }
        else
        {
            pWorld = 0;
            eMark = Empty;
        }
    }

    ~bhkAutoWorldMark()
    {
        UnmarkWorld();
    }

    void MarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->FUN_141d6d8d0();
            else
                pWorld->FUN_141d6d890();
        }
    }

    void UnmarkWorld() const
    {
        if (pWorld)
        {
            if (eMark == Read)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
            pWorld = 0;
            eMark = Empty;
        }
    }

    mutable const hknpBSWorld* pWorld;
    mutable MarkType eMark;
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext()
    {
        Leave();
    }

    void Enter(MEM_CONTEXT aMemContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = static_cast<uint32_t>(aMemContext);
    }

    void Leave()
    {
        DAT_146a8c9c0 = static_cast<uint32_t>(iOldMemContext);
    }

    MEM_CONTEXT iOldMemContext;
};

// The function-local statics resetJigglerFunc / visithkbJigglerFunctor (guard bits 1 and 2) are not in the shared
// symbol map, so their inlined initialisation is spelled out on the game's addresses (guard DAT_145ac8ad0,
// objects DAT_145ac8ac0 / DAT_145ac8ad8).
// src: PC_PDB_2019 0x140e9ac60
bool PlayerCharacter::HandlePositionPlayerRequest()
{
    bool bResult = false;

    if (GetUIInstance().GetMenuOpen(InterfaceStrings::QMessageBoxMenu()))
        return false;

    if (GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0 && kQueuedTargetLoc.QIsValid() && kQueuedTargetLoc.hFastTravelMarker != DAT_1438cce04)
    {
        kQueuedTargetLoc.Reset();
        return false;
    }

    if (bGoToJailQueued)
    {
        if (!IsOnMount())
        {
            if (iJailSentence > 0)
                GoToInteriorPrison();
            else
                GoToOutsidePrisonMarker();
            bGoToJailQueued = false;
            GetProcessListsInstance().StopCombatandAlarmonActor(this, false);
        }
    }

    if (kQueuedTargetLoc.QIsValid() && QueuedFlightLoc.QIsValid())
        QueuedFlightLoc.Reset();

    if (kQueuedTargetLoc.QIsValid() || QueuedFlightLoc.QIsValid())
    {
        ClearAllWaterEffects();
        PLAYER_TARGET_LOC* pTargetLoc = kQueuedTargetLoc.QIsValid() ? &kQueuedTargetLoc : &QueuedFlightLoc;
        if (DAT_143795db0 && GetCanTravelToDestByFlyingMount(pTargetLoc->hFastTravelMarker))
        {
            NiPointer<Actor> spmount;
            if (GetMount(spmount))
            {
                if (spmount->IsInFlyMoveState())
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptravelDestination(pTargetLoc->hFastTravelMarker);
                    if (sptravelDestination != 0)
                    {
                        BGSKeyword* pKeyword = GetFormAsTypeChecked<BGSKeyword>(DAT_1458df120);
                        TESObjectREFR* pLinkedRef = sptravelDestination->GetLinkedRef(pKeyword);
                        if (!pLinkedRef)
                            pLinkedRef = sptravelDestination->GetLinkedRef(0);
                        if (pLinkedRef)
                            sptravelDestination = pLinkedRef;
                        bool bIsFurniture = sptravelDestination->IsFurniture();
                        if (!bIsFurniture || spmount->ReserveFurniture(sptravelDestination))
                        {
                            spmount->InitiateLandingPackage(sptravelDestination, false, !bIsFurniture, false, false);
                            AIProcess* pProcess = spmount->GetCurrentAIProcess();
                            if (pProcess)
                            {
                                ActorPackage* pActorPackage = pProcess->GetActorPackageThatIsRunning();
                                pActorPackage->SetUseMaxSpeed();
                                TESPackage* pPackage = pProcess->FUN_140e2a710();
                                pPackage->SetUseMaxSpeed();
                                pPackage->SetFlyProceduralFastTravelLand();
                                pPackage->FUN_140718fd0((PACK_MAX_SPEED)DAT_14372bbb0);
                                pActorPackage->ResetFlagsFromBasePackage();
                                VertibirdMenu::OnBeginFastTravel();
                            }
                        }
                    }
                    QueuedFlightLoc.Reset();
                }
                else if (!QueuedFlightLoc.QIsValid())
                {
                    spmount->InitiateGetUpPackage();
                    QueuedFlightLoc = kQueuedTargetLoc;
                }
                kQueuedTargetLoc.Reset();
            }
        }
    }

    bool bShouldFreeReleasedObjects = false;
    if (kQueuedTargetLoc.QIsValid())
    {
        DAT_145ac64f0->FlushQueues();
        PLAYER_TARGET_LOC localTargetLoc = kQueuedTargetLoc;
        kQueuedTargetLoc.Reset();
        UsingTeleportDoorTimeStamp.fTimeStamp = -FLT_MAX;
        ReenableInputForPlayer();
        Main::DoBeforeNewOrLoad();
        DAT_145aa425c = true;
        if (!DAT_145aa4388->IsOnMount())
            DAT_145aa4388->StopInteractingQuick(true, true, true);

        bool bFaderMenuClosed = true;
        bool bInteriorPathTaken = false;
        bool bIsInterior = (GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0) || (localTargetLoc.pInterior && (((unsigned char)(localTargetLoc.pInterior->iFormFlags >> 4)) & 1) != 0);

        BGSLocation* pLocation = 0;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfastTravel(localTargetLoc.hFastTravelMarker);
        if (bIsInterior || (localTargetLoc.bPreventLoadMenu && localTargetLoc.pInterior))
        {
            DAT_1458d08c0 = true;
            bInteriorPathTaken = true;
        }
        else
        {
            bShouldFreeReleasedObjects = true;
            if (localTargetLoc.bPreventLoadMenu)
            {
                localTargetLoc.bPreventLoadMenu = false;
                bFaderMenuClosed = !GetUIInstance().GetMenuOpen(InterfaceStrings::QFaderMenu());
            }
        }

        bool bDestLoaded = false;
        if (spfastTravel)
        {
            if (localTargetLoc.bAllowAutoSave && DAT_1437825f8 && GetDifficultyLevel() != DifficultyLevelUnknown6)
                DAT_145a735c8->Autosave();
            pLocation = spfastTravel->GetCurrentLocation();
            float fBestPathLength = DAT_142c48d68;
            TESObjectREFR* pCandidate = spfastTravel->GetLinkedRef(0);
            TESObjectREFR* pDest = spfastTravel->GetLinkedRef(0);
            while (pDest)
            {
                float fPathLength = 0.0f;
                {
                    PathingLockData playerLockData(DAT_145aa4390, true);
                    fPathLength = GetPathingInstance().ComputeTeleportDoorPathLength(GetPathingInstance().MakePathingLocation(this), GetPathingInstance().MakePathingLocation(pDest), 0.0f, &playerLockData, BSPathing::DOOR_LOCK_DISPOSITION_UNKNOWN0);
                    if (fPathLength < fBestPathLength)
                    {
                        pCandidate = pDest;
                        fBestPathLength = fPathLength;
                    }
                }
                pDest = pDest->GetLinkedRef(0);
            }
            if (pCandidate)
            {
                SetLocationOnReferenceSimple(spfastTravel->data.Location);
                spfastTravel = pCandidate;
                if (!pLocation)
                    pLocation = pCandidate->GetCurrentLocation();
            }
            else
            {
                PathingLockData playerLockData(DAT_145aa4390, true);
                fBestPathLength = GetPathingInstance().ComputeTeleportDoorPathLength(GetPathingInstance().MakePathingLocation(this), GetPathingInstance().MakePathingLocation(spfastTravel), 0.0f, &playerLockData, BSPathing::DOOR_LOCK_DISPOSITION_UNKNOWN0);
            }
            localTargetLoc.fFastTravelDist = fBestPathLength;
            TESObjectCELL* pDestCell = spfastTravel->GetParentCell();
            if (pDestCell)
            {
                if (pDestCell->GetInterior())
                    bDestLoaded = DAT_145aa4288->IsCellLoaded(pDestCell, false);
                else
                    bDestLoaded = DAT_145aa4288->AllCellsInGridLoaded(pDestCell->GetWorldSpace(), pDestCell->GetDataX(), pDestCell->GetDataY());
            }
        }
        else if (localTargetLoc.pWorld)
        {
            if (!localTargetLoc.pWorld->IsCoordValidForFixedWorld(localTargetLoc.Location))
            {
                localTargetLoc.Location.x = CellToWorldCoord(localTargetLoc.pWorld->QFixedCenterX());
                localTargetLoc.Location.y = CellToWorldCoord(localTargetLoc.pWorld->QFixedCenterY());
            }
            pLocation = localTargetLoc.pWorld->GetLocationForWorldCoord(localTargetLoc.Location);
            TESObjectCELL* pCell = localTargetLoc.pWorld->GetCellFromWorldCoord(localTargetLoc.Location);
            if (pCell)
                bDestLoaded = DAT_145aa4288->AllCellsInGridLoaded(pCell->GetWorldSpace(), pCell->GetDataX(), pCell->GetDataY());
        }
        else if (localTargetLoc.pInterior)
        {
            pLocation = localTargetLoc.pInterior->GetLocation();
            bDestLoaded = true;
        }

        DAT_145aa4288->ShowLoadingMenu(pLocation, bDestLoaded, false);
        if (bShouldFreeReleasedObjects && !bDestLoaded && !(GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0))
            DAT_145aa4288->ClearAllCells(true, false);
        GetStoryTellerInstance().RunStartUpQuests();
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::PRE_POSITION_PLAYER, bIsInterior));
        bPositioning = true;
        if (localTargetLoc.bSkyTransition)
        {
            DAT_145aa4288->GetSky()->Update(0.0f);
            DAT_145aa4288->GetSky()->StartSkyBlend();
        }
        DAT_1438c4e44 = false;
        DAT_1467219a4 = 0;
        DAT_1438c4e45 = true;
        spTargeted3D = 0;
        if (spfastTravel && DAT_145aa4388->Get3D())
        {
            Main::ForceDegradeAllTextures();
            DAT_145aa4388->FastTravel(spfastTravel, localTargetLoc);
            bResult = true;
        }
        else
        {
            if (spfastTravel)
            {
                localTargetLoc.pWorld = spfastTravel->GetWorldSpace();
                localTargetLoc.Location = spfastTravel->data.Location;
                localTargetLoc.Angle = spfastTravel->data.Angle;
                localTargetLoc.bResetWeather = true;
            }
            if (localTargetLoc.pWorld || localTargetLoc.pInterior)
            {
                if (localTargetLoc.pWorld)
                {
                    if (GetParentCell() && !GetParentCell()->GetInterior())
                        Main::ForceDegradeAllTextures();
                    PositionPlayerExterior(localTargetLoc.Location, localTargetLoc.Angle, localTargetLoc.pWorld, localTargetLoc.bResetWeather);
                    pLocation = localTargetLoc.pWorld->GetLocationForWorldCoord(localTargetLoc.Location);
                }
                else
                {
                    PositionPlayer(localTargetLoc.Location, localTargetLoc.Angle, localTargetLoc.pInterior, localTargetLoc.bResetWeather);
                    pLocation = localTargetLoc.pInterior->GetLocation();
                }
                if (localTargetLoc.pfnArrivalFunc)
                    localTargetLoc.pfnArrivalFunc(localTargetLoc.iArrivalFuncData);
                bResult = true;
            }
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spfurniture(localTargetLoc.hFurnitureRef);
            if (spfurniture)
            {
                if (spfurniture->IsFurniture())
                {
                    pCurrentProcess->SetFurniture(*this, localTargetLoc.hFurnitureRef);
                    if (pCurrentProcess->CalculateFurnitureEntryPointandAnimation(*this, false))
                        PutActorInChairBedQuick(spfurniture, pCurrentProcess->GetFurnitureIndex());
                }
            }
        }

        pCurrentProcess->ClearQueueofGreetings();
        GetProcessListsInstance().ChangeProcessLevelTempList();
        GetStoryTellerInstance().FindQuestsForAllEventsInQueue();
        while (GetProcessListsInstance().InitPackageLocationsStillWaitingP())
        {
            GetProcessListsInstance().ProcessInitPackageLocationsQueue();
            BSSleep(10);
        }
        bPositioning = false;
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::POST_POSITION_PLAYER, bIsInterior));
        if (!localTargetLoc.bPreventLoadMenu)
            DAT_145fff088->LoadAllQueuedPriorities();
        if (GetParentCell())
        {
            bhkWorld* pHavokWorld = GetParentCell()->GetbhkWorld();
            if (pHavokWorld)
            {
                hknpBSWorld* pWorld = pHavokWorld->AccessNPWorld();
                if (pWorld)
                {
                    AutoMemContext tempMemContext50(MC_HAVOK, true, __FILE__, __LINE__);
                    bhkAutoWorldMark writeMark(pWorld, bhkAutoWorldMark::Write);
                    pWorld->commitAddBodies();
                }
            }
        }
        if ((DAT_145ac8ad0 & 1) == 0) { DAT_145ac8ad0 |= 1; ::new (&DAT_145ac8ac0) ResetGraphJigglerModifiersFunctor; }
        if ((DAT_145ac8ad0 & 2) == 0) { DAT_145ac8ad0 |= 2; ::new (&DAT_145ac8ad8) AnimationSystemUtils::VisithkbGraphFunctor<ResetGraphJigglerModifiersFunctor>(DAT_145ac8ac0); }
        VisitActiveGraph(DAT_145ac8ad8);
        if (localTargetLoc.pTransitionTel)
        {
            TESWorldSpace* pTeleportWorldSpace = localTargetLoc.pTransitionTel->GetTeleportWorldSpace();
            if (pTeleportWorldSpace)
            {
                DAT_145aa4288->PreloadWorld(pTeleportWorldSpace, WorldToCellCoord(localTargetLoc.pTransitionTel->GetTeleportPosition().x), WorldToCellCoord(localTargetLoc.pTransitionTel->GetTeleportPosition().y), false);
                if (pTeleportWorldSpace->GetTerrainManager(false))
                    pTeleportWorldSpace->GetTerrainManager(false)->Update(localTargetLoc.pTransitionTel->GetTeleportPosition(), BGSTerrainManager::FULL, true);
            }
            else
            {
                DAT_145aa4288->PreloadInterior(localTargetLoc.pTransitionTel->GetTeleportCell());
            }
        }
        GetStoryTellerInstance().UpdateRunningQuests(0);
        GetGrassManagerInstance().ProcessAttachQueue();
        TESObjectCELL::PerformQueuedChildAttaches();
        DAT_145aa4288->UpdateFadeNodesForAttachedCells();
        if (!bIsInterior)
            Main::ForceUpdateTextures();
        PositionPlayerEventSource.Notify(PositionPlayerEvent(PositionPlayerEvent::FINISH_POSITION_PLAYER, bIsInterior));
        if (!(GetParentCell() && (((unsigned char)(GetParentCell()->iFormFlags >> 4)) & 1) != 0))
            GetProcessListsInstance().SkipHighListFadeIn();
        if (bDoorAutosaveQueued && !localTargetLoc.bSkyTransition)
        {
            TESTrapListener* pListener = TESTrapListener::GetListener(this);
            if (pListener)
                pListener->ForceUpdateAll();
            DAT_145aa4288->UpdateCellAnimations(0);
            DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::QUEUED_TASK_UNKNOWN1);
            bDoorAutosaveQueued = false;
        }
        if (bInteriorPathTaken)
            DAT_1458d08c0 = false;
        if (!localTargetLoc.bPreventLoadMenu)
            DAT_145aa4288->HideLoadingMenu(pLocation, !bFaderMenuClosed, -1.0f, false);
        if (localTargetLoc.pWalkThroughDoor)
            InitiateWalkThroughDoor(localTargetLoc.pWalkThroughDoor);
        if (!localTargetLoc.bSkyTransition)
            DAT_145aa4288->GetSky()->ForceNextRoom();
        DAT_145aa4288->GetSky()->Update(0.0f);
        spExtraList->RemoveTrespassPackage();
    }

    if (bResult)
    {
        if (((unsigned char)(DAT_145a73360->uiFlags >> 1) & 1) == 0)
        {
            SetSleeping(false);
            uiSleepSeconds = 0;
            GetProcessListsInstance().RebuildActorsCloseToPlayer();
        }
        SetIdleChatter(false);
        GetWaterSystemInstance().SetUnderwaterVariables(false, DAT_142c48d68);
        if (bShouldFreeReleasedObjects)
            BSTSingletonImplicit<MemoryLevelManager>::QInstance().FreeReleasedObjects();
        ClearAttackStates();
        DAT_145aa4388->CheckForQuestTargetUpdate(DAT_145aa4388);
    }
    return bResult;
}
}   // namespace f4m_140e9ac60
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")
