// src/f4staging/f4blk_140830000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <float.h>
#include <algorithm>

// @f4 0x140837680
namespace f4m_140837680 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
__forceinline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) {
            if (_InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// Q14: the 16-byte infinity mask NiPoint3A::Length compares against has no name in the symbol map
extern const __m128 DAT_142c4a520;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
    float Length() const
    {
        __m128 kSquared = _mm_load_ps(&x);
        kSquared = _mm_mul_ps(kSquared, kSquared);
        __m128 kOther = _mm_shuffle_ps(kSquared, kSquared, 0x66);
        kSquared = _mm_add_ss(kSquared, kOther);
        kOther = _mm_shuffle_ps(kOther, kOther, 0x55);
        kSquared = _mm_add_ss(kSquared, kOther);
        __m128 kLength = _mm_sqrt_ps(_mm_shuffle_ps(kSquared, kSquared, 0));
        kLength = _mm_and_ps(_mm_cmpneq_ps(kLength, DAT_142c4a520), kLength);
        return _mm_cvtss_f32(kLength);
    }

    float w;   // 0c
};

// BSPathingSolution (named Container14249c4f0 in the shared symbol map)
class Container14249c4f0 {
public:
    ~Container14249c4f0();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long iRefCount;                    // 00
    int unk04;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned int uiNumPoints;          // a0
};

class IMovementPathDistanceInterface {
public:
    virtual ~IMovementPathDistanceInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void GetPathDistance(float& arDistance) const;   // 09
};

// Q14: the interface id has no name in the symbol map
extern char DAT_1465948e0;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* QueryInterface(const void* apID);   // 03
};

class TESObjectREFR : public TESForm {
public:
    bool GetInterior() const;
    float GetRelevantWaterHeight() const;

    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    NiPoint3 location;           // d0
    int unkDC;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct IMovementState {
    virtual ~IMovementState();
    // IMovementState::CurrentlyMoving
    bool FUN_1424cbac0() const;
};

class Actor : public TESObjectREFR, public MagicTarget, public IMovementState {
public:
    const NiPoint3& GetLocationOnActor() const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    // Actor::GetCurrentPathingSolution
    bool FUN_140dae910(BSTSmartPointer<Container14249c4f0>& arSolution) const;
};

NiPoint3A MakeRearOffsetVector(const Actor& arActor, float afDistance);

extern SettingT<INISettingCollection> bUseCompanionWarping;
extern SettingT<INISettingCollection> bUsePathDerivedCompanionWarping;
extern SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping;
extern SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping;

class CompanionWarpUtil {
public:
    bool CheckDistancesWarpRequest(const Actor& aWarpSubject, const Actor& aWarpToTarget, bool aCheckLOS);

private:
    bool ProcessWarpRequestInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, NiPoint3A& arOffset, bool abFlag);
    bool ProcessWarpRequestUsingPathInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, float afPathDistance, bool aCheckLOS);

public:
    float PathToStraightLineFailRatio;       // 00
    unsigned short FailCount;                // 04
    unsigned short FailThreshold;            // 06
    unsigned short FramesToSkip;             // 08
    unsigned short FramesToWaitAfterWarp;    // 0a
};

// src: PC_PDB_2019 0x140837680
bool CompanionWarpUtil::CheckDistancesWarpRequest(const Actor& aWarpSubject, const Actor& aWarpToTarget, bool aCheckLOS)
{
    bool bResult = false;
    if (PathToStraightLineFailRatio < FLT_MAX && bUseCompanionWarping.uValue.b) {
        NiPoint3A warpTargetPoint = aWarpToTarget.GetLocationOnActor();
        {
            float pathDistance = 0.0f;
            if (aWarpSubject.QMovementControllerNPC()) {
                IMovementPathDistanceInterface* pInterface = static_cast<IMovementPathDistanceInterface*>(
                    aWarpSubject.QMovementControllerNPC()->QueryInterface(&DAT_1465948e0));
                if (pInterface)
                    pInterface->GetPathDistance(pathDistance);
            }
            // the game keeps a by-value copy of the queried distance in its own stack slot
            const float& fPathDistance = +pathDistance;
            float fStraightDistance = (NiPoint3A(aWarpSubject.GetLocationOnActor()) - warpTargetPoint).Length();
            fStraightDistance = fStraightDistance > 10.0f ? fStraightDistance : 10.0f;
            float fRatio = 0.0f;
            if (fPathDistance > 0.0f)
                fRatio = fPathDistance / fStraightDistance;

            float fMaxDistance = fMaxPathDistanceForCompanionWarping.uValue.f;
            float fMinDistance = fMinPathDistanceForCompanionWarping.uValue.f;
            float fCriticalDistance = fCriticalPathDistanceForCompanionWarping.uValue.f;
            if (aWarpToTarget.GetInterior()) {
                fMaxDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
                fMinDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
                fCriticalDistance *= fDistanceModForInteriorCompanionWarping.uValue.f;
            }

            bool bCritical = fPathDistance > fCriticalDistance || fStraightDistance > fCriticalDistance;
            if (!(bCritical || fPathDistance > fMaxDistance || fStraightDistance > fMaxDistance
                  || (fPathDistance > fMinDistance && fRatio > PathToStraightLineFailRatio))) {
                FailCount = 0;
                FramesToSkip = FramesToWaitAfterWarp;
            } else {
                FailCount += Max<unsigned short>(1, static_cast<unsigned short>(FailThreshold * 0.4f + 0.5f));
                if (FailCount >= FailThreshold || bCritical) {
                    BSTSmartPointer<Container14249c4f0> pathingSolution;
                    aWarpSubject.FUN_140dae910(pathingSolution);
                    if (!bCritical && bUsePathDerivedCompanionWarping.uValue.b
                        && !(aWarpToTarget.GetRelevantWaterHeight() > aWarpToTarget.location.z)
                        && !aWarpToTarget.GetInterior() && pathingSolution && pathingSolution->uiNumPoints > 1
                        && aWarpSubject.FUN_1424cbac0()) {
                        bResult = ProcessWarpRequestUsingPathInternal(aWarpSubject, aWarpToTarget, fPathDistance, aCheckLOS);
                    } else {
                        NiPoint3A offsetVector = MakeRearOffsetVector(aWarpToTarget, 400.0f);
                        bResult = ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, offsetVector, true);
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140837680
