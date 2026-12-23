// src/f4staging/f4blk_1403e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1403e5020
namespace f4m_1403e5020 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1403e5020(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403e5020

// @f4 0x1403e5070
namespace f4m_1403e5070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403e5070(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403e5070

// @f4 0x1403e5110
namespace f4m_1403e5110 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403e5110(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403e5110

// @f4 0x1403e5130
namespace f4m_1403e5130 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1403e5130(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403e5130

// @f4 0x1403e51c0
namespace f4m_1403e51c0 {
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

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_1403e51c0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403e51c0

// @f4 0x1403e5210
namespace f4m_1403e5210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403e5210(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403e5210

// @f4 0x1403e5360
namespace f4m_1403e5360 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_1403e5360 {
    void* dispatch;
    uint64_t unk08[4];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_1403e5360 {
    ReferencedObject_1403e5360* object;

    explicit ObjectPointer_1403e5360(ReferencedObject_1403e5360* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_1403e5360 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_1403e5360(ObjectPointerArray_1403e5360* array, ReferencedObject_1403e5360* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_1403e5360));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_1403e5360*>(array->data) + index) ObjectPointer_1403e5360(object);
    return index;
}
}   // namespace f4m_1403e5360

// @f4 0x1403e53d0
namespace f4m_1403e53d0 {
// One entry: a key and its value.
struct KeyedEntry
{
    uint32_t key;
    uint32_t value;
};

// BSTArray<KeyedEntry> laid out as allocator then count.
struct KeyedEntryArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10

    // Index of the entry with the same key, or -1.
    uint32_t Find(const KeyedEntry& entry) const
    {
        uint32_t index = (uint32_t)-1;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<KeyedEntry*>(allocator.data)[i].key == entry.key)
                index = i;
        }
        return index;
    }

    // Appends a copy of the entry; returns its index, or -1 when the array cannot grow.
    uint32_t Append(const KeyedEntry& entry)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(KeyedEntry));
        if (index != (uint32_t)-1)
        {
            KeyedEntry* slot = static_cast<KeyedEntry*>(allocator.data) + index;
            if (slot)
            {
                slot->key = entry.key;
                slot->value = entry.value;
            }
        }
        return index;
    }

    uint32_t FUN_1403e53d0(const KeyedEntry& entry);
};

// Returns the index of the entry with the same key, appending a copy when there is none (-1 on failure).
uint32_t KeyedEntryArray::FUN_1403e53d0(const KeyedEntry& entry)
{
    uint32_t index = Find(entry);
    if (index == (uint32_t)-1)
    {
        index = Append(entry);
    }
    return index;
}
}   // namespace f4m_1403e53d0

// @f4 0x1403e5470
namespace f4m_1403e5470 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403e5470: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403e5470(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403e5470

// @f4 0x1403e5490
namespace f4m_1403e5490 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1403e5490(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403e5490

// @f4 0x1403e54b0
namespace f4m_1403e54b0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1403e54b0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1403e54b0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1403e54b0

// @f4 0x1403e54d0
namespace f4m_1403e54d0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1403e54d0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403e54d0

// @f4 0x1403e5510
namespace f4m_1403e5510 {
struct ScatterTableEntry1403e5510
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1403e5510* next;
};

struct ScatterTable1403e5510
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1403e5510* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1403e5510(ScatterTable1403e5510* table, ScatterTableEntry1403e5510* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1403e5510* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1403e5510* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1403e5510* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403e5510

// @f4 0x1403e55e0
namespace f4m_1403e55e0 {
struct ScatterTableEntry1403e55e0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry1403e55e0* next;
};

struct ScatterTable1403e55e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1403e55e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1403e55e0(ScatterTable1403e55e0* table, ScatterTableEntry1403e55e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1403e55e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1403e55e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1403e55e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1403e55e0

// @f4 0x1403e5710
namespace f4m_1403e5710 {
struct Entry_1403e5710
{
    uint32_t id;                // 0x00
    uint32_t value;             // 0x04
};

struct EntryArray_1403e5710
{
    Entry_1403e5710* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10
};

// Returns the index (from start on) of the entry with the given id, or -1.
int FUN_1403e5710(EntryArray_1403e5710* array, const uint32_t* id, uint32_t start)
{
    int index = -1;
    uint32_t count = array->size;
    for (uint32_t i = start; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i].id == *id)
            index = i;
    }
    return index;
}
}   // namespace f4m_1403e5710

// @f4 0x1403e5760
namespace f4m_1403e5760 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1403e5760

// @f4 0x1403e57b0
namespace f4m_1403e57b0 {
namespace {
class QueuedNodeAttaches;
}

class NiNode;
template <class T>
class NiPointer {
    T* ptr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
typedef NiPointer<NiNode> NodePointer;
typedef bool AttachmentPredicate(const Attachment&, const NodePointer&);

// src: PC_PDB_2019 0x1403e57b0
template <>
unsigned Find<Attachment, AttachmentPredicate, BSTArrayHeapAllocator, NodePointer>(
    const BSTArray<Attachment, BSTArrayHeapAllocator>& arArray, const NodePointer& arValue,
    unsigned aiStartIndex, AttachmentPredicate& arFunctor)
{
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const Attachment*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1403e57b0

// @f4 0x1403e5820
namespace f4m_1403e5820 {
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord records[128];
    QueuePage* next;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}

    void Advance()
    {
        ++record;
        if (record >= page->records + 128)
        {
            page = page->next;
            if (page)
            {
                record = page->records;
            }
        }
    }

    bool operator!=(const QueueIterator& other) const
    {
        return record != other.record;
    }
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;

    QueueIterator End() const
    {
        QueueRecord* finish = writeCursor;
        if (lastPage && finish >= lastPage->records + 128 && lastPage->next)
        {
            finish = lastPage->next->records;
        }
        return QueueIterator(finish);
    }

    QueueIterator Begin() const
    {
        return readCursor == writeCursor
            ? End()
            : QueueIterator(readCursor, firstPage);
    }
};

typedef bool (*QueuePredicate)(const QueueRecord* record, void* context);

int32_t FUN_1403e5820(const PagedQueue* queue, void* context, QueuePredicate predicate)
{
    int32_t index = 0;
    QueueIterator current = queue->Begin();
    const QueueIterator end = queue->End();
    for (; current != end; ++index, current.Advance())
    {
        if (predicate(current.record, context))
        {
            return index;
        }
    }
    return -1;
}
}   // namespace f4m_1403e5820

// @f4 0x1403e5920
namespace f4m_1403e5920 {
// src: reasoned partial layouts for the graph state accessed by the visitor
struct AnimationGraphRuntimeState {
    std::aligned_storage<0x190, 8>::type graphData;
    bool hasUserControlledClip;
};

class BShkbAnimationGraph {
public:
    std::aligned_storage<0x370, 8>::type graphData;
    AnimationGraphRuntimeState* runtimeState;
};

extern const char* const* FUN_1416269a0(BShkbAnimationGraph* graph) throw(); // Q14: The graph getter performs no throwing work.
extern const char* DAT_145b02e50;

// src: PC_PDB_2019 (manager layout and graph functor)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<BShkbAnimationGraph*, 1> {
public:
    uint32_t capacityAndFlags;
    union {
        BShkbAnimationGraph* inlineGraph;
        BShkbAnimationGraph** heapGraphs;
    };
    uint32_t size;

    BShkbAnimationGraph*& operator[](uint32_t index)
    {
        const uint32_t inlineStorageFlag = 0x80000000;
        return (capacityAndFlags & inlineStorageFlag ? &inlineGraph : heapGraphs)[index];
    }
};

class BSAnimationGraphChannel;
struct BSAnimationGraphEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSIntrusiveRefCounted {
    uint32_t refCount;
};

struct BSAnimationGraphVariableCache {
    std::aligned_storage<0x40, 8>::type variables;
};

struct BSAnimationGraphEventQueueEntry {
    const char* eventName;
    const char* eventPayload;
};

namespace BSContainer {
    // src: reasoned iteration results
    enum ForEachResult {
        kStop,
        kContinue
    };
}

namespace {
    // src: PC_PDB_2019 (functor name)
    struct FindUserControlledClipGenerator {
        bool found;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph& graph)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            AnimationGraphRuntimeState* state = graph.runtimeState;
            const bool hasUserControlledClip = state && state->hasUserControlledClip;
            if (hasUserControlledClip) {
                found = hasUserControlledClip;
                result = BSContainer::kStop;
            }
            return result;
        }
    };
}

namespace AnimationSystemUtils {
    template <class Functor>
    struct VisithkbGraphFunctor {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(BShkbAnimationGraph* const& graph) const
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            if (graph && *FUN_1416269a0(graph) == DAT_145b02e50) {
                result = rFunctor(*graph);
            }
            return result;
        }
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

private:
    BSTArray<BSAnimationGraphChannel*> spBoundChannelA;
    BSTArray<BSAnimationGraphChannel*> spBumpedChannelA;
    BSTSmallArray<BShkbAnimationGraph*, 1> spGraphA;
    BSTArray<BSAnimationGraphManager*> spSubManagersA;
    BSTArray<BSAnimationGraphEventQueueEntry> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 (scope for the thread's allocation context)
class AutoMemContext {
    uint32_t previousContext;

public:
    explicit AutoMemContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore() const
    {
        DAT_146a8c9c0 = previousContext;
    }
};

// src: PC_PDB_2019 0x1403e5920
template <>
void BSAnimationGraphManager::ForEachAnimationGraph(
    AnimationSystemUtils::VisithkbGraphFunctor<FindUserControlledClipGenerator>& arFunctor)
{
    // src: reasoned allocation context for animation graph traversal
    const uint32_t animationGraphContext = 0x73;
    // Q14: Save the context in the constructor and restore it after the lock scope.
    const AutoMemContext context(animationGraphContext);
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);

        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (uint32_t index = 0; index < spGraphA.size; ++index) {
            if (result != BSContainer::kContinue) {
                break;
            }

            result = arFunctor(spGraphA[index]);
        }
    }
    context.Restore();
}
}   // namespace f4m_1403e5920

// @f4 0x1403e5a50
namespace f4m_1403e5a50 {
// One bucket-chain entry: key (handle bits + tag), value, and the next entry.
// src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int handleBits; // Key.First.iBits
    unsigned int keyTag;     // Key.Second
    unsigned int value;      // Value
    unsigned int reserved;   // aligns next to its natural boundary
    ScatterEntry* next;      // pNext
};

// Per-table kernel state. src: PDB 1.10.155
struct ScatterKernel
{
    unsigned int reserved0;
    unsigned int uiSize; // number of buckets, a power of two
    unsigned int reserved1;
    unsigned int reserved2;
    ScatterEntry* terminator; // pTerminator
};

// Finds a key in a scatter-table bucket chain and returns its value.
bool FUN_1403e5a50(ScatterKernel* table, const ScatterEntry* buckets,
                   unsigned int hashValue, const ScatterEntry* key,
                   unsigned int* outValue)
{
    const ScatterEntry* found = nullptr;
    if (buckets != nullptr)
    {
        const ScatterEntry* entry =
            &buckets[hashValue & (table->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            while (entry->handleBits != key->handleBits ||
                   entry->keyTag != key->keyTag)
            {
                entry = entry->next;
                if (entry == nullptr || entry == table->terminator)
                    goto finish;
            }
            found = entry;
        }
    }
finish:
    bool result = found != nullptr;
    if (result)
        *outValue = found->value;
    return result;
}
}   // namespace f4m_1403e5a50

// @f4 0x1403e5b50
namespace f4m_1403e5b50 {
struct SubMap_1403e5b50 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1403e5b50* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1403e5b50* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1403e5ac0(SubMap_1403e5b50* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1403e5b50() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1403e5b50 {
    void* lock;
    AutoWriteLock_1403e5b50(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1403e5b50() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1403e5b50 {
    uint32_t prev;
    AutoTag_1403e5b50(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_1403e5b50() { DAT_146a8c9c0 = prev; }
};

struct Handler_1403e5b50 {
    uint64_t unk00[4];
    SubMap_1403e5b50* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1403e5b50::Dispatch(void* a2, void* a3) {
    AutoTag_1403e5b50 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1403e5b50(), sizeof(SubMap_1403e5b50), 0, false);
        SubMap_1403e5b50* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1403e5b50 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1403e5b50(), created, false);
        }
    }
    FUN_1403e5ac0(subMap, a2, a3);
}
}   // namespace f4m_1403e5b50

// @f4 0x1403e5ca0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403e5ca0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1403e5ca0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403e5ca0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403e5d60
namespace f4m_1403e5d60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct MapKey {
    __forceinline MapKey(const MapKey& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct MapEntry {
    MapKey key;
    uint32_t value;
    uint32_t unk0c;
    MapEntry* next;
};

struct MapVisitor;
void FUN_1403e4bb0(MapVisitor* visitor, MapKey* key, uint32_t value);

struct KeyMap {
    void FUN_1403e5d60(MapVisitor* visitor, bool release);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x10];
    MapEntry* entries;
};

// Reports and clears every used entry, optionally freeing the table.
void KeyMap::FUN_1403e5d60(MapVisitor* visitor, bool release) {
    MapEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                MapKey key = entry->key;
                FUN_1403e4bb0(visitor, &key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            MapEntry* block = entries;
            GetMemoryManager()->Deallocate(block, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1403e5d60

// @f4 0x1403e5e30
namespace f4m_1403e5e30 {
// An animated reference stored in a loaded cell; its handle bits identify the object.  // src: PDB 1.10.155
struct AnimatedRefObject
{
    uint32_t handleBits;
    uint32_t reserved;
};

// Array of animated references held by a loaded cell.  // src: PDB 1.10.155
struct AnimatedRefArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// RemoveFirstEqual<LOADED_CELL_DATA::AnimatedRefObject, ArrayEqualFunctor<...>, BSTArrayHeapAllocator, ...>  // src: PDB 1.10.155
bool RemoveFirstEqual(AnimatedRefArray* arArray, const AnimatedRefObject* arValue, const void* arFunctor)
{
    uint32_t iSize = arArray->size;
    uint32_t iFound = 0xFFFFFFFFu;
    uint32_t i = 0;
    if (iSize != 0) {
        do {
            if (iFound != 0xFFFFFFFFu)
                break;
            if (((const AnimatedRefObject*)arArray->data)[i].handleBits == arValue->handleBits)
                iFound = i;
            ++i;
        } while (i < iSize);
        if (iFound != 0xFFFFFFFFu) {
            if (iSize == 1) {
                if (arArray->data != nullptr)
                    arArray->size = 0;
            } else {
                arArray->MoveItems(arArray->data, iFound, iFound + 1, iSize - iFound - 1, 8);
                --arArray->size;
            }
        }
    }
    return iFound != 0xFFFFFFFFu;
}
}   // namespace f4m_1403e5e30

// @f4 0x1403e5ed0
namespace f4m_1403e5ed0 {
struct KeyEntry_1403e5ed0 {
    uint32_t unk00;                  
    uint32_t unk04;                  
};

struct KeyList_1403e5ed0 {
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

bool FUN_1403e5ed0(KeyList_1403e5ed0* list, uint32_t* value)
{
    uint32_t count = list->base.size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<KeyEntry_1403e5ed0*>(list->allocator.data)[i].unk00 == *value)
            index = i;
    }

    if (index != ~0u) {
        if (list->base.size == 1) {
            if (list->allocator.data != 0)
                list->base.size = 0;
        } else {
            list->base.MoveItems(list->allocator.data, index, index + 1,
                                 list->base.size - index - 1, sizeof(KeyEntry_1403e5ed0));
            --list->base.size;
        }
    }

    return index != ~0u;
}
}   // namespace f4m_1403e5ed0

// @f4 0x1403e5f70
namespace f4m_1403e5f70 {
// FUN_1403e5f70: removes the given value from an array of 32-bit values and says whether it was there: the first
// equal element is found, and the elements after it move down one place (an array of one element is just emptied).
// The array uses include/ BSTArray.h; the owning struct is a private stand-in in own words.

struct ValueArray
{
    bool FUN_1403e5f70(const uint32_t& value);

    uint32_t Find(const uint32_t& value) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<uint32_t*>(allocator.data)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(uint32_t));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool ValueArray::FUN_1403e5f70(const uint32_t& value)
{
    uint32_t index = Find(value);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1403e5f70
