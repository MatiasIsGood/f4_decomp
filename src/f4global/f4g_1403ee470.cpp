extern const char DAT_142c5fa3c[];
#include "Setting.h"
extern SettingT<GameSettingCollection> fSubtitleSpeechDelay;
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
class Actor;
class BGSSoundCategory;
class BGSDefaultObjectManager;
class BGSScene;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BSAudio;
class BSAudioManager;
class BSFixedStringCS;
class BSISoundCategory;
class BSISoundDescriptor;
class BSISoundOutputModel;
class BSReadWriteLock;
class BSSoundHandle;
class BaseExtraList;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class ExtraSayToTopicInfo;
class NiAVObject;
class SubtitleManager;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class DialogueItem *
FUN_14061a200(TESTopic *self, class TESObjectREFR *apSpeaker,
              class TESObjectREFR *apTarget, class TESTopicInfo *apInfo,
              class TESTopic *apPreviousTopic, void *apConversationList);
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_140080710(BaseExtraList const *self, unsigned char acType);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern unsigned int FUN_140cc1e00(unsigned int auiSceneID,
                                  class TESObjectREFR &arTransmitterRef,
                                  class BGSSoundDescriptorForm &arSound,
                                  float afDurationRemaining);
extern void FUN_14058f140(BGSScene *self, class TESObjectREFR *apRef,
                          class BGSSoundDescriptorForm *apSound,
                          unsigned int aiID);
extern class BSAudio &FUN_141ac9a70();
extern float FUN_141accf10(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition);
extern bool FUN_141aca5d0(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData);
extern class BGSSoundOutput *FUN_140622bf0(TESTopicInfo const *self);
extern char const *FUN_141b41fe0(BSFixedString const *self);
extern int FUN_1401d6fb0(char const *apNameText, void *arResult);
extern char const *FUN_141b7cd40(char *apBuffer, unsigned int auiBufferSize,
                                 char const *apName, char const *apPrefix);
extern void FUN_140cc2340(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef,
                          class BSSoundHandle &ahOutHandle, void *arFile,
                          char const *apDebugName);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
extern void FUN_141aca3d0(BSAudioManager *self, class BSSoundHandle &arHandle,
                          void *arFile, unsigned int auiUsageFlags,
                          unsigned char aucPriority, char const *apDebugString);
extern void FUN_140c8c190(class TESObjectREFR &arSpeaker,
                          class BSSoundHandle &arVoiceHandle,
                          class BGSScene *apScene, class TESTopic *apTopic,
                          class BGSSoundOutput const *apOutputModel);
extern void *FUN_140427400(void *self, void *arRhs);
extern bool FUN_141b6e100(void *apEntry);
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
extern void FUN_1412b2f70(SubtitleManager *self, class TESObjectREFR *apSpeaker,
                          class BSFixedStringCS const &arSubtitleText,
                          class TESTopicInfo *apTopicInfo,
                          bool aSpokenToPlayer);
class BSFixedStringCS : public BSFixedString {};
class BSISoundDescriptor {
public:
  virtual ~BSISoundDescriptor();
};
class BSISoundOutputModel {
public:
  virtual ~BSISoundOutputModel();
};
class BSISoundCategory {
public:
  virtual ~BSISoundCategory();
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BGSSoundOutput : public TESForm, public BSISoundOutputModel {
public:
  void *pAttenuation, *pSpeakerOutputArrays, *pEffectChain;
  unsigned uiFlags;
};
class BGSSoundCategory : public TESForm {
public:
  char menuData[16];
  BSISoundCategory category;
};
class BGSScene : public TESForm {};
class BSReadWriteLock {
  unsigned data[2];
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock *p) : lock(p) { FUN_141b10930(lock); }
  ~BSReadLockGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class BaseExtraList {
  char extraListData[24];
};
class ExtraDataList {
public:
  DialogueItem *GetExtraSayToTopicDialogueItem();
  ExtraSayToTopicInfo *GetSayToExtra() const;
  long refCount;
  unsigned alignment;
  BaseExtraList extraList;
  mutable BSReadWriteLock lock;
  bool HasExtra(unsigned char type) const {

    BSReadLockGuard read(&lock);
    bool found = FUN_140080710(&extraList, type);

    return found;
  }
};
class BSSoundHandle {
public:
  bool SetPosition(const NiPoint3 &);
  void SetObjectToFollow(NiAVObject *);
  void SetOutputModel(const BSISoundOutputModel *);
  void SetSoundCategory(const BSISoundCategory *, unsigned short);
  bool Play();
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
class DialogueItem {
public:
  bool FirstResponse();
  bool NextResponse();
  DialogueResponse *GetCurrentResponse() const;
  char lResponses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  BSFixedStringCS cText;
  void *pAnimFaceArchType;
  unsigned uiPercent;
  BSFixedString strVoice;
  void *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
};
class TESTopicInfo : public TESForm {
public:
  void *pParentTopic, *pResetGlobal;
  TESTopicInfo *pDataInfo;
  void *objConditions;
  int infoIndexAndPriority;
  unsigned short m_Data;
  bool UsesOutput() const { return ((m_Data >> 13) & 1) != 0; }
};
class BGSDefaultObjectManager {
public:
  char defaults[0x620];
  BGSSoundOutput *dialogueOutput;
};
class TESObjectREFR : public TESForm {
public:
  void FUN_14047f6e0(TESTopic *);
  void FUN_14047f6b0(DialogueItem *, const BGSSoundOutput *,
                     const BGSSoundCategory *);
  void FUN_140409480();
  virtual void slot74();
  virtual void slot75();
  virtual void slot76();
  virtual void slot77();
  virtual void slot78();
  virtual void slot79();
  virtual void slot80();
  virtual void slot81();
  virtual void slot82();
  virtual void slot83();
  virtual void slot84();
  virtual void slot85();
  virtual void slot86();
  virtual void slot87();
  virtual void slot88();
  virtual void slot89();
  virtual void slot90();
  virtual void slot91();
  virtual BGSScene *GetCurrentScene() const;
  virtual void slot93();
  virtual void slot94();
  virtual void slot95();
  virtual void slot96();
  virtual void slot97();
  virtual void slot98();
  virtual void slot99();
  virtual void slot100();
  virtual void slot101();
  virtual void slot102();
  virtual void slot103();
  virtual void slot104();
  virtual void slot105();
  virtual void slot106();
  virtual void slot107();
  virtual void slot108();
  virtual void slot109();
  virtual void slot110();
  virtual void slot111();
  virtual void slot112();
  virtual void slot113();
  virtual void slot114();
  virtual void slot115();
  virtual void slot116();
  virtual void slot117();
  virtual void slot118();
  virtual void slot119();
  virtual void slot120();
  virtual void slot121();
  virtual void slot122();
  virtual void slot123();
  virtual void slot124();
  virtual void slot125();
  virtual void slot126();
  virtual void slot127();
  virtual void slot128();
  virtual void slot129();
  virtual void slot130();
  virtual void slot131();
  virtual void slot132();
  virtual void slot133();
  virtual void slot134();
  virtual void slot135();
  virtual void slot136();
  virtual void slot137();
  virtual void slot138();
  virtual NiAVObject *Get3D() const;
  virtual NiAVObject *Get3D(bool firstPerson) const;

  void *handleVtable;
  unsigned handleRefCount;
  char referenceState[0xd0 - 0x2c];
  NiPoint3 Location;
  char modelAndParent[0x100 - 0xdc];
  ExtraDataList *spExtraList;
  bool VoiceSoundFunction(BSSoundHandle &, TESTopic *, Actor *,
                          const BGSSoundOutput *, const BGSSoundCategory *);
};
class Actor : public TESObjectREFR {};
struct RefHandle {
  unsigned value;
  RefHandle() {}
  RefHandle(const RefHandle &h) : value(h.value) {}
};
extern RefHandle &FUN_14000a8a0(RefHandle &, TESObjectREFR *) throw();
extern BGSScene *FUN_140623250(TESTopicInfo *, int, RefHandle, bool);
extern const RefHandle DAT_1438cce04;
inline RefHandle HandleFor(TESObjectREFR *ref) {
  RefHandle h;
  if (!(ref->handleRefCount & 0x3ff))
    h = DAT_1438cce04;
  else
    FUN_14000a8a0(h, ref);
  return h;
}
extern SubtitleManager *DAT_1458d0ae0;
extern Actor *DAT_145aa4388;

struct LipEntry;
struct LipQueue {
  void *lock, *head, **tail;
  void FUN_140011ed0(LipEntry *entry) throw();
};
struct LipDatabase {
  char cache[0x2700];
  struct ReleaseQueue {
    LipQueue buckets[2];
    volatile unsigned uiStep;
    void Push(LipEntry *entry, unsigned delay) {
      delay += uiStep;
      delay &= 1;
      buckets[delay].FUN_140011ed0(entry);
    }
  } releaseQueue;
};
extern LipDatabase *DAT_1458d0790;
class LipHandle {
public:
  LipEntry *entry;
  LipHandle() : entry(0) {}
  ~LipHandle() {
    if (entry) {
      LipEntry *released = entry;
      LipDatabase *db = DAT_1458d0790;
      if (FUN_141b6e100(released))
        db->releaseQueue.Push(released, 1);
    }
  }
};
class ExtraSayToTopicInfo {
public:
  char topicData[0x30];
  BSSoundHandle SoundHandle;
  const BGSSoundOutput *pSoundOutput;
  const BGSSoundCategory *pCategory;
  float fVoiceTimer;
  char sequenceData[0x60 - 0x4c];
  LipHandle hLipFile;
};
namespace BSResource {
struct ID {
  unsigned name, extension, directory;
  ID(const char *);
};
} // namespace BSResource
struct VoiceFile {
  BSResource::ID id;
  unsigned reserved;
  char path[260];
  const char *name;
  explicit VoiceFile(const char *voice)
      : id(name = FUN_141b7cd40(path, sizeof(path), voice, DAT_142c5fa3c)) {}
};
// src: PC_PDB_2019 0x1403ee470
bool TESObjectREFR::VoiceSoundFunction(BSSoundHandle &arOutHandle,
                                       TESTopic *apTopic, Actor *apTarget,
                                       const BGSSoundOutput *apOutputModel,
                                       const BGSSoundCategory *apCategory) {
  DialogueItem *item = spExtraList->GetExtraSayToTopicDialogueItem();
  bool result = false;
  if (!item && apTopic) {
    item = FUN_14061a200(apTopic, this, apTarget, 0, 0, 0);
    FUN_14047f6e0(apTopic);
    FUN_14047f6b0(item, apOutputModel, apCategory);
    if (item)
      item->FirstResponse();
  }
  if (item) {
    bool radio = spExtraList->HasExtra(100);
    DialogueResponse *response = item->GetCurrentResponse();
    if (BGSSoundDescriptorForm *sound = response ? response->pVoiceSound : 0) {
      if (radio) {
        if (GetCurrentScene()) {
          unsigned id =
              FUN_140cc1e00(GetCurrentScene()->iFormID, *this, *sound, 0.0f);
          FUN_14058f140(GetCurrentScene(), this, sound, id);
        }
      } else {
        NiAVObject *model = Get3D(false);
        float distance =
            model ? FUN_141accf10(&FUN_141ac9a70(), Location) : 0.0f;
        BSSoundHandle soundHand;
        soundHand.iSoundID = ~0u;
        soundHand.bAssumeSuccess = false;
        soundHand.eState = 0;
        FUN_141aca5d0(&FUN_141ac9a70(), soundHand,
                      *static_cast<BSISoundDescriptor *>(sound), distance, 16,
                      0);
        if (model) {
          soundHand.SetPosition(Location);
          soundHand.SetObjectToFollow(Get3D());
        }
        soundHand.SetOutputModel(apOutputModel);
        soundHand.SetSoundCategory(apCategory ? &apCategory->category : 0,
                                   1000);
        soundHand.Play();
      }
    }
    TESTopicInfo *info = item->pInfo;
    if (info) {
      result = true;
      if (!apOutputModel &&
          (info->UsesOutput() ||
           (info->pDataInfo && info->pDataInfo->UsesOutput())))
        apOutputModel = FUN_140622bf0(info);
      FUN_140623250(info, 0, HandleFor(this), false);
      if (response) {
        const char *voice = FUN_141b41fe0(&response->strVoice);
        if (voice && *voice) {
          LipHandle hlipFile;
          FUN_1401d6fb0(voice, &hlipFile);
          VoiceFile tmpID(voice);
          if (radio && GetCurrentScene())
            FUN_140cc2340(GetCurrentScene()->iFormID, *this, arOutHandle,
                          &tmpID.id, voice);
          else {
            if (!apOutputModel)
              apOutputModel = FUN_14006b2a0().dialogueOutput;
            FUN_141aca3d0(&FUN_141ac9a70(), arOutHandle, &tmpID.id, 0x90, 0x80,
                          voice);
            if (apOutputModel && (apOutputModel->uiFlags & 1)) {
              if (NiAVObject *model = Get3D())
                arOutHandle.SetObjectToFollow(model);
              else
                arOutHandle.SetPosition(Location);
            }
            if (apCategory)
              arOutHandle.SetSoundCategory(&apCategory->category, 1000);
            else {
              TESTopic *topic = item->pTopic;
              FUN_140c8c190(*this, arOutHandle, GetCurrentScene(), topic,
                            apOutputModel);
            }
            arOutHandle.SetOutputModel(apOutputModel);
            arOutHandle.Play();
          }
          if (ExtraSayToTopicInfo *extra =
                  spExtraList->GetSayToExtra()) {
            extra->fVoiceTimer = -1.0f;
            extra->SoundHandle = arOutHandle;
            FUN_140427400(&extra->hLipFile, &hlipFile);
          }
        } else {
          const TESForm *form = FUN_140152c90(iFormID);
          const TESObjectREFR *ref = form ? const_cast<TESForm*>(form)->IsReference() : 0;
          ExtraSayToTopicInfo *extra =
              ref ? ref->spExtraList->GetSayToExtra() : 0;
          if (extra)
            extra->fVoiceTimer = fSubtitleSpeechDelay.uValue.f;
        }
        bool spokenToPlayer = apTarget == DAT_145aa4388 ||
                              (apOutputModel && !(apOutputModel->uiFlags & 1));
        if (!radio || !GetCurrentScene())
          FUN_1412b2f70(DAT_1458d0ae0, this, response->cText, info,
                        spokenToPlayer);
      }
    }
    item->NextResponse();
  }
  if (result)
    FUN_140409480();
  return result;
}
