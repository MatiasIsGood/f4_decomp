// src/f4staging/f4blk_1409b0000_5_f2_mnipoint3a-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"

// @f4 0x1409b5830
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1409b5830 {
// src: PC_PDB_2019 0x1409b5830 (the function name and its locals)
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatController;
class CombatBehaviorController;
class CombatBlackboard;
class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (the class template: the member, the constructors, the destructor, the assignment, the conversion, the dereference, Acquire and Release; the bodies as the game's own copies of the reference instance have them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }
    bool operator==(T* pObject) const { return m_pObject == pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the struct template, its members)
template <class TFirstType, class TSecondType>
struct BSTTuple
{
    TFirstType First;
    TSecondType Second;
};

// src: PDB 1.10.155 (class over the kit's allocator and base, operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

class CombatSuppressiveFireBehavior
{
public:
    enum TYPE
    {
        NONE = 0,
        ADVANCE = 1,
        FLANK = 2,
        FALLBACK = 3,
        TAKE_COVER = 4,
        TYPE_COUNT = 5
    };
};

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <class T>
class CombatFlagsT
{
};

template <>
class CombatFlagsT<int>
{
public:
    CombatFlagsT(int aiFlags) : Flags(aiFlags) {}
    bool QFlag(int aiFlag) const { return (Flags & aiFlag) != 0; }

    int Flags;    // 0x00
};

// src: PDB 1.10.155 (class, IsAttackingFromCover, the bitfields of its second word; the size, 0x10)
class ActorState
{
public:
    bool IsAttackingFromCover() const { return nStance >= 2 && nStance <= 5 && (nGunState == 6 || nGunState == 8); }

    uint8_t unknown000[0xc];
    unsigned int bReanimating : 1;          // 0x0c bit 0
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
};

class TESBoundObject;

// src: PDB 1.10.155 (struct, members; the size, 0x30)
// align(16): measured need; the function differs on both unit flag sets without it
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;              // 0x00
    NiPoint3A Location;           // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

// src: PDB 1.10.155 (base TESForm, the data member at 0xc0; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xa0];
    OBJ_REFR data;    // 0xc0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x18, up to ActorState at 0x128)
class MagicTarget
{
public:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (bases TESObjectREFR, MagicTarget and ActorState; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint8_t unknown138[0x358];
};

// src: PDB 1.10.155 (class, the static methods used)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const NiPoint3& arPoint);
};

// src: PDB 1.10.155 (class, the static method used)
class CombatAIFormulas
{
public:
    static float CalcTimeUntilReload(Actor* apActor);
};

float GetAngleDelta(float afAngle1, float afAngle2);

extern const float DAT_143721458;
extern const float DAT_143725448;
extern const float DAT_143721470;
extern const float DAT_143725460;
extern const float DAT_143725478;
extern const float DAT_143725490;
extern const float DAT_1437254a8;
extern const float DAT_1437254c0;
extern const float DAT_1437254d8;
extern const float DAT_143725508;
extern const float DAT_1437254f0;
extern const float DAT_143725520;
extern const float DAT_142c48d60;
extern float DAT_145a5d090;

// src: PDB 1.10.155 (base CombatEventT over CombatEvent, members, CalculateSuppressorScore with its parameters; the size, 0x50)
class CombatSuppressiveFireRequest
{
public:
    float CalculateSuppressorScore(Actor* apSuppressor, const NiPoint3& arTargetLocation) const;

    uint8_t unknown000[0x18];
    Actor* pActor;                                                      // 0x18
    NiPoint3 ActorLocation;                                             // 0x20
    NiPoint3 ThreatLocation;                                            // 0x2c
    float fActorThreatAngle;                                            // 0x38
    uint8_t unknown03c[4];
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                // 0x40
    CombatSuppressiveFireBehavior::TYPE eType;                          // 0x48
    CombatFlagsT<int> Flags;                                            // 0x4c
};

float CombatSuppressiveFireRequest::CalculateSuppressorScore(Actor* apSuppressor, const NiPoint3& arTargetLocation) const
{
    float fScore = 0.0f;    // the running score, accumulated through the nested tests (the PDB lists no such local)
    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apSuppressor, ActorLocation);    // the suppressor distance squared, a call result used twice (the PDB lists no such local)
    if (fDistanceSquared < DAT_143721458 * DAT_143721458)
    {
        NiPoint3 threatVector = arTargetLocation - ThreatLocation;
        if (threatVector * threatVector < DAT_143725448 * DAT_143725448)
        {
            __declspec(align(16)) NiPoint3A threatLocationA = ThreatLocation;    // Q14: the aligned threat location, kept for the bytes (560 bytes with it, 563 bytes as a plain member operand; the PDB lists no such local)
            threatVector = apSuppressor->data.Location - threatLocationA;
            float fAngleDelta = GetAngleDelta(fActorThreatAngle, threatVector.GetZAngleFromVector());    // the angle delta, a call result used twice (the PDB lists no such local)
            if (fabsf(fAngleDelta) < DAT_145a5d090 * DAT_143721470)
            {
                float fTimeUntilReload = apSuppressor->nGunState == 4 ? 0.0f : CombatAIFormulas::CalcTimeUntilReload(apSuppressor);    // the reload time, a call result used twice (the PDB lists no such local)
                if (fTimeUntilReload > DAT_1437254d8 || !apSuppressor->IsAttackingFromCover())
                {
                    fScore = DAT_143725460 * DAT_143725460 / fDistanceSquared;
                    if (fScore >= DAT_143725478)
                        fScore = DAT_143725478;
                    float fAngleScore = DAT_143725490 * DAT_145a5d090 / fabsf(fAngleDelta);    // the clamped angle factor, adjusted below (the PDB lists no such local)
                    if (fAngleScore >= DAT_1437254a8)
                        fAngleScore = DAT_1437254a8;
                    fScore *= fAngleScore;
                    float fReloadFactor;    // the reload factor, assigned in the branches below (the PDB lists no such local)
                    if (fTimeUntilReload < DAT_1437254c0)
                    {
                        if (Flags.QFlag(1))
                            fReloadFactor = DAT_143725508;
                        else
                            fReloadFactor = DAT_1437254f0;
                    }
                    else
                        fReloadFactor = DAT_142c48d60;
                    fScore *= fReloadFactor;
                    fScore *= (apSuppressor == pActor ? DAT_143725520 : DAT_142c48d60);
                }
            }
        }
    }
    return fScore;
}
}   // namespace f4m_1409b5830
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
