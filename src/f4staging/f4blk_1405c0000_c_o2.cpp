// src/f4staging/f4blk_1405c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1405cc030
namespace f4m_1405cc030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1405d0a20(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1405cc030(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_1405d0a20(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1405cc030

// @f4 0x1405cc0f0
namespace f4m_1405cc0f0 {
extern "C" {
void FUN_1405d0a30(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1405cc0f0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 40)) {
                FUN_1405d0a30(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 40) = nullptr;
            }
            entries += 48;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1405cc0f0

// @f4 0x1405cc1b0
namespace f4m_1405cc1b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct TableEntry
{
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

void FUN_1405d0a40(uint64_t* key, uint64_t* value);

struct EntryTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void FUN_1405cc1b0();
};

void EntryTable::FUN_1405cc1b0()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1405d0a40(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        TableEntry* storage = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_1405cc1b0

// @f4 0x1405cc270
namespace f4m_1405cc270 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1405d0a50(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1405cc270(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1405d0a50(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405cc270

// @f4 0x1405cc330
namespace f4m_1405cc330 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

void FUN_1405d0a60(MapEntry* keySlot, uint64_t* valueSlot);

// Hash map (BSTHashMap layout) whose entries are released and freed here.
struct OwnedMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t good;       // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void FUN_1405cc330();
};

// Destroys every used entry, frees the entry block and resets the map to empty.
void OwnedMap::FUN_1405cc330()
{
    if (entries)
    {
        MapEntry* entry = entries;
        for (uint32_t count = capacity; count != 0;)
        {
            --count;
            if (entry->next)
            {
                FUN_1405d0a60(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        good = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        good = 0;
    }
}
}   // namespace f4m_1405cc330

// @f4 0x1405cc3f0
namespace f4m_1405cc3f0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1405d0a70(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1405cc3f0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1405d0a70(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1405cc3f0

// @f4 0x1405cc630
namespace f4m_1405cc630 {
class TESForm;
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory()
{
    FUN_140151c30(45);
    FUN_140151af0(this);
}
}   // namespace f4m_1405cc630

// @f4 0x1405cc6c0
namespace f4m_1405cc6c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1405cc6c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1405cc6c0

// @f4 0x1405cc700
namespace f4m_1405cc700 {
uint64_t FUN_1402aa9c0();
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b111f0(uint64_t);

uint64_t FUN_1405cc700(uint64_t arg1)
{
    FUN_1402aa9c0();
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value141 == 0)) {
        FUN_141b111f0(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    FUN_141b10fc0(arg1 + 0x10);
    return FUN_141b11250(arg1);
}
}   // namespace f4m_1405cc700

// @f4 0x1405cc760
namespace f4m_1405cc760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142cb9d48[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_140324160(uint64_t);
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_1405cc760(uint64_t *argument1)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = (int64_t *)argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cb9d48);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[3];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[4];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value2 = (uint64_t *)argument1[5];
  if (value2 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
  }
  argument1[5] = 0;
  FUN_140324160((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1405cc760

// @f4 0x1405cc8d0
namespace f4m_1405cc8d0 {
extern "C" void FUN_140054d30(void* self);
extern "C" void FUN_140146400(void* self);
extern "C" void FUN_140138110(void* self);
extern "C" void FUN_140140f30(void* self);
extern "C" void FUN_140139580(void* self);
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_14014c920(void* self);
extern "C" void FUN_1401667f0(void* self);
extern "C" void FUN_14014e540(void* self);
extern "C" void FUN_140148170(void* self);
extern "C" void FUN_140326ca0(void* self);
extern "C" uint8_t DAT_142c4bf38[];
extern "C" uint8_t DAT_142c87a38[];

struct Cls_1405cc8d0 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x60];
    uint8_t unk_c8[0x08];
    uint8_t unk_d0[0x18];
    uint8_t unk_e8[0x10];
    uint8_t unk_f8[0x28];
    uint8_t unk_120[0x08];
    uint8_t unk_128[0x08];
    uint8_t unk_130[0x08];
    uint8_t unk_138[0x10];
    uint8_t unk_148[0x10];
    uint8_t unk_158[0x20];
    uint8_t unk_178[0x10];
    uint8_t unk_188[0x18];
    uint8_t unk_1a0[0x08];
};

extern "C" void FUN_1405cc8d0(Cls_1405cc8d0* self)
{
    void* vftable = DAT_142c4bf38;
    FUN_140054d30(&self->unk_1a0);
    FUN_140146400(&self->unk_188);
    FUN_140138110(&self->unk_178);
    FUN_140140f30(&self->unk_158);
    *reinterpret_cast<void**>(&self->unk_148) = vftable;
    FUN_140139580(&self->unk_138);
    *reinterpret_cast<void**>(&self->unk_130) = DAT_142c87a38;
    FUN_141b427e0(&self->unk_128);
    *reinterpret_cast<void**>(&self->unk_120) = vftable;
    FUN_14014c920(&self->unk_f8);
    FUN_1401667f0(&self->unk_e8);
    FUN_14014e540(&self->unk_d0);
    FUN_140148170(&self->unk68);
    FUN_140326ca0(self);
}
}   // namespace f4m_1405cc8d0

// @f4 0x1405cc9f0
namespace f4m_1405cc9f0 {
class MemoryManager;
uint8_t * FUN_1405cc9f0(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend uint8_t * FUN_1405cc9f0(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint64_t FUN_140140f00(uint8_t *);
bool FUN_140333e50(uint8_t *, uint8_t *);
bool FUN_140333fe0(uint8_t *, uint8_t *);
bool FUN_1405c5290(uint8_t *, uint8_t *);

uint8_t FUN_141b10d00(uint8_t *);
void FUN_141b10fc0(uint8_t *);
uint8_t FUN_141b10fd0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);

uint8_t * FUN_1405cc9f0(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *this_00;
    uint8_t *v3;

    if (!((*(int64_t *)(a1 + 0x10) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x10) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x10) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v1 != (uint8_t *)0x0) {
                FUN_141b10fd0(v1);
                FUN_141b10d00((uint8_t *)(v1 + 0x10));
                v3 = v1;
            }
            else {
                v3 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x10) = v3;
        }
        FUN_1405c5290 (*(uint8_t **)(a1 + 0x10), *(uint8_t **)(self + 0x10));
    }
    else {
        v3 = *(uint8_t **)(self + 0x10);
        if (v3 != (uint8_t *)0x0) {
            if (*(int64_t *)v3 != 0) {
                FUN_141b111f0(v3);
                *(uint32_t *)(v3 + 0x10) = 0;
            }
            FUN_141b10fc0((uint8_t *)(v3 + 0x10));
            FUN_141b11250(v3);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
        }
        *(uint64_t *)(self + 0x10) = 0;
    }
    v3 = (uint8_t *)0x0;
    if (!((*(int64_t *)(a1 + 0x18) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x18) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x18) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                FUN_141b10fd0(v2);
                FUN_141b10d00((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x18) = v1;
        }
        FUN_140333fe0 (*(uint8_t **)(a1 + 0x18), *(uint8_t **)(self + 0x18));
    }
    else {
        v1 = *(uint8_t **)(self + 0x18);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                FUN_141b111f0(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            FUN_141b10fc0((uint8_t *)(v1 + 0x10));
            FUN_141b11250(v1);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x18) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x20) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x20) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x20) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                FUN_141b10fd0(v2);
                FUN_141b10d00((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x20) = v1;
        }
        FUN_140333e50 (*(uint8_t **)(a1 + 0x20), *(uint8_t **)(self + 0x20));
    }
    else {
        v1 = *(uint8_t **)(self + 0x20);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                FUN_141b111f0(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            FUN_141b10fc0((uint8_t *)(v1 + 0x10));
            FUN_141b11250(v1);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x20) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x28) == 0) || (*(int *)(*(int64_t *)(a1 + 0x28) + 0x18) == 0))) {
        if (*(int64_t *)(self + 0x28) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = (uint8_t *)FUN_140140f00(this_00);
            }
            *(uint8_t **)(self + 0x28) = v3;
        }
        (*(void (**)(int64_t *, uint64_t))(**(int64_t **)(self + 0x28) + 0x30))(*(int64_t **)(self + 0x28),*(uint64_t *)(a1 + 0x28));
    }
    else {
        (*(void (**)(uint8_t *))(*(int64_t *)self + 0x10))(self);
    }
    *(uint16_t *)(self + 0x34) = *(uint16_t *)(a1 + 0x34);
    return self;
}
}   // namespace f4m_1405cc9f0

// @f4 0x1405ccdc0
namespace f4m_1405ccdc0 {
extern int (__cdecl *DAT_142c18038)(const char*, const char*);

struct Named_1405ccdc0
{
    char pad00[0x10];
    const char* name;       // 0x10

    uint8_t FUN_1405ccdc0(const char* other);
};

static inline int Equals_1405ccdc0(const char* a, const char* b)
{
    if (a && b)
        return DAT_142c18038(a, b) == 0;
    return 0;
}

uint8_t Named_1405ccdc0::FUN_1405ccdc0(const char* other)
{
    return Equals_1405ccdc0(name, other);
}
}   // namespace f4m_1405ccdc0
