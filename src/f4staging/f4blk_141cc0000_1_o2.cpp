// src/f4staging/f4blk_141cc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141cc1040
namespace f4m_141cc1040 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141cc1040(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141cc1040

// @f4 0x141cc10c0
namespace f4m_141cc10c0 {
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
void FUN_141cc10c0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141cc10c0

// @f4 0x141cc1120
namespace f4m_141cc1120 {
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

    TableEntry* FUN_141cc1120(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141cc1120(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141cc1120

// @f4 0x141cc1180
namespace f4m_141cc1180 {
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

bool FUN_141cc1180(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_141cc1180

// @f4 0x141cc1220
namespace f4m_141cc1220 {
// BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*>: one slot of the hash table.
struct BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry {
    void* key;
    void* value;
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSAttachTechniques::BSAttachTechnique*: the counts of a hash table.
struct BSFixedStringBSAttachTechniques_BSAttachTechniqueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* GetNewEntry(BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* BSFixedStringBSAttachTechniques_BSAttachTechniqueEntryKernel::GetNewEntry(BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entries)
{
    BSFixedStringBSAttachTechniques_BSAttachTechniqueEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141cc1220

// @f4 0x141cc12f0
namespace f4m_141cc12f0 {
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
void FUN_141cc1410(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141cc12f0(ScatterTable* table)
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
			FUN_141cc1410(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141cc12f0

// @f4 0x141cc1410
namespace f4m_141cc1410 {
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

extern ScatterEntry* FUN_141cc1220(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141cc1410(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141cc1220(table, entries);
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
}   // namespace f4m_141cc1410

// @f4 0x141cc1560
namespace f4m_141cc1560 {
typedef const char* FixedString;

struct HashEntry;
struct InsertPolicy {};
struct StringValue;

struct StringTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool FUN_141cc0dc0(HashEntry* entries, uint32_t hash,
                       const FixedString& key, StringValue* const& value, InsertPolicy* policy);
    void FUN_141cc12f0();
    void FUN_141cc1560(const FixedString& key, StringValue* const& value);
};

void FUN_141b10830(uint32_t* hash, const char* stringEntry, uint32_t seed);


void StringTable::FUN_141cc1560(const FixedString& key, StringValue* const& value)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;

    InsertPolicy policy;
    while (!FUN_141cc0dc0(entries, hash, key, value, &policy))
        FUN_141cc12f0();
}
}   // namespace f4m_141cc1560

// @f4 0x141cc1620
namespace f4m_141cc1620 {
class PArrayPoint;

PArrayPoint* FUN_141cc1620(PArrayPoint* self)
{
    return self;
}
}   // namespace f4m_141cc1620

// @f4 0x141cc1630
namespace f4m_141cc1630 {
void FUN_141b963c0();

void FUN_141cc1630(void)
{
    FUN_141b963c0();
    return;
}
}   // namespace f4m_141cc1630

// @f4 0x141cc1640
namespace f4m_141cc1640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142e2fd48[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_146098cf8[];
Object* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b96610(Object*, void*);
void* FUN_141b966c0(Object*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

Object* FUN_141cc1640()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object* result2 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x18, 0, 0));
    Object* value5;
    if (result2 != 0)
    {
        FUN_141b96610(result2, DAT_146098cf8);
        result2->m0 = DAT_142e2fd48;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b966c0(value5, DAT_1458d4170);
    return value5;
}
}   // namespace f4m_141cc1640

// @f4 0x141cc16f0
namespace f4m_141cc16f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual NiObject* v2();
};

class NiAVObject;

template <class T> class NiPointer
{
public:
    T* ptr;
};

template <class T> class NiTArray
{
public:
    NiTArray() throw()
    {
        m_usESize = 0;
        m_usGrowBy = 1;
        m_usMaxSize = 0;
        m_usSize = 0;
        m_pBase = 0;
    }
    virtual ~NiTArray() throw();
    T* m_pBase;                 // 0x08
    uint16_t m_usMaxSize;       // 0x10
    uint16_t m_usSize;          // 0x12
    uint16_t m_usESize;         // 0x14
    uint16_t m_usGrowBy;        // 0x16
};

template <class T> class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray() throw();
};

class NiPSysVolumeEmitter : public NiObject
{
public:
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

protected:
    NiPSysVolumeEmitter() throw();

    char pad10[0x78 - 0x10];
};

// src: RTTI
class BSPSysArrayEmitter : public NiPSysVolumeEmitter
{
public:
    BSPSysArrayEmitter() throw() : eType(2) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSPSysArrayEmitter* kDest, NiCloningProcess& kCloning) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    int eType;                                          // 0x78
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;  // 0x80
};

// src: PC_PDB_2019 0x141cc16f0
NiObject* BSPSysArrayEmitter::CreateClone(NiCloningProcess& arCloneData)
{
    BSPSysArrayEmitter* pClone = new BSPSysArrayEmitter;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141cc16f0

// @f4 0x141cc17b0
namespace f4m_141cc17b0 {
class NiCloningProcess;

class NiAVObject;

template <class T> class NiPointer {
public:
    T* ptr;
};

template <class T, class A> class NiTArray {
public:
    uint8_t data[0x80];
};

class NiPSysVolumeEmitter {
public:
    uint8_t unk00[0x78];
};

class BSPSysArrayEmitter : public NiPSysVolumeEmitter {
public:
    uint8_t unk78[0x10];
    NiPointer<NiAVObject>* objects;
    uint8_t unk90[2];
    uint16_t count;
    NiTArray<NiPointer<NiAVObject>, int> array;

    void CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData);
};

void FUN_141c7f600(NiPSysVolumeEmitter* source, NiPSysVolumeEmitter* dest, NiCloningProcess& cloneData);
void FUN_141cc2a50(void* array, uint32_t size);
void FUN_141cc2930(void* array, uint32_t index, const NiPointer<NiAVObject>& value);

// src: PC_PDB_2019 0x141cc17b0
void BSPSysArrayEmitter::CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData)
{
    FUN_141c7f600(this, apDest, arCloneData);

    uint32_t index = count;
    if (index != 0) {
        FUN_141cc2a50((uint8_t*)apDest + 0x80, index);
        do {
            --index;
            FUN_141cc2930((uint8_t*)apDest + 0x80, index, objects[index]);
        } while (index != 0);
    }
}
}   // namespace f4m_141cc17b0

// @f4 0x141cc1830
namespace f4m_141cc1830 {
void FUN_141c7f610();

void FUN_141cc1830(void)
{
    FUN_141c7f610();
    return;
}
}   // namespace f4m_141cc1830

// @f4 0x141cc1840
namespace f4m_141cc1840 {
void FUN_141c7f640();

void FUN_141cc1840(void)
{
    FUN_141c7f640();
    return;
}
}   // namespace f4m_141cc1840

// @f4 0x141cc1850
namespace f4m_141cc1850 {
void FUN_141c7f680();

void FUN_141cc1850(void)
{
    FUN_141c7f680();
    return;
}
}   // namespace f4m_141cc1850

// @f4 0x141cc1860
namespace f4m_141cc1860 {
void FUN_141c7f690();

void FUN_141cc1860(void)
{
    FUN_141c7f690();
    return;
}
}   // namespace f4m_141cc1860

// @f4 0x141cc1870
namespace f4m_141cc1870 {
void FUN_141c7f6d0();

void FUN_141cc1870(void)
{
    FUN_141c7f6d0();
    return;
}
}   // namespace f4m_141cc1870

// @f4 0x141cc1880
namespace f4m_141cc1880 {
extern unsigned DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern const void* const DAT_142e2fed8[];
extern const void* const DAT_142e2fec0[];

void FUN_141b0f450(void* manager, unsigned* initState);
void* FUN_141b0efd0(void* manager, size_t size, unsigned alignment, bool aligned);

struct NiObject;

// src: PDB 1.10.155 -- layout of BSPSysArrayEmitter
struct BSPSysArrayEmitter {
    const void* const* vtable;
    unsigned char reserved[0x70];
    unsigned eType;
    unsigned reserved2;
    const void* const* arrayVtable;
    void* field88;
    unsigned field90;
    unsigned field94;

    void FUN_141c7f930();
    static NiObject* CreateObject();
};

// src: PC_PDB_2019 0x141cc1880
NiObject* BSPSysArrayEmitter::CreateObject()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BSPSysArrayEmitter* result = static_cast<BSPSysArrayEmitter*>(FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false));
    if (result) {
        result->FUN_141c7f930();
        result->eType = 2;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->vtable = DAT_142e2fed8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->field94 = 0x10000;
        result->field90 = 0;
        result->field88 = 0;
        result->arrayVtable = DAT_142e2fec0;
        return static_cast<NiObject*>(static_cast<void*>(result));
    }
    return 0;
}
}   // namespace f4m_141cc1880

// @f4 0x141cc1a40
namespace f4m_141cc1a40 {
struct Record_141cc1a40
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68;
    void* object;
};
extern void FUN_141cc1c20(Record_141cc1a40* record);

void FUN_141cc1a40(Record_141cc1a40* record, void* object)
{
    record->object = object;
    FUN_141cc1c20(record);
}
}   // namespace f4m_141cc1a40

// @f4 0x141cc1c20
namespace f4m_141cc1c20 {
struct Item_141cc1c20
{
    uint64_t unk00;
};

struct Ref_141cc1c20
{
    virtual void unk00() = 0;
    virtual void Release() = 0;

    long refCount;
};

struct Node_141cc1c20
{
    char unk00[0x128];
    Item_141cc1c20** items;
    char unk130[2];
    uint16_t count;
};

struct Source_141cc1c20
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Node_141cc1c20* GetCollection() = 0;
};

struct Context_141cc1c20
{
    float unk00;
    char unk04[4];
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct Owner_141cc1c20
{
    char unk00[0x70];
    Source_141cc1c20* source;
    char unk78[0x10];
    Ref_141cc1c20** refs;
    char unk90[2];
    uint16_t count;
    uint16_t unk94;
};

extern "C" void FUN_141ba3be0(Node_141cc1c20* node, Context_141cc1c20* context);
extern "C" Node_141cc1c20* FUN_141cc1d40(Owner_141cc1c20* owner, Item_141cc1c20* item);
extern "C" void FUN_141cc1f60(Owner_141cc1c20* owner, Item_141cc1c20* item);

// src: PC_PDB_2019 0x141cc1c20
void FUN_141cc1c20(Owner_141cc1c20* owner)
{
    uint16_t i = 0;
    while (i < owner->count) {
        Ref_141cc1c20* ref = owner->refs[i];
        if (ref != 0) {
            owner->refs[i] = 0;
            long count0 = _InterlockedDecrement(&ref->refCount);
            if (count0 == 0)
                ref->Release();
        }
        ++i;
    }
    (&owner->count)[0] = 0;
    owner->unk94 = 0;

    Source_141cc1c20* source = owner->source;
    if (source == 0)
        return;

    Node_141cc1c20* node = source->GetCollection();
    if (node == 0)
        return;

    Context_141cc1c20 context;
    context.unk00 = 0.0f;
    context.unk08 = 0;
    context.unk10 = 0;
    context.unk18 = 0;
    FUN_141ba3be0(node, &context);

    unsigned int outer = node->count;
    while (outer != 0) {
        --outer;
        Item_141cc1c20* item = node->items[outer];
        Node_141cc1c20* child = FUN_141cc1d40(owner, item);
        if (child != 0) {
            unsigned int inner = child->count;
            while (inner != 0) {
                --inner;
                FUN_141cc1f60(owner, child->items[inner]);
            }
        }
    }
}
}   // namespace f4m_141cc1c20

// @f4 0x141cc1d40
namespace f4m_141cc1d40 {
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface {
};

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    // Q14: declared throw() so the caller keeps no unwind frame for its NiPointer
    void SetSize(unsigned int uiMaxSize) throw();
    void SetAt(unsigned int uiIndex, const T& element) throw();

    __forceinline unsigned int Add(const T& element) {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
};

class NiNode;
class NiExtraData;

class NiObject : public NiRefObject {
public:
    virtual void* GetRTTI() const;
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsLeafAnimNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsParticlesGeom();
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET {
};

extern BSFixedString DAT_146098cf8;

class BSPSysArrayEmitter {
public:
    enum PARTICLEARRAYTYPE { kGeometry = 0, kExtraData = 1, kNode = 2 };

    NiNode* Add(NiAVObject* apObject);

    void* vtbl00;
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    NiAVObject* pEmitterObj;
    PARTICLEARRAYTYPE eType;
    NiTPrimitiveArray<NiPointer<NiAVObject> > aObjects;
};

// src: PC_PDB_2019 0x141cc1d40
NiNode* BSPSysArrayEmitter::Add(NiAVObject* apObject) {
    NiNode* pNode = 0;
    if (apObject) {
        pNode = apObject->IsNode();
        if (apObject == pEmitterObj)
            return 0;
        bool bValid;
        switch (eType) {
        case kGeometry:
            bValid = apObject->IsGeometry() || apObject->IsParticlesGeom();
            break;
        case kExtraData:
            bValid = apObject->GetExtraData(DAT_146098cf8) != 0;
            break;
        default:
            bValid = pNode != 0;
            break;
        }
        if (bValid) {
            {
                NiPointer<NiAVObject> spObject = { apObject };
                apObject->IncRefCount();
                aObjects.Add(spObject);
            }
            apObject->DecRefCount();
        }
    }
    return pNode;
}
}   // namespace f4m_141cc1d40

// @f4 0x141cc1e40
namespace f4m_141cc1e40 {
struct ItemObject_141cc1e40
{
    virtual void unk00() = 0;
    virtual void Release() = 0;
    long refCount;                     
};

struct ItemArray_141cc1e40
{
    uint8_t unk00[0x88];               
    ItemObject_141cc1e40** items;      
    uint16_t unk90;                    
    uint16_t count;                    
    uint16_t unk94;                    
};

void FUN_141cc1e40(ItemArray_141cc1e40* array)
{
    uint16_t index = 0;
    while (index < array->count)
    {
        ItemObject_141cc1e40** slot = &array->items[index];
        ItemObject_141cc1e40* item = *slot;
        if (item != 0)
        {
            *slot = 0;
            long count0 = _InterlockedDecrement(&item->refCount);
            if (count0 == 0)
                item->Release();
        }
        ++index;
    }
    array->count = 0;
    array->unk94 = 0;
}
}   // namespace f4m_141cc1e40

// @f4 0x141cc1eb0
namespace f4m_141cc1eb0 {
struct Object
{
	void** pVtable;
	char pad08[0x70];
	volatile unsigned int u78;
	char pad7c[0x4];
	void** pVtable80;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
void FUN_141c7f930(Object* apThis);
extern void* DAT_142e2fed8[];
extern void* DAT_142e2fec0[];

Object* FUN_141cc1eb0(Object* apThis)
{
	FUN_141c7f930(apThis);
	apThis->u78 = 2;
	apThis->pVtable = DAT_142e2fed8;
	apThis->u90 = 0;
	apThis->pVtable80 = DAT_142e2fec0;
	apThis->u94 = 0x10000;
	apThis->u88 = 0;
	return apThis;
}
}   // namespace f4m_141cc1eb0

// @f4 0x141cc1f10
namespace f4m_141cc1f10 {
void FUN_141cc1fc0(void*, void*, void*, void*);

void FUN_141cc1f10(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_141cc1fc0(apArg1, apArg3, apArg4, apArg4);
}
}   // namespace f4m_141cc1f10

// @f4 0x141cc1f30
namespace f4m_141cc1f30 {
void FUN_141b94e70(void*, void*);
void FUN_141cc1c20(void*, void*);

void FUN_141cc1f30(void* apArg1, void* apArg2)
{
    FUN_141cc1c20(apArg1, apArg2);
    FUN_141b94e70(apArg1, apArg2);
}
}   // namespace f4m_141cc1f30

// @f4 0x141cc1f60
namespace f4m_141cc1f60 {
extern "C" void* FUN_141cc1d40(void* self);

struct Cls_141cc1f60 {
    uint8_t unk00[0x128];
    void** array128;
    uint8_t unk130[2];
    uint16_t count132;
};

extern "C" void FUN_141cc1f60(void* self, void* item)
{
    Cls_141cc1f60* obj = static_cast<Cls_141cc1f60*>(FUN_141cc1d40(self));
    if (obj != nullptr) {
        uint32_t count = obj->count132;
        if (count != 0) {
            do {
                void** array = obj->array128;
                --count;
                FUN_141cc1f60(self, array[count]);
            } while (count != 0);
        }
    }
}
}   // namespace f4m_141cc1f60

// @f4 0x141cc1fc0
namespace f4m_141cc1fc0 {
extern "C" {
float FUN_141b12ec0(void);
void FUN_141cc2070(void* self, void* item, float* out, void* arg3);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: RTTI vtable ??_7?$CombatPathT@... at 0x142d7e468 (cover-path request object)
struct CoverPath {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70;
    uint32_t unk78;
    uint32_t unk7C;
    uint64_t unk80;
    void** entries88;
    uint16_t unk90;
    uint16_t count92;
};

void FUN_141cc1fc0(CoverPath* self, float* out, void* arg3)
{
    uint32_t count = self->count92;
    void* item;
    if (count != 0) {
        float fraction = FUN_141b12ec0();
        uint32_t index = (uint32_t)(fraction * (float)count);
        if (index == count)
            --index;
        item = self->entries88[index];
    } else {
        item = nullptr;
    }

    if (self->unk78 != 0) {
        FUN_141cc2070(self, item, out, arg3);
    } else {
        out[0] = DAT_145c08da0;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_141cc1fc0
