// src/f4staging/f4blk_140030000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <wchar.h>
#include <new>
#include <cstdint>

// @f4 0x140039000
namespace f4m_140039000 {
struct ArrayOwner {
    void* prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" {
void FUN_141b41e60(uint64_t* item);
void FUN_141b114b0(ArrayOwner* owner);
void FUN_141b10fc0(BSTArrayBase* array);
}

void FUN_140039000(ArrayOwner* owner)
{
    uint64_t* item = static_cast<uint64_t*>(owner->allocator.data);
    if (item) {
        uint32_t size = owner->array.size;
        if (size) {
            size_t remaining = size;
            do {
                FUN_141b41e60(item);
                ++item;
            } while (--remaining);
        }
        FUN_141b114b0(owner);
        owner->array.size = 0;
    }
    FUN_141b10fc0(&owner->array);
}
}   // namespace f4m_140039000

// @f4 0x1400390c0
namespace f4m_1400390c0 {
struct FixedString
{
    const void* entry;
};

struct StringPage
{
    FixedString entries[32];
    StringPage* next;
};

struct StringQueue;

void FUN_141b41e60(FixedString* string);
void FUN_141b138c0(StringQueue* queue, StringPage* page);
void FUN_141b13890(StringQueue* queue);

struct StringQueue
{
    void* allocator;
    StringPage* firstPage;
    StringPage** tailLink;
    StringPage* lastPage;
    StringPage* freePages;
    FixedString* end;
    FixedString* begin;
    uint32_t size;

    void ResetPointers(StringPage** head)
    {
        end = 0;
        begin = 0;
        tailLink = head;
        lastPage = 0;
    }

    void ReleasePage(StringPage* page, StringPage* next, StringPage** head)
    {
        if (page == lastPage)
            ResetPointers(head);
        else
            begin = next->entries;
        FUN_141b138c0(this, page);
        *head = next;
    }
};

void FUN_1400390c0(StringQueue* queue)
{
    if (queue->size)
    {
        StringPage** head = &queue->firstPage;
        do
        {
            FUN_141b41e60(queue->begin);
            StringPage* page = *head;
            if (++queue->begin >= page->entries + 32)
                queue->ReleasePage(page, page->next, head);
        } while (--queue->size);
    }

    StringPage** head = &queue->firstPage;
    while (*head)
    {
        StringPage& page = *queue->firstPage;
        StringPage* releasedPage = *head;
        StringPage* next = page.next;
        if (&page == queue->lastPage)
            queue->ResetPointers(head);
        else
            queue->begin = next->entries;
        FUN_141b138c0(queue, releasedPage);
        *head = next;
    }

    queue->lastPage = 0;
    queue->end = 0;
    queue->begin = 0;
    queue->tailLink = head;
    while (queue->freePages)
    {
        StringPage* next = queue->freePages->next;
        FUN_141b138c0(queue, queue->freePages);
        queue->freePages = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_1400390c0

// @f4 0x1400391f0
namespace f4m_1400391f0 {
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

void FUN_14003aa60(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1400391f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14003aa60(entry, &entry->owner);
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
}   // namespace f4m_1400391f0

// @f4 0x140039450
namespace f4m_140039450 {
extern "C" {
    void FUN_141b41e60(void* p);
}

void FUN_140039450(void* self)
{
    FUN_141b41e60((char*)self + 8);
    FUN_141b41e60(self);
}
}   // namespace f4m_140039450

// @f4 0x140039470
namespace f4m_140039470 {
extern "C" {
    void FUN_14003b0a0(void* a, void* b, int c);
}

void* FUN_140039470(void* self, void* a2)
{
    FUN_14003b0a0(self, a2, 0);
    return self;
}
}   // namespace f4m_140039470

// @f4 0x140039550
namespace f4m_140039550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140038f90(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_140039550(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_140038f90(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_140039550

// @f4 0x1400395a0
namespace f4m_1400395a0 {
extern "C" {
    void FUN_1400395c0(void* self);
}

void* FUN_1400395a0(void* self)
{
    FUN_1400395c0(self);
    return self;
}
}   // namespace f4m_1400395a0

// @f4 0x1400395c0
namespace f4m_1400395c0 {
extern "C" {
bool __fastcall FUN_14003b0a0(void* self, const char* str, size_t minSize);
}

struct BSStringT_1400395c0 {
    uint8_t kBuf[0x108];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_1400395c0& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x1400395c0
BSStringT_1400395c0& BSStringT_1400395c0::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            FUN_14003b0a0(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            FUN_14003b0a0(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_1400395c0

// @f4 0x140039750
namespace f4m_140039750 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140038f90(void* object);

void* FUN_140039750(void* object, unsigned int flags)
{
    FUN_140038f90(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140039750

// @f4 0x1400397b0
namespace f4m_1400397b0 {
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

// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* FUN_1400397b0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry::FUN_1400397b0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1400397b0

// @f4 0x140039800
namespace f4m_140039800 {
class DynamicIdleDataSingletonHelper {
public:
    void* FUN_140039800(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140039320(void* object);

void* DynamicIdleDataSingletonHelper::FUN_140039800(unsigned int flags)
{
    FUN_140039320(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140039800

// @f4 0x140039860
namespace f4m_140039860 {
extern "C" {
    void FUN_141b41e60(void* p);
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

void* FUN_140039860(void* self, uint32_t b)
{
    FUN_141b41e60((char*)self + 8);
    FUN_141b41e60(self);
    if (b & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140039860

// @f4 0x1400398d0
namespace f4m_1400398d0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400398d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown1400398d0Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown1400398d0ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown1400398d0Array {
public:
    Unknown1400398d0Item* Data() const { return static_cast<Unknown1400398d0Item*>(allocator.data); }

    uint32_t Push(const Unknown1400398d0Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown1400398d0Array::Push(const Unknown1400398d0Item& item)
{
    Unknown1400398d0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1400398d0ItemSize);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown1400398d0Item(item);
    }
    return index;
}
}   // namespace f4m_1400398d0

// @f4 0x140039980
namespace f4m_140039980 {
extern const void* DAT_142c49db8;
extern const void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_141b41e40(void* a1, const void* a2);

struct Functor_140039980 {
    const void* vftable;
    void* allocator;
};

uint32_t FUN_140039980(void* a1, const void* a2) {
    Functor_140039980 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = a1;
    uint32_t idx = FUN_141b10d80(static_cast<char*>(a1) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(a1) + 0x10), 8);
    functor.vftable = &DAT_142c496c8;
    char* elem = *reinterpret_cast<char**>(static_cast<char*>(a1) + 8) + static_cast<uint64_t>(idx) * 8;
    if (elem) {
        FUN_141b41e40(elem, a2);
    }
    return idx;
}
}   // namespace f4m_140039980

// @f4 0x140039cd0
namespace f4m_140039cd0 {
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);

struct Owner;
void FUN_140039a00(Owner* owner, void* entry);

// One entry of the chunked array.
struct Entry
{
    void* value;
};

// A chunk holds 32 entries followed by the link to the next chunk.
struct Chunk
{
    Entry entries[32];
    Chunk* next;
};

// Position inside the chunked array: an entry plus the chunk holding it.
struct Iterator
{
    Entry* entry;
    Chunk* chunk;

    Iterator(Entry* position, Chunk* holder) : entry(position), chunk(holder) {}


};

// Read-only position used while walking the array.
struct Cursor
{
    Entry* entry;
    Chunk* chunk;

    Cursor(const Iterator& other) : entry(other.entry), chunk(other.chunk) {}

    bool operator!=(const Cursor& other) const { return entry != other.entry; }

    Cursor& operator++()
    {
        ++entry;
        if (entry >= chunk->entries + 32)
        {
            chunk = chunk->next;
            if (chunk != 0)
                entry = chunk->entries;
        }
        return *this;
    }
};

// A chunked array (deque-like) of entries.
struct ChunkedArray
{
    void* unk00;
    Chunk* firstChunk;
    void* unk10;
    Chunk* lastChunk;
    void* unk20;
    Entry* lastEntry;
    Entry* firstEntry;

    Iterator Begin()
    {
        return firstEntry == lastEntry ? Iterator(End().entry, 0) : Iterator(firstChunk != 0 ? firstEntry : 0, firstChunk);
    }

    Iterator End()
    {
        Entry* position = lastEntry;
        if (lastChunk != 0 && position >= lastChunk->entries + 32)
        {
            Chunk* following = lastChunk->next;
            if (following != 0)
                position = following->entries;
        }
        return Iterator(position, lastChunk);
    }
};

struct Owner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* lock;
};


// Holds a lock for the duration of a scope.
struct LockScope
{
    void* lock;

    void Enter(void* target)
    {
        lock = target;
        FUN_141b109b0(lock);
    }
    void Leave()
    {
        if (lock != 0)
            FUN_141b10c00(lock);
    }
};

// Passes every entry of the array to the owner while the owner's lock is held.
void FUN_140039cd0(Owner* owner, ChunkedArray* array)
{
    LockScope scope;
    scope.Enter(&owner->lock);
    for (Cursor it = array->Begin(), end = array->End(); it != end; ++it)
    {
        FUN_140039a00(owner, it.entry);
    }
    scope.Leave();
}
}   // namespace f4m_140039cd0

// @f4 0x140039dd0
namespace f4m_140039dd0 {
struct Outer {
    uint64_t f0;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

uint32_t FUN_140039dd0(Outer* self)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    return self->array.AddUninitialized(f, count, 0x10);
}
}   // namespace f4m_140039dd0

// @f4 0x140039e10
namespace f4m_140039e10 {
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

// BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTArray<DynamicIdleDataSingletonHelper::FileInfo,BSTArrayHeapAllocator>*>>
struct UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140039e10(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntryAllocator::FUN_140039e10(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSTArrayDynamicIdleDataSingletonHelper_FileInfoBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace f4m_140039e10

// @f4 0x140039eb0
namespace f4m_140039eb0 {
extern "C" void FUN_141b41e60(void* member);

void FUN_140039eb0(BSTArrayHeapAllocator* array, bool releaseStorage)
{
    uint64_t* item = static_cast<uint64_t*>(array->data);
    if (item) {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(array + 1);
        uint32_t count = base->size;
        if (count) {
            size_t remaining = count;
            do {
                FUN_141b41e60(item + 1);
                FUN_141b41e60(item);
                item += 2;
            } while (--remaining);
        }

        if (releaseStorage)
            array->Deallocate();

        base->size = 0;
    }
}
}   // namespace f4m_140039eb0

// @f4 0x140039f30
namespace f4m_140039f30 {
struct PointerArrayOwner {
    uint64_t prefix;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" {
void FUN_141b41e60(void** item);
void FUN_141b114b0(PointerArrayOwner* self);
}

// src: Clears the pointer array and optionally releases its storage.
void ClearPointerArray(PointerArrayOwner* self, bool releaseStorage)
{
    void** item = static_cast<void**>(self->allocator.data);
    if (item) {
        uint32_t count = self->array.size;
        if (count) {
            size_t remaining = count;
            do {
                FUN_141b41e60(item);
                ++item;
            } while (--remaining);
        }

        if (releaseStorage) {
            FUN_141b114b0(self);
        }
        self->array.size = 0;
    }
}
}   // namespace f4m_140039f30

// @f4 0x140039fa0
namespace f4m_140039fa0 {
// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140039fa0
template <>
void BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Clear(bool freePages)
{
    while (size) {
        front->~BSFixedString();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSFixedString*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140039fa0
