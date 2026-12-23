// src/f4staging/f4blk_140eb0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140eb91e0
namespace f4m_140eb91e0 {
class BGSScene {
public:
  float GetMaxDialogueFOV(float &afChangeRate);
};

class PlayerCamera {
public:
  char pad0[0x168];
  float worldFOV;
  bool QFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned int auiState) const;
};

class MenuTopicManager {
public:
  char pad0[0x51];
  bool bShutMenu;
};

class PlayerCharacter {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot0A();
  virtual void Slot0B();
  virtual void Slot0C();
  virtual void Slot0D();
  virtual void Slot0E();
  virtual void Slot0F();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot1A();
  virtual void Slot1B();
  virtual void Slot1C();
  virtual void Slot1D();
  virtual void Slot1E();
  virtual void Slot1F();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot2A();
  virtual void Slot2B();
  virtual void Slot2C();
  virtual void Slot2D();
  virtual void Slot2E();
  virtual void Slot2F();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot3A();
  virtual void Slot3B();
  virtual void Slot3C();
  virtual void Slot3D();
  virtual void Slot3E();
  virtual void Slot3F();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot4A();
  virtual void Slot4B();
  virtual void Slot4C();
  virtual void Slot4D();
  virtual void Slot4E();
  virtual void Slot4F();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot5A();
  virtual void Slot5B();
  virtual BGSScene *GetCurrentScene();
  bool UpdateDialogueMenuFOV(bool abClose);
  char pad8[0xcdc - 8];
  float fDialogueFOVChangeRate;
};

extern PlayerCharacter *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern MenuTopicManager *DAT_1458ceb30;
extern SettingT<GameSettingCollection> fDialogueMenuFOV;
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;
extern SettingT<INISettingCollection> DAT_14384e970, DAT_14384e988;

// src: PC_PDB_2019 0x140eb91e0
bool PlayerCharacter::UpdateDialogueMenuFOV(bool abClose) {
  float frate = 0.0f;
  float targetFOV = fDialogueMenuFOV.uValue.f;
  float sceneFOV = DAT_145aa4388->GetCurrentScene()
                       ? DAT_145aa4388->GetCurrentScene()->GetMaxDialogueFOV(frate)
                       : 0.0f;
  float defaultFOV = DAT_14384e970.uValue.f;
  if (DAT_1458ceb28->QFirstPerson())
    defaultFOV = DAT_14384e988.uValue.f;
  if (sceneFOV != 0.0f) {
    targetFOV = sceneFOV;
    if (frate > 0.0f)
      fDialogueFOVChangeRate = frate;
  }
  float fov = DAT_1458ceb28->worldFOV;
  if (!abClose) {
    if (fov != targetFOV) {
      if (fov < targetFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > targetFOV)
          fov = targetFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < targetFOV)
          fov = targetFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
  } else {
    if (fov != defaultFOV) {
      if (fov < defaultFOV) {
        fov += fDialogueFOVChangeRate;
        if (fov > defaultFOV)
          fov = defaultFOV;
      } else {
        fov -= fDialogueFOVChangeRate;
        if (fov < defaultFOV)
          fov = defaultFOV;
      }
      DAT_1458ceb28->worldFOV = fov;
      return false;
    }
    fDialogueFOVChangeRate = fDialogueChangeRateFOV.uValue.f;
    DAT_1458ceb30->bShutMenu = true;
  }
  return true;
}
}   // namespace f4m_140eb91e0
