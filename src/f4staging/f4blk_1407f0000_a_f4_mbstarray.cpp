// src/f4staging/f4blk_1407f0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x1407fa000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407fa000 {
#define BSTARRAY_SPECIAL_MEMBERS
class TESQuest;
extern bool FUN_1405d7b40(TESQuest *);
extern bool FUN_1405d7b70(TESQuest *);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  class Iterator {
  public:
    TESQuest **current;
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
  bool empty() const { return size == 0; }
  Iterator begin() const { return Iterator(empty() ? 0 : items()); }
  Iterator end() const { return Iterator(empty() ? 0 : items() + size); }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
};
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
};
class BGSStoryEvent {
  char eventData[56];

public:
  void LoadGame(BGSLoadGameBuffer *);
};
class BGSStoryEventArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
};
struct StageItem {
  unsigned stage, item;
};
struct StageArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
  void resize(unsigned count) {
    if (!count)
      clear();
    else if (count != size && count > capacity) {
      bool success;
      if (!capacity)
        success = Allocate(count, sizeof(StageItem));
      else
        success = Reallocate(count, size, 0, 0, sizeof(StageItem));
      if (!success)
        return;
    }
    size = count;
  }
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
extern void FUN_14038b330(void *);
struct StageTable {
  struct Entry {
    unsigned key;
    StageArray *value;
    Entry *next;
    void init(const unsigned &id, StageArray *stages, Entry *link) {
      key = id;
      value = stages;
      next = link;
    }
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(unsigned key) {
    unsigned result;
    FUN_141b107a0(result, key, 0);
    return result;
  }
  size_t bucket(unsigned hashValue) const {
    return (capacity - 1) & size_t(hashValue);
  }
  __forceinline Entry *lookup(unsigned h, const unsigned &key) const {
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + bucket(h);
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    return found;
  }
  bool find(const unsigned &key, StageArray *&stages) const {
    Entry *found = lookup(hash(key), key);
    bool ok = found != 0;
    if (ok)
      stages = found->value;
    return ok;
  }
  __forceinline bool setAt(Entry *storage, unsigned h, const unsigned &key,
                           StageArray *value) {
    if (storage) {
      unsigned mask = capacity - 1;
      Entry *slot = storage + (size_t(h) & mask);
      if (!slot->next) {
        slot->init(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *match = slot;
      do {
        if (match->key == key) {
          match->value = value;
          return true;
        }
        match = match->next;
      } while (match != sentinel);
      Entry *empty = 0;
      const unsigned remaining = freeCount;
      if (remaining) {
        do {
          lastFree = (lastFree - 1) & mask;
          Entry *candidate = storage + lastFree;
          if (!candidate->next)
            empty = candidate;
        } while (!empty);
        freeCount = remaining - 1;
        Entry *home = storage + bucket(hash(slot->key));
        if (slot == home) {
          empty->init(key, value, slot->next);
          slot->next = empty;
        } else {
          while (home->next != slot)
            home = home->next;
          memcpy_s(empty, sizeof(Entry), slot, sizeof(Entry));
          home->next = empty;
          slot->init(key, value, sentinel);
        }
        return true;
      }
    }
    return false;
  }
  __forceinline void set(unsigned const &key, StageArray *value) {
    unsigned h = hash(key);
    while (!setAt(entries, h, key, value))
      FUN_14038b330(this);
  }
};
struct ScopedMemoryContext {
  unsigned saved;
  ScopedMemoryContext(unsigned tag) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = tag;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
};

class BGSStoryTeller {
  void *eventSink, *singleton;
  BGSStoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  bool bStartUpQuestsInitted;
  struct {
    void *traits;
    StageTable table;
  } QuestStageWaitMap;

public:
  void LoadGame(BGSLoadGameBuffer *);
};
extern void FUN_1407fb670(BGSLoadGameBuffer *, QuestArray &);
extern void FUN_1405ddde0();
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

// src: PC_PDB_2019 0x1407fa000
void BGSStoryTeller::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x6c);
  unsigned uicount = 0;
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    ImmediateEventsA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(ImmediateEventsA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    StoryEventQueueA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(StoryEventQueueA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  FUN_1407fb670(apLoadGameBuffer, QueuedStartQuestsA);
  FUN_1407fb670(apLoadGameBuffer, RunningQuestsA);
  FUN_1407fb670(apLoadGameBuffer, QueuedStopQuestsA);
  unsigned quests = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < quests; ++i) {
    unsigned uiquestID;
    apLoadGameBuffer->LoadFormID(uiquestID);
    StageArray *stages;
    if (QuestStageWaitMap.table.find(uiquestID, stages)) {
      stages->clear();
    } else {
      void *storage =
          MemoryManager::Instance().Allocate(sizeof(StageArray), 0, false);
      stages = new (storage) StageArray;
    }
    const unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    stages->resize(count);
    for (unsigned j = 0; j < count; ++j) {
      StageItem &item = static_cast<StageItem *>(stages->data)[j];
      apLoadGameBuffer->LoadDataEndian(&item.stage, 4, 4);
      apLoadGameBuffer->LoadDataEndian(&item.item, 4, 4);
    }
    QuestStageWaitMap.table.set(uiquestID, stages);
  }
  apLoadGameBuffer->LoadDataEndian(&bStartUpQuestsInitted, 1, 1);
  FUN_1405ddde0();
  SortQuests(RunningQuestsA);
  for (QuestArray::Iterator it = RunningQuestsA.begin(),
                            last = RunningQuestsA.end();
       it != last; ++it) {
    if (FUN_1405d7b40(*it))
      HelloTopicQuestsA.push(*it);
    if (FUN_1405d7b70(*it))
      GreetingTopicQuestsA.push(*it);
  }
}
}   // namespace f4m_1407fa000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407faac0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407faac0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), initialCapacity, sizeof(T));
    }

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140386720
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& firstValue, const Second& secondValue) : first(firstValue), second(secondValue) {}
    BSTTuple(const BSTTuple& o) : first(o.first), second(o.second) {}

    First first;
    Second second;
};

class BGSStoryTeller {
public:
    typedef BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> StageItemArray;

    void AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    BSTHashMap<unsigned int, StageItemArray*, BSTDefaultScatterTable> QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407faac0
void BGSStoryTeller::AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID)
{
    StageItemArray* pitemarray = 0;
    bool found = QuestStageWaitMap.GetAt(auiQuestID, pitemarray) && pitemarray;
    if (!pitemarray)
        pitemarray = new StageItemArray(1);
    pitemarray->Add(BSTTuple<unsigned int, unsigned int>(auiStageID, auiStageItemID));
    if (!found)
        QuestStageWaitMap.SetAt(auiQuestID, pitemarray);
}
}   // namespace f4m_1407faac0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
