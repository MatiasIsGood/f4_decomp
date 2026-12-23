// src/f4staging/f4blk_140d60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140d65020
namespace f4m_140d65020 {
void FUN_1403c80b0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d65020(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* value3 = *reinterpret_cast<char**>(arg1);
    FUN_1403c80b0(value3, value2);
    return 1;
}
}   // namespace f4m_140d65020

// @f4 0x140d65040
namespace f4m_140d65040 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* FUN_140d65040(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140d65040

// @f4 0x140d650b0
namespace f4m_140d650b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140fbdef0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d650b0(void* apArg1, int apArg2)
{
    FUN_140fbdef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d650b0

// @f4 0x140d65110
namespace f4m_140d65110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b50370(void*, int);

void* FUN_140d65110(void* apArg1, int apArg2)
{
    FUN_141b50370(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d65110

// @f4 0x140d65170
namespace f4m_140d65170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d65170(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d65170

// @f4 0x140d651e0
namespace f4m_140d651e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d651e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d651e0

// @f4 0x140d652d0
namespace f4m_140d652d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d652d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d652d0

// @f4 0x140d653d0
namespace f4m_140d653d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void FUN_140d645d0(Object*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void FUN_140d653d0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 v0 = apArg1->u0 >> 4;
	FUN_140d645d0(apThis, apThis->u20, (unsigned int)(v0), apArg1, auiArg2);
}
}   // namespace f4m_140d653d0

// @f4 0x140d65420
namespace f4m_140d65420 {
struct Object_140d65420
{
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;         
};

struct PointerMapNode_140d65420
{
    uint64_t key;           
    PointerMapNode_140d65420* next;   
};

struct PointerMap_140d65420
{
    uint64_t unk00;             
    uint32_t field08;             
    uint32_t bucketMask;        
    uint64_t unk10;             
    PointerMapNode_140d65420* end;        
    uint64_t unk20;             
    PointerMapNode_140d65420* buckets;    
};

bool FUN_140d65420(PointerMap_140d65420* map, const uint64_t* key)
{
    PointerMapNode_140d65420* found = nullptr;
    PointerMapNode_140d65420* bucket = map->buckets;
    if (bucket != nullptr)
    {
        uint64_t index = ((uint32_t)(*key >> 4)) & (map->bucketMask - 1);
        PointerMapNode_140d65420* node = &bucket[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr)
                    break;
            } while (node != map->end);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        Object_140d65420* object = (Object_140d65420*)found->key;
        if (object != nullptr)
        {
            _InterlockedIncrement((long*)&object->field08);
            if (_InterlockedDecrement((long*)&object->field08) == 0)
                object->unk08();
        }
    }
    return result;
}
}   // namespace f4m_140d65420

// @f4 0x140d654a0
namespace f4m_140d654a0 {
struct HashEntry_140d654a0
{
    uint64_t value;     // 00
    HashEntry_140d654a0* next;    // 08
};

struct HashTable_140d654a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d654a0* FUN_140d654a0(HashTable_140d654a0* table, HashEntry_140d654a0* entries)
{
    HashEntry_140d654a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d654a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d654a0

// @f4 0x140d654f0
namespace f4m_140d654f0 {
// FUN_140d654f0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d654f0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d654f0(const Entry_140d654f0* a_it, const Entry_140d654f0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d654f0* FUN_140d654f0(Entry_140d654f0* a_begin, Entry_140d654f0* a_end)
{
    while (IsEmpty_140d654f0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d654f0

// @f4 0x140d65510
namespace f4m_140d65510 {
// Returns the pointer stored at the start of the object it is given.
void* FUN_140d65510(void* const* holder)
{
    return *holder;
}
}   // namespace f4m_140d65510

// @f4 0x140d65520
namespace f4m_140d65520 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt0By4(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) >> 0x4;
}
}   // namespace f4m_140d65520

// @f4 0x140d65530
namespace f4m_140d65530 {
extern "C" uint64_t FUN_140d65530(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140d65530

// @f4 0x140d65550
namespace f4m_140d65550 {
extern "C" uint64_t FUN_140d65550(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140d65550

// @f4 0x140d65570
namespace f4m_140d65570 {
class DecrementAndMask {
public:
    uint32_t FUN_140d65570(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::FUN_140d65570(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_140d65570

// @f4 0x140d65580
namespace f4m_140d65580 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_140d65580(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_140d65580

// @f4 0x140d655a0
namespace f4m_140d655a0 {
// Does nothing (an empty override or callback).
void FUN_140d655a0()
{
}
}   // namespace f4m_140d655a0

// @f4 0x140d655b0
namespace f4m_140d655b0 {
// The object's virtual table; slot 4 is the buffer predicate.  src: reasoned name
struct ObjectVTable {
    void* m_pad000[4];
    bool (*m_pMethod4)(void* self, void* buf);   // +0x20
};

// The object.  src: reasoned name
struct Object {
    ObjectVTable* m_pVTable;          // +0x00
    uint8_t m_pad008[0x20];
    void (*m_pMethod5)(void* buf);    // +0x28
};

// Drains the buffer until the predicate returns false.  src: reasoned name
bool FUN_140d655b0(Object* self)
{
    uint8_t buf[0x80];
    memset(buf, 0, 0x80);

    bool more = true;
    while (more)
    {
        more = self->m_pVTable->m_pMethod4(self, buf);
        if (more)
            self->m_pMethod5(buf);
    }

    return false;
}
}   // namespace f4m_140d655b0

// @f4 0x140d65680
namespace f4m_140d65680 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): hash chain cells; the entry word carries the
// key tagged in its upper bits.
struct Cell16D {
    unsigned long long entry;    // 0x00
    Cell16D* next;               // 0x08
};

// Private stand-in (Q5 debt): hash table header.
struct Hash16D {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    Cell16D* buckets;           // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_140d657e0(Hash16D* self, Cell16D* table, unsigned long long key,
                    Cell16D* cell);

// Doubles the bucket table (minimum 8 cells), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked cells of the old
// table under their untagged key, then hands the old block back to the pool.
void FUN_140d65680(Hash16D* self)
{
    unsigned int oldCount = self->bucketCount;
    Cell16D* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    Cell16D* newTable = (Cell16D*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        Cell16D* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        Cell16D* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_140d657e0(self, self->buckets, s->entry >> 4, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_140d65680

// @f4 0x140d657e0
namespace f4m_140d657e0 {
// src: reasoned names for a pointer-key hash table and its collision chains.
struct PointerHashEntry {
    uintptr_t key;
    PointerHashEntry* next;
};

struct PointerHashTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    PointerHashEntry* sentinel;
};

// src: reasoned name for insertion into a pointer-key hash table.
bool InsertPointerHashEntry(PointerHashTable* table, PointerHashEntry* entries,
                            uint32_t hash, const PointerHashEntry* value)
{
    if (entries) {
    uint32_t mask = table->capacity - 1;
    PointerHashEntry* bucket = &entries[hash & static_cast<uint64_t>(mask)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        bucket->next = table->sentinel;
        --table->freeCount;
        return true;
    }

    PointerHashEntry* freeEntry = 0;
    if (table->freeCount) {
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            PointerHashEntry* entry = &entries[table->freeIndex];
            if (!entry->next)
                freeEntry = entry;
        } while (!freeEntry);
        --table->freeCount;
    }

    PointerHashEntry* owner = &entries[static_cast<uint32_t>(bucket->key >> 4) & static_cast<uint64_t>(mask)];
    if (bucket == owner) {
        memcpy_s(freeEntry, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {

    while (owner->next != bucket)
        owner = owner->next;
    memcpy_s(freeEntry, sizeof(PointerHashEntry), bucket, sizeof(PointerHashEntry));
    owner->next = freeEntry;
    memcpy_s(bucket, sizeof(PointerHashEntry), value, sizeof(PointerHashEntry));
    bucket->next = table->sentinel;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d657e0

// @f4 0x140d65970
namespace f4m_140d65970 {
extern uint32_t FUN_140d64730(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);
extern void FUN_140d65680(uint64_t);

void FUN_140d65970(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint64_t value1;
  char value2;
  uint8_t buffer8 [8];

  value1 = *argument2;
  value2 = FUN_140d64730((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(buffer8));
  while (value2 == '\0') {
    FUN_140d65680((uint64_t)(argument1));
    value2 = FUN_140d64730((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint32_t)(value1 >> 4 & 0xffffffff), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(buffer8));
  }
  return;
}
}   // namespace f4m_140d65970

// @f4 0x140d65a50
namespace f4m_140d65a50 {
char* FUN_141d80640(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d65a50(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = FUN_141d80640(arg1, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 >> 8;
    uint32_t value4 = value3 & 0x1f;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    bool value6 = value4 != value5;
    return value6;
}
}   // namespace f4m_140d65a50

// @f4 0x140d65af0
namespace f4m_140d65af0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d65af0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d65af0

// @f4 0x140d65b40
namespace f4m_140d65b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d65b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d65b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d65b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140d65b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d65b40(void* context, Entry140d65b40** item)
{
    EntryManager140d65b40* manager = DAT_1458cd0a0;
    Entry140d65b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d65b40

// @f4 0x140d65b90
namespace f4m_140d65b90 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140d65b90: notify the optional object, then report success.
int FUN_140d65b90(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140d65b90

// @f4 0x140d65bc0
namespace f4m_140d65bc0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d65bc0(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[6](arg0);
    }
    return 1;
}
}   // namespace f4m_140d65bc0

// @f4 0x140d65bf0
namespace f4m_140d65bf0 {
struct MiscStatHandler;
struct Stat;
struct StatSource {
    uintptr_t unknown00[7];
    void* source;
};
struct EventManager {
    uintptr_t unknown00;
    uint8_t events[8];
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern EventManager* DAT_1458d4980;
extern MiscStatHandler DAT_143790778;
extern Stat DAT_1458df1a8;
extern void* DAT_145aa4388;
void FUN_1401e7180();
void FUN_140d69360(void* events, MiscStatHandler* handler);
int FUN_1401e1260(Stat* stat, int increment, bool update);
StatSource* FUN_14006b2a0();
int FUN_1403fb480(void* manager, void* source);

extern MiscStatHandler DAT_143790820;
void FUN_140e96dc0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908b8;
void FUN_14037d4a0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907b8;
void FUN_140d1d6c0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907b0;
void FUN_1412b0b40(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790780;
void FUN_140e964c0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790770;
void FUN_140e95c50(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790768;
void FUN_140335d20(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790748;
void FUN_140d6d9d0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790750;
void FUN_140e95fb0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790758;
void FUN_140e96040(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790760;
void FUN_140e96790(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790808;
void FUN_140e96670(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790788;
void FUN_140fc81b0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790828;
void FUN_140e95ce0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907d0;
void FUN_140e96c10(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790858;
void FUN_140e95b30(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790840;
void FUN_140e96b80(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907a8;
void FUN_140e95e90(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908d0;
void FUN_140e96160(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790818;
void FUN_140e96550(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790790;
void FUN_1405d4100(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790798;
void FUN_140577bd0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790738;
void FUN_140d6da30(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907c0;
void FUN_140e95ad0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907c8;
void FUN_140d6dbb0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908e8;
void FUN_140e96af0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790810;
void FUN_140e96700(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907f0;
void FUN_140e961f0(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790730;
void FUN_140161f20(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907f8;
void FUN_1401f4130(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790800;
void FUN_1401f3dd0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437908a0;
void FUN_14129c050(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907d8;
void FUN_140e96280(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907e0;
void FUN_140e96ca0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907e8;
void FUN_140e96310(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790870;
void FUN_140d6da90(MiscStatHandler* handler);
extern MiscStatHandler DAT_143790888;
void FUN_140d6daf0(MiscStatHandler* handler);
extern MiscStatHandler DAT_1437907a0;
void FUN_140f5bbf0(MiscStatHandler* handler);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    void Restore() const { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

// src: RTTI of the miscellaneous-stat event handlers registered here.
void RegisterMiscStatEventHandlers() {
    SavedThreadContext context(0x57);
    FUN_1401e7180();
    FUN_140e96dc0(&DAT_143790820);  // LocationDiscoveryMiscStatHandler
    FUN_14037d4a0(&DAT_1437908b8);  // LocationCleared
    FUN_140d1d6c0(&DAT_1437907b8);  // DaysPassedToMiscStatHandler
    FUN_1412b0b40(&DAT_1437907b0);  // HoursPassedToMiscStatHandler
    FUN_140d69360(DAT_1458d4980->events, &DAT_143790778);

    const int recorded = FUN_1401e1260(&DAT_1458df1a8, 0, true);
    const int current = FUN_1403fb480(DAT_145aa4388, FUN_14006b2a0()->source);
    if (current > recorded)
        FUN_1401e1260(&DAT_1458df1a8, current - recorded, true);

    FUN_140e964c0(&DAT_143790780);  // JunkItemFoundStatHandler
    FUN_140e95c50(&DAT_143790770);  // ChestLootedToMiscStatHandler
    FUN_140335d20(&DAT_143790768);  // BookReadToMiscStatHandler
    FUN_140d6d9d0(&DAT_143790748);  // ActorItemEquippedToMiscStatHandler
    FUN_140e95fb0(&DAT_143790750);  // FusionCoreConsumedToMiscStatHandler
    FUN_140e96040(&DAT_143790758);  // FusionCoreEjectedToMiscStatHandler
    FUN_140e96790(&DAT_143790760);  // PlayerAddictedToMiscStatHandler
    FUN_140e96670(&DAT_143790808);  // MineDisarmedToMiscStatHandler
    FUN_140fc81b0(&DAT_143790788);  // InventoryKillStatHandler
    FUN_140e95ce0(&DAT_143790828);  // CorpseEaten
    FUN_140e96c10(&DAT_1437907d0);  // SpeechChallengeSucceededStatHandler
    FUN_140e95b30(&DAT_143790858);  // BobbleheadCollected
    FUN_140e96b80(&DAT_143790840);  // SandmanKill
    FUN_140e95e90(&DAT_1437907a8);  // FatmanDeathsToMiscStatHandler
    FUN_140e96160(&DAT_1437908d0);  // InvestmentMade
    FUN_140e96550(&DAT_143790818);  // LevelIncreaseToMiscStatHandler
    FUN_1405d4100(&DAT_143790790);  // QuestStatusToMiscStatHandler
    FUN_140577bd0(&DAT_143790798);  // ObjectiveStateToMiscStatHandler
    FUN_140d6da30(&DAT_143790738);  // ActorKillToMiscStatHandler
    FUN_140e95ad0(&DAT_1437907c0);  // CriticalHitToMiscStatHandler
    FUN_140d6dbb0(&DAT_1437907c8);  // DisarmedToMiscStatHandler
    FUN_140e96af0(&DAT_1437908e8);  // RicochetHit
    FUN_140e96700(&DAT_143790810);  // MysteriousStrangerToMiscStatHandler
    FUN_140e961f0(&DAT_1437907f0);  // ItemCraftedToMiscStatHandler
    FUN_140161f20(&DAT_143790730);  // HarvestToMiscStatHandler
    FUN_1401f4130(&DAT_1437907f8);  // ItemScrappedToMiscStatHandler
    FUN_1401f3dd0(&DAT_143790800);  // ItemPlacedToMiscStatHandler
    FUN_14129c050(&DAT_1437908a0);  // LocksPicked
    FUN_140e96280(&DAT_1437907d8);  // ItemsPickpocketedToMiscStatHandler
    FUN_140e96ca0(&DAT_1437907e0);  // TerminalsHackedToMiscStatHandler
    FUN_140e96310(&DAT_1437907e8);  // ItemsStolenToMiscStatHandler
    FUN_140d6da90(&DAT_143790870);  // AssaultCrime
    FUN_140d6daf0(&DAT_143790888);  // MurderCrime
    FUN_140f5bbf0(&DAT_1437907a0);  // TrespassToMiscStatHandler
    context.Restore();
}
}   // namespace f4m_140d65bf0

// @f4 0x140d65e60
namespace f4m_140d65e60 {
void FUN_140161f50(char*);
void FUN_140e96df0(char*);
void FUN_14037d4d0(char*);
void FUN_140d1d6f0(char*);
void FUN_1412b0b70(char*);
void FUN_140d69510(char*, char*);
void FUN_140e964f0(char*);
void FUN_140e95c80(char*);
void FUN_140335d50(char*);
void FUN_140d6da00(char*);
void FUN_140e95fe0(char*);
void FUN_140e96070(char*);
void FUN_140e967c0(char*);
void FUN_140e966a0(char*);
void FUN_140fc81e0(char*);
void FUN_140e95d10(char*);
void FUN_140e96c40(char*);
void FUN_140e95b60(char*);
void FUN_140e96bb0(char*);
void FUN_140e95ec0(char*);
void FUN_140e96190(char*);
void FUN_140e96580(char*);
void FUN_1405d4130(char*);
void FUN_140577c00(char*);
void FUN_140d6da60(char*);
void FUN_140e95b00(char*);
void FUN_140d6dbe0(char*);
void FUN_140e96b20(char*);
void FUN_140e96730(char*);
void FUN_1401f4160(char*);
void FUN_1401f3e00(char*);
void FUN_14129c080(char*);
void FUN_140e962b0(char*);
void FUN_140e96cd0(char*);
void FUN_140e96340(char*);
void FUN_140d6dac0(char*);
void FUN_140d6db20(char*);
void FUN_140f5bc20(char*);
extern char DAT_143790730[];
extern char DAT_143790738[];
extern char DAT_143790748[];
extern char DAT_143790750[];
extern char DAT_143790758[];
extern char DAT_143790760[];
extern char DAT_143790768[];
extern char DAT_143790770[];
extern char DAT_143790778[];
extern char DAT_143790780[];
extern char DAT_143790788[];
extern char DAT_143790790[];
extern char DAT_143790798[];
extern char DAT_1437907a0[];
extern char DAT_1437907a8[];
extern char DAT_1437907b0[];
extern char DAT_1437907b8[];
extern char DAT_1437907c0[];
extern char DAT_1437907c8[];
extern char DAT_1437907d0[];
extern char DAT_1437907d8[];
extern char DAT_1437907e0[];
extern char DAT_1437907e8[];
extern char DAT_1437907f8[];
extern char DAT_143790800[];
extern char DAT_143790808[];
extern char DAT_143790810[];
extern char DAT_143790818[];
extern char DAT_143790820[];
extern char DAT_143790828[];
extern char DAT_143790840[];
extern char DAT_143790858[];
extern char DAT_143790870[];
extern char DAT_143790888[];
extern char DAT_1437908a0[];
extern char DAT_1437908b8[];
extern char DAT_1437908d0[];
extern char DAT_1437908e8[];
extern char* DAT_1458d4980;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d65e60()
{
    FUN_140161f50(DAT_143790730);
    FUN_140e96df0(DAT_143790820);
    FUN_14037d4d0(DAT_1437908b8);
    FUN_140d1d6f0(DAT_1437907b8);
    FUN_1412b0b70(DAT_1437907b0);
    char* value6 = DAT_1458d4980;
    FUN_140d69510((value6 + 0x8), DAT_143790778);
    FUN_140e964f0(DAT_143790780);
    FUN_140e95c80(DAT_143790770);
    FUN_140335d50(DAT_143790768);
    FUN_140d6da00(DAT_143790748);
    FUN_140e95fe0(DAT_143790750);
    FUN_140e96070(DAT_143790758);
    FUN_140e967c0(DAT_143790760);
    FUN_140e966a0(DAT_143790808);
    FUN_140fc81e0(DAT_143790788);
    FUN_140e95d10(DAT_143790828);
    FUN_140e96c40(DAT_1437907d0);
    FUN_140e95b60(DAT_143790858);
    FUN_140e96bb0(DAT_143790840);
    FUN_140e95ec0(DAT_1437907a8);
    FUN_140e96190(DAT_1437908d0);
    FUN_140e96580(DAT_143790818);
    FUN_1405d4130(DAT_143790790);
    FUN_140577c00(DAT_143790798);
    FUN_140d6da60(DAT_143790738);
    FUN_140e95b00(DAT_1437907c0);
    FUN_140d6dbe0(DAT_1437907c8);
    FUN_140e96b20(DAT_1437908e8);
    FUN_140e96730(DAT_143790810);
    FUN_140d6da00(DAT_143790748);
    FUN_140161f50(DAT_143790730);
    FUN_1401f4160(DAT_1437907f8);
    FUN_1401f3e00(DAT_143790800);
    FUN_14129c080(DAT_1437908a0);
    FUN_140e962b0(DAT_1437907d8);
    FUN_140e96cd0(DAT_1437907e0);
    FUN_140e96340(DAT_1437907e8);
    FUN_140d6dac0(DAT_143790870);
    FUN_140d6db20(DAT_143790888);
    FUN_140f5bc20(DAT_1437907a0);
}
}   // namespace f4m_140d65e60
