// src/f4staging/f4blk_140840000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "MagicTarget.h"

// @f4 0x1408422f0
namespace f4m_1408422f0 {
// src: PC_PDB_2019 (NiPoint2: class, two floats)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: reasoned name (the zero point the recoil diminish spring pulls toward)
extern const NiPoint2 DAT_145c08fd8;

namespace BSSpring
{
    // src: PC_PDB_2019 BSSpring::SpringState<NiPoint2> (size 0x14)
    template <class T>
    struct SpringState
    {
        T Position;              // 0x00
        T Velocity;              // 0x08
        float fSpringConstant;   // 0x10

        void Simulate(float afDeltaTime, const T& aTarget);
    };
}

// src: PC_PDB_2019 BGSAimModel::Data (size 0x40); field names: reasoned names (offsets from the reads below)
class BGSAimModel
{
public:
    struct Data
    {
        float fAimModelMinConeDegrees;              // 0x00
        float fAimModelMaxConeDegrees;              // 0x04
        float fAimModelConeIncreasePerShot;         // 0x08
        float fAimModelConeDecreasePerSec;          // 0x0c
        uint32_t uiAimModelConeDecreaseDelayMs;     // 0x10
        float fAimModelConeSneakMultiplier;         // 0x14
        float fAimModelRecoilDiminishSpringForce;   // 0x18
        float fAimModelRecoilDiminishSightsMult;    // 0x1c
        float fAimModelRecoilMaxDegPerShot;         // 0x20
        float fAimModelRecoilMinDegPerShot;         // 0x24
        float fAimModelRecoilHipMult;               // 0x28
        uint32_t uiAimModelRecoilShotsForRunaway;   // 0x2c
        float fAimModelRecoilArcDeg;                // 0x30
        float fAimModelRecoilArcRotateDeg;          // 0x34
        float fAimModelConeIronSightsMultiplier;    // 0x38
        float fAimModelBaseStability;               // 0x3c
    };
};

// src: reasoned names (the two sighted gun states)
enum GUN_STATE
{
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRE_SIGHTED = 8
};

// src: PC_PDB_2019 IMovementState (bspathfinding/imovementstate.h, size 0x8); DoGetSprinting is slot 31 and the
// movement speed getter slot 5, as the calls below read them

struct IMovementInterface
{
    virtual ~IMovementInterface();
};

struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
protected:
    virtual float DoGetMovementSpeed() const = 0;   // slot 5 (+0x28)
public:
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
protected:
    virtual bool DoGetSprinting() const = 0;   // slot 31 (+0xf8)
public:
    virtual void unresolved_vfunc_32();

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool GetSprinting() const { return DoGetSprinting(); }
    float NormalizeSpeed(float afSpeed) const;
};

// src: PC_PDB_2019 ActorState (game/ai/actorstate.h, size 0x10)
class ActorState : public IMovementState
{
public:
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>(nGunState); }

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;   // 0xc
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: reasoned name (the player character)
extern Actor* DAT_1459d6fd0;

extern SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult;
extern SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs;
extern SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs;
extern SettingT<GameSettingCollection> fAimModelRecoilSpringForce;

// src: PC_PDB_2019 AimModel (size 0xa0)
class AimModel
{
public:
    void Update(float afDeltaSec);

    BGSAimModel::Data AimModelData;                          // 0x00
    BSSpring::SpringState<NiPoint2> RecoilSpring;            // 0x40
    BSSpring::SpringState<NiPoint2> RecoilDiminishSpring;    // 0x54
    NiPoint2 TargetRecoilRad;                                // 0x68
    NiPoint2 CurrentRecoilRad;                               // 0x70
    NiPoint2 PrevRecoilRad;                                  // 0x78
    NiPoint2 PreShotAimRad;                                  // 0x80
    Actor& rActor;                                           // 0x88
    float fFireConeSize;                                     // 0x90
    float fLastShotDeltaMs;                                  // 0x94
    unsigned int uiContinuousShots;                          // 0x98
};

// src: PC_PDB_2019 0x1408422f0
void AimModel::Update(float afDeltaSec)
{
    fLastShotDeltaMs += afDeltaSec * 1000.0f;
    if (fLastShotDeltaMs > static_cast<float>(AimModelData.uiAimModelConeDecreaseDelayMs))
    {
        float fNewCone = fFireConeSize - afDeltaSec * AimModelData.fAimModelConeDecreasePerSec;
        if (fNewCone < 0.0f)
            fNewCone = 0.0f;
        fFireConeSize = fNewCone;
    }

    float fMovementCone;
    if (rActor.GetSprinting())
    {
        fMovementCone = 1.0f;
    }
    else
    {
        fMovementCone = rActor.NormalizeSpeed(rActor.GetMovementSpeed()) * 0.5f;
        if (fMovementCone > 1.0f)
            fMovementCone = 1.0f;
        else if (fMovementCone < 0.0f)
            fMovementCone = 0.0f;
    }

    if (&rActor == DAT_1459d6fd0)
    {
        if (rActor.GetGunState() == GUN_STATE_SIGHTED || rActor.GetGunState() == GUN_STATE_FIRE_SIGHTED)
            fMovementCone *= fAimModelPlayerMovementIronSightsConeMult.uValue.f;
    }

    fFireConeSize = fMovementCone > fFireConeSize ? fMovementCone : fFireConeSize;

    if (fLastShotDeltaMs > static_cast<float>(uAimModelContinuousShotBreakMs.uValue.u))
        uiContinuousShots = 0;

    if (fLastShotDeltaMs > static_cast<float>(uAimModelRecoilDecreaseDelayMs.uValue.u))
    {
        float fSightsMult = 1.0f;
        if (rActor.GetGunState() == GUN_STATE_SIGHTED || rActor.GetGunState() == GUN_STATE_FIRE_SIGHTED)
            fSightsMult = AimModelData.fAimModelRecoilDiminishSightsMult;
        RecoilDiminishSpring.fSpringConstant = AimModelData.fAimModelRecoilDiminishSpringForce * fSightsMult;
        RecoilDiminishSpring.Position = TargetRecoilRad;
        RecoilDiminishSpring.Simulate(afDeltaSec, DAT_145c08fd8);
        TargetRecoilRad = RecoilDiminishSpring.Position;
    }

    // Q14: the spring constant is set before the position (statement order; the game loads the setting first)
    RecoilSpring.fSpringConstant = fAimModelRecoilSpringForce.uValue.f;
    RecoilSpring.Position = CurrentRecoilRad;
    RecoilSpring.Simulate(afDeltaSec, TargetRecoilRad);
    CurrentRecoilRad = RecoilSpring.Position;
}
}   // namespace f4m_1408422f0

// @f4 0x140842f90
namespace f4m_140842f90 {
class NiPoint2 {
public:
  float x, y;
  float SqrLength() const { return x * x + y * y; }
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
};


class Actor {
public:
  float GetLooking() const;
  virtual void V000();
  virtual void V001();
  virtual void V002();
  virtual void V003();
  virtual void V004();
  virtual void V005();
  virtual void V006();
  virtual void V007();
  virtual void V008();
  virtual void V009();
  virtual void V010();
  virtual void V011();
  virtual void V012();
  virtual void V013();
  virtual void V014();
  virtual void V015();
  virtual void V016();
  virtual void V017();
  virtual void V018();
  virtual void V019();
  virtual void V020();
  virtual void V021();
  virtual void V022();
  virtual void V023();
  virtual void V024();
  virtual void V025();
  virtual void V026();
  virtual void V027();
  virtual void V028();
  virtual void V029();
  virtual void V030();
  virtual void V031();
  virtual void V032();
  virtual void V033();
  virtual void V034();
  virtual void V035();
  virtual void V036();
  virtual void V037();
  virtual void V038();
  virtual void V039();
  virtual void V040();
  virtual void V041();
  virtual void V042();
  virtual void V043();
  virtual void V044();
  virtual void V045();
  virtual void V046();
  virtual void V047();
  virtual void V048();
  virtual void V049();
  virtual void V050();
  virtual void V051();
  virtual void V052();
  virtual void V053();
  virtual void V054();
  virtual void V055();
  virtual void V056();
  virtual void V057();
  virtual void V058();
  virtual void V059();
  virtual void V060();
  virtual void V061();
  virtual void V062();
  virtual void V063();
  virtual void V064();
  virtual void V065();
  virtual void V066();
  virtual void V067();
  virtual void V068();
  virtual void V069();
  virtual void V070();
  virtual void V071();
  virtual void V072();
  virtual void V073();
  virtual void V074();
  virtual void V075();
  virtual void V076();
  virtual void V077();
  virtual void V078();
  virtual void V079();
  virtual void V080();
  virtual void V081();
  virtual void V082();
  virtual void V083();
  virtual void V084();
  virtual void V085();
  virtual void V086();
  virtual void V087();
  virtual void V088();
  virtual void V089();
  virtual void V090();
  virtual void V091();
  virtual void V092();
  virtual void V093();
  virtual void V094();
  virtual void V095();
  virtual void V096();
  virtual void V097();
  virtual void V098();
  virtual void V099();
  virtual void V100();
  virtual void V101();
  virtual void V102();
  virtual void V103();
  virtual void V104();
  virtual void V105();
  virtual void V106();
  virtual void V107();
  virtual void V108();
  virtual void V109();
  virtual void V110();
  virtual void V111();
  virtual void V112();
  virtual void V113();
  virtual void V114();
  virtual void V115();
  virtual void V116();
  virtual void V117();
  virtual void V118();
  virtual void V119();
  virtual void V120();
  virtual void V121();
  virtual void V122();
  virtual void V123();
  virtual void V124();
  virtual void V125();
  virtual void V126();
  virtual void V127();
  virtual void V128();
  virtual void V129();
  virtual void V130();
  virtual void V131();
  virtual void V132();
  virtual void V133();
  virtual void V134();
  virtual void V135();
  virtual void V136();
  virtual void V137();
  virtual void V138();
  virtual void V139();
  virtual void V140();
  virtual void V141();
  virtual void V142();
  virtual void V143();
  virtual void V144();
  virtual void V145();
  virtual void V146();
  virtual void V147();
  virtual void V148();
  virtual void V149();
  virtual void V150();
  virtual void V151();
  virtual void V152();
  virtual void V153();
  virtual void V154();
  virtual void V155();
  virtual void V156();
  virtual void V157();
  virtual void V158();
  virtual void V159();
  virtual void V160();
  virtual void V161();
  virtual void V162();
  virtual void V163();
  virtual void V164();
  virtual void V165();
  virtual void V166();
  virtual void V167();
  virtual void V168();
  virtual void V169();
  virtual void V170();
  virtual void V171();
  virtual void V172();
  virtual void V173();
  virtual void V174();
  virtual void V175();
  virtual void V176();
  virtual void V177();
  virtual void V178();
  virtual void V179();
  virtual void V180();
  virtual void V181();
  virtual void V182();
  virtual void V183();
  virtual void V184();
  virtual void V185();
  virtual void V186();
  virtual void V187();
  virtual void V188();
  virtual void V189();
  virtual void V190();
  virtual void V191();
  virtual void V192();
  virtual void V193();
  virtual void V194();
  virtual void V195();
  virtual void V196();
  virtual void V197();
  virtual void V198();
  virtual float GetAimHeading() const;
};
class PlayerCharacter : public Actor {};

extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;

template <class T> inline T Clamp(T v, T lo, T hi) { return v > hi ? hi : (v < lo ? lo : v); }

class AimModel {
public:
  char AimModelData[0x40];
  char RecoilSpring[0x14];
  char RecoilDiminishSpring[0x14];
  NiPoint2 TargetRecoilRad;
  NiPoint2 CurrentRecoilRad;
  NiPoint2 PrevRecoilRad;
  NiPoint2 PreShotAimRad;
  Actor &rActor;
  float fFireConeSize;
  float fLastShotDeltaMs;
  unsigned int uiContinuousShots;

  void ApplyAimAdjust(NiPoint2 &arRecoilEulerRad);
};

// src: PC_PDB_2019 0x140842f90
void AimModel::ApplyAimAdjust(NiPoint2 &arRecoilEulerRad) {
  arRecoilEulerRad = CurrentRecoilRad - PrevRecoilRad;
  if (&rActor == DAT_1459d6fd0) {
    float pitch = -DAT_145aa4388->GetLooking();
    float heading = DAT_145aa4388->GetAimHeading();
    float currentSq = CurrentRecoilRad.SqrLength();
    float targetSq = TargetRecoilRad.SqrLength();
    if (currentSq < 0.0001f && targetSq < 0.0001f) {
      PreShotAimRad.x = heading;
      PreShotAimRad.y = pitch;
    } else if (targetSq < currentSq) {
      NiPoint2 delta;
      delta.x = heading - PreShotAimRad.x;
      delta.y = pitch - PreShotAimRad.y;
      float rx = TargetRecoilRad.x > 0.0f ? Clamp(delta.x / TargetRecoilRad.x, 0.0f, 1.0f) : 0.0f;
      float ry = TargetRecoilRad.y > 0.0f ? Clamp(delta.y / TargetRecoilRad.y, 0.0f, 1.0f) : 0.0f;
      TargetRecoilRad.x *= rx;
      TargetRecoilRad.y *= ry;
      CurrentRecoilRad.x *= rx;
      CurrentRecoilRad.y *= ry;
    }
  }
  PrevRecoilRad = CurrentRecoilRad;
}
}   // namespace f4m_140842f90
