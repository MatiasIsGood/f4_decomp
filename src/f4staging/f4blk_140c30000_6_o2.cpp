// src/f4staging/f4blk_140c30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140c36480
namespace f4m_140c36480 {
extern uint64_t DAT_145aa4388;
extern uint64_t FUN_140152c90(uint32_t);
extern void FUN_140c37140(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_140c4b800(uint64_t);

void FUN_140c36480(uint64_t argument1,int argument2,int argument3,uint64_t argument4)
{
  bool value1;
  char value2;
  int64_t value3;
  int64_t *value4;
  int64_t *value5;
  int64_t frame28[2];

  value3 = 0;
  if ((argument2 == 0) && (argument3 == 0)) {
    value1 = true;
  }
  else {
    value1 = false;
    value3 = FUN_140152c90((uint32_t)(argument2));
    if (value3 == 0) {
      return;
    }
    if (*(char *)(value3 + 0x1a) != 'P') {
      return;
    }
  }
  if (*(int *)(DAT_145aa4388 + 0x7e8) == 0) {
    value5 = (int64_t *)0x0;
  }
  else {
    value5 = *(int64_t **)(DAT_145aa4388 + 0x7d8);
  }
  while( true ) {
    if (*(uint32_t *)(DAT_145aa4388 + 0x7e8) == 0) {
      value4 = (int64_t *)0x0;
    }
    else {
      value4 = (int64_t *)
               ((uint64_t)*(uint32_t *)(DAT_145aa4388 + 0x7e8) * 0x10 +
               *(int64_t *)(DAT_145aa4388 + 0x7d8));
    }
    if (value5 == value4) break;
    frame28[0] = *value5;
    frame28[1] = value5[1];
    value2 = (char)FUN_140c4b800((uint64_t)(frame28));
    if ((value2 != '\0') &&
       (((*(int64_t *)(frame28[0] + 8) == value3 && ((int)frame28[1] == argument3)) ||
        ((value1 && (*(char *)(*(int64_t *)(frame28[0] + 8) + 0xf7) == '\x06')))))) {
      FUN_140c37140((uint64_t)(argument1), (uint64_t)(frame28), (uint64_t)(argument4));
    }
    value5 = value5 + 2;
  }
  return;
}
}   // namespace f4m_140c36480

// @f4 0x140c36590
namespace f4m_140c36590 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class TESQuest {
public:
    unsigned int GetFormID() const { return formID; }

private:
    char formState[0x14];
    unsigned int formID;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.pData), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name.pData == name.pData) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value) const {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name) const {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    uint64_t objectState;
    PipboyMemberMap members;
};

class PipboyUInt : public PipboyValue {
public:
    unsigned int GetValue() const { return value; }

private:
    unsigned int value;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    PipboyValue* operator[](unsigned int index) const { return values[index]; }

private:
    PipboyValue** values;
    unsigned int capacity;
    unsigned int size;
};

typedef BSTTuple<TESQuest*, uint64_t> QuestKey;
extern const QuestKey DAT_145a69940;
extern const BSFixedString DAT_145a698e0;
extern const BSFixedString DAT_145a698e8;

class PipboyQuestData {
    PipboyObject* GetQuest(const QuestKey& quest);

    char dataGroup[0xb0];
    PipboyArray* quests;
};

// src: PC_PDB_2019 0x140c36590
PipboyObject* PipboyQuestData::GetQuest(const QuestKey& quest) {
    const unsigned int formID = quest == DAT_145a69940 ? 0 : quest.first->GetFormID();
    for (unsigned int index = 0; index < quests->GetSize(); ++index) {
        const PipboyObject* entry = static_cast<PipboyObject*>((*quests)[index]);
        const unsigned int entryFormID = entry->GetMember<PipboyUInt>(DAT_145a698e0)->GetValue();
        const PipboyUInt* entryInstance = entry->GetMember<PipboyUInt>(DAT_145a698e8);
        if (formID == entryFormID && quest.second == entryInstance->GetValue())
            return static_cast<PipboyObject*>((*quests)[index]);
    }
    return nullptr;
}
}   // namespace f4m_140c36590

// @f4 0x140c36730
namespace f4m_140c36730 {
class TESQuest {
public:
    unsigned char unknown[0xf7];
    unsigned char questType;
};

class BGSQuestObjective {
public:
    void* unknown;
    TESQuest* quest;
};

class BGSInstancedQuestObjective {
public:
    bool operator==(const BGSInstancedQuestObjective& other) const;

    BGSQuestObjective* objective;
    uint32_t instanceID;
    uint32_t state;
};

class BGSInstancedQuestObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BGSInstancedQuestObjective& operator[](uint32_t index) const {
        return static_cast<const BGSInstancedQuestObjective*>(data)[index];
    }
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& crc, const void* __restrict bytes, uint32_t count, uint32_t seed);
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

struct QuestInstanceKey {
    QuestInstanceKey(TESQuest* quest, uint64_t instanceID) : quest(quest), instanceID(instanceID) {}
    QuestInstanceKey(const QuestInstanceKey& other) : quest(other.quest), instanceID(other.instanceID) {}

    bool operator==(const QuestInstanceKey& other) const {
        return quest == other.quest && instanceID == other.instanceID;
    }

    TESQuest* quest;
    uint64_t instanceID;
};

extern const QuestInstanceKey DAT_145a69940;
extern uint64_t DAT_145a69910;

inline QuestInstanceKey GetQuestInstanceKey(const BGSInstancedQuestObjective* objective) {
    return objective && objective->objective->quest && objective->objective->quest->questType == 6
        ? DAT_145a69940
        : QuestInstanceKey(objective->objective->quest, objective->instanceID);
}

inline void HashKey(uint32_t& crc, const QuestInstanceKey& key) {
    BSCRC32::GenerateCRC(crc, &key, sizeof(key), 0);
}

inline void HashKey(uint32_t& crc, uint64_t key) {
    BSCRC32::GenerateCRC(crc, key, 0);
}

template <class Key, class Value>
class QuestScatterTable {
public:
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* Find(const Key& key) const {
        uint32_t hash;
        HashKey(hash, key);
        const Entry* entry = entries ? entries + ((capacity - 1) & hash) : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    break;
                }
                entry = entry->next;
                if (entry && entry == sentinel) {
                    return nullptr;
                }
            } while (entry);
            return entry;
        }
        return nullptr;
    }

    bool GetAt(const Key& key, Value& value) const {
        const Entry* entry = Find(key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    char unknown00[0xc];
    uint32_t capacity;
    char unknown10[8];
    const Entry* sentinel;
    char unknown20[8];
    Entry* entries;
};

class PipboyObject {
public:
    char unknown00[0x18];
    QuestScatterTable<uint64_t, class PipboyArray*> members;
};

class PipboyArray {
public:
    char unknown00[0x18];
    PipboyObject** values;
};

class PipboyQuestData {
    PipboyObject* GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest);

    char unknown00[0xb8];
    QuestScatterTable<QuestInstanceKey, BGSInstancedQuestObjectiveArray*> objectives;
};

// src: PC_PDB_2019 0x140c36730
PipboyObject* PipboyQuestData::GetObjective(const BGSInstancedQuestObjective* objective, PipboyObject* quest) {
    const QuestInstanceKey key = GetQuestInstanceKey(objective);
    BGSInstancedQuestObjectiveArray* instances = nullptr;
    objectives.GetAt(key, instances);
    if (instances) {
        for (uint32_t index = 0; index < instances->size; ++index) {
            if (*objective == (*instances)[index]) {
                PipboyArray* children = nullptr;
                quest->members.GetAt(DAT_145a69910, children);
                return children->values[index];
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140c36730

// @f4 0x140c368f0
namespace f4m_140c368f0 {
// The lookup table the object is resolved in.  src: reasoned name
extern "C" void* DAT_145aa4388;

// Resolves the looked-up object.  src: traced callee
extern "C" void FUN_140ea4cf0(void* table, void* key, void** out);

// Reads the query result for the object.  src: traced callee
extern "C" void FUN_140c392c0(void* object, void* result);

// The lookup key resolved for the object.  src: reasoned name
struct LookupKey {
    void* value;  // 0x00
};

// The query result: the object and the reported value.  src: reasoned name
struct QueryResult {
    void* object;    // 0x00
    uint8_t found;   // 0x08
    uint8_t pad09[0x03];
    uint32_t value;  // 0x0c
};

// The owner holding a state word at 0x0c.  src: reasoned name
struct QueryOwner {
    void* object;       // 0x00
    uint8_t pad08[0x04];
    int32_t state;      // 0x0c
};

// Queries the object's value when it is in a queryable state.
// src: reasoned name
bool QueryOwner_GetValue(QueryOwner* self, uint32_t* out)
{
    bool result = false;

    if ((uint32_t)(self->state - 2) > 3) {
        void* target = NULL;
        LookupKey key;
        key.value = *(void**)((char*)self->object + 8);

        FUN_140ea4cf0(DAT_145aa4388, &key, &target);
        if (target != NULL) {
            QueryResult query;
            query.object = target;
            query.found = 0;
            query.value = 0;
            FUN_140c392c0(self->object, &query);

            if (query.found != 0) {
                *out = query.value;
                result = true;
            }
        }
    }

    return result;
}
}   // namespace f4m_140c368f0

// @f4 0x140c36990
namespace f4m_140c36990 {
// FUN_140c36990: finds the Pipboy entry for a reference, then for every child value either
// stores a new integer value (when the reference's count is known) or clears it.

struct PipboyKey
{
    PipboyKey() {}
    PipboyKey(void* o, uint64_t i) : object(o), index(i) {}
    PipboyKey(const PipboyKey& other) : object(other.object), index(other.index) {}
    void* object;                // 00
    uint64_t index;              // 08
};

struct RefForm
{
    uint8_t pad00[0xf7];
    uint8_t formType;            // F7
};

struct RefHolder
{
    uint8_t pad00[0x08];
    RefForm* form;               // 08
};

struct RefEntry
{
    RefHolder* holder;           // 00
    uint32_t index;              // 08
    uint32_t kind;               // 0C
};

struct CountQuery
{
    void* item;                  // 00
    bool found;                  // 08
    int32_t count;               // 0C
};

struct PipboyChildList
{
    uint8_t pad00[0x18];
    void** children;             // 18
};

struct PipboyIntValue
{
    void* vtable;                // 00
    uint8_t pad08[0x10];
    int32_t value;               // 18
};

extern PipboyKey DAT_145a69940;
extern uint8_t DAT_145a69910;
extern uint8_t DAT_145a69918;
extern void* DAT_145aa4388;
extern void* DAT_142d2a650;
extern void* DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void* FUN_140c36590(void* self, PipboyKey key);
PipboyChildList* FUN_140b99210(void* entry, void* name);
void FUN_140ea4cf0(void* map, RefForm** key, void** item);
void FUN_140c392c0(RefHolder* holder, CountQuery* query);
uint32_t FUN_140c04260(PipboyChildList* list);
void FUN_140c47ac0(PipboyIntValue* value, void* parent);
void FUN_140c31a60(void* child, void* name, PipboyIntValue* value);
void FUN_140c313d0(void* child, void* name);

inline void* Allocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline bool GetCount(RefEntry* entry, int32_t& value)
{
    if (entry->kind - 2 > 3)
    {
        void* item = 0;
        RefForm* form = entry->holder->form;
        FUN_140ea4cf0(DAT_145aa4388, &form, &item);
        if (item)
        {
            CountQuery query;
            query.item = item;
            query.found = false;
            query.count = 0;
            FUN_140c392c0(entry->holder, &query);
            if (query.found)
            {
                value = query.count;
                return true;
            }
        }
    }
    return false;
}

void FUN_140c36990(void* self, RefEntry* entry)
{
    void* found = FUN_140c36590(self, entry && entry->holder->form && entry->holder->form->formType == 6 ? DAT_145a69940 : PipboyKey(entry->holder->form, entry->index));
    if (!found)
        return;
    PipboyChildList* list = FUN_140b99210(found, &DAT_145a69910);
    int32_t count;
    bool hasCount = GetCount(entry, count);
    for (uint32_t i = 0; i < FUN_140c04260(list); ++i)
    {
        void* child = list->children[i];
        if (hasCount)
        {
            PipboyIntValue* value = (PipboyIntValue*)Allocate(0x20);
            if (value)
            {
                FUN_140c47ac0(value, child);
                value->vtable = &DAT_142d2a650;
                value->value = count;
            }
            else
            {
                value = 0;
            }
            FUN_140c31a60(child, &DAT_145a69918, value);
        }
        else
        {
            FUN_140c313d0(child, &DAT_145a69918);
        }
    }
}
}   // namespace f4m_140c36990

// @f4 0x140c36ba0
namespace f4m_140c36ba0 {
class TESQuest {
public:
  char questState[0xf7];
  unsigned char type;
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
  unsigned state;
};
extern bool FUN_140568480(const BGSInstancedQuestObjective *,
                          const BGSInstancedQuestObjective &);
struct QuestKey {
  TESQuest *quest;
  unsigned __int64 instance;
  QuestKey(TESQuest *q, unsigned i) : quest(q), instance(i) {}
  QuestKey(const QuestKey &k) : quest(k.quest), instance(k.instance) {}
  bool operator==(const QuestKey &k) const {
    return quest == k.quest && instance == k.instance;
  }
};
extern const QuestKey DAT_145a69940;
extern const unsigned __int64 DAT_145a69910;
extern void FUN_141b10740(unsigned &, const void *, unsigned, unsigned);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
static inline void Hash(unsigned &h, const QuestKey &k) {
  FUN_141b10740(h, &k, sizeof(k), 0);
}
static inline void Hash(unsigned &h, const unsigned __int64 &k) {
  FUN_141b10830(h, k, 0);
}
template <class K, class V> class ScatterMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *allocatorPolicy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(const K &key, V &out) const {
    Entry *found = 0;
    unsigned hash;
    Hash(hash, key);
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && !(entry->key == key)) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
class ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const BGSInstancedQuestObjective &operator[](unsigned i) const {
    return static_cast<BGSInstancedQuestObjective *>(data)[i];
  }
  void Erase(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1,
                sizeof(BGSInstancedQuestObjective));
      --size;
    }
  }
};
class PipboyArray;
extern void FUN_140c04270(PipboyArray *, unsigned);
class PipboyObject {
public:
  char valueState[0x18];
  ScatterMap<unsigned __int64, PipboyArray *> members;
};
class PipboyQuestData {
  char dataGroup[0xb8];
  ScatterMap<QuestKey, ObjectiveArray *> ObjectivesByQuest;
  void RemoveQuest(const BGSInstancedQuestObjective *);
  void RemoveQuestObjective(const BGSInstancedQuestObjective *, PipboyObject *);
  static QuestKey Key(const BGSInstancedQuestObjective *objective) {
    return objective && objective->pObjective->pOwningQuest &&
                   objective->pObjective->pOwningQuest->type == 6
               ? DAT_145a69940
               : QuestKey(objective->pObjective->pOwningQuest,
                          objective->uiInstanceID);
  }
};
// src: PC_PDB_2019 0x140c36ba0
void PipboyQuestData::RemoveQuestObjective(
    const BGSInstancedQuestObjective *apQuestObjective,
    PipboyObject *apQuestData) {
  QuestKey key(Key(apQuestObjective));
  ObjectiveArray *objectives = 0;
  if (!ObjectivesByQuest.Get(key, objectives) || !objectives)
    return;
  if (objectives->size == 1) {
    if (FUN_140568480(apQuestObjective, (*objectives)[0]))
      RemoveQuest(apQuestObjective);
  } else {
    for (unsigned i = 0; i < objectives->size; ++i) {
      if (FUN_140568480(apQuestObjective, (*objectives)[i])) {
        PipboyArray *array = 0;
        apQuestData->members.Get(DAT_145a69910, array);
        FUN_140c04270(array, i);
        objectives->Erase(i);
        break;
      }
    }
  }
}
}   // namespace f4m_140c36ba0
