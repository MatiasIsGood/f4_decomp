// src/f4staging/f4blk_140030000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14003b020
namespace f4m_14003b020 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_14003b020(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_14003b020

// @f4 0x14003b0a0
namespace f4m_14003b0a0 {
// src: PC_PDB_2019 0x14003b0a0
// Shared/Animation/DynamicIdleDataSingleton.cpp

class FixedLengthMemoryManagementPol
{
public:
    char Buffer[260];  // 0x000
};

template <class T, unsigned int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    bool Set(const char* apString, unsigned __int64 auiMaxLen);

    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112
};

template <class T, unsigned int N, class MemoryPolicy>
bool BSStringT<T, N, MemoryPolicy>::Set(const char* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLen;
    if (apString)
        uiLen = strlen(apString);
    else
        uiLen = 0;

    if (auiMaxLen == 0)
        auiMaxLen = uiLen + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen)
    {
        sMaxLen = N;
        pString = Buffer;
        if (auiMaxLen > N)
            auiMaxLen = N;
    }

    if (auiMaxLen <= uiLen)
        uiLen = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiCopy = uiLen;
                if ((unsigned __int64)sMaxLen < uiCopy)
                    uiCopy = sMaxLen;

                if (apString + uiLen > pString && pString + uiCopy > apString)
                    memmove_s(pString, uiCopy, apString, uiLen);
                else
                    memcpy_s(pString, uiCopy, apString, uiLen);

                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            }
            else
            {
                sLen = 0;
            }
        }
        else
        {
            if (auiMaxLen)
            {
                *pString = 0;
                sLen = 0;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
        }
    }

    return uiLen != 0;
}

template bool BSStringT<char, 260, FixedLengthMemoryManagementPol>::Set(const char*, unsigned __int64);
}   // namespace f4m_14003b0a0

// @f4 0x14003b1d0
namespace f4m_14003b1d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_14003a580(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

bool FUN_14003b1d0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14003a580(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14003b1d0

// @f4 0x14003b320
namespace f4m_14003b320 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14003b320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140038800(HashMap_14003b320* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14003ac90(HashMap_14003b320* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14003b320(HashMap_14003b320* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140038800(map, map->entries, hash, key, value, &existed))
    {
        FUN_14003ac90(map);
    }
}
}   // namespace f4m_14003b320

// @f4 0x14003b520
namespace f4m_14003b520 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14003b520(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14003b520

// @f4 0x14003b570
namespace f4m_14003b570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14003b570(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14003b570

// @f4 0x14003b7f0
namespace f4m_14003b7f0 {
extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* heap, uint32_t* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);
void* FUN_1400420d0(void* storage, const void* source);
}

class BGSObjectInstanceExtra {
public:
    BGSObjectInstanceExtra(const BGSObjectInstanceExtra& source);
    virtual ~BGSObjectInstanceExtra();

private:
    void* next;
    uint16_t flags;
    uint8_t type;
    void* instanceData;
    uint16_t itemIndex;
};

// src: BGSObjectInstanceExtra vftable symbol
BGSObjectInstanceExtra::BGSObjectInstanceExtra(const BGSObjectInstanceExtra& source)
{
    type = 0x35;
    next = 0;
    flags = 0;
    itemIndex = source.itemIndex;

    if (source.instanceData) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, 0);
        if (storage) {
            instanceData = FUN_1400420d0(storage, source.instanceData);
            return;
        }

        instanceData = 0;
        return;
    }

    instanceData = 0;
}
}   // namespace f4m_14003b7f0

// @f4 0x14003b8c0
namespace f4m_14003b8c0 {
extern "C" char DAT_142c4be10[];
extern "C" char DAT_142c4bdf0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);
extern "C" void FUN_1400434b0(void* p);

struct S { void* vtbl; char pad[0x10]; void* p18; };

void FUN_14003b8c0(S* self)
{
    void* p = self->p18;
    self->vtbl = DAT_142c4be10;
    if (p) {
        FUN_1400434b0(p);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
        self->vtbl = DAT_142c4bdf0;
    } else {
        self->vtbl = DAT_142c4bdf0;
    }
}
}   // namespace f4m_14003b8c0

// @f4 0x14003b950
namespace f4m_14003b950 {
struct ObjectIndexOwner {
    uint8_t prefix[0x20];
    uint16_t objectIndex;
};

struct ObjectRecord {
    uint64_t header;
    BSTArrayHeapAllocator objects;
    BSTArrayBase objectCount;
};

extern "C" ObjectRecord* FUN_140154b40(void* source, uint32_t type);

void* FUN_14003b950(const ObjectIndexOwner* self, void* source)
{
    if (self->objectIndex != 0xffff) {
        const ObjectRecord* record = FUN_140154b40(source, 0x544a424f);
        if (record) {
            const uint32_t index = self->objectIndex;
            if (index < record->objectCount.size)
                return static_cast<void* const*>(record->objects.data)[index];
        }
    }
    return 0;
}
}   // namespace f4m_14003b950

// @f4 0x14003b9a0
namespace f4m_14003b9a0 {
extern "C" void FUN_140040aa0(void* self, void* arguments);

uint32_t FUN_14003b9a0(void* self, uint8_t value)
{
    uint32_t result = 0;
    void* arguments[] = { &value, &result };
    FUN_140040aa0(self, arguments);
    return result;
}
}   // namespace f4m_14003b9a0

// @f4 0x14003b9e0
namespace f4m_14003b9e0 {
struct B { void* p0; void* p1; void* p2; void* p3; };
struct A { void* ptr; };

extern "C" void FUN_140041080(void* p, A* a);

uint32_t FUN_14003b9e0(void* p1, void* p2, void* p3, uint8_t p4)
{
    uint32_t result = 0;
    A a;
    B bb;
    bb.p0 = &result;
    bb.p1 = p2;
    bb.p2 = p3;
    bb.p3 = &p4;
    a.ptr = &bb;
    FUN_140041080(p1, &a);
    return result;
}
}   // namespace f4m_14003b9e0

// @f4 0x14003ba30
namespace f4m_14003ba30 {
struct CountInput {
    uint64_t reserved;
    void* first;
    void* second;
};

struct CountContext {
    uint32_t* count;
    void* first;
    void* second;
    bool* flag;
};

extern "C" void FUN_140041080(void* self, CountContext** context);

// src: supplied disassembly
uint32_t CountWithContext(void* self, const CountInput* input)
{
    bool flag = false;
    uint32_t count = 0;
    CountContext context = { &count, input->first, input->second, &flag };
    CountContext* contextPtr = &context;
    FUN_140041080(self, &contextPtr);
    return count;
}
}   // namespace f4m_14003ba30

// @f4 0x14003ba90
namespace f4m_14003ba90 {
struct CountVisitor
{
    uint32_t& count;
    const void* first;
    const void* second;
    bool& flag;
};

extern "C" void FUN_1400407d0(void* self, CountVisitor** visitor);

uint32_t FUN_14003ba90(void* self, const void* first, const void* second, bool flag)
{
    uint32_t count = 0;
    CountVisitor visitor = { count, first, second, flag };
    CountVisitor* callback = &visitor;
    FUN_1400407d0(self, &callback);
    return count;
}
}   // namespace f4m_14003ba90
