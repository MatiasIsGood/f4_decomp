// src/f4staging/f4blk_140a30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>

// @f4 0x140a3d000
namespace f4m_140a3d000 {
class CompassLocationComparator;
extern int FUN_140a3be70(CompassLocationComparator const* self, unsigned int auiIndex1, unsigned int auiIndex2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

// src: PC_PDB_2019 0x140a3d000
template <>
unsigned ArrayPartitionRecursive<unsigned, CompassLocationComparator, BSTArrayHeapAllocator>(
    BSTArray<unsigned,BSTArrayHeapAllocator>& arArray, const CompassLocationComparator& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const unsigned& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_140a3be70(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_140a3be70(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            unsigned* buffer = arArray.QBuffer();
            unsigned* lower = buffer + left;
            unsigned* upper = buffer + last;
            unsigned temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    unsigned& first = arArray[aiLowIndex];
    unsigned& end = arArray[last];
    unsigned temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140a3d000

// @f4 0x140a3d0f0
namespace f4m_140a3d0f0 {
// BSTArray<T, BSTArrayHeapAllocator> with 8-byte items.
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t FUN_140a3d000(SortableArray* array, void* compare, uint32_t first, uint32_t last);

// Quicksort of the items in [first, last]: partitions, then sorts each side.
void FUN_140a3d0f0(SortableArray* array, void* compare, uint32_t first, uint32_t last)
{
    if (first < last) {
        uint32_t pivot = FUN_140a3d000(array, compare, first, last);
        if (pivot != 0)
            FUN_140a3d0f0(array, compare, first, pivot - 1);
        if (pivot < array->size - 1)
            FUN_140a3d0f0(array, compare, pivot + 1, last);
    }
}
}   // namespace f4m_140a3d0f0

// @f4 0x140a3d180
namespace f4m_140a3d180 {
extern "C" int FUN_140a3cbd0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140a3d180 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140a3d180 {
    uint32_t* ptr;
    UInt32EndIter_140a3d180(const UInt32Array_140a3d180* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140a3d180() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140a3d180::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140a3d180(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_140a3cbd0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140a3d180

// @f4 0x140a3d2f0
namespace f4m_140a3d2f0 {
class Visitor
{
public:
    uint32_t FUN_140a3cd00(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140a3d2f0(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140a3d2f0(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140a3cd00(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a3d2f0

// @f4 0x140a3d370
namespace f4m_140a3d370 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t FUN_140a3ca50(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140a3d370(WalkedElementArray* array, ElementWalker* walker)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_140a3ca50(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140a3d370

// @f4 0x140a3d3e0
namespace f4m_140a3d3e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x628 and the part worked on under it at +0xc80.
struct LockedWorkOwner_628_c80 {
    char unk000[0x628];
    BSSpinLock lock;  // 628
    char unk630[0x650];
    char part[8];  // C80
};

void FUN_140a3d2f0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a3d2f0 on the part at +0xc80 with the argument while
// holding the object's lock.
void FUN_140a3d3e0(LockedWorkOwner_628_c80* owner, void* argument)
{
    BSAutoSpinLock locker(&owner->lock);
    FUN_140a3d2f0(owner->part, argument);
}
}   // namespace f4m_140a3d3e0

// @f4 0x140a3d470
namespace f4m_140a3d470 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140a3d000(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140a3d0f0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140a3d470(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140a3d000(list, key, 0, last);
            if (found != 0) {
                FUN_140a3d0f0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140a3d0f0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140a3d470

// @f4 0x140a3d540
namespace f4m_140a3d540 {
struct Slot_140a3d540 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block_140a3d540 {
    Slot_140a3d540 slots[48];
    Block_140a3d540* next;
};

struct BlockQueue_140a3d540 {
    Block_140a3d540* head;
    Block_140a3d540** tailPtr;
    Block_140a3d540* tail;
    Block_140a3d540* freeList;
    Slot_140a3d540* writeCur;
    Slot_140a3d540* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_140a3d540* blk);
    void FUN_140a3d540();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_140a3d540::FUN_140a3d540() {
    while (count != 0) {
        ++readCur;
        Slot_140a3d540* end = reinterpret_cast<Slot_140a3d540*>(&head->next);
        if (readCur >= end) {
            Block_140a3d540* next = *reinterpret_cast<Block_140a3d540**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_140a3d540* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_140a3d540* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_140a3d540

// @f4 0x140a3d640
namespace f4m_140a3d640 {
struct Block {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Entry {
    Block blk;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint32_t l;
    uint8_t m;
    uint8_t n;
};

struct Container {
    uint8_t pad0[0x30];
    int32_t count;
};

extern "C" Entry* FUN_140a3d9f0(Container* c);

int FUN_140a3d640(Container* self, Entry* src)
{
    Entry* dst = FUN_140a3d9f0(self);
    if (dst) {
        dst->blk = src->blk;
        dst->e = src->e;
        dst->f = src->f;
        dst->g = src->g;
        dst->h = src->h;
        dst->i = src->i;
        dst->j = src->j;
        dst->k = src->k;
        dst->l = src->l;
        dst->m = src->m;
        dst->n = src->n;
    }
    return self->count - 1;
}
}   // namespace f4m_140a3d640

// @f4 0x140a3d6d0
namespace f4m_140a3d6d0 {
struct QueueElem_140a3d6d0 {
    uint64_t payload[7];
};

struct QueuePage_140a3d6d0 {
    QueueElem_140a3d6d0 items[48];
    QueuePage_140a3d6d0* next;
};

struct PagedQueue_140a3d6d0 {
    QueuePage_140a3d6d0* headPage;
    QueuePage_140a3d6d0** tailNextPtr;
    QueuePage_140a3d6d0* tailPage;
    QueuePage_140a3d6d0* freePages;
    QueueElem_140a3d6d0* writePtr;
    QueueElem_140a3d6d0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a3d6d0* queue, QueuePage_140a3d6d0* page);

inline void PagedQueue_140a3d6d0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a3d6d0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_140a3d6d0(PagedQueue_140a3d6d0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 48) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a3d6d0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a3d6d0

// @f4 0x140a3d800
namespace f4m_140a3d800 {
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct QueuePage
{
    QueueRecord records[48];
    QueuePage* next;
};

struct PagedQueue
{
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void FUN_141b137e0(PagedQueue* queue, QueuePage* page);

void FUN_140a3d800(PagedQueue* queue, bool releasePage)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor < page->records + 48)
    {
        --queue->count;
        return;
    }
    QueuePage* next = page->next;
    if (page == queue->lastPage)
    {
        queue->appendLink = &head;
        queue->writeCursor = 0;
        queue->readCursor = 0;
        queue->lastPage = 0;
    }
    else
    {
        queue->readCursor = next->records;
    }

    if (releasePage)
    {
        FUN_141b137e0(queue, page);
        --queue->count;
        queue->firstPage = next;
    }
    else
    {
        page->next = queue->freePages;
        std::swap(head, next);
        queue->freePages = next;
        --queue->count;
    }
}
}   // namespace f4m_140a3d800

// @f4 0x140a3d970
namespace f4m_140a3d970 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0xa80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_140a3d970(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140a3d970

// @f4 0x140a3d9f0
namespace f4m_140a3d9f0 {
struct Record
{
    uint64_t storage[7];
};

struct RecordBlock
{
    Record records[48];
    RecordBlock* next;
};

struct RecordPool
{
    void* allocatorState;
    RecordBlock** tailLink;
    RecordBlock* activeBlock;
    RecordBlock* spareBlocks;
    Record* cursor;
    RecordBlock* firstBlock;
    uint32_t count;

    RecordBlock* FUN_141b13790(size_t size);
    Record* FUN_140a3d9f0();
};

Record* RecordPool::FUN_140a3d9f0()
{
    if (!activeBlock ||
        cursor == reinterpret_cast<Record*>(&activeBlock->next))
    {
        RecordBlock* block = spareBlocks;
        if (block)
            spareBlocks = block->next;
        else
            block = FUN_141b13790(sizeof(RecordBlock));

        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }

        activeBlock = block;
        cursor = reinterpret_cast<Record*>(block);
        if (!firstBlock)
            firstBlock = block;
    }

    Record* record = cursor;
    ++count;
    ++cursor;
    return record;
}
}   // namespace f4m_140a3d9f0

// @f4 0x140a3dc10
namespace f4m_140a3dc10 {
class BSFixedString {
public:
  void *data;
  ~BSFixedString() throw();
};

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray {
public:
  T *data;
  unsigned capacity;
  unsigned size;
  unsigned pad14;
  ~BSTArray() throw();
};

class BSGFxFunctionBase;
class BSGFxObject : public Scaleform::GFx::Value {
public:
  BSTArray<std::unique_ptr<BSGFxFunctionBase> > FunctionHandlers;
};
class BSGFxDisplayObject {
public:
  virtual ~BSGFxDisplayObject() throw();
  char state[0x48];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
// BSTGlobalEvent::EventSource<T> (layout before the source not modelled)
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  __declspec(align(8)) char value[sizeof(T)];
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue) {
      reinterpret_cast<T *>(value)->~T();
      bHasValue = false;
    }
  }
};
template <> __forceinline BSTOptional<bool>::~BSTOptional() throw() {
  if (bHasValue)
    bHasValue = false;
}

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};
template <class T> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource() throw();
  char state[0x10];
};

struct ApplyColorUpdateEvent;
struct ClearHUDMessagesEvent;
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};
struct HUDMessageDisplayData {
  BSFixedString text;
  BSFixedString sound;
  unsigned __int64 flags;
};
class HUDMessageDisplayDataEvent {
public:
  typedef HUDMessageDisplayData value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};

extern BSTGlobalEventSource<ClearHUDMessagesEvent> *DAT_145a61b68;
extern BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *DAT_145a61ba0;
extern BSTGlobalEventSource<HUDMessageDisplayDataEvent> *DAT_145a61b90;
extern BSTGlobalEventSource<HUDQuestVaultBoySwfName> *DAT_145a61b80;
template <> inline BSTGlobalEventSource<ClearHUDMessagesEvent> *GetGlobalEventSource() throw() { return DAT_145a61b68; }
template <> inline BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *GetGlobalEventSource() throw() { return DAT_145a61ba0; }
template <> inline BSTGlobalEventSource<HUDMessageDisplayDataEvent> *GetGlobalEventSource() throw() { return DAT_145a61b90; }
template <> inline BSTGlobalEventSource<HUDQuestVaultBoySwfName> *GetGlobalEventSource() throw() { return DAT_145a61b80; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
  virtual ~HUDMessages() throw();
  BSGFxObject MessageArray;                                                 // 100
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;                  // 138
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;         // 150
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;          // 168
  BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;            // 190
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy; // 1c8
};

// src: PC_PDB_2019 0x140a3dc10
HUDMessages::~HUDMessages() throw() {
  if (BSTGlobalEventSource<ClearHUDMessagesEvent> *psource = GetGlobalEventSource<ClearHUDMessagesEvent>())
    psource->source.UnregisterSink(this);
}
}   // namespace f4m_140a3dc10

// @f4 0x140a3ddc0
namespace f4m_140a3ddc0 {
extern void FUN_141b41d70(BSFixedString *, const BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct HUDString : BSFixedString {
  HUDString(const HUDString &other) throw() { FUN_141b41d70(this, other); }
  ~HUDString() throw() { FUN_141b41e60(this); }
};

template <class T> struct BSTOptional {
  union {
    T *alignment;
    unsigned char storage[sizeof(T)];
  };
  bool hasValue;
  BSTOptional(const BSTOptional &rhs) throw() : hasValue(false) {
    if (rhs.hasValue) {
      new (storage) T(*reinterpret_cast<const T *>(rhs.storage));
      hasValue = true;
    }
  }
  ~BSTOptional() throw() {
    if (hasValue)
      reinterpret_cast<T *>(storage)->~T();
  }
};
template <class T> struct EventData {
  BSTOptional<T> optionalValue;
  bool eventReceived;
};
struct StringSink {
  void *vtable;
  EventData<HUDString> data;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSink {
  void *vtable;
  OptionalBool optional;
  bool eventReceived;
  BSSpinLock lock;
  __forceinline bool Is(bool expected) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    bool matches = false;
    if (optional.hasValue)
      matches = optional.value == expected;
    return matches;
  }
};
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
template <class E> class BSTValueEventSource {
public:
  void *vtable;
  OptionalBool optional;
  BSSpinLock lock;
  void BroadcastEvent() throw();
  __forceinline void SetValue(bool value) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(optional == value);
    if (changed & changed) {
      optional = value;
      BroadcastEvent();
    }
  }
};
namespace Scaleform {
namespace GFx {
class Value;
}
} // namespace Scaleform
class BSGFxObject {
public:
  char state[0x38];
  bool Invoke(const char *, Scaleform::GFx::Value *) throw();
  int GetMemberInt(const char *) const throw();
  bool GetMemberBool(const char *) const throw();
  unsigned GetArraySize() const throw();
};
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject() throw();
  struct Methods {
    void *componentMethods[8];
    bool (*CanDisplay)(HUDComponentBase *);
  };
  bool CanDisplay() {
    return (*reinterpret_cast<Methods **>(this))->CanDisplay(this);
  }
  BSGFxObject widget;
  char componentData[0xf8 - 0x40];
  void SetWidgetDisplayEnabled(bool) throw();
};
class UI {
public:
  bool GetMenuOpen(const BSFixedString &) throw();
};
namespace InterfaceStrings {
const BSFixedString &QConsole() throw();
}
extern UI *DAT_1458d0898;
class HUDMessages : public HUDComponentBase {
  void *clearMessagesSink;
  BSGFxObject MessageArray;
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;
  StringSink QuestVaultBoySwfName;
  char NextMessageData[0x38];
  BoolSink ShowingFeaturedItemVaultBoy;
  void AddQueuedMessage() throw();
  virtual void UpdateDisplayObject() throw();
};
// src: PC_PDB_2019 0x140a3ddc0
void HUDMessages::UpdateDisplayObject() throw() {
  bool quest;
  {
    BSSpinLock *dataLock = &QuestVaultBoySwfName.lock;
    dataLock->Lock();
    EventData<HUDString> copy(QuestVaultBoySwfName.data);
    QuestVaultBoySwfName.data.eventReceived = false;
    if (dataLock)
      dataLock->Unlock();
    quest = copy.optionalValue.hasValue;
  }
  bool featured = ShowingFeaturedItemVaultBoy.Is(true);
  if (!quest && !featured && CanDisplay()) {
    UI *ui = DAT_1458d0898;
    if (!ui->GetMenuOpen(InterfaceStrings::QConsole())) {
      AddQueuedMessage();
      widget.Invoke("Update", 0);
    }
  }
  bool shown = widget.GetMemberInt("ShownCount") > 0;
  HasHUDMessages.SetValue(shown);
  SetWidgetDisplayEnabled(shown && !quest && !featured);
  CanShowNextMessage.SetValue(widget.GetMemberBool("CanAddMessage") &&
                              !MessageArray.GetArraySize());
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a3ddc0
