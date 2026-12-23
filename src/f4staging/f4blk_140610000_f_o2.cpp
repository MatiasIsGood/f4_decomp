// src/f4staging/f4blk_140610000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14061f040
namespace f4m_14061f040 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14061f040(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14061f040

// @f4 0x14061f0a0
namespace f4m_14061f0a0 {
// FUN_14061f0a0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14061f0a0;

class Checker_14061f0a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14061f0a0* a_item);  // 20
};

struct Callback_14061f0a0 {
    bool*              result;   // 00
    Checker_14061f0a0* checker;  // 08

    uint32_t FUN_14061f0a0(void* a_key, Item_14061f0a0* a_item);
};

uint32_t Callback_14061f0a0::FUN_14061f0a0(void* a_key, Item_14061f0a0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14061f0a0

// @f4 0x14061f100
namespace f4m_14061f100 {
extern "C" void FUN_140611e00(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14061f100 {
    Node_14061f100* next;
    Node_14061f100* prev;
};

struct List_14061f100 {
    Node_14061f100* head;
};

extern "C" void FUN_14061f100(List_14061f100* self)
{
    Node_14061f100* node = self->head;
    if (node != nullptr) {
        Node_14061f100* next;
        do {
            next = node->prev;
            FUN_140611e00(node);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
            node = next;
        } while (next != nullptr);
        self->head = next;
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14061f100

// @f4 0x14061f310
namespace f4m_14061f310 {
struct Member38
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x30];
	Member38 k38;
	unsigned __int64 u48;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142cbdc98[];
void FUN_14072aa00(void* apThis);
void FUN_1406208b0(Object* apThis);

Object* FUN_14061f310(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142cbdc98;
	FUN_14072aa00(&apThis->k38);
	apThis->u48 = 0;
	FUN_1406208b0(apThis);
	return apThis;
}
}   // namespace f4m_14061f310

// @f4 0x14061f350
namespace f4m_14061f350 {
struct TESTopicInfo;
struct TopicForm {
  virtual void DeleteForm();
  char formFields[0x18];
};
struct TopicConditions {
  void *head;
  void FUN_14072aa20();
};
struct TopicResponses {
  void *head;
  void FUN_14061f100();
};
struct TESTopicInfo : TopicForm {
  void *topic;
  void *sharedInfo;
  void *responses;
  TopicConditions conditions;
  void *data;
  TopicResponses responseData;
  void FUN_140620920();
  void FUN_140621210();
  virtual ~TESTopicInfo();
};
extern void FUN_140152030(TopicForm *);
extern void FUN_141b10830(unsigned *, TESTopicInfo *, unsigned);

template <class Value> struct TopicEntry {
  TESTopicInfo *key;
  Value value;
  TopicEntry *next;
};
struct TopicLinkPair {
  void *first, *second;
};
template <class Value> struct TopicMap {
  typedef TopicEntry<Value> Entry;
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned hashKey(TESTopicInfo *key) {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
  }
  Entry *bucket(unsigned hash) const {
    return entries + (size_t(capacity - 1) & hash);
  }
};
struct ErasePolicy {};
extern TopicMap<void *> DAT_143717aa0, DAT_143717ad0, DAT_143717b60,
    DAT_143717b30, DAT_143717b90;
extern TopicMap<TopicLinkPair> DAT_143717b00;
extern bool FUN_140624860(TopicMap<void *> *, TopicEntry<void *> *, unsigned,
                          TESTopicInfo *const &, const ErasePolicy &);

// src: RTTI and the form's deleting destructor
TESTopicInfo::~TESTopicInfo() {
  FUN_140620920();
  FUN_140621210();
  {
    TESTopicInfo *key = this;
    unsigned hash;
    ErasePolicy policy;
    FUN_141b10830(&hash, key, 0);
    FUN_140624860(&DAT_143717aa0, DAT_143717aa0.entries, hash, key, policy);
  }

  {
    auto &table = DAT_143717ad0;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b00;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b60;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b30;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = DAT_143717b90;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
  responseData.FUN_14061f100();
  conditions.FUN_14072aa20();
  FUN_140152030(this);
}
}   // namespace f4m_14061f350

// @f4 0x14061f6b0
namespace f4m_14061f6b0 {
class TESTopicInfo {
public:
    static void KillSDM();
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

class BSFixedStringCS { public: const char *data; ~BSFixedStringCS(); };
class BGSLocalizedString : public BSFixedStringCS {};
struct TOPIC_INFO_SCENEDATA { unsigned scene, phase; };
struct TOPIC_INFO_QUESTSTAGEDATA { unsigned quest, stage; };
enum CHARISMA_CHALLENGE_SUCCESS : unsigned;
template<class T, class A> class BSTArray;
typedef BSTArray<unsigned, BSTArrayHeapAllocator> ResponseArray;

extern void FUN_140625c30(void *, void *, bool);
extern void FUN_14062be20(TESTopicInfo const * const &, BGSLocalizedString const &);
extern void FUN_14062bdf0(TESTopicInfo const * const &, TOPIC_INFO_SCENEDATA const &);
extern void FUN_14062be10(TESTopicInfo const * const &, BSFixedString const &);
extern void FUN_14062be00(TESTopicInfo const * const &, TOPIC_INFO_QUESTSTAGEDATA const &);
extern void FUN_14062bdb0(TESTopicInfo const * const &, ResponseArray * const &);
extern void FUN_14062be50(TESTopicInfo const * const &, CHARISMA_CHALLENGE_SUCCESS const &);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.visit();
      next = 0;
      value.destroy();
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
extern char DAT_143717a70[];
struct TopicLocalized {
  const TESTopicInfo *key;
  BGSLocalizedString data;
  void visit() { FUN_14062be20(key, data); }
  void destroy() { data.~BGSLocalizedString(); }
};
extern ScatterTable<TopicLocalized> DAT_143717aa0;
struct TopicScene {
  const TESTopicInfo *key;
  TOPIC_INFO_SCENEDATA data;
  void visit() { FUN_14062bdf0(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicScene> DAT_143717ad0;
struct TopicFixed {
  const TESTopicInfo *key;
  BSFixedString data;
  size_t storage;
  void visit() { FUN_14062be10(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicFixed> DAT_143717b00;
struct TopicQuestStage {
  const TESTopicInfo *key;
  TOPIC_INFO_QUESTSTAGEDATA data;
  void visit() { FUN_14062be00(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicQuestStage> DAT_143717b60;
struct TopicResponses {
  const TESTopicInfo *key;
  ResponseArray * data;
  void visit() { FUN_14062bdb0(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicResponses> DAT_143717b30;
struct TopicChallenge {
  const TESTopicInfo *key;
  CHARISMA_CHALLENGE_SUCCESS data;
  void visit() { FUN_14062be50(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicChallenge> DAT_143717b90;
// src: PC_PDB_2019 0x14061f6b0
void TESTopicInfo::KillSDM() {
    struct ResponseDeleter {} deleter;
    FUN_140625c30(DAT_143717a70, &deleter, true);
  if (DAT_143717aa0.entries) {
    DAT_143717aa0.destroyEntries();
    DAT_143717aa0.releaseStorage();
  } else {
    DAT_143717aa0.capacity = 0;
  }
  DAT_143717aa0.resetFreeSlots();
  if (DAT_143717ad0.entries) {
    DAT_143717ad0.destroyEntries();
    DAT_143717ad0.releaseStorage();
  } else {
    DAT_143717ad0.capacity = 0;
  }
  DAT_143717ad0.resetFreeSlots();
  if (DAT_143717b00.entries) {
    DAT_143717b00.destroyEntries();
    DAT_143717b00.releaseStorage();
  } else {
    DAT_143717b00.capacity = 0;
  }
  DAT_143717b00.resetFreeSlots();
  if (DAT_143717b60.entries) {
    DAT_143717b60.destroyEntries();
    DAT_143717b60.releaseStorage();
  } else {
    DAT_143717b60.capacity = 0;
  }
  DAT_143717b60.resetFreeSlots();
  if (DAT_143717b30.entries) {
    DAT_143717b30.destroyEntries();
    DAT_143717b30.releaseStorage();
  } else {
    DAT_143717b30.capacity = 0;
  }
  DAT_143717b30.resetFreeSlots();
  if (DAT_143717b90.entries) {
    DAT_143717b90.destroyEntries();
    DAT_143717b90.releaseStorage();
  } else {
    DAT_143717b90.capacity = 0;
  }
  DAT_143717b90.resetFreeSlots();
}
}   // namespace f4m_14061f6b0
