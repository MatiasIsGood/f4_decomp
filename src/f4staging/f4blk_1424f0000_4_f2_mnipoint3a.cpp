// src/f4staging/f4blk_1424f0000_4_f2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <math.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1424f47c0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1424f47c0 {
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f47c0

extern const __m128 DAT_142c4a520;   // DirectX::g_XMInfinity

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, 0x70 bytes)
    struct MaxSpeeds
    {
        // Q14: stand-in constructor: the game zeroes the 0x1c floats in place (one string store)
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019 (IdleMovementData, 0xd0 bytes)
struct __declspec(align(16)) IdleMovementData
{
    NiPoint3A Translation;                       // 00
    NiPoint3A Rotation;                          // 10
    NiPoint3A StartVelocity;                     // 20
    NiPoint3A EndVelocity;                       // 30
    NiPoint3A StartRotSpeed;                     // 40
    NiPoint3A EndRotSpeed;                       // 50
    NiPoint3A AverageRotSpeed;                   // 60
    NiPoint3A TranslationUntilAllowRotation;     // 70
    NiPoint3A VelocityAtAllowRotation;           // 80
    NiPoint3A RotSpeedAtAllowRotation;           // 90
    float fDuration;                             // A0
    float fTweenStart;                           // A4
    float fTweenEnd;                             // A8
    float fRotationTweenStart;                   // AC
    float fRotationTweenEnd;                     // B0
    float SyncAnimTimes[4];                      // B4
    bool bUsesAllowRotation;                     // C4
};

// src: PC_PDB_2019 (IdleResultMovementData, 0xe0 bytes)
struct IdleResultMovementData
{
    IdleMovementData MovementData;               // 00
    BSFixedString DynamicAnimationFilename;      // D0
    unsigned int IdleFormID;                     // D8
};

struct __declspec(align(16)) CurrentMovementData
{
    NiPoint3A MovementSpeed;                     // 00
    NiPoint3A RotationSpeed;                     // 10
};

struct __declspec(align(16)) DesiredMovementData
{
    NiPoint3A Position;                          // 00
    NiPoint3A Orientation;                       // 10
    NiPoint3A MovementSpeed;                     // 20
    NiPoint3A RotationSpeed;                     // 30
};

// src: PC_PDB_2019 (IdleSelectionMovementData)
struct __declspec(align(16)) IdleSelectionMovementData
{
    unsigned int eType;                          // 00
    CurrentMovementData CurrentMovement;         // 10
    DesiredMovementData DesiredMovement;         // 30
    Movement::MaxSpeeds Speeds;                  // 70
    bool bRequestQuickTurn;                      // E0
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlignAlloc<Alignment>)
template <unsigned int Alignment>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    // Q14: stand-in for the arena's iterator: begin, end and the page-crossing increment
    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32> PotentialIdleArena;

// src: PC_PDB_2019 (IMovementQueryPathFollowing: the slots used here)
struct IMovementQueryPathFollowing
{
    virtual ~IMovementQueryPathFollowing();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual bool QPointAndTangentAtDistance(float afDistance, NiPoint3A& arPoint, NiPoint3A& arTangent,
                                            const float& afParameter) const;   // 70
    // Q14: the three-argument form passes a parameter of -1 by address to the virtual query
    bool QPointAndTangentAtDistance(float afDistance, NiPoint3A& arPoint, NiPoint3A& arTangent) const
    {
        float fParameter = -1.0f;
        return QPointAndTangentAtDistance(afDistance, arPoint, arTangent, fParameter);
    }
    virtual void Unknown78();
    virtual void Unknown80();
    virtual void Unknown88();
    virtual void Unknown90();
    virtual void Unknown98();
    virtual void UnknownA0();
    virtual void UnknownA8();
    virtual void UnknownB0();
    virtual void UnknownB8();
    virtual void UnknownC0();
    virtual void UnknownC8();
    virtual bool QCurrentPathDirection(NiPoint3A& arDirection) const;                  // D0
};

// src: PC_PDB_2019 (IMovementState: the slots and members used here)
struct IMovementState
{
    virtual ~IMovementState();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void DoGetEulerAngles(NiPoint3A& arAngles) const;                          // 20
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arMaxSpeeds) const;        // 50

    float DenormalizeAcceleration(float afAcceleration) const;
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

float BSAngleWrap(float afAngle);
float BSAngleWrapAndAbs(float afAngle);

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
    float NormalizeSpeed(float afSpeed, const Movement::MaxSpeeds& arMaxSpeeds);
    void GetMaxRotationSpeedFromNormalizedSpeed(float afNormalizedSpeed, const Movement::MaxSpeeds& arMaxSpeeds,
                                                NiPoint3& arRotationSpeed);
    bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arTime, float& arDistance);
    float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float afSpeed, float afAngleAcceleration,
                                                       float afMaxRotationSpeed, float afDistance,
                                                       float afAngle);
}

struct ISelectIdleFilter
{
    virtual ~ISelectIdleFilter();
    virtual const IdleResultMovementData* operator()(const PotentialIdleArena& arPotentialIdleA) = 0;
};

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 (MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData, 0x28 bytes)
    struct SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter
    {
        virtual const IdleResultMovementData* operator()(const PotentialIdleArena& arPotentialIdleA);

        const IdleSelectionMovementData& rIdleSelectionMovementDataC;    // 08
        const IMovementState& rStateC;                                   // 10
        const IMovementQueryPathFollowing* pPathFollowingInterfaceC;     // 18
        const float fDistanceToGoalC;                                    // 20
        const bool bCheckFinalHeadingC;                                  // 24
        const bool bCheckFinalMovementRotationC;                         // 25
    };
}

static const float NI_PI = 3.1415927f;
static const float fMinPathDistance = 10.0f;
static const float fStopDistanceFraction = 0.3f;

// the speed below which a movement counts as standing still
// Q14: a unit-local constant: the game hoists it into a saved register and reloads it from read-only data after calls
static const float fMinMovingSpeed = 5.0f;
extern const float DAT_1465946f0;
extern const float DAT_1465946fc;
// Q14: unit-local statics with dynamic initializers (the game's start-up code copies them from DAT_1465946f0 and
// DAT_1465946fc into zero-initialized data); the function reads each one from memory at every use
static const float DAT_1465946f4 = DAT_1465946f0; // fSmallAngleS
static const float DAT_146594700 = DAT_1465946fc; // fMaxAngleToConsiderForwardC
extern float DAT_14659470c; // fIdleSelectMovementAngleMaxDifferenceSC
extern float DAT_146594714; // fIdleSelectMaxAngleDifferenceInPathSC

extern SettingT<INISettingCollection> DAT_1438a48e8; // +8 = DAT_1438a48f0
extern SettingT<INISettingCollection> DAT_1438a4928; // +8 = DAT_1438a4930
extern SettingT<INISettingCollection> DAT_1438a4940; // +8 = DAT_1438a4948
extern SettingT<INISettingCollection> DAT_1438a4958; // +8 = DAT_1438a4960
extern SettingT<INISettingCollection> DAT_1438a4970; // +8 = DAT_1438a4978
extern SettingT<INISettingCollection> DAT_1438a4988; // +8 = DAT_1438a4990
extern SettingT<INISettingCollection> DAT_1438a49a0; // +8 = DAT_1438a49a8
extern SettingT<INISettingCollection> DAT_1438a49b8; // +8 = DAT_1438a49c0

// Q14: stand-in for the engine's inline wrap of a value into a range (fmodf on either side)
inline void BSWrap(float& aVal, const float aMin, const float aMax)
{
    if (aMin <= aMax)
    {
        if (aVal > aMax)
            aVal = fmodf(aVal - aMin, aMax - aMin) + aMin;
        else if (aVal < aMin)
            aVal = fmodf(aVal - aMin, aMax - aMin) + aMax;
    }
}

// Q14: stand-in for the engine's SIMD unitize of an aligned point that returns the length (zero when the length is
// zero or infinite), with the same masks as DirectXMath
inline float UnitizeXM(NiPoint3A& arPoint)
{
    // Q14: keep the length and the two masks separate until both outputs are computed.
    __m128 notInfinite = DAT_142c4a520;
    __m128 v = _mm_mul_ps(arPoint, arPoint);
    __m128 s = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, s);
    s = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, s);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)));
    notInfinite = _mm_cmpneq_ps(vLen, notInfinite);
    __m128 nonzero = _mm_cmpneq_ps(_mm_setzero_ps(), vLen);
    __m128 result = _mm_div_ps(arPoint, vLen);
    result = _mm_and_ps(result, nonzero);
    result = _mm_and_ps(result, notInfinite);
    _mm_store_ps(&arPoint.x, result);
    return _mm_cvtss_f32(_mm_and_ps(vLen, notInfinite));
}
// Q14: the same unitize with explicit aligned loads of the point; only the potential end direction goes through this form
inline float UnitizeLoadedXM(NiPoint3A& arPoint)
{
    // Q14: keep the length and the two masks separate until both outputs are computed.
    __m128 notInfinite = DAT_142c4a520;
    __m128 v = _mm_mul_ps(_mm_load_ps(&arPoint.x), _mm_load_ps(&arPoint.x));
    __m128 s = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
    v = _mm_add_ss(v, s);
    s = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
    v = _mm_add_ss(v, s);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)));
    notInfinite = _mm_cmpneq_ps(vLen, notInfinite);
    __m128 nonzero = _mm_cmpneq_ps(_mm_setzero_ps(), vLen);
    __m128 result = _mm_div_ps(_mm_load_ps(&arPoint.x), vLen);
    result = _mm_and_ps(result, nonzero);
    result = _mm_and_ps(result, notInfinite);
    _mm_store_ps(&arPoint.x, result);
    return _mm_cvtss_f32(_mm_and_ps(vLen, notInfinite));
}

// Q14: stand-in for the engine's SIMD length of an aligned point (zero when infinite)
inline float LengthXM(const __m128& aXM)
{
    __m128 length = _mm_mul_ps(aXM, aXM);
    __m128 temp = _mm_shuffle_ps(length, length, _MM_SHUFFLE(1, 2, 1, 2));
    length = _mm_add_ss(length, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    length = _mm_add_ss(length, temp);
    length = _mm_sqrt_ps(_mm_shuffle_ps(length, length, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

// src: PC_PDB_2019 0x14070b4d0 (a shared header inline, visible to this unit)
// @f4-second-body 0x14070b4d0
float BSAngleWrap(float afAngle)
{
    BSWrap(afAngle, -NI_PI, NI_PI);
    return afAngle;
}
// src: PC_PDB_2019 0x14070b530 (a shared header inline, visible to this unit)
// @f4-second-body 0x14070b530
float BSAngleWrapAndAbs(float afAngle)
{
    return fabsf(BSAngleWrap(afAngle));
}


// src: PC_PDB_2019 0x140f4d0b0
// @f4-second-body 0x140f4d0b0
void MovementUtils::WrapEulerAngleVector(NiPoint3A& arAngles)
{
    BSWrap(arAngles.x, -NI_PI, NI_PI);
    BSWrap(arAngles.y, -NI_PI, NI_PI);
    BSWrap(arAngles.z, -NI_PI, NI_PI);
}

// Q14: a 16-byte aligned point for the direction and angle locals; it stands in for the 16-byte alignment the shared
// NiPoint3A header does not declare (the game moves these locals with aligned 16-byte loads and stores)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
    AlignedPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
};

const IdleResultMovementData* MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData::operator()(
    const PotentialIdleArena& arPotentialIdleA)
{
    float fBestScore = FLT_MAX;
    const IdleResultMovementData* pBestIdle = 0;

    for (PotentialIdleArena::Iterator it = arPotentialIdleA.begin(), itEnd = arPotentialIdleA.end(); it != itEnd; ++it)
    {
        const IdleMovementData& rMovementData = it->MovementData;

        AlignedPoint3A orientationDifference = rIdleSelectionMovementDataC.DesiredMovement.Orientation - rMovementData.Rotation;
        MovementUtils::WrapEulerAngleVector(orientationDifference);
        AlignedPoint3A currentMovementAngle_BS;
        currentMovementAngle_BS = rIdleSelectionMovementDataC.CurrentMovement.MovementSpeed;
        const float fCurrentSpeed = UnitizeXM(currentMovementAngle_BS);
        AlignedPoint3A potentialMovementStartAngle_WS;
        potentialMovementStartAngle_WS = rMovementData.StartVelocity;
        const float fPotentialStartSpeed = UnitizeXM(potentialMovementStartAngle_WS);
        AlignedPoint3A desiredMovementAngle_BS;
        desiredMovementAngle_BS = rIdleSelectionMovementDataC.DesiredMovement.MovementSpeed;
        const float fDesiredSpeed = UnitizeXM(desiredMovementAngle_BS);
        AlignedPoint3A potentialMovementAngle_WS;
        potentialMovementAngle_WS = rMovementData.EndVelocity;
        const float fPotentialSpeed = UnitizeLoadedXM(potentialMovementAngle_WS);

        float fDesiredAngle;
        if (fDesiredSpeed >= fMinMovingSpeed && (desiredMovementAngle_BS.x != 0.0f || desiredMovementAngle_BS.y != 0.0f))
            fDesiredAngle = desiredMovementAngle_BS.GetZAngleFromVector();
        else
            fDesiredAngle = 0.0f;

        float fPotentialAngle;
        if (fPotentialSpeed >= fMinMovingSpeed && (potentialMovementAngle_WS.x != 0.0f || potentialMovementAngle_WS.y != 0.0f))
            fPotentialAngle = potentialMovementAngle_WS.GetZAngleFromVector() - rMovementData.Rotation.z;
        else
            fPotentialAngle = 0.0f;
        // Q14: the wrap written once after the choice (the zero path skips it after folding)
        BSWrap(fPotentialAngle, -NI_PI, NI_PI);

        float fAngleDifference = fDesiredAngle - fPotentialAngle;
        BSWrap(fAngleDifference, -NI_PI, NI_PI);

        const float fAbsAngleDifference = fabsf(fAngleDifference);
        const float fScaledOrientationDifference = fabsf(rMovementData.Rotation.z) * DAT_1438a4928.Float();
        const float fAbsOrientationDifference = fabsf(orientationDifference.z);
        const float fEndSpeedDifference = fabsf(fDesiredSpeed - fPotentialSpeed);
        const float fStartSpeedDifference = fabsf(fCurrentSpeed - fPotentialStartSpeed);
        const float fAbsDesiredSpeed = fabsf(fDesiredSpeed);
        const float fAbsCurrentSpeed = fabsf(fCurrentSpeed);
        const float fAbsDesiredAngle = fabsf(fDesiredAngle);
        const float fAbsDesiredOrientation = fabsf(rIdleSelectionMovementDataC.DesiredMovement.Orientation.z);

        // Q14: the larger value chosen into a local
        const float fMaxOrientationDifference = fScaledOrientationDifference > DAT_146594700 ? fScaledOrientationDifference : DAT_146594700;

        if (fAbsOrientationDifference > fMaxOrientationDifference)
            continue;
        if (fAbsAngleDifference > DAT_14659470c)
            continue;
        // Q14: each limit computed right before its test
        const float fMaxEndSpeedDifference = DAT_1438a4940.Float() * fPotentialSpeed;
        if (fEndSpeedDifference > (fMaxEndSpeedDifference > fMinMovingSpeed ? fMaxEndSpeedDifference : fMinMovingSpeed))
            continue;
        const float fMaxStartSpeedDifference = DAT_1438a4958.Float() * fPotentialStartSpeed;
        if (fStartSpeedDifference > (fMaxStartSpeedDifference > fMinMovingSpeed ? fMaxStartSpeedDifference : fMinMovingSpeed))
            continue;

        const float fDistance = LengthXM(rMovementData.Translation);
        const float fScaledDistance = fDistance * fStopDistanceFraction;
        // Q14: the larger value chosen into a local
        const float fStopDistanceGuess = fScaledDistance > fMinPathDistance ? fScaledDistance : fMinPathDistance;
        bool bValid = fDistance - fStopDistanceGuess <= fDistanceToGoalC;

        if (bValid && pPathFollowingInterfaceC && fDesiredSpeed >= fMinMovingSpeed && (bCheckFinalHeadingC || bCheckFinalMovementRotationC))
        {
            AlignedPoint3A unusedClosestPathPoint(NiPoint3::ZERO);
            AlignedPoint3A tangentWhenGameCanModifyRotation(NiPoint3::ZERO);
            const float fDistanceToAllowRotation = rMovementData.bUsesAllowRotation ? LengthXM(rMovementData.TranslationUntilAllowRotation) : fDistance;
            if (fDistanceToAllowRotation <= fMinPathDistance)
                bValid = pPathFollowingInterfaceC->QCurrentPathDirection(tangentWhenGameCanModifyRotation);
            else
                bValid = pPathFollowingInterfaceC->QPointAndTangentAtDistance(fDistanceToAllowRotation, unusedClosestPathPoint, tangentWhenGameCanModifyRotation);

            if (bValid && (tangentWhenGameCanModifyRotation.x != 0.0f || tangentWhenGameCanModifyRotation.y != 0.0f))
            {
                AlignedPoint3A stateRot;
                rStateC.DoGetEulerAngles(stateRot);
                const float fPathAngle = BSAngleWrap(tangentWhenGameCanModifyRotation.GetZAngleFromVector() - stateRot.z);

                if (bCheckFinalHeadingC)
                {
                    Movement::MaxSpeeds maxSpeeds;
                    if (fDistance > fMinPathDistance && rStateC.DoGetCurrentMaxSpeeds(maxSpeeds))
                    {
                        const float fAcceleration = rStateC.DenormalizeAcceleration(2.0f);
                        const float fAngleAcceleration = rStateC.DenormalizeAngleAcceleration(DAT_1438a48e8.Float());
                        const float fEndSpeed = LengthXM(rMovementData.EndVelocity);
                        float fEndAngle = BSAngleWrap(stateRot.z + rIdleSelectionMovementDataC.DesiredMovement.Orientation.z);
                        float stopTime = FLT_MAX;
                        float stopDistance = FLT_MAX;
                        bValid = MovementUtils::ComputeTimeAndDistanceToStop(fEndSpeed, fAcceleration, stopTime, stopDistance);
                        if (bValid && rMovementData.bUsesAllowRotation)
                        {
                            AlignedPoint3A tangentAtAnimationEnd(NiPoint3::ZERO);
                            bValid = pPathFollowingInterfaceC->QPointAndTangentAtDistance(fDistance, unusedClosestPathPoint, tangentAtAnimationEnd)
                                && (tangentAtAnimationEnd.x != 0.0f || tangentAtAnimationEnd.y != 0.0f);
                            const float fDistanceAfterAllowRotation = fDistance - fDistanceToAllowRotation;
                            if (bValid && fDistanceAfterAllowRotation >= stopDistance)
                            {
                                fEndAngle = tangentAtAnimationEnd.GetZAngleFromVector();
                                const float fAllowRotationSpeed = LengthXM(rMovementData.VelocityAtAllowRotation);
                                const float fAngle = BSAngleWrap(fEndAngle - tangentWhenGameCanModifyRotation.GetZAngleFromVector());
                                AlignedPoint3A maxRotationSpeedsAtAllowRotation(NiPoint3::ZERO);
                                MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed(MovementUtils::NormalizeSpeed(fAllowRotationSpeed, maxSpeeds), maxSpeeds, maxRotationSpeedsAtAllowRotation);
                                bValid = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(rMovementData.RotSpeedAtAllowRotation.z, fAngleAcceleration, maxRotationSpeedsAtAllowRotation.z, fDistanceAfterAllowRotation, fAngle) >= fAllowRotationSpeed;
                            }
                        }
                        AlignedPoint3A tangentAtStopDistance(NiPoint3::ZERO);
                        if (bValid && stopDistance + fDistance <= fDistanceToGoalC
                            && pPathFollowingInterfaceC->QPointAndTangentAtDistance(stopDistance + fDistance, unusedClosestPathPoint, tangentAtStopDistance)
                            && (tangentAtStopDistance.x != 0.0f || tangentAtStopDistance.y != 0.0f))
                        {
                            const float fAngle = BSAngleWrap(tangentAtStopDistance.GetZAngleFromVector() - fEndAngle);
                            AlignedPoint3A maxRotationSpeedsAtAnimationEnd(NiPoint3::ZERO);
                            MovementUtils::GetMaxRotationSpeedFromNormalizedSpeed(MovementUtils::NormalizeSpeed(fEndSpeed, maxSpeeds), maxSpeeds, maxRotationSpeedsAtAnimationEnd);
                            bValid = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(rMovementData.EndRotSpeed.z, fAngleAcceleration, maxRotationSpeedsAtAnimationEnd.z, stopDistance, fAngle) >= fEndSpeed;
                        }
                    }
                    else if (fDistance <= fMinPathDistance)
                    {
                        bValid = BSAngleWrapAndAbs(rIdleSelectionMovementDataC.DesiredMovement.Orientation.z - fPathAngle) <= DAT_146594714;
                    }
                    else
                    {
                        bValid = false;
                    }
                }

                if (bValid && bCheckFinalMovementRotationC)
                {
                    const NiPoint3A& rDesiredSpeed = rIdleSelectionMovementDataC.DesiredMovement.MovementSpeed;
                    const float fAngle = (rDesiredSpeed.x == 0.0f && rDesiredSpeed.y == 0.0f) ? 0.0f : BSAngleWrapAndAbs(rDesiredSpeed.GetZAngleFromVector() - fPathAngle);
                    bValid = fAngle <= DAT_146594714;
                }
            }
        }

        // Q14: score only candidates that passed both optional rotation checks
        if (bValid)
        {
            const float fOrientationScore = fAbsOrientationDifference / (fAbsDesiredOrientation > DAT_1465946f4 ? fAbsDesiredOrientation : DAT_1465946f4) * 100.0f;
            const float fAngleScore = fAbsAngleDifference / (fAbsDesiredAngle > DAT_1465946f4 ? fAbsDesiredAngle : DAT_1465946f4) * 100.0f;
            const float fEndSpeedScore = fEndSpeedDifference / (fAbsDesiredSpeed > fMinMovingSpeed ? fAbsDesiredSpeed : fMinMovingSpeed) * 100.0f;
            const float fStartSpeedScore = (fAbsCurrentSpeed >= fMinMovingSpeed) ? (fStartSpeedDifference / (fAbsCurrentSpeed > fMinMovingSpeed ? fAbsCurrentSpeed : fMinMovingSpeed) * 100.0f) : 100.0f;
            const float fRotationScore = ((rMovementData.AverageRotSpeed.z * rIdleSelectionMovementDataC.DesiredMovement.Orientation.z >= 0.0f) ? 0.0f : DAT_1438a49b8.Float()) * 100.0f;
            const float fScore = DAT_1438a4988.Float() * fAngleScore
                + DAT_1438a4970.Float() * fOrientationScore
                + DAT_1438a49a0.Float() * fEndSpeedScore
                + DAT_1438a49a0.Float() * fStartSpeedScore
                + fRotationScore;
            if (fScore < fBestScore)
            {
                fBestScore = fScore;
                pBestIdle = &*it;
            }
        }
    }
    return pBestIdle;
}
}   // namespace f4m_1424f47c0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
