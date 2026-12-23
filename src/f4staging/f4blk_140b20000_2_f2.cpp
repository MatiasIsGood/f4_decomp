// src/f4staging/f4blk_140b20000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140b22280
namespace f4m_140b22280 {
extern float DAT_145b5b6d4;
extern SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime;
extern SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime;

namespace Scaleform {
namespace GFx {
class Value;
}
}

class BSGFxObject {
public:
  char value[0x40];
  void SetMemberBool(const char *apMemberName, bool aValue) throw();
  bool Invoke(const char *name, Scaleform::GFx::Value *presult) throw();
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class ApplyColorUpdateEvent;

class BSGFxShaderFXTarget : public BSGFxObject,
                            public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[0xb0 - 0x48];
};

class ShowingFeaturedItemVaultBoyEvent;
template <class T> class BSTValueEventSource {
public:
  bool SetValueIfDifferent(const bool &arValue) throw();
  void *data[3];
};

struct ManualCountdownTimer {
  float remaining, duration;
  bool active;
  void Start(unsigned ms) {
    active = true;
    duration = remaining = ms * .001f;
  }
  void Update() {
    remaining -= DAT_145b5b6d4;
    if (remaining < 0)
      remaining = 0;
  }
  bool Done() const { return active && remaining == 0; }
  bool Running() const { return active && remaining > 0; }
};

class ExamineMenu {
public:
  class FXExamineMenu : public BSGFxShaderFXTarget {
  public:
    char InventoryBase_mc[0x370 - 0xb0];
    BSGFxShaderFXTarget FeaturedItemVaultboy_mc;
    char ItemName_tf[0x8f0 - 0x420];
    ManualCountdownTimer VBDelayTimer;
    ManualCountdownTimer VBDisplayTimer;
    ManualCountdownTimer VBCooldownTimer;
    BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>
        ShowingFeaturedItemVaultBoy;
    void OnAdvanceMovie();
  };
};

// src: PC_PDB_2019 0x140b22280
void ExamineMenu::FXExamineMenu::OnAdvanceMovie() {
  if (VBDelayTimer.Running()) {
    VBDelayTimer.Update();
    if (VBDelayTimer.Done()) {
      VBDelayTimer.active = false;
      FeaturedItemVaultboy_mc.SetMemberBool("visible", true);
      VBDisplayTimer.Start(iFeaturedItemVaultboyDisplayTime.uValue.u);
    }
  } else if (VBDisplayTimer.Running()) {
    VBDisplayTimer.Update();
    if (VBDisplayTimer.Done()) {
      VBDisplayTimer.active = false;
      FeaturedItemVaultboy_mc.SetMemberBool("visible", false);
      FeaturedItemVaultboy_mc.Invoke("SWFUnload", 0);
      VBCooldownTimer.Start(iFeaturedItemVaultboyWaitTime.uValue.u);
    }
  } else if (VBCooldownTimer.Running()) {
    VBCooldownTimer.Update();
    if (VBCooldownTimer.Done()) {
      VBCooldownTimer.active = false;
      ShowingFeaturedItemVaultBoy.SetValueIfDifferent(false);
    }
  }
}
}   // namespace f4m_140b22280
