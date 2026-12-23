// src/f4staging/f4blk_140ea0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x140ea38b0
namespace f4m_140ea38b0 {
struct GameSettings;
extern GameSettings* DAT_1458ceb28;
extern float DAT_143795f80;
struct PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;

bool FUN_14124e7f0(GameSettings* settings, uint32_t id);
void FUN_14124ad90(GameSettings* settings, bool value);

struct ActorProcess;
void FUN_140e455d0(ActorProcess* process, PlayerCharacter* player, uint32_t flags);

struct Hud;
Hud* FUN_140ec3500();
void FUN_140eea0f0(Hud* hud, bool* flag);

struct PlayerControls {
    void FUN_140ea38b0(bool enable, bool silent);
    void FUN_140daeec0();

    uint8_t unk000[0x2d0];
    uint32_t flags;
    uint8_t unk2d4[0x2c];
    ActorProcess* process;
    uint8_t unk308[0xa84];
    float timer;
    uint8_t unkd90[0x64];
    uint8_t mode;
    uint8_t unkdf5[0xc];
    uint8_t unke01Low : 6;
    uint8_t enabled : 1;
    uint8_t unke01High : 1;
};

// Switches the control mode on or off.
void PlayerControls::FUN_140ea38b0(bool enable, bool silent) {
    if (!FUN_14124e7f0(DAT_1458ceb28, 0xc)) {
        return;
    }
    if (process) {
        FUN_140e455d0(process, DAT_145aa4388, 0);
    }
    if (enable && !silent) {
        timer = DAT_143795f80;
    }
    this->enabled = enable;
    FUN_14124ad90(DAT_1458ceb28, silent);
    FUN_140daeec0();
    flags &= ~0x400000u;
    mode = 2;
    bool refresh = false;
    FUN_140eea0f0(FUN_140ec3500(), &refresh);
}
}   // namespace f4m_140ea38b0

// @f4 0x140ea3990
namespace f4m_140ea3990 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class HandleManager;
template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    const uint32_t& GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* object;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);

static void ResolveDialogueTarget(const uint32_t& handle, SmartPtr_14000ac90& result)
{
    result.object = nullptr;
    ResolveHandle_14000ac90(&handle, result);
}

class MenuTopicManager {
public:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeDialogueRotation[0x56 - 0x18];
    bool bCenterOnDialogueTarget;
};

class PlayerCharacter {
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target);
    void StartDialogueRotation(TESObjectREFR* target, bool force);
};

extern "C" MenuTopicManager* DAT_1458ceb30;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" TESObjectREFR* DAT_145ac7ba0;

// src: PC_PDB_2019 0x140ea3990
void PlayerCharacter::StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target)
{
    const uint32_t dialogueHandle = DAT_1458ceb30->dialogueActorHandle.GetNativeHandle();
    SmartPtr_14000ac90 dialogueTarget;
    ResolveDialogueTarget(dialogueHandle, dialogueTarget);
    if (target) {
        SmartPtr_14000ac90 explicitTarget;
        ResolveDialogueTarget(target->GetHandle().GetNativeHandle(), explicitTarget);
        if (dialogueTarget.object != explicitTarget.object) {
            TESObjectREFR* oldTarget = dialogueTarget.object;
            if (explicitTarget.object)
                explicitTarget.object->IncRefCount();
            dialogueTarget.object = explicitTarget.object;
            if (oldTarget)
                oldTarget->DecRefCount();
        }
        if (explicitTarget.object)
            explicitTarget.object->DecRefCount();
    }
    if (TESObjectREFR* reference = dialogueTarget.object) {
        DAT_145ac7ba0 = reference;
        DAT_1458ceb30->bCenterOnDialogueTarget = true;
        DAT_145aa4388->StartDialogueRotation(reference, true);
        reference->DecRefCount();
    }
}
}   // namespace f4m_140ea3990

// @f4 0x140ea3ac0
namespace f4m_140ea3ac0 {
extern uint8_t DAT_1437960cc;

bool FUN_140ea3ac0()
{
    return DAT_1437960cc == 0;
}
}   // namespace f4m_140ea3ac0

// @f4 0x140ea3ae0
namespace f4m_140ea3ae0 {
struct NiPoint2
{
    float x, y;
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
};

struct PlayerCamera
{
    char pad00[0x194];
    float fRotation;    // 0x194
};

class MenuTopicManager
{
public:
    void ResetInputLayer();
};

extern PlayerCamera* DAT_1458ceb28;
extern MenuTopicManager* DAT_1458ceb30;
extern uint64_t DAT_145b5b6d8;
extern NiPoint2 DAT_1437960b4;
extern NiPoint2 DAT_1437960bc;
extern float DAT_1437960c8;
extern bool DAT_1437960cc;
extern float DAT_1437960c4;

class Actor
{
public:
    float GetLooking() const;
};

class PlayerCharacter : public Actor
{
public:
    void StopRotation();
};

// src: PC_PDB_2019 0x140ea3ae0
void PlayerCharacter::StopRotation()
{
    float yaw = DAT_1458ceb28->fRotation;
    NiPoint2 currRotation(yaw, GetLooking());
    DAT_1437960b4 = currRotation;
    DAT_1437960bc = currRotation;
    DAT_1437960c8 = (float)DAT_145b5b6d8;
    DAT_1437960cc = false;
    DAT_1437960c4 = 0.0f;
    DAT_1458ceb30->ResetInputLayer();
}
}   // namespace f4m_140ea3ae0

// @f4 0x140ea3b90
namespace f4m_140ea3b90 {
// mov byte ptr [rip -> DAT_145ac7bb4], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145ac7bb4; }

void FUN_140ea3b90(char v)
{
    DAT_145ac7bb4 = v;
}
}   // namespace f4m_140ea3b90

// @f4 0x140ea3ba0
namespace f4m_140ea3ba0 {
struct DifficultyContext;

extern bool DAT_145ac7bb4;
extern DifficultyContext* DAT_145aa4388;
extern int32_t DAT_143795c60;
extern bool DAT_143795de0;

enum Difficulty
{
    VeryEasy = 0,
    DefaultSurvivalTier = 5,
    Survival = 6
};

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!DAT_145aa4388)
    {
        return VeryEasy;
    }
    int32_t result = VeryEasy;
    if (difficulty > Survival)
    {
        result = Survival;
    }
    else if (difficulty >= VeryEasy)
    {
        result = difficulty;
    }
    if (result >= DefaultSurvivalTier)
    {
        result = DefaultSurvivalTier + (DAT_143795de0 != false);
    }
    return result;
}

bool FUN_140ea3ba0()
{
    if (DAT_145ac7bb4 && EffectiveDifficulty(DAT_143795c60) != Survival)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140ea3ba0

// @f4 0x140ea3bf0
namespace f4m_140ea3bf0 {
// mov byte ptr [rip -> DAT_145ac7bb5], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145ac7bb5; }

void FUN_140ea3bf0(char v)
{
    DAT_145ac7bb5 = v;
}
}   // namespace f4m_140ea3bf0

// @f4 0x140ea3c00
namespace f4m_140ea3c00 {
extern bool DAT_145ac7bb5;
extern void* DAT_145aa4388;
extern int DAT_143795c60;
extern bool DAT_143795de0;
bool FUN_140ea3c00()
{
    if (!DAT_145ac7bb5) goto ret_false;
    if (!DAT_145aa4388) goto ret_true;
    int v = DAT_143795c60;
    int r = v;
    if (v > 6) goto compute_d;
    if (v < 0) goto ret_true;
    if (v < 5) goto compare_r;
compute_d:
    r = 5 + (DAT_143795de0 != 0);
compare_r:
    if (r == 6) goto ret_false;
ret_true:
    return true;
ret_false:
    return false;
}
}   // namespace f4m_140ea3c00

// @f4 0x140ea3c50
namespace f4m_140ea3c50 {
extern bool DAT_145ac7bb4; // God mode.
extern int DAT_143795c60; // Configured difficulty.
extern bool DAT_143795de0; // Survival difficulty enabled.
extern float DAT_145ac7a08; // Current AI time.

class MagicTarget
{
public:
    virtual bool IsInvulnerable() const;

private:
    char magicTargetData[0x18 - 8];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool GetGhost() const;

private:
    char remainingActorData[0x490 - 0x128];
};

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;

class PlayerCharacter : public Actor
{
public:
    bool IsInvulnerable() const override;

private:
    static bool IsGodMode()
    {
        if (DAT_145ac7bb4) {
            if (!DAT_145aa4388)
                return true;
            int difficulty = DAT_143795c60;
            if (difficulty <= 6) {
                if (difficulty < 0)
                    return true;
                if (difficulty >= 5)
                    difficulty = 5 + static_cast<int>(DAT_143795de0 != false);
            } else {
                difficulty = 5 + static_cast<int>(DAT_143795de0 != false);
            }
            if (difficulty != 6)
                return true;
        }
        return false;
    }

    char beforeInvulnerabilityEnd[0xa1c - 0x490];
    float invulnerabilityEndTime;
};

// src: PC_PDB_2019 0x140ea3c50
bool PlayerCharacter::IsInvulnerable() const
{
    return IsGodMode() || GetGhost() || invulnerabilityEndTime - DAT_145ac7a08 > 0.0f;
}
}   // namespace f4m_140ea3c50

// @f4 0x140ea3cd0
namespace f4m_140ea3cd0 {
// src: RTTI
struct Actor;

class Base_140ea3cd0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual bool unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual void unk600();
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
};

void FUN_140d89730(Base_140ea3cd0* actor);

void FUN_140ea3cd0(Base_140ea3cd0* actor)
{
    if (actor->unk470())
    {
        FUN_140d89730(actor);
        return;
    }
    actor->unk638();
}
}   // namespace f4m_140ea3cd0

// @f4 0x140ea3d10
namespace f4m_140ea3d10 {
class PlayerCharacter230View;
void FUN_140d898a0(PlayerCharacter230View* actor, float* first, float* second);  // the other way of getting both values
float FUN_140d98240(PlayerCharacter230View* actor);                              // the second value

// src: RTTI (.?AVPlayerCharacter@@, an Actor); slots 142 and 199 used here
class PlayerCharacter230View {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();   // slot 142
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float Slot199();  // slot 199
};

// src: RTTI (slot 230 of PlayerCharacter's vtable); the function's name is not known. Fills the two values either
// through FUN_140d898a0 (when slot 142 says so) or from slot 199 and FUN_140d98240.
void FUN_140ea3d10(PlayerCharacter230View* player, float* first, float* second)
{
    if (player->Slot142()) {
        FUN_140d898a0(player, first, second);
    } else {
        *first = player->Slot199();
        *second = FUN_140d98240(player);
    }
}
}   // namespace f4m_140ea3d10

// @f4 0x140ea3d90
namespace f4m_140ea3d90 {
extern void FUN_14018a1b0(float *sine, float *cosine, float radians);
extern const __m128 DAT_142c5aed0, DAT_142c5aeb0, DAT_142c5af30, DAT_142c86a60;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    FUN_14018a1b0(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DAT_142c5af30);
    matrix.z = DAT_142c5aed0;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    FUN_14018a1b0(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = DAT_142c5aeb0;
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z =
        _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DAT_142c86a60);
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
struct CameraMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  __m128 transform(PackedRow v) const {
    __m128 a[3] = {_mm_mul_ps(v.splat<0>().lanes, x.lanes),
                   _mm_mul_ps(v.splat<1>().lanes, y.lanes),
                   _mm_mul_ps(v.splat<2>().lanes, z.lanes)};
    return _mm_add_ps(_mm_add_ps(a[0], a[1]), a[2]);
  }
  NiMatrix3 operator*(const CameraMatrix &right) const {
    NiMatrix3 r;
    __m128 vx = right.transform(x);
    _mm_store_ps(r.rows[0], vx);
    __m128 vy = right.transform(y);
    _mm_store_ps(r.rows[1], vy);
    __m128 vz = right.transform(z);
    _mm_store_ps(r.rows[2], vz);
    return r;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  void set(__m128 row) {
    x = row.m128_f32[0];
    y = row.m128_f32[1];
    z = row.m128_f32[2];
  }
  float FUN_1400269b0();
};
struct PlayerCharacter;
struct PlayerMethods {
  void *operations[199];
  float (*heading)(PlayerCharacter *);
};
struct PlayerCharacter {
  PlayerMethods *methods;
  char formState[0xd0 - 8];
  NiPoint3 position;
  float FUN_140d98240();
};
struct CameraState {
  char cameraState[32];
  unsigned id;
};
struct PlayerCamera {
  char cameraData[0x28];
  CameraState *state;
  bool offsetState() const { return state ? state->id >= 8 : false; }
  void FUN_141249f70(NiPoint3 &result);
  void FUN_14124a6b0(NiPoint3 &result, bool option);
};
extern PlayerCamera *DAT_1458ceb28;
// src: REASONED, player camera origin and normalized forward direction.
void FUN_140ea3d90(PlayerCharacter *actor, NiPoint3 &origin,
                   NiPoint3 &direction, bool includeOffset) {
  DAT_1458ceb28->FUN_141249f70(origin);
  origin += actor->position;
  if (includeOffset) {
    PlayerCamera *cam = DAT_1458ceb28;
    if (cam->offsetState()) {
      NiPoint3 offset;
      cam->FUN_14124a6b0(offset, false);
      origin += offset;
    }
  }
  CameraMatrix yaw;
  yaw.set(RotationMatrix::aroundZ(-actor->methods->heading(actor)));
  CameraMatrix pitch;
  pitch.set(RotationMatrix::aroundX(-actor->FUN_140d98240()));
  NiMatrix3 rotation;
  rotation = pitch * yaw;
  __m128 f = _mm_load_ps(rotation.rows[1]);
  direction.set(f);
  direction.FUN_1400269b0();
}
}   // namespace f4m_140ea3d90

// @f4 0x140ea3fe0
namespace f4m_140ea3fe0 {
struct GlobalSettings140ea3fe0
{
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

struct Owner140ea3fe0
{
    uint8_t unk00[0x58];
    void* target58;
};

void* FUN_140c6cc60(void* object);

extern void* DAT_1459d6fd0;
extern GlobalSettings140ea3fe0* DAT_1458d0898;
extern int32_t DAT_1437959c4;

bool FUN_140ea3fe0(Owner140ea3fe0* owner)
{
    void* target = FUN_140c6cc60(owner->target58);
    if (target == 0 || target != DAT_1459d6fd0)
        return true;
    if (DAT_1458d0898->count1e0 <= 0)
        return true;
    if (DAT_1437959c4 < 0)
        return true;
    bool result = DAT_1437959c4 == 0;
    DAT_1437959c4++;
    return result;
}
}   // namespace f4m_140ea3fe0
