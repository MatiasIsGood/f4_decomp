// src/f4staging/f4blk_1402c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "ActorValue.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"

// @f4 0x1402c4550
namespace f4m_1402c4550 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSScene;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void IncRefCount() { kHandleRefObject.IncRefCount(); }
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (CHARISMA_CHALLENGE_DIFFICULTY)
enum CHARISMA_CHALLENGE_DIFFICULTY
{
    CHARISMA_CHALLENGE_NONE = 0
};

// src: PC_PDB_2019 (SCENE_ACTION_PLAYER_RESPONSE_TYPE: the four player responses)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SCENE_ACTION_PLAYER_RESPONSE_COUNT = 4
};

// src: PC_PDB_2019 (TESTopicInfo::GetChallengeLevel)
class TESTopicInfo
{
public:
    __declspec(noalias) CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const throw();
};

// src: PC_PDB_2019 (MenuTopicManager: the speaker's handle at 0x14)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue() throw();

    char cData[0x14];
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x14: speaker
};

extern MenuTopicManager* DAT_1458ceb30;   // the menu topic manager singleton

namespace TESObjectREFR_Events
{
    void SendOnSpeechChallengeAvailable(const NiPointer<TESObjectREFR>& arspActor) throw();
}

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr) throw();   // looks a reference up from its handle

// src: PC_PDB_2019 (BGSSceneActionPlayerDialogue, 232 bytes)
class BGSSceneActionPlayerDialogue
{
public:
    __declspec(noalias) TESTopicInfo* GetCurrentTopicInfo(BGSScene* apScene, TESObjectREFR* apSpeaker, SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const throw();
    void SendHasSpeechChallenge(BGSScene* apParentScene);
};

// Sends the speech challenge event when any of the player's responses is a challenge.
// src: PC_PDB_2019 0x1402c4550
void BGSSceneActionPlayerDialogue::SendHasSpeechChallenge(BGSScene* apParentScene)
{
    BSPointerHandle<TESObjectREFR> hSpeaker = DAT_1458ceb30->hSpeaker;
    NiPointer<TESObjectREFR> spSpeaker;
    FUN_14000ac90(hSpeaker, spSpeaker);
    for (unsigned char i = 0; i < SCENE_ACTION_PLAYER_RESPONSE_COUNT; ++i)
    {
        TESTopicInfo* pInfo = GetCurrentTopicInfo(apParentScene, spSpeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
        if (pInfo && pInfo->GetChallengeLevel() != CHARISMA_CHALLENGE_NONE)
        {
            NiPointer<TESObjectREFR> spActor(DAT_1458ceb30->GetActorIsInDialogue());
            TESObjectREFR_Events::SendOnSpeechChallengeAvailable(spActor);
            break;
        }
    }
}
}   // namespace f4m_1402c4550

// @f4 0x1402c4d80
namespace f4m_1402c4d80 {
class TESObjectREFR;
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ExtraDataList;
class AIProcess;
class Actor;
class TESTopic;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
struct RefMethods {
  void *formMethods[81];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
};
inline RefMethods *Methods(TESObjectREFR *apRef) {
  return *reinterpret_cast<RefMethods **>(apRef);
}
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xe00 - 0x308];
  unsigned char playerFlags;
};
class ExtraSayToTopicInfo {
public:
  char data[0x51];
  bool bEndSceneAction;
};
class DialogueResponse {
public:
  char data[0x3a];
  bool bUseEmotion;
};
class DialogueItem;
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
class TESQuest {
public:
  BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aiAliasID) const throw();
};
class BGSScene {
public:
  char header[0xa8];
  TESQuest *pParentQuest;
  char state[0xe0 - 0xb0];
  bool bFaceTarget;
};
extern ExtraSayToTopicInfo *FUN_14008f5c0(ExtraDataList const *self) throw();
extern DialogueItem *FUN_140e3ab30(AIProcess *self) throw();
extern DialogueResponse *FUN_140ca0c20(DialogueItem const *self) throw();
extern void FUN_140e2b7b0(AIProcess *self, TESTopic *apTopic) throw();
extern void FUN_140e45500(AIProcess *self, Actor *apForActor) throw();
extern void FUN_140e455d0(AIProcess *self, Actor *apForActor,
                          bool abHoldDefault) throw();
extern void FUN_140e45380(AIProcess *self, Actor *apForActor,
                          TESObjectREFR *apRef) throw();
extern void FUN_140ca3100(MenuTopicManager *self) throw();
extern PlayerCharacter *DAT_145aa4388;
extern MenuTopicManager *DAT_1458ceb30;
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x90 - 0x20];
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
  virtual void EndAction(BGSScene *apParentScene);
  unsigned iDialogueTarget;
  TESTopic *pNPCResponseTopicsA[4];
  void *pNPCResponseSubtypeKeywordsA[4];
  TESTopic *pTopic;
  int ePlayerInput;
};
// src: PC_PDB_2019 0x1402c4d80
void BGSSceneActionPlayerDialogue::EndAction(BGSScene *apParentScene) {
  if (!QFaceHeadTrackTarget(apParentScene))
    apParentScene->bFaceTarget = false;
  BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spspeaker) {
    if (!spspeaker->AsActor() && bActionComplete) {
      ExtraSayToTopicInfo *psayTo = FUN_14008f5c0(spspeaker->spExtraList);
      if (psayTo) {
        psayTo->bEndSceneAction = true;
        Methods(spspeaker)->UpdateSayTo(spspeaker, false);
      }
    } else {
      Actor *pactor = spspeaker->AsActor();
      if (pactor && pactor->pCurrentProcess) {
        DialogueItem *pitem = FUN_140e3ab30(pactor->pCurrentProcess);
        if (pitem) {
          DialogueResponse *presponse = FUN_140ca0c20(pitem);
          if (presponse && presponse->bUseEmotion)
            Methods(pactor)->StopCurrentDialogue(pactor, false);
        }
      }
    }
  }
  DAT_145aa4388->playerFlags &= ~0x20;
  FUN_140e2b7b0(DAT_145aa4388->pCurrentProcess, 0);
  FUN_140e45500(DAT_145aa4388->pCurrentProcess, DAT_145aa4388);
  FUN_140e455d0(DAT_145aa4388->pCurrentProcess, DAT_145aa4388, false);
  BSPointerHandleSmartPointer<TESObjectREFR> spref(DAT_1458ceb30->hSpeaker);
  if (spref)
    FUN_140e45380(DAT_145aa4388->pCurrentProcess, DAT_145aa4388, spref);
  if (!QIsLooping())
    bActionComplete = true;
  bActive = false;
  iFlags &= ~0x6004000u;
  ePlayerInput = 4;
  FUN_140ca3100(DAT_1458ceb30);
}
}   // namespace f4m_1402c4d80

// @f4 0x1402c4f80
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace f4m_1402c4f80 {
class BGSScene;
class BGSSoundOutput;
class BSFixedString;
class ExtraSayToTopicInfo;
class ModelLoader;
class NiAVObject;
class PlayerCamera;
class TESTopic;
class UI;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle &aHandle) {
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(aHandle, spResult);
    return spResult;
}

// The virtual slots identify the reference methods. Both handle calls receive an implicit result pointer.
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)
struct RefrVirt {
    VPAD10(0) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD10(5) VPAD10(6)
    VPAD(70) VPAD(71) VPAD(72) VPAD(73) VPAD(74) VPAD(75) VPAD(76) VPAD(77)
    virtual bool IsTalking() const; // slot 78 (+0x270)
    VPAD(79) VPAD10(8) VPAD(90) VPAD(91)
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    virtual void SetCurrentScene(BGSScene* apScene); // slot 93 (+0x2e8)
    VPAD(94) VPAD(95) VPAD(96)
    virtual void StopCurrentDialogue(bool abForce); // slot 97 (+0x308)
    VPAD(98) VPAD(99) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13)
    virtual NiAVObject* Get3D() const; // slot 140 (+0x460)
    VPAD(141) VPAD(142) VPAD(143) VPAD(144) VPAD(145) VPAD(146) VPAD(147) VPAD(148) VPAD(149)
    VPAD10(15) VPAD10(16) VPAD10(17) VPAD10(18) VPAD(190) VPAD(191)
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
    bool IsInScene(const BGSScene* apScene) const { return apScene == GetCurrentScene(); }
    ObjectRefHandle FUN_140411410(); // TESObjectREFR::GetHandle
    ActorHandle FUN_140d89690(); // Actor::GetActorHandle
};
#undef VPAD10
#undef VPAD
inline RefrVirt *V(const TESObjectREFR *apRef) {
    return reinterpret_cast<RefrVirt *>(const_cast<TESObjectREFR *>(apRef));
}
inline bool TestBit(unsigned int auiFlags, unsigned int auiBit) {
    return (auiFlags >> auiBit) & 1;
}
inline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

inline ObjectRefHandle AsRefHandle(const ActorHandle &handle) {
    ObjectRefHandle ref;
    ref.iBits = handle.iBits;
    return ref;
}
inline const ActorValueInfo &Charisma() {
    return *ActorValue::QInstance().pCHARISMA;
}
class PlayerCharacter : public Actor {
  public:
    unsigned char pad_0490[0xe01 - 0x490];
    bool bUpdateAutoAimActor : 1; // 0xe01
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
};

class TESQuest {
  public:
    ObjectRefHandle GetAliasedRef(unsigned int aiAliasID) const;
};
struct DIALOGUE_DATA {
    char cFlags;
    char type;
    unsigned short iSubtype;
};
class TESTopic : public TESForm {
  public:
    char pad_0020[0x10];
    DIALOGUE_DATA m_Data; // 0x30
};
class TESTopicInfo : public TESForm {
  public:
    TESTopic *pParentTopic; // 0x20
};
class DialogueItem {
  public:
    char pad_0000[0x20];
    TESTopic *pTopic; // 0x20
};
struct ViewCasterData {
    ObjectRefHandle hActivatePickRef;    // 0x0
    ObjectRefHandle hMagnetismRef;       // 0x4
    ObjectRefHandle hTelekinesisPickRef; // 0x8
    ObjectRefHandle hDialoguePickRef;    // 0xc
    NiAVObject *pAVObject;               // 0x10
    NiAVObject *pShapeCastAVObject;      // 0x18
    unsigned int uiCollisionGroup;       // 0x20
};
class ViewCasterBase {
  public:
    ViewCasterData GetViewCasterData() const;
};
class BGSScene {
  public:
    char pad_0000[0x28];
    unsigned int m_uFlags; // 0x28 (NiTFlags<unsigned int,BGSScene>)
    char pad_002c[0xa8 - 0x2c];
    TESQuest *pParentQuest;   // 0xa8
    BGSScene *pTemplateScene; // 0xb0
    unsigned int uiFlags;     // 0xb8
    // A template scene supplies its own flags.
    __forceinline bool GetPreventPlayerExitDialogue() const {
        if (pTemplateScene)
            return (pTemplateScene->uiFlags >> 6) & 1;
        return (uiFlags >> 6) & 1;
    }
};
class MenuTopicManager {
  public:
    char pad_0000[0x14];
    ObjectRefHandle hSpeaker;     // 0x14
    ObjectRefHandle hLastSpeaker; // 0x18
    void *pInputLayer;            // 0x20
    float fReLookTimer;           // 0x28
    float fNotInMenuTimer;        // 0x2c
    char pad_0030[0x4c - 0x30];
    bool bMenuOpen;                     // 0x4c
    bool bShutMenu;                     // 0x4d
    bool bCanSkip;                      // 0x4e
    bool bShuttingDown;                 // 0x4f
    bool bMenuSlow;                     // 0x50
    bool bDoneFOV;                      // 0x51
    bool bLeaveMenuOpen;                // 0x52
    bool bShowhelpbutton;               // 0x53
    bool bNeedEnterDialogueAction;      // 0x54
    bool bAllowInput;                   // 0x55
    bool b3rdPersonCameraReady;         // 0x56
    bool bSpeechChallengeAlwaysSucceed; // 0x57
    bool bSpeechChallengeAlwaysFail;    // 0x58
    ObjectRefHandle QSpeaker() const { return hSpeaker; }
};
// The player's dialogue target, read by value (Actor::hDialogueItemTarget)
inline ObjectRefHandle QDialogueItemTarget(const Actor *apActor) {
    return apActor->hDialogueItemTarget;
}

extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCamera *DAT_1458ceb28;
extern ModelLoader *DAT_1458cee90;
extern UI *DAT_1458d0898;
extern bool DAT_1458e2ae0;
extern ViewCasterBase *DAT_1458e2b30;
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_145b5b6d0;
extern float DAT_142c4b1f0; // -1.0f: the listing reads this global, not a pooled literal
extern float DAT_14371b540; // 70.0: read before the call, so not a literal
extern const char *DAT_143730eb0;
inline UI *GetUI() {
    return DAT_1458d0898;
}
inline PlayerCharacter *GetPlayer() {
    return DAT_145aa4388;
}

extern void FUN_140ca3c30(MenuTopicManager *self, TESObjectREFR *apRef); // MenuTopicManager::SetSpeaker
extern void FUN_140e398e0(AIProcess *self, float afTimer);               // AIProcess::ModAwarePlayerTimer
extern void FUN_140ca30f0(MenuTopicManager *self);                       // MenuTopicManager::StopCamera
extern void FUN_140ca3100(MenuTopicManager *self);           // MenuTopicManager::StopCamera (second address)
extern TESObjectREFR *FUN_140ca3110(MenuTopicManager *self); // MenuTopicManager::GetActorIsInDialogue
extern const BSFixedString &FUN_14204af50();                 // InterfaceStrings::QDialogueMenu
extern bool FUN_142042160(UI *self, const BSFixedString &aMenuName); // UI::GetMenuOpen
extern void FUN_1412b9ca0();                                         // DialogueMenuUtils::OpenMenu
extern bool FUN_140ca29a0(MenuTopicManager *self, TESObjectREFR *apSpeaker, bool abForceGreet,
                          TESTopicInfo *apGreetingInfo,
                          bool abSkipSpeakGreeting); // MenuTopicManager::Initialize
extern void FUN_1402c4550(class BGSSceneActionPlayerDialogue *self,
                          BGSScene *apParentScene);                  // SendHasSpeechChallenge
extern void FUN_140e3c4a0(AIProcess *self, BGSSoundOutput *apModel); // AIProcess::SetSoundOutPutModel
extern TESTopicInfo *FUN_1402c6170(const class BGSSceneActionPlayerDialogue *self, BGSScene *apParentScene,
                                   TESObjectREFR *apTarget,
                                   int aeType);              // GetCurrentTopicInfo
extern int FUN_140621a60(const TESTopicInfo *self);          // TESTopicInfo::GetChallengeLevel
extern int FUN_140621cb0(const TESTopicInfo *self);          // TESTopicInfo::GetSuccessLevel
extern void FUN_140621d50(TESTopicInfo *self, int aueLevel); // TESTopicInfo::SetSuccessLevel
extern float FUN_14065cbf0(float afCharisma, int aeChallengeLevel,
                           TESObjectREFR *apRefTarget);                 // AiFormulas::GetSpeechChallengeChance
extern unsigned int FUN_141b12c80(unsigned int aMax);                   // BSRandom::UnsignedInt
extern void FUN_140eb8c20(PlayerCharacter *self, TESTopicInfo *apInfo); // PlayerCharacter::SetChallengeTestInfo
extern void FUN_14058e5b0(BGSScene *self, unsigned int aiValue);        // BGSScene::SetLastSpeakerID
extern void FUN_1402c2610(BGSScene *self, TESObjectREFR *apRef);        // BGSScene::SetLastTarget
extern bool FUN_1400e4680(const ModelLoader *self, const TESObjectREFR *apRef); // ModelLoader::IsReferenceQueued
// The call passes the address of the returned handle, so use a reference for the trivial handle type.
extern void FUN_140e47c50(AIProcess *self, const ActorHandle &hActor);
extern bool FUN_140e2aaa0(AIProcess *self, Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // AIProcess::ProcessGreet
extern BGSScene *FUN_140622620(const TESTopicInfo *self);                                // TESTopicInfo::GetScene
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip);  // MenuTopicManager::SetCanSkip
extern DialogueItem *FUN_140e3ab30(AIProcess *self);             // AIProcess::GetGreetingInfo
extern TESTopicInfo *FUN_140eb8c00(const PlayerCharacter *self); // PlayerCharacter::GetChallengeTestInfo
extern void FUN_140ae1e90(const char *apcMessageA, const char *apcSoundA, bool abThrottle,
                          bool abWarning);                                  // ShowHUDMessage
extern bool FUN_14124e7f0(const PlayerCamera *self, unsigned int auiState); // PlayerCamera::QCameraEquals
extern bool FUN_140db62f0(Actor *self, const TESObjectREFR &arRef, bool abCheckLineOfSight); // Actor::CanHeadTrack
extern bool FUN_140d73430(const Actor *self, TESObjectREFR *apTarget); // Actor::CalculateIsFacingActor
extern void FUN_140094c80(ExtraDataList *self);                        // ExtraDataList::RemoveSayToInfoExtra
extern void FUN_1403ef240(TESObjectREFR *self, TESTopic *apTopic,
                          BGSSoundOutput *apOutputModel);             // TESObjectREFR::Speak
extern ExtraSayToTopicInfo *FUN_14008f5c0(const ExtraDataList *self); // ExtraDataList::GetSayToExtra
extern bool FUN_140e3b300(const AIProcess *self);                     // AIProcess::GetGreetingFlag
extern float FUN_140d7a4e0(Actor *self);                              // Actor::GetPercentVoiceDone
extern bool FUN_140e35510(AIProcess *self, Actor &arActor, int aeDefaultAction, class TESIdleForm *apIdle,
                          bool abTestConditions,
                          TESObjectREFR *apTargetOverride);                        // AIProcess::SetupSpecialIdle
extern void FUN_140d93bf0(Actor *self, class TESIdleForm *apResponseListenerIdle); // Actor::PlayListenIdle
extern void FUN_140eb8c50(PlayerCharacter *self, int aeInput); // PlayerCharacter::SetLastDialogueInput
extern bool FUN_14058f6f0(BGSScene *self);                     // BGSScene::DisplayPlayerSpeechChallenge
extern void FUN_14058ed90(BGSScene *self, bool abFlag);        // BGSScene::SetPlayerWalkAway
extern void FUN_14058ee80(BGSScene *self);                     // BGSScene::StartWalkAway

class BGSSceneAction {
  public:
    bool TestFlag(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }
    virtual ~BGSSceneAction();
    virtual bool Load(class TESFile *apFile);
    virtual void InitItem(BGSScene *apParentScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction *apCopy);
    virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
    virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
    virtual void unresolved_vfunc_8();
    virtual bool QActionCanEnd() const;
    virtual void unresolved_vfunc_10();
    virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void SaveGame(class BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void Revert(class BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
    virtual void ResetActionData(BGSScene *apParentScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene *);
    virtual void StartAction(BGSScene *);
    virtual void EndAction(BGSScene *);
    virtual void UpdateAction(BGSScene *);
    unsigned int iActorID;      // 0x8
    unsigned short iStartPhase; // 0xc
    unsigned short iEndPhase;   // 0xe
    unsigned int iFlags;        // 0x10
    bool bActive : 1;           // 0x14
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30; // 0x18
};
class BGSSceneActionConversationBase : public BGSSceneAction {
  public:
    TESTopic *pResponseTopicsA[4];                  // 0x20
    class BGSKeyword *pResponseSubtypeKeywordsA[4]; // 0x40
    BGSSoundOutput *pOutputModel;                   // 0x60
    char iHeadTrackTargetA[0x18];                   // 0x68 BSTArray<unsigned int,BSTArrayHeapAllocator>
    unsigned int iHeadTargetValue;                  // 0x80
    float fHeadTrackChangeTimer;                    // 0x84
    TESTopic *pCurrentTopic;                        // 0x88
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
  public:
    virtual void UpdateAction(BGSScene *apParentScene);
    unsigned int iDialogueTarget;                      // 0x90
    TESTopic *pNPCResponseTopicsA[4];                  // 0x98
    class BGSKeyword *pNPCResponseSubtypeKeywordsA[4]; // 0xb8
    TESTopic *pTopic;                                  // 0xd8
    int ePlayerInput;                                  // 0xe0
};

inline bool VoicePercentAbove(Actor *apActor, float afPercent) {
    return FUN_140d7a4e0(apActor) > afPercent;
}
// The listener idle for the player's response (DEFAULT_OBJECT 0x55-0x58); a plain listen idle when it does not
// start.
static __forceinline void PlayResponseIdle(Actor *apActor, int aeIdle) {
    if (!FUN_140e35510(apActor->pCurrentProcess, *apActor, aeIdle, 0, true, 0))
        FUN_140d93bf0(apActor, 0);
}

// src: PC_PDB_2019 0x1402c4f80
void BGSSceneActionPlayerDialogue::UpdateAction(BGSScene *apParentScene) {
    TESQuest *pquest = apParentScene->pParentQuest;
    NiPointer<TESObjectREFR> spref = GetSmartPointer(pquest->GetAliasedRef(iActorID));
    if (spref) {
        Actor *pactor = AsActor(spref);
        NiPointer<TESObjectREFR> spspeaker = GetSmartPointer(DAT_1458ceb30->QSpeaker());
        if (spspeaker && V(spspeaker)->GetCurrentScene() == apParentScene) {
            if (spspeaker != spref) {
                FUN_140ca3c30(DAT_1458ceb30, spref);
                spspeaker = spref;
            }
            Actor *pspeakerActor = AsActor(spspeaker);
            if (!TestFlag(25)) {
                if (ePlayerInput == 4) {
                    if (!V(spspeaker)->IsTalking()) {
                        FUN_140e398e0(DAT_145aa4388->pCurrentProcess, DAT_142c4b1f0 * DAT_145b5b6d0);
                        if (DAT_1458ceb30->bCanSkip)
                            FUN_140ca30f0(DAT_1458ceb30);
                    }
                    NiPointer<TESObjectREFR> sphead = GetSmartPointer(pquest->GetAliasedRef(iDialogueTarget));
                    NiPointer<TESObjectREFR> spitem = GetSmartPointer(QDialogueItemTarget(DAT_145aa4388));
                    if (!sphead)
                        sphead = FUN_140ca3110(DAT_1458ceb30) ? FUN_140ca3110(DAT_1458ceb30) : spitem.operator->();
                    if (sphead && V(sphead)->Get3D()) {
                        if (!FUN_142042160(GetUI(), FUN_14204af50())) {
                            if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f ||
                                apParentScene->GetPreventPlayerExitDialogue()) {
                                ViewCasterData currentVCData = DAT_1458e2b30->GetViewCasterData();
                                NiPointer<TESObjectREFR> spcurrentpickref =
                                    GetSmartPointer(currentVCData.hActivatePickRef);
                                if (spref->pLoadedData && spcurrentpickref == spref) {
                                    if (DAT_1458ceb30->bMenuOpen)
                                        FUN_1412b9ca0();
                                    else
                                        FUN_140ca29a0(DAT_1458ceb30, sphead, true, 0, false);
                                }
                            }
                        }
                        if (DAT_1458ceb30->bAllowInput && !DAT_1458e2ae0) {
                            DAT_1458e2ae0 = true;
                            FUN_1402c4550(this, apParentScene);
                        } else if (DAT_1458ceb30->bCanSkip) {
                            DAT_1458ceb30->bShowhelpbutton = true;
                        }
                    }
                } else if (!V(DAT_145aa4388)->IsTalking()) {
                    if (pOutputModel)
                        FUN_140e3c4a0(DAT_145aa4388->pCurrentProcess, pOutputModel);
                    TESTopicInfo *pinfo;
                    if (pactor && pactor == DAT_1459d6fd0)
                        pinfo = FUN_1402c6170(this, apParentScene, spspeaker, 4);
                    else
                        pinfo = FUN_1402c6170(this, apParentScene, spref, 4);
                    if (pinfo) {
                        if (FUN_140621a60(pinfo)) {
                            if (FUN_140621cb0(pinfo) == -1) {
                                if (DAT_1458ceb30->bSpeechChallengeAlwaysSucceed)
                                    FUN_140621d50(pinfo, 1);
                                else if (DAT_1458ceb30->bSpeechChallengeAlwaysFail)
                                    FUN_140621d50(pinfo, 0);
                                else {
                                    float fchance = FUN_14065cbf0(GetPlayer()->GetActorValue(Charisma()),
                                                                  FUN_140621a60(pinfo), spspeaker);
                                    if (FUN_141b12c80(0xffffffff) % 100 < (unsigned int)fchance)
                                        FUN_140621d50(pinfo, 1);
                                    else
                                        FUN_140621d50(pinfo, 0);
                                }
                                FUN_140eb8c20(DAT_145aa4388, pinfo);
                            } else {
                                FUN_140eb8c20(DAT_145aa4388, pinfo);
                                DAT_145aa4388->bSpeechChallengeReward = true;
                            }
                        } else {
                            FUN_140eb8c20(DAT_145aa4388, 0);
                        }
                        pTopic = pinfo->pParentTopic;
                    }
                    AIProcess *pprocess = DAT_145aa4388->pCurrentProcess;
                    if (!QActionCanEnd()) {
                        FUN_14058e5b0(apParentScene, 0xfffffffe);
                        FUN_1402c2610(apParentScene, spspeaker);
                    }
                    if (!FUN_1400e4680(DAT_1458cee90, DAT_145aa4388) && pTopic) {
                        NiPointer<TESObjectREFR> sphead = GetSmartPointer(pquest->GetAliasedRef(iDialogueTarget));
                        if (sphead) {
                            if (AsActor(sphead))
                                FUN_140e47c50(pprocess, V(AsActor(sphead))->FUN_140d89690());
                            PlayerCharacter *player = DAT_145aa4388;
                            player->hDialogueItemTarget = V(sphead)->FUN_140411410();
                        }
                        if (pinfo && pprocess &&
                            FUN_140e2aaa0(pprocess, DAT_145aa4388, pTopic, pinfo, false, false, false, false)) {
                            pCurrentTopic = pinfo->pParentTopic;
                            iFlags |= 0x2000000;
                            if (FUN_140622620(pinfo) == apParentScene) {
                                iFlags |= 0x2000;
                                apParentScene->m_uFlags |= 0x400;
                            }
                            apParentScene->uiFlags &= ~0x400;
                            FUN_140ca2d00(DAT_1458ceb30, false);
                        } else {
                            EndAction(apParentScene);
                        }
                    }
                }
            } else if (!TestFlag(14)) {
                if (pactor && V(pactor)->IsTalking()) {
                    DialogueItem *pgreeting = FUN_140e3ab30(pactor->pCurrentProcess);
                    if (pgreeting) {
                        unsigned short usSubtype = pgreeting->pTopic->m_Data.iSubtype;
                        if (usSubtype == 0x11 || usSubtype == 0x76 || usSubtype == 0x58)
                            return;
                    }
                }
                if (TestBit(DAT_145aa4388->uiMoreFlags, 1) || !V(DAT_145aa4388)->IsTalking()) {
                    if (FUN_140eb8c00(DAT_145aa4388) && !FUN_140621cb0(FUN_140eb8c00(DAT_145aa4388)))
                        FUN_140ae1e90(DAT_143730eb0, 0, true, true);
                    TESTopicInfo *pinfo = FUN_1402c6170(this, apParentScene, DAT_145aa4388, 4);
                    if (pinfo) {
                        pCurrentTopic = pTopic = pinfo->pParentTopic;
                        if (pactor) {
                            AIProcess *pprocess = pactor->pCurrentProcess;
                            V(pactor)->StopCurrentDialogue(false);
                            apParentScene->uiFlags |= 0x400;
                            if ((FUN_14124e7f0(DAT_1458ceb28, 12) || (pactor->nVisFlags & 7) == 7) &&
                                FUN_140db62f0(pspeakerActor, *DAT_145aa4388, false) && TestFlag(22))
                                FUN_140d73430(pactor, DAT_145aa4388);
                            if (!FUN_1400e4680(DAT_1458cee90, pactor) && pTopic && pprocess) {
                                FUN_140e47c50(pprocess, V(DAT_145aa4388)->FUN_140d89690());
                                const ObjectRefHandle &h = AsRefHandle(V(DAT_145aa4388)->FUN_140d89690());
                                pactor->hDialogueItemTarget = h;
                                if (pOutputModel)
                                    FUN_140e3c4a0(pprocess, pOutputModel);
                                if (!QActionCanEnd()) {
                                    FUN_14058e5b0(apParentScene, iActorID);
                                    FUN_1402c2610(apParentScene, DAT_145aa4388);
                                }
                                if (FUN_140e2aaa0(pprocess, pactor, pTopic, pinfo, false, false, false, false)) {
                                    FUN_140ca3100(DAT_1458ceb30);
                                    FUN_140ca30f0(DAT_1458ceb30);
                                    iFlags |= 0x4000;
                                    if (FUN_140622620(pinfo) == apParentScene) {
                                        iFlags |= 0x2000;
                                        apParentScene->m_uFlags |= 0x400;
                                    }
                                } else {
                                    EndAction(apParentScene);
                                }
                            }
                        } else {
                            FUN_140094c80(spspeaker->spExtraList.pPtr);
                            FUN_1403ef240(spspeaker, pTopic, pOutputModel);
                            if (!QActionCanEnd()) {
                                FUN_14058e5b0(apParentScene, iActorID);
                                FUN_1402c2610(apParentScene, DAT_145aa4388);
                            }
                            FUN_140ca2d00(DAT_1458ceb30, false);
                            if (FUN_14008f5c0(spspeaker->spExtraList.pPtr)) {
                                iFlags |= 0x4000;
                            } else {
                                EndAction(apParentScene);
                            }
                        }
                    } else {
                        EndAction(apParentScene);
                    }
                }
            } else {
                if (pactor &&
                    (V(pactor)->IsDead(true) || TestBit(pactor->iFormFlags, 11) ||
                     !((V(pactor)->IsTalking() || V(DAT_145aa4388)->IsTalking() || pactor->pCurrentProcess) &&
                       FUN_140e3b300(pactor->pCurrentProcess)))) {
                    EndAction(apParentScene);
                } else if (pTopic && pspeakerActor && !TestFlag(26) &&
                           VoicePercentAbove(DAT_145aa4388, DAT_14371b540)) {
                    switch (ePlayerInput) {
                    case 0:
                        PlayResponseIdle(pspeakerActor, 0x55);
                        break;
                    case 1:
                        PlayResponseIdle(pspeakerActor, 0x56);
                        break;
                    case 2:
                        PlayResponseIdle(pspeakerActor, 0x58);
                        break;
                    case 3:
                        PlayResponseIdle(pspeakerActor, 0x57);
                        break;
                    }
                    iFlags |= 0x4000000;
                }
            }
        } else if (spref == spspeaker || (spspeaker && V(spspeaker)->GetCurrentScene() &&
                                          V(DAT_145aa4388)->IsInScene(V(spspeaker)->GetCurrentScene()))) {
            if (!apParentScene->GetPreventPlayerExitDialogue()) {
                FUN_14058ed90(apParentScene, true);
                FUN_14058ee80(apParentScene);
            }
        } else {
            ViewCasterData currentVCData = DAT_1458e2b30->GetViewCasterData();
            NiPointer<TESObjectREFR> spcurrentpickref = GetSmartPointer(currentVCData.hActivatePickRef);
            if (V(spref)->Get3D() && spcurrentpickref == spref) {
                FUN_140ca3c30(DAT_1458ceb30, spref);
                FUN_140eb8c50(DAT_145aa4388, 4);
                if (V(spref)->GetCurrentScene() &&
                    V(DAT_145aa4388)->GetCurrentScene() != V(spref)->GetCurrentScene()) {
                    V(DAT_145aa4388)->SetCurrentScene(V(spref)->GetCurrentScene());
                    if (V(DAT_145aa4388)->GetCurrentScene())
                        FUN_14058f6f0(V(DAT_145aa4388)->GetCurrentScene());
                }
            } else if (V(DAT_145aa4388)->GetCurrentScene() == apParentScene &&
                       apParentScene->GetPreventPlayerExitDialogue()) {
                V(DAT_145aa4388)->SetCurrentScene(0);
            }
        }
    }
}
}   // namespace f4m_1402c4f80
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")
