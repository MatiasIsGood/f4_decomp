// src/f4staging/f4blk_141380000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141381040
namespace f4m_141381040 {
// Always true (a trivial override).
bool FUN_141381040()
{
    return true;
}
}   // namespace f4m_141381040

// @f4 0x141381050
namespace f4m_141381050 {
struct BSTEventSinkGameScript_StatsEvent;  // BSTEventSink<GameScript::StatsEvent>

// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkGameScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGameScript_StatsEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141381050

// @f4 0x141381080
namespace f4m_141381080 {
struct BSFixedString
{
    uint64_t unknown000;
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);

void FUN_141381080(Object* object, bool flag)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (flag)
            FUN_141b114b0(object);
        object->count = 0;
    }
}
}   // namespace f4m_141381080

// @f4 0x1413810f0
namespace f4m_1413810f0 {
// Empties a block-linked queue of object references, releasing each held reference and either
// freeing the blocks or keeping them on the queue's free list.

// A reference-counted object; the class is not identified yet.
class Unknown1413810f0Object;

int FUN_1426ed210(Unknown1413810f0Object* object);
void FUN_1426ebfa0(Unknown1413810f0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413810f0Object.
class Unknown1413810f0Ref {
public:
    ~Unknown1413810f0Ref()
    {
        Unknown1413810f0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413810f0Object* object;
};

// One block of queued references, linked to the next block.
struct Unknown1413810f0Block
{
    Unknown1413810f0Ref items[32];
    Unknown1413810f0Block* next;
};

class Unknown1413810f0Queue;
void FUN_141b138c0(Unknown1413810f0Queue* queue, Unknown1413810f0Block* block);

class Unknown1413810f0Queue
{
public:
    void FUN_1413810f0(bool freeBlocks);

private:
    void PopBlock(bool freeBlocks)
    {
        Unknown1413810f0Block* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (freeBlocks) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = next;
    }

    uint64_t unk00;
    Unknown1413810f0Block* head;
    Unknown1413810f0Block** tailLink;
    Unknown1413810f0Block* tail;
    Unknown1413810f0Block* freeList;
    Unknown1413810f0Ref* writePos;
    Unknown1413810f0Ref* readPos;
    uint32_t count;
};

void Unknown1413810f0Queue::FUN_1413810f0(bool freeBlocks)
{
    while (count != 0) {
        readPos->~Unknown1413810f0Ref();
        ++readPos;
        if (readPos >= head->items + 32) {
            PopBlock(freeBlocks);
        }
        --count;
    }
    while (head) {
        PopBlock(freeBlocks);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    if (freeBlocks) {
        while (freeList) {
            Unknown1413810f0Block* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1413810f0

// @f4 0x141381290
namespace f4m_141381290 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[4112];
    };

    struct Page {
        Elem items[1];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_141381290(bool freePages);
};

void BSTObjectArena::FUN_141381290(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 1) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_141381290

// @f4 0x1413813e0
namespace f4m_1413813e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t FUN_1426ed210(char*);
void FUN_1426ebfa0(char*);
void FUN_1413838c0(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413813e0(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    char* value2 = *reinterpret_cast<char**>(value1);
    if (value2 != 0) {
        uint32_t result3 = FUN_1426ed210(value2);
        if (result3 == 0) {
            FUN_1426ebfa0(value2);
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value2, false);
        }
    }
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<uint64_t*>((arg0 + 0x30)) += 0x8;
    char* value12 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value12 >= (value11 + 0x100)) {
        FUN_1413838c0(arg0, arg1);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) -= 1;
}
}   // namespace f4m_1413813e0

// @f4 0x141381480
namespace f4m_141381480 {
// src: PC_PDB_2019 0x141381480 (declaration types; members are read and written at byte offsets)

void FUN_141b138c0(uint8_t*, uint8_t*);

void FUN_141381480(uint8_t* self, bool a1)
{
    uint64_t t0;
    uint64_t t1;
    *(uint64_t*)(self + 0x30) = (*(uint64_t*)(self + 0x30) + (uint64_t)0x1010);
    t0 = *(uint64_t*)((self + 0x8));
    if ((*(uint64_t*)(self + 0x30) >= (t0 + (uint64_t)0x1010))) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010));
        if ((t0 == *(uint64_t*)(self + 0x18))) {
            *(uint64_t*)(self + 0x10) = (uint64_t)(self + 0x8);
            *(uint64_t*)(self + 0x28) = (uint64_t)0;
            *(uint64_t*)(self + 0x30) = (uint64_t)0;
            *(uint64_t*)(self + 0x18) = (uint64_t)0;
        } else {
            *(uint64_t*)(self + 0x30) = t1;
        }
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            FUN_141b138c0(self, (uint8_t*)t0);
        } else {
            *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (uint64_t)0x1010)) = *(uint64_t*)(self + 0x20);
            *(uint64_t*)(self + 0x20) = *(uint64_t*)((self + 0x8));
        }
        *(uint64_t*)((self + 0x8)) = t1;
    }
    *(uint32_t*)(self + 0x38) = (*(uint32_t*)(self + 0x38) - 1);
}
}   // namespace f4m_141381480

// @f4 0x141381510
namespace f4m_141381510 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141381510(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141381510

// @f4 0x141381600
namespace f4m_141381600 {
// Reference-counted object deleted through its virtual destructor.
struct RefCounted
{
    virtual ~RefCounted();

    long refCount;  // 0x08
};

// Pooled node holding one reference.
struct PoolNode
{
    RefCounted* object;  // 0x00
    PoolNode* next;      // 0x08
};

// Free list of nodes guarded by a simple lock word.
struct NodePool
{
    void* owner;         // 0x00
    long lock;           // 0x08
    uint32_t pad0c;
    PoolNode* freeList;  // 0x10

    void FUN_141381600(PoolNode*& node);
};

// Drops the node's reference and returns the node to the free list, clearing the caller's pointer.
void NodePool::FUN_141381600(PoolNode*& node)
{
    RefCounted* object = node->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;

    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
    }
    _mm_mfence();
    node->next = freeList;
    freeList = node;
    node = 0;
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace f4m_141381600

// @f4 0x141381670
namespace f4m_141381670 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141381670(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141381670

// @f4 0x1413816b0
namespace f4m_1413816b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1413816b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413816b0

// @f4 0x1413817c0
namespace f4m_1413817c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1413817c0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1413817c0

// @f4 0x141381860
namespace f4m_141381860 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Element_141381860
{
    void* first;                            // 0x00
    BSFixedString_FUN_141b41e60 name;       // 0x08
};

struct Container_141381860
{
    void* pad;                              // 0x00
    Element_141381860* elements;            // 0x08
    void FUN_141381860(uint32_t start, uint32_t count);
};

void Container_141381860::FUN_141381860(uint32_t start, uint32_t count)
{
    Element_141381860* item = elements + start;
    for (uint32_t i = 0; i < count; ++i)
        item[i].~Element_141381860();
}
}   // namespace f4m_141381860

// @f4 0x141381950
namespace f4m_141381950 {
namespace GameScript {
    // src: RTTI (intrusive count at +0x08, deleting destructor in vtable slot 0)
    class DelayFunctor {
    public:
        virtual ~DelayFunctor();

        long uiRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        T* old = pPtr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->uiRefCount);
            }
            pPtr = object;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pPtr;
};

typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> DelayFunctorPtr;

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

// A free list guarded by a non-reentrant spin lock.  src: PC_PDB_2019 (class name)
template <class T>
class BSTFreeList {
public:
    void Release(BSTFreeListElem<T>* element)
    {
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
        }
        _mm_mfence();
        element->next = free;
        free = element;
        _mm_mfence();
        _InterlockedCompareExchange(&lock, 0, 1);
    }

    void* vtable;
    long lock;
    BSTFreeListElem<T>* free;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPop(T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

// src: PC_PDB_2019 0x141381950
template <>
bool BSTCommonLLMessageQueue<DelayFunctorPtr>::DoTryPop(DelayFunctorPtr& aMessage)
{
    BSTFreeListElem<DelayFunctorPtr>* head = pHead;
    if (head) {
        aMessage = head->elem;
        pHead = head->next;
        BSTFreeList<DelayFunctorPtr>* freeList = pFreeList;
        head->elem.~DelayFunctorPtr();
        freeList->Release(head);
        return true;
    }
    return false;
}
}   // namespace f4m_141381950

// @f4 0x141381a20
namespace f4m_141381a20 {
// Always false (a trivial override).
bool FUN_141381a20()
{
    return false;
}
}   // namespace f4m_141381a20

// @f4 0x141381a30
namespace f4m_141381a30 {
char FUN_1413799a0(__int64, __int64, __int64);

namespace GameScript {
// A script functor held alive by an intrusive reference count.  src: PDB 1.10.155
class DelayFunctor {
public:
    virtual ~DelayFunctor();

    long uiRefCount;    // 08
};
}

// An owning reference: the payload of a queued message.  src: PDB 1.10.155
struct DelayMessage {
    GameScript::DelayFunctor* pPtr;    // 00
};

// One linked slot of the message queue's free list.  src: PDB 1.10.155
struct FreeListElem {
    DelayMessage value;    // 00
    FreeListElem* pNext;   // 08
};

// A FIFO of messages stored in slots from a free list.  src: RTTI
class MessageQueue {
public:
    void* reserved[2];       // 00
    void* pFreeList;         // 10
    FreeListElem* pHead;     // 18
    FreeListElem** ppTail;   // 20
};

// BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> >::DoTryPush.  src: PDB 1.10.155
bool FUN_141381a30(MessageQueue* self, const DelayMessage* aMessage)
{
    FreeListElem* pElem = nullptr;
    if (self->pFreeList != nullptr)
    {
        DelayMessage adopted;
        adopted.pPtr = aMessage->pPtr;
        if (adopted.pPtr)
            _InterlockedIncrement(&adopted.pPtr->uiRefCount);

        if (FUN_1413799a0((__int64)self->pFreeList, (__int64)&pElem, (__int64)&adopted))
        {
            if (self->pHead == nullptr)
                self->ppTail = &self->pHead;

            FreeListElem** nextSlot = (FreeListElem**)pElem;
            *self->ppTail = pElem;
            *++nextSlot = nullptr;
            self->ppTail = nextSlot;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141381a30

// @f4 0x141381ab0
namespace f4m_141381ab0 {
// Always false (a trivial override).
bool FUN_141381ab0()
{
    return false;
}
}   // namespace f4m_141381ab0

// @f4 0x141381ac0
namespace f4m_141381ac0 {
void* FUN_141381ac0(void* value)
{
    return value;
}
}   // namespace f4m_141381ac0

// @f4 0x141381ad0
namespace f4m_141381ad0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_141381ad0() const;
};

Position PagedBuffer::FUN_141381ad0() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_141381ad0

// @f4 0x141381b10
namespace f4m_141381b10 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_141381b10(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_141381b10

// @f4 0x141381b40
namespace f4m_141381b40 {
void FUN_141378220();

void FUN_141381b40(void)
{
    FUN_141378220();
    return;
}
}   // namespace f4m_141381b40

// @f4 0x141381b50
namespace f4m_141381b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141381bc0(void*);

void FUN_141381b50(Object* apArg1)
{
    FUN_141381bc0(&apArg1->m8);
}
}   // namespace f4m_141381b50

// @f4 0x141381b60
namespace f4m_141381b60 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141381b60(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141381b60(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_141381b60

// @f4 0x141381bc0
namespace f4m_141381bc0 {
struct ScatterEntry141381bc0 {
    const void* key;
    void* value;
    ScatterEntry141381bc0* next;
};

struct ScatterTable141381bc0 {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry141381bc0* sentinel;
    void* allocator;
    ScatterEntry141381bc0* entries;

    bool Get(const void** key, void** value);
};

extern void FUN_141b10830(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (finds the key in the scatter table and copies out its value)
bool ScatterTable141381bc0::Get(const void** key, void** value)
{
    unsigned int hash;
    FUN_141b10830(&hash, *key, 0);
    ScatterEntry141381bc0* result = 0;
    if (entries) {
        ScatterEntry141381bc0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_141381bc0

// @f4 0x141381c60
namespace f4m_141381c60 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_141381c60()
{
    return 0x1;
}
}   // namespace f4m_141381c60

// @f4 0x141381c70
namespace f4m_141381c70 {
// Returns the fixed value 0x2; what the value means is not known yet.
int FUN_141381c70()
{
    return 0x2;
}
}   // namespace f4m_141381c70

// @f4 0x141381c80
namespace f4m_141381c80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int FUN_141381c80(const UnknownRecord* record)
{
    return record->unk24;
}
}   // namespace f4m_141381c80

// @f4 0x141381c90
namespace f4m_141381c90 {
struct Object2_141381c90 {
    const char* data;               
};

struct WordHolder_141381c90 {
    uint16_t value;                 
};

struct Source_141381c90 {
    WordHolder_141381c90* holder;   
};

struct Object_141381c90 {
    uint64_t unk00;                 
    Source_141381c90* source;       
    Object2_141381c90 name;   
};

struct FormatState_141381c90 {
    char buffer[0x400];             
    const char* formatted;          
    uint32_t unk404;                
};

extern "C" int DAT_1458d4178;
extern "C" Object2_141381c90 DAT_1458d4170;
extern "C" const char DAT_142c4bb83;
extern "C" const char DAT_142d932b0;
extern "C" char DAT_142b57d10;

void FUN_141b41d40(void* obj, const char* text);
void FUN_141b41e70(void* obj, const char* text);
void FUN_142936bcc(void* target);
void FUN_140550b00(FormatState_141381c90* state, const char* format, int arg1, int arg2);
int FUN_141b41ed0(void* target, Object2_141381c90* name);

int FUN_141381c90(Object_141381c90* object, void* target)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }

    if (object->name.data == DAT_1458d4170.data) {
        FormatState_141381c90 state;
        state.formatted = 0;
        state.unk404 = 0;
        FUN_140550b00(&state, &DAT_142d932b0, 0x11, object->source->holder->value);
        const char* text = state.formatted;
        FUN_141b41e70(&object->name, text ? text : &DAT_142c4bb83);
    }

    return FUN_141b41ed0(target, &object->name);
}
}   // namespace f4m_141381c90

// @f4 0x141381d70
namespace f4m_141381d70 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413788b0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141381d70(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413788b0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141381d70

// @f4 0x141381df0
namespace f4m_141381df0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141378ad0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141381df0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141378ad0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141381df0

// @f4 0x141381e70
namespace f4m_141381e70 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413789b0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141381e70(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413789b0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141381e70

// @f4 0x141381ef0
namespace f4m_141381ef0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141378d00(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141381ef0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141378d00(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141381ef0

// @f4 0x141381f70
namespace f4m_141381f70 {
struct FixedString
{
    const void* entry;
};

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    FixedString message;

    void FUN_141381f70(FixedString& output);
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void DAT_142b57d10();
int FUN_142936bcc(void (*cleanup)());
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41ed0(FixedString* string, const FixedString* source);
void FUN_141378b80(ErrorSource* source, FixedString* message);

inline const FixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }
    return DAT_1458d4170;
}

void CachedErrorMessage::FUN_141381f70(FixedString& output)
{
    if (message.entry == EmptyString().entry)
        FUN_141378b80(source, &message);
    FUN_141b41ed0(&output, &message);
}
}   // namespace f4m_141381f70

// @f4 0x141381ff0
namespace f4m_141381ff0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141378c40(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141381ff0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141378c40(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141381ff0
