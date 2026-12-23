// src/f4staging/f4blk_1403e0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x1403eebb0
namespace f4m_1403eebb0 {
class Actor;
class AIProcess;
class ExtraDataList;
class BGSSoundOutput;
class BGSSoundCategory;
class DialogueResponse;
class TESTopic;
class BGSScene : public TESForm {
public:
  char parentForm[8];
  unsigned m_uFlags;
};
class TESTopicInfo : public TESForm {
public:
  char topicData[0x24];
  struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
  } m_Data;
  bool TestFlag(unsigned bit) const { return (m_Data.usFlags >> bit) & 1; }
};
class DialogueItem {
public:
  char responses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
};
class BSSoundHandle {
public:
  BSSoundHandle() : soundID(~0u), assumeSuccess(false), state(0) {}
  unsigned soundID;
  bool assumeSuccess;
  char state;
};
class ExtraSayToTopicInfo {
public:
  char extraData[0x20];
  DialogueItem *pDialogueItem;
  char responseData[8];
  BSSoundHandle SoundHandle;
  const BGSSoundOutput *pSoundOutput;
  const BGSSoundCategory *pCategory;
  float fVoiceTimer, fVoiceTime;
  bool bPaused, bSoundFinished;
};
class TESObjectREFR : public TESForm {
public:
  virtual void slot74();
  virtual void slot75();
  virtual void slot76();
  virtual void slot77();
  virtual void slot78();
  virtual void slot79();
  virtual void slot80();
  virtual void UpdateSoundCallBack(bool);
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
  void *handleVtable;
  unsigned handleRefCount;
  char referenceData[0x100 - 0x2c];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class MenuTopicManager {
public:
  char eventInterfaces[0x14];
  unsigned hSpeaker;
  char dialogueData[0x4c - 0x18];
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown;
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
};
class RefHandle {
public:
  unsigned value;
  RefHandle() {}
  RefHandle(unsigned h) : value(h) {}
  RefHandle(const RefHandle &h) : value(h.value) {}
};
class SubtitleManager;
extern unsigned DAT_1438cce04;
extern Actor *DAT_145aa4388;
extern SubtitleManager *DAT_1458d0ae0;
extern MenuTopicManager *DAT_1458ceb30;
extern float DAT_145b5b6d0;
extern SettingT<GameSettingCollection> fGameplayVoiceFilePadding;
extern RefHandle &FUN_14000a8a0(RefHandle &, TESObjectREFR *);
extern BGSScene *FUN_14042b5a0(TESTopic *);
extern void FUN_140e2a2a0(AIProcess *, Actor *, RefHandle);
extern class ExtraSayToTopicInfo *FUN_14008f5c0(ExtraDataList const *self);
extern void FUN_1404095a0(TESObjectREFR *self);
extern void FUN_1404097b0(TESObjectREFR *self);
extern class DialogueItem *FUN_140094080(ExtraDataList *self);
extern class DialogueResponse *FUN_140ca0c20(DialogueItem const *self);
extern void FUN_1412b3220(SubtitleManager *self,
                          class TESObjectREFR *apSpeaker);
extern bool FUN_1403ee470(TESObjectREFR *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput const *apOutputModel,
                          class BGSSoundCategory const *apCategory);
extern void FUN_1403f7a80(TESObjectREFR *self);
extern void FUN_140ca0c40(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void FUN_14047f6e0(TESObjectREFR *self, class TESTopic *apTopic);
extern void FUN_140094c80(ExtraDataList *self);
extern void FUN_140ca3c30(MenuTopicManager *self, class TESObjectREFR *apRef);
extern void FUN_140ca0cc0(DialogueItem *self);
extern class TESObjectREFR *FUN_140ca3110(MenuTopicManager *self);
extern bool FUN_140ca0e00(DialogueItem const *self);
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip);
extern bool FUN_141ac8630(BSSoundHandle const *self);
extern bool FUN_141ac81f0(BSSoundHandle const *self);
extern unsigned __int64 FUN_141ac8600(BSSoundHandle const *self);

// src: PC_PDB_2019 0x1403eebb0
void TESObjectREFR::UpdateSoundCallBack(bool abEndSceneAction) {
  ExtraSayToTopicInfo *info = FUN_14008f5c0(spExtraList);
  if (info) {
    if (info->bPaused)
      return;
    FUN_1404095a0(this);
    if (info->bSoundFinished) {
      FUN_1404097b0(this);
      RefHandle hhandle;
      if (!(handleRefCount & 0x3ff)) {
        hhandle.value = DAT_1438cce04;
      } else {
        RefHandle created;
        FUN_14000a8a0(created, this);
        hhandle = created;
      }
      DialogueItem *item = FUN_140094080(spExtraList);
      if (item && FUN_140ca0c20(item)) {
        if (FUN_140ca0c20(item)) {
          info->bSoundFinished = false;
          FUN_1412b3220(DAT_1458d0ae0, this);
          BSSoundHandle handle;
          FUN_1403ee470(this, handle, 0, 0, info->pSoundOutput,
                        info->pCategory);
        }
      } else {
        if (abEndSceneAction)
          FUN_1403f7a80(this);
        if (item) {
          FUN_140ca0c40(item, 1, false);
          if (item->pInfo && item->pInfo->TestFlag(6) && GetCurrentScene()) {
            TESTopic *topic = item->pTopic;
            BGSScene *scene = GetCurrentScene();
            if (scene == FUN_14042b5a0(topic))
              GetCurrentScene()->m_uFlags |= 0x100000;
          }
        }
        FUN_14047f6e0(this, 0);
        FUN_140094c80(spExtraList);
        FUN_1412b3220(DAT_1458d0ae0, this);
        if (!DAT_1458ceb30->bMenuOpen &&
            DAT_1458ceb30->hSpeaker == hhandle.value)
          FUN_140ca3c30(DAT_1458ceb30, 0);
      }
    } else if (info->fVoiceTimer >= 0.0f) {
      info->fVoiceTimer -= DAT_145b5b6d0;
      if (info->fVoiceTimer < 0.0f) {
        info->bSoundFinished = true;
        FUN_1412b3220(DAT_1458d0ae0, this);
        FUN_140ca0cc0(info->pDialogueItem);
        FUN_140e2a2a0(DAT_145aa4388->pCurrentProcess, DAT_145aa4388,
                      RefHandle(DAT_1438cce04));
        if (this == FUN_140ca3110(DAT_1458ceb30) &&
            (!info->pDialogueItem || FUN_140ca0e00(info->pDialogueItem)))
          FUN_140ca2d00(DAT_1458ceb30, true);
      }
    } else if ((FUN_141ac8630(&info->SoundHandle) &&
                info->fVoiceTimer == -1.0f) ||
               !FUN_141ac81f0(&info->SoundHandle)) {
      float duration =
          static_cast<float>(FUN_141ac8600(&info->SoundHandle)) * 0.001f;
      if (duration <= 0)
        info->fVoiceTimer = 4.0f;
      else {
        float total = fGameplayVoiceFilePadding.uValue.f + duration;
        info->fVoiceTimer = total > 4.0f ? total : 4.0f;
      }
      info->fVoiceTime = info->fVoiceTimer;
    }
  } else {
    MenuTopicManager *menu = DAT_1458ceb30;
    if (!menu->bShuttingDown && menu->bShutMenu)
      menu->SpeakerShutMenu(this, DAT_145aa4388->GetCurrentScene(), true);
  }
}
}   // namespace f4m_1403eebb0
