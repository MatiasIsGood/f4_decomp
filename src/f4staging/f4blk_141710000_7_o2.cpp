// src/f4staging/f4blk_141710000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>

// @f4 0x1417171b0
namespace f4m_1417171b0 {
// FUN_1417171b0: hands out the next 8-byte slot from a chain of 2 KB blocks, taking a block
// from the free list (or allocating one) and linking it in when the current block is full.

struct SlotBlock
{
    char slots[0x800];
    SlotBlock* next;
};

struct SlotPool;

SlotBlock* FUN_141b13790(SlotPool* a_pool, unsigned int a_size);

struct SlotPool
{
    void* FUN_1417171b0();

    void* unk00;
    SlotBlock** tailLink;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    char* cursor;
    SlotBlock* first;
    unsigned int count;
};

void* SlotPool::FUN_1417171b0()
{
    SlotBlock* block = current;
    if (!block || cursor == block->slots + 0x800) {
        SlotBlock* fresh = freeBlocks;
        if (fresh) {
            freeBlocks = fresh->next;
        } else {
            fresh = FUN_141b13790(this, 0x808);
        }
        if (fresh) {
            SlotBlock** link = &fresh->next;
            *link = 0;
            *tailLink = fresh;
            tailLink = link;
        }
        current = fresh;
        cursor = fresh->slots;
        if (!first) {
            first = fresh;
        }
    }
    ++count;
    char* slot = cursor;
    cursor = slot + 8;
    return slot;
}
}   // namespace f4m_1417171b0

// @f4 0x141717270
namespace f4m_141717270 {
// Queues the files a sub-behavior graph needs: its speed, stance and clip data, its behavior file and every
// extra behavior file registered for the subgraph, then queues the load itself.

// A reference-counted engine string.  src: modding community
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;  // 00
};

// The engine's dynamic array.  src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A file being loaded in the background.  src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual ~QueuedFile();

    // src: PC_PDB_2019 0x141ca7d50
    void QueueMe();
};

namespace BShkbHkxDB {

// The behavior files queued for one graph.  src: PC_PDB_2019 (class name)
class QueuedHandles : public QueuedFile {
public:
    // src: PC_PDB_2019 0x1414a7990
    bool AddhkxRequestExtensionFixed(const char* name);
};

}  // namespace BShkbHkxDB

// Identifies one sub-behavior graph.  src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t unk00;
};

namespace AnimationSpeedInformationSingleton {
// src: PC_PDB_2019 0x14164af30
bool QueueSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

namespace AnimationStanceDataSingleton {
// src: PC_PDB_2019 0x1416ab5f0
bool QueueStanceDataForSubgraph(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
}

// src: PC_PDB_2019 (class name)
class AnimationClipDataSingleton {
public:
    // src: PC_PDB_2019 0x14160ee10
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier& subgraph, BShkbHkxDB::QueuedHandles& handles);
};

extern AnimationClipDataSingleton* DAT_1458d0770;

// The extra behavior files registered for a subgraph.
BSTArray<BSFixedString, BSTArrayHeapAllocator>* FUN_1416e8810(const SubgraphIdentifier& subgraph);

// src: PC_PDB_2019 (class name)
class BSSubBehaviorGraphSingletonData {
private:
    virtual void Run();

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    BShkbHkxDB::QueuedHandles* handles;                         // 158  src: reasoned name
    BSTArray<BSFixedString, BSTArrayHeapAllocator> behaviorFiles;  // 160  src: reasoned name
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    SubgraphIdentifier subgraph;                                 // 198  src: reasoned name
    uint32_t unk1A0;
    bool hasExtraFiles;                                          // 1A4  src: reasoned name
};

// src: PC_PDB_2019 0x141717270
void BSSubBehaviorGraphSingletonData::Run()
{
    AnimationSpeedInformationSingleton::QueueSpeedInformationForSubgraph(subgraph, *handles);
    AnimationStanceDataSingleton::QueueStanceDataForSubgraph(subgraph, *handles);
    DAT_1458d0770->QueueSubgraphAndOffsetData(subgraph, *handles);
    if (behaviorFiles.size != 0) {
        handles->AddhkxRequestExtensionFixed(behaviorFiles[0].QString());
    }
    BSTArray<BSFixedString, BSTArrayHeapAllocator>* extraFiles = FUN_1416e8810(subgraph);
    BSFixedString* file = extraFiles->begin();
    BSFixedString* last = extraFiles->end();
    for (; file != last; ++file) {
        if (handles) {
            handles->AddhkxRequestExtensionFixed(file->QString());
        }
        hasExtraFiles = true;
    }
    if (handles) {
        handles->QueueMe();
    }
}
}   // namespace f4m_141717270

// @f4 0x141717390
namespace f4m_141717390 {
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

extern ScatterEntry* FUN_141715b20(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141717390(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141715b20(table, entries);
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
}   // namespace f4m_141717390

// @f4 0x1417174e0
namespace f4m_1417174e0 {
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

extern ScatterEntry* FUN_141715b80(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1417174e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141715b80(table, entries);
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
}   // namespace f4m_1417174e0

// @f4 0x141717630
namespace f4m_141717630 {
struct HashMap_141717630
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141712540(HashMap_141717630* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141716bb0(HashMap_141717630* map);

void FUN_141717630(HashMap_141717630* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141712540(map, map->entries, keyHash, key, value, &result))
        FUN_141716bb0(map);
}
}   // namespace f4m_141717630

// @f4 0x1417176c0
namespace f4m_1417176c0 {
struct HashMap_1417176c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141712710(HashMap_1417176c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141716cc0(HashMap_1417176c0* map);

void FUN_1417176c0(HashMap_1417176c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141712710(map, map->entries, keyHash, key, value, &result))
        FUN_141716cc0(map);
}
}   // namespace f4m_1417176c0

// @f4 0x141717820
namespace f4m_141717820 {
// The engine's thread-local guard word used during initialisation.
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// Runs the guarded initialisation step.  src: reasoned name
extern "C" void FUN_14171ab00();

// Builds the shared object.  src: reasoned name
extern "C" void* FUN_141718a60(void* descriptor);

// The lazily created shared object.
// src: shared symbol map
extern "C" void* DAT_145b05780;

// The descriptor handed to the builder.
// src: shared symbol map
extern "C" char DAT_145b05800[];

// Creates the shared object once, under the thread-local guard.
// src: reasoned name
void SharedObject_EnsureCreated()
{
    struct TlsState { uint32_t saved; };
    TlsState state;
    state.saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x73;

    FUN_14171ab00();

    if (DAT_145b05780 == NULL)
        DAT_145b05780 = FUN_141718a60(DAT_145b05800);

    DAT_146a8c9c0 = state.saved;
}
}   // namespace f4m_141717820

// @f4 0x141717930
namespace f4m_141717930 {
// Hands the argument to the manager in DAT_145b05778 (FUN_14171a450), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141717930
{
    MemoryContextScope141717930(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope141717930() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Manager141717930;
extern Manager141717930* DAT_145b05778;
void FUN_14171a450(Manager141717930* manager, void* argument) throw();

void Submit141717930(void* argument)
{
    MemoryContextScope141717930 scope(0x73);
    if (DAT_145b05778)
        FUN_14171a450(DAT_145b05778, argument);
}
}   // namespace f4m_141717930

// @f4 0x141717990
namespace f4m_141717990 {
// Hands the argument to the manager in DAT_145b05778 (FUN_14171b7b0), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141717990
{
    MemoryContextScope141717990(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope141717990() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Manager141717990;
extern Manager141717990* DAT_145b05778;
void FUN_14171b7b0(Manager141717990* manager, void* argument) throw();

void Submit141717990(void* argument)
{
    MemoryContextScope141717990 scope(0x73);
    if (DAT_145b05778)
        FUN_14171b7b0(DAT_145b05778, argument);
}
}   // namespace f4m_141717990

// @f4 0x141717a00
namespace f4m_141717a00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141717a00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141717a00

// @f4 0x141717a90
namespace f4m_141717a90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141717a90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141717a90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141717a90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141717a90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141717a90(void* context, Entry141717a90** item)
{
    EntryManager141717a90* manager = DAT_1438ccfd0;
    Entry141717a90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141717a90

// @f4 0x141717ae0
namespace f4m_141717ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141717ae0(ManagedObject* const& object)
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
}   // namespace f4m_141717ae0

// @f4 0x141717b40
namespace f4m_141717b40 {
void FUN_141717b60(void* apThis);

void* FUN_141717b40(void* apThis)
{
	FUN_141717b60(apThis);
	return apThis;
}
}   // namespace f4m_141717b40

// @f4 0x141717b60
namespace f4m_141717b60 {
class ScrapHeap; // src: PDB 1.10.155

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;          // src: PDB 1.10.155
    uint32_t uiUsingInternalBuffer : 1; // src: PDB 1.10.155
    SmallArrayBuffer Buffer;
};

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct SmallLoadedBehaviorArray
{
    SmallArrayCore core; // 0x00
    BSTArrayBase base;   // 0x10
};

// LoadedBehavior  // src: PDB 1.10.155
struct LoadedBehavior
{
    void* spLoadedBehavior; // BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<LoadedBehavior, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapLoadedBehaviorArray
{
    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" {
// BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c496c8[];
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void FUN_141b10d50(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiCapacity, uint32_t auiElemSize);
// LoadedBehavior::LoadedBehavior  // src: PDB 1.10.155
void FUN_1418843d0(LoadedBehavior* apDest, const LoadedBehavior* apSource);
}

// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::BSTArray<...> copy constructor  // src: PDB 1.10.155
ScrapLoadedBehaviorArray* FUN_141717b60(ScrapLoadedBehaviorArray* this_, const SmallLoadedBehaviorArray* aCopy)
{
    const LoadedBehavior* pEnd = nullptr;

    this_->allocator.pScrapHeap = nullptr;
    this_->allocator.pBuffer = nullptr;
    this_->allocator.uiAllocSize = 0;
    FUN_141b10d00(&this_->base);

    uint32_t iSize = aCopy->base.size;

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = DAT_142c49db8;
    arFunctor.pAllocator = &this_->allocator;
    FUN_141b10d50(&this_->base, &arFunctor, iSize, 8);

    uint32_t count = aCopy->base.size;
    const LoadedBehavior* p_Buffer;
    if (count == 0)
        p_Buffer = nullptr;
    else
        p_Buffer = aCopy->core.uiUsingInternalBuffer
            ? reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal)
            : reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);

    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (count != 0)
    {
        const LoadedBehavior* pExternal;
        if (aCopy->core.uiUsingInternalBuffer)
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal);
        else
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);
        pEnd = pExternal + count;
    }

    const void* baseVftable = DAT_142c496c8;
    for (; p_Buffer != pEnd; ++p_Buffer)
    {
        uint32_t uiAllocSize = this_->allocator.uiAllocSize;
        arFunctor.__vftable = DAT_142c49db8;
        arFunctor.pAllocator = &this_->allocator;
        uint32_t index = FUN_141b10d80(&this_->base, &arFunctor, uiAllocSize, 8);
        arFunctor.__vftable = baseVftable;
        if (index != 0xFFFFFFFFu)
        {
            LoadedBehavior* dest = reinterpret_cast<LoadedBehavior*>(this_->allocator.pBuffer) + index;
            if (dest != nullptr)
                FUN_1418843d0(dest, p_Buffer);
        }
    }
    return this_;
}
}   // namespace f4m_141717b60

// @f4 0x141717c70
namespace f4m_141717c70 {
struct RefObj_141717c70 {
    void** m_o0;
    long m_o8;
};

struct SmallArray_141717c70 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
    uint32_t m_o10;
};

struct Functor_141717c70 {
    void* m_o0;
    SmallArray_141717c70* m_o8;
};

extern void* DAT_142c4b9d0;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_141718020(void* a1, uint32_t a2, uint32_t a3, RefObj_141717c70** a4);

uint32_t __fastcall FUN_141717c70(SmallArray_141717c70* a1, RefObj_141717c70** a2) {
    Functor_141717c70 functor;
    functor.m_o0 = &DAT_142c4b9d0;
    functor.m_o8 = a1;
    uint32_t idx = FUN_141b10d80(&a1->m_o10, &functor, a1->m_o0 & 0x7FFFFFFFu, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj_141717c70* p = *a2;
        if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = p->m_o8;
                newVal = oldVal ^ ((oldVal + 1) ^ oldVal) & 0xFFFF;
            } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        }
        RefObj_141717c70* tmp = *a2;
        FUN_141718020(a1, idx, 1, &tmp);
    }
    RefObj_141717c70* p = *a2;
    if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = p->m_o8;
            newVal = oldVal ^ ((oldVal - 1) ^ oldVal) & 0xFFFF;
        } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        if (static_cast<uint16_t>(newVal) == 0) {
            reinterpret_cast<void(__fastcall*)(RefObj_141717c70*)>(p->m_o0[3])(p);
        }
    }
    *a2 = nullptr;
    return idx;
}
}   // namespace f4m_141717c70

// @f4 0x141717d60
namespace f4m_141717d60 {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14171b0c0(void*, unsigned __int64);
void FUN_141719b30(Arg2*, unsigned __int64);

void FUN_141717d60(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x7a;
	FUN_14171b0c0(&apArg2->k80, auiArg1);
	DAT_146a8c9c0 = v0;
	return;
	}
	FUN_141719b30(apArg2, auiArg1);
}
}   // namespace f4m_141717d60

// @f4 0x141717df0
namespace f4m_141717df0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141717df0: hash a 64-bit value with the supplied seed.
uint32_t FUN_141717df0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141717df0

// @f4 0x141717e10
namespace f4m_141717e10 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141717e10(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_141717e10

// @f4 0x141717e30
namespace f4m_141717e30 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141717e30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141717e30

// @f4 0x141717f00
namespace f4m_141717f00 {
struct Bucket
{
    void* key;
    void* value;
    Bucket* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool FUN_141717f00(Bucket* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::FUN_141717f00(Bucket* buckets, uint32_t hash, void* const& key)
{
    bool removed = false;
    if (buckets)
    {
        Bucket* current = buckets + (size_t(capacity - 1) & hash);
        if (current->next)
        {
            void* lookupKey = key;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* end = chainEnd;
                    Bucket* next = current->next;
                    removed = true;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        current->next = 0;
                    }
                    else
                    {
                        current->next = 0;
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_141717f00
