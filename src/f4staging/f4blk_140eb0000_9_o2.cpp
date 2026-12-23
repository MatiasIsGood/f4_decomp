// src/f4staging/f4blk_140eb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140eb9000
namespace f4m_140eb9000 {
void FUN_140eb9000(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xe00);
    *reinterpret_cast<uint8_t*>(arg1 + 0xe00) = (((((~(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1)))) >> 3)) << 3) ^ static_cast<uint8_t>(static_cast<uint32_t>(value1))) & 8) ^ static_cast<uint8_t>(static_cast<uint32_t>(value1)));
}
}   // namespace f4m_140eb9000

// @f4 0x140eb9030
namespace f4m_140eb9030 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  void DeleteThisNT() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThisNT();
  }
  volatile long m_uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class TESObjectCELL {
public:
  char pad0[0x44];
  unsigned char cCellState;
  bool IsAttached() const { return cCellState == 8; }
};
struct GridCell {
  TESObjectCELL *pCell;
};
class GridCellArray {
public:
  char pad0[0x10];
  unsigned int uiDimension;
};
class TES {
public:
  char pad0[0x18];
  GridCellArray *pGridCellArray;
  char pad20[0x38];
  TESObjectCELL *pInteriorCell;
};
class Sky;
class TESWeather;
class Actor;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

class Actor : public TESObjectREFR {
public:
  char pad30[0x100];
  unsigned int uiActorStateFlags;
  unsigned int GetFlyState() const { return (uiActorStateFlags >> 14) & 7; }
};

struct InterfaceState {
  char pad0[0x360];
  unsigned int uiFlags;
  bool GetFlag1() const { return static_cast<unsigned char>(uiFlags >> 1) & 1; }
};

extern bool FUN_14040f230(const TESObjectREFR *self) throw();
extern bool FUN_140e0f2c0(const Actor *self, NiPointer<Actor> &arspMount) throw();
extern Sky *FUN_140128cb0() throw();
extern void FUN_140651a60(Sky *self, TESWeather *apWeather, bool abOverride,
                          bool abAccelerate) throw();
extern void FUN_140651c80(Sky *self) throw();
extern GridCell *FUN_1401d2d00(const GridCellArray *self, unsigned int aiX,
                               unsigned int aiY) throw();
extern void FUN_1403b5b00(TESObjectCELL *self, bool abHighPriorityOnly) throw();
extern void FUN_1403c2f70(TESObjectCELL *self) throw();
extern TESObjectCELL *FUN_1400f5350(const TES *self) throw();

extern TESWeather *DAT_1459db9d0;
extern InterfaceState *DAT_145a73360;
extern TES *DAT_145aa4288;

class PlayerCharacter : public Actor {
public:
  char pad134[0xe00 - 0x138];
  unsigned char bit0 : 1;
  unsigned char bit1 : 1;
  unsigned char bit2 : 1;
  unsigned char bit3 : 1;
  unsigned char bHighSpeedLoading : 1;
  void UpdateHighSpeedLoadingFlag();
};

static inline void QueueCell(TESObjectCELL *cell) {
  FUN_1403b5b00(cell, false);
  FUN_1403c2f70(cell);
}

// src: PC_PDB_2019 0x140eb9030
void PlayerCharacter::UpdateHighSpeedLoadingFlag() {
  bool bHighSpeed = false;
  bool bRequeue = false;
  if (!FUN_14040f230(this)) {
    NiPointer<Actor> spmount;
    if (FUN_140e0f2c0(this, spmount) && spmount->GetFlyState() == 2) {
      bHighSpeed = true;
      if (!bHighSpeedLoading) {
        TESWeather *weather = DAT_1459db9d0;
        if (weather)
          FUN_140651a60(FUN_140128cb0(), weather, bHighSpeed, false);
      }
    } else if (bHighSpeedLoading && !DAT_145a73360->GetFlag1()) {
      bRequeue = true;
      FUN_140651c80(FUN_140128cb0());
    }
  }
  bHighSpeedLoading = bHighSpeed;
  if (bRequeue) {
    TES *tes = DAT_145aa4288;
    TESObjectCELL *interior = tes->pInteriorCell;
    if (interior) {
      QueueCell(interior);
    } else {
      GridCellArray *grid = tes->pGridCellArray;
      for (unsigned int x = 0; x < grid->uiDimension; ++x) {
        for (unsigned int y = 0; y < grid->uiDimension; ++y) {
          TESObjectCELL *cell = FUN_1401d2d00(grid, x, y)->pCell;
          if (cell && cell->IsAttached())
            QueueCell(cell);
        }
      }
      TESObjectCELL *sky = FUN_1400f5350(tes);
      if (sky && sky->IsAttached())
        QueueCell(sky);
    }
  }
}
}   // namespace f4m_140eb9030

// @f4 0x140eb9380
namespace f4m_140eb9380 {
uint64_t FUN_1412be320(uint64_t);
uint64_t FUN_140eb9410(uint64_t, bool, uint32_t);
uint64_t FUN_141b2c080(uint64_t, uint32_t, bool);

extern unsigned char DAT_142d45798[];
extern unsigned char DAT_142d457b0[];
extern uint64_t DAT_145a5f668;

uint64_t FUN_140eb9380(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    FUN_1412be320((value1 != 0) ? reinterpret_cast<uintptr_t>(DAT_142d45798) : reinterpret_cast<uintptr_t>(DAT_142d457b0));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    FUN_140eb9410(arg1, value3 == 0, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc38);
    const uint64_t value6 = DAT_145a5f668;
    return FUN_141b2c080(value6, 2, value5 != 0);
}
}   // namespace f4m_140eb9380

// @f4 0x140eb93f0
namespace f4m_140eb93f0 {
struct Obj {
    char m_pad_0x0[0xc38];
    void* m_value;
};

bool FUN_140eb93f0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140eb93f0

// @f4 0x140eb98b0
namespace f4m_140eb98b0 {
struct Container_140eb98b0;

struct Element_140eb98b0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    void* unk40;    
    uint64_t unk48; 
    uint64_t unk50; 
};

struct Block_140eb98b0 {
    uint64_t unk00; 
    uint64_t unk08; 
    Element_140eb98b0 element[1]; 
};

struct Container_140eb98b0 {
    Block_140eb98b0* data; 
};

struct GameObject_140eb98b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void unk468() = 0;
    virtual void unk470() = 0;
    virtual void unk478() = 0;
    virtual void unk480() = 0;
    virtual void unk488() = 0;
    virtual void unk490() = 0;
    virtual void unk498() = 0;
    virtual void unk4a0() = 0;
    virtual void unk4a8() = 0;
    virtual void unk4b0() = 0;
    virtual void unk4b8() = 0;
    virtual void unk4c0() = 0;
    virtual void unk4c8() = 0;
    virtual void unk4d0() = 0;
    virtual void unk4d8() = 0;
    virtual void unk4e0() = 0;
    virtual void unk4e8() = 0;
    virtual void unk4f0() = 0;
    virtual void unk4f8() = 0;
    virtual void unk500() = 0;
    virtual Container_140eb98b0* unk508(bool flag) = 0;
};

struct Object_140eb98b0 {
    void* unk00; 
};

extern "C" {
extern uint32_t DAT_145ac8b38;
extern Object_140eb98b0 DAT_145ac8b30;
extern uint8_t DAT_142be3a30;
extern char DAT_142d45840;
int FUN_1403f5f30(GameObject_140eb98b0* object);
void FUN_141b41d40(Object_140eb98b0* str, const char* text);
void FUN_142936bcc(void* registry);
float FUN_140bc4c00();
void FUN_14081d410(void* target, void* name, float value);
}

void FUN_140eb98b0(GameObject_140eb98b0* object)
{
    int index = FUN_1403f5f30(object);
    uint32_t flags = DAT_145ac8b38;
    if ((flags & 1) == 0) {
        flags |= 1;
        DAT_145ac8b38 = flags;
        FUN_141b41d40(&DAT_145ac8b30, &DAT_142d45840);
        FUN_142936bcc(&DAT_142be3a30);
    }
    float radLevel = FUN_140bc4c00();
    Container_140eb98b0* first = object->unk508(true);
    if (first->data != 0) {
        Container_140eb98b0* second = object->unk508(true);
        Element_140eb98b0* element = second->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            FUN_14081d410(element->unk40, &DAT_145ac8b30, radLevel);
        }
    }
    Container_140eb98b0* third = object->unk508(false);
    if (third->data != 0) {
        Element_140eb98b0* element = third->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            FUN_14081d410(element->unk40, &DAT_145ac8b30, radLevel);
        }
    }
}
}   // namespace f4m_140eb98b0

// @f4 0x140eb99b0
namespace f4m_140eb99b0 {
struct FUN_140eb99b0_Object;
uint32_t FUN_14056ea70(FUN_140eb99b0_Object* object);

// Reasoned: FUN_14056ea70 of the object at 0xa40, or 0.
struct FUN_140eb99b0_Owner
{
    uint32_t FUN_140eb99b0() const;

    uint8_t               unk000[0xa40];
    FUN_140eb99b0_Object* object; // 0xa40
};

uint32_t FUN_140eb99b0_Owner::FUN_140eb99b0() const
{
    return object ? FUN_14056ea70(object) : 0;
}
}   // namespace f4m_140eb99b0

// @f4 0x140eb99d0
namespace f4m_140eb99d0 {
// src: PC_PDB_2019 0x140eb99d0

class BGSScene;

class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};

class BGSScene {
public:
    char pad[0x28];
    unsigned int uiFlags;   // +0x28
};

class PlayerCharacter {
public:
    bool IsHolotapePlaying(BGSNote* apHolotape) const;

private:
    char pad[0xa40];
    BGSNote* pCurrHolotape; // +0xa40
};

bool PlayerCharacter::IsHolotapePlaying(BGSNote* apHolotape) const
{
    if (!apHolotape)
        apHolotape = pCurrHolotape;

    if (apHolotape && apHolotape->GetNoteScene() &&
        (apHolotape->GetNoteScene()->uiFlags & 1u) &&
        !((unsigned char)(apHolotape->GetNoteScene()->uiFlags >> 20) & 1u))
        return true;
    return false;
}
}   // namespace f4m_140eb99d0

// @f4 0x140eb9a30
namespace f4m_140eb9a30 {
// src: PC_PDB_2019 0x140eb9a30

class BGSNote;
class BSAudioManager;

class BGSScene {
public:
    char pad0[0x28];
    unsigned int flags;
    char pad1[0x8c];
    unsigned int flags2;

    void SetSceneActive(bool aActive);
};

class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};

class BSSoundHandle {
public:
    bool Play();
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

namespace HolotapeStateChanged {
struct Event {};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

struct BSISoundDescriptor::ExtraResolutionData {};

class SoundDescriptorHolder {
public:
    char pad0[0x20];
    BSISoundDescriptor descriptor;
};

class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& aHandle, const BSISoundDescriptor& aDescriptor,
                        float aVolume, unsigned int aType,
                        BSISoundDescriptor::ExtraResolutionData* aExtra);
};

namespace RadioManager {
void EnablePlayerRadio(bool aEnable, bool aToggle);
bool QPlayerRadioEnabled();
}

extern "C" {
extern BSSoundHandle DAT_143795df0;
extern SoundDescriptorHolder* DAT_1459dd908;
bool FUN_141ac81f0(BSSoundHandle* aHandle);
BSAudioManager* FUN_141ac9a70();
BSTEventSource<HolotapeStateChanged::Event>* FUN_140ec2c40();
}

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote* apHolotape);

private:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;
    char pad1[0x3b8];
    unsigned char flags;
    char pad2[0xf];
};

void PlayerCharacter::PlayHolotape(BGSNote* apHolotape)
{
    if (!apHolotape) {
        apHolotape = pCurrHolotape;
        if (!apHolotape)
            goto notify;
    }

    if (!apHolotape->GetNoteScene())
        goto notify;

    if (!(apHolotape->GetNoteScene()->flags & 1)) {
        apHolotape->GetNoteScene()->SetSceneActive(true);
    } else {
        bool bPaused = (apHolotape->GetNoteScene()->flags >> 2) & 1;
        if (bPaused)
            apHolotape->GetNoteScene()->flags &= ~4u;
    }
    apHolotape->GetNoteScene()->flags2 |= 0x100u;

    if (RadioManager::QPlayerRadioEnabled()) {
        RadioManager::EnablePlayerRadio(false, true);
        flags |= 0x80;
    }

    SoundDescriptorHolder* pSound = DAT_1459dd908;
    if (pSound) {
        if (!FUN_141ac81f0(&DAT_143795df0)) {
            FUN_141ac9a70()->GetSoundHandle(DAT_143795df0, pSound->descriptor, 0.0f, 0x10u, nullptr);
            DAT_143795df0.Play();
        }
    }

notify:
    HolotapeStateChanged::Event event;
    FUN_140ec2c40()->Notify(event);
}
}   // namespace f4m_140eb9a30

// @f4 0x140eb9b50
namespace f4m_140eb9b50 {
class BGSScene {
public:
    enum { kPausedBit = 2, kPausedMask = 1u << kPausedBit, kResume = 0x100 };
    void RestartAllCurrentPhaseActions();
    unsigned char formData[0x28];
    uint32_t sceneFlags;
    unsigned char sceneData[0xb8 - 0x2c];
    uint32_t runtimeFlags;
};
class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};
class TESObjectREFR {
public:
    virtual void StopCurrentDialogue(bool force);
};
extern TESObjectREFR* DAT_145aa4388;

namespace RadioManager {
    bool QPlayerRadioEnabled();
    void EnablePlayerRadio(bool enable, bool update);
}
class BSSoundHandle {
public:
    bool FUN_141ac8110(); // Stops the current sound.
    bool FUN_141ac81f0() const; // Tests whether the handle still identifies a sound.
    bool Play();
private:
    uint32_t soundID;
    uint8_t state[4];
};
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};
class BGSSoundDescriptorForm {
public:
    unsigned char formData[0x20];
    BSISoundDescriptor descriptor;
};
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance,
                        unsigned flags, BSISoundDescriptor::ExtraResolutionData* resolution);
};
extern BSAudioManager* FUN_141ac9a70();
extern BSSoundHandle DAT_143795df0;
extern BGSSoundDescriptorForm* DAT_1459dd908;

namespace HolotapeStateChanged {
    struct Event {};
}
template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};
extern BSTEventSource<HolotapeStateChanged::Event>* FUN_140ec2c40();

class PlayerCharacter {
public:
    bool PauseHolotape(BGSNote* note);
private:
    unsigned char playerData[0xa40];
    BGSNote* playingHolotape;
    BSSoundHandle holotapeSound;
    unsigned char radioData[0xe00 - 0xa50];
    unsigned char : 7;
    unsigned char restoreRadio : 1;
};

// src: PC_PDB_2019 0x140eb9b50
bool PlayerCharacter::PauseHolotape(BGSNote* note) {
    if (!note)
        note = playingHolotape;
    if (note && note->GetNoteScene()) {
        if (!(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1)) {
            DAT_145aa4388->TESObjectREFR::StopCurrentDialogue(false);
            note->GetNoteScene()->sceneFlags |= BGSScene::kPausedMask;
            if (restoreRadio)
                RadioManager::EnablePlayerRadio(true, true);
            restoreRadio = false;
            DAT_143795df0.FUN_141ac8110();
            holotapeSound.FUN_141ac8110();
        } else {
            note->GetNoteScene()->runtimeFlags |= BGSScene::kResume;
            note->GetNoteScene()->sceneFlags &= ~static_cast<uint32_t>(BGSScene::kPausedMask);
            note->GetNoteScene()->RestartAllCurrentPhaseActions();
            if (RadioManager::QPlayerRadioEnabled()) {
                RadioManager::EnablePlayerRadio(false, true);
                restoreRadio = true;
            }
            BGSSoundDescriptorForm* backgroundSound = DAT_1459dd908;
            if (backgroundSound && !DAT_143795df0.FUN_141ac81f0()) {
                FUN_141ac9a70()->GetSoundHandle(DAT_143795df0, backgroundSound->descriptor, 0.0f, 0x10, nullptr);
                DAT_143795df0.Play();
            }
        }
    }
    HolotapeStateChanged::Event event;
    FUN_140ec2c40()->Notify(event);
    return note && !(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1);
}
}   // namespace f4m_140eb9b50

// @f4 0x140eb9cd0
namespace f4m_140eb9cd0 {
struct BSSoundHandle
{
    uint32_t id;
    uint8_t state;
};
void FUN_141ac8110(BSSoundHandle* handle);

namespace HolotapeStateChanged
{
    struct Event
    {
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

class BGSScene
{
public:
    char pad[0x28];
    uint32_t m_uFlags;      // 0x28
};

class BGSNote
{
public:
    BGSScene* GetNoteScene() const;
};

class TESObjectREFR
{
public:
    virtual void StopCurrentDialogue(bool abForce);
};

namespace RadioManager
{
    void EnablePlayerRadio(bool, bool);
}

extern TESObjectREFR* DAT_145aa4388;
extern BSSoundHandle DAT_143795df0;
BSTEventSource<HolotapeStateChanged::Event>* FUN_140ec2c40();

class PlayerCharacter
{
public:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;     // 0xa40
    BSSoundHandle soundHand;    // 0xa48
    char pad1[0xe00 - 0xa50];
    uint8_t flagsE00;           // 0xe00

    void StopHolotape(BGSNote* apHolotape);
};

// src: PC_PDB_2019 0x140eb9cd0
void PlayerCharacter::StopHolotape(BGSNote* apHolotape)
{
    if (!apHolotape)
        apHolotape = pCurrHolotape;
    if (apHolotape && apHolotape->GetNoteScene())
    {
        if (apHolotape->GetNoteScene()->m_uFlags & 1)
        {
            DAT_145aa4388->TESObjectREFR::StopCurrentDialogue(false);
            if (flagsE00 & 0x80)
                RadioManager::EnablePlayerRadio(true, true);
            flagsE00 &= 0x7f;
        }
        apHolotape->GetNoteScene()->m_uFlags &= ~4u;
        apHolotape->GetNoteScene()->m_uFlags |= 0x100000;
    }
    FUN_141ac8110(&DAT_143795df0);
    FUN_141ac8110(&soundHand);
    HolotapeStateChanged::Event ev;
    FUN_140ec2c40()->Notify(ev);
}
}   // namespace f4m_140eb9cd0

// @f4 0x140eb9d90
namespace f4m_140eb9d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    uint8_t m20; // +0x20
};

extern Object* DAT_1459dd908;
extern unsigned char DAT_143795df0[];
void FUN_141ac8040(void*);
void FUN_141ac8110(void*);
unsigned char FUN_141ac81f0(void*, unsigned char);
void* FUN_141ac9a70();
void* FUN_141aca5d0(void*, void*, void*, float, int, __int64);

void FUN_140eb9d90(void* apArg1, unsigned char apArg2)
{
    if (0 != apArg2)
    {
        void* value5 = DAT_1459dd908;
        if (0 != DAT_1459dd908)
        {
            Object* value = DAT_1459dd908;
            unsigned char result = FUN_141ac81f0(DAT_143795df0, apArg2);
            if (result == 0)
            {
                FUN_141aca5d0((FUN_141ac9a70()), DAT_143795df0, &value->m20, 0.0f, 0x10, 0);
                FUN_141ac8040(DAT_143795df0);
                return;
            }
            value5 = value;
        }
        return;
    }
    FUN_141ac8110(DAT_143795df0);
}
}   // namespace f4m_140eb9d90

// @f4 0x140eb9e20
namespace f4m_140eb9e20 {
extern "C" bool FUN_140cc1cf0();
extern "C" void FUN_140cc1b90(uint8_t flag, uint8_t value);

struct Cls_140eb9e20 {
    uint8_t unk00[0xe00];
    uint8_t flags;
};

extern "C" void FUN_140eb9e20(Cls_140eb9e20* self, uint8_t enable)
{
    uint8_t value = enable;
    if (enable == 0) {
        if (FUN_140cc1cf0()) {
            FUN_140cc1b90(0, 1);
            self->flags |= 0x80;
        }
    } else {
        if (self->flags & 0x80) {
            FUN_140cc1b90(value, 1);
        }
        self->flags &= 0x7f;
    }
}
}   // namespace f4m_140eb9e20

// @f4 0x140eb9e80
namespace f4m_140eb9e80 {
struct Lock_140eb9e80;

void FUN_141b10930(Lock_140eb9e80* lock) throw();       // lock
void FUN_141b10bf0(Lock_140eb9e80* lock) throw();       // unlock

struct Lock_140eb9e80
{
	char data[8];
};

struct AutoLock_140eb9e80
{
	explicit AutoLock_140eb9e80(Lock_140eb9e80* l) throw() : lock(l) { FUN_141b10930(l); }
	~AutoLock_140eb9e80() throw() { if (lock) FUN_141b10bf0(lock); }

	Lock_140eb9e80* lock;
};

struct Param_140eb9e80
{
	uint64_t value;
};

struct Queue_140eb9e80
{
	char pad0[0x58];
	char list[0x20];
	Lock_140eb9e80 lock;
};

struct Pending_140eb9e80
{
	void* object;
	Param_140eb9e80* param;
};

struct Owner_140eb9e80
{
	char pad[0xf8];
	Queue_140eb9e80* queue;
};

void FUN_140ece900(void* list, Param_140eb9e80* p) throw();
void* FUN_1404011f0() throw();
void* FUN_1401a5f80() throw();
void FUN_140ecf600(void* target, Pending_140eb9e80* p) throw();

void FUN_140eb9e80(Owner_140eb9e80* self)
{
	Param_140eb9e80 param;
	Queue_140eb9e80* q = self->queue;
	if (q) {
		AutoLock_140eb9e80 guard(&q->lock);
		FUN_140ece900(q->list, &param);
	} else {
		void* target = FUN_1404011f0();
		if (target) {
			Pending_140eb9e80 pending;
			pending.object = FUN_1401a5f80();
			pending.param = &param;
			FUN_140ecf600(target, &pending);
		}
	}
}
}   // namespace f4m_140eb9e80

// @f4 0x140eb9f10
namespace f4m_140eb9f10 {
// src: reasoned (the parts of the three inputs the effect uses)
struct PartA_140eb9f10 { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct PartB_140eb9f10 { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct PartC_140eb9f10 { uint8_t unk00[0x30]; uint8_t data[0x10]; }; // data at 0x30

void* FUN_141ac9a70();
void  FUN_141aca5d0(void* device, void* effect, void* a, float start, uint32_t flags, void* extra);
void  FUN_141ac8360(void* effect, void* b);
void  FUN_141ac8310(void* effect, void* c, uint32_t durationMs);
void  FUN_141ac8040(void* effect);

// src: reasoned
struct Owner_140eb9f10
{
    void FUN_140eb9f10(PartA_140eb9f10* a, PartB_140eb9f10* b, PartC_140eb9f10* c);

    uint8_t unk000[0xA48];
    uint8_t effect[0x40]; // 0xA48
};

// Sets the owner's effect up from the three inputs (each optional) and starts it.
void Owner_140eb9f10::FUN_140eb9f10(PartA_140eb9f10* a, PartB_140eb9f10* b, PartC_140eb9f10* c)
{
    FUN_141aca5d0(FUN_141ac9a70(), effect, a ? a->data : NULL, 0.0f, 0x10, NULL);
    FUN_141ac8360(effect, b ? b->data : NULL);
    FUN_141ac8310(effect, c ? c->data : NULL, 1000);
    FUN_141ac8040(effect);
}
}   // namespace f4m_140eb9f10

// @f4 0x140eb9fc0
namespace f4m_140eb9fc0 {
struct TargetStruct
{
    uint8_t unk00[0xd40];
    void* unk_d40;
};

struct SourceStruct
{
    uint8_t unk00[0x170];
    uint32_t type;
};

extern "C" void FUN_140eb9fc0(TargetStruct* self, SourceStruct* source)
{
    if (source != nullptr)
    {
        if (source->type == 5)
        {
            self->unk_d40 = source;
            return;
        }
    }

    self->unk_d40 = nullptr;
}
}   // namespace f4m_140eb9fc0
