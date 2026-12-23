// src/f4staging/f4blk_141190000_7_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "AITimeStamp.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "Setting.h"
#include <math.h>
#include <float.h>
#include "AITimer.h"

// @f4 0x141197870
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141197870 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float DAT_145ac7a08;   // the current game time
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin;
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax;
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationCheckTime;
static const float fMaxTimeStamp = FLT_MAX;   // Q14: the upper time bound kept as a namespace constant


inline void RestartTimer(AITimer& timer, float duration) { timer.fStartTime = DAT_145ac7a08; timer.fTargetTime = duration; }

class CombatController;
class CombatCoverSearch;
class CombatCoverLocation;
class HandleManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingRequest;

// Q14: the squared length of a point, written as the engine's inline point product
inline float SqrLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

// Q14: the smaller of two values, the engine's inline minimum
template <class T> inline T Min(T aA, T aB)
{
    return aA < aB ? aA : aB;
}

// Q14: the larger of two values, the engine's inline maximum
template <class T> inline T Max(T aA, T aB)
{
    return aA > aB ? aA : aB;
}

enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_EYE = 2 };

class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: retained Actor const-handle overload, also emitted out of line.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;   // the null handle

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? DAT_1438cce04 : ahObject).iBits; // Q14: the handle bits copied as a plain value
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    float fMinRange;
    float fMaxRange;
};

class BGSWorldLocation
{
public:
    BGSWorldLocation() {}
    BGSWorldLocation(const NiPoint3& aPoint, TESForm* apSpace) : Point(aPoint), pSpace(apSpace) {}
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatSearchLocation
{
public:
    enum TYPE {};
    CombatSearchLocation() : WorldLoc(NiPoint3::ZERO, 0)
    {
        hActor.iBits = 0;
        fTimeStamp.fTimeStamp = -FLT_MAX;
        Flags.Flags = 0;
    }

    // Q14: the radius read through the inline accessor
    float GetRadius() const { return fRadius; }

    BGSWorldLocation WorldLoc;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x18
    TYPE eType;   // 0x1c
    AITimeStamp fTimeStamp;   // 0x20
    float fRadius;   // 0x24
    CombatFlagsT<unsigned int> Flags;   // 0x28
};

struct FindTriangleForLocationFilter
{
public:
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool unknown008();
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    unsigned char ucTraversalFlags;
    float fMinZ;
    float fMaxZ;
};

class BSNavmeshInfo;
class BSTArrayHeapAllocator;
template <class T0, class T1> class BSTArray;

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

class CombatCoverSearchData
{
public:
    CombatCoverSearchData(CombatController* apCombatController, CombatFlagsT<int> aFlags, const CombatRange& arRange, const CombatRange& arCoverRange);
    ~CombatCoverSearchData();
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
};

class CombatCoverSearch : public NiRefObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);

    // Q14: the search location update, kept as the inline member the code reads like
    void SetSearchLocation(const NiPoint3& arLocation)
    {
        SearchOffset += arLocation - SearchLocation;
        SearchLocation = arLocation;
        Flags.Flags |= 0x40000;
    }

    uint32_t unk010;
    CombatFlagsT<unsigned int> Flags;   // 0x14
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint32_t unk048;
    NiPoint3 SearchLocation;   // 0x4c
    NiPoint3 SearchOffset;   // 0x58
    uint32_t unk064;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
};

class CombatCoverLocation : public NiRefObject
{
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    NiPoint3 Location;   // 0x80
    NiPoint3 SecondLocation;   // 0x8c, second point copied by Initialize
};

class CombatCoverSearchResult : public NiRefObject
{
public:
    CombatCoverSearchResult(CombatCoverSearch* apCoverSearch);
    bool GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation);
    uint64_t unk010;
    uint64_t unk018;
};

class CombatPathController : public NiRefObject
{
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afMinDistance, float afMaxDistance, float afMinTime, float afMaxTime);
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
};

class CombatAimController : public NiRefObject
{
public:
    enum PRIORITY { PRIORITY_NORMAL = 2 };
    CombatAimController(CombatController* apCombatController, PRIORITY aePriority, const NiPoint3& arLocation);
    void Start();
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
};

class CombatPathingRequest
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint8_t unk080;
    uint8_t unk081;
    uint8_t unk082;
    uint8_t bUseGoalDistance : 1;
    uint8_t bGoalDistanceSet : 1;
    uint32_t unk084;
    uint32_t unk088;
    float fGoalDistance;   // 0x8c
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    float fMinGoalDistance;   // 0xc0
};

class CombatPathingGoalPolicyInvestigateLocation
{
public:
    void SetData(CombatCoverSearch* apCoverSearch, float afDistance);
    uint64_t unk000;
};

class CombatPathingSearchPolicyStandard;

class CombatPathingRequestInvestigate
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    CombatPathingGoalPolicyInvestigateLocation GoalPolicy;   // 0x168
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingRequestInvestigate* pRequest;   // 0x0
    TGoalPolicy GoalPolicy;   // 0x8
};

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;
};

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

// src: native request-type cache and one-time initialization gate.
extern unsigned int DAT_145ada044;
extern unsigned int DAT_145ada040;
// src: retained cover-search ownership assignments.
NiPointer<CombatCoverSearch>& FUN_1408b3cb0(NiPointer<CombatCoverSearch>& target, CombatCoverSearch* value);
NiPointer<CombatCoverSearchResult>& FUN_1408b3d30(NiPointer<CombatCoverSearchResult>& target, CombatCoverSearchResult* value);

class CombatPathRequestRotatePath
{
public:
    static unsigned int GetClassType()
    {
        if (!(DAT_145ada044 & 1)) {
            DAT_145ada044 |= 1;
            DAT_145ada040 = CombatObjectBase::GenerateClassType("CombatPathRequestRotatePath");
        }
        return DAT_145ada040;
    }
};

class CombatPath : public NiRefObject
{
public:
    enum STATE {};
    enum SPEED {};
    virtual ~CombatPath();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual void* GetPathDestination(unsigned int auiIndex);
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex);
    virtual CombatPathingRequest* GetRequest() const;
    virtual BSPathingRequest* GetPathingRequest() const;
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;

    // Q14: the finished-state test, kept as the inline member the code reads like
    bool QFinished() const
    {
        return eState == 1 || eState == 3 || eState == 7 || eState == 9;
    }

    void AddPathController(CombatPathController* apController);
    void RemovePathController(CombatPathController* apController);
    template <class T> T* GetPathDestination();
    template <class T> T* GetPathRequest();
    template <class T> T* GetPathController() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    STATE eState;   // 0x14
    STATE eLastState;   // 0x18
    SPEED eSpeed;   // 0x1c
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer<CombatPathController> spPathController;   // 0x30
    CombatFlagsT<unsigned int> Flags;   // 0x38
};

class CombatGroup
{
public:
    void InvestigatedSearchLocation(const BGSWorldLocation& arLocation);
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;   // 0x40
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x6c
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    Actor* pCachedAttacker;   // 0x178
    Actor* pCachedTarget;   // 0x180
};

class CombatBehaviorController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    CombatController* pCombatController;   // 0x68
};

struct CombatBehaviorStackFrame
{
    uint64_t unk000;
    unsigned int uiDataOffset;   // 0x8
    unsigned int unk00c;
};

class CombatBehaviorStack
{
public:
    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(unsigned int auiFrame) { return reinterpret_cast<T*>(pDataBuffer + GetFrames()[auiFrame].uiDataOffset); }

    char* pDataBuffer;   // 0x0
    uint64_t unk008;
    unsigned int uiCapacity : 31;   // 0x10
    unsigned int bLocal : 1;
    unsigned int unk014;
    union
    {
        CombatBehaviorStackFrame* pHeap;   // 0x18
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
        CombatBehaviorStack* pStack;
        unsigned int uiIndex;
    };

    void SetFailed(bool abFailed);
    void Ascend();
    // Q14: the thread's combat controller, read through the inline accessor
    CombatController* GetCombatController() const { return pController->pCombatController; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ObjectPtr ContextPtr;   // 0x128
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pController;   // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the current combat behaviour thread

class CombatBehaviorContextSearch
{
public:
    bool FindSearchLocation(CombatSearchLocation& arSearchLocation);
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x0
    BGSWorldLocation InvestigateLocation;   // 0x8
};

template <class TContext, class TParent>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

class CombatBehaviorAction : public CombatBehaviorContextChild<CombatBehaviorContextSearch, CombatBehaviorAction>
{
};

class CombatBehaviorSearchAction : public CombatBehaviorAction
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

extern Pathing* DAT_1458cd038;   // the pathing singleton

namespace CombatCoverActorUtilities
{
    bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arLocation);
    bool CheckCoverAim(Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arLocation);
}

class CombatUtilities
{
public:
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const BGSWorldLocation& arLocation);
};

class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    void Update();

protected:
    bool CheckSearchLocationSeen(Actor* apActor);

public:
    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;   // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x18
    NiPointer<CombatAimController> spAimController;   // 0x20
    AITimer CheckTimer;   // 0x28
    CombatSearchLocation SearchLocation;   // 0x30
    BSPathingLocation SearchPathingLocation;   // 0x60
};

// src: PC_PDB_2019 0x141197870
struct CoverMetric {
    float distanceSquared;
    float combinedRadius;
    CoverMetric(const NiPoint3& center,const CombatSearchLocation& location) {
        distanceSquared = SqrLength(center-location.WorldLoc.Point);
        combinedRadius = location.GetRadius() + fCombatSearchLocationCoverActiveDistance.Float();
    }
    bool overlaps() const { return distanceSquared < combinedRadius * combinedRadius; }
};

void CombatBehaviorSearchLocation::Update()
{
    spPath->Update();
    const CombatPath::STATE eState = spPath->eState; // Q14: the path state read once for both tests
    if (eState == 6)
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0; // Q14: the current thread read once for both calls
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (eState == 5)
    {
        spPath = 0;
    }
    else
    {
        if (spCoverSearchResult && (spPath->eLastState == 1 || spPath->eLastState == 7) && !spPath->QFinished())
        {
            BSPathingLocation pathDestination;
            if (spCoverSearchResult->GetResult(spCoverLocation))
            {
                spPath->AddPathController(new CombatEnterCoverPathController(spCoverLocation, -1.0f, -1.0f, 0.0f, 0.0f));
            }
            else if (spPath->GetPathDestination(pathDestination))
            {
                CombatPathingRequest* pRequest = spPath->GetRequest();
                // Q14: the squared XY distance and the goal distance are named locals for readability
                float fDistanceSquared = (pathDestination.Location.y - SearchLocation.WorldLoc.Point.y) * (pathDestination.Location.y - SearchLocation.WorldLoc.Point.y) +
                                         (pathDestination.Location.x - SearchLocation.WorldLoc.Point.x) * (pathDestination.Location.x - SearchLocation.WorldLoc.Point.x);
                if (pathDestination.Location == SearchPathingLocation.Location && fDistanceSquared < SearchLocation.fRadius * SearchLocation.fRadius)
                {
                    float fGoalDistance = Max(SearchLocation.fRadius - sqrtf(fDistanceSquared), pRequest->fMinGoalDistance);
                    if (fGoalDistance <= 0.0f)
                        fGoalDistance = fMaxTimeStamp; // Q14: the upper bound read from the namespace constant
                    float& rfGoal = pRequest->fGoalDistance; // Q14: the goal slot named for readability
                    rfGoal = fGoalDistance;
                    pRequest->bUseGoalDistance = false;
                    pRequest->bGoalDistanceSet = true;
                }
                spAimController = new CombatAimController(DAT_146a8c8f0->GetCombatController(), CombatAimController::PRIORITY_NORMAL, SearchLocation.WorldLoc.Point);
                spAimController->Start();
            }
            if (spPath->eState == 8)
                spPath->Start();
            spCoverSearchResult = 0;
        }
        else if (DAT_145ac7a08 - CheckTimer.fStartTime >= CheckTimer.fTargetTime)
        {
            CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
            if (!spCoverLocation && spPath->CheckFinalPathSegment() && CheckSearchLocationSeen(spattacker))
                spPath = 0;
            RestartTimer(CheckTimer, fCombatSearchLocationCheckTime.Float());
        }

        if (spPath && spPath->GetRequestType() != CombatPathRequestRotatePath::GetClassType())
        {
            CombatSearchLocation newSearchLocation;
            if (GetContext()->FindSearchLocation(newSearchLocation))
            {
                CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
                FindTriangleForLocationTraversableFilter filter(spattacker->GetTraversalFlags(), 0.0f, 64.0f);
                BSPathingLocation searchPathingLocation = DAT_1458cd038->MakePathingLocation(newSearchLocation.WorldLoc);
                CombatPathDestinationLocation* pathDestination = spPath->GetPathDestination<CombatPathDestinationLocation>();
                if (pathDestination && SearchPathingLocation.ResolveToClosestNavmeshAndTriangle(filter))
                {
                    if (spCoverLocation)
                    {
                        if (CoverMetric(spCoverLocation->Location,newSearchLocation).overlaps())
                        {
                            CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
                            if (CombatCoverActorUtilities::CheckCoverSafe(spattacker, spCoverLocation, newSearchLocation.WorldLoc.Point) &&
                                CombatCoverActorUtilities::CheckCoverAim(spattacker, spCoverLocation, newSearchLocation.WorldLoc.Point + CombatUtilities::GetTargetAttackOffset(sptarget, ACTOR_LOS_LOCATION_EYE)))
                            {
                                SearchLocation = newSearchLocation;
                                SearchPathingLocation = searchPathingLocation;
                                newSearchLocation.fTimeStamp.fTimeStamp = -FLT_MAX;
                            }
                        }
                    }

                    if (newSearchLocation.fTimeStamp.fTimeStamp > -FLT_MAX && newSearchLocation.fTimeStamp.fTimeStamp < fMaxTimeStamp)
                    {
                        spPath->RemovePathController(spCoverLocation ? spPath->GetPathController<CombatEnterCoverPathController>() : 0);
                        spCoverLocation = 0;
                        SearchLocation = newSearchLocation;
                        SearchPathingLocation = searchPathingLocation;

                        // Q14: the attacker distance is a named local, read by both range bounds and the request data
                        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker, SearchLocation.WorldLoc));
                        FUN_1408b3cb0(spCoverSearch, new CombatCoverSearch(CombatCoverSearchData(DAT_146a8c8f0->GetCombatController(), 0x201,
                            CombatRange(0.0f, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationCoverDistanceMin.Float())),
                            CombatRange(0.0f, SearchLocation.GetRadius() + Min(fDistance * 0.75f, fCombatSearchLocationCoverDistanceMax.Float())))));
                        spCoverSearch->SetSearchLocation(SearchLocation.WorldLoc.Point);
                        FUN_1408b3d30(spCoverSearchResult, new CombatCoverSearchResult(spCoverSearch));

                        CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>* pPathRequest =
                            spPath->GetPathRequest<CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> >();
                        pPathRequest->GoalPolicy.SetData(spCoverSearch, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationLOSDistance.Float()));
                        pPathRequest->pRequest->GoalPolicy.SetData(spCoverSearch, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationLOSDistance.Float()));

                        pathDestination->Location = BGSWorldLocation(SearchPathingLocation.Location, SearchLocation.WorldLoc.pSpace);
                        spPath->Flags.Flags |= 1;
                    }
                }
            }
        }
    }

    if (!spPath)
    {
        DAT_146a8c8f0->ContextPtr.Get<CombatBehaviorContextSearch>()->spCoverLocation = static_cast<CombatCoverLocation*>(spCoverLocation); // Q14: assigned through the raw pointer
        DAT_146a8c8f0->ContextPtr.Get<CombatBehaviorContextSearch>()->InvestigateLocation = SearchLocation.WorldLoc;
        DAT_146a8c8f0->pController->pCombatController->pCombatGroup->InvestigatedSearchLocation(SearchLocation.WorldLoc);
        DAT_146a8c8f0->Ascend();
    }
}
}   // namespace f4m_141197870
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
