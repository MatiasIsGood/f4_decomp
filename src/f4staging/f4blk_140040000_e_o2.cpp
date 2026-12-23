// src/f4staging/f4blk_140040000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x14004e010
namespace f4m_14004e010 {
class BSScrapArrayAllocator {};
struct Outer { char pad[8]; void* data; uint32_t count; uint32_t f14; BSTArrayBase array; };
uint32_t FUN_14004e010(Outer* self, uint32_t* value)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 4);
    if (idx != 0xFFFFFFFFu) {
        uint32_t* slot = &((uint32_t*)self->data)[idx];
        if (slot) *slot = *value;
    }
    return idx;
}
}   // namespace f4m_14004e010

// @f4 0x14004e070
namespace f4m_14004e070 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14004e070(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14004e070

// @f4 0x14004e0d0
namespace f4m_14004e0d0 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t FUN_14004e0d0(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::FUN_14004e0d0(const BSTTupleBGSKeywordUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(item);
    }
    return index;
}
}   // namespace f4m_14004e0d0

// @f4 0x14004e140
namespace f4m_14004e140 {
// BGSMod::Attachment::Instance
struct BGSMod_Attachment_Instance {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSMod_Attachment_Instance& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSMod_Attachment_InstanceArrayScrap::Add(const BGSMod_Attachment_Instance& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Attachment_Instance));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMod_Attachment_Instance*>(data)[index]) BGSMod_Attachment_Instance(item);
    }
    return index;
}
}   // namespace f4m_14004e140

// @f4 0x14004e1b0
namespace f4m_14004e1b0 {
extern "C" void* FUN_14004e9c0(void*);
struct S { char pad[0x38]; uint32_t field38; };
uint32_t FUN_14004e1b0(S* self, uint64_t* value)
{
    uint64_t* p = (uint64_t*)FUN_14004e9c0(self);
    if (p) { p[0] = value[0]; p[1] = value[1]; }
    return self->field38 - 1;
}
}   // namespace f4m_14004e1b0

// @f4 0x14004e1f0
namespace f4m_14004e1f0 {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(uint) */);
}
}   // namespace f4m_14004e1f0

// @f4 0x14004e230
namespace f4m_14004e230 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSKeywordUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
}
}   // namespace f4m_14004e230

// @f4 0x14004e270
namespace f4m_14004e270 {
struct BGSMod_Attachment_Instance;  // BGSMod::Attachment::Instance
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Instance, BSScrapArrayAllocator>
struct BGSMod_Attachment_InstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Attachment_InstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSMod::Attachment::Instance) */);
}
}   // namespace f4m_14004e270

// @f4 0x14004e320
namespace f4m_14004e320 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14004e320();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14004e320() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14004e320

// @f4 0x14004e390
namespace f4m_14004e390 {
extern "C" void FUN_141b114b0(void*);
struct S { char pad[8]; void* field08; char pad10[8]; uint32_t field18; };
void FUN_14004e390(S* self, uint8_t flag)
{
    if (self->field08) {
        if (flag)
            FUN_141b114b0(self);
        self->field18 = 0;
    }
}
}   // namespace f4m_14004e390

// @f4 0x14004e3c0
namespace f4m_14004e3c0 {
extern "C" void FUN_141b114b0(void* a);

void FUN_14004e3c0(char* self, bool b)
{
    if (*(void**)(self + 8)) {
        if (b)
            FUN_141b114b0(self);
        *(uint32_t*)(self + 0x18) = 0;
    }
}
}   // namespace f4m_14004e3c0

// @f4 0x14004e3f0
namespace f4m_14004e3f0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_14004e3f0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_14004e3f0

// @f4 0x14004e540
namespace f4m_14004e540 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BGSMod::Attachment::Instance (16 bytes, read from the page size).  src: reasoned
struct BGSMod_Attachment_InstanceItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSMod_Attachment_InstanceItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSMod_Attachment_InstanceItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_14004e540

// @f4 0x14004e630
namespace f4m_14004e630 {
struct Object
{
    void* allocation;
    uint32_t size;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* counter);

void FUN_14004e630(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(allocation, false);
    }
    object->allocation = NULL;
    object->size = 0;
}
}   // namespace f4m_14004e630

// @f4 0x14004e6a0
namespace f4m_14004e6a0 {
// addr: 0x14004e6a0
// src: PC_PDB_2019 0x14004e6a0
// src: public symbol name BGSMod::Container::GetData, PC_PDB_2019 0x14004e6a0

struct SectionHeader_14004e6a0
{
    uint8_t bytes[4];

    uint32_t Word() const { return *(const uint32_t*)this; }
    uint32_t Size() const { return Word() & 0xFFFFFF; }
    uint32_t Count() const { return (Word() >> 4) & 0xFFFFF; }
    uint8_t Type() const { return bytes[3]; }
};

struct Data_14004e6a0
{
    void* AttachmentA;              // 0x00
    void* PropertyModA;             // 0x08
    uint32_t uiAttachmentCount;     // 0x10
    uint32_t uiPropertyModCount;    // 0x14
};

struct Container_14004e6a0
{
    uint8_t* pData;                 // 0x00
    uint32_t uiHeaderOffset;        // 0x08

    void* FindSection(uint8_t type, uint32_t& count) const
    {
        void* result;
        uint8_t* base = pData;
        if (base)
        {
            const SectionHeader_14004e6a0* hdr = (const SectionHeader_14004e6a0*)(base + uiHeaderOffset);
            if (hdr)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i, ++hdr)
                {
                    uint8_t t = hdr->Type();
                    if (t == type)
                    {
                        result = base + offset;
                        count = hdr->Count();
                        goto done;
                    }
                    if (t == 0xFF)
                        break;
                    offset += hdr->Size();
                }
            }
        }
        result = 0;
        count = 0;
    done:
        return result;
    }

    Data_14004e6a0& FUN_14004e6a0(Data_14004e6a0& arDest) const;
};

Data_14004e6a0& Container_14004e6a0::FUN_14004e6a0(Data_14004e6a0& arDest) const
{
    arDest.AttachmentA = FindSection(0, arDest.uiAttachmentCount);
    arDest.PropertyModA = FindSection(1, arDest.uiPropertyModCount);
    return arDest;
}
}   // namespace f4m_14004e6a0

// @f4 0x14004e770
namespace f4m_14004e770 {
uint64_t FUN_14004e6a0(uint64_t);

uint64_t FUN_14004e770(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xc6);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1b) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 1);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3e);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1c) = ((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 1) & 1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3a);
    *reinterpret_cast<uint8_t*>(arg2 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3b);
    *reinterpret_cast<uint8_t*>(arg2 + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((arg1 + 0x88) + 0x3c);
    *reinterpret_cast<uint8_t*>(arg2 + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    FUN_14004e6a0((arg1 + 0x88));
    return arg2;
}
}   // namespace f4m_14004e770

// @f4 0x14004e7f0
namespace f4m_14004e7f0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_14004e7f0(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_14004e7f0

// @f4 0x14004e8d0
namespace f4m_14004e8d0 {
struct ArrayStorage
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

void FUN_141b10d10(uint32_t* size, void* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

void FUN_14004e8d0(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->size)
    {
        if (array->entries)
            array->size = 0;
    }
    else
    {
        FUN_141b10d10(&array->size, array->entries, first, first + count,
                      array->size - first - count, 16);
        array->size -= count;
    }
}
}   // namespace f4m_14004e8d0

// @f4 0x14004e940
namespace f4m_14004e940 {
struct QueueRecord
{
    uint64_t firstWord;
    uint64_t secondWord;
};

struct QueueNode
{
    QueueRecord records[32];
    QueueNode* next;
};

struct NodeQueue
{
    void* allocator;
    QueueNode* front;
    QueueNode** tailLink;
    QueueNode* last;
    QueueNode* freeList;
    QueueRecord* writePosition;
    QueueRecord* readPosition;
};

void FUN_141b138c0(NodeQueue* queue);

void FUN_14004e940(NodeQueue* queue, bool releaseNode)
{
    QueueNode*& front = queue->front;
    const unsigned shouldRelease = releaseNode;
    QueueNode* node = front;
    QueueNode* next = node->next;
    if (node == queue->last)
    {
        queue->tailLink = &front;
        queue->writePosition = 0;
        queue->readPosition = 0;
        queue->last = 0;
    }
    else
    {
        queue->readPosition = reinterpret_cast<QueueRecord*>(next);
    }

    if (static_cast<uint8_t>(shouldRelease))
    {
        FUN_141b138c0(queue);
        front = next;
    }
    else
    {
        node->next = queue->freeList;
        QueueNode* recycled = front;
        front = next;
        queue->freeList = recycled;
    }
}
}   // namespace f4m_14004e940

// @f4 0x14004e9c0
namespace f4m_14004e9c0 {
struct Pool_14004e9c0;

extern "C" void* FUN_141b138a0(Pool_14004e9c0* pool, unsigned int size);

struct Block_14004e9c0
{
    unsigned char data[0x200];
    Block_14004e9c0* next;
};

struct Pool_14004e9c0
{
    unsigned char header[0x10];
    Block_14004e9c0** tail;
    Block_14004e9c0* current;
    Block_14004e9c0* recycled;
    unsigned char* cursor;
    Block_14004e9c0* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_14004e9c0(Pool_14004e9c0* pool)
{
    Block_14004e9c0* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x200)
    {
        Block_14004e9c0* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_14004e9c0*)FUN_141b138a0(pool, 0x208);
        }
        if (fresh != 0)
        {
            Block_14004e9c0** link = &fresh->next;
            *link = 0;
            Block_14004e9c0** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x10;
    return result;
}
}   // namespace f4m_14004e9c0

// @f4 0x14004ea50
namespace f4m_14004ea50 {
extern "C" void FUN_14004eb70(void* a);

bool FUN_14004ea50(uint32_t* self)
{
    bool empty = (*(uint32_t*)((char*)self + 8) == 0);
    if (empty)
        FUN_14004eb70(self);
    return empty;
}
}   // namespace f4m_14004ea50

// @f4 0x14004eaa0
namespace f4m_14004eaa0 {
class BSDataBufferHeapAllocator;

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x14004eaa0
template <>
char* BSTDataBuffer<2, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14004eaa0

// @f4 0x14004eb70
namespace f4m_14004eb70 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);

struct Buffer_14004eb70
{
    uint32_t* data;   
    uint32_t count;   
};

void FUN_14004eb70(Buffer_14004eb70* buffer, uint32_t count)
{
    if (count == 0)
        return;

    buffer->count = count;

    uint32_t size = count + 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    uint32_t* data = (uint32_t*)FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    buffer->data = data;

    uint32_t* end;
    if (data)
        end = (uint32_t*)((uint8_t*)data + buffer->count);
    else
        end = 0;

    if (end)
        *end = 0xff000000;

    uint32_t* tail = end + 1;
    if (tail)
        *tail = 0xff000000;
}
}   // namespace f4m_14004eb70

// @f4 0x14004ec50
namespace f4m_14004ec50 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14004ec50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14004ec50

// @f4 0x14004eca0
namespace f4m_14004eca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14004eca0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14004eca0

// @f4 0x14004ecf0
namespace f4m_14004ecf0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// A buffer prefixed with its size.
struct SizedBuffer {
    explicit SizedBuffer(uint32_t size) : size(size) {}

    uint32_t size;
    char data[4];
};

struct BufferSource {
    uint8_t unk00[0x2b8];
    uint32_t dataSize;
};

void FUN_140131a50(BufferSource* source, void* data);

// Allocates a size-prefixed copy buffer for the source and fills it.
SizedBuffer* FUN_14004ecf0(BufferSource* source) {
    uint32_t size = source->dataSize;
    void* memory = GetMemoryManager().Allocate(static_cast<size_t>(size) + 4, 0, false);
    SizedBuffer* buffer = memory ? new (memory) SizedBuffer(size) : 0;
    FUN_140131a50(source, buffer->data);
    return buffer;
}
}   // namespace f4m_14004ecf0

// @f4 0x14004edf0
namespace f4m_14004edf0 {
// Runs the query over the scratch record.  src: reasoned name
extern "C" int FUN_14004f6f0(void* aRecord, void* aObject);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x800];
    unsigned int m_u800;  // 0x800
};

// Runs the query when the object is present.
// src: reasoned name
int FUN_14004edf0(void* aObject)
{
    if (aObject != NULL)
    {
        Scratch scratch;
        scratch.m_u800 = 0;
        return FUN_14004f6f0(&scratch, aObject);
    }
    return 0;
}
}   // namespace f4m_14004edf0

// @f4 0x14004ee30
namespace f4m_14004ee30 {
extern "C" void FUN_14004fc60(void* a);

struct EE_S { uint64_t a; uint32_t b; uint32_t c; void* d; };

void FUN_14004ee30(void* p)
{
    EE_S s;
    s.a = 0;
    s.b = 0;
    s.d = p;
    FUN_14004fc60(&s);
}
}   // namespace f4m_14004ee30
