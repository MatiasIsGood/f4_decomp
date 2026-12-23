// src/f4staging/f4blk_140cb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140cba000
namespace f4m_140cba000 {
void* FUN_140cba000(void* value)
{
    return value;
}
}   // namespace f4m_140cba000

// @f4 0x140cba010
namespace f4m_140cba010 {
// src: reasoned name (returns the object it is called on)
void* ReturnSelf140cba010(void* object)
{
    return object;
}
}   // namespace f4m_140cba010

// @f4 0x140cba020
namespace f4m_140cba020 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140cba020(void* object)
{
    return object;
}
}   // namespace f4m_140cba020

// @f4 0x140cba030
namespace f4m_140cba030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1401b2e10(void*);

void FUN_140cba030(Object* apArg1)
{
    FUN_1401b2e10(&apArg1->m8);
}
}   // namespace f4m_140cba030

// @f4 0x140cba040
namespace f4m_140cba040 {
void FUN_1401b2e10();

void FUN_140cba040(void)
{
    FUN_1401b2e10();
    return;
}
}   // namespace f4m_140cba040

// @f4 0x140cba050
namespace f4m_140cba050 {
// FUN_140cba050: the lowest bit of the flags at +0x40.
// src: reasoned (name unknown)
struct Object_140cba050 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t flags;  // 40

    uint32_t FUN_140cba050();
};

uint32_t Object_140cba050::FUN_140cba050()
{
    return flags & 1;
}
}   // namespace f4m_140cba050

// @f4 0x140cba060
namespace f4m_140cba060 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt18By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[24]) & 0x1;
}
}   // namespace f4m_140cba060

// @f4 0x140cba070
namespace f4m_140cba070 {
struct UnkObject_140cba070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int unk38;
};

// Returns the 32-bit value stored at offset 0x38.
int FUN_140cba070(UnkObject_140cba070* object)
{
    return object->unk38;
}
}   // namespace f4m_140cba070

// @f4 0x140cba080
namespace f4m_140cba080 {
extern char DAT_143788d74;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba080() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba080() const
{
    return &DAT_143788d74;
}
}   // namespace f4m_140cba080

// @f4 0x140cba090
namespace f4m_140cba090 {
extern int DAT_143788d64;

// Returns the address of a global; what it holds is not known yet.
int* FUN_140cba090()
{
    return &DAT_143788d64;
}
}   // namespace f4m_140cba090

// @f4 0x140cba0a0
namespace f4m_140cba0a0 {
extern char DAT_143788d68;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba0a0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba0a0() const
{
    return &DAT_143788d68;
}
}   // namespace f4m_140cba0a0

// @f4 0x140cba0b0
namespace f4m_140cba0b0 {
extern char DAT_143788d60;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba0b0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba0b0() const
{
    return &DAT_143788d60;
}
}   // namespace f4m_140cba0b0

// @f4 0x140cba0c0
namespace f4m_140cba0c0 {
extern char DAT_143788d6c;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba0c0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba0c0() const
{
    return &DAT_143788d6c;
}
}   // namespace f4m_140cba0c0

// @f4 0x140cba0d0
namespace f4m_140cba0d0 {
extern char DAT_143788d70;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba0d0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba0d0() const
{
    return &DAT_143788d70;
}
}   // namespace f4m_140cba0d0

// @f4 0x140cba0e0
namespace f4m_140cba0e0 {
extern char DAT_143788d78;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140cba0e0() const;
};

const void* BGSProcedureRangeExecState::FUN_140cba0e0() const
{
    return &DAT_143788d78;
}
}   // namespace f4m_140cba0e0

// @f4 0x140cba0f0
namespace f4m_140cba0f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba0f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba0f0

// @f4 0x140cba100
namespace f4m_140cba100 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba100(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba100

// @f4 0x140cba110
namespace f4m_140cba110 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba110(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba110

// @f4 0x140cba120
namespace f4m_140cba120 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140cba120(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba120

// @f4 0x140cba130
namespace f4m_140cba130 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140cba130(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba130

// @f4 0x140cba140
namespace f4m_140cba140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba140(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba140

// @f4 0x140cba150
namespace f4m_140cba150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba150(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba150

// @f4 0x140cba160
namespace f4m_140cba160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba160(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba160

// @f4 0x140cba170
namespace f4m_140cba170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba170(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba170

// @f4 0x140cba180
namespace f4m_140cba180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba180(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba180

// @f4 0x140cba190
namespace f4m_140cba190 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140cba190(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba190

// @f4 0x140cba1a0
namespace f4m_140cba1a0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140cba1a0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba1a0

// @f4 0x140cba1b0
namespace f4m_140cba1b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba1b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba1b0

// @f4 0x140cba1c0
namespace f4m_140cba1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140cba1c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba1c0

// @f4 0x140cba1d0
namespace f4m_140cba1d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140cba1d0
{
    unsigned __int64* key;
    void* value[1];
    Entry_FUN_140cba1d0* next;
};

struct Table_FUN_140cba1d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba1d0* entries;
};

void FUN_140cbae90(Table_FUN_140cba1d0* table, Entry_FUN_140cba1d0* entries, unsigned int hash, Entry_FUN_140cba1d0* source);

void FUN_140cba1d0(Table_FUN_140cba1d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba1d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba1d0* entries = (Entry_FUN_140cba1d0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba1d0), 0, false);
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
        Entry_FUN_140cba1d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, *e->key, 0);
                FUN_140cbae90(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba1d0

// @f4 0x140cba2f0
namespace f4m_140cba2f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cbaff0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cba2f0();
};

void BSTScatterTable::FUN_140cba2f0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140cbaff0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba2f0

// @f4 0x140cba400
namespace f4m_140cba400 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cbb140(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cba400();
};

void BSTScatterTable::FUN_140cba400() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140cbb140(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba400

// @f4 0x140cba510
namespace f4m_140cba510 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cba510
{
    unsigned int key;
    unsigned int pad04;
    void* value[3];
    Entry_FUN_140cba510* next;
};

struct Table_FUN_140cba510
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba510* entries;
};

void FUN_140cbb290(Table_FUN_140cba510* table, Entry_FUN_140cba510* entries, unsigned int hash, Entry_FUN_140cba510* source);

void FUN_140cba510(Table_FUN_140cba510* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba510* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba510* entries = (Entry_FUN_140cba510*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba510), 0, false);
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
        Entry_FUN_140cba510* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140cbb290(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba510

// @f4 0x140cba620
namespace f4m_140cba620 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cba620
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140cba620* next;
};

struct Table_FUN_140cba620
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba620* entries;
};

void FUN_140cbb3e0(Table_FUN_140cba620* table, Entry_FUN_140cba620* entries, unsigned int hash, Entry_FUN_140cba620* source);

void FUN_140cba620(Table_FUN_140cba620* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba620* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba620* entries = (Entry_FUN_140cba620*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba620), 0, false);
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
        Entry_FUN_140cba620* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140cbb3e0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba620

// @f4 0x140cba730
namespace f4m_140cba730 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cbb570(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cba730();
};

void BSTScatterTable::FUN_140cba730() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140cbb570(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba730

// @f4 0x140cba840
namespace f4m_140cba840 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140cbb6c0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140cba840();
};

void BSTScatterTable::FUN_140cba840() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140cbb6c0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba840

// @f4 0x140cba960
namespace f4m_140cba960 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_140cba960(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140cba960

// @f4 0x140cba9e0
namespace f4m_140cba9e0 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_140cb6ee0(void* q);
extern "C" uint8_t DAT_1436f10c8;

struct _140cba9e0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140cba9e0 {
    uint64_t f00;
    _140cba9e0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140cba9e0_Page {
    _140cba9e0_Entry* items[128];
    _140cba9e0_Page* next;
};

struct _140cba9e0_Iter {
    _140cba9e0_Entry** cur;
    _140cba9e0_Page* page;

    _140cba9e0_Iter(_140cba9e0_Entry** c, _140cba9e0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140cba9e0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140cba9e0_Alloc {
    uint64_t unk00;
    _140cba9e0_Alloc() { FUN_141b13830(this); }
};

struct _140cba9e0_ChunkQueue {
    _140cba9e0_Alloc alloc;
    _140cba9e0_Page* head;
    _140cba9e0_Page** tailNext;
    _140cba9e0_Page* tail;
    _140cba9e0_Page* freeList;
    _140cba9e0_Entry** tailEnd;
    _140cba9e0_Entry** headPtr;
    uint32_t count;

    _140cba9e0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140cba9e0_ChunkQueue() {
        FUN_140cb6ee0(this);
    }

    _140cba9e0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140cba9e0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140cba9e0_Page*)FUN_141b138a0(this, sizeof(_140cba9e0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140cba9e0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140cba9e0_Entry** EndPtr() const {
        _140cba9e0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140cba9e0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140cba9e0_Iter(EndPtr(), NULL)
            : _140cba9e0_Iter(head ? headPtr : NULL, head);
    }

    _140cba9e0_Iter End() const {
        return _140cba9e0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140cba9e0::RehashClearTombstones() {
    if (count != 0) {
        _140cba9e0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140cba9e0_Entry* const* slot = &buckets[i];
            _140cba9e0_Entry* e = *slot;
            if (e && e != (_140cba9e0_Entry*)&DAT_1436f10c8) {
                _140cba9e0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140cba9e0_Iter it = queue.Begin();
        _140cba9e0_Iter end = queue.End();
        while (it != end) {
            _140cba9e0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140cba9e0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140cba9e0

// @f4 0x140cbac60
namespace f4m_140cbac60 {
// FUN_140cbac60: finds the object for a key in the owner's table (FUN_140cb2a20 with the matcher FUN_140cb9e00) and
// hands it to the given holder (FUN_140125320); when the holder already holds that object it is cleared first. Returns
// FUN_141b6e170's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void FUN_140cb9e00(void* item);   // the matcher
FoundObject* FUN_140cb2a20(ObjectTable* table, void* key, Matcher matcher);
uint32_t FUN_141b6e170(FoundObject* object);

struct ObjectHolder
{
    void FUN_140125320(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t FUN_140cbac60(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::FUN_140cbac60(void* key, ObjectHolder& holder)
{
    uint32_t result = 8;
    FoundObject* found = FUN_140cb2a20(&table, key, FUN_140cb9e00);
    if (found)
    {
        if (holder.object == found)
            holder.FUN_140125320(0);
        result = FUN_141b6e170(found);
    }
    holder.FUN_140125320(found);
    return result;
}
}   // namespace f4m_140cbac60

// @f4 0x140cbacd0
namespace f4m_140cbacd0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_140cbacd0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140cbacd0

// @f4 0x140cbad60
namespace f4m_140cbad60 {
struct HashKey_140cbad60
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140cbad60** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140cbad60* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140cbad60** FUN_140cbad60(HashTable* table, const HashKey_140cbad60* key, HashKey_140cbad60* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140cbad60** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140cbad60** slot = &table->entries[index];
        HashKey_140cbad60* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140cbad60

// @f4 0x140cbae90
namespace f4m_140cbae90 {
struct FixedStr_140cbae90 { const void* pData; };
struct ScatterEntry_140cbae90 {
    const FixedStr_140cbae90* key;
    uint8_t val[8];
    ScatterEntry_140cbae90* next;
};

struct ScatterTable_140cbae90;
extern ScatterEntry_140cbae90* FUN_140cb9700(ScatterTable_140cbae90* table, ScatterEntry_140cbae90* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterTable_140cbae90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cbae90* sentinel;

    bool SetAt(ScatterEntry_140cbae90* entries, uint32_t hash, ScatterEntry_140cbae90* srcEntry);
};

// src: PC_PDB_2019 0x140cbae90
bool ScatterTable_140cbae90::SetAt(ScatterEntry_140cbae90* entries, uint32_t hash, ScatterEntry_140cbae90* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cbae90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cbae90* freeEntry = FUN_140cb9700(this, entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key->pData, 0);
            ScatterEntry_140cbae90* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140cbae90), entry, sizeof(ScatterEntry_140cbae90));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140cbae90

// @f4 0x140cbaff0
namespace f4m_140cbaff0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_140cb9760(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140cbaff0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140cb9760(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140cbaff0
