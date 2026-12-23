// src/f4staging/f4blk_140370000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140377060
namespace f4m_140377060 {
// src: PC_PDB_2019 0x140377060

class TESForm;
struct UnloadedRefData;
class TESObjectREFR;

void FUN_141b10fd0(void* apThis);
void FUN_141b10d00(void* apThis);

enum IO_TASK_PRIORITY
{
    kIOTaskPriorityTwo = 2
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abFlag);
    virtual void Unk00();

private:
    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
    uint64_t m_unk20; // +0x20
    uint64_t m_unk28; // +0x28
    uint64_t m_unk30; // +0x30
    uint64_t m_unk38; // +0x38
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&m_kAllocator);
        FUN_141b10d00(&m_kBase);
    }

private:
    Allocator m_kAllocator; // +0x00
    BSTArrayBase m_kBase;   // +0x10
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner);

private:
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;     // +0x40
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> PromotedRefsArray; // +0x58
    TESForm* pOwner;                                                   // +0x70
};

QueuedPromoteReferencesTask::QueuedPromoteReferencesTask(TESForm* apOwner)
    : IOTask(kIOTaskPriorityTwo, true)
{
    pOwner = apOwner;
}
}   // namespace f4m_140377060

// @f4 0x1403770d0
namespace f4m_1403770d0 {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403770d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLargeRefData_REF_CELL_DATAArray::FUN_1403770d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403770d0

// @f4 0x140377190
namespace f4m_140377190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

inline void ReleaseTableStorage(void* storage) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

struct ShutdownEntry;
void FUN_140378060(ShutdownEntry*, void**);

struct ShutdownEntry {
    void* key;
    void* value;
    ShutdownEntry* next;

    void Clear() {
        if (next) {
            FUN_140378060(this, &value);
            next = nullptr;
        }
    }
};

struct ShutdownTable {
    uint32_t allocatorState;
    struct Bounds {
        uint32_t capacity;
        uint32_t freeCount;
    } bounds;
    uint32_t freeHint;
    void* endOfChain;
    void* allocatorContext;
    ShutdownEntry* entries;

    void FUN_140377190();
};

void ShutdownTable::FUN_140377190() {
    ShutdownEntry* entry = entries;
    if (entry) {
        uint32_t remaining = bounds.capacity;
        if (remaining) {
            do {
                --remaining;
                entry->Clear();
                ++entry;
            } while (remaining);
        }

        ReleaseTableStorage(entries);
        bounds.capacity = 0;
        bounds.freeCount = 0;
        entries = nullptr;
        freeHint = 0;
    } else {
        bounds.capacity = 0;
        bounds.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_140377190

// @f4 0x140377250
namespace f4m_140377250 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

class QueuedResource
{
public:
    virtual ~QueuedResource();
    uint8_t unk08[0x28];
    long refCount;  // 30
};

struct ResourceEntry;
void FUN_140378070(ResourceEntry* entry, QueuedResource** value);

struct ResourceEntry
{
    uint64_t key;              // 00
    QueuedResource* value;     // 08
    ResourceEntry* next;       // 10
};

struct ResourceTable
{
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    uint32_t free;             // 08
    uint32_t good;             // 0C
    ResourceEntry* sentinel;   // 10
    void* allocator;           // 18
    ResourceEntry* entries;    // 20

    void FreeMemory(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }

    void FUN_140377250();
};

// Releases every occupied entry and frees the entry storage.
void ResourceTable::FUN_140377250()
{
    ResourceEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_140378070(entry, &entry->value);
                QueuedResource* value = entry->value;
                entry->next = 0;
                if (value)
                {
                    long count = _InterlockedDecrement(&value->refCount);
                    if (count == 0)
                        delete value;
                }
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace f4m_140377250

// @f4 0x140377410
namespace f4m_140377410 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140377410(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140377410

// @f4 0x1403774c0
namespace f4m_1403774c0 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int FUN_1403774c0(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(obj) + 0x10);
        FUN_141b11250(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1403774c0

// @f4 0x140377540
namespace f4m_140377540 {
struct KeyedItem {
    uint32_t key;
    uint32_t value;
};

struct KeyedArray {
    BSTArrayHeapAllocator alloc;    // data +0, capacity +8
    BSTArrayBase count;             // size +0x10
};

int FUN_140377540(const uint32_t* key, KeyedArray* array)
{
    if (array) {
        uint32_t n = array->count.size;
        for (uint32_t i = 0; i < n; ++i) {
            KeyedItem* items = (KeyedItem*)array->alloc.data;
            if (items[i].key == *key) {
                uint32_t remaining = array->count.size - i - 1;
                uint32_t moved = remaining < 1 ? remaining : 1;
                array->count.MoveItems(items, i, array->count.size - moved, moved, 8);
                --array->count.size;
                --i;
                --n;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140377540

// @f4 0x1403775f0
namespace f4m_1403775f0 {
struct Form_1403775f0 {
    uint8_t unk00[0x1a];  
    uint8_t type;         
};

struct State_1403775f0 {
    void* unk00;  
    bool unk08;   
};

extern "C" void* DAT_145aa4288;

bool FUN_1400f73a0(void* manager, Form_1403775f0* form, bool flag);
bool FUN_1400f72b0(void* manager, Form_1403775f0* form, bool flag);
bool FUN_1403b34c0(Form_1403775f0* form, void* arg);

int FUN_1403775f0(State_1403775f0* state, Form_1403775f0* form)
{
    bool succeeded = false;
    if (form != 0 && form->type == 0x3f)
    {
        if (FUN_1400f73a0(DAT_145aa4288, form, true) ||
            FUN_1400f72b0(DAT_145aa4288, form, false))
        {
            state->unk08 = true;
            if (FUN_1403b34c0(form, state->unk00))
            {
                succeeded = true;
                state->unk08 = false;
            }
        }
    }
    return !succeeded;
}
}   // namespace f4m_1403775f0

// @f4 0x140377670
namespace f4m_140377670 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140377670(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140377670

// @f4 0x1403776f0
namespace f4m_1403776f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* FUN_1403776f0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry::FUN_1403776f0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1403776f0

// @f4 0x140377740
namespace f4m_140377740 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Object counted at 0x30 and deleted through its first virtual (the deleting destructor).
class SharedResource
{
public:
    virtual void DeleteThis(uint32_t flags);

    uint8_t pad08[0x28];
    volatile long refCount;  // 0x30
};

// Counted pointer to a shared resource.
struct ResourcePointer
{
    ~ResourcePointer()
    {
        SharedResource* current = resource;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    SharedResource* resource;
};

// Heap-allocated reference to a shared resource with a cached view.
struct ResourceHandle
{
    ~ResourceHandle() { view = 0; }

    void* unk00;
    ResourcePointer resource;  // 0x08
    void* view;                // 0x10

    ResourceHandle* FUN_140377740(uint32_t flags);
};

// Deleting destructor: drops the view and the resource reference, then frees the handle when asked to.
ResourceHandle* ResourceHandle::FUN_140377740(uint32_t flags)
{
    this->~ResourceHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140377740

// @f4 0x1403777c0
namespace f4m_1403777c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14018b680(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403777c0(void* object, uint32_t flags)
{
    FUN_14018b680(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403777c0

// @f4 0x140377830
namespace f4m_140377830 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140377830(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140377830

// @f4 0x140377890
namespace f4m_140377890 {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLargeRefData_REF_CELL_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
}
}   // namespace f4m_140377890

// @f4 0x1403778d0
namespace f4m_1403778d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>>
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1403778d0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryAllocator::FUN_1403778d0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_1403778d0

// @f4 0x140377920
namespace f4m_140377920 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>: one slot of the hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>>
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140377920(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerQueuedPromoteLargeReferencesTaskEntryAllocator::FUN_140377920(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintNiPointerQueuedPromoteLargeReferencesTaskEntry), 0, false);
}
}   // namespace f4m_140377920

// @f4 0x1403779b0
namespace f4m_1403779b0 {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLargeRefData_REF_CELL_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403779b0

// @f4 0x140377a40
namespace f4m_140377a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140377a40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140377a40

// @f4 0x140377a80
namespace f4m_140377a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140377a80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140377a80

// @f4 0x140377b40
namespace f4m_140377b40 {
extern void* DAT_145fff088;
void FUN_14018b7b0(void*);
void FUN_141ca39b0(void*, void*);

void FUN_140377b40(void* apArg1)
{
    FUN_14018b7b0(apArg1);
    FUN_141ca39b0(DAT_145fff088, apArg1);
}
}   // namespace f4m_140377b40

// @f4 0x140377b90
namespace f4m_140377b90 {
// FUN_140377b90: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140377b90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1403764d0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140377b90
{
	void*           vtbl;   // 00
	Table_140377b90 table;  // 08

	void FUN_140377b90(const uint32_t& a_key, void* a_value);
};
void Owner_140377b90::FUN_140377b90(const uint32_t& a_key, void* a_value)
{
	Table_140377b90* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1403764d0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140377b90

// @f4 0x140377bf0
namespace f4m_140377bf0 {
// One entry of the hash map: key, value, chain link.
struct Entry140377bf0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140377bf0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140377bf0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140377bf0* sentinel;   // 10 (end of chain)

    Entry140377bf0* FUN_140377bf0(Entry140377bf0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140377bf0* ScatterTable140377bf0::FUN_140377bf0(Entry140377bf0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140377bf0* result = NULL;
    if (entries != NULL)
    {
        Entry140377bf0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140377bf0

// @f4 0x140377c50
namespace f4m_140377c50 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140377c50(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140377c50(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140377c50

// @f4 0x140377cb0
namespace f4m_140377cb0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140377cb0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140377cb0

// @f4 0x140377d40
namespace f4m_140377d40 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct HashEntry;
struct MapValue;

// Hash map keyed by 32-bit values; the bucket array sits at 0x20.
struct HashMap
{
    uint8_t header[0x20];
    HashEntry* entries;  // 0x20

    bool FUN_1403764d0(HashEntry* buckets, uint32_t hash, const uint32_t* key, MapValue** value);
    bool FUN_140377d40(const uint32_t* key, MapValue** value);
};

// Hashes the key and looks it up, copying the value out on success.
bool HashMap::FUN_140377d40(const uint32_t* key, MapValue** value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return FUN_1403764d0(entries, hash, key, value);
}
}   // namespace f4m_140377d40

// @f4 0x140377d90
namespace f4m_140377d90 {
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern "C" const char DAT_142c83028[];

struct Target_FUN_140377d90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual const char* GetName();  // +0x1d0

    uint64_t unk08;
    uint32_t unk10;
    uint32_t value;  // +0x14
};

uint32_t FUN_1403b1060(Target_FUN_140377d90* target);
uint32_t FUN_1403b1040(Target_FUN_140377d90* target);

struct Owner_FUN_140377d90 {
    uint8_t unk00[0x70];
    Target_FUN_140377d90* target;  // +0x70
};

bool FUN_140377d90(Owner_FUN_140377d90* owner, char* buffer, uint32_t size)
{
    Target_FUN_140377d90* target = owner->target;
    uint32_t value = target->value;
    FormatTextBuffer(buffer, size, DAT_142c83028, FUN_1403b1040(target), FUN_1403b1060(target), target->GetName(), value);
    return true;
}
}   // namespace f4m_140377d90

// @f4 0x140377e20
namespace f4m_140377e20 {
// BSTScatterTableEntry<uint, BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* FUN_140377e20(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntryKernel::FUN_140377e20(UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayBGSLargeRefData_REF_CELL_DATABSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140377e20

// @f4 0x140377e80
namespace f4m_140377e80 {
// BSTScatterTableEntry<uint, NiPointer<QueuedPromoteLargeReferencesTask>>: one slot of the hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntry {
    uint32_t key;
    void* value;
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<QueuedPromoteLargeReferencesTask>: the counts of a hash table.
struct UintNiPointerQueuedPromoteLargeReferencesTaskEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* FUN_140377e80(UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerQueuedPromoteLargeReferencesTaskEntry* UintNiPointerQueuedPromoteLargeReferencesTaskEntryKernel::FUN_140377e80(UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entries)
{
    UintNiPointerQueuedPromoteLargeReferencesTaskEntry* entry = nullptr;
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
}   // namespace f4m_140377e80

// @f4 0x140377fa0
namespace f4m_140377fa0 {
struct DispatchView140377fa0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView140377fa0* view, uint32_t index, uint32_t width);

void FUN_140377fa0(void* self, uint32_t index)
{
    DispatchView140377fa0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_140377fa0
