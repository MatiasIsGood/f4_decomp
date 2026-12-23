// src/f4staging/f4blk_140680000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140687040
namespace f4m_140687040 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140687040(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140687040

// @f4 0x1406870c0
namespace f4m_1406870c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1406870c0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406870c0

// @f4 0x140687120
namespace f4m_140687120 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140687120(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140687120

// @f4 0x1406871d0
namespace f4m_1406871d0 {
// Shared data and callees of this function (the unit supplies the same declarations).
extern const unsigned char DAT_142c4bb83[];   // the "" literal BSFixedString::QEmptyString seeds from
extern unsigned char DAT_1458d4170[];         // the shared empty BSFixedString
extern unsigned DAT_1458d4178;                // its one-time-initialization guard

void FUN_141b41d40(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
void FUN_142936bcc(__int64);           // atexit
void FUN_142b57d10();                  // the empty string's dynamic atexit destructor

// An 8-byte string handle holding one const char*. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

// NiObject ends at 0x10, NiExtraData adds its name at 0x10. // src: F4SE
class NiExtraData
{
public:
	void* vfptr;             // the NiObject vtable
	unsigned int refCount;   // NiRefObject's reference count // src: CommonLibF4
	BSFixedString m_name;    // // src: F4SE
};

// Bone-name lookup data attached to face-gen models. // src: PDB 1.10.155
class BSFaceGenModelExtraData : public NiExtraData
{
public:
	void* spModel;                  // NiPointer<BSFaceGenModel>
	BSFixedString sBoneNames[128];  // one name slot per face bone
	const BSFixedString* FUN_1406871d0(unsigned int auiBone);
};

// BSFaceGenModelExtraData::GetBoneName // src: PDB 1.10.155
// Returns the requested bone-name slot, or the shared empty string for an out-of-range index.
const BSFixedString* BSFaceGenModelExtraData::FUN_1406871d0(unsigned int auiBone)
{
	if (auiBone < 0x80)
		return &sBoneNames[auiBone];

	// First use initializes the shared empty string and registers its destructor.
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		FUN_141b41d40((__int64)(BSFixedString*)DAT_1458d4170, (__int64)DAT_142c4bb83);
		FUN_142936bcc((__int64)&FUN_142b57d10);
	}
	return (const BSFixedString*)DAT_1458d4170;
}
}   // namespace f4m_1406871d0

// @f4 0x140687270
namespace f4m_140687270 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140687270(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140687270

// @f4 0x1406872d0
namespace f4m_1406872d0 {
struct NiRTTI;
extern const NiRTTI DAT_145a01260;

class BSFaceGenNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenNiNode::GetRTTI() const
{
    return &DAT_145a01260;
}
}   // namespace f4m_1406872d0

// @f4 0x1406872e0
namespace f4m_1406872e0 {
// An object that keeps part of its state packed into a single word. Only that word is read here.
struct Flagged {
    uint8_t unknown00[0x17c];   // +0x00  the rest of the object, untouched here
    uint16_t flags;             // +0x17c  the packed state, several flags to a word
};

// Whether this one flag is raised. The flag is the fourteenth bit of the packed word, so the word is
// read as it stands and brought down until the flag is the low bit of what remains, and the bit left
// over is the answer. Raised reads as one, anything else as zero.
uint32_t FUN_1406872e0(Flagged* self)
{
    uint8_t lowered = self->flags >> 13;
    return lowered & 1;
}
}   // namespace f4m_1406872e0

// @f4 0x1406872f0
namespace f4m_1406872f0 {
extern "C" uint64_t FUN_1406872f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406872f0

// @f4 0x140687310
namespace f4m_140687310 {
extern "C" uint64_t FUN_140687310(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140687310

// @f4 0x140687330
namespace f4m_140687330 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140687330(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140687330

// @f4 0x140687340
namespace f4m_140687340 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140687340(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140687340

// @f4 0x140687360
namespace f4m_140687360 {
// Does nothing (an empty override or callback).
void FUN_140687360()
{
}
}   // namespace f4m_140687360

// @f4 0x140687370
namespace f4m_140687370 {
// Returns the object itself.
void* FUN_140687370(void* self) { return self; }
}   // namespace f4m_140687370

// @f4 0x140687380
namespace f4m_140687380 {
// Returns the object itself.
void* FUN_140687380(void* self) { return self; }
}   // namespace f4m_140687380

// @f4 0x140687390
namespace f4m_140687390 {
extern float DAT_143733d10;

float FUN_140687390()
{
    return DAT_143733d10;
}
}   // namespace f4m_140687390

// @f4 0x1406873a0
namespace f4m_1406873a0 {
extern float DAT_143733d28;

float FUN_1406873a0()
{
    return DAT_143733d28;
}
}   // namespace f4m_1406873a0

// @f4 0x1406873b0
namespace f4m_1406873b0 {
extern void* DAT_1437341e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437341e0.
void* FUN_1406873b0()
{
    return &DAT_1437341e0;
}
}   // namespace f4m_1406873b0

// @f4 0x1406873c0
namespace f4m_1406873c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406873c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406873c0

// @f4 0x1406873d0
namespace f4m_1406873d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406873d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406873d0

// @f4 0x1406873e0
namespace f4m_1406873e0 {
// Element of the hashed array (0x18 bytes).
struct Node1406873e0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1406873e0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node1406873e0* f20;     // +0x20 data

    void FUN_1406873e0();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140687510(Cls1406873e0*, Node1406873e0*, int, Node1406873e0*);
extern void FUN_141b14580(void*, void*);

void Cls1406873e0::FUN_1406873e0()
{
    uint32_t count = f04;
    Node1406873e0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node1406873e0* data = (Node1406873e0*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node1406873e0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node1406873e0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node1406873e0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140687510(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_1406873e0

// @f4 0x140687510
namespace f4m_140687510 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140687270(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140687510(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140687270(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140687510

// @f4 0x140687660
namespace f4m_140687660 {
struct HashMap_140687660
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406867b0(HashMap_140687660* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1406873e0(HashMap_140687660* map);

void FUN_140687660(HashMap_140687660* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406867b0(map, map->entries, keyHash, key, value, &result))
        FUN_1406873e0(map);
}
}   // namespace f4m_140687660

// @f4 0x1406877b0
namespace f4m_1406877b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406877b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406877b0

// @f4 0x140687800
namespace f4m_140687800 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140687800(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140687800

// @f4 0x140687850
namespace f4m_140687850 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x200];
	unsigned int u234;
};
void FUN_140687a00(Object* apThis);

Object* FUN_140687850(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u234 = 0;
	FUN_140687a00(apThis);
	return apThis;
}
}   // namespace f4m_140687850

// @f4 0x140687890
namespace f4m_140687890 {
// src: reasoned - scans 128 slots until the four key/page pairs agree.

struct Obj;

struct Key
{
    unsigned int m_lo;
    unsigned int m_hi;
    unsigned int m_value;
};

struct Obj
{
    char m_pad0[0x48];
    unsigned int m_count;
    char m_pad1[0x14];
    const unsigned int* m_table;
};

struct Self
{
    void* m_unknown;
    Obj* m_pages[4];
};

int FUN_140687890(Self* self, const Key* keys)
{
    for (unsigned int i = 0; i < 0x80; ++i)
    {
        bool ok = true;
        unsigned long long offset = (unsigned long long)i * 0xc;

        const unsigned int* k = &keys[0].m_value;
        Obj** page = self->m_pages;

        for (int j = 0; j < 4; ++j, k += 3, ++page)
        {
            Obj* obj = *page;

            if (!obj)
            {
                unsigned long long key = ((unsigned long long)k[-1] << 32) | k[-2];
                ok = ok & (key == 0) & (k[0] == 0);
            }
            else if (obj->m_count <= i)
            {
                ok = false;
            }
            else
            {
                const unsigned int* t = (const unsigned int*)((const char*)obj->m_table + offset);
                unsigned long long key = ((unsigned long long)k[-1] << 32) | k[-2];
                unsigned long long tkey = ((unsigned long long)t[1] << 32) | t[0];
                ok = ok & (tkey == key) & (t[2] == k[0]);
            }
        }

        if (ok)
            return (int)i;
    }

    return -1;
}
}   // namespace f4m_140687890

// @f4 0x140687a00
namespace f4m_140687a00 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140687a00_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_140687a00(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x234) = 0;
    const uint64_t callResult411 = FUN_142936d38((arg1 + 0x34), 0, 0x200);
    uint64_t loopValue1 = callResult411;
    uint64_t loopValue2 = (arg1 + 8);
    uint64_t loopValue3 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x4));
    for (;;) {
        const uint64_t value531 = *reinterpret_cast<const uint64_t*>(loopValue2);
        if (!(value531 == 0)) {
            *reinterpret_cast<uint64_t*>(loopValue2) = static_cast<uint64_t>(0);
            const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
            if (!(atomicValue641 != 0)) {
                const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value531);
                loopValue1 = value701;
                const uint64_t callResult731 = reinterpret_cast<DispatchInterface140687a00_49*>(value531)->Invoke();
                loopValue1 = callResult731;
            }
        }
        loopValue2 = (loopValue2 + 8);
        loopValue3 = (loopValue3 - 1);
        if (!(loopValue3 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140687a00

// @f4 0x140687a70
namespace f4m_140687a70 {
// A fixed string with an inline character pointer.  src: RTTI
class BSFixedString
{
public:
    const char* value;
    __declspec(nothrow) BSFixedString(const char* text);
};

struct NameEntry
{
    BSFixedString name; // +0x00
    uint64_t      unk08; // +0x08
};

extern NameEntry DAT_145a00f00[0x36];
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" void FUN_142936bcc(void (*fn)());
extern "C" void DAT_142b57d10();

// Looks up the name record for an index, or the lazily created fallback record.
BSFixedString* FUN_140687a70(uint32_t index)
{
    if (index < 0x36)
        return &DAT_145a00f00[index].name;

    const char* fallback = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        ::new (&DAT_1458d4170) BSFixedString(fallback);
        FUN_142936bcc(DAT_142b57d10);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_140687a70

// @f4 0x140687ae0
namespace f4m_140687ae0 {
// Interned string: the pool pointer is the identity of the text.  // src: PDB 1.10.155
struct BSFixedString
{
    const char* pData;
};

// One entry of the face morph name table: the interned name first, 16 bytes per entry.
// src: reasoned from the caller and the table stride
struct FaceGenMorphName
{
    const char* pData;
    const char* pName;
};

extern FaceGenMorphName DAT_145a00f00[54];

void FUN_141b41d40(BSFixedString* apString, const char* apText);
void FUN_141b41e60(BSFixedString* apString);

namespace BSFaceGenUtils
{
int GetFaceGenMorphFromText(const char* apText);
}

// Maps a face morph name to its morph index; -1 when the text is not a morph name.
// src: PDB 1.10.155 BSFaceGenUtils::GetFaceGenMorphFromText
int BSFaceGenUtils::GetFaceGenMorphFromText(const char* apText)
{
    uint32_t index = 0xFFFFFFFF;
    if (apText != nullptr)
    {
        BSFixedString compare;
        FUN_141b41d40(&compare, apText);
        for (uint32_t i = 0; i < 54; ++i)
        {
            if (index != 0xFFFFFFFF)
                break;
            if (DAT_145a00f00[i].pData == compare.pData)
                index = i;
        }
        FUN_141b41e60(&compare);
    }
    return index;
}
}   // namespace f4m_140687ae0

// @f4 0x140687c80
namespace f4m_140687c80 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14066b7f0(void* self, void* a, void* b);

struct Cls_140687c80 {
    uint8_t unk00[0x18];
};

struct BSFixedString_140687c80 {
    void* data;
};

struct Param_140687c80 {
    BSFixedString_140687c80 str;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
};

extern "C" void FUN_140687c80(Cls_140687c80* self, char* name, uint8_t flag)
{
    if (name == nullptr) {
        return;
    }
    if (*name != 0) {
        uint8_t* rax = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 0x10);
        uint16_t ebx = *reinterpret_cast<uint16_t*>(rax + 0x164);
        Param_140687c80 param;
        FUN_141b41d40(&param.str, nullptr);
        param.unk08 = ebx;
        param.unk0c = flag;
        param.unk0d = 0;
        param.unk0e = 0;
        FUN_14066b7f0(name, reinterpret_cast<uint8_t*>(self) + 0x18, &param);
        FUN_141b41e60(&param.str);
    }
}
}   // namespace f4m_140687c80

// @f4 0x140687d10
namespace f4m_140687d10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
};

extern unsigned char DAT_145a00ea0[];
void* FUN_141b97a10(void*, void*);
int FUN_14067ebd0(void*, void*);

static __forceinline void Help_1(void* __restrict apArg1, Object*& value2)
{
    if (apArg1 != 0)
    {
        value2 = (Object*)FUN_141b97a10(apArg1, DAT_145a00ea0);
    }
    else
    {
        value2 = 0;
    }
}

static __forceinline bool Cond_1(Object* value2)
{
    return value2 != 0;
}

static inline void Help_2(Object2*& value4)
{
    if (value4 != 0)
    {
        unsigned long count0;
        count0 = _InterlockedDecrement((long*)&value4->m8);
        if (count0 == 0)
        {
            ((void (__fastcall *)(Object2*))(((void**)((&value4->m0)[0])))[1])(value4);
        }
    }
}

static __forceinline bool Cond_2(Object* value2)
{
    return ((value2) != 0);
}

static __forceinline void Help_3(Object2* value4)
{
    Help_2(value4);
}

void* FUN_140687d10(void* apArg1)
{
    
    Object* value2;
    void* tmp;
    
    
    Help_1(apArg1, value2);
    tmp = 0;
    if (value2 != 0)
    {
        void* hoist0 = (&value2->m18)[0];
        if (hoist0 != 0)
        {
            FUN_14067ebd0(hoist0, &tmp);
        }
    }
    Object2* value4 = (Object2*)tmp;
    Help_3(value4);
    return value4;
}
}   // namespace f4m_140687d10

// @f4 0x140687d80
namespace f4m_140687d80 {
// addr: 0x140687d80
// src: reasoned; PC_PDB_2019 0x140687d80 (BSFaceGenUtils::GetFaceGenMorphDataHead, param apGeom)

struct BSFixedString_140687d80;
struct NiRTTI_140687d80;
struct NiObjectNET_140687d80;
struct BSFaceGenModel_140687d80;

struct NiObject_140687d80 {
    virtual ~NiObject_140687d80();
    virtual void DeleteThis() throw();
    virtual const NiRTTI_140687d80* GetRTTI() const throw();
    long m_uiRefCount;
};

template <class T>
struct NiPointer_140687d80 {
    T* m_pObject;

    ~NiPointer_140687d80() throw() {
        if (m_pObject) {
            NiObject_140687d80* ref = m_pObject;
            long n = _InterlockedDecrement(&ref->m_uiRefCount);
            if (n == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSFaceGenMorphData_140687d80 : NiObject_140687d80 {
};

struct BSFaceGenModelExtraData_140687d80 {
    char pad00[0x18];
    BSFaceGenModel_140687d80* m_spModel;
};

BSFaceGenModelExtraData_140687d80* FUN_141b97a10(const NiObjectNET_140687d80* apThis, const BSFixedString_140687d80& kName) throw();
bool FUN_14067ebd0(const BSFaceGenModel_140687d80* apThis, NiPointer_140687d80<BSFaceGenMorphData_140687d80>& aspMorph) throw();

extern BSFixedString_140687d80 DAT_145a00ea0;
extern NiRTTI_140687d80 DAT_145a00ed0;

BSFaceGenMorphData_140687d80* FUN_140687d80(NiObjectNET_140687d80* apGeom) {
    BSFaceGenModelExtraData_140687d80* pExtra = apGeom ? FUN_141b97a10(apGeom, DAT_145a00ea0) : 0;
    BSFaceGenMorphData_140687d80* pMorph;
    {
        NiPointer_140687d80<BSFaceGenMorphData_140687d80> spMorph;
        spMorph.m_pObject = 0;
        if (pExtra && pExtra->m_spModel) {
            FUN_14067ebd0(pExtra->m_spModel, spMorph);
        }
        pMorph = spMorph.m_pObject;
    }
    bool bIsHead;
    if (!pMorph) {
        bIsHead = false;
    } else {
        bIsHead = pMorph->GetRTTI() == &DAT_145a00ed0;
    }
    return bIsHead ? pMorph : 0;
}
}   // namespace f4m_140687d80

// @f4 0x140687e10
namespace f4m_140687e10 {
// addr: 0x140687e10
// src: reasoned; PC_PDB_2019 0x140687e10 (BSFaceGenUtils::GetFaceGenMorphDataHair, param apGeom)

struct BSFixedString_140687e10;
struct NiRTTI_140687e10;
struct NiObjectNET_140687e10;
struct BSFaceGenModel_140687e10;

struct NiObject_140687e10 {
    virtual ~NiObject_140687e10();
    virtual void DeleteThis() throw();
    virtual const NiRTTI_140687e10* GetRTTI() const throw();
    long m_uiRefCount;
};

template <class T>
struct NiPointer_140687e10 {
    T* m_pObject;

    ~NiPointer_140687e10() throw() {
        if (m_pObject) {
            NiObject_140687e10* ref = m_pObject;
            long n = _InterlockedDecrement(&ref->m_uiRefCount);
            if (n == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSFaceGenMorphData_140687e10 : NiObject_140687e10 {
};

struct BSFaceGenModelExtraData_140687e10 {
    char pad00[0x18];
    BSFaceGenModel_140687e10* m_spModel;
};

BSFaceGenModelExtraData_140687e10* FUN_141b97a10(const NiObjectNET_140687e10* apThis, const BSFixedString_140687e10& kName) throw();
bool FUN_14067ebd0(const BSFaceGenModel_140687e10* apThis, NiPointer_140687e10<BSFaceGenMorphData_140687e10>& aspMorph) throw();

extern BSFixedString_140687e10 DAT_145a00ea0;
extern NiRTTI_140687e10 DAT_145a00ee0;

BSFaceGenMorphData_140687e10* FUN_140687e10(NiObjectNET_140687e10* apGeom) {
    BSFaceGenModelExtraData_140687e10* pExtra = apGeom ? FUN_141b97a10(apGeom, DAT_145a00ea0) : 0;
    BSFaceGenMorphData_140687e10* pMorph;
    {
        NiPointer_140687e10<BSFaceGenMorphData_140687e10> spMorph;
        spMorph.m_pObject = 0;
        if (pExtra && pExtra->m_spModel) {
            FUN_14067ebd0(pExtra->m_spModel, spMorph);
        }
        pMorph = spMorph.m_pObject;
    }
    bool bIsHair;
    if (!pMorph) {
        bIsHair = false;
    } else {
        bIsHair = pMorph->GetRTTI() == &DAT_145a00ee0;
    }
    return bIsHair ? pMorph : 0;
}
}   // namespace f4m_140687e10

// @f4 0x140687ea0
namespace f4m_140687ea0 {
struct NiRTTI {
    const char* name;
    const NiRTTI* base;

    bool IsKindOf(const NiRTTI& type) const
    {
        for (const NiRTTI* current = this; current; current = current->base) {
            if (current == &type)
                return true;
        }
        return false;
    }
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

private:
    uint32_t refCount;
};

class NiExtraData : public NiObject {};
class BSFaceGenAnimationData : public NiExtraData {};
extern "C" const NiRTTI DAT_1459de7c0; // BSFaceGenAnimationData RTTI.

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T> class NiPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

class NiExtraDataContainer {
public:
    unsigned int GetSize() const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(Lock);
        return ExtraA.size;
    }

    NiExtraData* GetAt(unsigned short index) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(Lock);
        return ExtraA[index].get();
    }

private:
    BSTArray<NiPointer<NiExtraData> > ExtraA;
    mutable BSReadWriteLock Lock;
};

class NiObjectNET : public NiObject {
public:
    unsigned short GetExtraDataSize() const { return pExtra ? static_cast<unsigned short>(pExtra->GetSize()) : 0; }
    NiExtraData* GetExtraDataAt(unsigned short index) const { return pExtra ? pExtra->GetAt(index) : 0; }

private:
    const void* m_kName;
    NiObject* m_spControllers;
    NiExtraDataContainer* pExtra;
};

class BSTriShape : public NiObjectNET {};

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140687ea0
BSFaceGenAnimationData* GetFaceGenAnimationData(BSTriShape* shape)
{
    BSFaceGenAnimationData* result = 0;
    if (shape) {
        if (const unsigned short count = shape->GetExtraDataSize()) {
            for (unsigned short i = 0; !result && i < count; ++i) {
                NiExtraData* extra = shape->GetExtraDataAt(i);
                if (extra) {
                    const NiRTTI* rtti = extra->GetRTTI();
                    result = rtti->IsKindOf(DAT_1459de7c0) ? static_cast<BSFaceGenAnimationData*>(extra) : 0;
                }
            }
        }
    }
    return result;
}
}
}   // namespace f4m_140687ea0

// @f4 0x140687fe0
namespace f4m_140687fe0 {
extern "C" void FUN_140694cf0(void* self, uint32_t value);

struct Cls_140687fe0 {
    uint8_t unk00[0x18];
    uint32_t field18;
    uint32_t field1c;
    uint8_t unk20[0x18];
    uint32_t field38;
    uint32_t field3c;
    uint8_t unk40[0x18];
    uint32_t field58;
    uint32_t field5c;
};

extern "C" void FUN_140687fe0(Cls_140687fe0* self)
{
    self->field18 = 0x32;
    self->field1c = 1;
    FUN_140694cf0(self, 0x32);
    Cls_140687fe0* p2 = reinterpret_cast<Cls_140687fe0*>(&self->unk20[0]);
    p2->field18 = 0x1e;
    p2->field1c = 1;
    FUN_140694cf0(p2, 0x1e);
    Cls_140687fe0* p3 = reinterpret_cast<Cls_140687fe0*>(&self->unk40[0]);
    p3->field18 = 0x32;
    p3->field1c = 1;
    FUN_140694cf0(p3, 0x32);
}
}   // namespace f4m_140687fe0
