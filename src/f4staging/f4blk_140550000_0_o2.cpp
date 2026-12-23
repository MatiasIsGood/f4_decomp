// src/f4staging/f4blk_140550000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <type_traits>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140550000
namespace f4m_140550000 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140550000(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140550000

// @f4 0x140550010
namespace f4m_140550010 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	char pad48[0x8];
	unsigned __int64 u50;
};



unsigned __int64 FUN_140550010(Object* apThis)
{

	return apThis->u50 + (((((((unsigned __int64)((unsigned int)((unsigned __int64)apThis->u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 8) & 0x3ff)) + (unsigned __int64)(apThis->u44 & 0x3ff)) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 3) & 0x1f)) * 8);
}
}   // namespace f4m_140550010

// @f4 0x140550060
namespace f4m_140550060 {
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_140550060(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x200);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_140550060

// @f4 0x140550080
namespace f4m_140550080 {
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_140550080(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x400);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_140550080

// @f4 0x1405500a0
namespace f4m_1405500a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405500a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405500a0

// @f4 0x1405500b0
namespace f4m_1405500b0 {
extern void* DAT_1436f1284;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1284.
void* FUN_1405500b0()
{
    return &DAT_1436f1284;
}
}   // namespace f4m_1405500b0

// @f4 0x1405500c0
namespace f4m_1405500c0 {
extern unsigned int DAT_1438c99b8;

// src: reasoned - produces a one-bit mask using the global shift count.
unsigned int GetGlobalBitMask()
{
    return 1u << DAT_1438c99b8;
}
}   // namespace f4m_1405500c0

// @f4 0x1405500d0
namespace f4m_1405500d0 {
extern void* DAT_1436f10c8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f10c8.
void* FUN_1405500d0()
{
    return &DAT_1436f10c8;
}
}   // namespace f4m_1405500d0

// @f4 0x1405500e0
namespace f4m_1405500e0 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

unsigned int FUN_1405500e0(UnkObject* self) {
    return self->unk01;
}
}   // namespace f4m_1405500e0

// @f4 0x1405500f0
namespace f4m_1405500f0 {
struct Value
{
    uint32_t elements[2];
};

struct Source
{
    char prefix[16];
    Value value;
};

Value* FUN_1405500f0(const Source* source, Value* destination)
{
    *destination = source->value;
    return destination;
}
}   // namespace f4m_1405500f0

// @f4 0x140550100
namespace f4m_140550100 {
struct LockState_140550100 {
    uint64_t state;
};

LockState_140550100* FUN_140550100(LockState_140550100* self)
{
    self->state = 0;
    LockState_140550100* result = self;
    *(uint32_t*)&self->state = 2;
    return result;
}
}   // namespace f4m_140550100

// @f4 0x140550120
namespace f4m_140550120 {
uint64_t FUN_140550120(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 3;
    return arg1;
}
}   // namespace f4m_140550120

// @f4 0x140550140
namespace f4m_140550140 {
uint64_t FUN_140550140(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 4;
    return arg1;
}
}   // namespace f4m_140550140

// @f4 0x140550160
namespace f4m_140550160 {
struct LockState_140550160 {
    uint64_t state;
};

LockState_140550160* FUN_140550160(LockState_140550160* self)
{
    self->state = 0;
    LockState_140550160* result = self;
    *(uint32_t*)&self->state = 2;
    return result;
}
}   // namespace f4m_140550160

// @f4 0x140550180
namespace f4m_140550180 {
uint64_t FUN_140550180(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 5;
    return arg1;
}
}   // namespace f4m_140550180

// @f4 0x1405501a0
namespace f4m_1405501a0 {
struct Record_1405501a0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned int unk88;
    unsigned short value;
};
unsigned short FUN_1405501a0(const Record_1405501a0* record)
{
    return record->value;
}
}   // namespace f4m_1405501a0

// @f4 0x1405501b0
namespace f4m_1405501b0 {
extern uint8_t DAT_146723be0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x146723be0.
uint8_t FUN_1405501b0()
{
    return DAT_146723be0;
}
}   // namespace f4m_1405501b0

// @f4 0x1405501c0
namespace f4m_1405501c0 {
unsigned char FUN_1405501c0(const void* record)
{
    return static_cast<const unsigned char*>(record)[0x34a4];
}
}   // namespace f4m_1405501c0

// @f4 0x1405501d0
namespace f4m_1405501d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_1405501d0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1405501d0

// @f4 0x1405501e0
namespace f4m_1405501e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405501e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405501e0

// @f4 0x1405501f0
namespace f4m_1405501f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1405501f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405501f0

// @f4 0x140550200
namespace f4m_140550200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140550200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550200

// @f4 0x140550210
namespace f4m_140550210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140550210(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550210

// @f4 0x140550220
namespace f4m_140550220 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140550220(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140550220

// @f4 0x140550230
namespace f4m_140550230 {
// Returns the object itself.
void* FUN_140550230(void* self) { return self; }
}   // namespace f4m_140550230

// @f4 0x140550240
namespace f4m_140550240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140550240(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550240

// @f4 0x140550250
namespace f4m_140550250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140550250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550250

// @f4 0x140550260
namespace f4m_140550260 {
// Returns the object itself.
void* FUN_140550260(void* self) { return self; }
}   // namespace f4m_140550260

// @f4 0x140550270
namespace f4m_140550270 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140550270(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140550270

// @f4 0x140550280
namespace f4m_140550280 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 u50;
};



unsigned __int64 FUN_140550280(Object* apThis)
{

	return apThis->u50 + ((((((((((unsigned __int64)((unsigned int)((unsigned __int64)apThis->u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 8) & 0x3ff)) + (unsigned __int64)(apThis->u44 & 0x3ff)) * 3) + ((unsigned __int64)((unsigned int)((unsigned __int64)apThis->u48 >> 0xb) & 0x7f) * 2)) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u44 >> 0x14) & 0x1ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 3) & 0x1f)) + (unsigned __int64)(apThis->u48 & 0x7ff)) * 8);
}
}   // namespace f4m_140550280

// @f4 0x140550300
namespace f4m_140550300 {
struct Entry
{
    uint8_t unknown000[8];
};

class Table
{
public:
    Entry* FUN_140550300();

    uint8_t unknown000[0x40];
    uint32_t index;
    uint8_t unknown044[0xc];
    Entry* entries;
};

Entry* Table::FUN_140550300()
{
    uint64_t slot = index;
    Entry* entryArray = entries;
    slot >>= 3;
    return &entryArray[(uint32_t)slot & 0x1f];
}
}   // namespace f4m_140550300

// @f4 0x140550320
namespace f4m_140550320 {
struct Object;

struct Object
{
	char pad00[0xf4];
	unsigned short uf4;
};



unsigned int FUN_140550320(Object* apThis)
{

	return (apThis->uf4 >> 0xe) & 1;
}
}   // namespace f4m_140550320

// @f4 0x140550330
namespace f4m_140550330 {
struct Record_140550330
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned int unk220;
    unsigned short unk224;
    unsigned char value;
};
unsigned char FUN_140550330(const Record_140550330* record)
{
    return record->value;
}
}   // namespace f4m_140550330

// @f4 0x140550340
namespace f4m_140550340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void FUN_140550340(UnkObject* self) {
    self->unk24 = 1;
}
}   // namespace f4m_140550340

// @f4 0x140550350
namespace f4m_140550350 {
struct BitReader_140550350
{
    const uint64_t* cursor;  
    uint64_t bitOffset;      
};

uint64_t FUN_140550350(BitReader_140550350* reader)
{
    const uint64_t* cursor = reader->cursor;
    uint64_t bitOffset = reader->bitOffset;

    uint64_t value = *cursor >> bitOffset;

    const uint64_t newOffset = bitOffset + 0x20;
    if (newOffset > 0x40)
    {
        const uint64_t shift = 0x40 - bitOffset;
        value += cursor[1] << shift;
    }

    reader->bitOffset = newOffset & 0x3f;
    reader->cursor = cursor + (newOffset >> 6);

    return value;
}
}   // namespace f4m_140550350

// @f4 0x1405503a0
namespace f4m_1405503a0 {
struct BitCursor_1405503a0
{
    uint64_t* words;   
    uint64_t bitPos;   
};

uint64_t FUN_1405503a0(BitCursor_1405503a0* cursor, uint64_t bitCount)
{
    uint64_t bitPos = cursor->bitPos;
    uint64_t* words = cursor->words;
    uint64_t value = words[0] >> bitPos;
    uint64_t end = bitPos + bitCount;

    if (end > 64)
    {
        uint64_t highShift = 64 - bitPos;
        value += words[1] << highShift;
    }

    cursor->bitPos = end & 63;
    cursor->words = words + (end >> 6);

    uint64_t mask = (1ULL << bitCount) - 1;
    return value & mask;
}
}   // namespace f4m_1405503a0

// @f4 0x1405504b0
namespace f4m_1405504b0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1405504b0
{
    unsigned __int64 key;
    Entry_FUN_1405504b0* next;
};

struct Table_FUN_1405504b0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1405504b0* entries;
};

void FUN_140550e70(Table_FUN_1405504b0* table, Entry_FUN_1405504b0* entries, unsigned int hash, Entry_FUN_1405504b0* source);

void FUN_1405504b0(Table_FUN_1405504b0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1405504b0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1405504b0* entries = (Entry_FUN_1405504b0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1405504b0), 0, false);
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
        Entry_FUN_1405504b0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_140550e70(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1405504b0

// @f4 0x140550620
namespace f4m_140550620 {
class MemoryManager;

struct ReferencedResourceStorage140550620 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14054afd0(ReferencedResourceStorage140550620* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_140550620(ReferencedResourceStorage140550620* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14054afd0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_140550620

// @f4 0x1405506b0
namespace f4m_1405506b0 {
// src: RTTI and the reference-counted texture payload.
class NiObject : public NiRefObject {};
class NiTexture : public NiObject {};

template <class T>
class NiPointer {
public:
    ~NiPointer() throw()
    {
        if (pObject)
            pObject->DecRefCount();
    }

private:
    T* pObject;
};

// src: PC_PDB_2019 atomic value type and the interlocked cache transitions.
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue(T value) : value(value) {}

    T CompareExchange(const BSTAtomicValue& desired, const BSTAtomicValue& expected)
    {
        return _InterlockedCompareExchange(&value,
                                           desired.value, expected.value);
    }

    void Exchange(T desiredValue)
    {
        const BSTAtomicValue desired(desiredValue);
        const T newValue = desired.value;
        _InterlockedExchange(&value, newValue);
    }

private:
    volatile T value;
};

namespace BSResource {

// src: PC_PDB_2019 and the resource ID used to index the cache.
struct ID {
    unsigned int file;
    unsigned int ext;
    unsigned int dir;
};

class Location;

struct EntryBase {
    ID id;
    BSTAtomicValue<long> state;
    Location* location;

protected:
    ~EntryBase() throw();
};

template <class T, class Args>
class Entry : public EntryBase {
public:
    static void operator delete(void* memory) throw()
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
    typedef Traits DBTraits;
    typedef BSResource::Entry<NiPointer<NiTexture>, CArgs> EntryType;
};

template <class E>
class EntryQueue {
public:
    void Push(E* entry);

private:
    E* head;
    E* tail;
    BSSpinLock lock;
};

template <class E, unsigned int BucketCount>
struct EntryBucketQueue {
    EntryQueue<E> buckets[BucketCount];
};

template <class E>
struct REntryCache {
    BSTAtomicValue<long> lock;
    E** entries;
    unsigned int capacity;
    unsigned int deletedCount;
    unsigned int liveCount;
};

struct EntryDBBaseUtil {
    std::aligned_storage<16, 8>::type state;
};

template <class Traits>
struct EntryDBBase : EntryDBBaseUtil, Traits::DBTraits {
    typedef typename Traits::EntryType EntryType;

    __declspec(align(128)) REntryCache<EntryType> ECache;
    __declspec(align(128)) std::aligned_storage<0x22500, 8>::type EStreamer;
    EntryBucketQueue<EntryType, 64> ReleaseQueue;

private:
    void ReleaseEntry(EntryType* apEntry, unsigned int auiStep);
};

enum EntryCacheTryReleaseResult {
    kReleased = 0,
    kStillInUse = 2,
    kAlreadyUncached = 3
};

}

namespace BSTextureDB {
struct DBTraits {
    static bool IsReleasable(const BSResource::ID& id, const NiPointer<NiTexture>& data);
    static void Destroy(NiPointer<NiTexture>& data);
};
}

typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                 BSResource::EntryDB<BSTextureDB::DBTraits> > TextureEntryDBTraits;

extern "C" BSResource::EntryBase DAT_1436f10c8;

// src: PC_PDB_2019 0x1405506b0
template <>
void BSResource::EntryDBBase<TextureEntryDBTraits>::ReleaseEntry(EntryType* apEntry, unsigned int auiStep)
{
    const long writeLock = INT32_MIN;
    const long releasePending = 0x40000000;
    const long releasing = 0x70000000;
    const BSTAtomicValue<long> lockValue(writeLock);
    const BSTAtomicValue<long> unlocked(0);
    unsigned int result = static_cast<unsigned int>(ECache.lock.CompareExchange(lockValue, unlocked));
    if (result != 0)
        goto deferRelease;

    _mm_mfence();
    {
        result += kStillInUse;
        if (BSTextureDB::DBTraits::IsReleasable(apEntry->id, apEntry->Data)) {
            const BSTAtomicValue<long> releaseValue(releasing);
            const BSTAtomicValue<long> expected(releasePending);
            if (apEntry->state.CompareExchange(releaseValue, expected) == releasePending) {
                EntryType** entries = ECache.entries;
                const unsigned int mask = ECache.capacity - 1;
                unsigned int remaining = ECache.capacity;
                unsigned int slot = apEntry->id.file;
                result = kAlreadyUncached;
                slot &= mask;
                do {
                    EntryType* current = entries[slot];
                    if (current == apEntry) {
                        entries[slot] = static_cast<EntryType*>(&DAT_1436f10c8);
                        ++ECache.deletedCount;
                        --ECache.liveCount;
                        result = kReleased;
                        break;
                    }
                    if (!current)
                        remaining = 1;
                    else
                        slot = (slot * 5 + 1) & mask;
                } while (--remaining != 0);
            }
        }
    }
    _mm_mfence();
    ECache.lock.Exchange(0);
    if (result == kReleased || result == kAlreadyUncached) {
        BSTextureDB::DBTraits::Destroy(apEntry->Data);
        delete apEntry;
        return;
    }

deferRelease:
    ReleaseQueue.buckets[(auiStep - 1) & 63].Push(apEntry);
}
}   // namespace f4m_1405506b0

// @f4 0x140550860
namespace f4m_140550860 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_140550860
{
    void* item;      // 00
    ListNode_140550860* next;  // 08

    void FUN_140550860(void (*a_func)(ListNode_140550860*, void*), void* a_context);
};

void ListNode_140550860::FUN_140550860(void (*a_func)(ListNode_140550860*, void*), void* a_context)
{
    while (next) {
        ListNode_140550860* node = next;
        ListNode_140550860* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_140550860* doomed = next) {
            doomed->FUN_140550860(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140550860

// @f4 0x140550930
namespace f4m_140550930 {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void FUN_141bb7480(uint32_t* value, ListNode* node);

void FUN_140550930(Object* object)
{
    ListNode* node = object->first;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        FUN_141bb7480(&object->unknown010, current);
    }
    object->unknown010 = 0;
    object->first = nullptr;
    object->unknown008 = 0;
}
}   // namespace f4m_140550930

// @f4 0x140550990
namespace f4m_140550990 {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct Object
{
    uint8_t unknown000[0x10];
    ListNode* first;
    uint64_t unknown018;
    uint32_t unknown020;
};

extern "C" void FUN_141bb7480(uint32_t* value, ListNode* node);

void FUN_140550990(Object* object)
{
    ListNode* node = object->first;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        FUN_141bb7480(&object->unknown020, current);
    }
    object->unknown020 = 0;
    object->first = nullptr;
    object->unknown018 = 0;
}
}   // namespace f4m_140550990

// @f4 0x1405509f0
namespace f4m_1405509f0 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1405509f0(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1405509f0

// @f4 0x140550a70
namespace f4m_140550a70 {
void FUN_14081e9f0();

void FUN_140550a70(void)
{
    FUN_14081e9f0();
    return;
}
}   // namespace f4m_140550a70

// @f4 0x140550a80
namespace f4m_140550a80 {
struct Object;

struct Object
{
	unsigned int u0;
};

extern unsigned __int64 DAT_1458d0780;
void FUN_141b22040(unsigned __int64, unsigned int);

void FUN_140550a80(Object* apThis)
{
	FUN_141b22040(DAT_1458d0780, apThis->u0);
}
}   // namespace f4m_140550a80

// @f4 0x140550a90
namespace f4m_140550a90 {
// Does nothing (an empty override or callback).
void FUN_140550a90()
{
}
}   // namespace f4m_140550a90

// @f4 0x140550aa0
namespace f4m_140550aa0 {
uint32_t FUN_140550aa0(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace f4m_140550aa0

// @f4 0x140550ad0
namespace f4m_140550ad0 {
void FUN_1405517e0(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_1405517e0: it packs its arguments into a va_list and forwards them).
void FUN_140550ad0(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_1405517e0(target, format, args);
    va_end(args);
}
}   // namespace f4m_140550ad0

// @f4 0x140550b00
namespace f4m_140550b00 {
void FUN_140551910(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_140551910: it packs its arguments into a va_list and forwards them).
void FUN_140550b00(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_140551910(target, format, args);
    va_end(args);
}
}   // namespace f4m_140550b00

// @f4 0x140550b30
namespace f4m_140550b30 {
// Saves an object's link ID to the stream: the ID the stream gave the object, written as four bytes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
// src: RTTI (NiStream)
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;

    void FUN_140550b30(const NiObject* object);   // SaveLinkID (src: CommonLibF4 NiStream.h, slot 0x0B)

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};


void NiStream::FUN_140550b30(const NiObject* object)
{
    uint32_t linkID = GetLinkIDFromObject(object);
    ostr->Write(&linkID, sizeof(linkID));
}
}   // namespace f4m_140550b30

// @f4 0x140550b70
namespace f4m_140550b70 {
int FUN_141b47a60(void*);

void FUN_140550b70(void* apArg1)
{
    int result = FUN_141b47a60(apArg1);
    *((int*)apArg1) &= 0x80000000;
    *((int*)apArg1) |= result;
}
}   // namespace f4m_140550b70

// @f4 0x140550b90
namespace f4m_140550b90 {
// Seeks and reports the new position.  src: reasoned name
extern "C" int FUN_141b47a60(void* aField, int64_t aOffset, uint32_t aMode, void* aOut);

// The stream object.  src: reasoned name
struct Self
{
    char pad000[0x210];
    unsigned int m_uFlags;  // 0x210
};

// Seeks and keeps the high flag bit.
// src: reasoned name
void FUN_140550b90(Self* self, int64_t aOffset)
{
    int64_t newPosition;
    int result = FUN_141b47a60(&self->m_uFlags, aOffset, 1, &newPosition);
    self->m_uFlags = (self->m_uFlags & 0x80000000) | result;
}
}   // namespace f4m_140550b90

// @f4 0x140550bd0
namespace f4m_140550bd0 {
// src: PC_PDB_2019 0x140550bd0
template <class T, int N>
struct FixedLengthMemoryManagementPol {
    T cBuffer[N];
};

template <class T, int N, template <class, int> class Policy>
struct BSStringT : Policy<T, N> {
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 len = apString ? strlen(apString) : 0;
    if (auiMaxLen == 0)
        auiMaxLen = len + 1;
    else
        ++auiMaxLen;
    if (auiMaxLen > sMaxLen) {
        pString = this->cBuffer;
        sMaxLen = N;
        if (auiMaxLen > N)
            auiMaxLen = N;
    }
    if (auiMaxLen <= len)
        len = auiMaxLen - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                unsigned __int64 count = len;
                if (sMaxLen < count)
                    count = sMaxLen;
                if (apString + len > pString && pString + count > apString)
                    memmove_s(pString, count, apString, len);
                else
                    memcpy_s(pString, count, apString, len);
                pString[len] = 0;
                unsigned short shortLen = 0xFFFF;
                if (len <= shortLen)
                    shortLen = (unsigned short)len;
                sLen = shortLen;
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            pString[0] = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return len != 0;
}

template bool BSStringT<char, 512, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen);
}   // namespace f4m_140550bd0

// @f4 0x140550cf0
namespace f4m_140550cf0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);

template <class T, unsigned int SIZE>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[SIZE];  // +0x000
};

template <class T, unsigned int SIZE, template <class, unsigned int> class MemPol>
class BSStringT : public MemPol<T, SIZE>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);

    T* pString;       // +0x400
    uint16_t sLen;    // +0x408
    uint16_t sMaxLen; // +0x40a
};

// src: PC_PDB_2019 0x140550cf0
template <>
bool BSStringT<char, 1024, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLen = apString ? strlen(apString) : 0;
    // auiMaxLen becomes the buffer size needed, terminator included
    if (auiMaxLen == 0)
        auiMaxLen = uiLen + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen)
    {
        pString = Buffer;
        sMaxLen = 1024;
        if (auiMaxLen > 1024)
            auiMaxLen = 1024;
    }
    if (auiMaxLen <= uiLen)
        uiLen = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                uint16_t usLen = 0xFFFF;
                if (uiLen <= 0xFFFF)
                    usLen = (uint16_t)uiLen;
                sLen = usLen;
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            pString[0] = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return uiLen != 0;
}
}   // namespace f4m_140550cf0

// @f4 0x140550e30
namespace f4m_140550e30 {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_140550e30

// @f4 0x140550e70
namespace f4m_140550e70 {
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
bool FUN_140550e70(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140550e70
