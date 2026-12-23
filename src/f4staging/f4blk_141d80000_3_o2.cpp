// src/f4staging/f4blk_141d80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d83040
namespace f4m_141d83040 {
class bhkNPCollisionObjectBase;

void FUN_141d83040(bhkNPCollisionObjectBase*)
{
}
}   // namespace f4m_141d83040

// @f4 0x141d83050
namespace f4m_141d83050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d83050(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d83050

// @f4 0x141d830e0
namespace f4m_141d830e0 {
struct HashEntry_141d830e0
{
    uint64_t value;     // 00
    HashEntry_141d830e0* next;    // 08
};

struct HashTable_141d830e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141d830e0* FUN_141d830e0(HashTable_141d830e0* table, HashEntry_141d830e0* entries)
{
    HashEntry_141d830e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141d830e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141d830e0

// @f4 0x141d83130
namespace f4m_141d83130 {
// FUN_141d83130: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d83130 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d83130(const Entry_141d83130* a_it, const Entry_141d83130* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d83130* FUN_141d83130(Entry_141d83130* a_begin, Entry_141d83130* a_end)
{
    while (IsEmpty_141d83130(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d83130

// @f4 0x141d83150
namespace f4m_141d83150 {
class NiRTTI;
class bhkNPCollisionObject;
extern const NiRTTI DAT_146543d30;

// src: RTTI identifies the receiver of FUN_141d83150. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObject_GetRTTI(const bhkNPCollisionObject*)
{
    return &DAT_146543d30;
}
}   // namespace f4m_141d83150

// @f4 0x141d83160
namespace f4m_141d83160 {
class NiRTTI;
class bhkNPCollisionObjectBase;
extern const NiRTTI DAT_146543d10;

// src: RTTI identifies the receiver of FUN_141d83160. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionObjectBase_GetRTTI(const bhkNPCollisionObjectBase*)
{
    return &DAT_146543d10;
}
}   // namespace f4m_141d83160

// @f4 0x141d83170
namespace f4m_141d83170 {
extern char DAT_146543d40;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141d83170() const;
};

const void* BGSProcedureRangeExecState::FUN_141d83170() const
{
    return &DAT_146543d40;
}
}   // namespace f4m_141d83170

// @f4 0x141d83180
namespace f4m_141d83180 {
class NiRTTI;
class bhkNPCollisionProxyObject;
extern const NiRTTI DAT_146543d20;

// src: RTTI identifies the receiver of FUN_141d83180. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkNPCollisionProxyObject_GetRTTI(const bhkNPCollisionProxyObject*)
{
    return &DAT_146543d20;
}
}   // namespace f4m_141d83180

// @f4 0x141d83190
namespace f4m_141d83190 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141d83190(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141d83190

// @f4 0x141d831e0
namespace f4m_141d831e0 {
class bhkNPCollisionObjectBase;

void FUN_141d831e0(bhkNPCollisionObjectBase*)
{
}
}   // namespace f4m_141d831e0

// @f4 0x141d831f0
namespace f4m_141d831f0 {
// Stand-in for the owner object; only the entry count is named.
struct EntryCountOwner {
    uint32_t field_0;
    uint32_t count;
};

// One 16-byte entry of the holder's array; only the key is written here.
struct KeyedEntry {
    uint64_t key;
    uint64_t value;
};

// Stand-in for the holder: its entry array starts at offset 8.
struct EntryHolder {
    uint64_t field_0;
    KeyedEntry first;
};
// Clears the key of each of the owner's count entries in the holder's array.
void FUN_141d831f0(EntryCountOwner* owner, EntryHolder* holder) {
    if (holder != 0) {
        uint32_t count = owner->count;
        if (count != 0) {
            for (KeyedEntry* entry = &holder->first; count != 0; ++entry) {
                entry->key = 0;
                --count;
            }
        }
    }
}
}   // namespace f4m_141d831f0

// @f4 0x141d83210
namespace f4m_141d83210 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
};


void FUN_141d83210(Object* apArg1)
{
    apArg1->vf44();
}
}   // namespace f4m_141d83210

// @f4 0x141d83220
namespace f4m_141d83220 {
// Does nothing (an empty override or callback).
void FUN_141d83220()
{
}
}   // namespace f4m_141d83220

// @f4 0x141d83230
namespace f4m_141d83230 {
extern "C" {
    extern void* DAT_146543d00;
}

extern "C" void FUN_141d83230()
{
    void* func_ptr = DAT_146543d00;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace f4m_141d83230

// @f4 0x141d83250
namespace f4m_141d83250 {
// Returns its argument unchanged.
void* FUN_141d83250(void* object)
{
    return object;
}
}   // namespace f4m_141d83250

// @f4 0x141d83260
namespace f4m_141d83260 {
void* FUN_141d83260(void* value)
{
    return value;
}
}   // namespace f4m_141d83260

// @f4 0x141d83270
namespace f4m_141d83270 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141d83270(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141d83270

// @f4 0x141d83280
namespace f4m_141d83280 {
struct Record_141d83280
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_141d83280(const Record_141d83280* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141d83280

// @f4 0x141d83290
namespace f4m_141d83290 {
extern char DAT_143852cf8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141d83290() const;
};

const void* BGSProcedureRangeExecState::FUN_141d83290() const
{
    return &DAT_143852cf8;
}
}   // namespace f4m_141d83290

// @f4 0x141d832a0
namespace f4m_141d832a0 {
void* FUN_141d832a0(void* value)
{
    return value;
}
}   // namespace f4m_141d832a0

// @f4 0x141d832b0
namespace f4m_141d832b0 {
void* FUN_141d832b0(void* value)
{
    return value;
}
}   // namespace f4m_141d832b0

// @f4 0x141d832c0
namespace f4m_141d832c0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141d832c0
{
    unsigned __int64 key;
    Entry_FUN_141d832c0* next;
};

struct Table_FUN_141d832c0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141d832c0* entries;
};

void FUN_141d834b0(Table_FUN_141d832c0* table, Entry_FUN_141d832c0* entries, unsigned int hash, Entry_FUN_141d832c0* source);

void FUN_141d832c0(Table_FUN_141d832c0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141d832c0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141d832c0* entries = (Entry_FUN_141d832c0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141d832c0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141d832c0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141d834b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141d832c0

// @f4 0x141d833f0
namespace f4m_141d833f0 {
uintptr_t FUN_141d820e0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141d833f0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141d820e0(self, a, b, c, scratch);
}
}   // namespace f4m_141d833f0

// @f4 0x141d83410
namespace f4m_141d83410 {
struct UnkTable_141d83410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141d83410
{
    uint64_t unk00;
    UnkTable_141d83410 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141d820e0(UnkTable_141d83410* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141d83410(UnkOwner_141d83410* owner, uint64_t* key)
{
    UnkTable_141d83410* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141d820e0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141d83410

// @f4 0x141d83460
namespace f4m_141d83460 {
void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC_141d83460(uint64_t data)
{
    uint32_t crc;
    FUN_141b10830(crc, data, 0);
    return crc;
}

struct Entry_141d83460;

class ScatterTable_141d83460
{
public:
    void FUN_141d83460(const uint64_t* key);
    void FUN_141d820e0(Entry_141d83460* entries, uint32_t hash, const uint64_t* key, bool* removed);

    char pad00[0x20];
    Entry_141d83460* entries;   // 0x20
};

// Looks the key up (removing it) via FUN_141d820e0.
void ScatterTable_141d83460::FUN_141d83460(const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(hash, *key, 0);
    bool removed;
    FUN_141d820e0(entries, hash, key, &removed);
}
}   // namespace f4m_141d83460

// @f4 0x141d834b0
namespace f4m_141d834b0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141d834b0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141d834b0

// @f4 0x141d83650
namespace f4m_141d83650 {
struct HashMap_141d83650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141d82560(HashMap_141d83650* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141d832c0(HashMap_141d83650* map);

void FUN_141d83650(HashMap_141d83650* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141d82560(map, map->entries, keyHash, key, value, &result))
        FUN_141d832c0(map);
}
}   // namespace f4m_141d83650

// @f4 0x141d83730
namespace f4m_141d83730 {
struct NiStream;
struct hknpPhysicsSystemData;
struct hknpPhysicsSystem;
struct hkReferencedObject;

struct NiObject
{

};

struct bhkPhysicsSystem : NiObject
{
    uint64_t basePadding0;
    uint64_t basePadding8;
    void* spSystemData;
    void* spSystemInstance;
    bool ActivateOnAdd;
};

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

extern "C" void* FUN_1419b5f30(void);
extern "C" unsigned int FUN_141dba610(NiStream& arStream, void*& psystemData, void* hkClass);

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141d83730(bhkPhysicsSystem* apThis, NiStream& arStream)
{
    void* psystemData = 0;
    void* hkClass = FUN_1419b5f30();
    FUN_141dba610(arStream, psystemData, hkClass);
    void* oldData = apThis->spSystemData;
    void* newData = psystemData;
    if (oldData != nullptr && oldData != newData)
    {
        HkRemoveReference(oldData);
    }
    apThis->spSystemData = newData;
}
}   // namespace f4m_141d83730

// @f4 0x141d837c0
namespace f4m_141d837c0 {
void FUN_141b94a50();

void FUN_141d837c0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141d837c0

// @f4 0x141d837d0
namespace f4m_141d837d0 {
void FUN_141b94a60();

void FUN_141d837d0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141d837d0

// @f4 0x141d837e0
namespace f4m_141d837e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 FUN_1419b5f30();
void FUN_141dba420(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_141d837e0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = FUN_1419b5f30();
	FUN_141dba420(auiArg1, v0, r0);
}
}   // namespace f4m_141d837e0

// @f4 0x141d83820
namespace f4m_141d83820 {
void FUN_141b94a90();

void FUN_141d83820(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141d83820

// @f4 0x141d83b60
namespace f4m_141d83b60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};


extern unsigned char DAT_142e3e648[];
void FUN_141b94ee0(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_141d83b60(Object* apArg1, void* apArg2)
{
    FUN_141b94ee0(apArg1, apArg2);
    apArg1->m0 = DAT_142e3e648;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141d83b60

// @f4 0x141d83c60
namespace f4m_141d83c60 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x18.  src: reasoned
struct HavokReferenceOwner_141d83c60 {
    bool ReleaseReference();

    uint8_t unk000[0x18];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer; true when there was one)
bool HavokReferenceOwner_141d83c60::ReleaseReference()
{
    bool had = object != 0;
    if (object)
        object->removeReference();
    object = 0;
    return had;
}
}   // namespace f4m_141d83c60

// @f4 0x141d83ce0
namespace f4m_141d83ce0 {
struct CollisionShape;
struct ShapeOwner
{
    unsigned char ownerState[0x18];
    const CollisionShape* shape;
};

struct CollisionBody
{
    unsigned char bodyState[0x60];
    const CollisionShape* shape;
};

struct ShapeFilter
{
    unsigned char filterState[0x18];
    const ShapeOwner* owner;

    bool FUN_141d83ce0(const CollisionBody* body) const;
};

bool ShapeFilter::FUN_141d83ce0(const CollisionBody* body) const
{
    return owner && owner->shape == body->shape;
}
}   // namespace f4m_141d83ce0

// @f4 0x141d83d00
namespace f4m_141d83d00 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt18Equals(const uint64_t* fields, uint64_t expected) {
    return fields[3] == expected;
}
}   // namespace f4m_141d83d00

// @f4 0x141d83d10
namespace f4m_141d83d10 {
struct Int_141d83d10 {
    int value;
    Int_141d83d10(int v) : value(v) {}
};

struct Owner_141d83d10 {
    char unused0[0x20];
    int* values;
};

struct View_141d83d10 {
    char unused0[0x18];
    Owner_141d83d10* owner;
    Int_141d83d10 FUN_141d83d10(int index) const;
};

// Returns value `index` of the owner's table (+0x20) as a 32-bit value by value, or 0x7FFFFFFF without an owner.
Int_141d83d10 View_141d83d10::FUN_141d83d10(int index) const
{
    Int_141d83d10 result(0x7FFFFFFF);
    if (owner) {
        result.value = owner->values[index];
    }
    return result;
}
}   // namespace f4m_141d83d10

// @f4 0x141d83d40
namespace f4m_141d83d40 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();
};

// src: PC_PDB_2019 0x141d83d40
bool bhkPhysicsSystem::ContainsBodyId(hknpBodyId id) const
{
    bool contains = false;
    if (instance)
        contains = instance->bodyIds.indexOf(id) != -1;
    return contains;
}
}   // namespace f4m_141d83d40

// @f4 0x141d83d90
namespace f4m_141d83d90 {
// Private stand-in for FUN_141d83d90 (Q5 debt): a linked node with the next
// pointer at 0x18.
struct LinkNode {
    char pad0000[0x18];
    LinkNode* next;      // 0x18
};

// One hop further along the chain, when there is one.
LinkNode* FUN_141d83d90(LinkNode* self)
{
    LinkNode* o = self->next;
    return o ? o->next : NULL;
}
}   // namespace f4m_141d83d90

// @f4 0x141d83db0
namespace f4m_141d83db0 {
// Returns the pointer at +0x6D0 of the object's owner's owner (both at +0x18), or null when either is missing.
void* FUN_141d83db0(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace f4m_141d83db0

// @f4 0x141d83de0
namespace f4m_141d83de0 {
struct Obj {
    char m_pad_0x0[0x18];
    char* m_value;
};

void* FUN_141d83de0(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x18) : 0; }
}   // namespace f4m_141d83de0

// @f4 0x141d83e00
namespace f4m_141d83e00 {
// Returns the pointer at +0x6D0 of the owner of the object's owner (each at +0x18), or null without them.
void* FUN_141d83e00(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace f4m_141d83e00

// @f4 0x141d83e30
namespace f4m_141d83e30 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();

    bhkWorld* accessBhkWorld()
    {
        hknpWorld* world = instance ? instance->world.val() : 0;
        return world ? *reinterpret_cast<bhkWorld**>(reinterpret_cast<char*>(world) + 0x6d0) : 0;
    }
};

// src: PC_PDB_2019 0x141d83e30
bool bhkPhysicsSystem::AddToWorld()
{
    if (instance) {
        accessBhkWorld()->AddPhysicsSystem(*instance, activate);
        return true;
    }
    return false;
}
}   // namespace f4m_141d83e30

// @f4 0x141d83e90
namespace f4m_141d83e90 {
// src: PC_PDB_2019 0x141d83e90 (declaration types; members are read and written at byte offsets)

void FUN_141d725e0(uint8_t*, uint8_t*);

struct Acc6d0_uint64_t_141d83e90 {
    uint8_t pad[0x6d0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

bool FUN_141d83e90(uint8_t* self)
{
    uint64_t v0;
    if ((*(uint64_t*)(self + 0x18) != (uint64_t)0)) {
            v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18) != (uint64_t)0) ? ((const Acc6d0_uint64_t_141d83e90*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            FUN_141d725e0((uint8_t*)v0, (uint8_t*)*(uint64_t*)(self + 0x18));
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace f4m_141d83e90

// @f4 0x141d83fb0
namespace f4m_141d83fb0 {
struct Inner
{
    uint8_t pad0[0x40];
    uint8_t* items;
};

struct Outer
{
    uint8_t pad0[0x10];
    Inner* inner;
    uint8_t* FUN_141d83fb0(int32_t index);
};

uint8_t* Outer::FUN_141d83fb0(int32_t index)
{
    Inner* inner = this->inner;
    return inner->items + (int64_t)index * 3 * 32;
}
}   // namespace f4m_141d83fb0

// @f4 0x141d83fd0
namespace f4m_141d83fd0 {
struct Item_141d83fd0 {
    char bytes[0x70];
};

// Returns the address of 0x70-byte item `index` of the table at +0x30 of the object's owner (+0x10).
Item_141d83fd0* FUN_141d83fd0(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item_141d83fd0* const*>(owner + 0x30) + index;
}
}   // namespace f4m_141d83fd0

// @f4 0x141d83ff0
namespace f4m_141d83ff0 {
struct Element_141d83ff0
{
    char data[0x50];
};

struct Block_141d83ff0
{
    char pad00[0x10];
    Element_141d83ff0* elements;    // 0x10
};

struct Owner_141d83ff0
{
    char pad00[0x10];
    Block_141d83ff0* block;         // 0x10

    Element_141d83ff0* FUN_141d83ff0(int index);
};

Element_141d83ff0* Owner_141d83ff0::FUN_141d83ff0(int index)
{
    return &block->elements[index];
}
}   // namespace f4m_141d83ff0
