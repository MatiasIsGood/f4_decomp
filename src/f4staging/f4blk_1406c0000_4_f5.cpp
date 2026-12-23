// src/f4staging/f4blk_1406c0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <float.h>
#include <math.h>

// @f4 0x1406c4630
namespace f4m_1406c4630 {
// One high-process update of the activate procedure: resolves the target, exits power armor or mounts when needed,
// paths to furniture or to the target, then uses the furniture or activates the target and advances.

class TESObjectREFR;
class Actor;
class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
class TESIdleForm;
class BSPathingAvoidNodeArray;
class AIProcess;
class HandleManager;

// The engine's typed handle: a copy constructor of its own, so it is passed through a copy in memory.
template<class T, class THandle> class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arRhs) { this->iBits = arRhs.iBits; }
    bool operator!=(const BSPointerHandle& arRhs) const { return this->iBits != arRhs.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010();
    virtual void R011(); virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020();
    virtual void R021(); virtual void R022(); virtual void R023(); virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030();
    virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035(); virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040();
    virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047(); virtual void R048(); virtual void R049(); virtual void R050();
    virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070();
    virtual void R071(); virtual void R072(); virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080();
    virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084(); virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090();
    virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096(); virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100();
    virtual void R101(); virtual void R102(); virtual void R103(); virtual void R104(); virtual void R105(); virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110();
    virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117(); virtual void R118(); virtual void R119(); virtual void R120();
    virtual void R121(); virtual void R122(); virtual void R123(); virtual void R124(); virtual void R125(); virtual void R126(); virtual void R127(); virtual void R128(); virtual void R129(); virtual void R130();
    virtual void R131(); virtual void R132(); virtual void R133(); virtual void R134(); virtual void R135(); virtual void R136(); virtual void R137(); virtual void R138(); virtual void R139(); virtual void R140();
    virtual void R141(); virtual void R142(); virtual void R143(); virtual void R144(); virtual void R145(); virtual void R146(); virtual void R147(); virtual void R148(); virtual void R149(); virtual void R150();
    virtual void R151(); virtual void R152(); virtual void R153(); virtual void R154(); virtual void R155(); virtual void R156(); virtual void R157(); virtual void R158(); virtual void R159(); virtual void R160();
    virtual void R161(); virtual void R162(); virtual void R163(); virtual void R164(); virtual void R165(); virtual void R166(); virtual void R167(); virtual void R168(); virtual void R169(); virtual void R170();
    virtual void R171(); virtual void R172(); virtual void R173(); virtual void R174(); virtual void R175(); virtual void R176(); virtual void R177(); virtual void R178(); virtual void R179(); virtual void R180();
    virtual void R181(); virtual void R182(); virtual void R183(); virtual void R184(); virtual void R185(); virtual void R186(); virtual void R187(); virtual void R188(); virtual void R189(); virtual void R190();
    virtual void R191();
    virtual bool IsActivationBlocked(bool abIgnoreLocked);
    virtual void R193(); virtual void R194(); virtual void R195(); virtual void R196(); virtual void R197(); virtual void R198(); virtual void R199(); virtual void R200(); virtual void R201(); virtual void R202();
    virtual void R203(); virtual void R204();
    virtual void UseFurniture(TESObjectREFR* apFurniture, unsigned int auiMarker);
    virtual void R206(); virtual void R207(); virtual void R208(); virtual void R209(); virtual void R210(); virtual void R211(); virtual void R212(); virtual void R213(); virtual void R214(); virtual void R215();
    virtual void R216(); virtual void R217(); virtual void R218(); virtual void R219(); virtual void R220(); virtual void R221(); virtual void R222(); virtual void R223(); virtual void R224(); virtual void R225();
    virtual void R226(); virtual void R227(); virtual void R228(); virtual void R229(); virtual void R230(); virtual void R231(); virtual void R232(); virtual void R233(); virtual void R234(); virtual void R235();
    virtual void R236(); virtual void R237(); virtual void R238(); virtual void R239(); virtual void R240(); virtual void R241(); virtual void R242(); virtual void R243(); virtual void R244(); virtual void R245();
    virtual void R246(); virtual void R247(); virtual void R248();
    virtual void InterruptSitSleep();
    virtual void R250(); virtual void R251(); virtual void R252(); virtual void R253();
    virtual bool IsFlyingOrLanding();
    uint64_t unk08;
    uint32_t iFormFlags;   // 0x10
    uint32_t iFormID;   // 0x14
    uint16_t usChangeFlags;   // 0x18
    uint8_t formType;   // 0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESPackage
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iPackFlags;   // 0x20
};

class ActorPackage
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t iModifiedPackageFlag;   // 0x24
    uint16_t iModifiedInterruptFlag;   // 0x28
    uint8_t ucActorPackageFlags;   // 0x2a
    uint8_t ucPreferredSpeed;   // 0x2b
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsPerch() const;
    RefrHandle FUN_140411410();
    RefrHandle FUN_14047bd90(uint32_t auiMarker, bool abFlag) const;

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;   // 0xb8
    NiPoint3 angle;   // 0xc0
    uint32_t unkcc;
    NiPoint3 position;   // 0xd0
    uint32_t unkdc;
    TESBoundObject* pObjectReference;   // 0xe0
    uint64_t unke8;
    void* pLoadedData;   // 0xf0

    TESBoundObject* GetObjectReference() const { return pObjectReference; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool IsInitiallyDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
};

class ActorState
{
public:
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007(); virtual void S008(); virtual void S009();
    virtual void S010(); virtual void S011(); virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019();
    virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023(); virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027(); virtual void S028(); virtual void S029();
    virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034();
    virtual void SetSitSleepState(uint32_t aeState);
    virtual uint32_t GetSitSleepState();
    uint32_t uiFlags;   // 0x130 in the actor
    uint32_t unk0c;
};

class Actor : public TESObjectREFR
{
public:
    void ClearPath();
    void InitiateMovementBlockedPackage();
    void InitiateLandingPackage(TESObjectREFR* apPerch, bool abA, bool abB, bool abC, bool abD);
    ActorHandle FUN_140d89690();

    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ActorState actorState;   // 0x128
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t uiBoolBits;   // 0x43c
};

class AIProcess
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint32_t unkd8;
    uint16_t unkdc;
    uint8_t unkde;
    unsigned char ucProcessLevel;   // 0xdf

    RefrHandle FUN_140e75370() const;
    RefrHandle FUN_140e753a0() const;
};

class BGSProcessParams
{
public:
    Actor* pActor;
    TESPackage* pPackage;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float fDeltaTime;   // 0x28
    uint32_t uiUpdateType;   // 0x2c
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    void*& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    Actor* GetActor() const { return rParams.pActor; }
    void SetNodeSucceeded();
    void SetNodeFailed();
};

struct BGSProcedureTargetContext
{
    BGSProcedureTargetContext(Actor* apActor, TESPackage* apPackage) : pActor(apActor), pPackage(apPackage) {}
    Actor* pActor;
    TESPackage* pPackage;
};

class IAITarget
{
public:
    virtual void T00();
    virtual void T01();
    virtual void T02();
    virtual void T03();
    virtual RefrHandle GetTarget(BGSProcedureTargetContext& arContext);
    virtual TESBoundObject* GetObject(BGSProcedureTargetContext& arContext);
    virtual uint32_t GetTargetType();
    virtual bool Accepts(BGSProcedureTargetContext& arContext, TESObjectREFR* apRef);
    virtual bool HasNextTarget();
    virtual void AdvanceTarget();
};

class IAIWorldLocation
{
public:
    virtual void L00();
    virtual void L01();
    virtual void L02();
    virtual bool IsWithinLocation(Actor* apActor) const;
    virtual void L04();
    virtual void L05();
    virtual float GetAngle() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual void L10();
    virtual float GetRadius() const;
    virtual void L12();
    virtual bool HasAngle() const;
};

extern float DAT_142c9bdc0;
extern __m128 DAT_142c4a520;
extern __m128 DAT_142c48f30;

struct BSPathingGoal
{
    float fAngle;   // 0x0
    uint32_t unk04;
    uint32_t unk08;
    float fAngleTolerance;   // 0xc
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint16_t unk38;
    uint8_t unk3a;
    union
    {
        struct
        {
            uint8_t uiGoalType : 2;   // 0x3b
            uint8_t uiAngleType : 2;
            uint8_t bFlag4 : 1;
        };
        uint8_t uiGoalFlagsRaw;
    };

    void SetGoalType(uint8_t auiType)
    {
        uiGoalType = auiType;
    }

    void SetGoalTypeDynamic(bool abExact)
    {
        uiGoalFlagsRaw &= 0xfc;
        uiGoalFlagsRaw |= abExact ? 1 : 2;
    }

    void SetGoalAngle(float afAngle, float afTolerance, float afDefaultTolerance)
    {
        uiAngleType = 1;
        fAngle = afAngle;
        if (afTolerance != afDefaultTolerance)
        {
            fAngleTolerance = afTolerance;
        }
    }

    void SetGoalAngle(float afAngle)
    {
        uiAngleType = 1;
        fAngle = afAngle;
    }
};

struct BSPathingLocation
{
    NiPoint3 Location;
    uint32_t unk0c;
    const void* pNavMesh;
    const void* pNavMeshes;
    uint64_t spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    ~BSPathingLocation();

    void SetClientDataType(unsigned char aucType)
    {
        uiClientData = (uiClientData & ~3) | aucType;
    }
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetClassType() const;
    long uiRefCount;   // 0x8
    uint32_t unk0c;
    BSPathingLocation Start;   // 0x10
    float fStartHeading;   // 0x40
    uint32_t unk44;
    BSPathingGoal goal;   // 0x48
    uint32_t unk84;
    uint64_t unk88;
    float fMaxSpeed;   // 0x90
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint16_t unkb8;
    uint16_t usFlags;   // 0xba
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint32_t uiFlags;   // 0xd8
    uint32_t unkdc;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    bool bMaintainSpeedAtGoal;   // 0x13a
    uint8_t unk13b;
    uint32_t unk13c;

    void SetStartHeading(float afHeading)
    {
        fStartHeading = afHeading;
        Start.SetClientDataType(1);
    }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* apObject) { if (apObject) _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T0* apObject) { if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) delete apObject; }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { T1<T0>::Release(ptr); }
    BSTSmartPointer& operator=(T0* apObject)
    {
        if (apObject != ptr)
        {
            T0* pold = ptr;
            T1<T0>::Acquire(apObject);
            ptr = apObject;
            T1<T0>::Release(pold);
        }
        return *this;
    }
    T0* operator->() const { return ptr; }

    T0* ptr;   // 0x0
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSTSmartPointerPathingRequest;

struct BSPathingSolutionNode
{
    NiPoint3 pos;   // 0x0
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPoint3 tangent;   // 0x38
    uint32_t unk44;
};

struct BSPathingSolution
{
    long uiRefCount;
    uint32_t unk04;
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
    BSPathingSolutionNode* pNodes;   // 0x90
    uint64_t unk98;
    uint32_t uiNumNodes;   // 0xa0
};

struct Pathing
{
    BSPathingLocation FUN_140768860(const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};

struct BSPathingSpline
{
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;
};

struct BSTSmartPointerPathingSolution;

class IMovementInterface
{
public:
    virtual void M00();
    virtual void M01();
    virtual bool GetPathingSolution(BSTSmartPointerPathingSolution& arSolution);
};

class MovementControllerNPC
{
public:
    virtual void C00();
    virtual void C01();
    virtual void C02();
    virtual IMovementInterface* QueryInterface(char* apType);
};

struct BSTSmartPointerMovementController
{
    MovementControllerNPC* ptr;
};

struct ActivationCompletionInfo
{
    ActivationCompletionInfo(RefrHandle ahActor, RefrHandle ahTarget, uint32_t auiType) : hActor(ahActor), hTarget(ahTarget), uiType(auiType) {}
    RefrHandle hActor;
    RefrHandle hTarget;
    uint32_t uiType;
};

struct BGSDeferredPathHelper
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class BGSProcedureActivateExecState
{
public:
    void* vtable0;
    void* vtable8;
    void* vtable10;
    BGSDeferredPathHelper DeferredPathHelper;
    IAITarget* pActivateItem;
    TESBoundObject* pActivateObject;
    const IAIWorldLocation* pLocation;
    BSTSmartPointerPathingRequest spRequest;
    ActivationCompletionInfo* pCompletionInfo;
    int iNumToActivate;
    float fActivateAnimTimer;
    bool bActivateAnim;
    bool bLocationIsExactForFurniture;
    bool bCheckedIfCanMaintainSpeedAtGoal;
    bool bWalkingEnterFailed;
    bool bFailedPathingToFurniture;

protected:
    void SetLocationFromTarget(BGSProcessContext& arContext);
    void ProcessHigh(BGSProcessContext& arContext);
};

extern __declspec(thread) int DAT_146a8c9c0;

// Q14: our own scope for the thread's memory context
struct AutoMemContext
{
    int previous;
    explicit AutoMemContext(int value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template<class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

template<class TManager> class BSPointerHandleSmartPointer;
// Q14: our own stand-in for the engine's handle smart pointer (the look-up fills the pointer when it is built)
template<class T, class TManager> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, TManager> > : public NiPointer<T>
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<RefrHandleManager> RefrSmartPointer;

extern float DAT_14371aa18;
extern float DAT_142c52e94;
extern float DAT_142c48d60;
extern float DAT_142c67568;
extern float DAT_142cc01d4;
extern float DAT_14371aaa8;
extern float DAT_14371afb8;
extern float DAT_14371c2a8;
extern float DAT_14371c578;
extern const float DAT_14373bd74;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern RefrHandle DAT_1438cce04;
extern Pathing* DAT_1458cd038;
extern TESObjectREFR* DAT_145aa4388;
extern char DAT_146594838[];

extern const IAIWorldLocation* FUN_140007ff0(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, float); // BGSAIWorldLocationPointRadius::Allocate
extern RefrHandle FUN_14000a8a0(TESObjectREFR*); // CreateHandle
extern const IAIWorldLocation* FUN_14000be80(const NiPointer<TESObjectREFR>&, float); // BGSAIWorldLocationRefRadius::Allocate
extern bool FUN_14000c5a0(BGSDeferredPathHelper*, Actor&, BSTSmartPointerPathingRequest&, float, bool); // BGSDeferredPathHelper::BuildDeferredPath
extern bool FUN_14000c7b0(BGSDeferredPathHelper*, Actor&); // BGSDeferredPathHelper::CheckAndSetDeferredPath
extern const BSTSmartPointerPathingRequest& FUN_14000d790(BSTSmartPointerPathingRequest*, BSPathingRequest*);
extern BSPathingSpline* FUN_1400d23e0(BSPathingSpline*);
extern void FUN_1400dce30(BSPathingSpline*, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, bool);
extern void FUN_140435e50(void*);
extern uint32_t FUN_1403fb480(TESObjectREFR*, const TESBoundObject*);
extern bool FUN_14040c750(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
extern TESWorldSpace* FUN_14040f290(TESObjectREFR*);
extern bool FUN_14047bc70(TESObjectREFR*, uint32_t, bool);
extern uint32_t FUN_14047c640(TESObjectREFR*, Actor&, bool);
extern bool FUN_14047c9a0(const TESObjectREFR*);
extern void FUN_1406ad9d0(const IAIWorldLocation*);
extern void FUN_1406c6880(BGSProcedureActivateExecState*, BGSProcessContext&);
extern int FUN_1406c6e90(TESObjectREFR*, TESBoundObject*, int);
extern bool FUN_1406c6ed0(Actor*, TESObjectREFR*, TESBoundObject*, int);
extern bool FUN_1406c7010(Actor*, RefrHandle);
extern bool FUN_1406c7250(Actor*, RefrHandle);
extern float FUN_1406c7d90(float, float);
extern void FUN_1406c7e70(BSPathingSpline*, float, NiPoint3&);
extern uint32_t FUN_140795140();
extern bool FUN_1409ccb90(const Actor&, TESObjectREFR**);
extern void FUN_1409cee60(Actor&);
extern void FUN_140d6df10(void*);
extern bool FUN_140d71a40(const Actor*);
extern int FUN_140d73dd0(const Actor*);
extern float FUN_140d872f0(const Actor*, bool, bool);
extern bool FUN_140da8850(const Actor*);
extern const BSTSmartPointerMovementController& FUN_140dadbf0(const Actor*);
extern void FUN_140dae8e0(Actor*, BSTSmartPointerPathingRequest&);
extern void FUN_140daf050(Actor*, const BSTSmartPointerPathingRequest&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*, bool);
extern void FUN_140daef70(Actor*, const BSTSmartPointerPathingRequest&, BSPathingLocation&, float, BSPathingAvoidNodeArray*, bool);
extern bool FUN_140daf7c0(const Actor*);
extern bool FUN_140daf7e0(const Actor*);
extern bool FUN_140daf800(const Actor*);
extern bool FUN_140daf860(const Actor*);
extern bool FUN_140db5250(Actor*, Actor*);
extern void FUN_140db5cc0(Actor*);
extern int FUN_140db8920(const Actor*);
extern bool FUN_140e0fa30(const Actor*, const Actor*);
extern uint16_t FUN_140e22e60(ActorState*, uint8_t);
extern bool FUN_140e22fe0(ActorState*, uint16_t);
extern void FUN_140e2a2a0(AIProcess*, Actor*, RefrHandle);
extern TESPackage* FUN_140e2a710(AIProcess*);
extern void FUN_140e2b850(AIProcess*, bool);
extern bool FUN_140e352d0(AIProcess*, Actor&, int, TESBoundObject*, TESObjectREFR*);
extern void FUN_140e36080(AIProcess*, const NiPoint3&);
extern const NiPoint3* FUN_140e360b0(const AIProcess*);
extern void FUN_140e3a490(AIProcess*, float);
extern bool FUN_140e3c770(const AIProcess*, Actor*);
extern void FUN_140e45250(AIProcess*, Actor*, TESObjectREFR*);
extern void FUN_140e454a0(AIProcess*, Actor*, bool);
extern void FUN_140e6fbc0(AIProcess*, Actor&, int);
extern ActorPackage* FUN_140e72d30(AIProcess*);
extern void FUN_140e72ea0(AIProcess*, Actor*);
extern void FUN_140e73370(AIProcess*, Actor&);
extern const TESIdleForm* FUN_140e752d0(const AIProcess*);
extern uint32_t FUN_140e75310(const AIProcess*);
extern void FUN_140e75350(AIProcess*, uint32_t);
extern const NiPoint3& FUN_140e75620(const AIProcess*);
extern float FUN_140e75670(const AIProcess*);
extern float FUN_140e756b0(const AIProcess*);
extern uint32_t FUN_140e75750(const AIProcess*);
extern bool FUN_140e75840(AIProcess*, Actor&, bool);
extern void FUN_140e77e90(AIProcess*, Actor&, RefrHandle);
extern void FUN_141b0f2e0(void*, void*, bool);
extern void FUN_141b0f450(char*, uint32_t*);
extern float FUN_141b8f780(const NiPoint3*);
extern void FUN_1424891c0(BSPathingLocation*);
extern bool FUN_142489f90(BSPathingLocation*);
extern void FUN_14249c4f0(BSPathingSolution*);
extern float FUN_1424cb530(const ActorState*);
extern void FUN_142503940(BSPathingGoal*, const NiPoint3&, float);

inline BSPathingLocation::~BSPathingLocation()
{
    FUN_1424891c0(this);
}

struct BSTSmartPointerPathingSolution
{
    BSPathingSolution* ptr;
    BSTSmartPointerPathingSolution() : ptr(0) {}
    ~BSTSmartPointerPathingSolution()
    {
        BSPathingSolution* psolution = ptr;
        if (psolution)
        {
            if (_InterlockedDecrement(&psolution->uiRefCount) == 0)
            {
                FUN_14249c4f0(psolution);
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, psolution, false);
            }
        }
    }
};

// Q14: our own aligned form of the shared point type; the game moves this temporary with aligned loads
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
};

// Q14: our own stand-in for the distance between two points (the game's aligned four-lane length)
static inline float ComputeDistance(const NiPoint3& a, const NiPoint3& b)
{
    AlignedPoint3A diff;
    diff.x = a.x - b.x;
    diff.y = a.y - b.y;
    diff.z = a.z - b.z;
    __m128 v = _mm_load_ps(&diff.x);
    v = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(v, v, 0x66);
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    v = _mm_add_ss(v, t);
    v = _mm_shuffle_ps(v, v, 0);
    __m128 s = _mm_sqrt_ps(v);
    __m128 res = _mm_and_ps(_mm_cmpneq_ps(s, DAT_142c4a520), s);
    return _mm_cvtss_f32(res);
}

// Q14: our own stand-in for a flag-word bit test (shifted then masked)
inline bool IsFlagBitSet(uint32_t auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// Q14: our own stand-in for the actor's flag-bit test (a bit number, shifted then masked)
inline bool IsBoolBitSet(const Actor* apActor, unsigned int auiBit)
{
    return ((apActor->uiBoolBits >> auiBit) & 1) != 0;
}

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return (apRef->formType == 0x41) ? static_cast<Actor*>(apRef) : 0;
}

// Q14: our own stand-in for the engine's handle getter on a counted reference (null handle for an uncounted one)
static RefrHandle GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
    {
        return DAT_1438cce04;
    }
    return FUN_14000a8a0(apRef);
}

// src: PC_PDB_2019 0x1406c4630
void BGSProcedureActivateExecState::ProcessHigh(BGSProcessContext& arContext)
{
  Actor* pactor = arContext.rParams.pActor;
  AIProcess* pprocess = pactor->pCurrentProcess;
  if (!pprocess)
  {
    return;
  }

  bool bContinueIfBlocked = false;
  bool bUseMaxSpeed = false;
  TESPackage* ppackage = FUN_140e2a710(pprocess);
  ActorPackage* pactorPkg = FUN_140e72d30(pprocess);
  if (ppackage)
  {
    bContinueIfBlocked = ((ppackage->iPackFlags >> 2) & 1) != 0;
    bUseMaxSpeed = ((pactorPkg->iModifiedPackageFlag >> 13) & 1) != 0;
  }

  if (iNumToActivate <= 0)
  {
    arContext.SetNodeSucceeded();
    return;
  }

  BGSProcedureTargetContext targContext(pactor, arContext.rParams.pPackage);

  RefrHandle htarget = pActivateItem->GetTarget(targContext);
  RefrSmartPointer sptarget(htarget);

  bool bShouldExitPA = FUN_1406c7250(pactor, htarget);
  if (!sptarget ||
    sptarget->IsDeleted() ||
    (sptarget->IsInitiallyDisabled() && !bShouldExitPA) ||
    (sptarget->pObjectReference == pActivateObject && sptarget->IsActivationBlocked(true)))
  {
    arContext.SetNodeFailed();
  }
  else if (bShouldExitPA || FUN_1406c7010(pactor, htarget))
  {
    if (FUN_1409ccb90(*pactor, 0))
    {
      FUN_1409cee60(*pactor);
      if (bShouldExitPA)
      {
        iNumToActivate = 0;
      }
    }
    else
    {
      FUN_140db5cc0(pactor);
    }
  }
  else
  {
    Actor* pmount = AsActor(sptarget);
    if (pmount && IsBoolBitSet(pmount, 1) && FUN_140e0fa30(pmount, pactor))
    {
      FUN_140db5250(pactor, pmount);
    }
    else
    {
      FUN_14000c7b0(&DeferredPathHelper, *pactor);
      uint32_t uiSitSleep = pactor->actorState.GetSitSleepState();
      RefrSmartPointer spcurrentFurniture(pprocess->FUN_140e753a0());
      if (FUN_140db8920(pactor) == 1 && uiSitSleep != 0 && spcurrentFurniture &&
        (sptarget != spcurrentFurniture || !pActivateItem->Accepts(targContext, spcurrentFurniture)))
      {
        pactor->InterruptSitSleep();
        return;
      }

      FUN_140e2a2a0(pprocess, pactor, htarget);
      bool bAtTarget = false;
      float fRadius = pLocation->GetRadius();
      bool bIsFurniture = FUN_14047c9a0(sptarget);
      if (bIsFurniture) {
        if (!pCompletionInfo || pCompletionInfo->uiType != 1) {
          AutoMemContext ctx(0x70);
          pCompletionInfo = new ActivationCompletionInfo(pactor->FUN_140411410(), htarget, 1);
          FUN_140435e50(&vtable10);
        }
        if (spcurrentFurniture == sptarget && uiSitSleep != 0) {
          bAtTarget = true;
        }
        if (uiSitSleep == 0) {
          if (FUN_14047bc70(sptarget, FUN_140e75750(pprocess), true) && !FUN_140daf7c0(pactor)) {
            FUN_140e6fbc0(pprocess, *pactor, 9);
            RefrHandle hnull = DAT_1438cce04;
            FUN_140e2a2a0(pprocess, pactor, hnull);
            return;
          }
        }
        bool bFailedPath = FUN_140daf860(pactor);
        bool bRecalcLoc = false;
        bool bTargetLoaded = (sptarget->pLoadedData != 0);
        if (!bLocationIsExactForFurniture && FUN_140d73dd0(pactor) == 0 && pLocation->IsWithinLocation(pactor) && bTargetLoaded) {
          spRequest = 0;
          bRecalcLoc = true;
        }
        if (!bAtTarget &&
          ((FUN_140e75750(pprocess) == ~0u && !spRequest.ptr) ||
          ((bFailedPath || bFailedPathingToFurniture) && !FUN_140daf7e0(pactor)) ||
          bRecalcLoc ||
          (bLocationIsExactForFurniture && !FUN_140e752d0(pprocess)))) {
          if (sptarget->FUN_140411410() != pprocess->FUN_140e75370()) {
            FUN_140e6fbc0(pprocess, *pactor, 9);
          }
          FUN_140e77e90(pprocess, *pactor, sptarget->FUN_140411410());
          if (bTargetLoaded) {
            bLocationIsExactForFurniture = (pprocess->ucProcessLevel == 0 && FUN_140e75840(pprocess, *pactor, bWalkingEnterFailed));
          }
          if (bLocationIsExactForFurniture) {
            AutoMemContext ctx(0x70);
            FUN_1406ad9d0(pLocation);
            uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
            float fLocRad = (flyState == 0 || flyState == 5) ? DAT_14371aaa8 : (DAT_14371aaa8 * 10.0f);
            TESObjectREFR* ptarget = sptarget;
            TESObjectCELL* pcell = ptarget->pParentCell;
            float fEntryAngle = FUN_140e75670(pprocess);
            TESWorldSpace* pws = FUN_14040f290(ptarget);
            const NiPoint3& entryPos = FUN_140e75620(pprocess);
            pLocation = FUN_140007ff0(entryPos, pcell, pws, fLocRad, fEntryAngle);
            if (bFailedPath && !bFailedPathingToFurniture) {
              bFailedPathingToFurniture = true;
              pactor->ClearPath();
              pactor->InitiateMovementBlockedPackage();
              return;
            }
          } else {
            AutoMemContext ctx(0x70);
            FUN_1406ad9d0(pLocation);
            uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
            float fLocRad = (flyState == 0 || flyState == 5) ? DAT_14371aaa8 : (DAT_14371aaa8 * 10.0f);
            pLocation = FUN_14000be80(sptarget, fLocRad);
            if (bFailedPath || bRecalcLoc) {
              if (pActivateItem->HasNextTarget()) {
                BGSProcedureTargetContext targContext2(pactor, arContext.rParams.pPackage);
                pActivateItem->AdvanceTarget();
                pActivateObject = pActivateItem->GetObject(targContext2);
                FUN_140e2a2a0(pprocess, pactor, pActivateItem->GetTarget(targContext2));
                SetLocationFromTarget(arContext);
              } else {
                pactor->InitiateMovementBlockedPackage();
              }
              return;
            }
          }
          if (FUN_140d71a40(pactor) && sptarget->IsPerch()) {
            if ((pactor->actorState.uiFlags & 0x1c000) == 0x8000) {
              pactor->InitiateLandingPackage(sptarget, false, false, false, false);
            } else {
              pactor->InterruptSitSleep();
            }
            return;
          }
          {
            AutoMemContext ctx(0x4a);
            FUN_14000d790(&spRequest, new PathingRequest);
            const IAIWorldLocation* plocation = pLocation;
            TESWorldSpace* pws = plocation->GetWorldSpace();
            TESObjectCELL* pcell = plocation->GetCell();
            const NiPoint3& pos = plocation->GetPosition();
            FUN_140daf050(pactor, spRequest, pos, pcell, pws, DAT_14371aaa8, 0, false);
            spRequest->goal.SetGoalType(1);
            spRequest->usFlags &= 0xfffe;
            if (bFailedPathingToFurniture) {
              spRequest->usFlags |= 1;
              spRequest->goal.SetGoalType(2);
              bFailedPathingToFurniture = false;
            }
            if (pLocation->HasAngle()) {
              float fTol = DAT_14373bd74 * DAT_14371c2a8;
              spRequest->goal.SetGoalAngle(pLocation->GetAngle(), fTol, FLT_MIN);
            }
            if (FUN_140e756b0(pprocess) >= 0.0f) {
              float fMaxSpeed = FUN_140d872f0(pactor, false, false);
              spRequest->fMaxSpeed = fMaxSpeed;
              spRequest->bMaintainSpeedAtGoal = true;
              bCheckedIfCanMaintainSpeedAtGoal = false;
            }
          }
          spRequest->SetStartHeading(FUN_1424cb530(&pactor->actorState));
          FUN_14000c5a0(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
        }
      }
      bool bPathFailed = false;
      bool bNeedNewPath = true;
      bool bIsPathing = FUN_140daf800(pactor);
      BGSProcedureTargetContext targContext2(pactor, arContext.rParams.pPackage);
      bool bCurFurnAccepted = (spcurrentFurniture && pActivateItem->Accepts(targContext2, spcurrentFurniture));
      if (bAtTarget && bCurFurnAccepted) {
        bIsPathing = false;
      } else {
        BSTSmartPointerPathingRequest spactorCurrentRequest;
        FUN_140dae8e0(pactor, spactorCurrentRequest);
        if ((spRequest.ptr && spRequest.ptr == spactorCurrentRequest.ptr) ||
          (spactorCurrentRequest.ptr && spactorCurrentRequest.ptr->GetClassType() == FUN_140795140())) {
          bPathFailed = FUN_140daf860(pactor);
          bNeedNewPath = FUN_140daf7c0(pactor);
          if (bNeedNewPath && !bPathFailed) {
            bAtTarget = true;
          } else {
            bAtTarget = false;
          }
        } else {
          spRequest = 0;
          bAtTarget = false;
        }
      }
      if (!bAtTarget && !bPathFailed) {
        const NiPoint3* plastSeen = FUN_140e360b0(pprocess);
        float fDist = plastSeen ? ComputeDistance(*plastSeen, sptarget->position) : 0.0f;
        if (bNeedNewPath || fDist > ((DAT_14371afb8 < fRadius * 0.75f) ? DAT_14371afb8 : (fRadius * 0.75f))) {
          if (FUN_14047c9a0(sptarget)) {
            FUN_140e77e90(pprocess, *pactor, GetRefHandle(sptarget));
            bool bInLoc = (!bLocationIsExactForFurniture && pprocess->ucProcessLevel == 0 && pLocation->IsWithinLocation(pactor));
            if (pprocess->ucProcessLevel == 0 && (FUN_140e75750(pprocess) == ~0u || bInLoc)) {
              bLocationIsExactForFurniture = FUN_140e75840(pprocess, *pactor, bWalkingEnterFailed);
              if (bLocationIsExactForFurniture) {
                AutoMemContext ctx(0x70);
                FUN_1406ad9d0(pLocation);
                uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
                float fLocRad = (flyState == 0 || flyState == 5) ? DAT_14371aaa8 : (DAT_14371aaa8 * 10.0f);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                float fEntryAngle = FUN_140e75670(pprocess);
                TESWorldSpace* pws = FUN_14040f290(ptarget);
                const NiPoint3& entryPos = FUN_140e75620(pprocess);
                pLocation = FUN_140007ff0(entryPos, pcell, pws, fLocRad, fEntryAngle);
              }
            }
            if (FUN_140d71a40(pactor) && sptarget->IsPerch()) {
              if ((pactor->actorState.uiFlags & 0x1c000) == 0x8000) {
                pactor->InitiateLandingPackage(sptarget, false, false, false, false);
              } else {
                pactor->InterruptSitSleep();
              }
              return;
            }
            {
              AutoMemContext ctx(0x4a);
              FUN_14000d790(&spRequest, new PathingRequest);
              const IAIWorldLocation* plocation = pLocation;
              TESWorldSpace* pws = plocation->GetWorldSpace();
              TESObjectCELL* pcell = plocation->GetCell();
              const NiPoint3& pos = plocation->GetPosition();
              FUN_140daf050(pactor, spRequest, pos, pcell, pws, DAT_14371aaa8, 0, false);
              if (pLocation->HasAngle()) {
                float fTol = DAT_14373bd74 * DAT_14371c2a8;
                spRequest->goal.SetGoalAngle(pLocation->GetAngle(), fTol, FLT_MIN);
              }
              spRequest->usFlags &= 0xfffe;
              spRequest->goal.bFlag4 = 1;
              spRequest->goal.SetGoalType(1);
              if (FUN_140e756b0(pprocess) >= 0.0f) {
                float fMaxSpeed = FUN_140d872f0(pactor, false, false);
                spRequest->fMaxSpeed = fMaxSpeed;
                spRequest->bMaintainSpeedAtGoal = true;
                bCheckedIfCanMaintainSpeedAtGoal = false;
              }
            }
          } else {
            bool bNotDogmeatFetching = !FUN_1406c6ed0(pactor, sptarget, pActivateObject, iNumToActivate);
            if (sptarget && AsActor(sptarget) &&
              AsActor(sptarget)->actorState.GetSitSleepState() == 3) {
              uint32_t uiFurnitureIndex = FUN_140e75750(pprocess);
              if (uiFurnitureIndex != ~0u) {
                AutoMemContext ctx(0x4a);
                FUN_14000d790(&spRequest, new PathingRequest);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                TESWorldSpace* pws = FUN_14040f290(ptarget);
                const NiPoint3& entryPos = FUN_140e75620(pprocess);
                FUN_140daf050(pactor, spRequest, entryPos, pcell, pws, DAT_14371aaa8, 0, false);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
                float fTol = DAT_14373bd74 * DAT_14371c2a8;
                spRequest->goal.SetGoalAngle(FUN_140e75670(pprocess), fTol, FLT_MIN);
                spRequest->usFlags &= 0xfffe;
              } else {
                AutoMemContext ctx(0x4a);
                FUN_14000d790(&spRequest, new PathingRequest);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                TESWorldSpace* pws = FUN_14040f290(ptarget);
                FUN_140daf050(pactor, spRequest, ptarget->position, pcell, pws, fRadius, 0, false);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
              }
            } else {
              TESObjectREFR* ptarget = sptarget;
              TESObjectCELL* pcell = ptarget->pParentCell;
              Pathing* ppathing = DAT_1458cd038;
              TESWorldSpace* pws = FUN_14040f290(ptarget);
              BSPathingLocation refPathingLocation = ppathing->FUN_140768860(ptarget->position, pcell, pws);
              FUN_142489f90(&refPathingLocation);
              {
                AutoMemContext ctx(0x4a);
                FUN_14000d790(&spRequest, new PathingRequest);
                FUN_140daef70(pactor, spRequest, refPathingLocation, fRadius, 0, false);
                FUN_142503940(&spRequest->goal, sptarget->position, FLT_MIN);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
                spRequest->usFlags &= 0xfffe;
              }
            }
          }
          spRequest->SetStartHeading(FUN_1424cb530(&pactor->actorState));
          if (!FUN_14000c5a0(&DeferredPathHelper, *pactor, spRequest, 1.0f, false)) {
            return;
          }
          FUN_140e36080(pprocess, sptarget->position);
          if (bNeedNewPath) {
            return;
          }
        }
        if (FUN_14047c9a0(sptarget) && !bCheckedIfCanMaintainSpeedAtGoal) {
          const BSTSmartPointerMovementController& spmc = FUN_140dadbf0(pactor);
          IMovementInterface* piface = spmc.ptr->QueryInterface(DAT_146594838);
          BSTSmartPointerPathingSolution sppathSolution;
          if (piface) {
            if (piface->GetPathingSolution(sppathSolution) && sppathSolution.ptr->uiNumNodes > 1) {
              BSPathingSpline spline;
              FUN_1400d23e0(&spline);
              uint32_t lastIdx = sppathSolution.ptr->uiNumNodes - 2;
              BSPathingSolutionNode* pnodes = sppathSolution.ptr->pNodes;
              const BSPathingSolutionNode& rstart = pnodes[lastIdx];
              const BSPathingSolutionNode& rend = pnodes[lastIdx + 1];
              FUN_1400dce30(&spline, rstart.pos, rstart.tangent, rend.pos, rend.tangent, false);
              NiPoint3 vnearPathEnd;
              FUN_1406c7e70(&spline, DAT_142cc01d4, vnearPathEnd);
              BSPathingSolutionNode* pend = (sppathSolution.ptr->uiNumNodes == 0) ? 0 : &sppathSolution.ptr->pNodes[sppathSolution.ptr->uiNumNodes - 1];
              NiPoint3 vpathEnd = pend->pos;
              NiPoint3 vpathEndDir;
              vpathEndDir.x = vpathEnd.x - vnearPathEnd.x;
              vpathEndDir.y = vpathEnd.y - vnearPathEnd.y;
              vpathEndDir.z = vpathEnd.z - vnearPathEnd.z;
              if (vpathEndDir.x != 0.0f || vpathEndDir.y != 0.0f) {
                float fPathAngle = FUN_141b8f780(&vpathEndDir);
                float fEntryAngle = FUN_140e75670(pprocess);
                if (fabsf(FUN_1406c7d90(fEntryAngle, fPathAngle)) >= DAT_14371c578) {
                  spRequest->fMaxSpeed = 0.0f;
                  if (!bWalkingEnterFailed && FUN_140e756b0(pprocess) >= 0.0f) {
                    FUN_140e75350(pprocess, ~0u);
                    spRequest = 0;
                    bWalkingEnterFailed = true;
                    return;
                  }
                }
                bCheckedIfCanMaintainSpeedAtGoal = true;
              }
            }
          }
        }
        if (pactor->IsFlyingOrLanding()) {
          FUN_140e22fe0(&pactor->actorState, 0x80);
        } else if (bUseMaxSpeed) {
          uint16_t mode = FUN_140e22e60(&pactor->actorState, pactorPkg->ucPreferredSpeed);
          FUN_140e22fe0(&pactor->actorState, mode);
        } else if (IsFlagBitSet(pactor->actorState.uiFlags, 29)) {
          FUN_140e22fe0(&pactor->actorState, 0x80);
        }
      } else {
        if (!(sptarget && sptarget == DAT_145aa4388 && !bPathFailed) ||
          FUN_140e3c770(AsActor(sptarget)->pCurrentProcess, pactor)) {
          if (bPathFailed || bIsPathing) {
            if (!FUN_14047c9a0(sptarget)) {
              if (!bContinueIfBlocked) {
                if (!bPathFailed) {
                  if (!bActivateAnim) {
                    bActivateAnim = true;
                    FUN_140e352d0(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget);
                    FUN_140e45250(pprocess, pactor, sptarget);
                  } else if (pActivateObject) {
                    if (sptarget) {
                      bool bSkipAct = (pactor == sptarget && pActivateItem->GetTargetType() == 0);
                      int iAmount = FUN_1406c6e90(sptarget, pActivateObject, iNumToActivate);
                      if (!bSkipAct) {
                        FUN_14040c750(sptarget, pactor, pActivateObject, iAmount, false, false, false);
                      }
                      iNumToActivate -= iAmount;
                      FUN_140e2b850(pprocess, true);
                    }
                    FUN_1406c6880(this, arContext);
                  }
                } else {
                  bActivateAnim = false;
                  FUN_140e454a0(pprocess, pactor, true);
                  TESObjectREFR* ptarget = sptarget;
                  TESObjectCELL* pcell = ptarget->pParentCell;
                  Pathing* ppathing = DAT_1458cd038;
                  TESWorldSpace* pws = FUN_14040f290(ptarget);
                  BSPathingLocation refPathingLocation = ppathing->FUN_140768860(ptarget->position, pcell, pws);
                  FUN_142489f90(&refPathingLocation);
                  bool bNotDogmeat = !FUN_1406c6ed0(pactor, sptarget, pActivateObject, iNumToActivate);
                  float fUseRad;
                  if (bNotDogmeat) {
                    fUseRad = pLocation->GetRadius();
                  } else {
                    float fMaxRad = DAT_14371aa18 - 10.0f;
                    float fLocRad = pLocation->GetRadius();
                    fUseRad = (fLocRad < fMaxRad) ? fLocRad : fMaxRad;
                  }
                  FUN_140daef70(pactor, spRequest, refPathingLocation, fUseRad, 0, false);
                  spRequest->goal.SetGoalTypeDynamic(bNotDogmeat);
                  if (pLocation->HasAngle()) {
                    spRequest->goal.SetGoalAngle(pLocation->GetAngle());
                  }
                  spRequest->usFlags |= 1;
                  spRequest->uiFlags &= 0xfffffbff;
                  spRequest->SetStartHeading(FUN_1424cb530(&pactor->actorState));
                  FUN_14000c5a0(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
                }
              } else if (bNeedNewPath) {
                const IAIWorldLocation* plocation = pLocation;
                float fLocRad = plocation->GetRadius();
                TESWorldSpace* pws = plocation->GetWorldSpace();
                TESObjectCELL* pcell = plocation->GetCell();
                const NiPoint3& pos = plocation->GetPosition();
                FUN_140daf050(pactor, spRequest, pos, pcell, pws, fLocRad, 0, false);
                spRequest->goal.SetGoalType(1);
                if (pLocation->HasAngle()) {
                  spRequest->goal.SetGoalAngle(pLocation->GetAngle());
                }
                spRequest->usFlags |= 1;
                spRequest->SetStartHeading(FUN_1424cb530(&pactor->actorState));
                FUN_14000c5a0(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
              }
            }
          } else {
            if (!FUN_14047c9a0(sptarget) && !AsActor(sptarget)) {
              FUN_140e45250(pprocess, pactor, sptarget);
              if (FUN_1406c6ed0(pactor, sptarget, pActivateObject, iNumToActivate)) {
                if (!pCompletionInfo) {
                  FUN_140e3a490(pprocess, sptarget->position.z - pactor->position.z);
                  if (FUN_140e352d0(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget)) {
                    AutoMemContext ctx(0x70);
                    pCompletionInfo = new ActivationCompletionInfo(pactor->FUN_140411410(), htarget, 0);
                    FUN_140d6df10(&vtable8);
                  }
                }
              } else {
                bool bPlayedAnim = false;
                if (!bActivateAnim) {
                  bActivateAnim = true;
                  FUN_140e45250(pprocess, pactor, sptarget);
                  bPlayedAnim = FUN_140e352d0(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget);
                  fActivateAnimTimer = 1.0f;
                }
                if (!bPlayedAnim) {
                  if (fActivateAnimTimer <= 0.0f) {
                    int iCount = (sptarget->pObjectReference == pActivateObject) ? 1 : static_cast<int>(FUN_1403fb480(sptarget, pActivateObject));
                    int iTake = (iCount < iNumToActivate) ? iCount : iNumToActivate;
                    FUN_14040c750(sptarget, pactor, pActivateObject, iTake, false, false, false);
                    iNumToActivate -= iTake;
                    FUN_140e2b850(pprocess, true);
                    FUN_1406c6880(this, arContext);
                  } else {
                    fActivateAnimTimer -= arContext.rParams.fDeltaTime;
                  }
                }
              }
            } else if (FUN_14047c9a0(sptarget)) {
              if (uiSitSleep == 0 || uiSitSleep == 1 || uiSitSleep == 2 || uiSitSleep == 4 || uiSitSleep == 6) {
                if (arContext.rParams.uiUpdateType == 0) {
                  FUN_140e73370(pprocess, *pactor);
                  FUN_140dae8e0(pactor, spRequest);
                } else {
                  uint32_t uiMarker;
                  if (pprocess->FUN_140e75370() == htarget &&
                    sptarget->FUN_14047bd90(FUN_140e75310(pprocess), false) == pactor->FUN_140d89690()) {
                    uiMarker = FUN_140e75310(pprocess);
                  } else {
                    uiMarker = FUN_14047c640(sptarget, *arContext.GetActor(), true);
                  }
                  pactor->actorState.SetSitSleepState(0);
                  FUN_140e77e90(pprocess, *pactor, htarget);
                  FUN_140e2a2a0(pprocess, pactor, htarget);
                  pactor->UseFurniture(sptarget, uiMarker);
                }
              } else if (uiSitSleep == 3 || uiSitSleep == 7) {
                if (spcurrentFurniture != sptarget) {
                  FUN_140e6fbc0(pprocess, *pactor, 9);
                  RefrHandle hnull = DAT_1438cce04;
                  FUN_140e2a2a0(pprocess, pactor, hnull);
                  return;
                } else {
                  FUN_140e2b850(pprocess, true);
                  arContext.SetNodeSucceeded();
                  --iNumToActivate;
                }
              }
            } else {
              Actor* ptgtActor = AsActor(sptarget);
              if (pactor == ptgtActor && pActivateItem->GetTargetType() == 0) {
                --iNumToActivate;
                FUN_140e2b850(pprocess, true);
                FUN_1406c6880(this, arContext);
                return;
              }
              if (ptgtActor && FUN_140da8850(ptgtActor)) {
                FUN_140e72ea0(ptgtActor->pCurrentProcess, ptgtActor);
              } else {
                int iCount = pActivateObject ? iNumToActivate : 1;
                if (!FUN_14040c750(sptarget, pactor, pActivateObject, iCount, false, false, false)) {
                  return;
                }
                --iNumToActivate;
                FUN_140e2b850(pprocess, true);
                FUN_1406c6880(this, arContext);
              }
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_1406c4630
