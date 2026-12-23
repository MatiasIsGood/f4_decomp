// src/f4staging/f4blk_1402c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x1402c5cc0
namespace f4m_1402c5cc0 {
void FUN_14061aaf0(__int64);

struct Object
{
    uint8_t pad[0x20]; // +0x0
    void* topics[4]; // +0x20
};

static inline bool HasMore(uint32_t index, uint32_t count)
{
    return index < count && index <= count;
}

void FUN_1402c5cc0(Object* obj)
{
    uint32_t count = 4;
    uint32_t index = 0;
    while (HasMore(index, count))
    {
        void* topic = obj->topics[index];
        if (topic != 0)
        {
            FUN_14061aaf0((__int64)topic);
        }
        ++index;
    }
}
}   // namespace f4m_1402c5cc0

// @f4 0x1402c5d00
namespace f4m_1402c5d00 {
// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

struct Reader;

void FUN_140d06bc0(Reader* reader, uint32_t* value);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_1405977c0(void* first, void* second, void* third);

extern uint8_t DAT_1436d1468;
extern uint8_t DAT_1436cb140;

struct TopicLoadData_1402c5d00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESTopic* topic;
};

TESTopic* ReadTopic_1402c5d00(Reader* reader)
{
    uint32_t formID = 0;
    FUN_140d06bc0(reader, &formID);
    return dynamic_cast<TESTopic*>(FUN_140152c90(formID));
}

void FUN_1402c5d00(TopicLoadData_1402c5d00* data, void* second, Reader* reader)
{
    data->topic = ReadTopic_1402c5d00(reader);
    return FUN_1405977c0(data, second, reader);
}
}   // namespace f4m_1402c5d00

// @f4 0x1402c5d80
namespace f4m_1402c5d80 {
struct Object;

struct Object
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

void FUN_140d09aa0(unsigned __int64, unsigned __int64, unsigned int);
void FUN_140597830(Object*, unsigned __int64);

void FUN_1402c5d80(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d09aa0(auiArg1, apThis->ud8, 0);
	FUN_140597830(apThis, auiArg1);
}
}   // namespace f4m_1402c5d80

// @f4 0x1402c5dc0
namespace f4m_1402c5dc0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
	char pad90[0x48];
	unsigned __int64 ud8;
	unsigned int ue0;
};

unsigned __int64 FUN_1405978d0();

void FUN_1402c5dc0(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xfdffbfff;
	apThis->ud8 = 0;
	unsigned __int64 r0 = FUN_1405978d0();
	unsigned __int64 v0 = r0;
	apThis->ue0 = 4;
	apThis->u88 = 0;
}
}   // namespace f4m_1402c5dc0

// @f4 0x1402c5ea0
namespace f4m_1402c5ea0 {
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
        (static_cast<unsigned int>(spSmartPointerOut.pObject->m_uiRefCount) >>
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
class TESTopicInfo;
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
};
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};
extern TESObjectREFR *DAT_145aa4388;
extern TESObjectREFR *DAT_1459d6fd0;
extern MenuTopicManager *DAT_1458ceb30;
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType,
                                 TESTopicInfo *apResponse, TESQuest *apParentQuest) throw();
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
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
  TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene, TESObjectREFR *apTarget,
                                    SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const throw();
  void DisplaySpeechChallenge(BGSScene *apParentScene);
  unsigned iDialogueTarget;
  void *pNPCResponseTopicsA[4];
  void *pNPCResponseSubtypeKeywordsA[4];
  void *pTopic;
  SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;
};
// src: PC_PDB_2019 0x1402c5ea0
void BGSSceneActionPlayerDialogue::DisplaySpeechChallenge(BGSScene *apParentScene) {
  TESQuest *pquest = apParentScene->pParentQuest;
  BSPointerHandleSmartPointer<TESObjectREFR> spref(pquest->GetAliasedRef(iActorID));
  for (unsigned char i = 0; i < 4; ++i) {
    TESTopicInfo *pinfo;
    TESTopicInfo *presponse;
    if (spref == DAT_1459d6fd0) {
      BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(DAT_1458ceb30->hSpeaker);
      pinfo = GetCurrentTopicInfo(apParentScene, spspeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    } else {
      pinfo = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, DAT_145aa4388, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    }
    EvaluateSpeechChallengeText(pinfo, i, presponse, pquest);
  }
}
}   // namespace f4m_1402c5ea0
