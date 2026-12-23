// src/f4staging/f4blk_140420000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdarg.h>
#include <xmmintrin.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14042e040
namespace f4m_14042e040 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_1404272c0(HashEntry* destination, HashEntry* source);
extern void FUN_14042a920(HashEntry* entry);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* FUN_14042e040(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                FUN_1404272c0(current, next);
                if (next < current)
                    ++current;
            }
            FUN_14042a920(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_14042e040

// @f4 0x14042e150
namespace f4m_14042e150 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14042e150(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::FUN_14042e150(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkActorValueEvents_ActorValueChangedEvent*));
    size -= count;
}
}   // namespace f4m_14042e150

// @f4 0x14042e1b0
namespace f4m_14042e1b0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14042e1b0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSAnimationGraphEventPtrArray::FUN_14042e1b0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBSAnimationGraphEvent*));
    size -= count;
}
}   // namespace f4m_14042e1b0

// @f4 0x14042e210
namespace f4m_14042e210 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14042e210(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::FUN_14042e210(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_CountChangedEvent*));
    size -= count;
}
}   // namespace f4m_14042e210

// @f4 0x14042e270
namespace f4m_14042e270 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14042e270(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkActivation_EventPtrArray::FUN_14042e270(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkActivation_Event*));
    size -= count;
}
}   // namespace f4m_14042e270

// @f4 0x14042e2d0
namespace f4m_14042e2d0 {
struct ListNode
{
    ListNode* next;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void FUN_141bb7480(uint32_t* value, ListNode* node);

uint64_t FUN_14042e2d0(Object* object)
{
    ListNode* node = object->first;
    ListNode* nextNode = node->next;
    object->first = nextNode;
    if (nextNode != NULL)
        nextNode->unknown008 = 0;
    else
        object->unknown008 = 0;
    uint64_t result = node->unknown010;
    node->unknown010 = 0;
    FUN_141bb7480(&object->unknown010, node);
    --object->unknown010;
    return result;
}
}   // namespace f4m_14042e2d0

// @f4 0x14042e320
namespace f4m_14042e320 {
struct Block_14042e320 {
    uint64_t raw[0x700 / 8];
    Block_14042e320* next;
};

struct BlockQueue_14042e320 {
    uint64_t unk00;
    Block_14042e320* head;
    Block_14042e320** tailPtr;
    Block_14042e320* tail;
    Block_14042e320* freeList;
    uint64_t unk28;
    Block_14042e320* cur;

    void FUN_141b138c0(Block_14042e320* blk);
    void FUN_14042e320(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_14042e320::FUN_14042e320(bool freeBlock) {
    Block_14042e320* blk = head;
    Block_14042e320* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_14042e320

// @f4 0x14042e3a0
namespace f4m_14042e3a0 {
struct UnkMap_14042e3a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14041a410(UnkMap_14042e3a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14042e3a0(UnkMap_14042e3a0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14041a410(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14042e3a0

// @f4 0x14042e3f0
namespace f4m_14042e3f0 {
class BSPortal;

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x14042e3f0
template <>
BSPortal* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSPortal*>* pkPos = (NiTListItem<BSPortal*>*)kPos;
    if (pkPos == m_pkHead)
    {
        kPos = pkPos->m_pkNext;
        return RemoveHead();
    }
    if (pkPos == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSPortal*>* pkPrev = pkPos->m_pkPrev;
    NiTListItem<BSPortal*>* pkNext = pkPos->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSPortal* element = pkPos->m_element;
    FreeNode(pkPos);
    return element;
}
}   // namespace f4m_14042e3f0

// @f4 0x14042e4c0
namespace f4m_14042e4c0 {
extern "C" {
void FUN_141bb7480(void* counter, void* node);
}

struct Node {
    void* prev;
    Node* next;
    void* payload;
};

struct List {
    void* first;
    Node* current;
    uint32_t count;
};

// FUN_14042e4c0: unlink the current node and return its payload.
void* FUN_14042e4c0(List* self)
{
    void* zero = nullptr;
    Node* node = self->current;
    Node* next = node->next;
    self->current = next;
    if (next) {
        next->prev = zero;
    } else {
        self->first = zero;
    }
    void* payload = node->payload;
    node->payload = zero;
    FUN_141bb7480(&self->count, node);
    --self->count;
    return payload;
}
}   // namespace f4m_14042e4c0

// @f4 0x14042e540
namespace f4m_14042e540 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x700];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14042e540(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x700) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x708);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace f4m_14042e540

// @f4 0x14042e5d0
namespace f4m_14042e5d0 {
// Does nothing (an empty override or callback).
void FUN_14042e5d0()
{
}
}   // namespace f4m_14042e5d0

// @f4 0x14042e5e0
namespace f4m_14042e5e0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void FUN_140423a50(unsigned __int64, Object*);

void FUN_14042e5e0(Object* apThis)
{
	FUN_140423a50(apThis->u20, apThis);
}
}   // namespace f4m_14042e5e0

// @f4 0x14042e5f0
namespace f4m_14042e5f0 {
class FixedStringBuffer256;
int FUN_14042f620(FixedStringBuffer256* output, const char* format, va_list args);

// src: the formatting helper assigns the formatted text to a 256-byte inline buffer.
int FormatFixedString256(FixedStringBuffer256* output, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = FUN_14042f620(output, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_14042e5f0

// @f4 0x14042e620
namespace f4m_14042e620 {
struct __declspec(align(16)) Block16_14042e620 { float v[4]; };

struct Buffer_14042e620
{
    char pad00[8];
    char* data;             // 0x08
    uint32_t capacity;      // 0x10
    uint32_t used;          // 0x14

    void FUN_14042e620(const void* src, uint32_t size, uint32_t extra);
};

void FUN_140d0a110(Buffer_14042e620* buf, uint32_t newSize);
void FUN_140d09eb0(Buffer_14042e620* buf, const void* src, uint32_t size, uint32_t align, uint32_t extra);

void Buffer_14042e620::FUN_14042e620(const void* src, uint32_t size, uint32_t extra)
{
    if (size == 16)
    {
        Block16_14042e620 value;
        memcpy(&value, src, 16);
        uint32_t newUsed = used + size;
        if (newUsed > capacity)
            FUN_140d0a110(this, newUsed);
        memcpy(data + used, &value, 16);
        used = newUsed;
    }
    else
    {
        FUN_140d09eb0(this, src, size, 4, extra);
    }
}
}   // namespace f4m_14042e620

// @f4 0x14042e690
namespace f4m_14042e690 {
// src: PC_PDB_2019 0x14042e690 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_14042e690(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    t0 = *(uint64_t*)(a1 + 0x8);
    t1 = ((uint64_t*)(self + 0x8))[0];
    if ((t0 != t1)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(uint8_t*)t0);
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)(uint8_t*)t1);
            if ((r2 == 0)) {
                if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                    FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t1, false);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_14042e690

// @f4 0x14042e700
namespace f4m_14042e700 {
struct _14042e700_StaticString {
    char buf[0x100];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_14042e700(const char* src, size_t maxLen);
};


bool _14042e700_StaticString::Set_14042e700(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x100;
        if (maxLen > 0x100) {
            maxLen = 0x100;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_14042e700

// @f4 0x14042e820
namespace f4m_14042e820 {
// Does nothing (an empty override or callback).
void FUN_14042e820()
{
}
}   // namespace f4m_14042e820

// @f4 0x14042e830
namespace f4m_14042e830 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042e830 {
    uint8_t unknown0[32];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14042e830(Owner_14042e830* p, bool value) { p->value = value; }
}   // namespace f4m_14042e830

// @f4 0x14042e850
namespace f4m_14042e850 {
// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uint, BSTSmallArrayHeapAllocator<16>>
struct UintArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UintArraySmall16::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(uint) */);
}
}   // namespace f4m_14042e850

// @f4 0x14042e890
namespace f4m_14042e890 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14042e890(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14042e890(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14042e890

// @f4 0x14042e950
namespace f4m_14042e950 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14042e950(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14042e950

// @f4 0x14042eaf0
namespace f4m_14042eaf0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_14042b400(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14042eaf0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14042b400(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14042eaf0

// @f4 0x14042ec40
namespace f4m_14042ec40 {
// FUN_14042ec40: inserts a_value under a 16-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void FUN_141b107a0(HashCode* a_out, unsigned int a_key, int a_unk);

struct ShortKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool FUN_140422a40(ShortKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned short* a_key,
                   void* a_value, bool* a_inserted);
void FUN_14042db50(ShortKeyMap* a_map);

void FUN_14042ec40(ShortKeyMap* a_map, unsigned short* a_key, void* a_value)
{
    HashCode hash;
    FUN_141b107a0(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!FUN_140422a40(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        FUN_14042db50(a_map);
    }
}
}   // namespace f4m_14042ec40

// @f4 0x14042ecd0
namespace f4m_14042ecd0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14042ecd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140422bd0(HashMap_14042ecd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14042dc60(HashMap_14042ecd0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14042ecd0(HashMap_14042ecd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140422bd0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14042dc60(map);
    }
}
}   // namespace f4m_14042ecd0

// @f4 0x14042ed60
namespace f4m_14042ed60 {
class ActorValueInfo;
class ActorValueOwner;

// src: RTTI and CommonLibF4, ActorValueOwner::SetBaseActorValue, slot 0x04.
extern "C" void FUN_14042ed60(ActorValueOwner*, const ActorValueInfo&, float)
{
}
}   // namespace f4m_14042ed60

// @f4 0x14042ed70
namespace f4m_14042ed70 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt0(uint8_t* fields, bool enabled, uint8_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}
}   // namespace f4m_14042ed70

// @f4 0x14042ed80
namespace f4m_14042ed80 {
// src: REASONED sets or clears the bits selected by the caller.
void UpdateByteBitsAt140(uint8_t* fields, bool enabled, uint8_t mask) {
    if (enabled) {
        fields[320] |= mask;
    } else {
        fields[320] &= ~mask;
    }
}
}   // namespace f4m_14042ed80

// @f4 0x14042eda0
namespace f4m_14042eda0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
    uint8_t unk3D;
};

void FUN_14042eda0(UnkObject* self) {
    self->unk3D = 1;
}
}   // namespace f4m_14042eda0

// @f4 0x14042edb0
namespace f4m_14042edb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042edb0 {
    uint8_t unknown0[64];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_14042edb0(Owner_14042edb0* p, int value) { p->value = value; }
}   // namespace f4m_14042edb0

// @f4 0x14042edc0
namespace f4m_14042edc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void FUN_14042edc0(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_14042edc0

// @f4 0x14042edd0
namespace f4m_14042edd0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042edd0 {
    uint8_t unknown0[76];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14042edd0(Owner_14042edd0* p, bool value) { p->value = value; }
}   // namespace f4m_14042edd0

// @f4 0x14042ede0
namespace f4m_14042ede0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042ede0 {
    uint8_t unknown0[80];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_14042ede0(Owner_14042ede0* p, bool value) { p->value = value; }
}   // namespace f4m_14042ede0

// @f4 0x14042edf0
namespace f4m_14042edf0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x400;
    } else {
        fields[272] &= ~0x400;
    }
}
}   // namespace f4m_14042edf0

// @f4 0x14042ee10
namespace f4m_14042ee10 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetDisplayGeometry, slot 0xBB.
extern "C" void FUN_14042ee10(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ee10

// @f4 0x14042ee20
namespace f4m_14042ee20 {
extern "C" void FUN_14042ee20(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x43c];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace f4m_14042ee20

// @f4 0x14042ee50
namespace f4m_14042ee50 {
extern "C" float DAT_1438532c0;
void FUN_14042ee50(float v) {
    if (v > 0.0f) DAT_1438532c0 = v;
}
}   // namespace f4m_14042ee50

// @f4 0x14042ee70
namespace f4m_14042ee70 {
struct S { uint32_t a, b, c; };
void FUN_14042ee70(S* dst, S* src) {
    dst->a = src->a; dst->b = src->b; dst->c = src->c;
}
}   // namespace f4m_14042ee70

// @f4 0x14042ee90
namespace f4m_14042ee90 {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void FUN_14042ee90(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_14042ee90

// @f4 0x14042eea0
namespace f4m_14042eea0 {
struct Obj {
    char m_pad[0xdc];
    unsigned char m_value;
};

void FUN_14042eea0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_14042eea0

// @f4 0x14042eeb0
namespace f4m_14042eeb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042eeb0 {
    uint8_t unknown0[68];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_14042eeb0(Owner_14042eeb0* p, int value) { p->value = value; }
}   // namespace f4m_14042eeb0

// @f4 0x14042eec0
namespace f4m_14042eec0 {
struct S { char pad[0x108]; uint16_t f; };
void FUN_14042eec0(S* self, uint64_t v) {
    uint16_t x = 0xffff;
    if (v <= 0xffff) x = (uint16_t)v;
    self->f = x;
}
}   // namespace f4m_14042eec0

// @f4 0x14042eee0
namespace f4m_14042eee0 {
struct S { char pad[0x108]; uint64_t flags; };
void FUN_14042eee0(S* self, bool set) {
    if (set) self->flags |= 0x10000000ull;
    else self->flags &= ~0x10000000ull;
}
}   // namespace f4m_14042eee0

// @f4 0x14042ef00
namespace f4m_14042ef00 {
struct S { char pad[0x10a]; uint16_t f; };
void FUN_14042ef00(S* self, uint64_t v) {
    uint16_t x = 0xffff;
    if (v <= 0xffff) x = (uint16_t)v;
    self->f = x;
}
}   // namespace f4m_14042ef00

// @f4 0x14042ef20
namespace f4m_14042ef20 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetMovementComplete, slot 0xAF.
extern "C" void FUN_14042ef20(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ef20

// @f4 0x14042ef30
namespace f4m_14042ef30 {
struct Obj {
    char m_pad[0x17c];
    unsigned char m_value;
};

void FUN_14042ef30(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_14042ef30

// @f4 0x14042ef40
namespace f4m_14042ef40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void FUN_14042ef40(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_14042ef40

// @f4 0x14042ef50
namespace f4m_14042ef50 {
void FUN_14042ef50(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x334) = value;
}
}   // namespace f4m_14042ef50

// @f4 0x14042ef60
namespace f4m_14042ef60 {
void FUN_14042ef60(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x1b4) = value;
}
}   // namespace f4m_14042ef60

// @f4 0x14042ef70
namespace f4m_14042ef70 {
// Sets or clears one of the object's active flags.  src: reasoned name
void FUN_1401547a0(void* self, uint32_t mask, bool on);

// Sets the "hidden" flag on the object.  src: reasoned name
void FUN_14042ef70(void* self, bool on)
{
    FUN_1401547a0(self, 0x80, on);
}
}   // namespace f4m_14042ef70

// @f4 0x14042ef80
namespace f4m_14042ef80 {
void FUN_14042ef80(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x338) = value;
}
}   // namespace f4m_14042ef80

// @f4 0x14042ef90
namespace f4m_14042ef90 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::SetRunsInLow, slot 0xA9.
extern "C" void FUN_14042ef90(TESObjectREFR*, bool)
{
}
}   // namespace f4m_14042ef90

// @f4 0x14042efa0
namespace f4m_14042efa0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14042efa0 {
    int value;
};

// Stores the incoming value into the object's field.
void FUN_14042efa0(void*, int value, Owner_14042efa0* p) { p->value = value; }
}   // namespace f4m_14042efa0

// @f4 0x14042efb0
namespace f4m_14042efb0 {
struct S { char pad[0x108]; uint64_t flags; };
void FUN_14042efb0(S* self, bool set) {
    if (set) self->flags |= 2;
    else self->flags &= ~2ull;
}
}   // namespace f4m_14042efb0

// @f4 0x14042efd0
namespace f4m_14042efd0 {
struct S { char pad[0x108]; uint64_t flags; };
void FUN_14042efd0(S* self, bool set) {
    if (set) self->flags |= 0x10;
    else self->flags &= ~0x10ull;
}
}   // namespace f4m_14042efd0

// @f4 0x14042eff0
namespace f4m_14042eff0 {
struct S { char pad[0x108]; uint64_t flags; };
void FUN_14042eff0(S* self, bool set) {
    if (set) self->flags |= 4;
    else self->flags &= ~4ull;
}
}   // namespace f4m_14042eff0
