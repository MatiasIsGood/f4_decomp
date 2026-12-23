// src/f4staging/f4blk_140ec0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <math.h>
#include "Setting.h"
#include <float.h>

// @f4 0x140ec1700
namespace f4m_140ec1700 {
struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// The known fields of the camera, controls and world. No complete shared layouts yet.
class TESCameraState
{
public:
    virtual ~TESCameraState();
    long* RefCount() { return reinterpret_cast<long*>(reinterpret_cast<char*>(this) + 0x10); }
    unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20); }
    float AngleZ() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xF4); }
};

class PlayerCamera
{
public:
    bool AllowCharacterRotation() const;
    bool IsCameraDrivingLooking() const;
    TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
private:
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
};

class PlayerControls
{
public:
    bool IsTogglingPOV() const { return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x8A); }
};

class TESWorldRoot
{
public:
    float CurrentFOV() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x15C); }
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }

class IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const = 0;
};

class PlayerCharacter : public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
public:
    virtual void FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const;
private:
    bool ShouldPivotToFaceCamera() const
    {
        typedef bool (*PivotTest)(const Actor*);
        const Actor* actor = this;
        PivotTest const* methods = *reinterpret_cast<PivotTest const* const*>(actor);
        return methods[277](actor);
    }
};

extern const float DAT_142c49dd8;
extern float DAT_143795a0c;
extern float DAT_143795fe0;
extern float DAT_143795ff8;
extern float DAT_143796010;
extern float DAT_143796028;
extern float DAT_1438c7bd8;

extern PlayerCamera *DAT_1458ceb28;
extern PlayerControls *DAT_1459da218;
extern TESWorldRoot *DAT_145aa4358;

void BSWrap(float& arValue, float afMin, float afMax);
extern "C" {
bool FUN_140024370(const Actor *apActor);

}

// src: PC_PDB_2019 0x140ec1700
void PlayerCharacter::FilterControllerOutput(const MovementData &arPreviousFrameData, MovementData &arInOutData, float afTimeDelta) const
{
    if (!DAT_1458ceb28->AllowCharacterRotation())
        arInOutData.RotationSpeed.z = 0.0f;
    if (DAT_1458ceb28->IsCameraDrivingLooking())
        arInOutData.RotationSpeed.x = 0.0f;

    float fTimeScale = 1.0f;

    unsigned int uiGunState = nGunState;

    if (!((uiGunState - 6) & 0xFFFFFFFD))
    {
        float fFOVScale;
        if (DAT_1438c7bd8 > 0.0f)
            fFOVScale = DAT_143796010 * DAT_145aa4358->CurrentFOV() / DAT_1438c7bd8;
        else
            fFOVScale = 1.0f;

        float fPitchRatio = DAT_143795ff8 * fFOVScale;
        arInOutData.RotationSpeed.z = fFOVScale * arInOutData.RotationSpeed.z;
        arInOutData.RotationSpeed.x = fPitchRatio * arInOutData.RotationSpeed.x;
    }
    else
    {
        arInOutData.RotationSpeed.x = DAT_143795fe0 * arInOutData.RotationSpeed.x;
    }

    if (DAT_1459da218->IsTogglingPOV() || DAT_1458ceb28->QCameraEquals(3))
    {
        _mm_store_ps(&arInOutData.MovementRotation.x, _mm_load_ps(&arPreviousFrameData.MovementRotation.x));
        arInOutData.fMovementSpeed = 0.0f;
    }
    else if (FUN_140024370(this))
    {

        bool bTurning = arPreviousFrameData.fMovementSpeed >= 5.0f
            && DAT_142c49dd8 - fabsf(arPreviousFrameData.MovementRotation.z) < DAT_143795a0c * DAT_143796028;

        BSWrap(arInOutData.MovementRotation.z, -3.1415927f, DAT_142c49dd8);
        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f)
            arInOutData.MovementRotation.z = 3.1415927f;

        if (fabsf(arInOutData.MovementRotation.z) > 1.5707964f
            && arPreviousFrameData.fMovementSpeed >= 5.0f
            && !bTurning)
        {
            if (arInOutData.MovementRotation.z > 1.5707964f)
                arInOutData.MovementRotation.z = 1.5707964f;
            else if (arInOutData.MovementRotation.z < -1.5707964f)
                arInOutData.MovementRotation.z = -1.5707964f;
        }
    }

    if (DAT_1458ceb28->IsFreeRotation()
        && ShouldPivotToFaceCamera())
    {
        float fObjectAngleZ = data.Angle.z;

        TESCameraState *pState = DAT_1458ceb28->CurrentState();
        if (pState != nullptr)
            _InterlockedIncrement(pState->RefCount());
        float fCameraAngleZ = pState->AngleZ();
        if (_InterlockedDecrement(pState->RefCount()) == 0)
            delete pState;

        float fAngleZ = fCameraAngleZ - fObjectAngleZ;
        if (fAngleZ > 3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) - 3.1415927f;
        else if (fAngleZ < -3.1415927f)
            fAngleZ = fmodf(fAngleZ - -3.1415927f, 6.2831855f) + 3.1415927f;

        if (afTimeDelta > 0.0f)
            fTimeScale = afTimeDelta;

        float fAngleSpeed = fAngleZ / fTimeScale;
        if (fAngleSpeed > 12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z + 12.566371f;
        else if (fAngleSpeed < -12.566371f)
            arInOutData.RotationSpeed.z = arInOutData.RotationSpeed.z - 12.566371f;
        else
            arInOutData.RotationSpeed.z = fAngleSpeed + arInOutData.RotationSpeed.z;

        arInOutData.MovementRotation.z = arInOutData.MovementRotation.z
            - afTimeDelta * arInOutData.RotationSpeed.z * 3.0f;
    }
}
}   // namespace f4m_140ec1700

// @f4 0x140ec1b40
namespace f4m_140ec1b40 {
class TESRace;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
struct MovementData;

// Player movement dampening settings (names from their atexit destroy functions).
extern SettingT<INISettingCollection> bDampenThirdPlayerControlsSC;
extern SettingT<INISettingCollection> bDampenFirstPlayerControlsSC;
extern SettingT<INISettingCollection> DAT_143795e40;   // fPlayerThirdAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e58;   // fPlayerThirdDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e70;   // fPlayerThirdPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795e88;   // fPlayerThirdPowerArmorDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ea0;   // fPlayerFirstAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795eb8;   // fPlayerFirstDecelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ed0;   // fPlayerFirstPowerArmorAccelerationDampenTime_Controls
extern SettingT<INISettingCollection> DAT_143795ee8;   // fPlayerFirstPowerArmorDecelerationDampenTime_Controls

namespace Movement
{
    // 0x70 bytes, zeroed by its constructor. Rows 0-3 are translation speeds, rows 4-6 rotation speeds
    // (from MaxSpeeds::ModifyTranslationSpeeds / ModifyRotationSpeeds).
    struct MaxSpeeds
    {
        enum { DIRECTION_FORWARD = 2 };   // name is a guess
        enum { SPEED_RUN = 2 };           // name is a guess (ModifyRunTranslationSpeeds scales column 2)

        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }

        float fSpeeds[7][4];   // name is a guess
    };
}

class BGSMovementType
{
public:
    enum BaseMoveType { BASE_MOVE_DEFAULT = 0 };   // name is a guess

    // The TESForm part and the name come first: meaning unknown here.
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20;
    Movement::MaxSpeeds kMaxSpeeds;   // +28 (name is a guess; zeroed by the constructor)
};

class TESRace
{
public:
    BGSMovementType* GetBaseMovementType(BGSMovementType::BaseMoveType aeType) const;
};

class TESObjectREFR
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual ~TESObjectREFR();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual bool IsInThirdPerson() const;     // name is a guess: picks the third person settings
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual TESRace* GetVisualRace() const;   // name is a guess: power armor race, else the base race

    // meaning unknown
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown8, uiUnknown10;   // meaning unknown
};

struct IMovementState
{
public:
    virtual ~IMovementState();

protected:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8() const = 0;
    virtual void UnknownVirtual10() const = 0;
    virtual void UnknownVirtual18() const = 0;
    virtual void UnknownVirtual20() const = 0;
    virtual float DoGetMovementSpeed() const = 0;   // name is a guess (Do* like DoGetCurrentMaxSpeeds)
    virtual void UnknownVirtual30() const = 0;
    virtual void UnknownVirtual38() const = 0;
    virtual void UnknownVirtual40() const = 0;
    virtual void UnknownVirtual48() const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const = 0;
};

class ActorState : public IMovementState
{
public:
    uint64_t uiUnknown8;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // meaning unknown (event sinks, event sources and Actor members up to 0x490)
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310;
    uint64_t uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370;
    uint64_t uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0;
    uint64_t uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430;
    uint64_t uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460;
    uint64_t uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480, uiUnknown488;
};

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();

protected:
    virtual void FilterControllerOutput(const MovementData& arInput, MovementData& arOutput, float afDelta) const = 0;
    virtual bool ShouldPlayLargeDeltas() const = 0;
    virtual void UnknownVirtual18() const = 0;   // placeholder, unused here
    virtual bool DampenRotationInput() const = 0;
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const = 0;
};

class PlayerCharacter :
    public Actor,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public IMovementPlayerControlsFilter
{
protected:
    virtual bool DampenInput(float& arAcceleration, float& arDeceleration) const;
};

// src: PC_PDB_2019 0x140ec1b40
bool PlayerCharacter::DampenInput(float& arAcceleration, float& arDeceleration) const
{
    bool bThirdPerson = IsInThirdPerson();
    if (!((bThirdPerson && bDampenThirdPlayerControlsSC.uValue.b) || (!bThirdPerson && bDampenFirstPlayerControlsSC.uValue.b)))
        return false;

    bool bPowerArmor = PowerArmor::QActorInPowerArmor(*this);
    float fAccelerationTime;
    float fDecelerationTime;
    if (bThirdPerson)
    {
        if (bPowerArmor)
        {
            fAccelerationTime = DAT_143795e70.uValue.f;
            fDecelerationTime = DAT_143795e88.uValue.f;
        }
        else
        {
            fAccelerationTime = DAT_143795e40.uValue.f;
            fDecelerationTime = DAT_143795e58.uValue.f;
        }
    }
    else if (bPowerArmor)
    {
        fAccelerationTime = DAT_143795ed0.uValue.f;
        fDecelerationTime = DAT_143795ee8.uValue.f;
    }
    else
    {
        fAccelerationTime = DAT_143795ea0.uValue.f;
        fDecelerationTime = DAT_143795eb8.uValue.f;
    }

    if (fAccelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;
    if (fDecelerationTime < FLT_EPSILON)
        fAccelerationTime = 0.1f;   // the game resets the acceleration time here as well

    float fSpeed = DoGetMovementSpeed();
    TESRace* pRace = GetVisualRace();
    BGSMovementType* pMovementType = pRace ? pRace->GetBaseMovementType(BGSMovementType::BASE_MOVE_DEFAULT) : 0;
    if (pMovementType)
    {
        arAcceleration = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN] / fAccelerationTime;
        float fMaxSpeed = pMovementType->kMaxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
        arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
    }
    else
    {
        Movement::MaxSpeeds maxSpeeds;
        if (DoGetCurrentMaxSpeeds(maxSpeeds))
        {
            float fMaxSpeed = maxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
            arAcceleration = fMaxSpeed / fAccelerationTime;
            arDeceleration = (fMaxSpeed > fSpeed ? fMaxSpeed : fSpeed) / fDecelerationTime;
        }
        else
        {
            arAcceleration = fSpeed * 10.0f;
            arDeceleration = fSpeed * 10.0f;
            return true;
        }
    }
    return true;
}
}   // namespace f4m_140ec1b40
