// src/f4staging/f4blk_140ca0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140ca15d0
namespace f4m_140ca15d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    ~BSFixedStringCS() { FUN_141b427e0(); }

    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void FUN_141b427e0();

    void* data;
};

// One line of a dialogue topic.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct DialogueResponse {
    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    BSFixedStringCS text;
    uint8_t pad08[0x10];
    BSFixedString speakerIdle;  // src: reasoned (+0x18)
};

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<DialogueResponse*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<DialogueResponse> >(
    BSContainer::ArrayElementDeleter<DialogueResponse>& functor)
{
    for (DialogueResponse*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140ca15d0

// @f4 0x140ca1bf0
namespace f4m_140ca1bf0 {
class BSFixedStringCS {
public:
  BSFixedStringCS();
  BSStringPool::Entry *pData;
};
extern void FUN_141b41ca0(BSFixedString *);
extern BSFixedStringCS &FUN_141b427f0(BSFixedStringCS *, const char *);
extern BSFixedString &FUN_141b41e70(BSFixedString *, const char *);
class TESTopic;
class BGSKeyword;
class BGSVoiceType;
class TESIdleForm;
class BGSSoundDescriptorForm;
class BGSCameraShot;
class BGSCameraPath : public TESForm {
public:
  void *Conditions;
  BSSimpleList<BGSCameraShot *> ShotList;
};
class TESResponse {
public:
  struct RespData {
    unsigned short uiPercent;
    unsigned char responseNumber;
    bool bUseEmotion;
  };
  void *ResponseText;
  TESResponse *pNext;
  RespData Data;
  const char *GetResponseText() const;
  BGSKeyword *GetAnimFaceArchType() const;
  bool GetAudioFullPath(char *, BGSVoiceType *, TESTopic *,
                        class TESTopicInfo *);
  TESIdleForm *GetSpeakerIdle() const;
  TESIdleForm *GetListenerIdle() const;
  BGSSoundDescriptorForm *GetVoiceSound() const;
  BGSCameraPath *GetCameraPath() const;
  unsigned GetCameraLocationAlias() const;
  unsigned GetCameraTargetAlias() const;
  bool GetStopOnSceneEnd() const;
};
class TESNPC : public TESForm {
public:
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
  virtual BGSVoiceType *GetVoiceType() const;
};
class TESTopicInfo : public TESForm {
public:
  TESNPC *GetSpeaker() const;
  char infoState[0x24];
  unsigned short m_Data;
  bool TestFlag(unsigned bit) const { return ((m_Data >> bit) & 1) != 0; }
};
template <class T> class NiPointer {
public:
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  void Set(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  NiPointer<T> get() const;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct BSHandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern BSHandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.uiHandle) {
      unsigned int uiindex = aHandle.uiHandle & 0x1fffff;
      unsigned int uiage = aHandle.uiHandle & 0x3e00000;
      BSHandleEntry &entry = DAT_1438cd030[uiindex];
      spSmartPointerOut.Set(static_cast<T *>(entry.pObject));
      if (!(entry.uiState & 0x4000000) ||
          (entry.uiState & 0x3e00000) != uiage ||
          (static_cast<unsigned int>(
               spSmartPointerOut.m_pObject->m_uiRefCount) >>
           11) != uiindex) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.m_pObject != 0;
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSVoiceType *GetVoiceType() const;
};
class TESQuest {
public:
  RefHandle GetAliasedRef(unsigned) const;
};

template <class T, class H>
inline NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
class PlayerCamera;
extern PlayerCamera *DAT_1458ceb28;
extern void FUN_14124c0a0(PlayerCamera *, BSSimpleList<BGSCameraShot *> &,
                          TESObjectREFR *, TESObjectREFR *);
class DialogueResponse {
public:
  BSFixedStringCS cText;
  BGSKeyword *pAnimFaceArchType;
  unsigned short uiPercent;
  BSFixedString strVoice;
  TESIdleForm *pSpeakerIdle;
  TESIdleForm *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
  bool bUseEmotion, bSoundLip, bEndonSceneEnd;
  DialogueResponse(TESTopic *, TESTopicInfo *, TESObjectREFR *, TESResponse *,
                   TESQuest *);
};
// src: PC_PDB_2019 0x140ca1bf0
DialogueResponse::DialogueResponse(TESTopic *apTopic, TESTopicInfo *apInfo,
                                   TESObjectREFR *apSpeaker,
                                   TESResponse *apResponse, TESQuest *apQuest) {
  FUN_141b41ca0(&strVoice);
  if (apResponse) {
    FUN_141b427f0(&cText, apResponse->GetResponseText());
    uiPercent = apResponse->Data.uiPercent;
    pAnimFaceArchType = apResponse->GetAnimFaceArchType();
    BGSVoiceType *voiceType = 0;
    if (apInfo && apInfo->GetSpeaker())
      voiceType = apInfo->GetSpeaker()->GetVoiceType();
    if (!voiceType && apSpeaker)
      voiceType = apSpeaker->GetVoiceType();
    char pvoiceFile[260] = {};
    apResponse->GetAudioFullPath(pvoiceFile, voiceType, apTopic, apInfo);
    if (*pvoiceFile)
      FUN_141b41e70(&strVoice, pvoiceFile);
    pSpeakerIdle = apResponse->GetSpeakerIdle();
    pListenIdle = apResponse->GetListenerIdle();
    pVoiceSound = apResponse->GetVoiceSound();
    bool useLip;
    if (apInfo)
      useLip = !apInfo->TestFlag(11);
    else
      useLip = false;
    bSoundLip = useLip;
    bUseEmotion = apResponse->Data.bUseEmotion;
    BGSCameraPath *path = apResponse->GetCameraPath();
    if (path) {
      BSSimpleList<BGSCameraShot *> &shots = path->ShotList;
      if ((shots.m_pkNext || shots.m_item) && apQuest) {
        NiPointer<TESObjectREFR> splocationRef =
            apQuest->GetAliasedRef(apResponse->GetCameraLocationAlias()).get();
        NiPointer<TESObjectREFR> sptargetRef =
            apQuest->GetAliasedRef(apResponse->GetCameraTargetAlias()).get();
        FUN_14124c0a0(DAT_1458ceb28, shots, splocationRef, sptargetRef);
      }
    }
    bEndonSceneEnd = apResponse->GetStopOnSceneEnd();
  } else {
    pSpeakerIdle = 0;
    pListenIdle = 0;
    pAnimFaceArchType = 0;
    pVoiceSound = 0;
    uiPercent = 0;
    bUseEmotion = true;
    bSoundLip = false;
    bEndonSceneEnd = false;
  }
}
}   // namespace f4m_140ca1bf0
