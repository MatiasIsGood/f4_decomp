// src/f4staging/f4blk_140020000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x14002c030
namespace f4m_14002c030 {
void FUN_141b41d70(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_14002c030(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141b41d70(current, argument);
        ++current;
    }
}
}   // namespace f4m_14002c030

// @f4 0x14002c090
namespace f4m_14002c090 {
struct Outer_c090 { uint32_t flags; char pad[0xc]; };
extern "C" void FUN_141b41d40(void*, void*);
void FUN_14002c090(Outer_c090* self, uint32_t start, uint32_t count, void* src)
{
    uint64_t* data = (self->flags & 0x80000000u)
        ? (uint64_t*)((char*)self + 8)
        : *(uint64_t**)((char*)self + 8);
    uint64_t* dst = data + start;
    if (!count) return;
    uint64_t n = count;
    do {
        if (dst) FUN_141b41d40(dst, src);
        dst++;
    } while (--n);
}
}   // namespace f4m_14002c090

// @f4 0x14002c110
namespace f4m_14002c110 {
// Two-part identifier.
struct EntryId
{
    EntryId* FUN_141b6efb0(uint32_t first, uint32_t second);  // sets both parts, returns this

    uint32_t unk00;
    uint32_t unk04;
};

// Database key: an identifier plus the type the entry is filed under.
struct EntryKey
{
    EntryKey()
    {
        id.unk00 = 0;
        id.unk04 = 0;
        type = 0;
    }
    explicit EntryKey(uint32_t entryType)
    {
        id.FUN_141b6efb0(0, 0);
        type = entryType;
    }

    EntryId  id;    // 00
    uint32_t type;  // 08
};

// Shared entry; the upper 20 bits of the word at 0C count references.
struct SharedEntry
{
    virtual ~SharedEntry();

    // Drops one reference and deletes the entry when none are left.
    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t      unk08;
    volatile long refCountAndFlags;  // 0C
};

struct EntryDatabase
{
    void FUN_141b71ed0(const EntryKey* start);                   // positions the cursor at start
    bool FUN_141b71f60(EntryKey* key, SharedEntry** entry);    // next entry, false at the end
    void FUN_141b715e0();                                        // releases the database
};

void FUN_141b71700(EntryDatabase** database);  // acquires the database

struct EntryCollector
{
    void FUN_14002ba10(EntryKey* key, SharedEntry** entry);
};

struct EntryTypeQuery
{
    uint32_t FUN_14002c110(uint32_t type, EntryCollector* collector);
};

// Hands every database entry of the given type to the collector; returns 1 when there were none, else 0.
uint32_t EntryTypeQuery::FUN_14002c110(uint32_t type, EntryCollector* collector)
{
    EntryKey key;
    SharedEntry* entry = 0;
    EntryDatabase* database;
    FUN_141b71700(&database);

    uint32_t none = 1;
    EntryKey start(type);
    database->FUN_141b71ed0(&start);
    while (database->FUN_141b71f60(&key, &entry) && key.type == type) {
        collector->FUN_14002ba10(&key, &entry);
        none = 0;
    }
    database->FUN_141b715e0();
    if (entry) {
        entry->DecRef();
    }
    return none;
}
}   // namespace f4m_14002c110

// @f4 0x14002c210
namespace f4m_14002c210 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_14002c210(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::FUN_14002c210(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c210

// @f4 0x14002c260
namespace f4m_14002c260 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14002c260(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c260

// @f4 0x14002c2b0
namespace f4m_14002c2b0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14002c2b0(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key, uint32_t start, BSTEventSinkAnimationDataSetupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c2b0

// @f4 0x14002c300
namespace f4m_14002c300 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14002c300(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c300

// @f4 0x14002c350
namespace f4m_14002c350 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14002c350(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key, uint32_t start, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c350

// @f4 0x14002c3a0
namespace f4m_14002c3a0 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14002c3a0(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14002c3a0

// @f4 0x14002c3f0
namespace f4m_14002c3f0 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSFixedString { const char* data; };

template<class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
};

struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x14002c3f0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool EventPredicate(const ImportantEventData&, const BSFixedString&);
template unsigned Find<ImportantEventData, EventPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ImportantEventData, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, EventPredicate&);
}   // namespace f4m_14002c3f0

// @f4 0x14002c460
namespace f4m_14002c460 {
struct PointerArray
{
    uint32_t capacity;
    union
    {
        uint64_t inlineItem;
        const uint64_t* heapItems;
    } storage;
    uint32_t size;
};

uint32_t FUN_14002c460(const PointerArray* array, const uint64_t* item, uint32_t index)
{
    const uint32_t size = array->size;
    uint32_t result = UINT32_MAX;

    for (; index < size && result == UINT32_MAX; ++index)
    {
        const uint64_t* items = (array->capacity & 0x80000000u)
            ? &array->storage.inlineItem
            : array->storage.heapItems;
        if (items[index] == *item)
            result = index;
    }

    return result;
}
}   // namespace f4m_14002c460

// @f4 0x14002c4c0
namespace f4m_14002c4c0 {
struct ProcedureEntry;

enum ProcedureVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct ProcedureVisitor
{
    virtual ~ProcedureVisitor();
    virtual ProcedureVisitResult Visit(ProcedureEntry* entry) = 0;
};

struct ProcedureEntries
{
    unsigned char* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    static const size_t entrySize = 0x28;

    unsigned char* At(uint32_t index) const
    {
        unsigned char* entry = 0;
        if (count)
            entry = entries + static_cast<size_t>(index) * entrySize;
        return entry;
    }
};

ProcedureVisitResult FUN_14002c4c0(const ProcedureEntries* procedures, ProcedureVisitor* visitor)
{
    unsigned char* current = procedures->At(0);
    unsigned char* end = procedures->At(procedures->count);
    ProcedureVisitResult result = ContinueTraversal;
    for (; current != end; current += ProcedureEntries::entrySize)
    {
        result = visitor->Visit(reinterpret_cast<ProcedureEntry*>(current));
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace f4m_14002c4c0

// @f4 0x14002c540
namespace f4m_14002c540 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_14002c540(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_14002c540

// @f4 0x14002c5c0
namespace f4m_14002c5c0 {
extern void* DAT_1458cec80;
extern unsigned char DAT_1458ced00[];

void* FUN_14002d460(unsigned char* source, void* object);

void FUN_14002c5c0(void* object)
{
    if (DAT_1458cec80 == NULL)
    {
        DAT_1458cec80 = FUN_14002d460(DAT_1458ced00, object);
    }
}
}   // namespace f4m_14002c5c0

// @f4 0x14002c5f0
namespace f4m_14002c5f0 {
extern unsigned char DAT_1458cec90[];
extern void* DAT_1458cec78;
void* FUN_14002d510(void*, void*);

void FUN_14002c5f0(void* first)
{
    if (DAT_1458cec78 == 0)
    {
        DAT_1458cec78 = FUN_14002d510(DAT_1458cec90, first);
    }
}
}   // namespace f4m_14002c5f0

// @f4 0x14002c620
namespace f4m_14002c620 {
extern unsigned char DAT_1458ced00[];
extern void* DAT_1458cec80;
void* FUN_14002d460(void*, void*);

void FUN_14002c620(void* apArg1)
{
    if (DAT_1458cec80 == 0)
    {
        DAT_1458cec80 = FUN_14002d460(DAT_1458ced00, apArg1);
    }
}
}   // namespace f4m_14002c620

// @f4 0x14002c650
namespace f4m_14002c650 {
extern unsigned char DAT_1458cec90[];
extern void* DAT_1458cec78;
void* FUN_14002d510(void*, void*);

void FUN_14002c650(void* apArg1)
{
    if (DAT_1458cec78 == 0)
    {
        DAT_1458cec78 = FUN_14002d510(DAT_1458cec90, apArg1);
    }
}
}   // namespace f4m_14002c650

// @f4 0x14002c680
namespace f4m_14002c680 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent>*, BSTEventSink<AnimationDataCleanupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataCleanupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataCleanupEvent* a, const BSTEventSinkAnimationDataCleanupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14002c680(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key, BSTEventSinkAnimationDataCleanupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c680

// @f4 0x14002c6e0
namespace f4m_14002c6e0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14002c6e0(BSTEventSinkAnimationDataCleanupEventPtrArray& array, BSTEventSinkAnimationDataCleanupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c6e0

// @f4 0x14002c740
namespace f4m_14002c740 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14002c740(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key, BSTEventSinkAnimationDataSetupEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c740

// @f4 0x14002c7a0
namespace f4m_14002c7a0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14002c7a0(BSTEventSinkAnimationDataSetupEventPtrArray& array, BSTEventSinkAnimationDataSetupEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c7a0

// @f4 0x14002c800
namespace f4m_14002c800 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_14002c800(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c800

// @f4 0x14002c860
namespace f4m_14002c860 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_14002c860(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& array, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14002c860

// @f4 0x14002c8c0
namespace f4m_14002c8c0 {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool FUN_14002c8c0(SmallPointerArray* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        void** entries = (array->capacityAndFlags & 0x80000000) ? array->localEntries : array->heapEntries;
        if (entries[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_14002c8c0

// @f4 0x14002c930
namespace f4m_14002c930 {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool FUN_14002c930(SmallPointerArray* array, void* const& item)
{
    int index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        void** entries = (array->capacityAndFlags & 0x80000000) ? array->localEntries : array->heapEntries;
        if (entries[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_14002c930

// @f4 0x14002c9a0
namespace f4m_14002c9a0 {
// Empties a scatter table: calls the given function on the key and value of every used entry, unlinks it and
// releases its key; when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* heap, int* state);                 // heap initialization
void FUN_141b0f2e0(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
void FUN_141b41e60(void* key);  // releases an entry's key

class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void FUN_14002c9a0(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::FUN_14002c9a0(DestroyFunction destroy, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                destroy(entry->key, entry->value);
                entry->next = 0;
                FUN_141b41e60(entry->key);
            }
            ++entry;
        }
        if (release)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14002c9a0

// @f4 0x14002ca60
namespace f4m_14002ca60 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_14002dd90(void*, void*, void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, int);

struct Elem {
    char pad[8];
    void* ptr;
    void* cb;
};

struct Self {
    uint32_t f0;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* elems;
};

static void log_release(void* p)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, 0);
}

void FUN_14002ca60(Self* self, void* ctx, bool release)
{
    Elem* e = self->elems;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->cb) {
                    FUN_14002dd90(ctx, e, e->ptr);
                    e->cb = nullptr;
                    FUN_141b41e60(e);
                }
                ++e;
            } while (n);
        }
        if (release) {
            log_release(self->elems);
            self->count = 0;
            self->elems = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_14002ca60

// @f4 0x14002cb40
namespace f4m_14002cb40 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_1458cec80;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_1458ced00[];

Singleton* FUN_14002d460(void* source, void* descriptor);
void* FUN_14002f160(void* object, void* context);

void* FUN_14002cb40(void* context)
{
    Singleton* singleton = DAT_1458cec80;
    if (singleton == NULL)
    {
        singleton = FUN_14002d460(DAT_1458ced00, &DAT_1458cec18->unknown010);
        DAT_1458cec80 = singleton;
    }
    return FUN_14002f160(&singleton->unknown010, context);
}
}   // namespace f4m_14002cb40

// @f4 0x14002cb90
namespace f4m_14002cb90 {
extern void* DAT_1458cec78;
extern char DAT_1458cec90[];
extern void* DAT_1458cec18;
extern "C" void* FUN_14002d510(void* p, void* q);
extern "C" void FUN_14002f310(void* p, void* q);

void FUN_14002cb90(void* arg)
{
    void* p = DAT_1458cec78;
    if (!p) {
        p = FUN_14002d510(DAT_1458cec90, (char*)DAT_1458cec18 + 0x10);
        DAT_1458cec78 = p;
    }
    FUN_14002f310((char*)p + 0x10, arg);
}
}   // namespace f4m_14002cb90

// @f4 0x14002cbe0
namespace f4m_14002cbe0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14002cbe0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14002cbe0* m_next;     // 10

	ScatterEntry_14002cbe0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14002cbe0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14002e7b0(ScatterEntry_14002cbe0* a_entry, ScatterEntry_14002cbe0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14002cbe0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14002cbe0* m_eolPtr;   // 10

	ScatterEntry_14002cbe0* FUN_14002eb40(ScatterEntry_14002cbe0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14002cbe0* Find(ScatterEntry_14002cbe0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14002cbe0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14002cbe0(ScatterEntry_14002cbe0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14002cbe0::FUN_14002cbe0(ScatterEntry_14002cbe0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14002cbe0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14002cbe0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14002cbe0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14002cbe0* freeEntry = FUN_14002eb40(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14002cbe0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14002e7b0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14002cbe0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14002cbe0), entry, sizeof(ScatterEntry_14002cbe0));
						prev->m_next = freeEntry;
						FUN_14002e7b0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14002cbe0

// @f4 0x14002cd50
namespace f4m_14002cd50 {
struct EarlyFormTableTag {};

template <class Key, class Value, class Tag>
struct BSTScatterTable {
    void Grow();

    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

typedef BSTScatterTable<unsigned long long, unsigned long long, EarlyFormTableTag> FormTable;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14002cbe0(FormTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14002cd50(FormTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14002cbe0(table, table->entries, keyHash, key, value, extra)) {
        table->Grow();
    }
}
}   // namespace f4m_14002cd50

// @f4 0x14002ce60
namespace f4m_14002ce60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14002ce60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14002ce60

// @f4 0x14002ce80
namespace f4m_14002ce80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14002ce80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14002ce80

// @f4 0x14002cea0
namespace f4m_14002cea0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14002cea0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14002cea0

// @f4 0x14002cfe0
namespace f4m_14002cfe0 {
void FUN_141b10d00(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

Object* FUN_14002cfe0(Object* object)
{
    object->unknown000 = 0x80000000;
    FUN_141b10d00(&object->unknown010);
    return object;
}
}   // namespace f4m_14002cfe0
