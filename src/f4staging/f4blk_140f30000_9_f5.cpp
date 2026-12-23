// src/f4staging/f4blk_140f30000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140f398f0
namespace f4m_140f398f0 {
// Starts the sprint action when the agent wants to sprint and the path ahead allows it, and stops it again when the
// actor can no longer run or the path is no longer good for sprinting.

// the engine's 16-byte aligned point, with its inline assignment and subtraction
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    float w;
};

class ActorFormPart {
public:
    virtual ~ActorFormPart();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class ActorReferencePart : public BSHandleRefObject {
public:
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
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

class ActorMovementState {
public:
    virtual ~ActorMovementState();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual bool IsSprinting() const;   // slot 31
};

class Actor : public ActorFormPart, public ActorReferencePart, public ActorMovementState {
public:
    bool CanRun() const;
    bool IsRunning() const;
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
    // the overload on a non-const handle also clears the handle when it went stale
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

struct MovementMaxSpeeds {
    MovementMaxSpeeds()
    {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                fSpeeds[i][j] = 0.0f;
    }
    float fSpeeds[7][4];
};

class IMovementControllerAgent {
public:
    virtual ~IMovementControllerAgent();
    virtual void V01(); virtual void V02();
    virtual void GetPosition(NiPoint3A& arPosition) const;                 // 0x18
    virtual void GetAngle(NiPoint3A& arAngle) const;                        // 0x20
    virtual void V05(); virtual void V06(); virtual void V07();
    virtual void GetRotationSpeed(NiPoint3& arSpeed) const;                // 0x40
    virtual void V09();
    virtual bool GetMaxSpeeds(MovementMaxSpeeds& arSpeeds) const;          // 0x50
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual float GetWidth() const;                                        // 0x88
};

class IMovementQueryActive {
public:
    virtual ~IMovementQueryActive();
    virtual void V01(); virtual void V02(); virtual void V03();
    virtual bool IsActive() const;                                         // 0x20
};

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12();
    virtual bool GetSprintSpeed(float afMaxSpeed, float afRotationSpeed, float afA, float afB, float afC, float afD,
                                float& arSpeed) const;                     // 0x68
    virtual void V14(); virtual void V15();
    virtual bool GetPointOnPath(const NiPoint3A& arLocation, float& arDistance, NiPoint3A& arPoint,
                                NiPoint3& arTangent) const;                // 0x80
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void V01(); virtual void V02();
    virtual void* QueryInterface(const void* apID);                        // 0x18
};

struct MovementHandlerUpdateDataSmallDelta {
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
    float fCurrentSpeed;                // 0x90
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    float fB0;                          // 0xb0
    uint32_t unkb4;
    uint64_t unkb8;
    uint64_t unkc0;
    uint32_t unkc8;
    float fCC;                          // 0xcc
    float fSpeedD0;                     // 0xd0
    float fSpeedD4;                     // 0xd4
    float fSpeedD8;                     // 0xd8
    float fSpeedDC;                     // 0xdc
};

struct MovementHandlerOutputDataSmallDelta;

struct MovementHandlerAgentUpdateDataSmallDelta {
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    IMovementControllerAgent* pMovementController;     // 0x10
};

class IMovementHandlerAgent {
public:
    virtual ~IMovementHandlerAgent();
    virtual void V01();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

class IMovementSetSprinting {
public:
    virtual ~IMovementSetSprinting();
};

// Returns the squared length of an aligned point, read through its address as the engine's inline member does
inline float SqrLength(const NiPoint3A& kPt)
{
    __m128 vDot = _mm_mul_ps(_mm_load_ps(&kPt.x), _mm_load_ps(&kPt.x));
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_cvtss_f32(vDot);
}

extern char DAT_1465946b8;
extern char DAT_1465948e0;
extern const float DAT_142c49dd8;   // pi
extern const float DAT_142c49ddc;   // -pi
extern const float DAT_142c54430;   // two pi
extern const float DAT_142c4b1b8;
extern SettingT<INISettingCollection> fSprintAccelerationMultSC;
extern SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC;
extern SettingT<INISettingCollection> fSprintAngleToPathThresholdSC;

class MovementHandlerAgentSprintActionTrigger : public MovementHandlerAgent, public IMovementSetSprinting {
public:
    enum SPRINT_AGENT_STATE { SPRINT_AGENT_STATE_ACTIVE = 0 };

    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

private:
    void DoSprintAction(bool abStart);

public:
    unsigned int MyID;                                                  // 0x28
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;      // 0x2c
    IMovementControllerRegisterInterface* pRegisterInterface;          // 0x30
    SPRINT_AGENT_STATE eState;                                          // 0x38
    bool bWantSprinting;                                                // 0x3c
    bool bCrippled;                                                     // 0x3d
};

// src: PC_PDB_2019 0x140f398f0
void MovementHandlerAgentSprintActionTrigger::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    if (eState == SPRINT_AGENT_STATE_ACTIVE) {
        MovementHandlerAgentSprintActionTrigger* pThis = this;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
        const bool bCanSprint = bWantSprinting && !bCrippled;
        const bool bSprinting = spactor && spactor->IsSprinting();
        if (spactor && (bSprinting || bWantSprinting)) {
            const bool bCanRun = bCanSprint && spactor->CanRun();
            if (bSprinting && !bCanRun) {
                pThis->DoSprintAction(false);
            } else {
                bool bStart = false;
                MovementMaxSpeeds maxSpeeds;
                if (pMovementController->GetMaxSpeeds(maxSpeeds) && pThis->pRegisterInterface) {
                    IMovementQueryActive* pActive =
                        static_cast<IMovementQueryActive*>(pThis->pRegisterInterface->QueryInterface(&DAT_1465946b8));
                    if (pActive && pActive->IsActive()) {
                        IMovementQueryPathFollowing* pQuery =
                            static_cast<IMovementQueryPathFollowing*>(pThis->pRegisterInterface->QueryInterface(&DAT_1465948e0));
                        if (pQuery) {
                            if (!bSprinting) {
                                NiPoint3 currentRotationSpeed;
                                float fsprintSpeed = 0.0f;
                                pMovementController->GetRotationSpeed(currentRotationSpeed);
                                if (pQuery->GetSprintSpeed(maxSpeeds.fSpeeds[2][3], currentRotationSpeed.z,
                                                           arUpdateData.rUpdateData.fSpeedDC, arUpdateData.rUpdateData.fCC,
                                                           maxSpeeds.fSpeeds[6][3], arUpdateData.rUpdateData.fB0, fsprintSpeed) &&
                                    fsprintSpeed >= maxSpeeds.fSpeeds[2][3]) {
                                    NiPoint3A pointOnPath;
                                    NiPoint3A location;
                                    NiPoint3 tangentOnPath;
                                    NiPoint3A euler;
                                    pMovementController->GetPosition(location);
                                    pMovementController->GetAngle(euler);
                                    pointOnPath = location;
                                    tangentOnPath = NiPoint3::ZERO;
                                    float fDistance = 0.0f;
                                    if (pQuery->GetPointOnPath(location, fDistance, pointOnPath, tangentOnPath)) {
                                        const float fDistSq = SqrLength(pointOnPath - location);
                                        float fMaxDist = pMovementController->GetWidth() * fSprintDistToPathThresholdRadiusMultSC.uValue.f;
                                        fMaxDist *= fMaxDist;
                                        if (tangentOnPath.x == 0.0f && tangentOnPath.y == 0.0f) {
                                            bStart = true;
                                        } else {
                                            float fAngle = tangentOnPath.GetZAngleFromVector() - euler.z;
                                            if (fAngle > DAT_142c49dd8)
                                                fAngle = fmodf(fAngle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
                                            else if (fAngle < DAT_142c49ddc)
                                                fAngle = fmodf(fAngle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
                                            if (spactor->IsRunning() && fDistSq < fMaxDist &&
                                                fabsf(fAngle) < fSprintAngleToPathThresholdSC.uValue.f * 0.017453292f)
                                                bStart = true;
                                        }
                                    } else {
                                        bStart = true;
                                    }
                                }
                            } else {
                                bStart = arUpdateData.rUpdateData.fCurrentSpeed + 5.0f >= maxSpeeds.fSpeeds[2][3];
                            }
                        }
                    }
                }

                if (bSprinting) {
                    if (!bStart)
                        pThis->DoSprintAction(false);
                    const float fSprint = maxSpeeds.fSpeeds[6][3];
                    const float fRun = maxSpeeds.fSpeeds[4][3];
                    MovementHandlerUpdateDataSmallDelta& rData = arUpdateData.rUpdateData;
                    rData.fSpeedD0 = fRun;
                    rData.fSpeedD8 = fSprint;
                    rData.fSpeedD4 = 0.0f;
                    rData.fSpeedDC = fSprintAccelerationMultSC.uValue.f * fSprint;
                } else if (bStart) {
                    pThis->DoSprintAction(true);
                }
            }
        }
    }
}
}   // namespace f4m_140f398f0
