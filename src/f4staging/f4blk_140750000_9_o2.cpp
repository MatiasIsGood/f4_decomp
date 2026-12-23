// src/f4staging/f4blk_140750000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140759a50
namespace f4m_140759a50 {
class TESObjectREFR;
class BSNavmeshReferenceObstacleArray;
class BSNavmeshObstacleData;
class bhkNPCollisionObject;

class NavMesh
{
public:
    virtual ~NavMesh();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t formState;
    void* childCellVtable;
    void* navmeshVtable;
    volatile long refCount;
};

class NavMeshPointer
{
public:
    ~NavMeshPointer()
    {
        NavMesh* previous = mesh;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }

    NavMesh* mesh;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* scrapHeap;
    void* buffer;
    uint32_t capacity;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

class NavMeshScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    NavMeshScrapArray()
    {
        scrapHeap = 0;
        buffer = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }

    void Clear()
    {
        NavMeshPointer* meshes = static_cast<NavMeshPointer*>(buffer);
        if (meshes)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                meshes[i].~NavMeshPointer();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <class T>
struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {};

template <class Key, class Value>
struct ObstacleMap
{
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint64_t allocatorState;
    unsigned int hashSeed;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void Begin(Entry*& entry, Entry*& end) const
    {
        if (entries)
        {
            entry = entries;
            end = entry + capacity;
            bool found = false;
            while (!found && entry < end)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }
};

struct ObstacleSet
{
    ObstacleMap<const bhkNPCollisionObject*, const bhkNPCollisionObject*> table;
};

class NavMeshObstacleManager
{
    void ProcessAllClosedDoors();

    uint8_t singletonState;
    bool updateAllObstacles;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> formIDMap;
    ObstacleArray<TESObjectREFR*> queuedRefsToAdd;
    ObstacleArray<uint32_t> queuedRefsToRemove;
    ObstacleArray<BSNavmeshObstacleData*> obstaclesUpdate;
    ObstacleArray<const bhkNPCollisionObject*> obstaclesToAddToUpdate;
    ObstacleArray<const bhkNPCollisionObject*> obstaclesToRemoveFromUpdate;
    ObstacleMap<const bhkNPCollisionObject*, BSNavmeshObstacleData*> collisionObjectToObstacle;
    ObstacleSet removeSignalSet;
    ObstacleSet lostCollisionObjectSet;
    ObstacleArray<TESObjectREFR*> queuedClosedDoors;
    ObstacleArray<uint32_t> queuedOpenDoors;
    ObstacleArray<uint32_t> queuedRemovedDoors;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> openDoorMap;
    ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*> closedDoorMap;
};

struct ClosedDoorVisitor
{
    NavMeshObstacleManager* manager;
    NavMeshScrapArray* navmeshes;
};

enum VisitResult { Stop, Continue };
extern "C" VisitResult FUN_14075d9f0(ClosedDoorVisitor* visitor, uint32_t formID,
                         BSNavmeshReferenceObstacleArray*& obstacles);

// src: PC_PDB_2019 0x140759a50
void NavMeshObstacleManager::ProcessAllClosedDoors()
{
    NavMeshScrapArray navmeshes;
    ClosedDoorVisitor visitor = { this, &navmeshes };
    typedef ObstacleMap<uint32_t, BSNavmeshReferenceObstacleArray*>::Entry Entry;
    Entry* current = 0;
    Entry* scanEnd = 0;
    closedDoorMap.Begin(current, scanEnd);
    Entry* end = closedDoorMap.End();
    VisitResult result = Continue;
    while (current != end && result == Continue)
    {
        result = FUN_14075d9f0(&visitor, current->key, current->value);
        do
        {
            ++current;
        } while (current < scanEnd && !current->next);
    }
    navmeshes.Clear();
}
}   // namespace f4m_140759a50

// @f4 0x140759bb0
namespace f4m_140759bb0 {
extern float DAT_1437442b0;
extern const void* const DAT_145b5b6d8;

struct BSNavmeshObstacleData_140759bb0
{
    uint8_t pad0[0x110];
    uint64_t uiLastUpdate;
};

bool FUN_1424faf60(const BSNavmeshObstacleData_140759bb0* apData) throw();

struct NiPointer_140759bb0
{
    BSNavmeshObstacleData_140759bb0* m_pObject;

    bool IsValid() const { return m_pObject != 0; }
    uint64_t TimeSinceLastUpdate() const { return (uint64_t)DAT_145b5b6d8 - m_pObject->uiLastUpdate; }

    bool HasMoved(uint32_t auiMaxAgeMs) const
    {
        return IsValid() && TimeSinceLastUpdate() >= auiMaxAgeMs && FUN_1424faf60(m_pObject);
    }
};

struct NavMeshObstacleManager_140759bb0;

void FUN_14075a7f0(NavMeshObstacleManager_140759bb0* apThis, NiPointer_140759bb0& arObstacle) throw();

struct ObstacleArray_140759bb0
{
    NiPointer_140759bb0* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    NiPointer_140759bb0* begin() const { return uiSize == 0 ? 0 : pData; }
    NiPointer_140759bb0* end() const { return uiSize == 0 ? 0 : pData + uiSize; }
};

struct NavMeshObstacleManager_140759bb0
{
    char pad00[0x68];
    ObstacleArray_140759bb0 ObstaclesUpdateA;

    void FUN_140759bb0();
};

void NavMeshObstacleManager_140759bb0::FUN_140759bb0()
{
    const uint32_t uiMaxAgeMs = (uint32_t)(DAT_1437442b0 * 1000.0f);
    for (NiPointer_140759bb0& spObstacle : ObstaclesUpdateA)
    {
        if (spObstacle.HasMoved(uiMaxAgeMs))
            FUN_14075a7f0(this, spObstacle);
    }
}
}   // namespace f4m_140759bb0

// @f4 0x140759ea0
namespace f4m_140759ea0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ObstacleTaskData
{
    bool ReplaceNavMesh();
};

struct NavMeshObstacleManager
{
    uint8_t unknown000[0x288];
    ObstacleTaskData** tasks;
    uint8_t unknown290[0x8];
    uint32_t count;
};

bool FUN_140759ea0(NavMeshObstacleManager* manager)
{
    bool found = false;
    uint32_t count = manager->count;
    if (count != 0)
    {
        uint64_t index = 0;
        uint64_t remaining = count;
        uint32_t next = (uint32_t)index + 1;
        do
        {
            ObstacleTaskData* task = manager->tasks[index];
            if (task->ReplaceNavMesh())
                found = next != 0;
            ++index;
        } while (--remaining != 0);
    }
    return found;
}
}   // namespace f4m_140759ea0

// @f4 0x140759f20
namespace f4m_140759f20 {
class ObstacleTaskData
{
public:
    virtual ~ObstacleTaskData();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) const { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class NavMeshObstacleManager
{
private:
    bool DeleteCurrentTasks();

public:
    uint8_t uiUnknown000;  // meaning unknown
    bool bUpdateAllObstacles;  // 01
    uint16_t uiUnknown002;  // meaning unknown
    uint32_t uiUnknown004;  // meaning unknown
    uint64_t uiUnknown008;  // meaning unknown
    uint64_t uiUnknown010;  // meaning unknown
    uint64_t uiUnknown018;  // meaning unknown
    uint64_t uiUnknown020;  // meaning unknown
    uint64_t uiUnknown028;  // meaning unknown
    uint64_t uiUnknown030;  // meaning unknown
    uint64_t uiUnknown038;  // meaning unknown
    uint64_t uiUnknown040;  // meaning unknown
    uint64_t uiUnknown048;  // meaning unknown
    uint64_t uiUnknown050;  // meaning unknown
    uint64_t uiUnknown058;  // meaning unknown
    uint64_t uiUnknown060;  // meaning unknown
    uint64_t uiUnknown068;  // meaning unknown
    uint64_t uiUnknown070;  // meaning unknown
    uint64_t uiUnknown078;  // meaning unknown
    uint64_t uiUnknown080;  // meaning unknown
    uint64_t uiUnknown088;  // meaning unknown
    uint64_t uiUnknown090;  // meaning unknown
    uint64_t uiUnknown098;  // meaning unknown
    uint64_t uiUnknown0A0;  // meaning unknown
    uint64_t uiUnknown0A8;  // meaning unknown
    uint64_t uiUnknown0B0;  // meaning unknown
    uint64_t uiUnknown0B8;  // meaning unknown
    uint64_t uiUnknown0C0;  // meaning unknown
    uint64_t uiUnknown0C8;  // meaning unknown
    uint64_t uiUnknown0D0;  // meaning unknown
    uint64_t uiUnknown0D8;  // meaning unknown
    uint64_t uiUnknown0E0;  // meaning unknown
    uint64_t uiUnknown0E8;  // meaning unknown
    uint64_t uiUnknown0F0;  // meaning unknown
    uint64_t uiUnknown0F8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    uint64_t uiUnknown128;  // meaning unknown
    uint64_t uiUnknown130;  // meaning unknown
    uint64_t uiUnknown138;  // meaning unknown
    uint64_t uiUnknown140;  // meaning unknown
    uint64_t uiUnknown148;  // meaning unknown
    uint64_t uiUnknown150;  // meaning unknown
    uint64_t uiUnknown158;  // meaning unknown
    uint64_t uiUnknown160;  // meaning unknown
    uint64_t uiUnknown168;  // meaning unknown
    uint64_t uiUnknown170;  // meaning unknown
    uint64_t uiUnknown178;  // meaning unknown
    uint64_t uiUnknown180;  // meaning unknown
    uint64_t uiUnknown188;  // meaning unknown
    uint64_t uiUnknown190;  // meaning unknown
    uint64_t uiUnknown198;  // meaning unknown
    uint64_t uiUnknown1A0;  // meaning unknown
    uint64_t uiUnknown1A8;  // meaning unknown
    uint64_t uiUnknown1B0;  // meaning unknown
    uint64_t uiUnknown1B8;  // meaning unknown
    uint64_t uiUnknown1C0;  // meaning unknown
    uint64_t uiUnknown1C8;  // meaning unknown
    uint64_t uiUnknown1D0;  // meaning unknown
    uint64_t uiUnknown1D8;  // meaning unknown
    uint64_t uiUnknown1E0;  // meaning unknown
    uint64_t uiUnknown1E8;  // meaning unknown
    uint64_t uiUnknown1F0;  // meaning unknown
    uint64_t uiUnknown1F8;  // meaning unknown
    uint64_t uiUnknown200;  // meaning unknown
    uint64_t uiUnknown208;  // meaning unknown
    uint64_t uiUnknown210;  // meaning unknown
    uint64_t uiUnknown218;  // meaning unknown
    uint64_t uiUnknown220;  // meaning unknown
    uint64_t uiUnknown228;  // meaning unknown
    uint64_t uiUnknown230;  // meaning unknown
    uint64_t uiUnknown238;  // meaning unknown
    uint64_t uiUnknown240;  // meaning unknown
    uint64_t uiUnknown248;  // meaning unknown
    uint64_t uiUnknown250;  // meaning unknown
    uint64_t uiUnknown258;  // meaning unknown
    uint64_t uiUnknown260;  // meaning unknown
    uint64_t uiUnknown268;  // meaning unknown
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> BackgroundTasks;  // 270
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> ProcessedTasks;   // 288
};

// src: PC_PDB_2019 0x140759f20
bool NavMeshObstacleManager::DeleteCurrentTasks()
{
    uint32_t uiCount = ProcessedTasks.size;
    for (uint32_t i = 0; i < uiCount; ++i)
        delete ProcessedTasks[i];
    ProcessedTasks.Clear();
    BackgroundTasks.Clear();
    return true;
}
}   // namespace f4m_140759f20

// @f4 0x140759fd0
namespace f4m_140759fd0 {
struct ObstacleRefObject {
  virtual ~ObstacleRefObject();
  virtual void DeleteThis() = 0;
  long references;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
  }
};
template <class T> struct ObstacleArrayIterator {
  T *current;
  ObstacleArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  ObstacleArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ObstacleArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct ObstacleArray : BSTArrayHeapAllocator, BSTArrayBase {
  ObstacleArrayIterator<T> begin() const {
    return !size ? 0 : static_cast<T *>(data);
  }
  ObstacleArrayIterator<T> end() const {
    return !size ? 0 : static_cast<T *>(data) + size;
  }
};
struct BSNavmeshInfo;
struct BSNavmeshObstacleData : ObstacleRefObject {
  char objectData[0x118];
  ObstacleArray<BSNavmeshInfo *> meshes;
};
class BSNavmeshReferenceObstacleArray : public ObstacleRefObject {
public:
  void *context;
  ObstacleArray<BSNavmeshObstacleData *> obstacles;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void assign(T *next) {
    T *old = ptr;
    if (next != old) {
      if (next)
        next->retain();
      ptr = next;
      if (old)
        old->release();
    }
  }
  void reset() {
    if (ptr && !_InterlockedDecrement(&ptr->references))
      ptr->DeleteThis();
    ptr = 0;
  }
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits;

template <class K, class V, class S> struct BSTScatterTableEntry {
  void construct(K key, const V &value, BSTScatterTableEntry *link) {
    id = key;
    group.ptr = value.ptr;
    BSNavmeshReferenceObstacleArray *p = value.ptr;
    if (p)
      p->retain();
    group.ptr = p;
    next = link;
  }
  K id;
  V group;
  BSTScatterTableEntry *next;
};
typedef BSTScatterTableEntry<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTScatterTableDefaultKVStorage> DoorBucket;
typedef BSTScatterTableTraits<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<DoorBucket>, 8> DoorMapTraits;
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
inline unsigned hashDoor(unsigned id) {
  unsigned result;
  FUN_141b107a0(&result, id, 0);
  return result;
}
template <class Traits> struct BSTScatterTableKernel;
typedef BSTScatterTableKernel<DoorMapTraits> DoorObstacleMap;
extern DoorBucket *FUN_1407645d0(DoorObstacleMap *);
template <class Traits> struct BSTScatterTableKernel {
  struct NoOpPreviousValueFunctor {};
  template <class F>
  bool SetAt(DoorBucket *entries, unsigned int hash, const unsigned int &key,
             const NiPointer<BSNavmeshReferenceObstacleArray> &value, F &functor);
  unsigned policy, capacity, freeCount, lastFree;
  DoorBucket *end;
  void *allocator;
  DoorBucket *entries;
  bool find(unsigned id, NiPointer<BSNavmeshReferenceObstacleArray> &group) const {
    unsigned hash;
    FUN_141b107a0(&hash, id, 0);
    DoorBucket *match = 0;
    if (entries) {
      DoorBucket *p = entries + (hash & (capacity - 1));
      if (p && p->next) {
        do {
          if (p->id == id) {
            match = p;
            break;
          }
          p = p->next;
        } while (p && p != end);
      }
    }
    bool found = match != 0;
    if (found)
      group.assign(match->group.ptr);
    return found;
  }
};
struct NavMeshObstacleManager {
  char registry[0x158];
  ObstacleArray<unsigned> queuedOpenDoors;
  ObstacleArray<unsigned> removedDoors;
  void *openDoorPolicy;
  DoorObstacleMap openDoors;
  void *closedDoorPolicy;
  DoorObstacleMap closedDoors;

private:
  void ProcessOpenDoors();
};
enum ObstacleOperation { RemoveObstacle = 0x40 };
struct ObstacleTaskData;
extern ObstacleTaskData *FUN_14075b050(NavMeshObstacleManager *,
                                       BSNavmeshInfo *);
extern void FUN_140766720(ObstacleTaskData *, BSNavmeshObstacleData *const &,
                          unsigned);
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(DoorBucket *entries, unsigned int hash,
                                          const unsigned int &key,
                                          const NiPointer<BSNavmeshReferenceObstacleArray> &value,
                                          F &functor) {
  if (entries) {
    DoorBucket *bucket = entries + (hash & (capacity - 1));
    if (!bucket->next) {
      bucket->construct(key, value, end);
      --freeCount;
      return true;
    }
    DoorBucket *entry = bucket;
    do {
      if (entry->id == key) {
        BSNavmeshReferenceObstacleArray *prior = entry->group.ptr;
        BSNavmeshReferenceObstacleArray *add = value.ptr;
        if (prior != add) {
          if (add)
            add->retain();
          entry->group.ptr = add;
          if (prior)
            prior->release();
        }
        return true;
      }
      entry = entry->next;
    } while (entry != end);
    DoorBucket *slot = FUN_1407645d0(this);
    if (slot) {
      DoorBucket *home = entries + (hashDoor(bucket->id) & (capacity - 1));
      if (bucket == home) {
        slot->construct(key, value, bucket->next);
        bucket->next = slot;
      } else {
        while (home->next != bucket)
          home = home->next;
        memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
        home->next = slot;
        bucket->construct(key, value, end);
      }
      return true;
    }
    return false;
  }
  return false;
}

extern void FUN_140765080(DoorObstacleMap *);
// src: PC_PDB_2019 0x140759fd0
void NavMeshObstacleManager::ProcessOpenDoors() {
  NavMeshObstacleManager *store = this;
  for (auto &&idIt = store->queuedOpenDoors.begin(),
            idEnd = store->queuedOpenDoors.end();
       idIt != idEnd; ++idIt) {
    unsigned id = *idIt;
    NiPointer<BSNavmeshReferenceObstacleArray> group;
    if (store->closedDoors.find(id, group)) {
      auto &obstacles = group->obstacles;
      for (auto &&obstacle = obstacles.begin(), last = obstacles.end();
           obstacle != last; ++obstacle) {
        BSNavmeshObstacleData *const &obstacleData = *obstacle;
        auto &meshes = obstacleData->meshes;
        for (auto &&mesh = meshes.begin(), meshEnd = meshes.end();
             mesh != meshEnd; ++mesh)
          FUN_140766720(FUN_14075b050(store, *mesh), obstacleData,
                        RemoveObstacle);
      }
      {
        unsigned hash;
        FUN_141b107a0(&hash, id, 0);
        if (store->closedDoors.entries) {
          DoorBucket *p = store->closedDoors.entries +
                          (hash & (store->closedDoors.capacity - 1));
          if (p->next) {
            DoorBucket *prev = 0;
            do {
              if (p->id == id) {
                DoorBucket *next = p->next;
                if (next == store->closedDoors.end) {
                  if (prev)
                    prev->next = store->closedDoors.end;
                  p->next = 0;
                  if (p->group.ptr)
                    p->group->release();
                } else {
                  p->next = 0;
                  if (p->group.ptr)
                    p->group->release();
                  memcpy_s(p, sizeof(*p), next, sizeof(*next));
                  next->next = 0;
                }
                ++store->closedDoors.freeCount;
                break;
              }
              prev = p;
              p = p->next;
            } while (p != store->closedDoors.end);
          }
        }
      }

      DoorObstacleMap::NoOpPreviousValueFunctor policy;
      const unsigned hash = hashDoor(id);

      while (!store->openDoors.SetAt(store->openDoors.entries, hash, id, group, policy))
        FUN_140765080(&store->openDoors);
    }
    group.reset();
  }
  if (store->queuedOpenDoors.data)
    store->queuedOpenDoors.size = 0;
}
}   // namespace f4m_140759fd0
