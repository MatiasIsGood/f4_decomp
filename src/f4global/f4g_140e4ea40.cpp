#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>

class Actor;
class AIProcess;
class ActorMover;
class CombatController;
class TESObjectCELL;
class TESWorldSpace;
class TESTopic;
class TESTopicInfo;
class BGSDialogueBranch;
class BGSKeyword;
class BSPathingAvoidNodeArray;
class NiAVObject;
class PackageLocation;
class PackageTarget;
class PlayerCharacter;
struct HighProcessData;
struct MiddleLowProcessData;
class ActorPackageData;
class HandleManager;

#include "NiPoint3A.h"

// Aligned storage for the four-lane loads and stores.
// Q14: AlignedPoint is our name; the aligned storage is chosen for the vector stores.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(const __m128& v) { _mm_store_ps(&x, v); }
};

// Q14: the left operand uses the shared vector conversion and the right a direct load, chosen for the bytes.
inline AlignedPoint operator-(const NiPoint3A& lhs, const AlignedPoint& rhs)
{
    return _mm_sub_ps(static_cast<__m128>(lhs), _mm_load_ps(&rhs.x));
}

// Q14: our helper; the final sum is spelled in both shuffle operands, as a permute macro would expand it, for the bytes.
inline float SqrLength(const AlignedPoint& offset)
{
    __m128 v = offset;
    __m128 sq = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_shuffle_ps(_mm_add_ss(sq, yz), _mm_add_ss(sq, yz), 0));
}

// Q14: our helper; the in-place shuffle order is chosen for the bytes.
inline float SqrLengthXY(const AlignedPoint& offset)
{
    __m128 v = offset;
    __m128 sum = _mm_mul_ss(v, v);
    v = _mm_shuffle_ps(v, v, 0x55);
    v = _mm_mul_ss(v, v);
    return _mm_cvtss_f32(_mm_add_ss(sum, v));
}

#include "BSHandleRefObject.h"

#include "NiPointer.h"
#include "BSPointerHandle.h"

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle DAT_1438cce04;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
};

// The resolver reads handle bits and writes a strong reference through its second argument.
extern bool FUN_14000ac90(const ObjectRefHandle &, NiPointer<TESObjectREFR> &);
// A smart pointer resolved from a handle when it is made.
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        FUN_14000ac90(aHandle, *this);
    }
};

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"

// The pathing objects update both reference counts inline.
struct PathingRefCounted : public BSIntrusiveRefCounted {
    PathingRefCounted() { uiRefCount = 0; }
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
};

#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"

template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { Acquire(); }
    // Q14: the count is taken through a local copy of the source pointer, for the bytes.
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        T* ptr = aRhs.pObject;
        if (ptr) {
            ptr->IncRef();
        }
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& aRhs) : pObject(aRhs.pObject) { Acquire(); }
    ~BSTSmartPointer() { Release(pObject); }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOld = pObject;
        T* pNew = aRhs.pObject;
        if (pNew != pOld) {
            if (pNew) {
                pNew->IncRef();
            }
            pObject = pNew;
            Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject) {
                apObject->IncRef();
            }
            pObject = apObject;
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;

private:
    void Acquire()
    {
        if (pObject) {
            pObject->IncRef();
        }
    }
    static void Release(T* apObject)
    {
        if (apObject) {
            if (apObject->DecRef() == 0) {
                delete apObject;
            }
        }
    }
};

class ExtraFollowerSwimBreadcrumbs;
struct ExtraFollowerSwimBreadcrumb {
    NiPoint3 Location;
    unsigned int uiNavMeshID;
    char pad10[0x10];
    bool bSwimming;
};

class ExtraDataList {
public:
    ObjectRefHandle GetContainerReferenceHandle() const;
};

static inline bool IsDeleted(const TESObjectREFR* ref) { return (ref->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESObjectREFR* ref) { return (ref->iFormFlags >> 11) & 1; }
static inline Actor* AsActor(TESObjectREFR* ref) { return ref->cFormType == 65 ? static_cast<Actor*>(ref) : nullptr; }

// The reference virtuals follow the shared form slots in the primary table.
#define DECLARE_SLOT(n) virtual void slot##n();
#define DECLARE_TEN(prefix) DECLARE_SLOT(prefix##0) DECLARE_SLOT(prefix##1) DECLARE_SLOT(prefix##2) DECLARE_SLOT(prefix##3) DECLARE_SLOT(prefix##4) DECLARE_SLOT(prefix##5) DECLARE_SLOT(prefix##6) DECLARE_SLOT(prefix##7) DECLARE_SLOT(prefix##8) DECLARE_SLOT(prefix##9)

template<class Base> class ReferenceVirtuals : public Base {
public:
    DECLARE_SLOT(74) DECLARE_SLOT(75) DECLARE_SLOT(76) DECLARE_SLOT(77) DECLARE_SLOT(78) DECLARE_SLOT(79)
    DECLARE_TEN(8) DECLARE_TEN(9) DECLARE_TEN(10) DECLARE_TEN(11) DECLARE_TEN(12) DECLARE_TEN(13)
    virtual NiAVObject* Get3D() const;
    DECLARE_SLOT(141) DECLARE_SLOT(142) DECLARE_SLOT(143) DECLARE_SLOT(144) DECLARE_SLOT(145) DECLARE_SLOT(146) DECLARE_SLOT(147) DECLARE_SLOT(148) DECLARE_SLOT(149)
    DECLARE_TEN(15) DECLARE_TEN(16) DECLARE_TEN(17) DECLARE_TEN(18)
    DECLARE_SLOT(190) DECLARE_SLOT(191)
    virtual bool IsDead(bool abNotEssential) const;
};
typedef ReferenceVirtuals<TESObjectREFR> TargetReference;
class FollowActor : public ReferenceVirtuals<Actor> {
public:
    DECLARE_SLOT(193) DECLARE_SLOT(194) DECLARE_SLOT(195) DECLARE_SLOT(196)
    DECLARE_SLOT(197) DECLARE_SLOT(198) DECLARE_SLOT(199)
    DECLARE_TEN(20) DECLARE_TEN(21) DECLARE_TEN(22) DECLARE_TEN(23)
    DECLARE_SLOT(240) DECLARE_SLOT(241) DECLARE_SLOT(242) DECLARE_SLOT(243) DECLARE_SLOT(244) DECLARE_SLOT(245) DECLARE_SLOT(246) DECLARE_SLOT(247) DECLARE_SLOT(248)
    virtual void InitiateGetUpPackage();
    DECLARE_TEN(25)
    DECLARE_SLOT(260) DECLARE_SLOT(261) DECLARE_SLOT(262) DECLARE_SLOT(263) DECLARE_SLOT(264)
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);

    // Both actor methods take the result address in the second argument.
    ActorHandle FUN_140d89690();
    ObjectRefHandle FUN_140d7f750();
    ActorHandle GetHandle()
    {
        if (this && !(NiRefObject::GetRefCount() & 0x3ff)) {
            return DAT_1438cce04;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
};
#undef DECLARE_TEN
#undef DECLARE_SLOT

static inline bool IsUnderwater(const Actor* actor)
{
    unsigned int flags;
    memcpy(&flags, actor->m_uFlags, sizeof(flags));
    return (flags >> 18) & 1;
}

class PlayerCharacter : public FollowActor {};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];

// Failed lookups clear the handle as well as the reference.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}



struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);

    PACKAGE_DATA PackData;
    void* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
};

struct MiddleHighProcessData {
    char pad00[0xe8];
    NiPoint3 lastSeenPosition;
    char padF4[0x414 - 0xf4];
    float fPursueTimer;
};

struct HighProcessData {
    char pad00[0x570];
    bool bGreetingFlag;
};

class hknpCharacterContext {};
class bhkCharacterController {
public:
    char pad00[0x2a0];
    hknpCharacterContext Context;
};

class BSNavmesh;
class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    char pad10[0x30];
    BSNavmesh* pNavMesh;
};

class BSNavmesh : public PathingRefCounted {
public:
    virtual ~BSNavmesh();
};
class TESChildCell {
public:
    virtual TESObjectCELL* GetSaveParentCell() const;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void unresolved_vfunc_1();
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int aiNavMeshID);
};
class NavMeshInfoMap {
public:
    char pad00[0x20];
    BSNavmeshInfoMap infoMap;
};

class BSPathingLocation;
extern void FUN_1424891c0(BSPathingLocation* self);
// Each returned location is released on leaving its block.
// Q14: our name; the scoped cleanup call is a destructor here.
class ScopedLocation : public BSPathingLocation {
public:
    ~ScopedLocation() { FUN_1424891c0(this); }
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    float fA;
    float fB;
};
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afA, float afB);
    unsigned char ucTraversalFlags;
};

class Pathing {
public:
    // The returned location uses the same layout and requires cleanup on scope exit.
    ScopedLocation FUN_140768570(const Actor* apActor);
};

class TaskQueueInterface {
public:
    // The caller passes each handle copy by address.
    void FUN_140d5ea30(const ActorHandle& ahLeader, const ActorHandle& ahFollower, float afIntendedDistance);
};

extern void* FUN_1400030d0(unsigned __int64 aSize);

class IMovementParameters : public PathingRefCounted {
public:
    virtual ~IMovementParameters();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual unsigned int GetClassTypeV() const;

    void* operator new(size_t aSize) { return FUN_1400030d0(aSize); }
    void operator delete(void*);
};

extern const NiPoint3 DAT_143794cc8;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(const NiPoint3& aAngular, float afSpeed, float afAcceleration, float afDeceleration, float afAngleAcceleration)
    {
        Angular = aAngular;
        fSpeed = afSpeed;
        fAcceleration = afAcceleration;
        fDeceleration = afDeceleration;
        fAngleAcceleration = afAngleAcceleration;
    }
    virtual ~MovementParameters();
    virtual unsigned int GetClassTypeV() const;

    void Set(float afSpeed, float afAcceleration, float afDeceleration, const NiPoint3& aAngular, float afAngleAcceleration)
    {
        fSpeed = afSpeed;
        fDeceleration = afDeceleration;
        fAcceleration = afAcceleration;
        Angular = aAngular;
        fAngleAcceleration = afAngleAcceleration;
    }

    NiPoint3 Angular;
    float fSpeed;
    float fAcceleration;
    float fDeceleration;
    float fAngleAcceleration;
};

class BSPathingRequest : public PathingRefCounted {
public:
    virtual ~BSPathingRequest();

    char pad10[0xf0];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    char pad108[0x38];
};
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    void* operator new(size_t aSize) { return FUN_1400030d0(aSize); }
    void operator delete(void*);
};

class TES;
class BGSStoryTeller;

extern PlayerCharacter* DAT_145aa4388;
extern TaskQueueInterface* DAT_145ac64f0;
extern Pathing* DAT_1458cd038;
extern TES* DAT_145aa4288;
extern BGSStoryTeller* DAT_1458d0778;
extern Setting DAT_14371b430;
extern Setting DAT_14371afb0;
extern Setting DAT_14371afc8;
extern float DAT_145b5b6d0;

extern class TESPackage* FUN_140e2a710(AIProcess* self);
extern bool FUN_140ea2270(PlayerCharacter* self, class Actor* apActor);
extern float FUN_14071e7e0(TESPackage* self, class Actor* apMobileObject, bool __formal);
extern bool FUN_140e6fe70(AIProcess* self, class Actor* apActor);
extern void FUN_140717de0(TESPackage* self, class TESObjectREFR* pref, bool abVal);
extern void FUN_140e2a800(AIProcess* self, class Actor* apActor, int ainumb);
extern bool FUN_140717cf0(TESPackage const* self);
extern void FUN_140d892e0(Actor* self, bool bNotRunOnceDialogue);
extern void FUN_140d7f980(Actor* self, bool abImmediate, bool abResetAI);
extern int FUN_140729520(PackageTarget const* self);
extern void FUN_140e2a310(AIProcess* self);
extern void FUN_140e2a770(AIProcess* self, int ainumb);
extern bool FUN_140e23070(ActorState const* self, unsigned short asBits);
extern bool FUN_140d719e0(Actor const* self);
extern bool FUN_140d72600(Actor const* self);
extern bool FUN_140d719a0(Actor const* self);
extern int FUN_140db8920(Actor const* self);
extern class TESWorldSpace* FUN_14040f290(TESObjectREFR const* self);
extern void FUN_140d85160(Actor* self, class NiPoint3 const& aLocation, float afAngle, float afPitch, class TESObjectCELL* apCell, class TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData);
extern bool FUN_1403af7b0(TESObjectCELL* self, class TESObjectREFR* apActor);
extern void FUN_140e45250(AIProcess* self, class Actor* apForActor, class TESObjectREFR* apRef);
extern bool FUN_140daa460(Actor* self, class Actor* apTarget, int aePriority);
extern bool FUN_140daf7c0(Actor const* self);
extern bool FUN_140db86e0(Actor const* self);
extern bool FUN_140daf7e0(Actor const* self);
extern bool FUN_140f20d70(ActorMover const* self);
extern bool FUN_140d79b00(Actor* self, bool abIncludeMount);
extern float FUN_14065d050(class Actor* apActor, class Actor* apFollowTarget);
extern float FUN_14065cfb0(float afbasePackRadius);
extern float FUN_14065cfe0(float afbasePackRadius);
extern int FUN_140726610(PackageLocation const* self);
extern class TESPackage* FUN_140e72bb0(AIProcess* self);
extern void FUN_140e72c50(AIProcess* self, class Actor& arActor);
extern bool FUN_140e28f80(AIProcess* self, class Actor* apActor, bool abFlag);
extern void FUN_140e2a670(AIProcess* self, class Actor& arActor);
extern float FUN_140d866a0(Actor const* self);
extern float FUN_140410b80(TESObjectREFR const* self);
extern float FUN_14065cff0(float afbasePackRadius);
extern class ExtraFollowerSwimBreadcrumbs* FUN_1400943f0(ExtraDataList* self);
extern unsigned char FUN_140d71b70(Actor const* self);
extern bool FUN_142489ab0(BSPathingLocation* self, struct FindTriangleForLocationFilter& arFilter);
extern bool FUN_142489fb0(BSPathingLocation* self, struct FindTriangleForLocationFilter& arFilter);
extern class bhkCharacterController* FUN_140d73a00(Actor const* self);
extern int FUN_1416a60d0(hknpCharacterContext const* self);
extern class BSNavmeshInfo const* FUN_142489760(BSPathingLocation const* self);
extern bool FUN_1400bebe0(ExtraFollowerSwimBreadcrumbs* self, int aeLeaderState, class NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);
extern struct ExtraFollowerSwimBreadcrumb const* FUN_1400bed90(ExtraFollowerSwimBreadcrumbs* self);
extern bool FUN_140d71a40(Actor const* self);
extern void FUN_1400beda0(ExtraFollowerSwimBreadcrumbs* self);
extern class NavMeshInfoMap* FUN_1400fde70(TES* self);
extern class TESObjectCELL* FUN_14073dab0(NavMesh const* self);
extern void FUN_140daeda0(Actor* self, float afDecelerationMult);
extern class bhkCharacterController* FUN_140e72d50(AIProcess* self);
extern void FUN_141d98f60(bhkCharacterController* self, int aeType);
extern void FUN_140daf5f0(Actor* self, BSTSmartPointer<IMovementParameters>& aspRetParameters);
extern void FUN_1424c28d0(BSPathingRequest* self);
extern class TESForm* FUN_14073daf0(NavMesh const* self);
extern void FUN_140daf160(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, class NiPoint3 const& aGoalLocation, class TESForm* apSpace, float afTargetRadius, class BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly);
extern void FUN_140daf050(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, class NiPoint3 const& aGoalLocation, class TESObjectCELL* apCell, class TESWorldSpace* apWorldSpace, float afTargetRadius, class BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
extern bool FUN_140dae310(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspPathingRequest);
extern bool FUN_140daf800(Actor const* self);
extern unsigned short FUN_140e23040(ActorState const* self);
extern int FUN_140e3bae0(AIProcess* self, class Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);
extern void FUN_140e3bc40(AIProcess* self, class Actor* apActor, int emovemode, bool abCheckAlwaysRun);
extern int FUN_140d97f00(Actor* self, class Actor& arLeader, int emovemode, float afbaseRadius, float afDistToTargetSq);
extern bool FUN_140e22fe0(ActorState* self, unsigned short anMoveMode);
extern float FUN_140d97ad0(Actor const* self);
extern float FUN_14065d010(float afbasePackRadius);
extern void FUN_140d97c90(Actor* self, class Actor& arLeader, float& fspeed, float afMinRadius, float afMaxRadius, float afDistToTarget);
extern float FUN_140d97b30(Actor const* self);
extern bool FUN_140dae8e0(Actor const* self, BSTSmartPointer<BSPathingRequest>& aspRetPathingRequest);
extern float FUN_1424cbbc0(IMovementState const* self, float afSpeed);
extern unsigned int FUN_140023350();
extern float FUN_140d875d0(Actor const* self);
extern float FUN_140d875a0(Actor const* self);
extern float FUN_140d87570(Actor const* self);
extern bool FUN_140db8730(Actor const* self);
extern bool FUN_140d9a110(Actor* self);
extern class TESTopicInfo* FUN_1407fa8e0(BGSStoryTeller* self, int aeType, int aeSubtype, class TESObjectREFR* apActor, class TESObjectREFR* apTarget, class TESTopic* apPrevTopic, class BGSDialogueBranch* apBranch, class BGSKeyword* apKeyword);
extern bool FUN_140e2aaa0(AIProcess* self, class Actor* apActor, class TESTopic* apGreetTopic, class TESTopicInfo* apGreetTopicInfo, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);

inline bool IsNavMeshInCell(const NavMesh* apNavMesh, const TESObjectCELL* apCell)
{
    return FUN_14073dab0(apNavMesh) == apCell;
}

class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
};

static inline bool QModifiedFlag(const ActorPackage* package, unsigned int bit)
{
    return (package->iModifiedPackageFlag >> bit) & 1;
}

static inline ActorPackage* GetCurrentPackage(AIProcess* self)
{
    return self->CurrentPackage.pPackage ? &self->CurrentPackage : nullptr;
}

static inline bool QGreetingFlag(const AIProcess* self)
{
    return self->pHigh ? self->pHigh->bGreetingFlag : false;
}

// The follower waits for the player when a created package runs in a cell the actor owns.
static __forceinline bool IsWaitingOnOwnedCell(AIProcess* self, TESPackage* apPackage, Actor* apActor)
{
    if (FUN_140717cf0(apPackage)) {
        ActorPackage* pcurrent = GetCurrentPackage(self);
        if (pcurrent && QModifiedFlag(pcurrent, 9) && QModifiedFlag(pcurrent, 0)) {
            TESObjectCELL* pcell = apActor->pParentCell;
            if (pcell && FUN_1403af7b0(pcell, apActor)) {
                return true;
            }
        }
    }
    return false;
}

// Q14: our helper; the early-return shape is chosen for the bytes.
static inline float GetFollowRadius(TESPackage* apPackage, Actor* apActor, TESObjectREFR* apTarget)
{
    if (apTarget == DAT_145aa4388 || apPackage->pPackTarg) {
        float fradius = FUN_14071e7e0(apPackage, apActor, false);
        if (fradius >= 1.0f) {
            return fradius;
        }
    }
    return DAT_14371b430.uValue.f;
}

// AIProcess has a data-only declaration. The first parameter is the member receiver.
// src: PC_PDB_2019 0x140e4ea40
void ProcessFollow_High(AIProcess* self, Actor* apActor, bool abflag, int aemovemode, bool abPursuit)
{
    TESPackage* ppackage = FUN_140e2a710(self);
    if (!ppackage || ((ppackage->PackData.iPackFlags >> 16) & 1)) {
        return;
    }
    if (FUN_140ea2270(DAT_145aa4388, apActor)) {
        PlayerCharacter* pplayer = DAT_145aa4388;
        TaskQueueInterface* ptaskQueue = DAT_145ac64f0;
        float fintendedDistance = FUN_14071e7e0(ppackage, apActor, false);
        ptaskQueue->FUN_140d5ea30(pplayer->FUN_140d89690(), static_cast<FollowActor*>(apActor)->FUN_140d89690(), fintendedDistance);
    }

    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ab60(self->hTarget, sptarget);
    if (!sptarget) {
        FUN_140e6fe70(self, apActor);
        FUN_14000ab60(self->hTarget, sptarget);
    }
    if (!sptarget || IsDisabled(sptarget)) {
        if (abflag) {
            FUN_140e2a800(self, apActor, 1);
        }
        return;
    }
    {
        BSPointerHandleSmartPointer<TESObjectREFR> sprefPointer(sptarget->spExtraList.pPtr->GetContainerReferenceHandle());
        bool bdeleted = IsDeleted(sptarget);
        if ((bdeleted && !sprefPointer) || IsDisabled(sptarget)) {
            if (bdeleted) {
                FUN_140717de0(ppackage, sptarget, true);
            }
            if (abflag) {
                FUN_140e2a800(self, apActor, 1);
            }
            return;
        }
        if (static_cast<TargetReference*>(sptarget.operator->())->IsDead(true)) {
            if (FUN_140717cf0(ppackage)) {
                FUN_140d892e0(apActor, false);
                FUN_140d7f980(apActor, false, false);
            } else if (FUN_140729520(ppackage->pPackTarg) != 0 && FUN_140729520(ppackage->pPackTarg) != 3) {
                FUN_140e2a310(self);
                FUN_140e2a770(self, 0);
            } else {
                FUN_140717de0(ppackage, sptarget, true);
            }
            return;
        }
    }

    bool bswimming = false;
    NiPointer<Actor> sptarg;
    NiPoint3 targetloc = sptarget->data.Location;
    FollowActor* ptarget = static_cast<FollowActor*>(AsActor(sptarget));
    if (ptarget) {
        sptarg = ptarget;
        bswimming = FUN_140e23070(ptarget, 0x400);
        if (bswimming) {
            if (!FUN_140d719e0(apActor) || !FUN_140d72600(apActor)) {
                return;
            }
        } else if (FUN_140d719a0(apActor)) {
            return;
        }
        if (FUN_140db8920(ptarget) == 3 && !ptarget->IsDead(false) && !IsDisabled(ptarget) && ptarget != apActor
            && ptarget != DAT_145aa4388 && !(ptarget->Get3D() && (ptarget->nVisFlags & 7) == 7)
            && !(static_cast<FollowActor*>(apActor)->Get3D() && (apActor->nVisFlags & 7) == 7)) {
            TESObjectCELL* pcell = ptarget->pParentCell;
            FUN_140d85160(apActor, ptarget->data.Location, ptarget->data.Angle.z, 0.0f, pcell, FUN_14040f290(ptarget), true, true, true);
            return;
        }
    }

    bool bwait = false;
    if (IsWaitingOnOwnedCell(self, ppackage, apActor)) {
        FUN_140e45250(self, apActor, DAT_145aa4388);
        if (AsActor(sptarget) && FUN_140daa460(apActor, AsActor(sptarget), 3)) {
            FUN_140daf7c0(apActor);
            return;
        }
        if (!FUN_140db86e0(apActor) && !FUN_140daf7e0(apActor)) {
            bwait = true;
        } else if (FUN_140d79b00(apActor, false)) {
            static_cast<FollowActor*>(apActor)->InitiateGetUpPackage();
            return;
        }
    }

    ActorMover* pmover = apActor->pActorMover;
    CombatController* pcombat = apActor->pCombatController;
    const float fstraightDistSq = SqrLength(apActor->data.Location - AlignedPoint(targetloc));
    float fdistSq = fstraightDistSq;
    if (pmover && FUN_140f20d70(pmover)) {
        // Q14: the distance is still its initial zero when it reaches the finite check, for the bytes.
        float fpathDist = 0.0f;
        if (_finite(fpathDist) && fstraightDistSq <= fpathDist) {
            fdistSq = fpathDist;
        }
    }

    bool btargetMoving = sptarg && FUN_140db86e0(sptarg);
    float fbaseRadius = GetFollowRadius(ppackage, apActor, sptarget);
    fbaseRadius += FUN_14065d050(apActor, sptarg);
    float fstopRadius = FUN_14065cfb0(fbaseRadius);
    float fslowRadius = btargetMoving ? fstopRadius : FUN_14065cfe0(fbaseRadius);
    float fnearRadius = fslowRadius * 0.75f;
    bool bcrumb = false;

    if (ppackage->PackData.cPackType == 1 && ppackage->pPackLoc
        && (FUN_140726610(ppackage->pPackLoc) < 2 || FUN_140726610(ppackage->pPackLoc) == 6)
        && ppackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abflag) {
            FUN_140e2a800(self, apActor, 1);
            if (FUN_140717cf0(ppackage)) {
                if (FUN_140e72bb0(self)) {
                    FUN_140e72c50(self, *apActor);
                    FUN_140e28f80(self, apActor, false);
                } else {
                    FUN_140e2a670(self, *apActor);
                    FUN_140e28f80(self, apActor, false);
                }
                return;
            }
            FUN_140daf7c0(apActor);
        }
    } else {
        float fmoved = (self->pMiddleHigh->lastSeenPosition - targetloc).Length();
        if (sptarg && (bswimming || IsUnderwater(sptarg))) {
            targetloc.z += FUN_140d866a0(sptarg);
            float fwater = FUN_140410b80(sptarg);
            if (targetloc.z >= fwater) {
                targetloc.z = fwater;
            }
        }
        if (DAT_14371afb0.uValue.f < fnearRadius) {
            fnearRadius = DAT_14371afb0.uValue.f;
        }
        float fextraRadius = pcombat ? 0.0f : 50.0f;
        float fstartRadius = FUN_14065cff0(fbaseRadius);

        if (sptarg && sptarg == DAT_145aa4388) {
            ExtraFollowerSwimBreadcrumbs* pcrumbs = FUN_1400943f0(apActor->spExtraList.pPtr);
            if (pcrumbs) {
                apActor->AddChange(0x80000000);
                ScopedLocation leaderLoc = DAT_1458cd038->FUN_140768570(sptarg);
                FindTriangleForLocationTraversableFilter filter(FUN_140d71b70(apActor), 0.0f, 64.0f);
                if (FUN_142489ab0(&leaderLoc, filter) || FUN_142489fb0(&leaderLoc, filter)) {
                    int estate = 0;
                    if (bswimming || IsUnderwater(sptarg)) {
                        estate = 2;
                    } else {
                        bhkCharacterController* pcontroller = FUN_140d73a00(sptarg);
                        if (pcontroller && FUN_1416a60d0(&pcontroller->Context) == 0) {
                            estate = 1;
                        }
                    }
                    const BSNavmeshInfo* pleaderInfo = FUN_142489760(&leaderLoc);
                    unsigned int uileaderNavMesh = pleaderInfo ? pleaderInfo->NavMeshID : 0;
                    FUN_1400bebe0(pcrumbs, estate, leaderLoc.Location, uileaderNavMesh);
                    if (FUN_1400bed90(pcrumbs)) {
                        if (FUN_140d71a40(apActor) || (estate == 2 && FUN_140e23070(apActor, 0x400)) || IsUnderwater(apActor)
                            || (estate == 1 && FUN_140d73a00(apActor) && FUN_1416a60d0(&FUN_140d73a00(apActor)->Context) == 0)) {
                            ScopedLocation myLoc = DAT_1458cd038->FUN_140768570(apActor);
                            FindTriangleForLocationTraversableFilter filter2(FUN_140d71b70(apActor), 0.0f, 64.0f);
                            if (FUN_142489ab0(&myLoc, filter2) || FUN_142489fb0(&myLoc, filter2)) {
                                const BSNavmeshInfo* pmyInfo = FUN_142489760(&myLoc);
                                unsigned int uimyNavMesh = pmyInfo ? pmyInfo->NavMeshID : 0;
                                if (uimyNavMesh == uileaderNavMesh) {
                                    bcrumb = false;
                                    while (FUN_1400bed90(pcrumbs)) {
                                        FUN_1400beda0(pcrumbs);
                                    }
                                }
                            }
                        }
                    }
                }
                const ExtraFollowerSwimBreadcrumb* pcrumb = FUN_1400bed90(pcrumbs);
                if (pcrumb) {
                    bcrumb = true;
                    if (FUN_140daf7c0(apActor)) {
                        BSTSmartPointer<NavMesh> spnavMesh;
                        BSNavmeshInfo* pcrumbInfo = FUN_1400fde70(DAT_145aa4288)->infoMap.GetNavMeshInfo(pcrumb->uiNavMeshID);
                        if (pcrumbInfo) {
                            BSNavmesh* pnav = pcrumbInfo->pNavMesh;
                            if (pnav) {
                                spnavMesh = static_cast<NavMesh*>(pnav);
                            }
                        }
                        if ((!spnavMesh || IsNavMeshInCell(spnavMesh, apActor->pParentCell))
                            && SqrLengthXY(apActor->data.Location - AlignedPoint(pcrumb->Location)) < 10000.0f
                            && fabsf(apActor->data.Location.z - pcrumb->Location.z) < 100.0f) {
                            FUN_140daeda0(apActor, 1.0f);
                            if (!FUN_140d71a40(apActor)) {
                                bhkCharacterController* pcontroller = FUN_140e72d50(self);
                                if (pcontroller) {
                                    FUN_141d98f60(pcontroller, pcrumb->bSwimming ? 2 : 0);
                                }
                            }
                            FUN_1400beda0(pcrumbs);
                            bcrumb = FUN_1400bed90(pcrumbs) != nullptr;
                        } else {
                            BSTSmartPointer<PathingRequest> sppathRequest(new PathingRequest);
                            if (abPursuit) {
                                BSTSmartPointer<IMovementParameters> spparameters;
                                FUN_140daf5f0(apActor, spparameters);
                                sppathRequest->spDefaultParameters = spparameters;
                                FUN_1424c28d0(sppathRequest);
                            }
                            if (spnavMesh) {
                                FUN_140daf160(apActor, BSTSmartPointer<BSPathingRequest>(sppathRequest), pcrumb->Location, FUN_14073daf0(spnavMesh), 100.0f, nullptr, false);
                            } else {
                                // Q14: sprequest is our name; the symbols list no such local, but the bytes need a named one.
                                BSTSmartPointer<BSPathingRequest> sprequest(sppathRequest);
                                TESObjectCELL* pcell = apActor->pParentCell;
                                FUN_140daf050(apActor, sprequest, pcrumb->Location, pcell, FUN_14040f290(apActor), 100.0f, nullptr, false);
                            }
                            FUN_140dae310(apActor, sppathRequest);
                            targetloc = pcrumb->Location;
                        }
                    }
                }
            }
        }

        if (!bcrumb && (FUN_140db86e0(apActor) || fdistSq > fstartRadius * fstartRadius)) {
            if (!bwait && fmoved <= fnearRadius) {
                if ((!sptarg || !FUN_140db86e0(sptarg)) && static_cast<FollowActor*>(apActor)->IsAtPoint(targetloc, fextraRadius + fslowRadius, false, false)) {
                    // Skip the path request and continue with the movement update.
                    goto animate;
                }
                if (FUN_140daf800(apActor)) {
                    FUN_140daf7e0(apActor);
                    // Skip the path request and continue with the movement update.
                    goto animate;
                }
            }
            if (abPursuit) {
                if (fdistSq > DAT_14371afc8.uValue.f * DAT_14371afc8.uValue.f) {
                    if (!FUN_140daa460(apActor, sptarg, 3)) {
                        self->pMiddleHigh->fPursueTimer += DAT_145b5b6d0;
                        if (self->pMiddleHigh->fPursueTimer >= 30.0f) {
                            FUN_140e2a800(self, apActor, 3);
                            self->pMiddleHigh->fPursueTimer = 0.0f;
                            return;
                        }
                    } else {
                        self->pMiddleHigh->fPursueTimer = 0.0f;
                    }
                } else {
                    self->pMiddleHigh->fPursueTimer = 0.0f;
                }
            }
            {
                BSTSmartPointer<PathingRequest> sppathRequest(new PathingRequest);
                BSTSmartPointer<IMovementParameters> spparameters;
                if (abPursuit) {
                    FUN_140daf5f0(apActor, spparameters);
                    FUN_1424c28d0(sppathRequest);
                }
                {
                    // Q14: sprequest is our name; the symbols list no such local, but the bytes need a named one.
                    BSTSmartPointer<BSPathingRequest> sprequest(sppathRequest);
                    TESObjectCELL* pcell = sptarget->pParentCell;
                    FUN_140daf050(apActor, sprequest, targetloc, pcell, FUN_14040f290(sptarget), fslowRadius, nullptr, false);
                }
                sppathRequest->spDefaultParameters = spparameters;
                FUN_140dae310(apActor, sppathRequest);
                self->pMiddleHigh->lastSeenPosition = sptarget->data.Location;
            }
        }
    animate:
        if (!FUN_140daf7c0(apActor)) {
            bool balwaysRun = true;
            if (sptarg) {
                balwaysRun = (FUN_140e23040(sptarg.operator->()) >> 7) & 1;
            }
            // Q14: each branch makes its own movement update call; the compiler merges them, and the extra use orders the slots.
            if (aemovemode == -1) {
                bool balarm = false;
                if (ppackage->PackData.cPackType == 21) {
                    balarm = true;
                }
                if (IsWaitingOnOwnedCell(self, ppackage, apActor)) {
                    aemovemode = 65;
                } else {
                    aemovemode = FUN_140e3bae0(self, apActor, fdistSq, fslowRadius * fslowRadius, fslowRadius * fslowRadius * 4.0f, balarm, false);
                }
                FUN_140e3bc40(self, apActor, aemovemode, balwaysRun);
            } else {
                FUN_140e3bc40(self, apActor, aemovemode, balwaysRun);
            }
        }
    }

    Actor* pleader = nullptr;
    // Q14: sppackTarget is our name; the symbols list no such local, but the bytes need a named one.
    BSPointerHandleSmartPointer<TESObjectREFR> sppackTarget(static_cast<FollowActor*>(apActor)->FUN_140d7f750());
    if (sppackTarget) {
        pleader = AsActor(sppackTarget);
    }
    unsigned short emode = FUN_140e23040(apActor);
    if (pleader) {
        emode = FUN_140d97f00(apActor, *pleader, emode, fbaseRadius, fdistSq);
        FUN_140e22fe0(apActor, emode);
    }
    bool brun = (emode & 0x80) && (emode & 0xf);
    bool bwalk = !brun;
    float fdist = sqrtf(fdistSq);
    float fspeed = 0.0f;
    if (brun) {
        float frunSpeed = FUN_140d97ad0(apActor);
        if (pleader) {
            FUN_140d97c90(apActor, *pleader, frunSpeed, FUN_14065cfb0(fbaseRadius), FUN_14065d010(fbaseRadius), fdist);
        }
        fspeed = frunSpeed;
    }
    if (bwalk) {
        float fwalkSpeed = FUN_140d97b30(apActor);
        if (pleader) {
            FUN_140d97c90(apActor, *pleader, fwalkSpeed, FUN_14065cfb0(fbaseRadius), FUN_14065d010(fbaseRadius), fdist);
        }
        if (!brun) {
            fspeed = fwalkSpeed;
        }
    }
    {
        BSTSmartPointer<BSPathingRequest> sppathRequest;
        FUN_140dae8e0(apActor, sppathRequest);
        float fnormalSpeed = FUN_1424cbbc0(apActor, fspeed);
        if (sppathRequest) {
            BSTSmartPointer<IMovementParameters> spparameters(sppathRequest->spDefaultParameters);
            if (spparameters && spparameters->GetClassTypeV() == FUN_140023350()) {
                static_cast<MovementParameters*>(spparameters.pObject)->Set(fnormalSpeed, FUN_140d87570(apActor), FUN_140d875a0(apActor), DAT_143794cc8, FUN_140d875d0(apActor));
            } else {
                BSTSmartPointer<MovementParameters> spnewParameters(
                    new MovementParameters(DAT_143794cc8, fnormalSpeed, FUN_140d87570(apActor), FUN_140d875a0(apActor), FUN_140d875d0(apActor)));
                sppathRequest->spDefaultParameters = BSTSmartPointer<IMovementParameters>(spnewParameters);
            }
        }
    }

    if (!bcrumb && fdistSq < fstopRadius * fstopRadius && (sptarget != DAT_145aa4388 || FUN_140daa460(apActor, DAT_145aa4388, 3))
        && !FUN_140daf7c0(apActor) && !FUN_140db8730(apActor)) {
        AIProcess* pprocess = nullptr;
        if (FUN_140db8920(apActor) == 0) {
            pprocess = apActor->pCurrentProcess;
        }
        if (FUN_140d9a110(apActor) && pprocess) {
            TESTopicInfo* pgreeting = FUN_1407fa8e0(DAT_1458d0778, 7, 86, apActor, DAT_145aa4388, nullptr, nullptr, nullptr);
            apActor->hDialogueItemTarget.iBits = DAT_145aa4388->GetHandle().iBits;
            if (pgreeting || QGreetingFlag(self)) {
                TESTopic* ptopic = nullptr;
                if (pgreeting) {
                    ptopic = pgreeting->pParentTopic;
                }
                FUN_140e2aaa0(pprocess, apActor, ptopic, pgreeting, false, false, true, false);
            }
        }
    }
}
