// src/f4staging/f4blk_140fe0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fe5290
namespace f4m_140fe5290 {
class Actor;
class TESImageSpaceModifier;
class NiAVObject;
class Projectile {
public:
  char body[0x260];
  unsigned __int64 flags;
  bool HasFlag(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct ProjectileList {
  void *allocator;
  Projectile **data;
  unsigned __int64 capacity;
  unsigned size;
};
class Weapon {
public:
  char weaponData[0x2a8];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct InstanceData {
  char parameters[0x110];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct WeaponInstance {
  Weapon *object;
  InstanceData *instance;
  bool Automatic() const {
    return instance ? instance->Test(15) : object->Test(15);
  }
};
class WeaponFiredEvent {
public:
  WeaponInstance *weapon;
  Actor *shooter;
  ProjectileList *projectiles;
};
class VATSCommand {
public:
  unsigned refCount;
  int action;
  char commandData[0x10c];
  float fakeShotFraction;
  char shotState[8];
  unsigned char shotsRemaining, flags, playbackFlags;
};
class ImageSpaceModifierInstanceForm {
public:
  char modifierData[0x24];
  unsigned flags;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
class VATS {
public:
  virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &,
                                            BSTEventSource<WeaponFiredEvent> *);
  char cameraState[0x50];
  Projectile *spFirstProjectile, *spLastProjectile;
  float fFakeShotCounter;
  char actionState[0x2c];
  Actor *spVATSAttacker;
  char timerState[0x2b];
  bool bFirstAttackFired;
};
extern Actor *DAT_1459d6fd0;
extern TESImageSpaceModifier *DAT_1459dc408;
extern bool FUN_140fe2290(VATS const *self, void *aspCommand);
extern bool FUN_140699520(int aeAction);
extern void FUN_140fe7990();
extern class ImageSpaceModifierInstanceForm *
FUN_140396840(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget);
extern void FUN_140fe3760(VATS *self, void *aspProjectile);
extern void FUN_140fe38f0(VATS *self, void *aspProjectile);
extern void FUN_140fe77b0();
extern void FUN_140fe85b0(class VATSCommand const &arCommand,
                          class Actor &arActor);
extern void FUN_1402bfcd0(class VATSCommand *apPtr);
// src: PC_PDB_2019 0x140fe5290
BSEventNotifyControl VATS::ProcessEvent(const WeaponFiredEvent &arEvent,
                                        BSTEventSource<WeaponFiredEvent> *) {
  if (spVATSAttacker && arEvent.shooter == spVATSAttacker &&
      arEvent.projectiles->size) {
    VATSCommand *spvatsCommand = 0;
    bool current = FUN_140fe2290(this, &spvatsCommand);
    VATSCommand *command = spvatsCommand;
    if (current && command->shotsRemaining && FUN_140699520(command->action)) {
      ProjectileList &shots = *arEvent.projectiles;
      if (command->fakeShotFraction > 0 &&
          (fFakeShotCounter += command->fakeShotFraction) >= 1) {
        fFakeShotCounter -= 1;
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x120000;
      }
      if (command->flags & 1)
        shots.data[0]->flags |= 0x1000;
      if (command->flags & 32) {
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x1000000;
        command->flags &= ~32;
        shots.data[0]->flags |= 0x1000;
        if (arEvent.shooter == DAT_1459d6fd0) {
          if (command->flags & 64)
            FUN_140fe7990();
          ImageSpaceModifierInstanceForm *im =
              FUN_140396840(DAT_1459dc408, 1.0f, 0);
          if (im)
            im->flags |= 8;
        }
      }
      if (!arEvent.weapon->Automatic() ||
          (!spFirstProjectile && !spLastProjectile))
        FUN_140fe3760(this, &shots.data[0]);
      FUN_140fe38f0(this, &shots.data[0]);
      if (spVATSAttacker == DAT_1459d6fd0 && !(command->playbackFlags & 1) &&
          !(command->playbackFlags & 2) && (command->flags & 128) &&
          (command->flags & 16))
        FUN_140fe77b0();
      if (!shots.data[0]->HasFlag(17)) {
        if (command->shotsRemaining)
          --command->shotsRemaining;
        command->playbackFlags |= 1;
        bFirstAttackFired = true;
      }
      if (!command->shotsRemaining)
        FUN_140fe85b0(*command, *spVATSAttacker);
    }
    FUN_1402bfcd0(command);
  }
  return Continue;
}
}   // namespace f4m_140fe5290

// @f4 0x140fe5510
namespace f4m_140fe5510 {
struct SceneNode;
struct Reference;

struct ReferenceDispatch
{
    void* precedingMethods[140];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

struct SceneSettings
{
    uint8_t settingsPrefix[0x64];
    uint32_t primaryMode;
    uint32_t secondaryMode;
};

struct SceneController
{
    void* dispatch;
    void* owner;
    void* scene;
    SceneSettings* settings;
};

struct SceneObserver
{
    uint8_t observerState[0x40];
    SceneController* controller;
    void* eventSource;
    Reference* primary;
    Reference* fallback;
};

SceneNode* FUN_1404a5480(SceneSettings* settings);
SceneNode* FUN_1404a54a0(SceneSettings* settings);
void FUN_1404a3530(SceneSettings* settings, SceneNode* node);
void FUN_1404a38a0(SceneSettings* settings, SceneNode* node);
void FUN_140feda10(SceneController* controller);

uint32_t FUN_140fe5510(SceneObserver* observer, Reference* const& loadedReference)
{
    Reference* const* selected = &observer->primary;
    if (!observer->primary)
    {
        selected = &observer->fallback;
    }

    SceneSettings* settings = observer->controller->settings;
    Reference* reference = *selected;
    if (settings && reference && reference == loadedReference)
    {
        if (settings->primaryMode == 1 && !FUN_1404a5480(settings))
        {
            SceneNode* node = reference->Get3D();
            FUN_1404a3530(observer->controller->settings, node);
        }
        SceneSettings* secondarySettings = observer->controller->settings;
        if (secondarySettings->secondaryMode == 1 && !FUN_1404a54a0(secondarySettings))
        {
            SceneNode* node = reference->Get3D();
            FUN_1404a38a0(observer->controller->settings, node);
            FUN_140feda10(observer->controller);
        }
    }
    return 0;
}
}   // namespace f4m_140fe5510

// @f4 0x140fe5c40
namespace f4m_140fe5c40 {
// addr: 0x140fe5c40
// src: reasoned name, PC_PDB_2019 0x140fe5c40

struct SaveBufferLayout_140fe5c40
{
    void* m_pUnk00;
    unsigned char* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout_140fe5c40
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const float*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct VATS_140fe5c40
{
    char pad[0x84];
    float fMult0;
    float fMult1;
    void FUN_140fe5c40(BGSSaveGameBuffer* apSaveGameBuffer);
};

void VATS_140fe5c40::FUN_140fe5c40(BGSSaveGameBuffer* apSaveGameBuffer)
{
    float fmult = fMult0;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
    fmult = fMult1;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
}
}   // namespace f4m_140fe5c40

// @f4 0x140fe5ce0
namespace f4m_140fe5ce0 {
struct LoadStream;
struct Component;

void FUN_140d06e20(LoadStream* stream, void* destination, uint32_t size, uint32_t elementSize);
void FUN_140fe39f0(Component* component, float value, float scale);

void FUN_140fe5ce0(Component* component, LoadStream* stream)
{
    float scale = 1.0f;
    float value;
    FUN_140d06e20(stream, &value, sizeof(value), sizeof(value));
    FUN_140d06e20(stream, &scale, sizeof(scale), sizeof(scale));
    FUN_140fe39f0(component, value, scale);
}
}   // namespace f4m_140fe5ce0
