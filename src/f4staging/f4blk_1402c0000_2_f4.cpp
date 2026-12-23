// src/f4staging/f4blk_1402c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402c2af0
namespace f4m_1402c2af0 {
class Actor;
class AIProcess;
class BGSLoadFormBuffer;
class BGSScene;
class BGSSoundOutput;
class BSExtraData;
class ExtraDataList;
class TESFile;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    unsigned int GetRefCount() const { return refCount & 0x3ff; }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};
class TESObjectREFR {
public:
    Actor* AsActor();

    bool IsDisabled() const { return static_cast<bool>((formFlags >> 11) & 1); }
    bool IsDeleted() const { return static_cast<bool>((formFlags >> 5) & 1); }

    bool IsDead(bool notEssential) const { return vtable->IsDead(this, notEssential); }
    bool SetDialoguewithPlayer(bool start, bool force, TESTopicInfo* info) {
        return vtable->SetDialoguewithPlayer(this, start, force, info);
    }

    void Speak(TESTopic* topic, BGSSoundOutput* soundOutput);

    struct VirtualFunctions {
        uintptr_t beforeDialogue[0x290 / sizeof(void*)];
        bool (*SetDialoguewithPlayer)(TESObjectREFR*, bool, bool, TESTopicInfo*);
        uintptr_t beforeIsDead[(0x600 - 0x298) / sizeof(void*)];
        bool (*IsDead)(const TESObjectREFR*, bool);
    };

    const VirtualFunctions* vtable;
    char formPrefix[8];
    unsigned int formFlags;
    char formIDAndFile[6];
    uint8_t formType;
    char formSuffix[5];
    BSHandleRefObject handleRef;
    char referenceData[0xd0];
    ExtraDataList* extraList;
};

struct SmartPtr_14000ac90 {
    SmartPtr_14000ac90() : ptr(nullptr) {}
    TESObjectREFR* ptr;
};

class ResolvedReference {
public:
    explicit ResolvedReference(TESObjectREFR& reference) : reference(&reference) {}
    ~ResolvedReference() { reference->handleRef.DecRefCount(); }
    void Restore(const SmartPtr_14000ac90& owner) { reference = owner.ptr; }

private:
    TESObjectREFR* reference;
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& ref);

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    explicit BSPointerHandle(unsigned int value) { handle.value = value; }

    unsigned int GetValue() const { return handle.value; }
    TESObjectREFR* AcquireReference() const {
        SmartPtr_14000ac90 ref;
        ResolveHandle_14000ac90(&handle.value, ref);
        return ref.ptr;
    }

    SmartPtr_14000ac90 ResolveReference() const {
        SmartPtr_14000ac90 ref;
        ResolveHandle_14000ac90(&handle.value, ref);
        return ref;
    }

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* ref);
};

extern unsigned int DAT_1438cce04;

class Actor : public TESObjectREFR {
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
    BSPointerHandle<Actor> GetHandle() {
        if (!handleRef.GetRefCount())
            return BSPointerHandle<Actor>(DAT_1438cce04);
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    char actorData[0x1f8];
    AIProcess* currentProcess;
    char dialogueData[0x74];
    BSPointerHandle<Actor> dialogueHeadTrackTarget;
};

inline Actor* TESObjectREFR::AsActor() {
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

class AIProcess {
public:
    void SetTalkingtoPC(bool talking);
    void SetSoundOutPutModel(BGSSoundOutput* soundOutput);
    void SetScriptHeadTrackTarget(Actor* speaker, TESObjectREFR* target);
    void ClearScriptHeadTrackTarget(Actor* speaker);
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aliasID) const;
};

bool FUN_1402c21f0(const BGSScene* scene);

class BGSScene {
public:
    bool SuppressesPlayerDialogue() const { return static_cast<bool>((sceneState >> 9) & 1); }
    bool HasPlayerDialogueFlag() const { return static_cast<bool>((sceneFlags >> 5) & 1); }

    char scenePrefix[0x28];
    unsigned int sceneState;
    char sceneData[0x7c];
    TESQuest* owningQuest;
    BGSScene* parentScene;
    unsigned int sceneFlags;
    char dialogueState[0x24];
    bool dialogueReady;
};

class MenuTopicManager {
public:
    bool GetSpeakerAsActor(Actor*& speaker);
    void SetSpeaker(TESObjectREFR* speaker);
    bool Initialize(TESObjectREFR* speaker, bool startDialogue, TESTopicInfo* info, bool force);

    char dialogueData[0x4c];
    bool inDialogue;
};

extern MenuTopicManager* DAT_1458ceb30;
extern Actor* DAT_1459d6fd0;
extern Actor* DAT_145aa4388;
extern BSPointerHandle<Actor> DAT_145aa4390;
void FUN_140ca3100(MenuTopicManager* manager);
void FUN_140ca30f0(MenuTopicManager* manager);
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* extras);

namespace BSRandom {
int Int(int low, int high);
}

class CombatFormulas {
public:
    static float GetRandomBetween(float low, float high);
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);
    virtual void FUN_1402c1150();
    virtual void FUN_140597750();
    virtual void Copy(const BGSSceneAction& action);
    virtual bool FUN_140597790();
    virtual bool ShouldFaceTarget(BGSScene* scene);
    virtual void FUN_1402c2ae0();
    virtual void FUN_1402c2140();
    virtual void FUN_1405977b0();
    virtual void FUN_1402c36c0();
    virtual void FUN_1402c36d0();
    virtual void FUN_1402c36e0();
    virtual void InitLoadGame(BGSScene* scene, BGSLoadFormBuffer* buffer);
    virtual void ResetActionData(BGSScene* scene);
    virtual void FUN_1402c2600();
    virtual float GetActionPercentDone(const BGSScene* scene);
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);

    unsigned int actorID;
    unsigned int actionID;
    unsigned int flags;
    struct {
        unsigned char running : 1;
    } state;

    bool SkipsStart() const { return static_cast<bool>((flags >> 14) & 1); }
    bool TracksPlayer() const { return static_cast<bool>((flags >> 17) & 1); }
    bool UpdatesSpeaker() const { return static_cast<bool>((~(flags >> 21)) & 1); }
};

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    char topicData[0x48];
    BGSSoundOutput* soundOutput;
    struct {
        BSTArrayHeapAllocator storage;
        BSTArrayBase base;

        unsigned int operator[](unsigned int index) const {
            return static_cast<const unsigned int*>(storage.data)[index];
        }
    } headTrackAliases;
    unsigned int headTrackIndex;
    float headTrackTime;
};

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
    virtual void StartAction(BGSScene* scene);
    virtual void EndAction(BGSScene* scene);
    TESTopic* GetCurrentTopic(BGSScene* scene) const;

    TESTopic* currentTopic;
};

// src: exact symbol and dialogue action vtable
void BGSSceneActionNPCResponseDialogue::StartAction(BGSScene* scene) {
    const bool skipStart = SkipsStart();
    state.running = true;
    if (skipStart)
        return;

    FUN_140ca3100(DAT_1458ceb30);
    FUN_140ca30f0(DAT_1458ceb30);
    TESQuest* quest = scene->owningQuest;
    const SmartPtr_14000ac90 speaker = quest->GetAliasedRef(actorID).ResolveReference();
    if (TESObjectREFR* speakerRef = speaker.ptr) {
        ResolvedReference speakerLease(*speakerRef);
        Actor* actor = speakerRef->AsActor();
        if (!speakerRef->IsDead(true) && !speakerRef->IsDisabled() && !speakerRef->IsDeleted()) {
            if (actor) {
                if (actor->GetCommandingActor().GetValue() == DAT_1438cce04) {
                    AIProcess* process = actor->currentProcess;
                    if (!actor->IsDead(true) && !actor->IsDisabled() && !actor->IsDeleted() &&
                        actor->currentProcess && actor != DAT_1459d6fd0) {
                        Actor* menuSpeaker = nullptr;
                        DAT_1458ceb30->GetSpeakerAsActor(menuSpeaker);
                        const bool dialogueScene =
                            scene->parentScene ? FUN_1402c21f0(scene->parentScene) : scene->HasPlayerDialogueFlag();
                        if (dialogueScene && !scene->SuppressesPlayerDialogue() && !DAT_1458ceb30->inDialogue) {
                            actor->SetDialoguewithPlayer(true, false, nullptr);
                        }
                        if (UpdatesSpeaker() && menuSpeaker != actor) {
                            if (actor->currentProcess)
                                actor->currentProcess->SetTalkingtoPC(true);
                            DAT_1458ceb30->SetSpeaker(speakerRef);
                        }
                    } else {
                        EndAction(scene);
                    }

                    if (soundOutput)
                        process->SetSoundOutPutModel(soundOutput);
                    if (TracksPlayer()) {
                        process->SetScriptHeadTrackTarget(actor, DAT_145aa4388);
                        actor->dialogueHeadTrackTarget = DAT_145aa4390;
                        if (!DAT_1458ceb30->inDialogue &&
                            (scene->parentScene ? FUN_1402c21f0(scene->parentScene) : scene->HasPlayerDialogueFlag()))
                            actor->SetDialoguewithPlayer(true, false, nullptr);
                        if (!ShouldFaceTarget(scene))
                            scene->dialogueReady = true;
                    } else {
                        if (headTrackAliases.base.size) {
                            headTrackIndex = BSRandom::Int(0, headTrackAliases.base.size);
                            const unsigned int alias = headTrackAliases[headTrackIndex];
                            if (TESObjectREFR* targetRef = quest->GetAliasedRef(alias).AcquireReference()) {
                                {
                                    ResolvedReference target(*targetRef);
                                    process->SetScriptHeadTrackTarget(actor, targetRef);
                                    Actor* targetActor = targetRef->AsActor();
                                    if (targetActor)
                                        actor->dialogueHeadTrackTarget = targetActor->GetHandle();
                                    headTrackTime = CombatFormulas::GetRandomBetween(2.0f, 10.0f);
                                    if (!ShouldFaceTarget(scene))
                                        scene->dialogueReady = true;
                                }
                                speakerLease.Restore(speaker);
                            } else {
                                process->ClearScriptHeadTrackTarget(actor);
                                if (!ShouldFaceTarget(scene))
                                    scene->dialogueReady = false;
                            }
                        } else {
                            process->ClearScriptHeadTrackTarget(actor);
                            if (!ShouldFaceTarget(scene))
                                scene->dialogueReady = false;
                        }
                    }
                } else {
                    EndAction(scene);
                }
            } else {
                MenuTopicManager* manager = DAT_1458ceb30;
                if (!manager->inDialogue &&
                    (scene->parentScene ? FUN_1402c21f0(scene->parentScene) : scene->HasPlayerDialogueFlag()))
                    manager->Initialize(speakerRef, true, nullptr, false);
                currentTopic = GetCurrentTopic(scene);
                if (currentTopic)
                    speakerRef->Speak(currentTopic, soundOutput);
                if (!GetSayToTopicInfoExtraData(speakerRef->extraList))
                    EndAction(scene);
                if (UpdatesSpeaker())
                    DAT_1458ceb30->SetSpeaker(speakerRef);
            }
        } else {
            EndAction(scene);
        }
    } else {
        EndAction(scene);
    }
}
}   // namespace f4m_1402c2af0

// @f4 0x1402c2fd0
namespace f4m_1402c2fd0 {
class AIProcess;
class Actor;
class BGSScene;
class BGSSceneActionNPCResponseDialogue;
class TESFurniture;
class TESTopicInfo;
class ExtraDataList;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

extern unsigned DAT_1438cce04;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->value = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T> class NiPointer;
extern bool FUN_140315130(TESFurniture const *self);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern bool FUN_140da8850(Actor const *self);
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const;
  ObjectHandle FUN_140e75370() const;
  void ClearScriptHeadTrackTarget(Actor *apForActor);
  void SetSpeakingTopic(TESTopic *apTopic);
};
struct BSExtraData;
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
};
class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 1023))
      DeleteThis();
  }
};
struct RefMethods {
  void *formMethods[78];
  bool (*IsTalking)(const TESObjectREFR *);
  void *speechState[2];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[94];
  bool (*IsDead)(const TESObjectREFR *, bool);
  void *actorMethods[56];
  void (*ExitFurniture)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESFurniture *pObjectReference;
  char referenceTail[0x100 - 0xe8];
  ExtraDataList *spExtraList;
  RefMethods *methods() const {
    return *reinterpret_cast<RefMethods *const *>(this);
  }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const {
    return methods()->IsDead(this, abNotEssential);
  }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processData[0x37c - 0x308];
  ObjectHandle hScriptHeadTrackTarget;
  char visibilityData[0x484 - 0x380];
  unsigned nVisFlags;
};
inline Actor *TESObjectREFR::AsActor() {
  return formType == 65 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x488];
  int conversationState;
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class TESTopic {
public:
  char header[0x32];
  unsigned short subtype;
};
extern bool FUN_1402c21f0(BGSScene const *);
class BGSScene {
public:
  char header[40];
  unsigned m_uFlags;
  char sceneData[0xa8 - 44];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  char state[0xe0 - 0xbc];
  bool bFaceTarget;
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return FUN_1402c21f0(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
};
extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern float DAT_145b5b6d0;
class BGSSceneAction {
public:
  bool FlagClear(unsigned bit) const { return ((~(iFlags >> bit)) & 1) != 0; }
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x68 - 0x20];
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const {
      return static_cast<unsigned *>(data)[i];
    }
  } iHeadTrackTargetA;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  TESTopic *pCurrentTopic;
};
class BGSSceneActionNPCResponseDialogue
    : public BGSSceneActionConversationBase {
public:
  virtual void UpdateAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene) const;
};
class TESTopicInfo {
public:
  char infoData[0x20];
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  char responseData[0x3a];
  bool bUseEmotionAnim;
};
class DialogueItem {
public:
  char itemData[0x18];
  TESTopicInfo *pTopicInfo;
  TESTopic *pTopic;
  DialogueResponse *GetCurrentResponse() const;
  bool QOnLastResponse() const;
  bool NextResponse();
};
class ModelLoader;
class PlayerCamera;
class ExtraSayToTopicInfo {
public:
  char extraData[0x51];
  bool bVoicePaused;
};
extern ModelLoader *DAT_1458cee90;
extern PlayerCamera *DAT_1458ceb28;
extern const char *DAT_143730eb0;
extern class ExtraSayToTopicInfo *FUN_14008f5c0(ExtraDataList const *self);
extern class DialogueItem *FUN_140e3ab30(AIProcess *self);
extern void FUN_140e398e0(AIProcess *self, float afTimer);
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern bool FUN_140db62f0(Actor *self, class TESObjectREFR const &arRef,
                          bool abCheckLineOfSight);
extern bool FUN_140db9930(Actor *self);
extern bool FUN_140d73430(Actor const *self, class TESObjectREFR *apTarget);
extern bool FUN_1400e4680(ModelLoader const *self,
                          class TESObjectREFR const *apRef);
extern class TESTopicInfo *FUN_140eb8c00(PlayerCharacter const *self);
extern int FUN_140621cb0(TESTopicInfo const *self);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern class TESTopicInfo *
FUN_1402c3880(BGSSceneActionNPCResponseDialogue const *self,
              class BGSScene *apParentScene);
extern bool FUN_140e2aaa0(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip);
extern void FUN_140ca30f0(MenuTopicManager *self);
extern void FUN_140ca3100(MenuTopicManager *self);
extern void FUN_14058e5b0(BGSScene *self, unsigned int aiValue);
extern void FUN_1402c2610(BGSScene *self, class TESObjectREFR *apRef);
extern bool FUN_140e3b300(AIProcess const *self);
extern void FUN_1402c1420(BGSSceneActionConversationBase *self,
                          class BGSScene *apParentScene, class Actor *apActor);

// src: PC_PDB_2019 0x1402c2fd0
void BGSSceneActionNPCResponseDialogue::EndAction(BGSScene *apParentScene) {
  if (!QFaceHeadTrackTarget(apParentScene))
    apParentScene->bFaceTarget = false;
  NiPointer<TESObjectREFR> spref(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    Actor *actor = spref.ptr->AsActor();
    if (!actor) {
      if (bActionComplete) {
        ExtraSayToTopicInfo *extra = FUN_14008f5c0(spref.ptr->spExtraList);
        if (extra) {
          extra->bVoicePaused = true;
          spref.ptr->methods()->UpdateSayTo(spref.ptr, false);
        }
      }
    } else if (actor->pCurrentProcess) {
      DialogueItem *greet = FUN_140e3ab30(actor->pCurrentProcess);
      if (greet) {
        DialogueResponse *response = greet->GetCurrentResponse();
        if (response && response->bUseEmotionAnim)
          actor->methods()->StopCurrentDialogue(actor, false);
        else if (greet->QOnLastResponse()) {
          TESTopicInfo *info = greet->pTopicInfo;
          if (info == GetCurrentTopicInfo(apParentScene))
            greet->NextResponse();
        }
      }
      if (TestFlag(12)) {
        actor->pCurrentProcess->ClearScriptHeadTrackTarget(actor);
        actor->hScriptHeadTrackTarget = ObjectHandle();
      }
      actor->pCurrentProcess->SetSpeakingTopic(0);
    }
  }
  if (!TestFlag(13) && !QIsLooping())
    bActionComplete = true;
  bActive = false;
  iFlags &= ~0x6000u;
  FUN_140ca3100(DAT_1458ceb30);
}
}   // namespace f4m_1402c2fd0
