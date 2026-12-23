// src/f4staging/f4blk_141180000_d_f5_mnipoint3copy-nipoint3-nirefobjectctor.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// @f4 0x14118db80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
namespace f4m_14118db80 {
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetSpace() const;
};

class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;
};

class HandleManager;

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
    // Q14: the handle manager's lookup, defined in this unit as in the game's header
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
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

// The empty handle (BSUntypedPointerHandle<21,5>::hNull).
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// Q14: the actor handle with a copy constructor (the PDB declares one), so a handle passed by value is a temporary in memory
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// An actor known by its cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    // Q14: the handle taken by value
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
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

// Q14: the upper bound tested first
template <class T>
T Clamp(T aValue, T aLow, T aHigh)
{
    if (aValue > aHigh)
        return aHigh;
    if (aValue < aLow)
        return aLow;
    return aValue;
}

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    // Q14: inline accessor (the class has 25 methods in the PDB, 4 of them kept out of line). Read through it, the
    // value is taken before the other constructor arguments, which is the order the game loads them in.
    float QMaxRange() const { return fMaxRange; }
    // src: PC_PDB_2019 0x141193f30
    float ClampDistance(float afDistance) const { return Clamp(afDistance, fMinRange, fMaxRange); }
    float fMinRange;
    float fMaxRange;
};

class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
    bool bUnk27;
};

class CombatInventory
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    float fMaximumRange;
    float fUnk1B4;
    float fUnk1B8;
    float fPathRadius;
};

class CombatObject : public NiRefObject
{
};

class CombatAimController : public CombatObject
{
public:
    void ClearAim();
    uint64_t unk10;
    NiPoint3 AimLocation;
    uint32_t hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    unsigned int Flags;
};

class CombatAimSource
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual CombatAimController* CreateAimController();
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    CombatState* pState;
    CombatInventory* pInventory;
    uint64_t unk58;
    uint64_t unk60;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    CombatAimSource* pAimSource;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

// CombatController::CheckMovement (PC_PDB_2019 0x1408a10f0, params arWorldLoc, afRadius). The PDB types the location
// as a world location; this caller hands it the address of its point local, so it is declared on the point here.
bool FUN_1408a10f0(const CombatController* apController, const NiPoint3& arWorldLoc, float afRadius);

class CombatBehaviorController
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorFrameRef
{
    uint64_t uiIndex : 32;
    uint64_t uiUnk04 : 32;
};

class CombatBehaviorStack
{
public:
    struct Frame
    {
        void* pNode;
        unsigned int uiDataOffset;
        unsigned int uiUnk0C;
    };
    Frame* QFrames()
    {
        return uiUsingInternalBuffer ? reinterpret_cast<Frame*>(&Buffer) : Buffer.pExternal;
    }
    Frame& GetFrame(unsigned int auiIndex) { return QFrames()[auiIndex]; }
    char* pData;
    uint64_t unk08;
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        Frame* pExternal;
    } Buffer;
};

extern unsigned int DAT_145ad9e60;

// Q14: the y and z floats of NiPoint3::ZERO, which the game references separately
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct CombatBehaviorFramePtr
{
    CombatBehaviorStack* pStack;
    unsigned int uiIndex;
    unsigned int uiUnk0C;
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();
    template <class T>
    T* GetCurrentContext()
    {
        CombatBehaviorFramePtr frame = CurrentFrame;
        return reinterpret_cast<T*>(frame.pStack->pData + frame.pStack->GetFrame(frame.uiIndex).uiDataOffset + DAT_145ad9e60);
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CombatBehaviorFramePtr CurrentFrame;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pBehaviorController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The current AI time.
extern float DAT_145ac7a08;

extern const float DAT_14371f1a8;

// The default path speed.
extern const float DAT_14371f1c0;

// The approach tolerance.
extern const float DAT_14371f118;

// The path check interval.
extern const float DAT_14371f1d8;

class CombatBehaviorContextRangedMovement
{
public:
    AITimer Timer;
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) {}
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatPathDestination
{
};

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const NiPoint3& arPoint, TESForm* apSpace, float afRadius) : Destination(arPoint, apSpace), fRadius(afRadius) {}
    BGSWorldLocation Destination;
    float fRadius;
};

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        kDefault = 0
    };
    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType) {}
    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long uiRefCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint16_t unkB8;
    uint16_t usFlags;
};

class CombatPathingRequest : public BSPathingRequest
{
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPathController : public CombatObject
{
public:
    NiPointer<CombatObject> spPath;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
    virtual ~CombatApproachTargetPathController();
    // Q14: the outer radius is the inner radius plus a tolerance, added in the constructor (after the base is built)
    CombatApproachTargetPathController(ActorHandle ahTarget, float afRadius, float afTolerance)
        : hTarget(ahTarget), fInnerRadius(afRadius), fOuterRadius(afTolerance + afRadius), fPathingDistance(3.402823466e+38f), eSpeed(5)
    {
        UpdateTimer.fStartTime = -3.402823466e+38f;
        UpdateTimer.fTargetTime = -3.402823466e+38f;
        Flags.Flags = 2;
    }
    ActorHandle hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    int eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};


class CombatPath : public CombatObject
{
public:
    virtual void p010();
    virtual void p018();
    virtual void p020();
    virtual void p028();
    virtual void p030();
    virtual void Start();
    virtual void p040();
    virtual void p048();
    virtual void p050();
    virtual void p058();
    virtual void p060();
    virtual void p068();
    virtual void p070();
    virtual void p078();
    virtual void p080();
    virtual CombatPathingRequest* GetPathingRequest() const;
    virtual void p090();
    virtual void p098();
    virtual void p0a0();
    virtual void SetFlags(CombatFlagsT<__int64> aFlags);

    CombatPath(Actor* apActor, CombatFlagsT<__int64> aFlags);
    void AddAvoidNode(const BSPathingAvoidNode& arNode);
    void AddPathController(CombatPathController* apController);
};

NiPointer<CombatPath>& FUN_140863fb0(NiPointer<CombatPath>* apThis, CombatPath* apPath);

class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;
};

extern char DAT_1437d2868;

struct CombatHashMapStandIn
{
    CombatHashMapStandIn() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_1437d2868), pEntries(0) {}
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    uint64_t unk20;
    void* pEntries;
};

struct CombatPathingZeroBlock
{
    CombatPathingZeroBlock() : pUnk00(0), pUnk08(0) {}
    void* pUnk00;
    void* pUnk08;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindAttackLocation(CombatAimController* apAimController, const CombatRange& arOptimalRange, const CombatRange& arMaximumRange)
        : spAimController(apAimController), OptimalRange(arOptimalRange), MaximumRange(arMaximumRange),
          Location1(NiPoint3::ZERO.x, DAT_145c08da4, DAT_145c08da8), Location2(NiPoint3::ZERO.x, DAT_145c08da4, DAT_145c08da8)
 {}
    CombatPathingGoalPolicyFindAttackLocation(const CombatPathingGoalPolicyFindAttackLocation& arOther);
    ~CombatPathingGoalPolicyFindAttackLocation();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiPointer<CombatAimController> spAimController;
    CombatRange OptimalRange;
    CombatRange MaximumRange;
    CombatPathingZeroBlock Zero;
    NiPoint3 Location1;
    NiPoint3 Location2;
    CombatHashMapStandIn Map;
};

class CombatPathingRequestBase;

class CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicy() : pSearch(0) {}
    CombatNavmeshSearch* pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    CombatPathingSearchPolicyStandard()
        : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    static void Release(T* apPtr)
    {
        if (!_InterlockedDecrement(&apPtr->uiRefCount))
            apPtr->DeleteThis(1);
    }
    T* pPtr;
};

template <class TGoal, class TSearch>
class CombatPathingRequestGeneric;

template <class TRequest>
class CombatPathRequest
{
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

template <class TGoal, class TSearch>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<TGoal, TSearch> >
{
public:
    CombatPathRequestGeneric(const TGoal& arGoalData, const TSearch& arSearchData) : GoalData(arGoalData), SearchData(arSearchData) {}
    TGoal GoalData;
    TSearch SearchData;
};


class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase>
class CombatSharedPathT : public TBase
{
public:
    CombatSharedPathT(Actor* apActor, CombatFlagsT<__int64> aFlags);
};

template <class TBase, class TRequest, class TDestination>
class CombatPathT : public TBase
{
public:
    // @f4-second-body 0x14110d990
    CombatPathT(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
        : TBase(apActor, aFlags), Request(arRequest), Destination(arDestination)
    {
    }
    TRequest Request;
    TDestination Destination;
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

bool FUN_1411f96f0(Actor* apActor, CombatFlagsT<__int64> aFlags);


class CombatPathUtilities
{
public:
    template <class TGoal, class TSearch, class TDestination>
    static CombatPath* CreateGenericPath(Actor* apActor, const TGoal& arGoalData, const TSearch& arSearchData,
        const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        return CreateCombatPath(apActor, CombatPathRequestGeneric<TGoal, TSearch>(arGoalData, arSearchData), arDestination, aFlags);
    }

protected:
    static bool CheckUseCoveredPath(Actor* apActor, CombatFlagsT<__int64> aFlags);

    // @f4-second-body 0x14110b080
    template <class TRequest, class TDestination>
    static CombatPath* CreateCombatPath(Actor* apActor, const TRequest& arRequest, const TDestination& arDestination, CombatFlagsT<__int64> aFlags)
    {
        CombatPath* pPath;
        if (CheckUseCoveredPath(apActor, aFlags))
        {
            if (FUN_1411f96f0(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatCoveredPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatCoveredPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        else
        {
            if (FUN_1411f96f0(apActor, aFlags))
                pPath = new CombatPathT<CombatSharedPathT<CombatPath>, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
            else
                pPath = new CombatPathT<CombatPath, TRequest, TDestination>(apActor, arRequest, arDestination, aFlags);
        }
        pPath->SetFlags(aFlags);
        return pPath;
    }
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild : public Action
{
public:
    static Context* GetContext() { return DAT_146a8c8f0->GetCurrentContext<Context>(); }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

// Q14: the timer started through an inline helper (the interval is read first)
static void StartTimer(AITimer& arTimer, float afInterval)
{
    arTimer.fStartTime = DAT_145ac7a08;
    arTimer.fTargetTime = afInterval;
}

static CombatController* GetCombatController()
{
    return DAT_146a8c8f0->pBehaviorController->pCombatController;
}

class CombatBehaviorAcquireOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;
    AITimer CheckPathTimer;
};

// src: PC_PDB_2019 0x14118db80
void CombatBehaviorAcquireOptimalRange::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    CombatHandlePtr<Actor> sptarget(GetCombatController()->GetTarget());
    NiPoint3 targetLocation(NiPoint3::ZERO);
    CombatController* pcombatController = GetCombatController();
    CombatBehaviorContextRangedMovement* pcontext = GetContext();
    if (DAT_145ac7a08 - pcontext->Timer.fStartTime >= pcontext->Timer.fTargetTime && pcombatController->pAimSource
        && pcombatController->pState->GetTargetLastSuspectedLocation(targetLocation))
    {
        CombatRange optimalRange;
        CombatAIFormulas::CalcOptimalRanges(spattacker, targetLocation, optimalRange);
        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker, targetLocation));
        float fOptimalMin = optimalRange.fMinRange;
        if (fDistance > fOptimalMin)
            fOptimalMin = 0.0f;
        optimalRange.fMinRange = fOptimalMin;
        float fMinimumRange = 0.0f;
        if (fDistance <= fOptimalMin)
        {
            fMinimumRange = DAT_14371f1a8 + fDistance;
            if (fMinimumRange >= fOptimalMin)
                fMinimumRange = fOptimalMin;
        }
        CombatRange maximumRange(fMinimumRange, CombatRange(optimalRange.fMaxRange, pcombatController->pInventory->fMaximumRange).ClampDistance(fDistance - DAT_14371f1a8));
        if (FUN_1408a10f0(pcombatController, targetLocation, maximumRange.fMaxRange))
        {
            NiPointer<CombatAimController> spAimController(pcombatController->pAimSource->CreateAimController());
            spAimController->Flags |= 2;
            spAimController->ClearAim();
            CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(spAimController, optimalRange, maximumRange);
            CombatPathDestinationLocation findAttackLocationDestination(targetLocation, sptarget->GetSpace(),
                pcombatController->pInventory->fPathRadius);
            CombatFlagsT<__int64> iFlags = { GetCombatController()->pState->bUnk27 ? 2 : (static_cast<__int64>(static_cast<unsigned int>(DAT_14371f1c0)) << 48) | 0x300008002i64 };
            FUN_140863fb0(&spPath, CombatPathUtilities::CreateGenericPath(spattacker, findAttackLocationGoal,
                CombatPathingSearchPolicyStandard(), findAttackLocationDestination, iFlags));
            float fAvoidRadius = fDistance - 32.0f;
            if (fAvoidRadius >= 192.0f)
                fAvoidRadius = 192.0f;
            float fTargetRadius = sptarget->GetRadius();
            if (fAvoidRadius <= fTargetRadius)
                fAvoidRadius = fTargetRadius;
            spPath->AddAvoidNode(BSPathingAvoidNode(targetLocation, fAvoidRadius, 3.402823466e+38f, BSPathingAvoidNode::kDefault));
            spPath->AddPathController(fDistance > optimalRange.fMinRange ? new CombatApproachTargetPathController(GetCombatController()->hTarget, optimalRange.QMaxRange(), DAT_14371f118) : 0);
            spPath->GetPathingRequest()->usFlags |= 0x10;
            spPath->Start();
            StartTimer(CheckPathTimer, DAT_14371f1d8);
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pthread = DAT_146a8c8f0;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
}
}   // namespace f4m_14118db80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTCTOR_SPECIAL_MEMBERS")
