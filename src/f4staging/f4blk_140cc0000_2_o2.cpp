// src/f4staging/f4blk_140cc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140cc2830
namespace f4m_140cc2830 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140cc2830
{
    explicit ScopedMemoryContext_140cc2830(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140cc2830() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSReadWriteLock
{
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140cc2830
{
    explicit BSAutoWriteLock_140cc2830(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140cc2830() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Capture_140cc2830
{
    int* value;
};

extern BSReadWriteLock DAT_145a6d678;
extern char DAT_1437895d8;
void FUN_140cc9fd0(void* table, Capture_140cc2830* capture) throw();

void FUN_140cc2830(int value)
{
    ScopedMemoryContext_140cc2830 memoryContext(0x2f);
    BSAutoWriteLock_140cc2830 guard(&DAT_145a6d678);
    Capture_140cc2830 capture = { &value };
    FUN_140cc9fd0(&DAT_1437895d8, &capture);
}
}   // namespace f4m_140cc2830

// @f4 0x140cc28b0
namespace f4m_140cc28b0 {
struct TESObjectREFR; // src: PDB 1.10.155

// The radio manager's shared state lock ('anonymous namespace'::RadioStateLock) // src: PDB 1.10.155
extern unsigned char DAT_145a6d678[];

// BSReadWriteLock::LockForRead // src: PDB 1.10.155
void __fastcall FUN_141b10930(void *aLock);

// BSReadWriteLock::UnlockRead // src: PDB 1.10.155
void __fastcall FUN_141b10bf0(void *aLock);

// TESObjectREFR::GetHandle: fills the handle slot and returns it // src: PDB 1.10.155
uint32_t *__fastcall FUN_140411410(TESObjectREFR *arRef, uint32_t *auHandle);

// 'anonymous namespace'::GetFirstActiveReceiver: the first receiver listening to this transmitter handle // src: PDB 1.10.155
void *__fastcall FUN_140cc4a00(uint32_t *auHandle);

// RadioManager::GetIsAnyoneListening // src: PDB 1.10.155
bool __fastcall FUN_140cc28b0(TESObjectREFR *arTransmitterRef)
{
    FUN_141b10930(DAT_145a6d678);

    uint32_t uTransmitterHandle;
    bool bListening = FUN_140cc4a00(FUN_140411410(arTransmitterRef, &uTransmitterHandle)) != nullptr;

    FUN_141b10bf0(DAT_145a6d678);
    return bListening;
}
}   // namespace f4m_140cc28b0

// @f4 0x140cc2900
namespace f4m_140cc2900 {
class BSReadWriteLock;

extern BSReadWriteLock DAT_145a6d678;
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
struct TESObjectREFR;
struct Handle {
  unsigned value;
};
extern Handle *FUN_140411410(TESObjectREFR *, Handle *);
struct BSSoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
extern bool FUN_141ac8150(const BSSoundHandle *);
extern bool FUN_141ac81a0(const BSSoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
namespace RadioManager {
// src: PC_PDB_2019 0x140cc2900
bool GetIsSceneSoundPlayingNow(unsigned auiSceneID, TESObjectREFR &arTransmitterRef) {
  bool result = false;
  FUN_141b10930(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(FUN_140411410(&arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    FUN_141b107a0(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    result = FUN_141ac8150(&handles.second) || FUN_141ac81a0(&handles.second);
  }
  FUN_141b10bf0(&DAT_145a6d678);
  return result;
}
}
}   // namespace f4m_140cc2900

// @f4 0x140cc2b30
namespace f4m_140cc2b30 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
                } while (entry && entry != sentinel);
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
    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool IsEmpty() const { return table.size == table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), sState(0) {}
    bool IsPlaying() const;
    bool IsPaused() const;

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t sState;
};

struct SceneHandles {
    BSSoundHandle First;
    BSSoundHandle Second;
};

class SceneChannel {
public:
    bool HasHandles() const { return Map.GetSize() != 0; }
    bool HasSound(bool& abPaused);

    void FUN_140cc3780(SceneHandles& handles); // GetBestHandles

    BSTHashMap<uint64_t, uint64_t, BSTDefaultScatterTable> Map;
    uint64_t unk30;
    uint32_t unk38;
    bool bForceSound;
};

inline bool SceneChannel::HasSound(bool& abPaused)
{
    SceneHandles handles;
    FUN_140cc3780(handles);
    bool bplaying = handles.Second.IsPlaying();
    bool bpaused = handles.Second.IsPaused();
    abPaused = bpaused;
    return bplaying || bpaused;
}

typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneChannelMap;

extern BSReadWriteLock DAT_145a6d678;
extern BSTHashMap<BSPointerHandle<TESObjectREFR>, SceneChannelMap*, BSTDefaultScatterTable> DAT_1437895d0;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc2b30
void GetSceneSoundState(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, bool& arbHasSoundToPlay, bool& arbPaused)
{
    bool bpaused = false;
    DAT_145a6d678.LockForRead();
    SceneChannelMap* pchannels;
    SceneChannel* pchannel;
    arbHasSoundToPlay = DAT_1437895d0.GetAt(arTransmitterRef.GetHandle(), pchannels) && pchannels->GetAt(auiSceneID, pchannel) && (pchannel->bForceSound || (pchannel->HasHandles() && pchannel->HasSound(bpaused)));
    arbPaused = bpaused;
    DAT_145a6d678.UnlockRead();
}
}
}   // namespace f4m_140cc2b30

// @f4 0x140cc2ce0
namespace f4m_140cc2ce0 {
extern BSSpinLock DAT_145a6d678;
extern void FUN_141b10930(BSSpinLock *);
extern void FUN_141b10bf0(BSSpinLock *);
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *FUN_140411410(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern bool FUN_141ac81f0(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
unsigned FUN_140cc2ce0(unsigned id, Reference *ref) {
  unsigned result = ~0u;
  FUN_141b10930(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(FUN_140411410(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    FUN_141b107a0(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    if (FUN_141ac81f0(&pair.second))
      result = group->result;
  }
  FUN_141b10bf0(&DAT_145a6d678);
  return result;
}
}   // namespace f4m_140cc2ce0

// @f4 0x140cc2f00
namespace f4m_140cc2f00 {
extern BSSpinLock DAT_145a6d678;
extern void FUN_141b10930(BSSpinLock *);
extern void FUN_141b10bf0(BSSpinLock *);
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *FUN_140411410(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern void *FUN_141ac8600(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> DAT_1437895d0;
void *FUN_140cc2f00(unsigned id, Reference *ref) {
  void *result = 0;
  FUN_141b10930(&DAT_145a6d678);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (DAT_1437895d0.get(FUN_140411410(ref, &handle)->value, groups) &&
      groups->get(id, group) && group->size() != 0) {
    SoundPair pair;
    unsigned hash;
    FUN_141b107a0(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      pair = found->value;
    if (!valid)
      group->first(pair);
    result = FUN_141ac8600(&pair.second);
  }
  FUN_141b10bf0(&DAT_145a6d678);
  return result;
}
}   // namespace f4m_140cc2f00
