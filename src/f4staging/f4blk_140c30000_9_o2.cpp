// src/f4staging/f4blk_140c30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <type_traits>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140c39220
namespace f4m_140c39220 {
// FUN_140c39220: inserts a 16-byte key and its value into a scatter table, growing the table until the insertion
// succeeds. The key is hashed over its bytes (FUN_141b10740).

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

struct TableKey
{
    unsigned char unknown000[0x10];
};

void FUN_141b10740(uint32_t* hash, const void* data, uint32_t size, uint32_t seed);  // the engine's hash of a block

inline uint32_t HashKey(const TableKey& key)
{
    uint32_t hash;
    FUN_141b10740(&hash, &key, sizeof(TableKey), 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        TableKey key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_140c39080(Entry* table, uint32_t hash, const TableKey& key, const uint64_t& value, bool& flag);
    void FUN_140c3a5d0();  // grows the table
    void FUN_140c39220(const TableKey& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140c39220(const TableKey& key, const uint64_t& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_140c39080(entries, hash, key, value, flag))
        FUN_140c3a5d0();
}
}   // namespace f4m_140c39220

// @f4 0x140c39490
namespace f4m_140c39490 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c39490 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c39490* FUN_140c39490(Rec140c39490* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140c39490

// @f4 0x140c394c0
namespace f4m_140c394c0 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c394c0 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c394c0* FUN_140c394c0(Rec140c394c0* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140c394c0

// @f4 0x140c394f0
namespace f4m_140c394f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c394f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c394f0

// @f4 0x140c39580
namespace f4m_140c39580 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140c39580(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140c39580

// @f4 0x140c39700
namespace f4m_140c39700 {
void FUN_140c47ac0(char*, void*);
void FUN_141b41d70(char*, void*);
void FUN_141b41e60(void*);
extern char DAT_142d2be90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c39700(char* arg0, void* arg1, void* arg2)
{
    FUN_140c47ac0(arg0, arg2);
    *reinterpret_cast<char**>(arg0) = DAT_142d2be90;
    FUN_141b41d70((arg0 + 0x18), arg1);
    FUN_141b41e60(arg1);
    return arg0;
}
}   // namespace f4m_140c39700

// @f4 0x140c397b0
namespace f4m_140c397b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140c397b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140c397b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140c397b0

// @f4 0x140c397e0
namespace f4m_140c397e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140c397e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140c397e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140c397e0

// @f4 0x140c39810
namespace f4m_140c39810 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c39810();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInstancedQuestObjectiveArray::FUN_140c39810()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c39810

// @f4 0x140c39850
namespace f4m_140c39850 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140c39850(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140c39850

// @f4 0x140c39970
namespace f4m_140c39970 {
void FUN_140c47af0(char*);
void FUN_141b41e60(void*);
extern char DAT_142d2be90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c39970(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d2be90;
    FUN_141b41e60((arg0 + 0x18));
    FUN_140c47af0(arg0);
}
}   // namespace f4m_140c39970

// @f4 0x140c39be4
namespace f4m_140c39be4 {
struct PipboyQuestDataPrimaryBase_140c39be4 {
    virtual ~PipboyQuestDataPrimaryBase_140c39be4();
    char pad[0x90];
};

struct PipboyQuestDataSecondaryBase_140c39be4 {
    virtual ~PipboyQuestDataSecondaryBase_140c39be4();
};

class PipboyQuestData : public PipboyQuestDataPrimaryBase_140c39be4, public PipboyQuestDataSecondaryBase_140c39be4 {
public:
    // src: RTTI 0x140c39be4
    virtual ~PipboyQuestData();
};


template <class T>
void InstantiateVtable_140c39be4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c39be4<PipboyQuestData>();
}   // namespace f4m_140c39be4

// @f4 0x140c39bf0
namespace f4m_140c39bf0 {
// src: RTTI PipboyQuestData and its event sink bases
namespace PlayerCharacterQuestEvent
{
    struct Event;
}

class PipboyThrottleManager;
class PipboyArray;

// src: RTTI PipboyDataGroup
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyArray&);
    virtual ~PipboyDataGroup();

private:
    // Only the extent of the group's state is known here.
    std::aligned_storage<0x98, 8>::type groupState;
};

// src: PC_PDB_2019 0x140c39d40
class PipboyQuestData :
    public PipboyDataGroup,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>
{
public:
    template <class Root>
    PipboyQuestData(PipboyThrottleManager& manager, Root& root) :
        PipboyDataGroup(manager, root)
    {}
    virtual ~PipboyQuestData();
};

// Instantiate the virtual destructor adjustment for the quest event sink.
template PipboyQuestData::PipboyQuestData(PipboyThrottleManager&, PipboyArray&);
}   // namespace f4m_140c39bf0

// @f4 0x140c39c00
namespace f4m_140c39c00 {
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
void* FUN_140c39c00(ArrayObject* object, uint32_t flags)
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
}   // namespace f4m_140c39c00

// @f4 0x140c39c80
namespace f4m_140c39c80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2be90[];
void FUN_141b41e60(void* ptr);
void FUN_140c47af0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c39c80(void** self, uint32_t flags) {
    self[0] = DAT_142d2be90;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 24);
    FUN_140c47af0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c39c80

// @f4 0x140c39cf0
namespace f4m_140c39cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c39cf0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c39cf0

// @f4 0x140c39d40
namespace f4m_140c39d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x18];
    unsigned char mc0; // +0xc0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a2c0[];
extern unsigned char DAT_142d2a2d8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* FUN_140c05420(void*);
void* FUN_140c07dc0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c39d40(Object* apArg1, int apArg2)
{
    FUN_140c07dc0(&apArg1->mc0, apArg2);
    apArg1->ma0 = DAT_142d2a2c0;
    apArg1->m98 = DAT_142d2a2d8;
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    FUN_140c05420(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c39d40

// @f4 0x140c39de0
namespace f4m_140c39de0 {
struct Entry_140c39de0
{
    Entry_140c39de0(const Entry_140c39de0& o) : first(o.first), second(o.second) {}
    void* first;                // 0x00
    uint32_t second;            // 0x08
};
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Entry_140c39de0* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_140c39de0 : public BSScrapArrayAllocator
{
public:
    uint32_t FUN_140c39de0(const Entry_140c39de0& value);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_140c39de0::FUN_140c39de0(const Entry_140c39de0& value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Entry_140c39de0));
    if (index != 0xffffffff)
        new (&data[index]) Entry_140c39de0(value);
    return index;
}
}   // namespace f4m_140c39de0

// @f4 0x140c39e50
namespace f4m_140c39e50 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_140c3a8c0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_140c39e50(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_140c3a8c0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140c39e50

// @f4 0x140c39e80
namespace f4m_140c39e80 {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t FUN_140c39e80(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace f4m_140c39e80

// @f4 0x140c39ec0
namespace f4m_140c39ec0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c39ec0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c39ec0

// @f4 0x140c39f50
namespace f4m_140c39f50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140c39f50(bool enable);
};

void NiCamera::FUN_140c39f50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140c39f50

// @f4 0x140c39f80
namespace f4m_140c39f80 {
struct BGSInstancedQuestObjective;  // BGSInstancedQuestObjective

// BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>
struct BGSInstancedQuestObjectiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInstancedQuestObjectiveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c39f80

// @f4 0x140c39fd0
namespace f4m_140c39fd0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140c39fd0(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140c39fd0
