// src/f4staging/f4blk_140c30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140c35640
namespace f4m_140c35640 {
enum BSEventNotifyControl { Continue };
class TESQuest {
public:
  char header[20];
  unsigned formID;
  char state[56];
  unsigned instanceID;
  char questInfo[163];
  unsigned char questType;
};
namespace TESQuestEvent {
struct Event {
  int ChangeType;
  TESQuest *pQuest;
};
} // namespace TESQuestEvent
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  char groupData[0x90];
};
class PipboyObject;
class BSFixedString;
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
typedef BSTTuple<TESQuest *, unsigned __int64> QuestKey;
struct PipboyPrimitive {
  struct Methods {
    void *other[5];
    void (*MarkChanged)(PipboyPrimitive *);
  };
  Methods *methods;
  char state[16];
  union {
    bool active;
    unsigned value;
  };
};
class PipboyArray {
public:
  char header[24];
  PipboyObject **elements;
};
class BSTObjectArenaScrapAllocBase {
public:
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};

extern void *FUN_141b138a0(const BSTObjectArenaScrapAlloc *, unsigned);
struct Arena : BSTObjectArenaScrapAlloc {
  BSTObjectArenaScrapAlloc *allocator() { return this; }
  struct Page {
    PipboyObject *data[32];
    Page *next;
  };
  Page *head, **tailLink, *last, *free;
  PipboyObject **back, **front;
  unsigned size;
  Arena()
      : head(0), tailLink(&head), last(0), free(0), back(0), front(0), size(0) {
  }
  void Grow() {
    Page *page = free;
    if (page)
      free = page->next;
    else
      page = static_cast<Page *>(FUN_141b138a0(allocator(), sizeof(Page)));
    if (page) {
      page->next = 0;
      *tailLink = page;
      tailLink = &page->next;
      last = page;
    } else
      last = 0;
  }
  void Add(PipboyObject *value) {
    if (!last || back == last->data + 32) {
      Grow();
      back = reinterpret_cast<PipboyObject **>(last);
      if (!front)
        front = back;
    }
    ++size;
    new (back++) PipboyObject *(value);
  }
  ~Arena();
};
extern void FUN_140c39850(Arena *);
inline Arena::~Arena() { FUN_140c39850(this); }
extern void FUN_140c05110(PipboyDataGroup *);
extern void FUN_140c05130(PipboyDataGroup *);
namespace PlayerCharacterQuestEvent {
struct Event;
}
class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
  PipboyObject *GetQuest(const QuestKey &);

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const TESQuestEvent::Event &,
               BSTEventSource<TESQuestEvent::Event> *);
};
extern QuestKey DAT_145a69940;
extern BSFixedString DAT_145a698f0, DAT_145a69910, DAT_145a698e0, DAT_145a698e8;
extern PipboyPrimitive *FUN_140b99330(PipboyObject *, const BSFixedString &);
extern PipboyArray *FUN_140b99210(PipboyObject *, const BSFixedString &);
extern unsigned FUN_140c04260(const PipboyArray *);
extern PipboyPrimitive *FUN_140b8acf0(PipboyObject *, const BSFixedString &);
struct QuestVisitor {
  const TESQuestEvent::Event &event;
};
extern void FUN_140c38b30(Arena *, QuestVisitor &);
// src: PC_PDB_2019 0x140c35640
BSEventNotifyControl
PipboyQuestData::ProcessEvent(const TESQuestEvent::Event &arEvent,
                              BSTEventSource<TESQuestEvent::Event> *) {
  FUN_140c05110(this);
  if (arEvent.ChangeType == 3) {
    PipboyObject *quest = GetQuest(DAT_145a69940);
    if (quest) {
      PipboyPrimitive *active = FUN_140b99330(quest, DAT_145a698f0);
      if (active->active != true) {
        active->active = true;
        active->methods->MarkChanged(active);
      }
    }
  } else {
    Arena updatedObjects;
    if (arEvent.pQuest && arEvent.pQuest->questType == 6) {
      PipboyObject *quest = GetQuest(DAT_145a69940);
      if (quest) {
        PipboyArray *items = FUN_140b99210(quest, DAT_145a69910);
        if (items)
          for (unsigned i = 0; i < FUN_140c04260(items); ++i) {
            PipboyObject *item = items->elements[i];
            unsigned form = FUN_140b8acf0(item, DAT_145a698e0)->value;
            PipboyPrimitive *inst = FUN_140b8acf0(item, DAT_145a698e8);
            if (form == arEvent.pQuest->formID &&
                inst->value == arEvent.pQuest->instanceID) {
              updatedObjects.Add(item);
            }
          }
      }
    } else {
      QuestKey key = {arEvent.pQuest, arEvent.pQuest->instanceID};
      PipboyObject *quest = GetQuest(key);
      if (quest) {
        updatedObjects.Add(quest);
      }
    }
    QuestVisitor visitor = {arEvent};
    FUN_140c38b30(&updatedObjects, visitor);
  }
  FUN_140c05130(this);
  return Continue;
}
}   // namespace f4m_140c35640

// @f4 0x140c35e90
namespace f4m_140c35e90 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
class BSFixedStringCS {
public:
  explicit BSFixedStringCS(const char *);
  ~BSFixedStringCS();
  const char *data;
};

class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
class PipboyObject : public PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
  char elementsAndTracking[0x80-sizeof(PipboyValue)];
};

struct MemoryManager {
  void *Allocate(unsigned __int64 size, unsigned alignment, bool aligned);
  void Deallocate(void *mem, bool aligned);
};
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

static inline void *AllocateValue(unsigned __int64 size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(size, 0, false);
}
static inline void FreeBlock(void *mem) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(mem, false);
}

struct BSString {
  char *data;
  unsigned short length;
  unsigned short capacity;
  BSString() : data(0), length(0), capacity(0) {}
  BSString(const char *text);
  ~BSString() {
    if (data) {
      FreeBlock(data);
      data = 0;
    }
  }
};
extern bool FUN_140044040(void *self, char const *apString,
                          unsigned __int64 auiMaxLen);
inline BSString::BSString(const char *text) : data(0), length(0), capacity(0) {
  FUN_140044040(this, text, 0);
}

struct TESFullName {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual const char *GetFullName() const;
};

class TESQuest {
public:
    char formState[0x14];
    unsigned formID;
    char formData[0x28-0x18];
    TESFullName fullName;
    char questState[0x50-0x30];
    unsigned uiCurrentInstanceID;
    char questRecords[0xe8-0x54];
    BSFixedString editorID;
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority, ucQuestType;
    bool GetActive() const;
    bool IsCompleted() const { return (static_cast<unsigned char>(usFlags >> 1) & 1) != 0; }
};
class BGSQuestObjective {
public:
    void *displayText;
    TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective *pObjective;
    unsigned uiInstanceID;
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct Objectives : BSTArrayHeapAllocator, BSTArrayBase {
    Objectives() { FUN_141b10fd0(this); FUN_141b10d00(this); }
};
struct QuestKey {
    TESQuest *quest;
    unsigned __int64 instance;
    QuestKey(TESQuest *q, unsigned __int64 id) : quest(q), instance(id) {}
    QuestKey(const QuestKey &other) : quest(other.quest), instance(other.instance) {}
};
extern QuestKey DAT_145a69940;
static inline QuestKey GetKey(const BGSInstancedQuestObjective &objective) {
    TESQuest *quest = objective.pObjective->pOwningQuest;
    return quest && quest->ucQuestType == 6 ? DAT_145a69940 : QuestKey(quest, objective.uiInstanceID);
}
struct PreviousValueHandler {};
struct ObjectiveMap;
extern void FUN_141b10740(unsigned &aiCRC, const void *apData, unsigned aiByteCount, unsigned aInitialValue);
extern bool FUN_140c39080(ObjectiveMap *, void *table, unsigned hash, const QuestKey &key, Objectives *const &value, PreviousValueHandler &handler);
extern void FUN_140c3a5d0(ObjectiveMap *);
struct ObjectiveMap {
    unsigned flags, capacity, freeCount, lastFree;
    void *sentinel, *allocator, *entries;
    __forceinline void Set(QuestKey storedKey, Objectives *const &value) {
        unsigned crc;
        FUN_141b10740(crc, &storedKey, sizeof(storedKey), 0);
        unsigned hash = crc;
        PreviousValueHandler handler;
        while (!FUN_140c39080(this, entries, hash, storedKey, value, handler))
            FUN_140c3a5d0(this);
    }
};
extern PipboyObject &FUN_140c152f0(PipboyArray *self);
extern void FUN_140575430(BSString &aInOutText, const TESQuest *apQuest, unsigned auiInstanceID);
extern void *FUN_140c156a0(PipboyObject *, const BSFixedString &, const BSFixedStringCS &);
extern void *FUN_140c389b0(PipboyObject *, const BSFixedString &, const BSFixedString &);
extern void FUN_140c31a60(PipboyObject *, const BSFixedString &, PipboyValue *);
extern void *FUN_140c15550(PipboyObject *, const BSFixedString &, const unsigned &);
extern void FUN_1405dd7e0(const TESQuest *, BSString &, unsigned);
extern BSFixedString DAT_145a698d0, DAT_145a698d8, DAT_145a698e0, DAT_145a698e8;
extern BSFixedString DAT_145a698f0, DAT_145a698f8, DAT_145a69908, DAT_145a69910, DAT_145a69920, DAT_145a69928;
extern const char DAT_142c4bb83[];
template<class T> static __forceinline void AddPrimitive(PipboyObject &owner, const BSFixedString &name, T value) {
    void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<T>));
    PipboyPrimitiveValue<T> *member = mem ? new (mem) PipboyPrimitiveValue<T>(&owner, value) : 0;
    FUN_140c31a60(&owner, name, member);
}
class PipboyQuestData {
    char dataGroup[0xa8];
    unsigned uiSortIndex;
    PipboyArray &rQuestArray;
    struct { void *base; ObjectiveMap kernel; } ObjectivesByQuest;
    void PopulateObjectivesData(int aiQuestId, unsigned aiInstanceId, PipboyArray *apObjectiveArray);
    PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *apQuestObjective);
};

// src: PC_PDB_2019 0x140c35e90
PipboyObject *PipboyQuestData::GenerateStandardQuest(const BGSInstancedQuestObjective *apQuestObjective) {
    TESQuest *quest = apQuestObjective->pObjective->pOwningQuest;
    void *storage = AllocateValue(sizeof(Objectives));
    Objectives *list = storage ? new (storage) Objectives : 0;
    ObjectivesByQuest.kernel.Set(GetKey(*apQuestObjective), list);
    PipboyObject &object = FUN_140c152f0(&rQuestArray);
    BSString strquestTitle(quest->fullName.GetFullName());
    FUN_140575430(strquestTitle, quest, apQuestObjective->uiInstanceID);
    FUN_140c156a0(&object, DAT_145a698d0, BSFixedStringCS(strquestTitle.data ? strquestTitle.data : DAT_142c4bb83));
    FUN_140c389b0(&object, DAT_145a698d8, BSFixedString(quest->editorID));
    AddPrimitive(object, DAT_145a698e0, quest->formID);
    AddPrimitive(object, DAT_145a698e8, apQuestObjective->uiInstanceID);
    AddPrimitive(object, DAT_145a698f0, quest->GetActive() && quest->uiCurrentInstanceID == apQuestObjective->uiInstanceID);
    AddPrimitive(object, DAT_145a698f8, !quest->IsCompleted() && quest->uiCurrentInstanceID == apQuestObjective->uiInstanceID);
    AddPrimitive(object, DAT_145a69908, static_cast<unsigned>(quest->ucQuestType));
    FUN_140c15550(&object, DAT_145a69920, uiSortIndex);
    --uiSortIndex;
    BSString strquestDesc;
    FUN_1405dd7e0(quest, strquestDesc, apQuestObjective->uiInstanceID);
    FUN_140c156a0(&object, DAT_145a69928, BSFixedStringCS(strquestDesc.data ? strquestDesc.data : DAT_142c4bb83));
    void *mem = AllocateValue(sizeof(PipboyArray));
    PipboyArray *objectives = mem ? new (mem) PipboyArray(&object) : 0;
    FUN_140c31a60(&object, DAT_145a69910, objectives);
    PopulateObjectivesData(quest->formID, apQuestObjective->uiInstanceID, objectives);
    return &object;
}
}   // namespace f4m_140c35e90
