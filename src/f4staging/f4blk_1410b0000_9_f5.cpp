// src/f4staging/f4blk_1410b0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1410b9320
namespace f4m_1410b9320 {
// src: PDB 1.10.155 (the function's name, parameter and local names; class, member, method and parameter names,
//      layouts; NiPoint3::ZERO and DEG_1)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-, operator+=, operator*=,
// GetZAngleFromVector, GetUnclampedZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (DecRefCount): the low ten bits of the count word are the references, which the game's own copy
// of DecRefCount (0x14000aa20) tests
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

class BSPathingRequest;
class BSPathingSolution;

// src: PDB 1.10.155 (base, virtual slots 0-12, QClassType)
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3&) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3&, NiPoint3&) const;

    // IMovementQueryPathFollowing::TypeString (src: PDB 1.10.155), the name the interface is registered under, which
    // the shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString DAT_1465948e0;

inline const BSFixedString& IMovementQueryPathFollowing::QClassType()
{
    return DAT_1465948e0;
}

// src: PDB 1.10.155 (virtual slots 0-4)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
};

// src: PDB 1.10.155 (GetMount, QMovementControllerNPC, GetLookAtTarget, GetActorRotation)
class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>&) const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool GetLookAtTarget(NiPoint3& arPoint) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
};

// src: PDB 1.10.155 (names and parameter names)
namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arActorRotation, NiPoint3& arVector);
    void ApplyActorRotationInverse(const NiPoint3& arActorRotation, NiPoint3& arVector);
}

// src: PDB 1.10.155 (name and parameter names)
float GetAngleDelta(float afStartAngle, float afTargetAngle);

// src: PDB 1.10.155 (NiAbs and its parameter), as the game's copy of it (0x1400dab70) is
inline float NiAbs(float fValue)
{
    return fabs(fValue);
}

// src: f4decomp symbol map
extern SettingT<INISettingCollection> fBackPedalAngle;

// NiPoint3::ZERO and DEG_1 (src: PDB 1.10.155), read through their placeholders since the shared map does not name
// them here.
extern const NiPoint3 DAT_145c08da0;
extern const float DAT_145ad87c4;

// src: PC_PDB_2019 0x1410b91a0 (function name, parameter name); src: PDB 1.10.155 (local name)
// The actor that moves for this one: its mount while it rides, else itself.
static Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? spmount : apActor;
}

// CalculateAnticipatedPathLocationAndDirection (src: PDB 1.10.155; file-static in the original, which the shared map
// does not name). Where the actor is expected to be after afTime along the path it follows, and the direction it
// moves in: asks the path-following interface of the moving actor (its mount while it rides). When the actor looks
// at a target more than the back-pedal angle away from that direction, the direction is reversed. A rider's location
// is the mount's, moved by the rider's offset from the mount, and the direction is turned from the mount's rotation
// to the rider's.
bool FUN_1410b9320(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3& arDirection)
{
    bool bResult = false;
    Actor* pActor = GetControllingActor(apActor);
    if (pActor && pActor->QMovementControllerNPC().GetPtr())
    {
        IMovementQueryPathFollowing* pPathFollowing =
            pActor->QMovementControllerNPC()->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing && pPathFollowing->CalculateAnticipatedLocationAndDirection(afTime, arLocation, arDirection))
        {
            NiPoint3 lookAtTarget = DAT_145c08da0;
            if (pActor->GetLookAtTarget(lookAtTarget) && (arDirection.x != 0.0f || arDirection.y != 0.0f))
            {
                NiPoint3 vec = lookAtTarget - arLocation;
                float fdirectionAngle = arDirection.GetZAngleFromVector();
                float flookAngle = fdirectionAngle;
                if (vec.x != 0.0f || vec.y != 0.0f)
                    flookAngle = vec.GetUnclampedZAngleFromVector();
                arDirection *= NiAbs(GetAngleDelta(flookAngle, fdirectionAngle)) > fBackPedalAngle.uValue.f * DAT_145ad87c4
                                   ? -1.0f
                                   : 1.0f;
            }

            if (apActor != pActor)
            {
                arLocation += apActor->data.Location - pActor->data.Location;
                NiPoint3 actorRotation;
                ActorUtils::ApplyActorRotationInverse(pActor->GetActorRotation(actorRotation), arDirection);
                ActorUtils::ApplyActorRotation(apActor->GetActorRotation(actorRotation), arDirection);
            }

            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1410b9320

// @f4 0x1410b9b60
namespace f4m_1410b9b60 {
class TESForm;
class TESObjectWEAP;
class TESObjectREFR {};
class EquippedItem;
class AIProcess;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* GetCurrentProcess() const {
        struct ProcessField { AIProcess* pCurrentProcess; };
        return reinterpret_cast<const ProcessField*>(
            reinterpret_cast<const char*>(this) + 0x300)->pCurrentProcess;
    }
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&);
    static bool IsActorUsingUnarmed(Actor*);
    static float CalculateItemAccurateRange(Actor&, TESObjectREFR*, const BGSObjectInstance&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct OffensiveItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};

struct AccurateItemRange {
    Actor& actor;
    TESObjectREFR*& target;
    float operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::CalculateItemAccurateRange(actor, target, item, 0);
    }
};

struct AccurateAttackRangeVisitor {
    const OffensiveItemFilter& item;
    const AccurateItemRange& range;
    float& result;
};

namespace BSContainer { enum ForEachResult { Continue, Stop }; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor&) const;
};

typedef BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
extern "C" BSSpinLock* FUN_140e7ace0(AIProcess*);
extern "C" const EquippedItems* FUN_140e7ad00(AIProcess*);

template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor*, TESObjectREFR*, const ItemFunctor&, const RangeFunctor&);

// src: PC_PDB_2019 0x1410b9b60
template<>
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const OffensiveItemFilter& arItemFunctor,
                          const AccurateItemRange& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->GetCurrentProcess()) {
        AIProcess* process = apActor->GetCurrentProcess();
        {
            AccurateAttackRangeVisitor visitor = { arItemFunctor, arRangeFunctor, frange };
            BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(process));
            if (const EquippedItems* items = FUN_140e7ad00(process))
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace f4m_1410b9b60

// @f4 0x1410b9df0
namespace f4m_1410b9df0 {
class AIProcess;
class TESObjectWEAP : public TESForm {
public:
    signed char WeaponType() const {
        return reinterpret_cast<const signed char*>(this)[0x2cf];
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatRange {
public:
    float minimum;
    float maximum;
};

class CombatUtilities {
public:
    static bool IsActorUsingUnarmed(Actor*);
    static void CalculateItemRanges(Actor*, const BGSObjectInstance&, CombatRange&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct MeleeItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return item.object->cFormType == 43 &&
            static_cast<unsigned>(static_cast<TESObjectWEAP*>(item.object)->WeaponType() + 1) <= 7;
    }
};

struct MeleeRangeFunctor {
    Actor*& actor;

    float operator()(const BGSObjectInstance& item) const {
        Actor* currentActor = actor;
        CombatRange range;
        range.minimum = 0.0f;
        range.maximum = 0.0f;
        CombatUtilities::CalculateItemRanges(currentActor, item, range, 0);
        return range.maximum;
    }
};

struct EquippedRangeVisitor {
    const MeleeItemFilter& filter;
    const MeleeRangeFunctor& calculate;
    float& range;
};

class EquippedItem;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void FUN_1410bcef0(const EquippedRangeVisitor&);
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00();
};

// src: PC_PDB_2019 0x1410b9df0
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const MeleeItemFilter& arItemFunctor,
                          const MeleeRangeFunctor& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->CurrentProcess()) {
        AIProcess* process = apActor->CurrentProcess();
        {
            EquippedRangeVisitor visitor = {arItemFunctor, arRangeFunctor, frange};
            BSAutoLock<BSSpinLock> guard(process->FUN_140e7ace0());
            if (auto items = process->FUN_140e7ad00())
                items->FUN_1410bcef0(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace f4m_1410b9df0
