// src/f4staging/f4blk_140f40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140f4d090
namespace f4m_140f4d090 {
struct TargetStruct_140f4d090
{
    uint8_t unk00[0x20];
    uint8_t unk20;
    uint8_t unk21[0x51];
};

extern "C" void FUN_140f4d090(TargetStruct_140f4d090* self)
{
    if (self->unk21[0x51] == 0 && self->unk21[0x52] == 0)
    {
        self->unk20 = 0;
    }
    else
    {
        self->unk20 = 1;
    }
}
}   // namespace f4m_140f4d090

// @f4 0x140f4d0b0
namespace f4m_140f4d0b0 {
float FUN_142936d50(float, float);

extern float DAT_142c49ddc;
extern float DAT_142c49dd8;
extern float DAT_142c54430;

struct ObservedLayout1 {
    float field0;
    float field4;
    float field8;
};

float FUN_140f4d0b0(ObservedLayout1* typed1)
{
    const float value61 = typed1->field0;
    const float value151 = DAT_142c49ddc;
    const float value371 = DAT_142c49dd8;
    const float value451 = DAT_142c54430;
    if (!(!(value61 > value371))) {
        const float callResult671 = FUN_142936d50((value61 - value151), value451);
        typed1->field0 = (callResult671 - value371);
    } else {
        if (!(value61 >= value151)) {
            const float callResult911 = FUN_142936d50((value61 - value151), value451);
            typed1->field0 = (callResult911 + value371);
        }
    }
    const float value1041 = typed1->field4;
    if (!(!(value1041 > value371))) {
        const float callResult1221 = FUN_142936d50((value1041 - value151), value451);
        typed1->field4 = (callResult1221 - value371);
    } else {
        if (!(value1041 >= value151)) {
            const float callResult1461 = FUN_142936d50((value1041 - value151), value451);
            typed1->field4 = (callResult1461 + value371);
        }
    }
    const float value1601 = typed1->field8;
    if (!(!(value1601 > value371))) {
        const float callResult1781 = FUN_142936d50((value1601 - value151), value451);
        typed1->field8 = (callResult1781 - value371);
        return (callResult1781 - value371);
    } else {
        if (!(value1601 >= value151)) {
            const float callResult2021 = FUN_142936d50((value1601 - value151), value451);
            typed1->field8 = (callResult2021 + value371);
            return (callResult2021 + value371);
        } else {
            return value1601;
        }
    }
}
}   // namespace f4m_140f4d0b0

// @f4 0x140f4d2e0
namespace f4m_140f4d2e0 {
struct AvoidMapTraits {};
struct AvoidHashPolicy {};
class AvoidMapKernel : public AvoidMapTraits, public AvoidHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    AvoidMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct AvoidMapAllocator {};
class AvoidScatterTable : public AvoidMapKernel, public AvoidMapAllocator {
public:
    void* pTable;
    AvoidScatterTable(void* terminator) : AvoidMapKernel(terminator), pTable(0) {}
};
struct AvoidHashMapTraits {};
class AvoidIdSet : public AvoidHashMapTraits, public AvoidScatterTable {
public:
    AvoidIdSet(void* terminator) : AvoidScatterTable(terminator) {}
};
class IStaticAvoidNodeManager;
class StaticAvoidNodeManager;
extern IStaticAvoidNodeManager* DAT_1459d75b8;
extern StaticAvoidNodeManager* DAT_145a5cd60;
template<class T> class BSTSingletonExplicit {
public:
    BSTSingletonExplicit() { DAT_1459d75b8 = static_cast<T*>(this); }
};
class IStaticAvoidNodeManager : public BSTSingletonExplicit<IStaticAvoidNodeManager> {
public:
    virtual ~IStaticAvoidNodeManager();
};
struct CellAttachDetachEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AvoidSingletonTraits {};
struct AvoidSingletonStaticBuffer {};
template<class T> class AvoidSingleton : public AvoidSingletonTraits, public AvoidSingletonStaticBuffer {
public:
    AvoidSingleton() { DAT_145a5cd60 = static_cast<T*>(this); }
};
extern unsigned int DAT_14379ae80;
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent>, public AvoidSingleton<StaticAvoidNodeManager> {
public:
    AvoidIdSet AvoidNodeMap;
    BSSpinLock Lock;
    StaticAvoidNodeManager();
    virtual ~StaticAvoidNodeManager();
};
// src: PC_PDB_2019 0x140f4d2e0
StaticAvoidNodeManager::StaticAvoidNodeManager() : AvoidNodeMap(&DAT_14379ae80)
{
    Lock.owningThread = 0;
    Lock.lockCount = 0;
    Lock;
}
}   // namespace f4m_140f4d2e0

// @f4 0x140f4d380
namespace f4m_140f4d380 {
// src: RTTI - StaticAvoidNodeManager / BSTEventSink<CellAttachDetachEvent>
struct CellAttachDetachEvent {};

template <class T>
struct BSTEventSink {
    virtual void OnEvent(T*) {}
};

struct SubObject {};

struct StaticAvoidNodeManager {
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}

    void* field8;
    char pad[0x10];
    SubObject sub;

    StaticAvoidNodeManager(int) {}
};

extern "C" void FUN_140f4ed60(SubObject* p);
extern "C" void FUN_142501090(void* p);
extern void* DAT_142d49fa0;
extern void* DAT_145a5cd60;

void FUN_140f4d380(StaticAvoidNodeManager* self) {
    StaticAvoidNodeManager tmp(0);
    *(void**)self = *(void**)&tmp;
    self->field8 = &DAT_142d49fa0;
    FUN_140f4ed60(&self->sub);
    DAT_145a5cd60 = 0;
    BSTEventSink<CellAttachDetachEvent> sink;
    self->field8 = *(void**)&sink;
    FUN_142501090(self);
}
}   // namespace f4m_140f4d380

// @f4 0x140f4d3e0
namespace f4m_140f4d3e0 {
enum BSEventNotifyControl { kContinue, kStop };
class TESObjectCELL;
class BSNavmeshInfo;
struct StaticAvoidNodeArray;
template<class T> class BSTEventSource;

struct CellAttachDetachEvent {
    enum EVENT_TYPE { kDetach = 2 };
    TESObjectCELL& rCell;
    EVENT_TYPE eType;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { return static_cast<T const*>(data)[i]; }
};
class NavMeshInfoMap {
public:
    const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(TESObjectCELL* cell);
};
class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* DAT_145aa4288;
namespace BSCRC32 { void GenerateCRC(uint32_t&, uint64_t, uint32_t); }

struct BSTScatterTableDefaultKVStorage;
template<class E> struct BSTScatterTableHeapAllocator;
template<class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t GetHash(const K& key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};
template<class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template<class T> class BSTScatterTableKernel {
    uint32_t unk00, capacity, freeCount, freeOffset;
    typename T::Entry* sentinel;
    void* unk18;
    typename T::Entry* entries;
public:
    struct AlwaysMatchExtractValueFunctor {
        typename T::Value& result;
        bool operator()(typename T::Value& value) const { result = value; return true; }
    };
    template<class F> bool ConditionalRemoveAt(typename T::Entry* table, uint32_t hash, const typename T::Key& key, F& match) {
        typedef typename T::Entry Entry;
        if (!table) return false;
        Entry* entry = &table[hash & (capacity - 1)];
        if (!entry->next) return false;
        Entry* prev = 0;
        while (entry->key != key) {
            prev = entry;
            entry = entry->next;
            if (entry == sentinel) return false;
        }
        if (!match(entry->value)) return false;
        Entry* next = entry->next;
        entry->next = 0;
        entry->~Entry();
        if (next == sentinel) {
            if (prev) prev->next = sentinel;
        } else {
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
        }
        ++freeCount;
        return true;
    }
    bool Remove(const typename T::Key& key, typename T::Value& result) {
        AlwaysMatchExtractValueFunctor extract = { result };
        return ConditionalRemoveAt(entries, T::HashPolicy::GetHash(key), key, extract);
    }
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage> AvoidEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo*, StaticAvoidNodeArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>, BSTScatterTableHeapAllocator<AvoidEntry>, 8> AvoidTraits;
class IStaticAvoidNodeManager { public: virtual ~IStaticAvoidNodeManager(); };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class StaticAvoidNodeManager : public IStaticAvoidNodeManager, public BSTEventSink<CellAttachDetachEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const CellAttachDetachEvent&, BSTEventSource<CellAttachDetachEvent>*);
    char pad10[8];
    struct {
        void* unk00;
        BSTScatterTableKernel<AvoidTraits> kernel;
    } AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d3e0
BSEventNotifyControl StaticAvoidNodeManager::ProcessEvent(const CellAttachDetachEvent& arEvent, BSTEventSource<CellAttachDetachEvent>*)
{
    if (arEvent.eType == CellAttachDetachEvent::kDetach) {
        const BSTArray<BSNavmeshInfo*>* infos = DAT_145aa4288->GetNavMeshInfoMap()->FindNavMeshInfoForCell(&arEvent.rCell);
        if (infos) {
            StaticAvoidNodeArray* pignore;
            for (uint32_t i = 0; i < infos->size; ++i) {
                AvoidNodeMap.kernel.Remove((*infos)[i], pignore);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140f4d3e0

// @f4 0x140f4d800
namespace f4m_140f4d800 {
// src: PC_PDB_2019 0x140f4d800

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct BSPathingLocation {
    float x;
    float y;
    float z;
};

struct SphereQuery {
    float x;
    float y;
    float z;
    float radius;
    uint32_t id;
};

struct NodeMapEntry {
    void* key;
    void* val;
    NodeMapEntry* next;
};

extern "C" {
    bool FUN_14248a5b0(const BSPathingLocation& a_loc);
    void* FUN_142489760(const BSPathingLocation& a_loc);
    void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
    extern float DAT_14379ae70;
    int32_t FUN_140f4e4b0(void* a_cellNodes, const SphereQuery* a_query, uint32_t a_unk, const float* a_rSq);
    void FUN_140f4f9a0(void* a_cellNodes, int32_t a_idx, uint32_t a_count);
}

struct NodeMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    NodeMapEntry* sentinel;
    uint64_t unk20;
    NodeMapEntry* entries;

    bool Find(void* a_key, void*& a_out) const {
        uint32_t hash;
        FUN_141b10830(&hash, a_key, 0);
        NodeMapEntry* entries = this->entries;
        NodeMapEntry* found = nullptr;
        if (entries) {
            NodeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct StaticAvoidNodeManager {
    uint64_t unk00[0x10 / 8];
    NodeMap nodeMap;
    BSSpinLock m_lock;

    virtual ~StaticAvoidNodeManager();
    virtual bool RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id);
};

bool StaticAvoidNodeManager::RemoveAvoidNode(BSPathingLocation& a_loc, float a_radius, uint32_t a_id) {
    bool removed = false;
    if (FUN_14248a5b0(a_loc)) {
        LockGuard guard(&m_lock);
        void* key = FUN_142489760(a_loc);
        void* cellNodes;
        if (key && nodeMap.Find(key, cellNodes)) {
            SphereQuery q;
            q.x = a_loc.x;
            q.y = a_loc.y;
            q.z = a_loc.z;
            q.radius = a_radius;
            q.id = a_id;
            float rSq = DAT_14379ae70 * DAT_14379ae70;
            int32_t idx = FUN_140f4e4b0(cellNodes, &q, 0, &rSq);
            if (idx != -1) {
                FUN_140f4f9a0(cellNodes, idx, 1);
                removed = true;
            }
        }
    }
    return removed;
}
}   // namespace f4m_140f4d800

// @f4 0x140f4d990
namespace f4m_140f4d990 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

class BSNavmeshInfo;

// One avoid node: a spot a navmesh's avoidance data keeps its agents away from.
struct StaticAvoidNode {};

// A dynamic array of T; CopyTo hands the elements to an array with another allocator.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDest) const;
};

// A dynamic array whose block goes away with it.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

// One bucket of the map: the key, the value, and the next entry of the bucket's chain.
struct AvoidNodeMapEntry {
    const BSNavmeshInfo* key;
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* value;
    AvoidNodeMapEntry* next;
};

// BSTHashMap<BSNavmeshInfo const*, StaticAvoidNodeArray*, BSTDefaultScatterTable>.
struct AvoidNodeHashMap {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint8_t pad10[0x08];
    AvoidNodeMapEntry* sentinel;
    uint8_t pad20[0x08];
    AvoidNodeMapEntry* entries;

    // Looks the key up by the CRC of its address, then walks that bucket's chain until the
    // sentinel. The value is written only when an entry was found.
    bool GetAt(const BSNavmeshInfo* const& key, BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>*& outVal) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
        AvoidNodeMapEntry* table = entries;
        AvoidNodeMapEntry* found = 0;
        if (table) {
            AvoidNodeMapEntry* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next != 0) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) outVal = found->value;
        return ok;
    }
};

// Holds the avoid nodes of every navmesh that has them.
class StaticAvoidNodeManager {
public:
    virtual void GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes);
    uint8_t pad08[0x10];
    AvoidNodeHashMap AvoidNodeMap;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f4d990
void StaticAvoidNodeManager::GetAvoidNodesForNavmesh(BSNavmeshInfo const& arNavmeshInfo, BSScrapArray<StaticAvoidNode>& arOutStaticNodes) {
    BSSpinLock* pLock = &Lock;
    pLock->Lock();
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator>* arr;
    if (AvoidNodeMap.GetAt(&arNavmeshInfo, arr)) {
        arr->CopyTo(arOutStaticNodes);
    }
    if (pLock) pLock->Unlock();
}
}   // namespace f4m_140f4d990

// @f4 0x140f4da60
namespace f4m_140f4da60 {
extern void FUN_1400244d0(BSSpinLock *, const char *);
struct TableGuard {
  BSSpinLock *lock;
  TableGuard(BSSpinLock &value) : lock(&value) { FUN_1400244d0(lock, 0); }
  ~TableGuard() {
    if (lock) {
      lock->Unlock();
    }
  }
};
struct Point {
  float x, y, z;
};
struct Sphere {
  Point center;
  float radius;
  unsigned flags;
  bool contains(const Point &point) const {
    float x = center.x - point.x, y = center.y - point.y,
          z = center.z - point.z;
    return x * x + y * y + z * z <= radius * radius;
  }
};
struct Spheres {
  Sphere *items;
  unsigned long long allocation;
  unsigned count;
};
struct Entry {
  void *key;
  Spheres *spheres;
  Entry *next;
  bool occupied() const { return next != 0; }
};
struct StaticAvoidNodeManager;
struct Iterator {
  enum Position { First, End };
  Iterator(const StaticAvoidNodeManager &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->occupied(); }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};
// src: RTTI, manager singleton constructor
struct StaticAvoidNodeManager {
  char managerData[0x24];
  unsigned capacity, freeCount;
  char mapState[0x14];
  Entry *entries;
  BSSpinLock lock;
};
inline Iterator::Iterator(const StaticAvoidNodeManager &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

bool FUN_140f4da60(StaticAvoidNodeManager *table, const Point &point) {
  bool found = false;
  if (table->capacity - table->freeCount) {
    TableGuard guard(table->lock);
    for (Iterator it(*table, Iterator::First);
         it != Iterator(*table, Iterator::End) && !found; ++it) {
      Spheres *set = 0;
      if (it.operator->())
        set = it->spheres;
      for (unsigned i = 0; i < set->count && !found; ++i)
        found = set->items[i].contains(point);
    }
  }
  return found;
}
}   // namespace f4m_140f4da60

// @f4 0x140f4df70
namespace f4m_140f4df70 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140f4df70: hash a 64-bit value with the supplied seed.
uint32_t FUN_140f4df70(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140f4df70

// @f4 0x140f4df90
namespace f4m_140f4df90 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140f4df90(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140f4df90

// @f4 0x140f4dfb0
namespace f4m_140f4dfb0 {
struct ScatterTableEntry140f4dfb0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140f4dfb0* next;
};

struct ScatterTable140f4dfb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140f4dfb0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140f4dfb0(ScatterTable140f4dfb0* table, ScatterTableEntry140f4dfb0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140f4dfb0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140f4dfb0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140f4dfb0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140f4dfb0
