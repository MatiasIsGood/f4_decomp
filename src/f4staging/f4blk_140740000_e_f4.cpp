// src/f4staging/f4blk_140740000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14074e430
namespace f4m_14074e430 {
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 73; }
    __forceinline ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern bool FUN_141b10d50(BSTArrayBase* self, void* functor, unsigned reserve, unsigned itemSize);
extern void FUN_14250ed10(void* info, class BSPathingNumericIDVisitor& visitor);
extern void FUN_141b107a0(unsigned& crc, unsigned data, unsigned init);
extern void FUN_141b10830(unsigned& crc, unsigned __int64 data, unsigned init);
class NavMeshInfo;
extern bool FUN_140751d50(void* self, void* table, unsigned hash, unsigned const& key, NavMeshInfo* const& value, void* handler);
extern void FUN_1407541e0(void* self);
extern bool FUN_140751ec0(void* self, void* table, unsigned hash, unsigned __int64 const& key, void* const& value, void* handler);
extern void FUN_1407542f0(void* self);

class BSPathingNumericIDVisitor {
public:
    virtual void Unknown00();
    virtual void GetNewID(unsigned& id);
};

template <class T>
struct ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline ScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        size = 0;
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, &functor, 64, sizeof(T));
    }
    __forceinline ~ScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

template <class K>
struct Entry {
    K key;
    void* value;
    Entry* next;
};

template <class K>
struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<K>* sentinel;
    void* allocator;
    Entry<K>* entries;
};

struct NoOp {};

class NavMeshInfoMap {
public:
    char pad[0xa0];
    Table<unsigned> InfoMap;
    char pad2[0xd0 - 0xa0 - sizeof(Table<unsigned>)];
    Table<unsigned __int64> CKNavMeshInfoMap;
    void FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor);
};

template <class K>
__forceinline bool IsEmpty(const Entry<K>* cur, const Entry<K>* end) {
    return cur < end && cur->next == 0;
}

template <class K>
__forceinline Entry<K>* End(Table<K>& t) {
    return t.entries ? t.entries + t.capacity : 0;
}

__forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    FUN_141b107a0(crc, key, 0);
    return crc;
}
__forceinline unsigned Hash(unsigned __int64 key) {
    unsigned crc;
    FUN_141b10830(crc, key, 0);
    return crc;
}

// Erases the entry at the cursor and returns the cursor of the next used entry.
template <class K>
__forceinline Entry<K>* Erase(Table<K>& t, Entry<K>* cur, Entry<K>* end) {
    Entry<K>* e = cur;
    if (e) {
        Entry<K>* n = e->next;
        if (n) {
            Entry<K>* freed;
            if (n == t.sentinel) {
                Entry<K>* b = t.entries + ((t.capacity - 1) & Hash(e->key));
                if (b != e) {
                    Entry<K>* p = b;
                    while (p->next != e)
                        p = p->next;
                    p->next = t.sentinel;
                }
                freed = e;
                ++cur;
            } else {
                e->key = n->key;
                e->value = n->value;
                e->next = n->next;
                freed = n;
                if (n < e)
                    ++cur;
            }
            freed->next = 0;
            ++t.freeCount;
        }
        while (IsEmpty(cur, end))
            ++cur;
    }
    return cur;
}

__forceinline void SetAt(Table<unsigned>& t, unsigned hash, const unsigned& key, NavMeshInfo* const& value) {
    NoOp handler;
    while (!FUN_140751d50(&t, t.entries, hash, key, value, &handler))
        FUN_1407541e0(&t);
}
__forceinline void SetAt(Table<unsigned __int64>& t, unsigned hash, const unsigned __int64& key, void* const& value) {
    NoOp handler;
    while (!FUN_140751ec0(&t, t.entries, hash, key, value, &handler))
        FUN_1407542f0(&t);
}

// src: PC_PDB_2019 0x14074e430
void NavMeshInfoMap::FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor) {
    MemoryContext context;
    ScrapArray<NavMeshInfo*> changedInfos;
    ScrapArray<unsigned> newInfoIDs;
    Table<unsigned>& map = InfoMap;
    Entry<unsigned>* cur = 0;
    Entry<unsigned>* end = 0;
    if (map.entries) {
        cur = map.entries;
        end = map.entries + map.capacity;
        while (IsEmpty(cur, end))
            ++cur;
    }
    while (cur != End(map)) {
        unsigned id = 0;
        NavMeshInfo* info = 0;
        if (cur) {
            id = cur->key;
            info = (NavMeshInfo*)cur->value;
        }
        FUN_14250ed10(info, arVisitor);
        unsigned newID = id;
        arVisitor.GetNewID(newID);
        if (newID != id) {
            changedInfos.Push(info);
            newInfoIDs.Push(newID);
            cur = Erase(map, cur, end);
        } else {
            do {
                ++cur;
            } while (cur < end && cur->next == 0);
        }
    }
    for (unsigned i = 0; i < changedInfos.size; ++i) {
        unsigned* keys = static_cast<unsigned*>(newInfoIDs.data);
        NavMeshInfo** values = static_cast<NavMeshInfo**>(changedInfos.data);
        SetAt(map, Hash(keys[i]), keys[i], values[i]);
    }
    ScrapArray<void*> changedWorlds;
    ScrapArray<unsigned __int64> newWorldKeys;
    Table<unsigned __int64>& ckmap = CKNavMeshInfoMap;
    Entry<unsigned __int64>* ckcur = 0;
    Entry<unsigned __int64>* ckend = 0;
    if (ckmap.entries) {
        ckcur = ckmap.entries;
        ckend = ckmap.entries + ckmap.capacity;
        while (IsEmpty(ckcur, ckend))
            ++ckcur;
    }
    while (ckcur != End(ckmap)) {
        void* arr = 0;
        unsigned __int64 key = 0;
        if (ckcur) {
            arr = ckcur->value;
            key = ckcur->key;
        }
        if (arr) {
            unsigned worldNewID = (unsigned)(key >> 32);
            unsigned worldID = worldNewID;
            arVisitor.GetNewID(worldNewID);
            if (worldNewID != worldID) {
                changedWorlds.Push(arr);
                newWorldKeys.Push(((unsigned __int64)worldNewID << 32) | (unsigned)key);
                ckcur = Erase(ckmap, ckcur, ckend);
            } else {
                do {
                    ++ckcur;
                } while (ckcur < ckend && ckcur->next == 0);
            }
        } else {
            ckcur = Erase(ckmap, ckcur, ckend);
        }
    }
    for (unsigned i = 0; i < changedWorlds.size; ++i) {
        unsigned __int64* keys = static_cast<unsigned __int64*>(newWorldKeys.data);
        void** values = static_cast<void**>(changedWorlds.data);
        SetAt(ckmap, Hash(keys[i]), keys[i], values[i]);
    }
}
}   // namespace f4m_14074e430

// @f4 0x14074ee50
namespace f4m_14074ee50 {
class BSReadWriteLock;
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_141b10f40(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  void Clear() {
    if (data)
      size = 0;
    size = 0;
  }
  void Reserve(unsigned n) {
    HeapFunctor functor = {DAT_142c4a948, this};
    FUN_141b10f40(this, &functor, capacity, n, sizeof(T));
  }
  void Add(const T &value) {
    HeapFunctor functor = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BSReadWriteLock {
  unsigned state[2];
};
class ReadLockGuard {
  BSReadWriteLock *lock;

public:
  ReadLockGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b10930(lock); }
  ~ReadLockGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class BSNavmeshInfo;
struct Entry {
  unsigned key;
  BSNavmeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
};
struct Iterator {
  Entry *cur;
  Entry *end;
  bool atEmpty() const { return cur < end && !cur->next; }
  Iterator(const InfoTable &t) : cur(0), end(0) {
    if (t.entries) {
      cur = t.entries;
      end = t.entries + t.capacity;
      while (atEmpty())
        ++cur;
    }
  }
  void GetNext(BSNavmeshInfo *&value) {
    if (cur)
      value = cur->value;
    do {
      ++cur;
    } while (cur < end && !cur->next);
  }
};
class TESForm {
protected:
  virtual ~TESForm();
  char formState[24];
};
class BSNavmeshInfoMap {
public:
  virtual void
  GetAllNavMeshInfo(BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *) = 0;
};
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
  char mapState[0x78];
  InfoTable InfoMap;
  char otherMaps[0x30];
  BSReadWriteLock MapLock;

public:
  virtual void GetAllNavMeshInfo(
      BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray);
};

// src: PC_PDB_2019 0x14074ee50
void NavMeshInfoMap::GetAllNavMeshInfo(
    BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray) {
  ReadLockGuard guard(MapLock);
  apReturnArray->Clear();
  apReturnArray->Reserve(InfoMap.capacity - InfoMap.freeCount);
  Iterator it(InfoMap);
  while (it.cur != InfoMap.end()) {
    BSNavmeshInfo *pinfo;
    it.GetNext(pinfo);
    apReturnArray->Add(pinfo);
  }
}
}   // namespace f4m_14074ee50
