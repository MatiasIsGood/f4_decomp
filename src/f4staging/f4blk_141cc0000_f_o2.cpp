// src/f4staging/f4blk_141cc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141ccf510
namespace f4m_141ccf510 {
struct Entry_141ccf510
{
    char data[0x10];        // 0x00
    void* value;            // 0x10
    uint32_t flags;         // 0x18
    char pad1c[4];

    bool IsSkipped() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Owner_141ccf510
{
    char pad[0x168];
    Entry_141ccf510* entries;   // 0x168
    char pad170[8];
    uint32_t count;             // 0x178

    Entry_141ccf510* begin() { return count == 0 ? 0 : entries; }
    Entry_141ccf510* end() { return count == 0 ? 0 : entries + count; }
};

struct Context_141ccf510
{
    void* first;
    void** second;
};

void FUN_141ccdcc0(void* first, void* value, Entry_141ccf510* entry, bool bit2, bool bit4, bool bit3, void* extra);

void FUN_141ccf510(Owner_141ccf510* owner, Context_141ccf510* ctx)
{
    Entry_141ccf510* it = owner->begin();
    Entry_141ccf510* last = owner->end();
    for (; it != last; ++it)
    {
        if (!it->IsSkipped())
            FUN_141ccdcc0(ctx->first, it->value, it, it->Bit2(), it->Bit4(), it->Bit3(), *ctx->second);
    }
}
}   // namespace f4m_141ccf510

// @f4 0x141ccf5c0
namespace f4m_141ccf5c0 {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool FUN_141ccf5c0(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_141ccf5c0

// @f4 0x141ccf630
namespace f4m_141ccf630 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, int c);

// One 0x18-byte entry in the owner's array.
struct Entry {
    uint64_t unk00;
    void* unk08;
    void* handle;   // +0x10
};

// The owning container.
struct Owner {
    uint32_t unk00;
    int count;      // +4
    int lastA;      // +8
    int lastB;      // +0xc
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries; // +0x20
};

typedef void (*EntryCallback)(Entry*, void*);

void FUN_141ccf630(Owner* self, EntryCallback cb, bool flag)
{
    Entry* e = self->entries;
    if (e)
    {
        int n = self->count;
        while (n--)
        {
            if (e->handle)
            {
                cb(e, &e->unk08);
                e->handle = 0;
            }
            ++e;
        }
        if (flag)
        {
            Entry* pending = self->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, pending, 0);
            self->count = 0;
            self->entries = 0;
        }
    }
    else
    {
        self->count = 0;
    }
    int v = self->count;
    self->lastA = v;
    self->lastB = v;
}
}   // namespace f4m_141ccf630

// @f4 0x141ccf6f0
namespace f4m_141ccf6f0 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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

extern HashEntry* FUN_141cd2660(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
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
bool FUN_141ccf6f0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_141cd2660(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ccf6f0

// @f4 0x141ccf860
namespace f4m_141ccf860 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141cd2d90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141ccf6f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141ccf860(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ccf6f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141cd2d90(table);
    }
}
}   // namespace f4m_141ccf860

// @f4 0x141ccf8f0
namespace f4m_141ccf8f0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor68ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x68);
    return fields;
}
}   // namespace f4m_141ccf8f0

// @f4 0x141ccf950
namespace f4m_141ccf950 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor28ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x28);
    return fields;
}
}   // namespace f4m_141ccf950

// @f4 0x141ccfbe0
namespace f4m_141ccfbe0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    int m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object4
{
    void* m0; // +0x0
};

struct StackObj50
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern void* DAT_146098e30;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void* FUN_141b10d00(void*);
void* FUN_141b10d50(void*, void*, int, int);
void* FUN_141b10fd0(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41e60(void*);
void* FUN_141b50290(void*, void*, int, int, int, int, unsigned char, Object4*, unsigned char);

Object* FUN_141ccfbe0(Object* apArg1)
{
    StackObj50 tmp;
    __int64 tmp2;
    DAT_146098e30 = apArg1;
    FUN_141b10fd0(&apArg1->m8);
    Object2* sub = (Object2*)&apArg1->m8;
    FUN_141b10d00(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    FUN_141b10d50(&sub->m10, &tmp, 0x100, 0x68);
    FUN_141b10fd0(&apArg1->m20);
    Object3* sub2 = (Object3*)&apArg1->m20;
    FUN_141b10d00(&sub2->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub2;
    FUN_141b10d50(&sub2->m10, &tmp, 0x100, 0x28);
    void* result7 = CreateEventA(0, 0 + 1, 0, 0);
    Object4* sub3 = (Object4*)&apArg1->m38;
    sub3->m0 = result7;
    void* result8 = FUN_141b41d40(&tmp2, "BatchCull");
    FUN_141b50290(&apArg1->m40, result8, 0, 4, 0x4000, 0x800, 0, sub3, 1);
    FUN_141b41e60(&tmp2);
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_141ccfbe0

// @f4 0x141ccfd40
namespace f4m_141ccfd40 {
extern "C" void* DAT_146098e28;
extern "C" uint32_t FUN_140d0c4f0(void);
extern "C" void FUN_141b13df0(void* self, uint32_t count, uint32_t size);

struct Obj_141ccfd40 {
    uint64_t unk00;
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Obj_141ccfd40* FUN_141ccfd40(Obj_141ccfd40* self)
{
    DAT_146098e28 = self;
    uint32_t count = FUN_140d0c4f0();
    FUN_141b13df0(reinterpret_cast<uint8_t*>(self) + 8, count, 0x40000);
    self->unk98 = 0;
    return self;
}
}   // namespace f4m_141ccfd40

// @f4 0x141ccfe70
namespace f4m_141ccfe70 {
extern "C" void* DAT_146098e38;
extern "C" uint32_t FUN_140d0c4f0(void* self);
extern "C" void FUN_141b13df0(void* self, uint32_t count, uint32_t itemSize);

struct Cls_141ccfe70 {
    uint8_t unk00[8];
    uint8_t unk08[0x90];
    uint32_t unk98;
};

extern "C" Cls_141ccfe70* FUN_141ccfe70(Cls_141ccfe70* self)
{
    DAT_146098e38 = self;
    uint32_t count = FUN_140d0c4f0(self);
    FUN_141b13df0(&self->unk08, count, 0x10000);
    self->unk98 = 0;
    return self;
}
}   // namespace f4m_141ccfe70

// @f4 0x141ccfeb0
namespace f4m_141ccfeb0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141ccfeb0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_141ccfeb0

// @f4 0x141ccff30
namespace f4m_141ccff30 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141ccff30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CullingJob_BatchCull_CullParamArray::FUN_141ccff30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141ccff30

// @f4 0x141ccffe0
namespace f4m_141ccffe0 {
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

void FUN_141cd2af0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141ccffe0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141cd2af0(entry, &entry->owner);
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
}   // namespace f4m_141ccffe0
