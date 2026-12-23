// src/f4staging/f4blk_1412e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412e8060
namespace f4m_1412e8060 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);

class BSInputEnableLayer;
extern unsigned int FUN_141b22460(BSInputEnableLayer *self);

class BSInputEnableLayer {
public:
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && FUN_141b22460(entry) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> LayerPtr;

extern void FUN_140d4cce0(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x1412e8060
void BSTArray<LayerPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        LayerPtr* next = static_cast<LayerPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~LayerPtr();
            size = 0;
        }
    } else {
        FUN_140d4cce0(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(LayerPtr));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1412e8060

// @f4 0x1412e8140
namespace f4m_1412e8140 {
struct UnkTable_1412e8140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412e8140
{
    uint64_t unk00;
    UnkTable_1412e8140 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412e57a0(UnkTable_1412e8140* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1412e8140(UnkOwner_1412e8140* owner, uint64_t* key)
{
    UnkTable_1412e8140* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412e57a0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412e8140

// @f4 0x1412e8190
namespace f4m_1412e8190 {
struct UnkTable_1412e8190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1412e8190
{
    uint64_t unk00;
    UnkTable_1412e8190 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412e5870(UnkTable_1412e8190* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1412e8190(UnkOwner_1412e8190* owner, uint64_t* key)
{
    UnkTable_1412e8190* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412e5870(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1412e8190

// @f4 0x1412e81e0
namespace f4m_1412e81e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412e57a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e81e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412e57a0(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e81e0

// @f4 0x1412e8200
namespace f4m_1412e8200 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412e5870(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e8200(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412e5870(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e8200

// @f4 0x1412e8220
namespace f4m_1412e8220 {
// Real name (PC PDB 2019): BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x1412e8220

struct ScatterEntry
{
    unsigned __int64 Key;
    bool Value;
    ScatterEntry* pNext;
};

struct ScatterIterator
{
    ScatterEntry* pCurr;
    const ScatterEntry* pEnd;
};

struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

extern "C" void FUN_141b10830(unsigned int* crc, unsigned __int64 key, unsigned int len);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

ScatterIterator* FUN_1412e8220(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr == nullptr)
        goto label15;

    ScatterEntry* pNext = pCurr->pNext;
    if (pNext != nullptr)
    {
        if (pNext == table->pTerminator)
        {
            unsigned int aiCRC;
            FUN_141b10830(&aiCRC, pCurr->Key, 0);
            ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
            if (bucket != pCurr)
            {
                ScatterEntry** link = &bucket->pNext;
                if (bucket->pNext != pCurr)
                {
                    bool found;
                    do
                    {
                        bucket = *link;
                        found = bucket->pNext == pCurr;
                        link = &bucket->pNext;
                    } while (!found);
                }
                bucket->pNext = table->pTerminator;
            }
            pNext = pCurr;
            goto advance;
        }
        else
        {
            pCurr->Key = pNext->Key;
            pCurr->Value = pNext->Value;
            pCurr->pNext = pNext->pNext;
            if (pNext >= pCurr)
                goto label11;
        }
    advance:
        ++pCurr;
    label11:
        pNext->pNext = nullptr;
        ++table->uiFree;
    }
    while (IsEmpty(pCurr, where->pEnd))
        ++pCurr;
label15:
    const ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_1412e8220

// @f4 0x1412e8320
namespace f4m_1412e8320 {
struct HashMap_1412e8320
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412e57a0(HashMap_1412e8320* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1412e8320(HashMap_1412e8320* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412e57a0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e8320

// @f4 0x1412e8370
namespace f4m_1412e8370 {
struct HashMap_1412e8370
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412e5870(HashMap_1412e8370* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1412e8370(HashMap_1412e8370* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412e5870(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e8370

// @f4 0x1412e8400
namespace f4m_1412e8400 {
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

extern ScatterEntry* FUN_1412e7b20(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e8400(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412e7b20(table, entries);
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
}   // namespace f4m_1412e8400

// @f4 0x1412e8550
namespace f4m_1412e8550 {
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

extern ScatterEntry* FUN_1412e7b80(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e8550(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412e7b80(table, entries);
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
}   // namespace f4m_1412e8550

// @f4 0x1412e86a0
namespace f4m_1412e86a0 {
struct HashMap_1412e86a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412e6640(HashMap_1412e86a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1412e7e40(HashMap_1412e86a0* map);

void FUN_1412e86a0(HashMap_1412e86a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412e6640(map, map->entries, keyHash, key, value, &result))
        FUN_1412e7e40(map);
}
}   // namespace f4m_1412e86a0

// @f4 0x1412e8730
namespace f4m_1412e8730 {
struct HashMap_1412e8730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1412e67b0(HashMap_1412e8730* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1412e7f50(HashMap_1412e8730* map);

void FUN_1412e8730(HashMap_1412e8730* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412e67b0(map, map->entries, keyHash, key, value, &result))
        FUN_1412e7f50(map);
}
}   // namespace f4m_1412e8730

// @f4 0x1412e8910
namespace f4m_1412e8910 {
void FUN_140097c70(char*, uint16_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412e8910(char* p0, void* p1, char* p2)
{
    uint16_t v1 = *reinterpret_cast<uint16_t*>((p0 + 0x1C));
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x18));
    char* v3 = *reinterpret_cast<char**>((p2 + 0x18));
    FUN_140097c70(v3, v1, v2);
    *reinterpret_cast<uint8_t*>((p0 + 0x1E)) = 0x1;
}
}   // namespace f4m_1412e8910

// @f4 0x1412e8940
namespace f4m_1412e8940 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace GameScript {
namespace Internal {
// Keeps the scripts registered for broadcast events.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BroadcastEventManager {
public:
    BroadcastEventManager();

    BSReadWriteLock lock;
    BSTArray events;
};

// src: modding community (Buffout 4 PDB)
BroadcastEventManager::BroadcastEventManager()
{
}
}
}
}   // namespace f4m_1412e8940

// @f4 0x1412e8a20
namespace f4m_1412e8a20 {
// Acquires a thread-affine reference to the object.  src: reasoned name
extern "C" void FUN_1400244d0(void* object, uint32_t flags);

// Ensures the stream buffer has room for the requested write.  src: reasoned name
extern "C" int FUN_140466520(void* stream, uint32_t size);

// Notifies the stream listeners after a successful write.  src: reasoned name
extern "C" void FUN_1412e97d0(void* target, void* params);

// The stream's write pointer.  src: reasoned name
struct StreamBuffer {
    char pad00[0x10];
    uint8_t* writePtr;  // 0x10
};

// The stream: vtable, buffer at 0x10 and the memory-buffer flag at 0x18.  src: reasoned name
struct Stream {
    void** vtable;        // 0x00
    char pad08[8];
    StreamBuffer* buffer; // 0x10
    uint8_t flag18;       // 0x18
};

// The stream's write method at slot 5.  src: reasoned name
struct StreamVtable {
    void (*unknown00[5])();
    int (*Write)(Stream* self, uint32_t size, void* data);  // 0x28
};

// The listener notification parameters.  src: reasoned name
struct NotifyParams {
    bool* flag;    // 0x00
    void* stream;  // 0x08
    void* arg;     // 0x10
};

// A thread-affine reference-counted object with the value at 0x18.  src: reasoned name
struct ThreadRefObject {
    uint32_t threadId;         // 0x00
    volatile long refCount;    // 0x04
    char target;               // 0x08
    char pad09[0x0f];
    uint32_t value;            // 0x18
};

// Writes the object's value to the stream, notifies the listeners and releases the reference.  src: reasoned name
bool WriteAndRelease(ThreadRefObject* self, void* arg, Stream* stream)
{
    FUN_1400244d0(self, 0);

    uint32_t value = self->value;
    bool ok;

    int result;
    if (stream->flag18 != 0 && stream->buffer != NULL)
    {
        result = FUN_140466520(stream, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = stream->buffer;
            *(uint32_t*)buffer->writePtr = value;
            buffer->writePtr += 4;
        }
    }
    else
    {
        result = ((StreamVtable*)*(void***)stream)->Write(stream, 4, &value);
    }
    ok = (result == 0);

    if (ok)
    {
        NotifyParams params = { &ok, stream, arg };
        FUN_1412e97d0(&self->target, &params);
    }

    bool success = ok;

    long old = self->refCount;
    long next = old - 1;
    if (next == 0)
    {
        self->threadId = next;
        _mm_mfence();
        _InterlockedCompareExchange(&self->refCount, next, old);
    }
    else
    {
        _InterlockedDecrement(&self->refCount);
    }

    return success;
}
}   // namespace f4m_1412e8a20
