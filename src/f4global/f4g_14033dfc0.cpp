#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

class NiAVObject;
class ExtraDataList;
class AIProcess;
class UI;
class BSInputEnableManager;
struct ObjectRefHandle {
  unsigned int value;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    unsigned int count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class BSFixedStringCS {
public:
  const char *pData;
  BSFixedStringCS(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString {
public:
  BGSLocalizedString() throw();
  BSFixedStringCS StringData;
};
class TESObjectDOOR : public TESForm {
public:
  char components[0x110];
  unsigned char cFlags;
  static void AutoDoorCallback(NiAVObject *, unsigned, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb0];
  TESObjectDOOR *pObjectReference;
  char loadedData[0x18];
  ExtraDataList *spExtraList;
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
  bool GetInaccessible() const throw();
  void DisableInputForPlayer(const char *, unsigned) throw();
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *pCurrentProcess;
  void SetBusyActivatingTeleportDoor() throw();
};
class DoorTeleportData {
public:
  void *pTransitionCell;
  ObjectRefHandle hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
};
struct BSIntrusiveRefCounted {
  unsigned uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class __declspec(novtable) IFadeDoneCallback : public BSIntrusiveRefCounted {
public:
  virtual ~IFadeDoneCallback() {}
  virtual void OnFadeComplete() = 0;
};
namespace {
class AutoDoorFadeCallback : public IFadeDoneCallback {
public:
  ObjectRefHandle href;
  explicit AutoDoorFadeCallback(const ObjectRefHandle &handle) : href(handle) {}
  virtual void OnFadeComplete();
};
} // namespace
struct RolloverData {
  ObjectRefHandle href;
  BSFixedStringCS teleName;
};
struct AutoLoadDoorRolloverEvent {
  __declspec(align(8)) unsigned char storage[sizeof(RolloverData)];
  bool engaged;
  AutoLoadDoorRolloverEvent() : engaged(false) {}
  AutoLoadDoorRolloverEvent(const RolloverData &rhs) : engaged(false) {
    new (storage) RolloverData(rhs);
    engaged = true;
  }
  ~AutoLoadDoorRolloverEvent() {
    if (engaged)
      reinterpret_cast<RolloverData *>(storage)->~RolloverData();
  }
};
struct GlobalEvents {
  char header[16];
  char sources;
};
struct RolloverSource {
  char header[16];
  char source;
};
extern RolloverSource *DAT_1458e3c58;
extern RolloverSource DAT_1458e3cd0;
extern GlobalEvents *DAT_1458cec18;
extern UI *DAT_1458d0898;
extern BSInputEnableManager *DAT_1458d0780;
extern PlayerCharacter *DAT_145aa4388;
extern const char *DAT_143732098;
extern float DAT_1436e4a28;
extern bool FUN_140024370(const PlayerCharacter *) throw();
extern void FUN_140ae1e90(const char *, const char *, bool, bool) throw();
extern int FUN_140e44ad0(const AIProcess *) throw();
extern bool FUN_141b20d70(const BSInputEnableManager *, unsigned) throw();
extern bool FUN_141b20ce0(const BSInputEnableManager *, unsigned) throw();
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *) throw();
extern ObjectRefHandle &FUN_140411410(TESObjectREFR *,
                                      ObjectRefHandle *) throw();
extern void FUN_140343840(AutoDoorFadeCallback *) throw();
extern void FUN_142043f30(UI *) throw();
extern void FUN_1412b96c0(bool, float, IFadeDoneCallback *, float) throw();
extern const BGSLocalizedString &FUN_14008b8c0(const ExtraDataList *) throw();
extern unsigned FUN_1401b2eb0(const BGSLocalizedString *) throw();
extern const BGSLocalizedString &
FUN_1400e0020(const DoorTeleportData *) throw();
extern RolloverSource *FUN_140341c70(RolloverSource *, void *) throw();
extern void FUN_140342f20(void *, const AutoLoadDoorRolloverEvent &) throw();

// src: PC_PDB_2019 0x14033dfc0
void TESObjectDOOR::AutoDoorCallback(NiAVObject *apDoor3D,
                                     unsigned auiThreshold,
                                     bool abThresholdEntered) {
  TESObjectREFR *door = TESObjectREFR::FindReferenceFor3D(apDoor3D);
  if (!door)
    return;
  door->IncRefCount();
  if (door->pObjectReference->cFormType == 32 && !(door->TestFlag(23)) &&
      !door->GetInaccessible()) {
    if (abThresholdEntered && FUN_140024370(DAT_145aa4388)) {
      FUN_140ae1e90(DAT_143732098, 0, true, true);
    } else if (DAT_145aa4388->pCurrentProcess &&
               FUN_140e44ad0(DAT_145aa4388->pCurrentProcess) != 4 &&
               (FUN_141b20d70(DAT_1458d0780, 2) ||
                !FUN_141b20ce0(DAT_1458d0780, 0x40))) {
      bool showRollover = false;
      DoorTeleportData *teleport = FUN_14047fc20(door);
      if (!auiThreshold) {
        if (abThresholdEntered)
          showRollover = !(door->pObjectReference->cFlags & 0x40);
      } else if (abThresholdEntered && auiThreshold == 1) {
        ObjectRefHandle href;
        FUN_140411410(door, &href);
        DAT_145aa4388->SetBusyActivatingTeleportDoor();
        DAT_145aa4388->DisableInputForPlayer("BusyActivatingTeleportAutoDoor",
                                             0x924);
        if (teleport && ((teleport->cFlags & 4) || (teleport->cFlags & 2))) {
          AutoDoorFadeCallback localcall(href);
          FUN_140343840(&localcall);
        } else {
          FUN_142043f30(DAT_1458d0898);
          AutoDoorFadeCallback *callback = static_cast<AutoDoorFadeCallback *>(
              ::operator new(sizeof(AutoDoorFadeCallback)));
          if (callback)
            new (callback) AutoDoorFadeCallback(href);
          FUN_1412b96c0(true, DAT_1436e4a28, callback, 0.0f);
        }
      }
      BGSLocalizedString teleName;
      if (showRollover) {
        if (teleport) {
          teleName = FUN_14008b8c0(door->spExtraList);
          if (!FUN_1401b2eb0(&teleName))
            teleName = FUN_1400e0020(teleport);
        }
        ObjectRefHandle handle;
        RolloverData rolloverData = {FUN_140411410(door, &handle),
                                     teleName.StringData};
        AutoLoadDoorRolloverEvent event(rolloverData);
        if (!DAT_1458e3c58)
          DAT_1458e3c58 =
              FUN_140341c70(&DAT_1458e3cd0, &DAT_1458cec18->sources);
        FUN_140342f20(&DAT_1458e3c58->source, event);
      } else {
        AutoLoadDoorRolloverEvent event;
        if (!DAT_1458e3c58)
          DAT_1458e3c58 =
              FUN_140341c70(&DAT_1458e3cd0, &DAT_1458cec18->sources);
        FUN_140342f20(&DAT_1458e3c58->source, event);
      }
    }
  }
  door->Release();
}
