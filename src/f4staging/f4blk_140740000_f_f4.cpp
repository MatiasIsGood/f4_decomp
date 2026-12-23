// src/f4staging/f4blk_140740000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14074f3c0
namespace f4m_14074f3c0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formState[0x18];
};

class BSNavmeshInfo {
public:
    unsigned int GetFormID() const { return formID; }

private:
    unsigned int formID;
};

class NavMeshInfo : public BSNavmeshInfo {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual ~IVisitor();
        virtual BSContainer::ForEachResult Visit(BSNavmeshInfo* info) = 0;
    };

    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*>* infos);
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo* start, BSTArray<BSNavmeshInfo*>* infos);
    virtual void ForEach(IVisitor& visitor);

private:
    unsigned char interfaceState[8];
};

template <class Key, class Value> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

public:
    class Iterator {
    public:
        Iterator(Entry* current, Entry* end) : current(current), end(end) {}
        explicit Iterator(Entry* end) : current(end), end(end) {}

        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator& operator++()
        {
            do {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        Value GetValue() const
        {
            Value value = nullptr;
            if (current)
                value = current->value;
            return value;
        }

    private:
        Entry* current;
        Entry* end;
    };

    Iterator begin() const
    {
        Entry* storage = entries;
        Entry* current = nullptr;
        Entry* limit = nullptr;
        if (storage) {
            current = storage;
            limit = storage + capacity;
            bool finished;
            do {
                finished = current >= limit || current->next != nullptr;
                if (!finished)
                    ++current;
            } while (!finished);
        }
        return Iterator(current, limit);
    }

    Iterator end() const { return Iterator(entries ? entries + capacity : nullptr); }

private:
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;
};

class PrecomputedNavmeshInfoPathMap {
    unsigned char state[0x48];
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
public:
    virtual void ForEach(IVisitor& visitor);

private:
    PrecomputedNavmeshInfoPathMap precomputedPaths;
    bool precomputedPathsReady;
    BSTArray<BSNavmeshInfo*> loadedInfos;
    unsigned char loadedInfoState[8];
    BSTHashMap<unsigned int, NavMeshInfo*> meshInfos;
    unsigned char cellKeyMap[0x30];
    BSReadWriteLock meshInfosLock;
    bool cellKeyMapReady;
};

// src: PC_PDB_2019 0x14074f3c0
void NavMeshInfoMap::ForEach(IVisitor& visitor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(meshInfosLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    auto it = meshInfos.begin();
    while (it != meshInfos.end() && result == BSContainer::kContinue) {
        result = visitor.Visit(it.GetValue());
        ++it;
    }
}
}   // namespace f4m_14074f3c0

// @f4 0x14074f4d0
namespace f4m_14074f4d0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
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

// @f4-second-body 0x140751d50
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo {
public:
    unsigned int GetID() const { return uiID; }

    unsigned int uiID;
};

class NavMeshInfo : public BSNavmeshInfo {
};

class NavMeshInfoMap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void SetChanged(bool abChanged);

    void AddNavMeshInfo(NavMeshInfo* apNavMeshInfo);

private:
    void AddInfoToCellKeyMap(BSNavmeshInfo* apInfo);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable> InfoMap;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    BSReadWriteLock MapLock;
    bool bInit;
};

// src: PC_PDB_2019 0x14074f4d0
void NavMeshInfoMap::AddNavMeshInfo(NavMeshInfo* apNavMeshInfo)
{
    AutoMemContext context(0x49);
    BSAutoWriteLock lock(MapLock);

    InfoMap.table.SetAt(apNavMeshInfo->GetID(), apNavMeshInfo);
    if (bInit)
        AddInfoToCellKeyMap(apNavMeshInfo);
    SetChanged(true);
}
}   // namespace f4m_14074f4d0

// @f4 0x14074f610
namespace f4m_14074f610 {
class BSReadWriteLock {
  unsigned state[2];
};
extern void FUN_141b109b0(BSReadWriteLock *self);
extern void FUN_141b10c00(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 73; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct WriteLockGuard {
  BSReadWriteLock *lock;
  explicit WriteLockGuard(BSReadWriteLock &l) : lock(&l) {
    FUN_141b109b0(lock);
  }
  ~WriteLockGuard() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class BSNavmeshInfo;
template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned size() const { return capacity - freeCount; }
};
class NavMeshInfoMap;
extern void FUN_140750ee0(NavMeshInfoMap *self, BSNavmeshInfo *apNavMeshInfo);
class NavMeshInfoMap {
  struct Methods {
    void *formMethods[41];
    void (*SetAltered)(NavMeshInfoMap *, bool);
  } *methods;
  char formAndStaleData[0x90];
  BSTHashMap<unsigned, BSNavmeshInfo *> InfoMap;
  BSTHashMap<unsigned __int64, void *> CKNavMeshInfoMap;
  BSReadWriteLock MapLock;

public:
  void RemoveNavMeshInfo(unsigned auiNavMeshID);
};

// src: PC_PDB_2019 0x14074f610
void NavMeshInfoMap::RemoveNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteLockGuard guard(MapLock);
  typedef BSTHashMap<unsigned, BSNavmeshInfo *>::Entry Entry;
  unsigned hash;
  FUN_141b107a0(hash, auiNavMeshID, 0);
  Entry *found = 0;
  if (InfoMap.entries) {
    Entry *cursor = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiNavMeshID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != InfoMap.sentinel);
    }
  }
  bool hit = found != 0;
  BSNavmeshInfo *info;
  if (hit)
    info = found->value;
  if (hit) {
    unsigned eraseHash;
    FUN_141b107a0(eraseHash, auiNavMeshID, 0);
    if (InfoMap.entries) {
      Entry *entry =
          InfoMap.entries + ((InfoMap.capacity - 1) & size_t(eraseHash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == auiNavMeshID) {
            Entry *next = entry->next;
            if (next == InfoMap.sentinel) {
              if (previous)
                previous->next = InfoMap.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++InfoMap.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != InfoMap.sentinel);
      }
    }
    if (CKNavMeshInfoMap.size())
      FUN_140750ee0(this, info);
    methods->SetAltered(this, true);
  }
}
}   // namespace f4m_14074f610

// @f4 0x14074f7d0
namespace f4m_14074f7d0 {
class BSNavmeshInfo;
class BSReadWriteLock;
class MemoryManager;
class NavMeshInfoMap;
class TESFile;
class TESForm;
extern void FUN_141b109b0(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue);
extern void FUN_140750ee0(NavMeshInfoMap *self,
                          class BSNavmeshInfo *apNavMeshInfo);
extern class TESFile *FUN_140153690(TESForm const *self, int aiIndex);
extern bool FUN_140131f50(TESFile const *self);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern void FUN_141b10c00(BSReadWriteLock *self);

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 73; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *l) : lock(l) { FUN_141b109b0(l); }
  ~WriteGuard() {
    if (lock)
      FUN_141b10c00(lock);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char data[0x18];
};
class TESChildCell {
public:
  virtual ~TESChildCell();
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct MeshPtr {
  NavMesh *ptr;
  MeshPtr() : ptr(0) {}
  ~MeshPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
  void Set(NavMesh *p) {
    if (p) {
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    }
  }
};
class BSNavmeshInfo {
public:
  char info[0x40];
  BSNavmesh *pNavMesh;
  void *pBounds, *spCell;
  bool GetNavMesh(MeshPtr &out) {
    if (pNavMesh)
      out.Set(static_cast<NavMesh *>(pNavMesh));
    return pNavMesh != 0;
  }
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  ~NavMeshInfo();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
struct Entry {
  unsigned key;
  NavMeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Lookup(unsigned key, NavMeshInfo *&value) {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & size_t(crc));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
};
struct MapMethods {
  void (*methods[0x148 / 8])();
  void (*SetAltered)(NavMeshInfoMap *, bool);
};
class BSReadWriteLock {
  unsigned state[2];
};
class NavMeshInfoMap {
  MapMethods *vtable;
  char formAndStale[0xa0 - 8];
  InfoTable InfoMap;
  char CKNavMeshInfoMap[0x30];
  BSReadWriteLock MapLock;

public:
  void DeleteNavMeshInfo(unsigned auiNavMeshID);
};
// src: PC_PDB_2019 0x14074f7d0
void NavMeshInfoMap::DeleteNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteGuard guard(&MapLock);
  NavMeshInfo *info;
  if (InfoMap.Lookup(auiNavMeshID, info)) {
    if (info->spCell)
      FUN_140750ee0(this, info);
    bool altered = false;
    MeshPtr mesh;
    if (info->GetNavMesh(mesh)) {
      TESFile *file = FUN_140153690(mesh.ptr, 0);
      if (file && FUN_140131f50(file))
        altered = true;
    }
    delete info;
    {
      unsigned crc;
      FUN_141b107a0(crc, auiNavMeshID, 0);
      if (InfoMap.entries) {
        Entry *e = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(crc));
        if (e->next) {
          Entry *prev = 0;
          do {
            if (e->key == auiNavMeshID) {
              Entry *next = e->next;
              if (next == InfoMap.sentinel) {
                if (prev)
                  prev->next = InfoMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                next->next = 0;
              }
              ++InfoMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != InfoMap.sentinel);
        }
      }
    }
    if (altered)
      vtable->SetAltered(this, true);
  }
}
}   // namespace f4m_14074f7d0
