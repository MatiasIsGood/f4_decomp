// src/f4staging/f4blk_1416a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a7400
namespace f4m_1416a7400 {
// FUN_1416a7400 - AnimationFileManagerSingleton::DeactivateDynamicClipImpl  // src: PDB 1.10.155

class hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbGenerator {
public:
    unsigned char unknownFields[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbContext {
public:
    hkbGenerator* generator;
    hkbBehaviorGraph* behaviorGraph;
};

class BShkbAnimationGraph {};

namespace BShkbAnimationGraphHelpers {
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& context);
}

void FUN_1416a75d0(BShkbAnimationGraph* graph, hkbNode* node);

extern "C" int DAT_145b02f48;

void FUN_1416a7400(void* self, const hkbContext& context, const hkbNode* node)
{
    if (!DAT_145b02f48)
        return;

    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(context);

    hkbBehaviorGraph* behaviorGraph;
    if (context.behaviorGraph)
        behaviorGraph = context.behaviorGraph;
    else
        behaviorGraph = context.generator->behaviorGraph;

    hkbNode* templateNode = behaviorGraph->getNodeTemplate(node);
    FUN_1416a75d0(graph, templateNode);
}
}   // namespace f4m_1416a7400

// @f4 0x1416a7470
namespace f4m_1416a7470 {
// src: reasoned layout: the 1-byte result the slot returns (a class, so it comes back through the caller's buffer)
struct AnimationFileReady {
    bool ready;

    AnimationFileReady(bool value) : ready(value) {}
};

// src: reasoned layout from this function: a loaded-file record, its load state in bits 28-30 of +0xC
struct AnimationFileRecord {
    uint8_t unk00[0xC];
    uint32_t flags;  // 0C load state in bits 28-30
};

// src: reasoned layout: one 0x28-byte slot of the animation-file table, its record at +8
struct AnimationFileSlot {
    void* unk00;
    AnimationFileRecord* record;  // 08
    void* unk10;
    void* unk18;
    void* unk20;
};

extern AnimationFileSlot* DAT_145b02f38;  // the animation-file table

// src: reasoned layout from this function: the requesting object, a tagged pointer at +0x90 (low bit is a flag)
struct AnimationFileRequester {
    uint8_t unk00[0x90];
    uintptr_t taggedOwner;  // 90
};

void* FUN_141627da0(void* name);                          // the lookup key for a file name
unsigned int FUN_1416a76a0(void* key, uintptr_t owner);  // the file's table index, or ~0 when it has none

// src: RTTI (.?AVAnimationFileManagerSingleton@@); only this slot is used here
class AnimationFileManagerView {
public:
    AnimationFileReady FUN_1416a7470(void* name, AnimationFileRequester* requester);
};

// src: RTTI (slot 4 of AnimationFileManagerSingleton's vtable); the function's name is not known. Reports a file as
// ready when it has no table slot, or when its record's load state is 3 or 4.
AnimationFileReady AnimationFileManagerView::FUN_1416a7470(void* name, AnimationFileRequester* requester)
{
    uintptr_t owner = requester->taggedOwner & ~(uintptr_t)1;
    unsigned int index = FUN_1416a76a0(FUN_141627da0(name), owner);
    bool ready = true;
    if (index != 0xFFFFFFFF) {
        AnimationFileRecord* record = DAT_145b02f38[index].record;
        uint32_t state;
        ready = record && ((state = record->flags & 0x70000000) == 0x30000000 || state == 0x40000000);
    }
    return AnimationFileReady(ready);
}
}   // namespace f4m_1416a7470

// @f4 0x1416a7500
namespace f4m_1416a7500 {
void FUN_141b41d70(void* dest, const void* source); // copies a name string

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1416a7500
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// src: reasoned
struct Entry_1416a7500
{
    Entry_1416a7500(const void* a, const void* b, NiRefObject_1416a7500* const* object);

    uint8_t                nameA[8]; // 0x00
    uint8_t                nameB[8]; // 0x08
    NiRefObject_1416a7500* object;   // 0x10
    bool                   done;     // 0x18
};

// Constructor.
Entry_1416a7500::Entry_1416a7500(const void* a, const void* b, NiRefObject_1416a7500* const* o)
{
    FUN_141b41d70(nameA, a);
    FUN_141b41d70(nameB, b);
    object = *o;
    if (*o)
        _InterlockedIncrement(&(*o)->refCount);
    done = false;
}
}   // namespace f4m_1416a7500

// @f4 0x1416a7560
namespace f4m_1416a7560 {
uint64_t FUN_141b42170(uint64_t);
uint64_t FUN_1416a66f0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1459db6a8;

uint32_t FUN_1416a7560(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b42170((arg1 + 8));
    if (static_cast<uint32_t>(callResult1) == 0) {
        return 0;
    }
    const uint64_t callResult2 = FUN_141b42170(arg1);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return 0;
    }
    const uint64_t value3 = DAT_1459db6a8;
    const uint64_t callResult3 = FUN_1416a66f0(value3, arg1, arg2, arg1 + 0x8, arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(callResult3);
    return 0;
}
}   // namespace f4m_1416a7560

// @f4 0x1416a75d0
namespace f4m_1416a75d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1416a75d0
{
    explicit ScopedMemoryContext_1416a75d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1416a75d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Entry_1416a75d0
{
    char pad00[0x18];
    uint64_t key;       // 0x18
    void* owner;        // 0x20
};

struct ReadWriteLock_1416a75d0;

extern Entry_1416a75d0* DAT_145b02f38;      // entries
extern uint32_t DAT_145b02f48;              // entry count
extern ReadWriteLock_1416a75d0 DAT_145b02f50;

void FUN_141b10930(ReadWriteLock_1416a75d0* lock) throw();     // lock for write
void FUN_141b10bf0(ReadWriteLock_1416a75d0* lock) throw();     // unlock write

bool FUN_1416a75d0(void* owner, uint64_t key)
{
    ScopedMemoryContext_1416a75d0 context(0x73);
    FUN_141b10930(&DAT_145b02f50);
    bool found = false;
    for (uint32_t i = 0; !found && i < DAT_145b02f48; ++i)
    {
        Entry_1416a75d0& entry = DAT_145b02f38[i];
        if (entry.owner == owner && entry.key == key)
        {
            entry.key = 0xffffffff;
            found = true;
        }
    }
    FUN_141b10bf0(&DAT_145b02f50);
    return found;
}
}   // namespace f4m_1416a75d0

// @f4 0x1416a7770
namespace f4m_1416a7770 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct BSTSetKeyValuePolicy {
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t uiPad00;
    Entry* pEntries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef Hash hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type Entry;

    bool Contains(const key_type& key) const
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        Entry* entry = allocator.pEntries ? &allocator.pEntries[hash & (uiSize - 1)] : 0;
        if (!entry || !entry->next) {
            return false;
        }
        do {
            if (entry->key == key) {
                return true;
            }
            entry = entry->next;
            if (!entry) {
                return false;
            }
        } while (entry != pTerminator);
        return false;
    }

    __forceinline void Insert(const key_type& key)
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        while (!allocator.pEntries || !SetAt(allocator.pEntries, hash, key)) {
            Rehash();
        }
    }

private:
    static void Construct(Entry* entry, const key_type& key, Entry* next)
    {
        entry->key = key;
        entry->next = next;
    }

    __forceinline bool SetAt(Entry* table, uint32_t hash, const key_type& key)
    {
        const uint32_t mask = uiSize - 1;
        Entry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        } while (current != pTerminator);
        const uint32_t freeCount = uiFree;
        if (!freeCount) {
            return false;
        }
        Entry* freeEntry = 0;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            Entry* candidate = &table[uiLastFree];
            if (!candidate->next) {
                freeEntry = candidate;
            }
        } while (!freeEntry);
        uiFree = freeCount - 1;
        Entry* home = &table[typename Traits::hash_policy()(entry->key) & (uiSize - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            previous->next = freeEntry;
            entry->next = pTerminator;
            entry->key = key;
        }
        return true;
    }

    void Rehash();

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    typename Traits::allocator_type allocator;
};

typedef BSTScatterTableTraits<uint64_t, uint64_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, uint64_t, BSTSetKeyValuePolicy> >, 8>
    GraphSetTraits;

struct GraphSet {
    uint64_t uiPad00;
    BSTScatterTableBase<GraphSetTraits> kTable;
};

struct ResourceEntry {
    char pad00[0xc];
    uint32_t uiCtrl;

    uint32_t GetState() const { return uiCtrl & 0x70000000; }
    bool IsDone() const
    {
        switch (GetState()) {
        case 0x30000000:
        case 0x40000000:
            return true;
        default:
            return false;
        }
    }
};

struct LoadingIdleAnimData {
    const char* kIdle;
    const char* kGraphProject;
    ResourceEntry* pHandle;
    uint64_t pGraph;
    void* pManager;
};

uint32_t InsertHeapArrayValueOfSize28(unsigned char* array, const void* value);


// src: PC_PDB_2019 0x1416a7770

struct GraphBox { volatile uint64_t value; };

static bool IsEntryStateDone(uint32_t uiCtrl)
{
    switch (uiCtrl & 0x70000000) {
    case 0x30000000:
    case 0x40000000:
        return true;
    default:
        return false;
    }
}

struct LoadedIdleCollector {
    BSContainer::ForEachResult FUN_1416a7770(const LoadingIdleAnimData& it, bool& arRemove);

    __forceinline bool QDoneAndMissing(uint32_t uiCtrl, uint64_t uiGraph) const
    {
        return IsEntryStateDone(uiCtrl) && !pGraphs->kTable.Contains(uiGraph);
    }

    GraphSet* pGraphs;
    unsigned char* pIdles;
};

BSContainer::ForEachResult LoadedIdleCollector::FUN_1416a7770(const LoadingIdleAnimData& it, bool& arRemove)
{
    const ResourceEntry* pHandle = it.pHandle;
    uint64_t uianimGraph = it.pGraph;
    GraphBox kBox;
    kBox.value = uianimGraph;
    uint32_t uiState;
    arRemove = pHandle
        && (uiState = pHandle->uiCtrl, uianimGraph = kBox.value, QDoneAndMissing(uiState, uianimGraph));
    if (arRemove) {
        pGraphs->kTable.Insert(uianimGraph);
        InsertHeapArrayValueOfSize28(pIdles, &it);
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1416a7770

// @f4 0x1416a7c40
namespace f4m_1416a7c40 {
struct LinkEntry {
    uint64_t unk00;
    uint64_t owner;
    uint64_t link;
    void* data;
    uint64_t unk20;
};

void FUN_1416a7a30(uint64_t* owner, uint64_t* link, void* data);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }
    T* operator->() const { return position; }

    T* position;
};

struct LinkEntryArray {
    LinkEntry* entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<LinkEntry> begin() { return ArrayIterator<LinkEntry>(!size ? 0 : entries); }
    ArrayIterator<LinkEntry> end() { return ArrayIterator<LinkEntry>(!size ? 0 : entries + size); }
};

// Refreshes every entry's link.
void FUN_1416a7c40(LinkEntryArray* array) {
    for (ArrayIterator<LinkEntry> it = array->begin(), end = array->end(); it != end; ++it) {
        FUN_1416a7a30(&it->owner, &it->link, it->data);
    }
}
}   // namespace f4m_1416a7c40

// @f4 0x1416a7ca0
namespace f4m_1416a7ca0 {
uint64_t FUN_1416a9a50(uint64_t, uint64_t);

uint32_t FUN_1416a7ca0(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint8_t localState2;
    localState1.value1 = arg1;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    localState2 = 0;
    localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
    FUN_1416a9a50(value2, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value6 = localState2;
    return static_cast<uint32_t>(value6);
}
}   // namespace f4m_1416a7ca0

// @f4 0x1416a7d00
namespace f4m_1416a7d00 {
uint64_t FUN_1416216e0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_1416a7d00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value3 != value2) {
        return value1;
    }
    const uint64_t callResult1 = FUN_1416216e0(value2, value1, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1416a7d00

// @f4 0x1416a7df0
namespace f4m_1416a7df0 {
// src: PC_PDB_2019 (class names)
class hkbNode;
class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

// src: PC_PDB_2019 (class and member names, bound in the shared symbol map)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile int iWriterThread;
    volatile int iLock;
};

// An idle animation loaded for the behaviour graphs: its handle, binding and template node.  Reasoned layout.
struct LoadedIdleAnimData {
    void* pHandle;
    unsigned int uiRefCount;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;   // +0x10
    const hkbNode* pTemplate;                                          // +0x18
    unsigned int uiFlags;                                              // +0x20
};

// BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA
struct LoadedIdleAnimDataArray {
    LoadedIdleAnimData& operator[](unsigned int auiIndex) { return static_cast<LoadedIdleAnimData*>(allocator.data)[auiIndex]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern LoadedIdleAnimDataArray DAT_145b02f38;
extern BSReadWriteLock DAT_145b02f50;

// src: PC_PDB_2019 0x1416a7df0
bool AttachBindingAndTemplate(unsigned int auiIndex, const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                              const hkbNode& arTemplate)
{
    bool bAttached = false;
    DAT_145b02f50.LockForRead();
    if (auiIndex < DAT_145b02f38.base.size) {
        DAT_145b02f38[auiIndex].spBindingWithTriggers = arspBindingWithTriggers;
        DAT_145b02f38[auiIndex].pTemplate = &arTemplate;
        bAttached = true;
    }
    DAT_145b02f50.UnlockRead();
    return bAttached;
}
}   // namespace f4m_1416a7df0
