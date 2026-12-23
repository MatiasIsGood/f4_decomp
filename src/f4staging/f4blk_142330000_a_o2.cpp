// src/f4staging/f4blk_142330000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x14233a030
namespace f4m_14233a030 {
// Finds the record for the argument.  src: reasoned name
extern "C" long long FUN_14233a510(void* aSelf, void* a2);

// The array entry.  src: reasoned name
struct Entry
{
    char m_auData[0x38];
};

// The object that owns the array.  src: reasoned name
struct Self
{
    Entry* m_pArray;  // 0x00
};

// Returns the record for the argument, or null when there is none.
// src: reasoned name
Entry* FUN_14233a030(Self* self, void* a2)
{
    long long index = FUN_14233a510(self, a2);
    if (index >= 0)
        return (Entry*)((char*)self->m_pArray + 0x20 + index * 0x38);
    return NULL;
}
}   // namespace f4m_14233a030

// @f4 0x14233a070
namespace f4m_14233a070 {
struct Tag_14233a070 {};

struct Key_14233a070
{
    union                            
    {
        uint64_t words[2];          
        uint8_t bytes[16];          
    };
};

struct Extra_14233a070
{
    uint64_t value0;                 
    uint64_t value1;                 
    uint64_t value2;                 
};

struct Source_14233a070
{
    Key_14233a070* key;              
    Extra_14233a070* extra;          
};

struct Entry_14233a070
{
    uint64_t key0;                   
    uint64_t key1;                   
    uint64_t value0;                 
    uint64_t value1;                 
    uint64_t value2;                 
    uint64_t unk28;                  
    uint64_t unk30;                  
};

struct Table_14233a070
{
    uint64_t unk00;                  
    uint64_t mask;                   
    uint64_t unk10;                  
    uint64_t unk18;                  
    Entry_14233a070 entries[1];      
};

struct Map_14233a070
{
    Table_14233a070* table;          
};

struct KeyData_14233a5c0;
int64_t FUN_14233a5c0(void** containerPtr, KeyData_14233a5c0** keyPtr, uint64_t index);
extern void FUN_14233a300(Map_14233a070* map, void* context, Source_14233a070* source, uint64_t hash);

void FUN_14233a070(Map_14233a070* map, void* context, Source_14233a070* source, Tag_14233a070)
{
    uint64_t index = 16;
    Key_14233a070* key = (&source->key)[0];
    uint64_t hash = 0x1505;
    do {
        hash = hash * 0x1003f + key->bytes[--index];
    } while (0 != index);

    Table_14233a070* table = (&map->table)[0];
    if (table != 0) {
        int64_t slot = FUN_14233a5c0((void**)map, (KeyData_14233a5c0**)source, hash & table->mask);
        if (slot >= 0) {
            table->entries[slot].key0 = key->words[0];
            table->entries[slot].key1 = key->words[1];
            Extra_14233a070* extra = source->extra;
            table->entries[slot].value0 = extra->value0;
            table->entries[slot].value1 = (&extra->value1)[0];
            table->entries[slot].value2 = extra->value2;
            return;
        }
    }
    FUN_14233a300(map, context, source, hash);
}
}   // namespace f4m_14233a070

// @f4 0x14233a140
namespace f4m_14233a140 {
struct HashValue {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct HashEntry {
    int64_t next;
    uint64_t key;
    HashValue value;

    HashEntry() {}
    HashEntry(int64_t nextIndex, const HashEntry& source)
        : next(nextIndex)
        , key(source.key)
        , value(source.value)
    {
    }
};

struct HashStorage {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct HashTable {
    HashStorage* storage;
};

void FUN_14233b1c0(HashTable* table);

void FUN_14233a140(HashTable* table, void* unused, const HashValue* value, uint64_t index)
{
    FUN_14233b1c0(table);
    index &= table->storage->mask;
    table->storage->count++;
    HashStorage* storage = table->storage;
    int64_t next = storage->entries[index].next;
    HashEntry* entry = &storage->entries[index];
    if (next == -2) {
        entry->next = -1;
        entry->value = *value;
        entry->key = index;
    } else {
        uint64_t mask = storage->mask;
        uint64_t freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (storage->entries[freeIndex].next != -2);
        HashEntry* freeEntry = &storage->entries[freeIndex];
        if (entry->key == index) {
            new (freeEntry) HashEntry(next, *entry);
            entry->value = *value;
            entry->next = freeIndex;
            entry->key = index;
        } else {
            HashEntry* previous = &storage->entries[entry->key];
            while (previous->next != index) {
                previous = &storage->entries[previous->next];
            }
            new (freeEntry) HashEntry(next, *entry);
            previous->next = freeIndex;
            entry->value = *value;
            entry->next = -1;
            entry->key = index;
        }
    }
}
}   // namespace f4m_14233a140

// @f4 0x14233a300
namespace f4m_14233a300 {
// Inserts a key and value into an open-addressed hash table whose slots chain by index:
// grows the table when it is more than 80% full, then places the entry in its home slot,
// moving an entry that does not belong there to a free slot first.

struct KeyPart
{
    uint64_t a;
    uint64_t b;
};

struct ValuePart
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct InsertArgs
{
    const KeyPart*   key;
    const ValuePart* value;
};

struct SlotData
{
    void Set(const InsertArgs* args)
    {
        key = *args->key;
        value = *args->value;
    }

    KeyPart   key;
    ValuePart value;
};

struct Slot
{
    int64_t   next;             // -2 = free, -1 = end of chain
    uint64_t  home;
    SlotData  data;
};

struct SlotTable
{
    uint64_t count;
    uint64_t mask;
    Slot     slots[1];
};

struct ChainTable
{
    SlotTable* table;
};

void FUN_14233ca40(ChainTable* map, void* context, uint64_t size);

void FUN_14233a300(ChainTable* map, void* context, const InsertArgs* args, uint64_t hash)
{
    SlotTable* t = map->table;
    if (!t)
        FUN_14233ca40(map, context, 8);
    else if (t->count * 5 > t->mask * 4 + 4)
        FUN_14233ca40(map, context, t->mask * 2 + 2);

    hash &= map->table->mask;
    map->table->count++;
    t = map->table;
    Slot* s = &t->slots[hash];
    int64_t next = s->next;
    if (next == -2) {
        s->next = -1;
        s->data.Set(args);

    } else {
        uint64_t free = hash;
        do
            free = (free + 1) & t->mask;
        while (t->slots[free].next != -2);
        Slot* target = &t->slots[free];
        if (s->home == hash) {
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            s->data.Set(args);

            s->next = free;
        } else {
            Slot* prev = &t->slots[s->home];
            while (prev->next != (int64_t)hash)
                prev = &t->slots[prev->next];
            if (target) {
                target->next = next;
                target->home = s->home;
                target->data = s->data;

            }
            prev->next = free;
            s->data.Set(args);

            s->next = -1;
        }
    }
    s->home = hash;
}
}   // namespace f4m_14233a300

// @f4 0x14233a510
namespace f4m_14233a510 {
struct Key_14233a510
{
    bool operator==(const Key_14233a510& other) const { return other.a == a && other.c == c && other.b == b; }

    uint32_t a;         // 0x00
    uint32_t b;         // 0x04
    uint64_t c;         // 0x08
};

// Scaleform FixedSizeHash<C>: sdbm hash over the key's bytes.
struct FixedSizeHash_14233a510
{
    static uint64_t SDBM_Hash(const void* dataIn, uint64_t size, uint64_t seed = 5381)
    {
        const uint8_t* data = (const uint8_t*)dataIn;
        uint64_t h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (uint64_t)data[size];
        }
        return h;
    }

    uint64_t operator()(const Key_14233a510& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(Key_14233a510);
        return SDBM_Hash(p, size);
    }
};

struct Node_14233a510
{
    bool operator==(const Key_14233a510& key) const { return first == key; }

    Key_14233a510 first;    // 0x00
    char second[0x18];      // 0x10
};

struct Entry_14233a510
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;    // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;     // 0x08
    Node_14233a510 value;   // 0x10
};

struct TableType_14233a510
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_14233a510 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndex.
struct HashSet_14233a510
{
    const Entry_14233a510& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t findIndexCore(const Key_14233a510& key, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry_14233a510* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    int64_t FUN_14233a510(const Key_14233a510& key) const;

    TableType_14233a510* pTable;
};

int64_t HashSet_14233a510::FUN_14233a510(const Key_14233a510& key) const
{
    if (pTable == 0)
        return -1;
    uint64_t hashValue = FixedSizeHash_14233a510()(key) & pTable->sizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace f4m_14233a510

// @f4 0x14233a5c0
namespace f4m_14233a5c0 {
struct KeyData_14233a5c0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
};

struct Node_14233a5c0 {
    int64_t next;     
    uint64_t key;     
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

int64_t FUN_14233a5c0(void** containerPtr, KeyData_14233a5c0** keyPtr, uint64_t index)
{
    Node_14233a5c0* nodes = (Node_14233a5c0*)*containerPtr;
    int64_t result = index;

    Node_14233a5c0* node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
    if (node->next != -2 && node->key == index)
    {
        for (;;)
        {
            if (node->key == index)
            {
                KeyData_14233a5c0* key = *keyPtr;
                if (key->unk00 == node->unk10 &&
                    key->unk08 == node->unk18 &&
                    key->unk04 == node->unk14)
                {
                    return result;
                }
            }

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node_14233a5c0*)((uint8_t*)nodes + result * 0x38 + 0x10);
        }
    }

    return -1;
}
}   // namespace f4m_14233a5c0

// @f4 0x14233a630
namespace f4m_14233a630 {
int64_t FUN_14233a630(int64_t *argument1,int *argument2,int64_t argument3)
{
  int64_t *value1;
  int64_t value2 = argument3;

  value1 = (int64_t *)(argument3 * 0x38 + 0x10 + *argument1);
  if ((*value1 != -2) && (value1[1] == argument3)) {
    while( true ) {
      if ((value1[1] == argument3) &&
         (((*argument2 == (int)value1[2] && (*(int64_t *)(argument2 + 2) == value1[3])) &&
          (argument2[1] == *(int *)((int64_t)value1 + 0x14))))) {
        return value2;
      }
      value2 = *value1;
      if (value2 == -1) break;
      value1 = (int64_t *)(value2 * 0x38 + 0x10 + *argument1);
    }
  }
  return -1;
}
}   // namespace f4m_14233a630

// @f4 0x14233a6a0
namespace f4m_14233a6a0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14233a6a0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a6a0

// @f4 0x14233a6b0
namespace f4m_14233a6b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14233a6b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a6b0

// @f4 0x14233a6c0
namespace f4m_14233a6c0 {
struct Block40_FUN_14233a6c0
{
    uint64_t a, b, c, d, e;

    Block40_FUN_14233a6c0* FUN_14233a6c0(const Block40_FUN_14233a6c0* o);
};

Block40_FUN_14233a6c0* Block40_FUN_14233a6c0::FUN_14233a6c0(const Block40_FUN_14233a6c0* o)
{
    a = o->a;
    b = o->b;
    c = o->c;
    d = o->d;
    e = o->e;
    return this;
}
}   // namespace f4m_14233a6c0

// @f4 0x14233a6f0
namespace f4m_14233a6f0 {
uint64_t FUN_14233a6f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value6 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value6 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value11;
    return arg1;
}
}   // namespace f4m_14233a6f0

// @f4 0x14233a720
namespace f4m_14233a720 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14233a720(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a720

// @f4 0x14233a730
namespace f4m_14233a730 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14233a730(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14233a730

// @f4 0x14233a740
namespace f4m_14233a740 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



Object* FUN_14233a740(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	apThis->u20 = apArg1->u10;
	apThis->u28 = apArg1->u18;
	apThis->u30 = apArg1->u20;
	return apThis;
}
}   // namespace f4m_14233a740

// @f4 0x14233a770
namespace f4m_14233a770 {
struct Src_14233a770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Inner_14233a770 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Arg_14233a770 {
    Inner_14233a770* first;
    Inner_14233a770* second;
};

extern "C" Src_14233a770* FUN_14233a770(Src_14233a770* self, Arg_14233a770* arg, uint64_t value)
{
    self->unk00 = value;
    Inner_14233a770* first = arg->first;
    self->unk10 = first->unk00;
    self->unk18 = first->unk08;
    Inner_14233a770* second = arg->second;
    self->unk20 = second->unk00;
    self->unk28 = second->unk08;
    self->unk30 = second->unk10;
    return self;
}
}   // namespace f4m_14233a770

// @f4 0x14233a7b0
namespace f4m_14233a7b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};



Object* FUN_14233a7b0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	return apThis;
}
}   // namespace f4m_14233a7b0

// @f4 0x14233a7f0
namespace f4m_14233a7f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_14233a7f0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_14233a7f0

// @f4 0x14233a810
namespace f4m_14233a810 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_14233a810(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14233a810

// @f4 0x14233a820
namespace f4m_14233a820 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_14233a820(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14233a820

// @f4 0x14233a830
namespace f4m_14233a830 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_14233a830(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233a830

// @f4 0x14233a880
namespace f4m_14233a880 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_14233a880(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233a880

// @f4 0x14233a970
namespace f4m_14233a970 {
struct PoolOwner;

extern const void* DAT_142eeb750[];

// Slot links of a pooled entry.
struct PoolSlot {
    void* first;
    void* last;
    uint8_t payload[0x68];

    PoolSlot() : first(0), last(0) {}
};

struct SequencedPoolSlot {
    uint64_t sequence;
    PoolSlot slot;
};

struct PoolList {
    void* head;
    void* tail;
    PoolList() : head(0), tail(0) {}
};
struct PoolLink {
    void* next;
    PoolLink() : next(0) {}
};
struct PoolHeader {
    const void* const* dispatch;
    PoolList pending;
    PoolList active;
    PoolOwner* owner;
    PoolLink recycled;

    PoolHeader(PoolOwner* poolOwner) : owner(poolOwner) { dispatch = DAT_142eeb750; }
};

struct SlotPool : PoolHeader {
    SequencedPoolSlot large[0x507];
    PoolSlot small[0x1fb];
    void* current;
    uint32_t activeCount;

    SlotPool(PoolOwner* poolOwner);
};

SlotPool::SlotPool(PoolOwner* poolOwner) : PoolHeader(poolOwner) {
    current = 0;
    activeCount = 0;
    memset(small, 0, sizeof(small));
    memset(large, 0, sizeof(large));
}
}   // namespace f4m_14233a970

// @f4 0x14233aca0
namespace f4m_14233aca0 {
extern "C" {
    typedef void (*FUN_VTABLE_CALL_14206C1D0)(void*);
    void FUN_14233e780(void* param);
}

void FUN_14233aca0(void* self) {
    void* target = *(void**)((uint8_t*)self + 0x10);
    if (target != nullptr) {
        void** vtable = (void**)(*(void**)target);
        FUN_VTABLE_CALL_14206C1D0 func = (FUN_VTABLE_CALL_14206C1D0)(*(void**)((uint8_t*)vtable + 0x10));
        func(target);
    }
    FUN_14233e780(self);
}
}   // namespace f4m_14233aca0

// @f4 0x14233ad00
namespace f4m_14233ad00 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_14233ad00(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233ad00

// @f4 0x14233ad40
namespace f4m_14233ad40 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_14233ad40(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233ad40

// @f4 0x14233ad80
namespace f4m_14233ad80 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_14233ad80(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14233ad80

// @f4 0x14233adc0
namespace f4m_14233adc0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14233adc0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_14233adc0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_14233adc0

// @f4 0x14233ae80
namespace f4m_14233ae80 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_14233ae80(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233ae80

// @f4 0x14233aec0
namespace f4m_14233aec0 {
void FUN_142148260(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14233aec0(void* apArg1, int apArg2)
{
    FUN_142148260(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14233aec0

// @f4 0x14233aef0
namespace f4m_14233aef0 {
class Heap_14233aef0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_14233aef0* DAT_146577eb0;

class Releasable_14233aef0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Release();            // 0x10
};

struct ReleasePtr_14233aef0
{
    Releasable_14233aef0* object;
};

// Stand-in for the base class; its destructor is FUN_14233e780.
class Base_FUN_14233e780
{
public:
    virtual ~Base_FUN_14233e780();

    static void operator delete(void* memory) { DAT_146577eb0->Free(memory); }

    char pad08[0x8];
};

class Derived_14233aef0 : public Base_FUN_14233e780
{
public:
    void* FUN_14233aef0(uint32_t flags);

    ReleasePtr_14233aef0 resource;     // 0x10
};

// Deleting destructor: releases the resource, runs the base destructor, and frees the object when bit 0 is set.
void* Derived_14233aef0::FUN_14233aef0(uint32_t flags)
{
    if (resource.object)
        resource.object->Release();
    this->Base_FUN_14233e780::~Base_FUN_14233e780();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14233aef0

// @f4 0x14233af40
namespace f4m_14233af40 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14233e780(void* apThis);

void* FUN_14233af40(void* apThis, unsigned int auiFlags)
{
	FUN_14233e780(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14233af40

// @f4 0x14233af80
namespace f4m_14233af80 {
// src: PC_PDB_2019 0x14233af80
namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };
struct VertexFormat
{
    unsigned int Size;
    const VertexElement* pElements;
    void* pSysFormat;
    VertexFormat() : pSysFormat(0) {}
};

template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLast;

    T* AddItems(T* pitems, unsigned int count);
    T* AddItem()
    {
        ensureCountAvailable(1);
        T* p = new (&pLast->Items[pLast->Count]) T();
        pLast->Count++;
        return p;
    }
private:
    void ensureCountAvailable(unsigned int count);
};

template <class K, class V, int KeyPageSize, int ValuePageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        K* pKeys;
        unsigned int KeyCount;
        V Value;
    };
    PagedItemBuffer<K, KeyPageSize> Keys;
    PagedItemBuffer<ValueItem, ValuePageSize> Values;

    V* Add(K** ppnewKeys, K* keys, unsigned int count)
    {
        *ppnewKeys = Keys.AddItems(keys, count);
        ValueItem* pitem = Values.AddItem();
        if (*ppnewKeys && pitem)
        {
            pitem->pKeys = *ppnewKeys;
            pitem->KeyCount = count;
            return &pitem->Value;
        }
        return 0;
    }
};

template VertexFormat* MultiKeyCollection<VertexElement, VertexFormat, 32, 8>::Add(VertexElement**, VertexElement*, unsigned int);

} }
}   // namespace f4m_14233af80
