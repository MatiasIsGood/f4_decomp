// src/f4staging/f4blk_140130000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1401340c0
namespace f4m_1401340c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140133de0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140135f00(Object* object);

// Retries an operation until it succeeds.
void FUN_1401340c0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140133de0(object, object->field_20, value, id, arg, extra))
        FUN_140135f00(object);
}
}   // namespace f4m_1401340c0

// @f4 0x140134150
namespace f4m_140134150 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140133f50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140136010(Object* object);

// Retries an operation until it succeeds.
void FUN_140134150(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140133f50(object, object->field_20, value, id, arg, extra))
        FUN_140136010(object);
}
}   // namespace f4m_140134150

// @f4 0x140134270
namespace f4m_140134270 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140134270(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140134270

// @f4 0x1401344c0
namespace f4m_1401344c0 {
extern "C" void* DAT_142c57b98;
extern "C" void* FUN_141b3d6c0(uint64_t size);

struct NiTArray_1401344c0 {
    void* vtable;
    void* data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
};

extern "C" NiTArray_1401344c0* FUN_1401344c0(NiTArray_1401344c0* self, uint16_t capacity, uint16_t growBy)
{
    self->vtable = &DAT_142c57b98;
    self->unk10 = capacity;
    *reinterpret_cast<uint32_t*>(&self->unk12) = 0;
    self->unk16 = growBy;
    if (capacity != 0) {
        self->data = FUN_141b3d6c0(static_cast<uint64_t>(capacity) * 4);
    } else {
        self->data = nullptr;
    }
    return self;
}
}   // namespace f4m_1401344c0

// @f4 0x140134510
namespace f4m_140134510 {
extern "C" void* FUN_141b3d6c0(uint32_t size);
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

extern "C" void* DAT_142c57b18;
extern "C" void* DAT_142c57b58;

struct NiTMap_140134510 {
    void* vtable;
    uint32_t unk08;
    uint32_t pad0c;
    void* data;
    uint32_t unk18;
};

extern "C" NiTMap_140134510* FUN_140134510(NiTMap_140134510* self, uint32_t count)
{
    self->unk08 = count;
    self->vtable = &DAT_142c57b18;
    self->unk18 = 0;
    void* data = FUN_141b3d6c0(count * 8);
    self->data = data;
    FUN_142936d38(data, 0, (size_t)self->unk08 * 8);
    self->vtable = &DAT_142c57b58;
    return self;
}
}   // namespace f4m_140134510

// @f4 0x140134570
namespace f4m_140134570 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142c57b18;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_140134570(unsigned int buckets_);
};

MapStub *MapStub::FUN_140134570(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c57b18;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_140134570

// @f4 0x1401345c0
namespace f4m_1401345c0 {
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

// src: RTTI (vtable ??_7?$NiTMallocInterface@I@@)
template <class T>
class NiTMallocInterface
{
};

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(uint16_t initialSize, uint16_t grow) throw()
        : maxSize(initialSize), size(0), usedSize(0), growBy(grow)
    {
        if (initialSize)
            base = (T*)FUN_141b3d6c0(initialSize * sizeof(T));
        else
            base = 0;
    }
    virtual ~NiTArray() {}

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(uint16_t initialSize, uint16_t grow) throw()
        : NiTArray<T, NiTMallocInterface<T> >(initialSize, grow)
    {
    }
    virtual ~NiTPrimitiveArray() {}
};

template class NiTPrimitiveArray<uint32_t>;
}   // namespace f4m_1401345c0

// @f4 0x140134640
namespace f4m_140134640 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140134640(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140134640(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140134640

// @f4 0x1401346e0
namespace f4m_1401346e0 {
// Clears a simple list whose head node is embedded: detaches each following node, clears and frees it through the
// pooled heap, then empties the head's item.

struct HeapPool
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void PoolFree(void* a_memory)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	DAT_1438cc980.FUN_141b0f2e0(a_memory, 0);
}

struct SimpleListNode
{
	void FUN_1401346e0();

	void* item;            // 00
	SimpleListNode* next;  // 08
};

void SimpleListNode::FUN_1401346e0()
{
	while (next) {
		SimpleListNode* following = next->next;
		next->next = 0;
		SimpleListNode* node = next;
		if (node) {
			node->FUN_1401346e0();
			PoolFree(node);
		}
		next = following;
	}
	item = 0;
}
}   // namespace f4m_1401346e0

// @f4 0x140134780
namespace f4m_140134780 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140134780(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140134780(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140134780

// @f4 0x140134820
namespace f4m_140134820 {
struct TESFile_InteriorCellOffsetDataStruct;  // TESFile::InteriorCellOffsetDataStruct
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>
struct TESFile_InteriorCellOffsetDataStructArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140134820();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFile_InteriorCellOffsetDataStructArray::FUN_140134820()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140134820

// @f4 0x1401348e0
namespace f4m_1401348e0 {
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

void FUN_140135da0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1401348e0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140135da0(entry, &entry->owner);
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
}   // namespace f4m_1401348e0

// @f4 0x1401349a0
namespace f4m_1401349a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140135db0(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_1401349a0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_140135db0(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1401349a0

// @f4 0x140134ad0
namespace f4m_140134ad0 {
struct MemoryManager;

// Reference-counted object; the count is its first field.
struct RefCountedBlock
{
    long refCount;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b544c0(RefCountedBlock* block);
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Pointer to a counted block.
struct RefCountedBlockPointer
{
    RefCountedBlock* block;
};

// Releases the pointer: the last reference destroys the block and returns its memory to the heap.
void FUN_140134ad0(RefCountedBlockPointer* pointer)
{
    RefCountedBlock* block = pointer->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0)
    {
        FUN_141b544c0(block);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
}
}   // namespace f4m_140134ad0

// @f4 0x140134b50
namespace f4m_140134b50 {
// NiTMap<unsigned int, TESFile*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_unsignedint_TESFile {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c57b58[];
extern const void* const DAT_142c57b18[];
// RemoveAll of this map type
void FUN_1401366b0(NiTMap_unsignedint_TESFile* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<unsigned int, TESFile*> (NiTMapBase destructor inlined)
void DestroyNiTMap_unsignedint_TESFile(NiTMap_unsignedint_TESFile* map)
{
    map->vtable = DAT_142c57b58;
    FUN_1401366b0(map);
    map->vtable = DAT_142c57b18;
    FUN_1401366b0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_140134b50

// @f4 0x140134b90
namespace f4m_140134b90 {
extern void* DAT_142c57b18[];
void ClearVirtualHashChains(void* apThis);
void NiFree(void* apMemory);

void FUN_140134b90(void** apThis)
{
	*apThis = DAT_142c57b18;
	ClearVirtualHashChains(apThis);
	NiFree(apThis[2]);
}
}   // namespace f4m_140134b90

// @f4 0x140134c20
namespace f4m_140134c20 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140136440(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140134c20 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140134c20* FUN_140134c20(int flags);
};

Cls140134c20* Cls140134c20::FUN_140134c20(int flags)
{
    FUN_140136440(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140134c20

// @f4 0x140134c80
namespace f4m_140134c80 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140136510(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140134c80 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140134c80* FUN_140134c80(int flags);
};

Cls140134c80* Cls140134c80::FUN_140134c80(int flags)
{
    FUN_140136510(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140134c80

// @f4 0x140134ce0
namespace f4m_140134ce0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1401365e0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140134ce0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140134ce0* FUN_140134ce0(int flags);
};

Cls140134ce0* Cls140134ce0::FUN_140134ce0(int flags)
{
    FUN_1401365e0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140134ce0

// @f4 0x140134d40
namespace f4m_140134d40 {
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
void* FUN_140134d40(ArrayObject* object, uint32_t flags)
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
}   // namespace f4m_140134d40

// @f4 0x140134dc0
namespace f4m_140134dc0 {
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

// BSTScatterTableEntry<uint, TESFile*>: one slot of the hash table.
struct UintTESFileEntry {
    uint32_t key;
    void* value;
    UintTESFileEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESFileEntry* FUN_140134dc0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESFileEntry* UintTESFileEntry::FUN_140134dc0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140134dc0

// @f4 0x140134e10
namespace f4m_140134e10 {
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

// BSTScatterTableEntry<uint, ENUM_FORM_ID>: one slot of the hash table.
struct UintENUM_FORM_IDEntry {
    uint32_t key;
    uint32_t value;
    UintENUM_FORM_IDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintENUM_FORM_IDEntry* FUN_140134e10(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintENUM_FORM_IDEntry* UintENUM_FORM_IDEntry::FUN_140134e10(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140134e10

// @f4 0x140134e60
namespace f4m_140134e60 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b3d920(void* allocation) throw();
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

template <class T>
class NiTMallocInterface;

template <class T, class Allocator>
class NiTArray
{
    T* elements;

public:
    virtual ~NiTArray() throw() { FUN_141b3d920(elements); }
    NiTArray* FUN_140134e60(uint32_t flags);
};

template <>
NiTArray<uint32_t, NiTMallocInterface<uint32_t> >*
NiTArray<uint32_t, NiTMallocInterface<uint32_t> >::FUN_140134e60(uint32_t flags)
{
    this->NiTArray::~NiTArray();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140134e60

// @f4 0x140134ed0
namespace f4m_140134ed0 {
void FUN_1401366b0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c57b58[];
extern const void* const DAT_142c57b18[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c57b58;
    FUN_1401366b0(object);
    *static_cast<const void* const**>(object) = DAT_142c57b18;
    FUN_1401366b0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140134ed0

// @f4 0x140134f50
namespace f4m_140134f50 {
void FUN_1401366b0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142c57b18[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemUnsignedIntTESFileUnsignedIntTESFile(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c57b18;
    FUN_1401366b0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140134f50

// @f4 0x140134fc0
namespace f4m_140134fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c57b98[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140134fc0(void** self, uint32_t flags) {
    self[0] = DAT_142c57b98;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140134fc0
