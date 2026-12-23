// src/f4staging/f4blk_1407f0000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1407f96d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407f96d0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSJobs {
class JobList;
}
class QueuedPromoteQuestTask;
struct QUEST_DATA {
  float fQuestDelayTime;
  unsigned short usFlags;
  unsigned char ucPriority;
  unsigned char ucQuestType;
};

class TESQuest : public TESForm {
public:
  char questState[0xf0 - sizeof(TESForm)];
  QUEST_DATA data;
  char stageData[0x2d0 - 0xf8];
  // Only the pointer inside the task reference is tested here.
  QueuedPromoteQuestTask *spPromoteTask;
  void AddQuestUpdateJob(BSJobs::JobList &);
  void UpdateQuest();
  bool IsSafeToFreeInfos();
  void FreeAllChildData(bool);
  void ClearAliases();
  void RunStartUpStage();
  void StartEnabledScenes();
  bool HasFlag(unsigned bit) const { return (data.usFlags >> bit) & 1; }
  bool IsRunning() const { return HasFlag(0); }
};
extern bool FUN_1405d7b40(TESQuest *);
extern bool FUN_1405d7b70(TESQuest *);
extern void FUN_140436ed0(unsigned);
extern void FUN_1404370b0(unsigned, bool, bool);
extern BSSpinLock DAT_145a57ff0;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct QuestMemoryScope {
  unsigned previous;
  QuestMemoryScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x6c; }
  ~QuestMemoryScope() { DAT_146a8c9c0 = previous; }
};
enum VisitAction { Stop, Continue };
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  class Iterator : public IteratorBase {
  public:
    TESQuest **current;
    Iterator(const QuestArray &array, unsigned index) {
      if (!array.size)
        current = 0;
      else
        current = array.items() + index;
    }
    Iterator(TESQuest **p) : current(p) {}
    Iterator(const Iterator &it) : current(it.current) {}

    Iterator &operator++() {
      ++current;
      return *this;
    }
    TESQuest *&operator*() const { return *current; }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() const {
    TESQuest **first;
    if (!size)
      first = 0;
    else
      first = items();
    return Iterator(first);
  }
  Iterator end() const { return Iterator(!size ? 0 : items() + size); }
  __forceinline Iterator erase(Iterator where) {
    unsigned index = static_cast<unsigned>(where.current - items());
    unsigned remaining = size - index - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - count, count, sizeof(TESQuest *));
    --size;
    return Iterator(*this, index);
  }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      const unsigned allocSize = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, allocSize, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
  template <class Visitor>
  __forceinline void ConditionalRemove(const Visitor &visit) {
    VisitAction action = Continue;
    Iterator it = begin();
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it, remove);
      if (remove)
        it = erase(it);
      else
        ++it;
    }
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct StoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSStoryTeller {
public:
  void *eventSink, *singleton;
  StoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  void UpdateRunningQuests(BSJobs::JobList *apJobList);

  struct StartQueued {
    BGSStoryTeller *owner;
    bool &bqueststatechange;
    __forceinline VisitAction operator()(TESQuest *&quest, bool &remove) const {
      remove = !quest->IsRunning();
      if (remove) {
        owner->ShutDownQuestHelper(*quest);
      } else {
        if (!quest->HasFlag(7) && !quest->spPromoteTask) {
          FUN_140436ed0(quest->GetFormID());
          quest->data.usFlags |= 0x80;
          quest->RunStartUpStage();
        }
        if (quest->HasFlag(7) && !owner->IsQuestWaitingOnStage(*quest)) {
          remove = bqueststatechange = true;
          quest->data.usFlags &= ~0x80;
          quest->StartEnabledScenes();
          owner->RunningQuestsA.push(quest);
          FUN_1404370b0(quest->GetFormID(), true, false);
        }
      }
      return Continue;
    }
  };

protected:
  void ShutDownQuestHelper(TESQuest &);
  bool IsQuestWaitingOnStage(const TESQuest &) const;
};
// The stop visitor receives a single capture, the owning story teller.
struct StopQuestVisitor {
  BGSStoryTeller *owner;
};
extern void FUN_1407fc050(QuestArray &, const StopQuestVisitor &, bool);
typedef int QuestComparison(TESQuest *const &, TESQuest *const &);
extern int FUN_1405d6e90(TESQuest *const &, TESQuest *const &);
extern void FUN_1407fbb30(QuestArray &, unsigned, unsigned, QuestComparison &);

static __forceinline void SortQuests(QuestArray &quests) {
  if (quests.size > 1) {
    for (int i = static_cast<int>(quests.size / 2) - 1; i >= 0; --i)
      FUN_1407fbb30(quests, i, quests.size, FUN_1405d6e90);
    for (int i = static_cast<int>(quests.size) - 1; i > 0; --i) {
      TESQuest *&front = quests.items()[0];
      TESQuest *&back = quests.items()[i];
      TESQuest *value = front;
      front = back;
      back = value;
      FUN_1407fbb30(quests, 0, i, FUN_1405d6e90);
    }
  }
}

// src: PC_PDB_2019 0x1407f96d0
void BGSStoryTeller::UpdateRunningQuests(BSJobs::JobList *apJobList) {
  QuestMemoryScope context;
  BSAutoLock<BSSpinLock> lock(DAT_145a57ff0);
  bool bqueststatechange = false;
  RunningQuestsA.ConditionalRemove(
      [this, &bqueststatechange](TESQuest *&quest,
                                 bool &remove) -> VisitAction {
        remove = !quest->IsRunning();
        if (remove) {
          ShutDownQuestHelper(*quest);
          bqueststatechange = true;
        }
        return Continue;
      });
  for (TESQuest *&quest : RunningQuestsA) {
    if (quest->IsRunning() && quest->HasFlag(15)) {
      if (apJobList)
        quest->AddQuestUpdateJob(*apJobList);
      else
        quest->UpdateQuest();
    }
  }
  InfoClearQuestsA.ConditionalRemove(
      [](TESQuest *&quest, bool &remove) -> VisitAction {
        if (quest->IsSafeToFreeInfos()) {
          quest->FreeAllChildData(false);
          if (!quest->IsRunning())
            quest->ClearAliases();
          remove = true;
        } else {
          remove = quest->IsRunning() && !quest->HasFlag(14);
        }
        return Continue;
      });
  {
    StopQuestVisitor visit = {this};
    FUN_1407fc050(QueuedStopQuestsA, visit, true);
  }
  StartQueued visitStartQueued = {this, bqueststatechange};
  QueuedStartQuestsA.ConditionalRemove(visitStartQueued);
  if (bqueststatechange) {
    SortQuests(RunningQuestsA);
    HelloTopicQuestsA.clear();
    GreetingTopicQuestsA.clear();
    for (TESQuest *&quest : RunningQuestsA) {
      if (FUN_1405d7b40(quest))
        HelloTopicQuestsA.push(quest);
      if (FUN_1405d7b70(quest))
        GreetingTopicQuestsA.push(quest);
    }
  }
}
}   // namespace f4m_1407f96d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
