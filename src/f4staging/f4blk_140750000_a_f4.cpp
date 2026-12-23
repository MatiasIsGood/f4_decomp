// src/f4staging/f4blk_140750000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x14075a480
namespace f4m_14075a480 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        Assign(other.m_pObject);
    }
    void Assign(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    T* begin() { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
    void Clear()
    {
        if (this->data)
            size = 0;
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
    ~BSTScatterTableEntry() { next = 0; }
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

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14075ee30
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->~Entry();
                        } else {
                            entry->~Entry();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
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

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo;

class BSNavmeshObstacleData : public NiRefObject {
public:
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
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoA;
};

enum OBSTACLE_TASK_TYPE {
};

class ObstacleTaskData {
public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& aspObstacle, OBSTACLE_TASK_TYPE aeType);
};

class BSNavmeshReferenceObstacleArray : public NiRefObject {
public:
    uint64_t unk10;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstacleA;
};

class NavMeshObstacleManager {
public:
    void ProcessRemovedDoors();

private:
    ObstacleTaskData* GetTaskForNavMesh(BSNavmeshInfo* apNavmeshInfo);

public:
    uint64_t unk000;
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
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;
};

// src: PC_PDB_2019 0x14075a480
void NavMeshObstacleManager::ProcessRemovedDoors()
{
    unsigned int* it = QueuedRemovedDoorA.begin();
    unsigned int* itEnd = QueuedRemovedDoorA.end();
    unsigned int*& iter = it;   // Q14: the walk goes through a reference
    for (; iter != itEnd; ++iter) {
        unsigned int doorId = *iter;
        NiPointer<BSNavmeshReferenceObstacleArray> spArray;
        if (ClosedDoorMap.GetAt(doorId, spArray)) {
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator it2 = spArray->ObstacleA.ibegin();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator itEnd2 = spArray->ObstacleA.iend();
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::iterator& iter2 = it2;   // Q14: the walk goes through a reference
            for (; iter2 != itEnd2; ++iter2) {
                NiPointer<BSNavmeshObstacleData> obst = *iter2;
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator it3 = obst->NavmeshInfoA.ibegin();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator itEnd3 = obst->NavmeshInfoA.iend();
                BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::iterator& iter3 = it3;   // Q14: the walk goes through a reference
                for (; iter3 != itEnd3; ++iter3)
                    GetTaskForNavMesh(*iter3)->AddOperation(obst, static_cast<OBSTACLE_TASK_TYPE>(0x40));
            }
            ClosedDoorMap.RemoveAt(doorId);
        } else {
            OpenDoorMap.RemoveAt(doorId);
        }
    }
    QueuedRemovedDoorA.Clear();
}
}   // namespace f4m_14075a480

// @f4 0x14075a7f0
namespace f4m_14075a7f0 {
extern const void *DAT_142c4a948[], *DAT_142c496c8[];

template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clearAndFree() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *entries() const { return static_cast<T *>(data); }
  const T &operator[](unsigned i) const { return entries()[i]; }
  unsigned find(const T &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i] == object)
        index = i;
    return index;
  }
  void addUnique(const T &item) {
    if (find(item) != ~0u)
      return;
    struct Functor {
      const void **vtable;
      BSTArrayHeapAllocator *allocator;
    } functor = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (entries() + index) T(item);
  }
};
class BSNavmeshInfo;
class BSNavmeshObstacleData {
public:
  char geometryAndTransforms[224];
  __m128 aabbMin, aabbMax;
  __m128 Rotation;
  unsigned __int64 iLastUpdateTime;
  unsigned SourceFormID;
  float SourceScale;
  bool bActive, bExterior, bExternallyControlled;
  EntryArray<BSNavmeshInfo *> Navmeshes;
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->references);
  }
  ~BSTSmartPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
class NavMeshObstacleManager;
class ObstacleTaskData;

extern ObstacleTaskData *FUN_14075b050(NavMeshObstacleManager *,
                                       BSNavmeshInfo *);
extern bool FUN_140766720(ObstacleTaskData *,
                          const NiPointer<BSNavmeshObstacleData> &, int);
class NavMeshObstacleManager {
  void UpdateObstacle(NiPointer<BSNavmeshObstacleData> &spObstacle);
};
class BSNavmesh;
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *);
struct NavMesh {
  virtual ~NavMesh();
  char formState[0x20];
  void *navmeshMethods;
  long references;
  BSNavmeshInfo *info() const {
    return FUN_1424acdf0(reinterpret_cast<const BSNavmesh *>(&navmeshMethods));
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(void *);
struct MeshArray {
  void *pScrapHeap;
  NavMesh **data;
  unsigned capacity;
  unsigned char allocatorTail[4];
  BSTArrayBase elements;
  MeshArray() {
    pScrapHeap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(&elements);
  }
  ~MeshArray() {
    if (data) {
      NavMesh **mesh = data;
      if (elements.size) {
        size_t left = elements.size;
        do {
          NavMesh *p = *mesh;
          if (p)
            p->release();
          ++mesh;
        } while (--left);
      }
      FUN_141b114b0(this);
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    NavMesh **p;
    Iterator(NavMesh **p) : p(p) {}
    NavMesh *const &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  Iterator begin() {
    NavMesh **p = data;
    if (!elements.size)
      p = 0;
    return Iterator(p);
  }
  Iterator end() {
    NavMesh **p = 0;
    if (elements.size)
      p = data + elements.size;
    return Iterator(p);
  }
};
extern bool FUN_14075d6b0(const NiPointer<BSNavmeshObstacleData> &,
                          MeshArray &);
extern bool FUN_14075bf80(BSNavmeshObstacleData *);
extern float DAT_1437442f8, DAT_143744310;

// src: PC_PDB_2019 0x14075a7f0
void NavMeshObstacleManager::UpdateObstacle(
    NiPointer<BSNavmeshObstacleData> &spObstacle) {
  if (spObstacle->bActive) {
    for (unsigned i = 0; i < spObstacle->Navmeshes.size; ++i)
      FUN_140766720(FUN_14075b050(this, spObstacle->Navmeshes[i]), spObstacle,
                    33);
    spObstacle->Navmeshes.clearAndFree();
  }
  FUN_14075bf80(spObstacle.ptr);
  float minHeight = DAT_1437442f8, minWidth = DAT_143744310;
  __m128 extent = _mm_sub_ps(spObstacle->aabbMax, spObstacle->aabbMin);
  float height = extent.m128_f32[2];
  spObstacle->bActive =
      height >= 2.f * minHeight ||
      (height >= minHeight &&
       (extent.m128_f32[0] >= minWidth || extent.m128_f32[1] >= minWidth));
  if (spObstacle->bActive) {
    MeshArray navmeshes;
    FUN_14075d6b0(spObstacle, navmeshes);
    for (MeshArray::Iterator it = navmeshes.begin(), end = navmeshes.end();
         it != end; ++it) {
      BSTSmartPointer<NavMesh> mesh(*it);
      FUN_140766720(FUN_14075b050(this, mesh->info()), spObstacle, 17);
      spObstacle->Navmeshes.addUnique(mesh->info());
    }
  }
}
}   // namespace f4m_14075a7f0
