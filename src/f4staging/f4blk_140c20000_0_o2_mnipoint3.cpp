// src/f4staging/f4blk_140c20000_0_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140c20b00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c20b00 {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
enum COMMAND_TYPE { kNoCommand, kPipboyCommand = 9 };
enum WEAPON_CULL_TYPE { kDefaultCull };
class AIProcess {
  public:
    bool SetWeaponBonesCulled(const Actor &, bool, WEAPON_CULL_TYPE);
    COMMAND_TYPE QCommandType();
    void SetCommandType(COMMAND_TYPE);
};
class Actor {
  public:
    char referenceState[0x120];
    unsigned flags;
    char actorData[0x300 - 0x124];
    AIProcess *currentProcess;
    AIProcess *GetProcess() const { return currentProcess; }
    void ClearAttackStates();
};
class PlayerCharacter : public Actor {
  public:
    bool IsPipboyLightOn() const;
    void ShowPipboyLight(bool, bool);
};
extern PlayerCharacter *DAT_145aa4388;
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &);
}
namespace UIUtils {
void PlayPipboySound(const char *);
}
class BSISoundDescriptor {
  public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
namespace BGSAudio {
BGSSoundDescriptorForm *GetSoundDescriptor(const char *);
}
class BSSoundHandle {
  public:
    unsigned soundID;
    bool assumeSuccess;
    signed char state;
    bool FadeInPlay(unsigned short);
};
class BSAudioManager {
  public:
    bool GetSoundHandle(BSSoundHandle &, const BSISoundDescriptor &, float, unsigned,
                        BSISoundDescriptor::ExtraResolutionData *);
};
extern BSAudioManager &FUN_141ac9a70();
namespace BSAudioUtil {
unsigned short ClampFadeTimeSeconds(float);
}
class Inventory3DManager {
  public:
    char inputUser[16];
    unsigned char flags;
    char inventoryState[0xe8 - 0x11];
    signed char disableInputUserCount;
    char renderState[0x140 - 0xe9];
    void Begin3D();
    void SetModelScreenPosition(const NiPoint3 &, bool);
    void SetModelScale(float);
};
class BSInputDeviceManager;
extern BSInputDeviceManager *DAT_145a5f668;
extern bool FUN_141b2bf40(const BSInputDeviceManager *);
class MenuCursor {
  public:
    void SetCursorConstraintsRaw(unsigned, unsigned, unsigned, unsigned);
    void ClearConstraints();
};
extern MenuCursor *DAT_145a67210;
class ImageSpaceModifierInstanceForm {
  public:
    static ImageSpaceModifierInstanceForm *Trigger(const BSFixedString &);
};
extern BSFixedString DAT_145a695d8;
class ImageSpaceEffect {
  public:
    struct Methods {
        void *beforeIsActive[8];
        bool (*IsActive)(ImageSpaceEffect *);
    };
    Methods *methods;
    bool bIsActive;
};
class ImageSpaceManager {
  public:
    char scissorAndArrayBase[24];
    ImageSpaceEffect **effects;
    char imageSpaceState[0x1b0 - 0x20];
    unsigned ForceNoBokehDepthOfField;
};
extern ImageSpaceManager *DAT_1467220e8;
extern bool DAT_14673305c, DAT_146733078, DAT_146732e56, DAT_146732e44;
extern unsigned DAT_146732944;
namespace BSGraphics {
class RenderTargetManager;
}
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern void FUN_141d31e20(BSGraphics::RenderTargetManager *, bool);
extern SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds;
extern SettingT<INISettingCollection> fPipboy3DItemScreenPosX, fPipboy3DItemScreenPosY, fPipboy3DItemScale;
extern SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX, fPipboy3DItemPAScreenPosY,
    fPipboy3DItemPAScale;
extern SettingT<INISettingCollection> uPipboyConstraintTLX, uPipboyConstraintTLY, uPipboyConstraintWidth,
    uPipboyConstraintHeight;
extern SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor, uPipboyConstraintTLY_PowerArmor,
    uPipboyConstraintWidth_PowerArmor, uPipboyConstraintHeight_PowerArmor;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
class IsPipboyActiveEvent;
template <class T> class BSTValueEventSource {
  public:
    void *base;
    bool value, hasValue;
    BSSpinLock DataLock;
    bool SetValueIfDifferent(const bool &);
};
class PipboyManager {
    char eventBases[0x1c];
    BSSoundHandle hPipboyHumSound;
    char inputAndDebug[0x40 - 0x24];
    Inventory3DManager _3DModelManager;
    char openingState[0x1c8 - 0x180];
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    char closingState[4];
    bool _WasMotionBlurActive, _WasPipboyLightActive;

  protected:
    bool IsActive() {
        BSAutoLock<BSSpinLock> lock(bPipboyActive.DataLock);
        return bPipboyActive.value;
    }
    void EnablePipboyShader();
    void InitPipboy() throw();
};

// src: PC_PDB_2019 0x140c20b00
void PipboyManager::InitPipboy() throw() {
    MemoryContext context(0x42);
    if (IsActive())
        return;
    if (DAT_145aa4388->currentProcess)
        DAT_145aa4388->currentProcess->SetWeaponBonesCulled(*DAT_145aa4388, true, kDefaultCull);
    DAT_145aa4388->ClearAttackStates();
    if (DAT_145aa4388->GetProcess()->QCommandType() == kPipboyCommand)
        DAT_145aa4388->currentProcess->SetCommandType(kNoCommand);
    if (PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
        UIUtils::PlayPipboySound("UIPipBoyAccessPowerArmorUp");
    const BSISoundDescriptor *sound = BGSAudio::GetSoundDescriptor("UIPipBoyHumLP");
    FUN_141ac9a70().GetSoundHandle(hPipboyHumSound, *sound, 0, 0, 0);
    hPipboyHumSound.FadeInPlay(BSAudioUtil::ClampFadeTimeSeconds(fPipboyLoopFadeTimeSeconds.uValue.f));
    bool powerArmor = PowerArmor::QActorInPowerArmor(*DAT_145aa4388);
    _3DModelManager.Begin3D();
    NiPoint3 itemLoc(powerArmor ? fPipboy3DItemPAScreenPosX.uValue.f : fPipboy3DItemScreenPosX.uValue.f,
                     powerArmor ? fPipboy3DItemPAScreenPosY.uValue.f : fPipboy3DItemScreenPosY.uValue.f,
                     1.0f);
    _3DModelManager.SetModelScreenPosition(itemLoc, true);
    _3DModelManager.SetModelScale(powerArmor ? fPipboy3DItemPAScale.uValue.f : fPipboy3DItemScale.uValue.f);
    _3DModelManager.flags |= 0x20;
    ++_3DModelManager.disableInputUserCount;
    DAT_14673305c = true;
    DAT_146733078 = true;
    DAT_146732e56 = true;
    ImageSpaceEffect *motionBlur = DAT_1467220e8->effects[10];
    _WasMotionBlurActive = motionBlur->methods->IsActive(motionBlur);
    DAT_1467220e8->effects[10]->bIsActive = false;
    if (!(DAT_145aa4388->flags & 2))
        ImageSpaceModifierInstanceForm::Trigger(DAT_145a695d8);
    DAT_146732e44 = PowerArmor::QActorInPowerArmor(*DAT_145aa4388);
    DAT_146732944 = DAT_146732e44 ? 3 : 1;
    FUN_141d31e20(&DAT_14384fd30, false);
    ++DAT_1467220e8->ForceNoBokehDepthOfField;
    EnablePipboyShader();
    if (FUN_141b2bf40(DAT_145a5f668)) {
        if (PowerArmor::QActorInPowerArmor(*DAT_145aa4388))
            DAT_145a67210->SetCursorConstraintsRaw(
                uPipboyConstraintTLX_PowerArmor.uValue.u, uPipboyConstraintTLY_PowerArmor.uValue.u,
                uPipboyConstraintWidth_PowerArmor.uValue.u, uPipboyConstraintHeight_PowerArmor.uValue.u);
        else
            DAT_145a67210->SetCursorConstraintsRaw(
                uPipboyConstraintTLX.uValue.u, uPipboyConstraintTLY.uValue.u, uPipboyConstraintWidth.uValue.u,
                uPipboyConstraintHeight.uValue.u);
    } else
        DAT_145a67210->ClearConstraints();
    _WasPipboyLightActive =
        PowerArmor::QActorInPowerArmor(*DAT_145aa4388) ? false : DAT_145aa4388->IsPipboyLightOn();
    if (_WasPipboyLightActive)
        DAT_145aa4388->ShowPipboyLight(false, true);
    bPipboyActive.SetValueIfDifferent(true);
}
}   // namespace f4m_140c20b00
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
