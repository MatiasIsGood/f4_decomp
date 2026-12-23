// src/f4staging/f4blk_1410c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <new>

// @f4 0x1410cb080
namespace f4m_1410cb080 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_1410c4200(void* self);

struct Cls_1410cb080 {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1410cb080(Cls_1410cb080* self, Cls_1410cb080* other)
{
    uint32_t oldCount = other->count;
    uint32_t newCount = oldCount + 0x20;
    FUN_14086c050(other, newCount);
    uint32_t prev = other->count;
    other->count = newCount;
    uint8_t* p = static_cast<uint8_t*>(other->data) + prev;
    if (p != nullptr) {
        FUN_141b10fd0(p);
        FUN_141b10d00(p + 0x10);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    uint8_t* q = static_cast<uint8_t*>(other->data) + other->offset120;
    FUN_1410c4200(q);
}
}   // namespace f4m_1410cb080

// @f4 0x1410cb0e0
namespace f4m_1410cb0e0 {
extern "C" {
    void FUN_1410c4150(void* param1);
}

void FUN_1410cb0e0(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3]; 
    
    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));
    
    FUN_1410c4150(target_ptr);
    
    arg1_uint32[3] -= 0x20;
}
}   // namespace f4m_1410cb0e0

// @f4 0x1410cb120
namespace f4m_1410cb120 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1410cb120(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1410cb120(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1410cb120

// @f4 0x1410cb180
namespace f4m_1410cb180 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1410cb180
{
    uint64_t key;
    uint64_t value;
    HashEntry_1410cb180* next;
};

struct HashMap_1410cb180
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1410cb180* sentinel;
    uint64_t unk18;
    HashEntry_1410cb180* entries;
};

bool FUN_1410cb180(HashMap_1410cb180* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1410cb180* found = nullptr;
    if (map->entries) {
        HashEntry_1410cb180* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1410cb180

// @f4 0x1410cb220
namespace f4m_1410cb220 {
extern int DAT_145ad8a88;
extern unsigned char DAT_145ad8a80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb6d0();

void* FUN_1410cb220()
{
    if ((DAT_145ad8a88 & 1) == 0)
    {
        DAT_145ad8a88 = DAT_145ad8a88 | 1;
        FUN_141b41d40(DAT_145ad8a80, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb6d0);
    }
    return DAT_145ad8a80;
}
}   // namespace f4m_1410cb220

// @f4 0x1410cb280
namespace f4m_1410cb280 {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* FUN_1410cb280(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::FUN_1410cb280(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1410cb280

// @f4 0x1410cb300
namespace f4m_1410cb300 {
extern int DAT_145ad8a88;
extern unsigned char DAT_145ad8a80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb6d0();

void* FUN_1410cb300()
{
    if ((DAT_145ad8a88 & 1) == 0)
    {
        DAT_145ad8a88 = DAT_145ad8a88 | 1;
        FUN_141b41d40(DAT_145ad8a80, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beb6d0);
    }
    return DAT_145ad8a80;
}
}   // namespace f4m_1410cb300

// @f4 0x1410cb410
namespace f4m_1410cb410 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_1410c4750(void* self, void* arg);

struct Cls_1410cb410 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_1410cb410(Cls_1410cb410* self, Cls_1410cb410* other, void* arg)
{
    uint32_t ebx = other->unk0c + 0x20;
    FUN_14086c050(other, ebx);
    uint32_t eax = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rbx = static_cast<uint8_t*>(other->unk00) + eax;
    if (rbx != nullptr) {
        FUN_141b10fd0(rbx);
        FUN_141b10d00(rbx + 0x10);
        *reinterpret_cast<uint32_t*>(rbx + 0x18) = 0;
    }
    void* rcx = static_cast<uint8_t*>(other->unk00) + other->unk120;
    FUN_1410c4750(rcx, arg);
}
}   // namespace f4m_1410cb410

// @f4 0x1410cb480
namespace f4m_1410cb480 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1410cb5c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1410cb480(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1410cb5c0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1410cb480

// @f4 0x1410cb590
namespace f4m_1410cb590 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_1410c46d0(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_1410cb590(void* unused, LookupSource* source, void* arg)
{
    FUN_1410c46d0(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1410cb590

// @f4 0x1410cb5b0
namespace f4m_1410cb5b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1410cb710(void*);

void FUN_1410cb5b0(Object* apArg1)
{
    FUN_1410cb710(&apArg1->m8);
}
}   // namespace f4m_1410cb5b0

// @f4 0x1410cb5c0
namespace f4m_1410cb5c0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1410cb280(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410cb5c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1410cb280(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1410cb5c0

// @f4 0x1410cb710
namespace f4m_1410cb710 {
struct HashMap_1410cb710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1410ca8f0(HashMap_1410cb710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1410cb480(HashMap_1410cb710* map);

void FUN_1410cb710(HashMap_1410cb710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1410ca8f0(map, map->entries, keyHash, key, value, &result))
        FUN_1410cb480(map);
}
}   // namespace f4m_1410cb710

// @f4 0x1410cb7d0
namespace f4m_1410cb7d0 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_1410c4330(unsigned __int64, Ptr*);
void FUN_1410cb7d0(int, Ptr* p) { FUN_1410c4330(p->m_off + p->m_base, p); }
}   // namespace f4m_1410cb7d0

// @f4 0x1410cb7e0
namespace f4m_1410cb7e0 {
class CombatBehaviorParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf200(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool FUN_1410cb7e0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParallel>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf200(thread);
}
}   // namespace f4m_1410cb7e0

// @f4 0x1410cb7f0
namespace f4m_1410cb7f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1410cb7f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410cb7f0

// @f4 0x1410cb810
namespace f4m_1410cb810 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1410cb810(void **item);
};

bool HolderStub::FUN_1410cb810(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410cb810

// @f4 0x1410cb850
namespace f4m_1410cb850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410cb850(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410cb850

// @f4 0x1410cb860
namespace f4m_1410cb860 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410cb860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cb860

// @f4 0x1410cb8b0
namespace f4m_1410cb8b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410cb8b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410cb8b0

// @f4 0x1410cb900
namespace f4m_1410cb900 {
struct FixedString {
  const char *data;
};
void FUN_141b41ca0(FixedString *);

// src: RTTI identifies the CombatBehaviorTreeNode vtable installed by this constructor.
class CombatBehaviorTreeNode {
public:
  CombatBehaviorTreeNode();
  virtual ~CombatBehaviorTreeNode();

  FixedString name;
  CombatBehaviorTreeNode *parent;
  CombatBehaviorTreeNode **children;
  uint32_t count;
};

CombatBehaviorTreeNode::CombatBehaviorTreeNode() {
  FUN_141b41ca0(&name);
  parent = 0;
  children = 0;
  count = 0;
}
}   // namespace f4m_1410cb900

// @f4 0x1410cb940
namespace f4m_1410cb940 {
extern "C" void* DAT_142d66718;
extern "C" void FUN_141b41e60(void* self);

struct CombatBehaviorTreeNode_1410cb940 {
    void* vtable;
    uint8_t unk08[0x10];
    void** items;
    uint32_t count;
};

extern "C" void FUN_1410cb940(CombatBehaviorTreeNode_1410cb940* self)
{
    self->vtable = &DAT_142d66718;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr) {
                void** vt = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vt[0])(item, 1);
            }
            ++i;
        } while (i < self->count);
    }
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1410cb940

// @f4 0x1410cb9a0
namespace f4m_1410cb9a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1410cb9a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1410cb9a0

// @f4 0x1410cb9b0
namespace f4m_1410cb9b0 {
class DispatchInterface1410cb9b0_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141b41fe0(uint64_t);

uint64_t FUN_1410cb9b0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1410cb9b0_7*>(arg1)->Invoke();
    const uint64_t callResult2 = FUN_141b41fe0(callResult1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult2);
    if (value4 != 0x21) {
        return callResult2;
    }
    return (callResult2 + 1);
}
}   // namespace f4m_1410cb9b0

// @f4 0x1410cbb40
namespace f4m_1410cbb40 {
struct FUN_1410cbb40_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void* FUN_1410cbb40(FUN_1410cbb40_Struct* self, uint64_t* keyPtr)
{
    uint32_t count = self->unk20;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t* items = self->unk18;
        uint64_t key = *keyPtr;
        uint64_t* item = items;
        do {
            if (*(uint64_t*)(*(uint64_t*)item + 8) == key) {
                if (index != 0xFFFFFFFF) {
                    return (void*)items[index];
                }
                return nullptr;
            }
            ++index;
            ++item;
        } while (index < count);
    }
    return nullptr;
}
}   // namespace f4m_1410cbb40

// @f4 0x1410cbb80
namespace f4m_1410cbb80 {
struct Cls_1410cbb80 {
    uint8_t unk00[0x18];
    void** unk18;
    uint32_t unk20;
};

extern "C" int FUN_1410cbb80(Cls_1410cbb80* self, void** key)
{
    uint32_t count = self->unk20;
    uint32_t idx = 0;
    if (count != 0) {
        void* k = *key;
        void** p = self->unk18;
        do {
            void* entry = *p;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) == k) {
                return static_cast<int>(idx);
            }
            ++idx;
            ++p;
        } while (idx < count);
    }
    return -1;
}
}   // namespace f4m_1410cbb80

// @f4 0x1410cbbc0
namespace f4m_1410cbbc0 {
// Does nothing (an empty override or callback).
void FUN_1410cbbc0()
{
}
}   // namespace f4m_1410cbbc0

// @f4 0x1410cbbd0
namespace f4m_1410cbbd0 {
// Does nothing (an empty override or callback).
void FUN_1410cbbd0()
{
}
}   // namespace f4m_1410cbbd0

// @f4 0x1410cbbe0
namespace f4m_1410cbbe0 {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 4 of CombatBehaviorTreeCreateContextNodeBase's vtable) and a reasoned name: the node is done, so the behavior thread it
// was given goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    FUN_1410c7be0(thread);
}
}   // namespace f4m_1410cbbe0

// @f4 0x1410cbbf0
namespace f4m_1410cbbf0 {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

// Moves a behavior thread to the current node's parent node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// Ends this node: the behavior thread it was given goes back to the parent node.
void FUN_1410cbbf0(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    FUN_1410c7be0(thread);
}
}   // namespace f4m_1410cbbf0

// @f4 0x1410cbc00
namespace f4m_1410cbc00 {
// Does nothing (an empty override or callback).
void FUN_1410cbc00()
{
}
}   // namespace f4m_1410cbc00

// @f4 0x1410cbc10
namespace f4m_1410cbc10 {
// Does nothing (an empty override or callback).
void FUN_1410cbc10()
{
}
}   // namespace f4m_1410cbc10

// @f4 0x1410cbc20
namespace f4m_1410cbc20 {
class CombatBehaviorTreeCreateContextNodeBase;

bool FUN_1410cbc20(const CombatBehaviorTreeCreateContextNodeBase*)
{
    return true;
}
}   // namespace f4m_1410cbc20

// @f4 0x1410cbc30
namespace f4m_1410cbc30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_1410cbc30(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_1410cbc30

// @f4 0x1410cbc40
namespace f4m_1410cbc40 {
// FUN_1410cbc40: calls virtual function 1 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_1410cbc40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc40* inner;  // 28

    void FUN_1410cbc40();
};

void Object_1410cbc40::FUN_1410cbc40()
{
    inner->Unk01();
}
}   // namespace f4m_1410cbc40

// @f4 0x1410cbc60
namespace f4m_1410cbc60 {
// FUN_1410cbc60: calls virtual function 2 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1410cbc60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc60* inner;  // 28

    void FUN_1410cbc60();
};

void Object_1410cbc60::FUN_1410cbc60()
{
    inner->Unk02();
}
}   // namespace f4m_1410cbc60

// @f4 0x1410cbc80
namespace f4m_1410cbc80 {
// FUN_1410cbc80: calls virtual function 3 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbc80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object_1410cbc80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbc80* inner;  // 28

    void FUN_1410cbc80();
};

void Object_1410cbc80::FUN_1410cbc80()
{
    inner->Unk03();
}
}   // namespace f4m_1410cbc80

// @f4 0x1410cbca0
namespace f4m_1410cbca0 {
// FUN_1410cbca0: calls virtual function 4 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbca0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_1410cbca0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbca0* inner;  // 28

    void FUN_1410cbca0();
};

void Object_1410cbca0::FUN_1410cbca0()
{
    inner->Unk04();
}
}   // namespace f4m_1410cbca0

// @f4 0x1410cbcc0
namespace f4m_1410cbcc0 {
// FUN_1410cbcc0: calls virtual function 5 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbcc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_1410cbcc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbcc0* inner;  // 28

    void FUN_1410cbcc0();
};

void Object_1410cbcc0::FUN_1410cbcc0()
{
    inner->Unk05();
}
}   // namespace f4m_1410cbcc0

// @f4 0x1410cbce0
namespace f4m_1410cbce0 {
// FUN_1410cbce0: calls virtual function 6 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbce0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1410cbce0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbce0* inner;  // 28

    void FUN_1410cbce0();
};

void Object_1410cbce0::FUN_1410cbce0()
{
    inner->Unk06();
}
}   // namespace f4m_1410cbce0

// @f4 0x1410cbd00
namespace f4m_1410cbd00 {
// FUN_1410cbd00: calls virtual function 7 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbd00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1410cbd00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbd00* inner;  // 28

    void FUN_1410cbd00();
};

void Object_1410cbd00::FUN_1410cbd00()
{
    inner->Unk07();
}
}   // namespace f4m_1410cbd00

// @f4 0x1410cbd20
namespace f4m_1410cbd20 {
// FUN_1410cbd20: calls virtual function 8 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_1410cbd20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object_1410cbd20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_1410cbd20* inner;  // 28

    void FUN_1410cbd20();
};

void Object_1410cbd20::FUN_1410cbd20()
{
    inner->Unk08();
}
}   // namespace f4m_1410cbd20

// @f4 0x1410cbd40
namespace f4m_1410cbd40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int32_t mc; // +0xc
    uint8_t pad10[0x130];
    void* m140; // +0x140
};

struct Object2
{
    void* __restrict m0; // +0x0
};

void FUN_14086c050(Object*, unsigned int);
void FUN_1410c7c40(Object*, unsigned int);

void FUN_1410cbd40(void* apArg1, Object* apArg2)
{
    int value = apArg2->mc + 8;
    void* __restrict value2 = apArg2->m140;
    FUN_14086c050(apArg2, 8 + (&apArg2->mc)[0]);
    int value3;
    value3 = (&apArg2->mc)[0];
    apArg2->mc = value;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3));
    sub->m0 = value2;
    FUN_1410c7c40(apArg2, 0);
}
}   // namespace f4m_1410cbd40

// @f4 0x1410cbda0
namespace f4m_1410cbda0 {
uint64_t FUN_1410c7c10(uint64_t, uint64_t);

uint64_t FUN_1410cbda0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(static_cast<uint64_t>((value1 + 0xfffffff8u)) + value41);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 0xfffffff8u);
    return FUN_1410c7c10(arg2, value171);
}
}   // namespace f4m_1410cbda0

// @f4 0x1410cbdd0
namespace f4m_1410cbdd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_1410cbdd0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1410cbdd0

// @f4 0x1410cbde0
namespace f4m_1410cbde0 {
// Whether a node can be the root of a combat behavior tree: it has exactly one child (the count at +0x20) and no parent (+0x10).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatBehaviorTreeNode); the fields are named by their offset
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    unsigned char unknown008[0x8];
    CombatBehaviorTreeNode* unknown010;   // 010
    unsigned char unknown018[0x8];
    uint32_t unknown020;                  // 020
};

// src: RTTI (CombatBehaviorTreeRootNode)
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
public:
    bool FUN_1410cbde0(const CombatBehaviorTreeNode* node);
};

bool CombatBehaviorTreeRootNode::FUN_1410cbde0(const CombatBehaviorTreeNode* node)
{
    return node->unknown020 == 1 && !node->unknown010;
}
}   // namespace f4m_1410cbde0

// @f4 0x1410cbe00
namespace f4m_1410cbe00 {
// Does nothing (an empty override or callback).
void FUN_1410cbe00()
{
}
}   // namespace f4m_1410cbe00

// @f4 0x1410cbe10
namespace f4m_1410cbe10 {
extern "C" void FUN_14086c050(void* self, uint32_t size);

struct FUN_1410cbe10_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t offset;
    uint8_t unk10[0x130];
    uint64_t value;
};

extern "C" void FUN_1410cbe10(FUN_1410cbe10_Struct* self, FUN_1410cbe10_Struct* src)
{
    uint32_t newOffset = src->offset + 8;
    uint64_t value = src->value;
    FUN_14086c050(src, newOffset);
    uint32_t oldOffset = src->offset;
    src->offset = newOffset;
    uint64_t* slot = reinterpret_cast<uint64_t*>(src->data + oldOffset);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *slot = value;
}
}   // namespace f4m_1410cbe10

// @f4 0x1410cbe60
namespace f4m_1410cbe60 {
struct FixedString;
void FUN_141b41d40(FixedString* string, const char* text);

struct FixedString
{
    const char* text;

    explicit FixedString(const char* name) throw()
    {
        FUN_141b41d40(this, name);
    }
};

extern FixedString DAT_145ad8ad0;
extern uint32_t DAT_145ad8ad8;
void DAT_142beb780();

int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_1410cbe60()
{
    const uint32_t initialized = 1;
    if (!(DAT_145ad8ad8 & initialized))
    {
        DAT_145ad8ad8 |= initialized;
        FixedString* name = new (&DAT_145ad8ad0) FixedString("CombatBehaviorTreeRootNode");
        FUN_142936bcc(DAT_142beb780);
    }
    return &DAT_145ad8ad0;
}
}   // namespace f4m_1410cbe60

// @f4 0x1410cbec0
namespace f4m_1410cbec0 {
extern uint8_t *FUN_1408a2410(void *table, const void *key);
extern uint32_t FUN_1410c7c80(void *state, void *linkedNode);
extern uint32_t FUN_1410c7be0(void *state);

// src: RTTI CombatBehaviorTreeLinkNode; reasoned resolution of a linked node.
uint32_t ResolveCombatBehaviorLink(const void *node, void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  uint8_t *context = *reinterpret_cast<uint8_t **>(data + 0x158);
  void *table = *reinterpret_cast<void **>(context + 0x68);
  uint8_t *entry = FUN_1408a2410(
      table, static_cast<const uint8_t *>(node) + 0x28);
  if (entry) {
    void *linkedNode = *reinterpret_cast<void **>(entry + 0x10);
    if (linkedNode)
      return FUN_1410c7c80(state, linkedNode);
  }
  *reinterpret_cast<uint32_t *>(data + 0x148) = 1;
  return FUN_1410c7be0(state);
}
}   // namespace f4m_1410cbec0

// @f4 0x1410cbf20
namespace f4m_1410cbf20 {
// src: RTTI (CombatBehaviorTreeLinkNode). Virtual slot 8: valid when the argument has no pending entries (+0x20)
// and the linked tree named at +0x28 exists in the tree registry (FUN_1408a95c0, looked up by FUN_1410ca080).
// Real names unknown.

struct TreeRegistry1410cbf20;
TreeRegistry1410cbf20* FUN_1408a95c0();
void* FUN_1410ca080(TreeRegistry1410cbf20* registry, const void* name);

struct Argument1410cbf20
{
    char unk00[0x20];
    uint32_t pendingCount;   // 20
};

// src: RTTI (CombatBehaviorTreeLinkNode)
class CombatBehaviorTreeLinkNode
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool Validate(Argument1410cbf20* argument);   // slot 8

    char unk08[0x28 - 0x08];
    char treeName[8];   // 28
};

bool CombatBehaviorTreeLinkNode::Validate(Argument1410cbf20* argument)
{
    bool valid = true;
    if (argument->pendingCount != 0)
        valid = false;
    if (!FUN_1410ca080(FUN_1408a95c0(), treeName))
        valid = false;
    return valid;
}
}   // namespace f4m_1410cbf20

// @f4 0x1410cbf80
namespace f4m_1410cbf80 {
extern int DAT_145ad8ae8;
extern unsigned char DAT_145ad8ae0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beb770();

void* FUN_1410cbf80()
{
    if ((DAT_145ad8ae8 & 1) == 0)
    {
        DAT_145ad8ae8 = DAT_145ad8ae8 | 1;
        FUN_141b41d40(DAT_145ad8ae0, "CombatBehaviorTreeLinkNode");
        FUN_142936bcc(FUN_142beb770);
    }
    return DAT_145ad8ae0;
}
}   // namespace f4m_1410cbf80

// @f4 0x1410cbff0
namespace f4m_1410cbff0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410cbff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cbff0
