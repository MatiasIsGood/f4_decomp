// src/f4staging/f4blk_1410a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1410a90d0
namespace f4m_1410a90d0 {
struct Point3 {
  float x, y, z;
  Point3(const Point3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern unsigned char DAT_145a5cfb4;
struct ShapeHeader {
  unsigned short flags;
  unsigned char type, mode;
};
struct QuerySphere : ShapeHeader {
  Point3 center;
  float radius;
  QuerySphere(const Point3 &p, float r) : center(p), radius(r) {
    flags = 0;
    type = DAT_145a5cfb4;
    mode = 0;
  }
};
struct ThreatShape : ShapeHeader {
  unsigned char geometry[0x9c];
  ThreatShape() { type = 255; }
};
typedef bool (*Overlap)(const ThreatShape &, const QuerySphere &);
extern Overlap **DAT_145a5cf50;
extern float DAT_1437233c0, DAT_145ac7a08;
struct ActorHandle {
  unsigned value;
  bool operator==(const ActorHandle &h) const { return value == h.value; }
  bool operator!=(const ActorHandle &h) const { return value != h.value; }
  bool operator!() const { return value == 0; }
};
struct CombatThreat {
  char shapeState[0x48];
  float startTime, endTime;
  unsigned flags;
  ActorHandle source, target;
  bool accepts(const ActorHandle &id) const { return source != id && (!target || target == id); }
  bool FUN_1410a6a90(float start, float end, ThreatShape &out) const;
};
struct ThreatWindow {
  const float &first, &last;
  bool overlaps(const CombatThreat &v) const {
    return !(v.startTime - DAT_145ac7a08 > last) && v.endTime - DAT_145ac7a08 >= first;
  }
};
struct ThreatEntry {
  unsigned key;
  CombatThreat *value;
  ThreatEntry *next;
};
struct ThreatMap;
struct ThreatIterator {
  enum Position { First, End };
  ThreatIterator(const ThreatMap &table, Position position);
  ThreatEntry *entry;
  ThreatEntry *limit;

  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  ThreatIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  ThreatEntry *operator->() const { return entry; }
  bool operator!=(const ThreatIterator &other) const { return entry != other.entry; }
};

struct ThreatLock {
  void FUN_141b10930();
  void FUN_141b10bf0();
};
struct ThreatReadGuard {
  ThreatLock *lock;
  explicit ThreatReadGuard(ThreatLock &source) : lock(&source) { lock->FUN_141b10930(); }
  void release() {
    if (lock) {
      lock->FUN_141b10bf0();
      lock = 0;
    }
  }
};
struct ThreatMap {
  char managerState[0x10];
  unsigned flags, capacity, freeCount, lastFree;
  ThreatEntry *sentinel;
  void *allocator;
  ThreatEntry *entries;
  ThreatLock lock;
  unsigned size() const { return capacity - freeCount; }
};
inline ThreatIterator::ThreatIterator(const ThreatMap &t, Position position) : entry(0), limit(0) {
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

bool FUN_1410a90d0(ThreatMap &map, const ActorHandle &actor, const Point3 &center, float radius,
                   float start) {
  bool hit = false;
  if (map.size()) {
    float endTime = DAT_1437233c0 + start;
    ThreatWindow window = {start, endTime};
    QuerySphere sphere(center, radius);

    ThreatReadGuard guard(map.lock);
    ThreatIterator it(map, ThreatIterator::First);
    ThreatIterator end(map, ThreatIterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    for (; it != end && action == Continue; ++it) {
      const ActorHandle id = actor;
      const CombatThreat &threat = *it->value;

      if (threat.accepts(id) && window.overlaps(threat)) {
        const QuerySphere &query = sphere;
        ThreatShape shape;
        if (threat.FUN_1410a6a90(window.first, window.last, shape) &&
            DAT_145a5cf50[shape.type][query.type](shape, query))
          hit = true;
      }
      action = hit ? Stop : Continue;
    }
    guard.release();
  }
  return hit;
}
}   // namespace f4m_1410a90d0

// @f4 0x1410a93f0
namespace f4m_1410a93f0 {
struct SaveStream;

void FUN_140d09c70(SaveStream* stream, uint32_t count);

// Writes each table entry to the stream it captures.
struct WriteEntryFunctor
{
    SaveStream** stream;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;

    uint32_t size() const { return capacity - free; }
    void FUN_1410aaf50(WriteEntryFunctor& functor);
};

struct TrailingData
{
    void FUN_140e8f180(SaveStream* stream);
};

struct SavedTables
{
    uint8_t unk00[0x10];
    EntryTable entries;
    uint8_t unk20[0x20];
    TrailingData trailing;

    void FUN_1410a93f0(SaveStream* stream);
};

void SavedTables::FUN_1410a93f0(SaveStream* stream)
{
    FUN_140d09c70(stream, entries.size());
    WriteEntryFunctor functor = { &stream };
    entries.FUN_1410aaf50(functor);
    trailing.FUN_140e8f180(stream);
}
}   // namespace f4m_1410a93f0

// @f4 0x1410a9450
namespace f4m_1410a9450 {
// src: PC_PDB_2019 0x1410a9450

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;           // 00
};

// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019
class CombatThreat : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue.m_pObject;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value.m_pObject = 0;
            free->value = arValue.m_pObject;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, NiPointer<CombatThreat>, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, NiPointer<CombatThreat>,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    ThreatTraits;

// src: PC_PDB_2019 (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>)
struct ThreatHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<ThreatTraits> m_table;  // 08
};

// src: PC_PDB_2019 (BSTSingletonSDM base)
class CombatThreatMapBase
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatThreatMap : public CombatThreatMapBase
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ThreatHashMap ThreatMap;                // 08
    uint64_t Lock;                          // 38 (BSReadWriteLock)
    AITimeStamp fLastThreatAddedTimeStamp;  // 40
};

// src: PC_PDB_2019 0x1410a9450
void CombatThreatMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t ithreatID;
        NiPointer<CombatThreat> spthreat;
        apLoadGameBuffer->LoadFormID(ithreatID);
        spthreat = static_cast<CombatThreat*>(CombatObjectSaved::Load(apLoadGameBuffer));
        ThreatMap.m_table.SetAt(ithreatID, spthreat);
        spthreat.Release();
    }
    fLastThreatAddedTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410a9450

// @f4 0x1410a97d0
namespace f4m_1410a97d0 {
float FUN_140660b60(float, float, float, float);

extern float DAT_1437234e0;
extern float DAT_142c4b1f0;
extern float DAT_1437234f8;

float FUN_1410a97d0(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x120);
    const float value2 = DAT_1437234e0;
    if (!(value1 > value2)) {
        const float value3 = DAT_142c4b1f0;
        return value3;
    }
    const float value3 = *reinterpret_cast<const float*>(arg2 + 0x128);
    const float value4 = *reinterpret_cast<const float*>(arg2 + 0x124);
    const float callResult1 = FUN_140660b60(value4, value3, value1, value2);
    const float value6 = DAT_1437234f8;
    if (callResult1 > value6) {
        return callResult1;
    }
    const float value7 = DAT_142c4b1f0;
    return value7;
}
}   // namespace f4m_1410a97d0

// @f4 0x1410a9860
namespace f4m_1410a9860 {
struct Node_1410a9860
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410a9860* a_node, Node_1410a9860* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410a9860
{
    Node_1410a9860* node;
};

uint32_t FUN_1410a9860(NodeRef_1410a9860* a_this, Node_1410a9860* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410a9860

// @f4 0x1410a98d0
namespace f4m_1410a98d0 {
struct Node_1410a98d0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410a98d0* a_node, Node_1410a98d0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410a98d0
{
    Node_1410a98d0* node;
};

uint32_t FUN_1410a98d0(NodeRef_1410a98d0* a_this, Node_1410a98d0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410a98d0

// @f4 0x1410a9940
namespace f4m_1410a9940 {
struct Node_1410a9940 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410a9940)(Node_1410a9940*, Node_1410a9940*);
extern PredFn_1410a9940** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1410a9940(Node_1410a9940** a, Node_1410a9940* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410a9940* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410a9940

// @f4 0x1410a99e0
namespace f4m_1410a99e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle: a typed handle)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Untyped(arOther) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class NiPoint3;

// src: PC_PDB_2019 (Actor: its position at 0xd0)
class Actor
{
public:
    ActorHandle GetActorHandle();

    char cData00[0xd0];
    char kPosition[0xc];   // 0xd0 (NiPoint3)

    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(kPosition); }
};

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual bool IsInRange(const NiPoint3& arPosition, float afRadius) const;   // slot 8 (+0x40)

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(const ActorHandle& arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    char cData08[0x34 - 0x8];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSScrapArrayAllocator;

// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float DAT_145ac7a08;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor, sorted by priority.
class lambda_9c04280e47993e33d810220192b6c744
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    Actor* const& rpActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const float& rfRadius;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a99e0
BSContainer::ForEachResult lambda_9c04280e47993e33d810220192b6c744::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat)
    {
        if (pThreat->ThreatensActor(rpActor->GetActorHandle())
            && !(arspThreat->fStartTime - DAT_145ac7a08 > rfEndTime)
            && arspThreat->fEndTime - DAT_145ac7a08 >= rfStartTime
            && arspThreat->IsInRange(rpActor->GetPosition(), rfRadius)
            && arspThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
        {
            ThreatPriorityCompare kCompare;
            rThreats.InsertSorted(arspThreat, kCompare);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410a99e0

// @f4 0x1410a9b90
namespace f4m_1410a9b90 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle: a typed handle)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Untyped(arOther) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(ActorHandle arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    char cData00[0x34];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSScrapArrayAllocator;

// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float DAT_145ac7a08;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor in a time window, sorted by priority.
class lambda_d01f0cae6567f8c47dea01d1ea997392
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    const ActorHandle& rhActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a9b90
BSContainer::ForEachResult lambda_d01f0cae6567f8c47dea01d1ea997392::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat
        && pThreat->ThreatensActor(rhActor)
        && !(pThreat->fStartTime - DAT_145ac7a08 > rfEndTime)
        && pThreat->fEndTime - DAT_145ac7a08 >= rfStartTime
        && pThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
    {
        ThreatPriorityCompare kCompare;
        rThreats.InsertSorted(arspThreat, kCompare);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410a9b90

// @f4 0x1410a9d10
namespace f4m_1410a9d10 {
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiShapeID;     // inferred
        uint8_t uiShapeType;    // inferred
    };

    class GenericShape
    {
    public:
        union
        {
            Shape header;
            // CreateCollisionShape copies each concrete shape into this 160-byte buffer.
            unsigned char shapeData[160];
        };
    };
}

using CombatMathUtilities::Shape;
using CombatMathUtilities::GenericShape;

typedef bool (*CollisionTest)(const Shape&, const Shape&);
extern CollisionTest** DAT_145a5cf50;
extern float DAT_145ac7a08;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The source and target are serialized as reference handles.
template<unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iHandle(rhs.iHandle) {}
    bool operator!=(const BSUntypedPointerHandle& rhs) const { return iHandle != rhs.iHandle; }
    bool operator==(const BSUntypedPointerHandle& rhs) const { return iHandle == rhs.iHandle; }
    operator bool() const { return iHandle != 0; }
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class Actor;

class AITimeStamp
{
public:
    float fTime;  // inferred
};

class CombatThreat : public NiRefObject
{
public:
    // kLocation, kAngles and fRadius are inferred from CreateCollisionShape; other names unknown.
    unsigned int uiUnknown10;
    unsigned int uiUnknown14;
    NiPoint3 kLocation;
    NiPoint3 kAngles;  // passed to NiMatrix3::FromEulerAnglesZYX
    float fRadius;
    float uiUnknown34;  // meaning unknown
    float uiUnknown38;  // meaning unknown
    float uiUnknown3C;  // meaning unknown
    float uiUnknown40;  // meaning unknown
    float uiUnknown44;  // meaning unknown
    AITimeStamp startTime;
    AITimeStamp endTime;
    unsigned int uiUnknown50;
    BSPointerHandle<Actor> sourceHandle;
    BSPointerHandle<Actor> targetHandle;

protected:
    friend struct lambda_42492db2c56243c15d783fe48a92317a;
    bool CreateCollisionShape(float, float, GenericShape&) const;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

struct lambda_42492db2c56243c15d783fe48a92317a
{
    // Captures inferred from CheckLocationForThreats.
    const BSPointerHandle<Actor>& actorHandle;
    const float& start;
    const float& end;
    const Shape& query;
    bool& found;

    BSContainer::ForEachResult operator()(const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410a9d10
BSContainer::ForEachResult lambda_42492db2c56243c15d783fe48a92317a::operator()(
    const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const
{
    const BSPointerHandle<Actor> actor = actorHandle;
    const CombatThreat& threat = *arspThreat.m_pObject;
    if (threat.sourceHandle != actor
        && (!threat.targetHandle || threat.targetHandle == actor)
        && !(threat.startTime.fTime - DAT_145ac7a08 > end)
        && threat.endTime.fTime - DAT_145ac7a08 >= start)
    {
        const Shape& locationShape = query;
        GenericShape shape;
        shape.header.uiShapeType = 0xff;
        if (threat.CreateCollisionShape(start, end, shape)
            && DAT_145a5cf50[shape.header.uiShapeType][locationShape.uiShapeType](shape.header, locationShape))
            found = true;
    }

    return found ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1410a9d10

// @f4 0x1410a9f40
namespace f4m_1410a9f40 {
extern "C" void FUN_140d09a20(void* self, uint32_t value, uint32_t flags);
extern "C" void FUN_14108bbf0(void* self, void* value);

extern "C" int FUN_1410a9f40(void** self, uint32_t* a, void** b)
{
    void* inner = *self;
    FUN_140d09a20(*static_cast<void**>(inner), *a, 0);
    FUN_14108bbf0(*static_cast<void**>(*self), *b);
    return 1;
}
}   // namespace f4m_1410a9f40

// @f4 0x1410a9fa0
namespace f4m_1410a9fa0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410a9fa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a9fa0
