// src/f4staging/f4blk_140610000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14061b080
namespace f4m_14061b080 {
class TESQuest;
class TESGlobal;
class TESObjectREFR;
class BGSDialogueBranch;
class BGSKeyword;
class TESTopic;
class TESTopicInfo;
class ScrapHeap;

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap *pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
  public:
    struct Page {
        T entries[N];
        Page *pNext;
    };
    struct Iterator {
        T *pValue;
        Page *pPage;
        Iterator(T *apValue, Page *apPage) : pValue(apValue), pPage(apPage) {}
        Iterator(const Iterator &arOther) : pValue(arOther.pValue), pPage(arOther.pPage) {}
        void Advance() {
            ++pValue;
            if (pValue >= pPage->entries + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pValue = pPage->entries;
            }
        }
    };

    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    __forceinline BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    __forceinline void Push(const T &arValue) {
        if (!pCurr || pCurrAddPos == pCurr->entries + N) {
            Page *pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            } else {
                pPage = 0;
                pCurr = 0;
            }
            pCurrAddPos = pCurr->entries;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurr->entries;
        }
        T *pSlot = pCurrAddPos++;
        ++Size;
        if (pSlot)
            *pSlot = arValue;
    }
    __forceinline Iterator End() const {
        T *pLimit = pCurrAddPos;
        if (pCurr && pLimit >= pCurr->entries + N && pCurr->pNext)
            pLimit = pCurr->pNext->entries;
        return Iterator(pLimit, 0);
    }
    __forceinline Iterator Begin() const {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    __forceinline void PopPage() {
        Page *pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = pNext->entries;
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }
    __forceinline void Clear() {
        for (; Size; --Size) {
            ++pCurrHeadPos;
            if (pCurrHeadPos >= pHead->entries + N)
                PopPage();
        }
        while (pHead)
            PopPage();
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        while (pAvail) {
            Page *pNext = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
};

class TESFullName : public BaseFormComponent {
  public:
    BSFixedString strFullName;
};

struct DIALOGUE_DATA {
    char cFlags;
    char type;
    unsigned short iSubtype;
};

struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
};

class TESTopicInfo : public TESForm {
  public:
    TESTopic *pParentTopic;
    TESGlobal *pResetGlobal;
    TESTopicInfo *pDataInfo;
    void *objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;

    bool CheckChildInfoSaid(const TESTopicInfo &arInfo);
    bool CheckCondition(bool &abDispositionFailure, TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef);
    bool GetInfoFlag(unsigned int auiBit) const { return (m_Data.usFlags >> auiBit) & 1; }
    bool GetInfoFlagClear(unsigned int auiBit) const { return ~(m_Data.usFlags >> auiBit) & 1; }
    bool GetFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }
};

class PlayerCharacter {
  public:
    bool HasSaidTopicInfo(const TESTopicInfo *apTopicInfo) const;
};
extern PlayerCharacter *DAT_145aa4388;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMin, unsigned int aMax);
}

class DialogueItem {
  public:
    char lResponses[0x18];
    TESTopicInfo *pInfo;
    TESTopic *pTopic;
    TESQuest *pQuest;
    TESObjectREFR *pSpeaker;
};

struct DialogueSubtypeData {
    int iType;
    char subtypeDetails[0x24];
};
extern DialogueSubtypeData DAT_143716438[];

typedef BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32> TopicInfoArena;

class TESTopic : public TESForm, public TESFullName {
  public:
    struct InfoTreeNode {
        unsigned short usNext;
        unsigned short usFirstChild;
    };
    class InfoTree {
      public:
        InfoTreeNode Root;
        InfoTreeNode Nodes[1];
    };
    DIALOGUE_DATA m_Data;
    unsigned int m_uiPriorityAndJournalIndex;
    BGSDialogueBranch *pOwnerBranch;
    TESQuest *pOwnerQuest;
    BGSKeyword *pSubtypeKeyword;
    TESTopicInfo **pTopicInfosA;
    InfoTree *pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int uiTopicInfoAllocSize;
    unsigned int uiFirstFileOffset;
    BSFixedString cFormEditorID;

  private:
    TESTopicInfo *GetMatchingInfoHelper(TESQuest *apQuest, bool &abDispositionFailure,
                                        TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                        bool abIsConversation, TESTopic *apPreviousTopic,
                                        BSSimpleList<DialogueItem *> *apConversationList,
                                        TESTopicInfo *apAllowedInfoGroup) const;
};

// src: PC_PDB_2019 0x14061b080
TESTopicInfo *TESTopic::GetMatchingInfoHelper(TESQuest *apQuest, bool &abDispositionFailure,
                                              TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                              bool abIsConversation, TESTopic *apPreviousTopic,
                                              BSSimpleList<DialogueItem *> *apConversationList,
                                              TESTopicInfo *apAllowedInfoGroup) const {
    TESTopicInfo *pResult = 0;
    unsigned short usIndex;
    if (apAllowedInfoGroup)
        usIndex = pInfoTree->Nodes[apAllowedInfoGroup->iInfoIndex].usFirstChild;
    else
        usIndex = pInfoTree->Root.usFirstChild;
    if (usIndex != 0xffff) {

        TopicInfoArena matchingInfoA;
        TopicInfoArena sayallA;
        bool bDone = false;
        TESTopicInfo *pDispositionInfo = 0;
        do {
            TESTopicInfo *pInfo = pTopicInfosA[usIndex];
            if (pInfo) {
                bool bDispositionInfoFailure = false;
                if ((!pInfo->m_Data.usTimeUntilReset && !pInfo->pResetGlobal) ||
                    !DAT_145aa4388->HasSaidTopicInfo(pInfo)) {
                    bool bCheckConditions = true;
                    if (apAllowedInfoGroup && apAllowedInfoGroup->GetInfoFlagClear(11))
                        bCheckConditions = !apAllowedInfoGroup->CheckChildInfoSaid(*pInfo);
                    if (bCheckConditions) {
                        if (pInfo->CheckCondition(bDispositionInfoFailure, apSpeaker, apTarget)) {
                            abDispositionFailure = false;
                            bool bValid = true;
                            if (abIsConversation ||
                                (apPreviousTopic &&
                                 DAT_143716438[apPreviousTopic->m_Data.iSubtype].iType == 0)) {
                                if (pInfo->GetInfoFlag(5))
                                    bDone = true;
                                BSSimpleList<DialogueItem *> *pIter = apConversationList;
                                while (pIter && !(!pIter->m_pkNext && !pIter->m_item) && bValid) {
                                    DialogueItem *pItem = pIter->m_item;
                                    if (pItem->pInfo == pInfo)
                                        bValid = false;
                                    else if (pItem->pQuest == apQuest && pItem->pTopic == this)
                                        bValid = false;
                                    else
                                        pIter = pIter->m_pkNext;
                                }
                            }
                            if (bValid) {
                                if (pInfo->GetInfoFlag(5))
                                    bDone = true;
                                if (!matchingInfoA.Size && !pInfo->GetInfoFlag(1)) {
                                    if (!pInfo->GetFormFlag(6))
                                        return pInfo;
                                    bDone = true;
                                    matchingInfoA.Push(pInfo);
                                } else if (pInfo->GetInfoFlag(1)) {
                                    if ((m_Data.cFlags & 1) && pInfo->GetInfoFlag(15))
                                        sayallA.Push(pInfo);
                                    else
                                        matchingInfoA.Push(pInfo);
                                } else {
                                    break;
                                }
                            }
                        }
                    } else {
                        sayallA.Push(pInfo);
                    }
                }
                if (!abIsConversation && bDispositionInfoFailure) {
                    pDispositionInfo = pInfo;
                    abDispositionFailure = true;
                }
            }
            if (!bDone)
                usIndex = pInfoTree->Nodes[usIndex].usNext;
        } while (!bDone && usIndex != 0xffff);

        if ((m_Data.cFlags & 1) || (apAllowedInfoGroup && apAllowedInfoGroup->GetInfoFlagClear(11))) {
            if (!matchingInfoA.Size) {
                TopicInfoArena::Iterator kIter = sayallA.Begin();
                TopicInfoArena::Iterator kEnd = sayallA.End();
                for (; kIter.pValue != kEnd.pValue; kIter.Advance()) {
                    TESTopicInfo *pSaidInfo = *kIter.pValue;
                    pSaidInfo->m_Data.usFlags &= 0x7fff;
                    matchingInfoA.Push(pSaidInfo);
                }
            }
        }

        if (!matchingInfoA.Size) {
            if (!abIsConversation)
                pResult = pDispositionInfo;
        } else {
            if (matchingInfoA.Size > 1) {
                unsigned int uiChoice = BSRandom::UnsignedInt(0, matchingInfoA.Size);
                unsigned int uiCount = 0;
                TopicInfoArena::Iterator kIter = matchingInfoA.Begin();
                TopicInfoArena::Iterator kEnd = matchingInfoA.End();
                for (; kIter.pValue != kEnd.pValue; kIter.Advance()) {
                    TESTopicInfo *pCurrent = *kIter.pValue;
                    if (uiCount == uiChoice) {
                        pResult = pCurrent;
                        break;
                    }
                    ++uiCount;
                }
            } else {
                pResult = *matchingInfoA.Begin().pValue;
            }
            if (pResult && pResult->GetFormFlag(6)) {
                sayallA.Clear();
                matchingInfoA.Clear();
                pResult =
                    GetMatchingInfoHelper(apQuest, abDispositionFailure, apSpeaker, apTarget,
                                          abIsConversation, apPreviousTopic, apConversationList, pResult);
            }
        }
    }
    return pResult;
}
}   // namespace f4m_14061b080

// @f4 0x14061ba30
namespace f4m_14061ba30 {
class TESObjectREFR;
class TESTopicInfo;
class BSTObjectArenaScrapAllocBase {
public:
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, unsigned N> class BSTObjectArena {
public:
  struct Chunk {
    T entries[N];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const { return entry != other.entry; }
    Iterator &operator++() {
      if (++entry >= block->entries + N) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  Allocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
  ~BSTObjectArena();
  __forceinline void Push(T value) {
    if (!tail || write == tail->entries + N) {
      Chunk *page = freeBlocks;
      if (page)
        freeBlocks = page->next;
      else
        page = static_cast<Chunk *>(allocator.Allocate(sizeof(Chunk)));
      if (page) {
        page->next = 0;
        *tailLink = page;
        tailLink = &page->next;
        tail = page;
      } else
        tail = 0;
      write = reinterpret_cast<T *>(tail);
      if (!read)
        read = write;
    }
    T *slot = write++;
    ++count;
    if (slot)
      new (slot) T(value);
  }
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + N && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const { return read == write ? end() : Iterator(head ? read : 0, head); }
};

extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
template <class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {
public:
  void Add(const T &item) {
    struct Functor {
      const void **vtable;
      Alloc *allocator;
    };
    Functor functor = {DAT_142c4a948, this};
    unsigned i =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(item);
  }
};
typedef BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> InfoArray;
class TESTopicInfo {
public:
  char formBase[16];
  unsigned formFlags;
  char topicData[20];
  class TESGlobal *pResetGlobal;
  char infoData[16];
  unsigned short iInfoIndex;
  signed char ucSubtitlePriority;
  bool bSaidOnce;
  struct {
    unsigned short flags, timeUntilReset;
  } m_Data;
  bool CheckChildInfoSaid(const TESTopicInfo &);
  unsigned GetChallengeLevel() const;
  void ClearChildInfoSaidData();
  bool CheckCondition(bool &, TESObjectREFR *, TESObjectREFR *);
  bool CanRepeatChildren() const { return ((~(m_Data.flags >> 11)) & 1) != 0; }
  bool IsGroup() const { return (formFlags >> 6) & 1; }
  bool Flag(unsigned bit) const { return static_cast<unsigned char>(m_Data.flags >> bit) & 1; }
};
class PlayerCharacter {
public:
  bool HasRumorInfo(TESTopicInfo *) const;
  bool HasSaidTopicInfo(const TESTopicInfo *) const;
  void SetChallengeTestInfo(TESTopicInfo *);
};
extern PlayerCharacter *DAT_145aa4388;
extern TESObjectREFR *DAT_1459d6fd0;
struct TopicSubtype {
  unsigned category;
  char data[36];
};
extern TopicSubtype DAT_143716438[];
struct DIALOGUE_DATA {
  unsigned char flags, category;
  unsigned short subtype;
};
class TESTopic {
  struct InfoTree {
    unsigned short first, children;
  };
  char form[0x30];
  DIALOGUE_DATA m_Data;
  unsigned m_uiPriorityAndJournalIndex;
  class BGSDialogueBranch *pOwnerBranch;
  class TESQuest *pOwnerQuest;
  class BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  InfoTree *pInfoTree;

private:
  bool GetAllMatchingInfosHelper(InfoArray *, bool &, TESObjectREFR *, TESObjectREFR *, bool,
                                 TESTopic *, TESTopicInfo *) const;
};
// src: PC_PDB_2019 0x14061ba30
bool TESTopic::GetAllMatchingInfosHelper(InfoArray *apAddToArray, bool &abDispositionFailure,
                                         TESObjectREFR *apSpeaker, TESObjectREFR *apTarget,
                                         bool abIsConversation, TESTopic *apPreviousTopic,
                                         TESTopicInfo *apAllowedInfoGroup) const {
  unsigned short index = apAllowedInfoGroup ? pInfoTree[1 + apAllowedInfoGroup->iInfoIndex].children
                                            : pInfoTree[0].children;
  bool done = false;
  if (index != 0xffff) {
    BSTObjectArena<TESTopicInfo *, BSTObjectArenaScrapAlloc, 32> sayallA;
    do {
      TESTopicInfo *info = pTopicInfosA[index];
      bool eligible = true;
      bool bDispositionInfoFailure = false;
      if (!info->m_Data.timeUntilReset && !info->pResetGlobal) {
        if (m_Data.subtype == 2 && DAT_145aa4388->HasRumorInfo(info))
          eligible = false;
      } else if (DAT_145aa4388->HasSaidTopicInfo(info))
        eligible = false;
      if (eligible && apAllowedInfoGroup && apAllowedInfoGroup->CanRepeatChildren())
        eligible = !apAllowedInfoGroup->CheckChildInfoSaid(*info);
      if (apSpeaker == DAT_1459d6fd0 && info->GetChallengeLevel())
        DAT_145aa4388->SetChallengeTestInfo(info);
      if (eligible && info->CheckCondition(bDispositionInfoFailure, apSpeaker, apTarget)) {
        abDispositionFailure = false;
        if (info->IsGroup()) {
          unsigned before = apAddToArray->size;
          if (!GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget,
                                         abIsConversation, apPreviousTopic, info) &&
              apAddToArray->size == before) {
            if (!info->CanRepeatChildren())
              eligible = false;
            else {
              info->ClearChildInfoSaidData();
              eligible =
                  GetAllMatchingInfosHelper(apAddToArray, abDispositionFailure, apSpeaker, apTarget,
                                            abIsConversation, apPreviousTopic, info) ||
                  apAddToArray->size != before;
            }
          }
        }
        if (eligible) {
          if (abIsConversation ||
              (apPreviousTopic && !DAT_143716438[apPreviousTopic->m_Data.subtype].category))
            if (info->Flag(5))
              done = true;
          if ((m_Data.flags & 1) && info->Flag(15))
            sayallA.Push(info);
          else {
            if (!apAddToArray->size || info->Flag(1) || info->Flag(5))
              apAddToArray->Add(info);
            if (!info->Flag(1) || info->Flag(5))
              done = true;
          }
        }
      }
      if (!abIsConversation && bDispositionInfoFailure)
        abDispositionFailure = true;
      if (done)
        break;
      index = pInfoTree[1 + index].first;
    } while (index != 0xffff);
    if ((m_Data.flags & 1) && !apAddToArray->size) {
      for (auto info : sayallA) {
        info->m_Data.flags &= 0x7fff;
        apAddToArray->Add(info);
      }
    }
  }
  return done;
}
}   // namespace f4m_14061ba30
