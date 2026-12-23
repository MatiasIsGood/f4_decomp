// src/f4staging/f4blk_140e50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e51c30
namespace f4m_140e51c30 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  char referenceData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  static void DialogueConversationCallBack(void *, bool) throw();
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - sizeof(Actor)];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
};
extern PlayerCharacter *DAT_145aa4388;

class TESTopicInfo;
class DialogueResponse;
class DialogueItem {
public:
  char responseData[0x3c];
  bool bEndResponse;
  DialogueResponse *GetCurrentResponse() const throw();
  bool FirstResponse() throw();
};
class TESTopic : public TESForm {
public:
  DialogueItem *CreateDialogueItem(TESObjectREFR *, TESObjectREFR *,
                                   TESTopicInfo *, TESTopic *,
                                   BSSimpleList<DialogueItem *> *) throw();
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsReady() const throw();
};
extern unsigned FUN_141ac81f0(const BSSoundHandle *) throw();
extern BSSoundHandle DAT_143841aa8;
class LipSynchAnim;
struct LipSynchEntry {
  char resourceData[12];
  volatile unsigned state;
  bool IsLoading() const {
    unsigned status = state & 0x70000000;
    return status == 0x10000000 || status == 0x20000000;
  }
};
struct HighProcessData {
  char processState[0x308];
  struct Greetings : BSTArrayHeapAllocator, BSTArrayBase {
  } QueueofGreetingsArray;
  char soundData[0x3cc - 0x320];
  BSSoundHandle SoundHandle[2];
  char dialogueData[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  ObjectRefHandle hDialogTarget;
  char resourceData[0x4a0 - 0x444];
  LipSynchEntry *hLipSynchAnim;
  char animationState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetingState[0x579 - 0x56d];
  bool bStop;
  char dialogueFlags[0x584 - 0x57a];
  bool bIsDoingSayTo;
  char sceneFlags[0x596 - 0x585];
  bool bpCapLineFired;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  class MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  const LipSynchAnim *GetLipAnim() const throw();
  bool GetLipFileFailed() const throw();
  void PlayQueuedGreeting(Actor *) throw();
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  void ProcessResponse(DialogueItem *, Actor *, Actor *) throw();

public:
  void CleanUpGreetingInfo() throw();
  bool SoundReady() const {
    const BSSoundHandle &sound = pHigh ? pHigh->SoundHandle[0] : DAT_143841aa8;
    return !static_cast<unsigned char>(FUN_141ac81f0(&sound)) ||
           sound.IsReady();
  }
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool) throw();
};
extern void FUN_14047f6e0(TESObjectREFR *, TESTopic *) throw();
extern void FUN_140094c80(ExtraDataList *) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {

  unsigned previous;
  explicit MemoryContextScope(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140e51c30
bool AIProcess::ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic,
                                  TESTopicInfo *apGreetTopicInfo, bool,
                                  bool abStop, bool,
                                  bool abSayCallBack) throw() {
  MemoryContextScope context(0x72);
  bool result = true;
  pHigh->bStop = abStop;
  if (abSayCallBack)
    pHigh->bIsDoingSayTo = true;
  NiPointer<TESObjectREFR> spactortarget;
  typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
  Handles::GetSmartPointer(ObjectRefHandle(apActor->hDialogueItemTarget),
                           spactortarget);
  if (abSayCallBack)
    pHigh->bProcessGreetSayTo = true;
  Actor *target = 0;
  if ((apGreetTopic || apGreetTopicInfo) && pHigh)
    pHigh->bpCapLineFired = true;
  if (!spactortarget)
    Handles::GetSmartPointer(ObjectRefHandle(pHigh->hDialogTarget),
                             spactortarget);
  if (spactortarget.ptr == DAT_145aa4388)
    DAT_145aa4388->bGreetingPlayer = true;
  if ((!pHigh || !pHigh->hLipSynchAnim || !pHigh->hLipSynchAnim->IsLoading()) &&
      SoundReady() && pHigh && pHigh->bpCapLineFired) {
    if (!apActor->IsTalking()) {
      if (apGreetTopic || GetLipAnim() || GetLipFileFailed() ||
          (pHigh->pGreetTopic && pHigh->pGreetTopic->GetCurrentResponse() &&
           !pHigh->pGreetTopic->bEndResponse)) {
        if (spactortarget)
          target = spactortarget->cFormType == 0x41
                       ? static_cast<Actor *>(spactortarget.ptr)
                       : 0;
        DialogueItem *voice;
        if (apGreetTopic) {
          voice = apGreetTopic->CreateDialogueItem(apActor, spactortarget.ptr,
                                                   apGreetTopicInfo, 0, 0);
          if (voice)
            voice->FirstResponse();
        } else {
          voice = pHigh->pGreetTopic;
        }
        if (voice) {
          ProcessResponse(voice, apActor, target);
        } else {
          result = false;
          if (abSayCallBack) {
            FUN_14047f6e0(apActor, 0);
            FUN_140094c80(apActor->spExtraList);
            if (pHigh)
              pHigh->bIsDoingSayTo = false;
            CleanUpGreetingInfo();
          } else {
            Actor::DialogueConversationCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          }
        }
      } else if (pHigh->pGreetTopic &&
                 pHigh->pGreetTopic->GetCurrentResponse() &&
                 !pHigh->pGreetTopic->bEndResponse) {
        ProcessGreet(apActor, 0, 0, false, false, false, false);
      } else if (pHigh->QueueofGreetingsArray.size > 0) {
        PlayQueuedGreeting(apActor);
      }
    }
  } else {
    result = true;
  }
  return result;
}
}   // namespace f4m_140e51c30
