// src/f4staging/f4blk_141dd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <intrin.h>

// @f4 0x141dd2070
namespace f4m_141dd2070 {
class bhkCharProxyController;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct ControllerEntry {
  bhkCharProxyController *key;
  unsigned int value;
  ControllerEntry *next;
  ControllerEntry(bhkCharProxyController *const &k, const unsigned &v, ControllerEntry *link)
      : key(k), value(v), next(link) {}
};
struct NoOpPreviousValueFunctor {};

struct ControllerIndexTable {
  unsigned int hashPolicy;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiLastFree;
  ControllerEntry *pSentinel;
  void *pAllocator;
  ControllerEntry *pTable;

  bool FUN_141dd2bd0(ControllerEntry *apTable, unsigned int auiHashValue,
                     bhkCharProxyController *const &aKey, const unsigned int &aValue,
                     NoOpPreviousValueFunctor &arPreviousValueHandler);
  void FUN_141dd37b0();

  static unsigned int Hash(bhkCharProxyController *const &key) {
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    unsigned int hash = Hash(key);
    if (pTable) {
      ControllerEntry *entry = pTable + (hash & (uiCapacity - 1));
      if (entry->next) {
        ControllerEntry *prev = 0;
        do {
          if (entry->key == key) {
            ControllerEntry *next = entry->next;
            value = entry->value;
            if (next == pSentinel) {
              if (prev)
                prev->next = pSentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++uiFree;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != pSentinel);
      }
    }
    return false;
  }
  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    unsigned int hash = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!FUN_141dd2bd0(pTable, hash, key, value, functor))
      FUN_141dd37b0();
  }
};

// Entry allocation takes the table kernel and its slots separately.
extern ControllerEntry *FUN_141dd3580(ControllerIndexTable *self, ControllerEntry *apTable);

// @f4-second-body 0x141dd2bd0
bool ControllerIndexTable::FUN_141dd2bd0(ControllerEntry *apTable, unsigned int auiHashValue,
                                         bhkCharProxyController *const &aKey,
                                         const unsigned int &aValue,
                                         NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    ControllerEntry *slot = &apTable[(uiCapacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) ControllerEntry(aKey, aValue, pSentinel);
      --uiFree;
      result = true;
    } else {
      ControllerEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != pSentinel);
      if (!result) {
        ControllerEntry *available = FUN_141dd3580(this, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          ControllerEntry *head = &apTable[(uiCapacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) ControllerEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(ControllerEntry), slot, sizeof(ControllerEntry));
            head->next = available;
            new (slot) ControllerEntry(aKey, aValue, pSentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}

struct ControllerIndexMap {
  void *pAllocator;
  ControllerIndexTable kernel;

  __forceinline bool GetAndRemove(bhkCharProxyController *const &key, unsigned int &value) {
    return kernel.GetAndRemove(key, value);
  }

  __forceinline void SetAt(bhkCharProxyController *const &key, const unsigned int &value) {
    kernel.SetAt(key, value);
  }
};

class ControllerArray : public BSTArray<bhkCharProxyController *, BSTArrayHeapAllocator> {
public:
  bhkCharProxyController *&operator[](unsigned int i) {
    return static_cast<bhkCharProxyController **>(data)[i];
  }
  __forceinline void RemoveFast(unsigned int auiIndex, bhkCharProxyController *&last) {
    unsigned int oldSize = size;
    last = (*this)[oldSize - 1];
    unsigned int count = oldSize - auiIndex - 1;
    unsigned int moved = count < 1 ? count : 1;
    MoveItems(data, auiIndex, oldSize - moved, moved, sizeof(bhkCharProxyController *));
    --size;
  }
};

class bhkIWorldStepListener {
public:
  virtual ~bhkIWorldStepListener();
  void *listenerData;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
  bool UnregisterCharProxyController(bhkCharProxyController *apController);

  ControllerArray ProxyControllersA;
  ControllerIndexMap mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2070
bool bhkCharProxyManager::UnregisterCharProxyController(bhkCharProxyController *apController) {
  unsigned int index;
  bool success = false;
  if (mProxyControllerIndex.GetAndRemove(apController, index)) {
    bhkCharProxyController *plastController;
    ProxyControllersA.RemoveFast(index, plastController);
    success = true;
    if (plastController != apController)
      mProxyControllerIndex.SetAt(plastController, index);
  }
  return success;
}
}   // namespace f4m_141dd2070

// @f4 0x141dd2220
namespace f4m_141dd2220 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

class bhkCharProxyController;

struct ProxyControllerIndexEntry {
    bhkCharProxyController* key;
    void* value;
    ProxyControllerIndexEntry* next;
};

struct ProxyControllerIndexTable {
    uint8_t pad0[0x1c];
    uint32_t capacity;
    uint8_t pad20[8];
    ProxyControllerIndexEntry* sentinel;
    uint8_t pad30[8];
    ProxyControllerIndexEntry* entries;

    __forceinline ProxyControllerIndexEntry* find(bhkCharProxyController* const& key) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)key, 0);
        ProxyControllerIndexEntry* result = 0;
        if (entries) {
            ProxyControllerIndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const;

private:
    uint8_t pad10[0x10];
    ProxyControllerIndexTable mProxyControllerIndex;
};

// src: PC_PDB_2019 0x141dd2220
bool bhkCharProxyManager::IsCharProxyControllerRegistered(bhkCharProxyController* apController) const
{
    return mProxyControllerIndex.find(apController) ? true : false;
}
}   // namespace f4m_141dd2220

// @f4 0x141dd22b0
namespace f4m_141dd22b0 {
struct Item
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint64_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
    uint8_t unknown018[0x8];
    uint32_t unknown020;
    uint8_t unknown024[0x10];
    uint32_t count;
    uint32_t unknown038;
    uint32_t unknown03c;
    uint8_t unknown040[0x10];
    Item* items;
};

void FUN_141d7bd70(Item* item, void** data);

void FUN_141dd22b0(Object* object)
{
    if (object->unknown010 != 0)
        object->unknown020 = 0;

    Item* items = object->items;
    if (items != NULL)
    {
        uint32_t remaining = object->count;
        while (remaining--)
        {
            if (items->unknown010 != 0)
            {
                FUN_141d7bd70(items, &items->unknown008);
                items->unknown010 = 0;
            }
            ++items;
        }
    }
    else
    {
        object->count = 0;
    }

    uint32_t finalCount = object->count;
    object->unknown038 = finalCount;
    object->unknown03c = finalCount;
}
}   // namespace f4m_141dd22b0

// @f4 0x141dd2330
namespace f4m_141dd2330 {
struct hkArr_141dd2330 {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Obj_141dd2330 {
    void* first;
    hkArr_141dd2330 arr;
};

extern char DAT_14382a4d0;
void FUN_141dd3dd0(hkArr_141dd2330* arr, void* typeInfo, void* srcData, int32_t srcSize);

Obj_141dd2330* FUN_141dd2330(Obj_141dd2330* self, const Obj_141dd2330* src)
{
    self->first = src->first;
    hkArr_141dd2330* a = &self->arr;
    a->data = 0;
    a->size = 0;
    a->capacityAndFlags = 0x80000000;
    FUN_141dd3dd0(a, &DAT_14382a4d0, src->arr.data, src->arr.size);
    return self;
}
}   // namespace f4m_141dd2330

// @f4 0x141dd2750
namespace f4m_141dd2750 {
// hkMonitorStream thread-local slot and the shared timer-end marker string (as in the verified 0x142010e50).
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void timerCommand(const char* commandAndMonitor)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_commandAndMonitor = commandAndMonitor;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator16;

// src: PC_PDB_2019 (BSTArray<T, Allocator>; Clear(bool) as in its kept copy 0x141d7abd0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pBuffer)[auiIndex]; }

    void Clear(bool abFreeMemory = true)
    {
        if (this->pBuffer)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    // the game's is BSTAlignedHeapArrayAllocatorBase::Deallocate, which the shared header does not declare; never
    // reached here (Clear(false))
    void Deallocate();

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* p = static_cast<T*>(this->pBuffer) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            p[i].~T();
    }
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener();
    virtual void BeforeWholePhysicsUpdate_FinishImpl() = 0;

    void* pUnk08;
};

class bhkCharProxyController;

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    // src: reasoned name (one 48-byte interaction record)
    struct HkObjectInteraction
    {
        hkVector4f kUnk00;
        hkVector4f kUnk10;
        hkVector4f kUnk20;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::DeferredHkObjectInteractionsCmd, 0x18)
    struct DeferredHkObjectInteractionsCmd
    {
        bhkCharProxyController* pController;
        hkArray<HkObjectInteraction> kInteractions;
    };

    // src: PC_PDB_2019 (bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, 0x60)
    struct ThreadLocalCharRBDeferredCmds
    {
        // element types of the first three arrays are not known; they are trivially destructible (Clear only resets size)
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdA;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdB;
        BSTArray<bhkCharProxyController*, AlignedAllocator16> kCmdC;
        BSTArray<DeferredHkObjectInteractionsCmd, AlignedAllocator16> kInteractionCmds;
    };

    virtual void BeforeWholePhysicsUpdate_FinishImpl();

    char cUnk10[0x58 - 0x10];
    BSTArray<ThreadLocalCharRBDeferredCmds, AlignedAllocator16> DeferredCommandsA;   // 0x58
};

// bhkCharProxyController::BeforeWholePhysicsUpdate_Finish: by address, because the kit spells the allocator
// BSTAlignedHeapArrayAllocator_Allocator (its decorated name has ...Allocator@?$BSTAlignedHeapArrayAllocator@$0BA@)
void FUN_141dc4890(const BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, AlignedAllocator16>* apCommands);

// src: PC_PDB_2019 0x141dd2750
void bhkCharProxyManager::BeforeWholePhysicsUpdate_FinishImpl()
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->timerCommand("TtbhkCharProxyManager-BeforeWholePhysicsUpdate_Finish");
    FUN_141dc4890(&DeferredCommandsA);
    for (uint32_t i = 0; i < DeferredCommandsA.size; ++i)
    {
        DeferredCommandsA[i].kCmdA.Clear(false);
        DeferredCommandsA[i].kCmdB.Clear(false);
        DeferredCommandsA[i].kCmdC.Clear(false);
        DeferredCommandsA[i].kInteractionCmds.Clear(false);
    }
    monitor->timerCommand(DAT_142c630d0);
}
}   // namespace f4m_141dd2750

// @f4 0x141dd28e0
namespace f4m_141dd28e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct ProfileEntry {
    const char* label;
    uint32_t ticks;
};

struct ProfileStack {
    char field_00[8];
    ProfileEntry* top;
    char field_10[8];
    ProfileEntry* limit;

    void Push(const char* label)
    {
        if (top < limit) {
            ProfileEntry* entry = top;
            entry->label = label;
            entry->ticks = static_cast<uint32_t>(__rdtsc());
            top = entry + 1;
        }
    }
};

struct CharProxy;
void FUN_141dc4ae0(CharProxy* proxy);

class bhkCharProxyManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void AfterWholePhysicsUpdate();

    char field_08[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase proxies;
};

// src: RTTI (class, virtual function slot 9); method name from the timer label string in the executable
void bhkCharProxyManager::AfterWholePhysicsUpdate()
{
    ProfileStack* stack = static_cast<ProfileStack*>(TlsGetValue(DAT_145b02f18));
    stack->Push("TtbhkCharProxyManager-AfterWholePhysicsUpdate");

    for (uint32_t index = 0; index < proxies.size; ++index)
        FUN_141dc4ae0(static_cast<CharProxy**>(allocator.data)[index]);

    stack->Push(DAT_142c630d0);
}
}   // namespace f4m_141dd28e0

// @f4 0x141dd2980
namespace f4m_141dd2980 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141dd2980: hash a 64-bit value with the supplied seed.
uint32_t FUN_141dd2980(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141dd2980

// @f4 0x141dd29a0
namespace f4m_141dd29a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141dd29a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141dd29a0

// @f4 0x141dd29c0
namespace f4m_141dd29c0 {
struct ScatterTableEntry141dd29c0
{
    uint64_t key;
    uint32_t value;
    ScatterTableEntry141dd29c0* next;
};

struct ScatterTable141dd29c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141dd29c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141dd29c0(ScatterTable141dd29c0* table, ScatterTableEntry141dd29c0* entries, uint32_t hash, const uint64_t* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141dd29c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141dd29c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141dd29c0* next = entry->next;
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
}   // namespace f4m_141dd29c0

// @f4 0x141dd2ac0
namespace f4m_141dd2ac0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141dd2ac0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dd2ac0

// @f4 0x141dd2b10
namespace f4m_141dd2b10 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_141dd2b10(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141dd2b10

// @f4 0x141dd2b60
namespace f4m_141dd2b60 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141dd2b60
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141dd2b60(HashTableHeader_141dd2b60* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141dd2b60

// @f4 0x141dd2bd0
namespace f4m_141dd2bd0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141dd3580(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_141dd2bd0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_141dd3580(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141dd2bd0

// @f4 0x141dd2eb0
namespace f4m_141dd2eb0 {
struct Key
{
    uint64_t value;
};
struct Entry;
struct Value;
struct InsertResult;
struct Table
{
    uint8_t countsAndPolicy[0x20];
    Entry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
uint32_t FUN_141dd2d40(Table* table, Entry* entries, uint32_t hash, const Key* key,
                       const Value* value, InsertResult* result);
void FUN_141dd37b0(Table* table);

bool FUN_141dd2eb0(Table* table, const Key* key, const Value* value, InsertResult* result)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key->value, 0);
    const uint32_t hash = computedHash;

    uint32_t status = FUN_141dd2d40(table, table->entries, hash, key, value, result);
    while (!status)
    {
        FUN_141dd37b0(table);
        status = FUN_141dd2d40(table, table->entries, hash, key, value, result);
    }
    return status == 1;
}
}   // namespace f4m_141dd2eb0

// @f4 0x141dd2f50
namespace f4m_141dd2f50 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141dd37b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141dd2bd0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141dd2f50(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141dd2bd0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141dd37b0(table);
    }
}
}   // namespace f4m_141dd2f50
