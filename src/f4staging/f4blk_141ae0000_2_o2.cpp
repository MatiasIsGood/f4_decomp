// src/f4staging/f4blk_141ae0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141ae2010
namespace f4m_141ae2010 {
// FUN_141ae2010: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141ae2010 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_141ae2010 {
    void FUN_141ae2010(bool a_freeMemory);

    SmallArrayAllocator_141ae2010 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141ae2010::FUN_141ae2010(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141ae2010

// @f4 0x141ae2050
namespace f4m_141ae2050 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141ae2050(bool enable);
};

void NiCamera::FUN_141ae2050(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ae2050

// @f4 0x141ae2080
namespace f4m_141ae2080 {
// src: PC_PDB_2019 0x141ae2080
// void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) (BSAudio/BSAudioManager.cpp):
// destroys the components (each frees its small array) and, when asked, frees the heap block.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSMultisoundComponent, reduced)
struct BSMultisoundComponent
{
    char unk00[0x30];
    BSTSmallArray<void*, 3> SoundsA;   // 30
    char unk58[0x68 - 0x58];
};

template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool abFreeMemory);
}   // namespace f4m_141ae2080

// @f4 0x141ae2120
namespace f4m_141ae2120 {
struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class SmallAllocator_141ae2120
{
public:
    void FUN_141b11be0() throw();       // frees the block

    uint32_t capacity;                  // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[0x20];
    };                                  // 0x08
};

class SmallArray_141ae2120 : public SmallAllocator_141ae2120
{
public:
    ~SmallArray_141ae2120() throw()
    {
        void* data = (capacity & 0x80000000) ? (void*)local : heap;
        if (data)
        {
            FUN_141b11be0();
            base.size = 0;
        }
    }

    BSTArrayBase_FUN_141b10fc0 base;    // 0x28
};

struct Element_141ae2120
{
    char pad00[0x10];
    SmallArray_141ae2120 array;         // 0x10
};

struct ElementArray_141ae2120
{
    void FUN_141ae2120(bool freeMemory);

    BSTArrayHeapAllocator allocator;    // 0x00
    uint32_t size;                      // 0x10
};

void ElementArray_141ae2120::FUN_141ae2120(bool freeMemory)
{
    Element_141ae2120* elements = (Element_141ae2120*)allocator.data;
    if (elements)
    {
        uint32_t count = size;
        if (count != 0)
        {
            uint64_t n = count;
            do { elements->array.~SmallArray_141ae2120(); ++elements; --n; } while (n != 0);
        }
        if (freeMemory)
            allocator.Deallocate();
        size = 0;
    }
}
}   // namespace f4m_141ae2120

// @f4 0x141ae2260
namespace f4m_141ae2260 {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
};

struct IntrusiveList
{
    ListNode* sentinel;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_141ae2260(IntrusiveList* list)
{
    if (list->sentinel)
    {
        for (ListNode* node = list->sentinel->next; node != list->sentinel;)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
            node = next;
        }
        list->sentinel->previous = list->sentinel;
        list->sentinel->next = list->sentinel;
    }
}
}   // namespace f4m_141ae2260

// @f4 0x141ae22e0
namespace f4m_141ae22e0 {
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
void FUN_141ae22e0(BlockList* list, bool release)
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
}   // namespace f4m_141ae22e0

// @f4 0x141ae2450
namespace f4m_141ae2450 {
// FUN_141ae2450: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_141ae2450(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_141ae2450(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141ae2450

// @f4 0x141ae24e0
namespace f4m_141ae24e0 {
extern void FUN_141ad5830(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_141ae24e0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_141ad5830(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_141ae24e0

// @f4 0x141ae27b0
namespace f4m_141ae27b0 {
class BSFixedString;
class FactoryManager_141ae27b0;

class FactoryCreator_141ae27b0
{
public:
    virtual ~FactoryCreator_141ae27b0();
    virtual void* Create();
};

FactoryManager_141ae27b0* FUN_141ae5e10();
FactoryCreator_141ae27b0* FUN_141ae43c0(FactoryManager_141ae27b0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_141ae27b0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_141ae27b0* creator = FUN_141ae43c0(FUN_141ae5e10(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_141ae27b0

// @f4 0x141ae27f0
namespace f4m_141ae27f0 {
// One node of the list: the forward and backward links plus its item.
// src: reasoned name
struct ListNode
{
    ListNode* next;  // 0x00
    ListNode* prev;  // 0x08
    void* item;      // 0x10
};

// A list that owns a self-linked sentinel node.  src: reasoned name
struct LinkedList
{
    ListNode* head;  // 0x00

    bool Init();
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

// Allocates a block from the engine heap (the debug check reports an unexpected
// heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

// Allocates the sentinel node and links it to itself.
// src: reasoned name
bool LinkedList::Init()
{
    ListNode* node = (ListNode*)AllocBlock(sizeof(ListNode));
    this->head = node;
    if (node)
    {
        node->next = node;
        this->head->prev = this->head;
    }
    return this->head != 0;
}
}   // namespace f4m_141ae27f0

// @f4 0x141ae2850
namespace f4m_141ae2850 {
class BSNullImplAudio;

int FUN_141ae2850(const BSNullImplAudio*)
{
    return 0;
}
}   // namespace f4m_141ae2850

// @f4 0x141ae2860
namespace f4m_141ae2860 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Capture
{
    void* target;
};

struct CaptureStorage
{
    void* dispatch;
    void* allocator;
    Capture capture;
};

struct CaptureFactory
{
    CaptureStorage* FUN_141ae2860(const Capture& source);
};

CaptureStorage* CaptureFactory::FUN_141ae2860(const Capture& source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CaptureStorage* storage = static_cast<CaptureStorage*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(CaptureStorage), 0, false));
    if (storage)
    {
        Capture* capture = &storage->capture;
        if (capture)
            *capture = source;
    }
    return storage;
}
}   // namespace f4m_141ae2860

// @f4 0x141ae28c0
namespace f4m_141ae28c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae28c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae28c0

// @f4 0x141ae2900
namespace f4m_141ae2900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2900(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2900

// @f4 0x141ae2940
namespace f4m_141ae2940 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2940(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2940

// @f4 0x141ae2980
namespace f4m_141ae2980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2980(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2980

// @f4 0x141ae29c0
namespace f4m_141ae29c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae29c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae29c0

// @f4 0x141ae2a00
namespace f4m_141ae2a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2a00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a00

// @f4 0x141ae2a40
namespace f4m_141ae2a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2a40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a40

// @f4 0x141ae2a80
namespace f4m_141ae2a80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2a80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2a80

// @f4 0x141ae2ac0
namespace f4m_141ae2ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2ac0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2ac0

// @f4 0x141ae2b00
namespace f4m_141ae2b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2b00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b00

// @f4 0x141ae2b40
namespace f4m_141ae2b40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2b40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b40

// @f4 0x141ae2b80
namespace f4m_141ae2b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2b80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2b80

// @f4 0x141ae2bc0
namespace f4m_141ae2bc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2bc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2bc0

// @f4 0x141ae2c00
namespace f4m_141ae2c00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141ae2c00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141ae2c00

// @f4 0x141ae2c50
namespace f4m_141ae2c50 {
struct RenderCommand {
    char pad0[4];
    uint16_t word4;
    char pad6[0x22];
    RenderCommand* next;
    char pad30[8];
    uint32_t key;
    uint32_t flags;
};

class RenderCommandList {
public:
    RenderCommand* head;
    void PushBack(RenderCommand* cmd);
};

extern RenderCommandList DAT_145b0d238;

void FUN_141ae2c50(RenderCommand* cmd) {
    if ((cmd->flags & 0x7fffffff) != 0x17) {
        RenderCommand* node = DAT_145b0d238.head;
        bool done = false;
        while (!done) {
            if (!node)
                done = true;
            else {
                if (node->key == cmd->key) {
                    uint32_t type = node->flags & 0x7fffffff;
                    if (type == (cmd->flags & 0x7fffffff)) {
                        if (type == 0x12 && node->word4 == 0x18)
                            node->flags = (node->flags & 0x80000018) | 0x18;
                        else
                            node->flags = node->flags & 0x80000000;
                    }
                }
                node = node->next;
            }
        }
    }
    DAT_145b0d238.PushBack(cmd);
}
}   // namespace f4m_141ae2c50

// @f4 0x141ae2cd0
namespace f4m_141ae2cd0 {
void FUN_141b138c0(void);

void FUN_141ae2cd0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_141ae2cd0

// @f4 0x141ae2d10
namespace f4m_141ae2d10 {
// src: RTTI (class key)
class BSAudio;

// class key unknown (no RTTI)
class BSFixedString;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> BSAudioFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSAudio>* FUN_141ae43c0(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<BSAudioFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSAudioFactoryManager* FUN_141ae5e10();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSAudio with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Destroy(BSFixedString& key, BSAudio* object)
{
    IBSTCreator<BSAudio>* factory = BSTSingletonImplicit<BSAudioFactoryManager>::FUN_141ae5e10()->FUN_141ae43c0(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_141ae2d10

// @f4 0x141ae2d50
namespace f4m_141ae2d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141ae2d50(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141ae2d50

// @f4 0x141ae2df0
namespace f4m_141ae2df0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_141ae2df0(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2df0

// @f4 0x141ae2e80
namespace f4m_141ae2e80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_141ae2e80(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2e80

// @f4 0x141ae2f50
namespace f4m_141ae2f50 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Reference-counted block whose count is the first word.
struct RefCountedBlock {
    long refCount;
};

// Holder of one reference: the counted block at offset 8 and a second pointer at offset 0x10.
struct ReferenceHolder {
    uint64_t field_0;
    RefCountedBlock* block;
    void* field_10;
};

// Drops the holder's reference and clears the holder's second pointer. The block is freed when its count reaches zero.
void FUN_141ae2f50(ReferenceHolder* holder)
{
    RefCountedBlock* block = holder->block;
    holder->field_10 = nullptr;
    if (block != nullptr && _InterlockedDecrement(&block->refCount) == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, 0);
    }
}
}   // namespace f4m_141ae2f50

// @f4 0x141ae2ff0
namespace f4m_141ae2ff0 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<24>*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BSISoundDescriptor {
public:
    struct Resolution {
        unsigned char resolutionData[0x30];
        BSTArray<unsigned char, BSTSmallArrayHeapAllocator<24> > extraData;
    };
};

struct SoundPlaybackSettings {
    int index;
    unsigned char volume;
    unsigned char frequency;
    unsigned short settings;
    bool enabled;
    unsigned char playbackState[7];

};

struct BSMultisoundComponent {
    BSISoundDescriptor::Resolution sound;
    SoundPlaybackSettings playback;
};

template<>
// src: PC_PDB_2019 0x141ae2ff0
void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSMultisoundComponent* next = static_cast<BSMultisoundComponent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSMultisoundComponent();
}
}   // namespace f4m_141ae2ff0
