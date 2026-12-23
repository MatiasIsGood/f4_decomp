// src/f4staging/f4blk_140eb0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140eb8c50
namespace f4m_140eb8c50 {
class AIProcess;
class Actor;
class BGSScene;
class ExtraDataList;
class MovementControllerNPC;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &other) throw() { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
};

class ExtraSayToTopicInfo {
public:
  char data[0x51];
  bool bVoicePaused;
};

extern void FUN_140e3ab70(AIProcess *self) throw();
extern ExtraSayToTopicInfo *FUN_14008f5c0(ExtraDataList const *self) throw();
extern bool FUN_14124bff0(PlayerCamera *self) throw();
extern const BSTSmartPointer<MovementControllerNPC> &FUN_140dadbf0(Actor const *self) throw();
extern bool FUN_140f28da0(MovementControllerNPC const *self) throw();
extern void FUN_140ea2360(PlayerCharacter *self, TESObjectREFR *apRef, bool abForce) throw();
extern bool FUN_140ea3060(PlayerCharacter *self, bool abForceResume, bool abPlayerIsSpeaker) throw();

class BGSScene {
public:
  void SetInputActionsScene() throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};

struct RefMethods {
  void *formMethods[78];
  bool (*IsTalking)(const TESObjectREFR *);
  void *referenceMethods[92 - 79];
  BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  void *sceneMethods[98 - 93];
  void (*StopCurrentDialogue)(Actor *);
  void *actorMethods[142 - 99];
  bool (*IsInDialogueWithPlayer)(const Actor *);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *spExtraList;
  RefMethods *methods() const { return *reinterpret_cast<RefMethods *const *>(this); }
  bool IsTalking() const throw() { return methods()->IsTalking(this); }
  BGSScene *GetCurrentScene() const throw() { return methods()->GetCurrentScene(this); }
  void StopCurrentDialogue() throw();
  bool IsInDialogueWithPlayer() const throw();
  Actor *AsActor() throw();
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x2d0 - 0x108];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  bool TestBoolFlag(unsigned auiBit) const throw() { return ((m_uFlags >> auiBit) & 1) != 0; }
  const BSTSmartPointer<MovementControllerNPC> &QMovementControllerNPC() const throw() { return FUN_140dadbf0(this); }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

inline Actor *TESObjectREFR::AsActor() throw() { return formType == 0x41 ? static_cast<Actor *>(this) : 0; }
inline void TESObjectREFR::StopCurrentDialogue() throw() { methods()->StopCurrentDialogue(static_cast<Actor *>(this)); }
inline bool TESObjectREFR::IsInDialogueWithPlayer() const throw() { return methods()->IsInDialogueWithPlayer(static_cast<const Actor *>(this)); }

enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};

class MenuTopicManager {
public:
  char data[0x14];
  ObjectRefHandle hSpeaker;
  char state[0x56 - 0x18];
  bool bDialogueCameraActive;
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x308];
  SCENE_ACTION_PLAYER_RESPONSE_TYPE eLastDialogueInput;
  char playerTail[0xe01 - 0xd40];
  unsigned char cPlayerFlags;

  void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput);
};

extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCamera *DAT_1458ceb28;
extern PlayerCharacter *DAT_145aa4388;
extern bool DAT_143796150;

// src: PC_PDB_2019 0x140eb8c50
void PlayerCharacter::SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput) {
  if (aeInput != 4) {
    NiPointer<TESObjectREFR> spspeaker;
    ObjectRefHandle hSpeaker(DAT_1458ceb30->hSpeaker);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spspeaker);
    if (spspeaker.ptr) {
      Actor *pActor = spspeaker.ptr->AsActor();
      if (pActor)
        pActor->m_uFlags |= 0x1000;
      if (spspeaker.ptr->IsTalking()) {
        if (pActor) {
          FUN_140e3ab70(pActor->pCurrentProcess);
          pActor->StopCurrentDialogue();
        } else {
          ExtraSayToTopicInfo *pSayTo = FUN_14008f5c0(spspeaker.ptr->spExtraList);
          if (pSayTo)
            pSayTo->bVoicePaused = true;
        }
      }
      if (DAT_145aa4388->IsInDialogueWithPlayer() && !FUN_14124bff0(DAT_1458ceb28) &&
          DAT_145aa4388->QMovementControllerNPC().ptr &&
          FUN_140f28da0(DAT_145aa4388->QMovementControllerNPC().ptr))
        FUN_140ea2360(DAT_145aa4388, spspeaker.ptr, true);
    }
    if (DAT_143796150) {
      DAT_1458ceb30->bDialogueCameraActive = true;
      cPlayerFlags |= 0x40;
      FUN_140ea3060(this, true, true);
    }
  }
  eLastDialogueInput = aeInput;
  if (TestBoolFlag(3))
    GetCurrentScene()->SetInputActionsScene();
}
}   // namespace f4m_140eb8c50
