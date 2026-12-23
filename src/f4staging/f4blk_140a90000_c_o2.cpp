// src/f4staging/f4blk_140a90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140a9c060
namespace f4m_140a9c060 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The inventory lists the inventory menus show.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InventoryUserUIInterface {
public:
    InventoryUserUIInterface();

    BSReadWriteLock lock;
    BSTArray items;
    BSTArray changedItems;
    BSTArray removedItems;
    bool dirty;
    // The category list and the count it was built from.  src: reasoned
    struct Categories {
        Categories() : stamp(0) {}

        uint32_t stamp;
        BSTArray list;
    } categories;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
InventoryUserUIInterface::InventoryUserUIInterface() : dirty(false), enabled(true)
{
}
}   // namespace f4m_140a9c060

// @f4 0x140a9c0f0
namespace f4m_140a9c0f0 {
extern "C" void FUN_1401a3480(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_140a97480(void* a, void* b);

struct Cls_140a9c0f0 {
    uint8_t unk00[8];
    uint32_t size;
    uint32_t pad0c;
    uint8_t unk10[8];
};

extern "C" Cls_140a9c0f0* FUN_140a9c0f0(Cls_140a9c0f0* self, void* other)
{
    FUN_1401a3480(self);
    self->size = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x18);
    FUN_140a97480(reinterpret_cast<uint8_t*>(other) + 8, &self->size);
    return self;
}
}   // namespace f4m_140a9c0f0

// @f4 0x140a9c140
namespace f4m_140a9c140 {
extern "C" void FUN_1401a33e0(void* self, void* src);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_140aa08d0(void* self, uint32_t value);

struct Cls_140a9c140 {
    uint8_t unk00[8];
    uint32_t capacity;
    uint8_t unk0c[0xc];
    uint32_t size;
    uint32_t pad1c;
    void* data;
};

extern "C" Cls_140a9c140* FUN_140a9c140(Cls_140a9c140* self, uint32_t* src, uint32_t unused, uint32_t value)
{
    uint32_t v = *src;
    FUN_1401a33e0(self, &v);
    self->capacity = 0x80000000U;
    FUN_141b10d00(&self->size);
    FUN_140aa08d0(self, value);
    return self;
}
}   // namespace f4m_140a9c140

// @f4 0x140a9c190
namespace f4m_140a9c190 {
// src: reasoned name. The fields this function touches.
struct Record_140a9c190 {
    char unk0[0x98];
    bool flag;  // 98
};

void FUN_140af0410(Record_140a9c190* record);  // sets up the base part

// src: reasoned name. Sets up the base part, stores the flag and returns the record (a constructor, written out).
Record_140a9c190* FUN_140a9c190(Record_140a9c190* record, bool flag)
{
    FUN_140af0410(record);
    record->flag = flag;
    return record;
}
}   // namespace f4m_140a9c190

// @f4 0x140a9c1c0
namespace f4m_140a9c1c0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8f960(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* FUN_140a9c1c0(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    FUN_140a8f960(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9c1c0

// @f4 0x140a9c230
namespace f4m_140a9c230 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<InventoryUserUIInterfaceEntry*, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a9c230();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InventoryUserUIInterfaceEntryPtrArrayScrap::FUN_140a9c230()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a9c230

// @f4 0x140a9c270
namespace f4m_140a9c270 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140a9c270();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140a9c270()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140a9c270

// @f4 0x140a9c2b0
namespace f4m_140a9c2b0 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c2b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::FUN_140a9c2b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c2b0

// @f4 0x140a9c2f0
namespace f4m_140a9c2f0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c2f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::FUN_140a9c2f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c2f0

// @f4 0x140a9c330
namespace f4m_140a9c330 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c330();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::FUN_140a9c330()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c330

// @f4 0x140a9c370
namespace f4m_140a9c370 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c370();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::FUN_140a9c370()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c370

// @f4 0x140a9c3b0
namespace f4m_140a9c3b0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c3b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::FUN_140a9c3b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c3b0

// @f4 0x140a9c3f0
namespace f4m_140a9c3f0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c3f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::FUN_140a9c3f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c3f0

// @f4 0x140a9c430
namespace f4m_140a9c430 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c430();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkIsPipboyActiveEventPtrArray::FUN_140a9c430()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c430

// @f4 0x140a9c470
namespace f4m_140a9c470 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c470();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::FUN_140a9c470()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c470

// @f4 0x140a9c4b0
namespace f4m_140a9c4b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c4b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRolloverSuppressedEventPtrArray::FUN_140a9c4b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c4b0

// @f4 0x140a9c4f0
namespace f4m_140a9c4f0 {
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

    void FUN_140a9c4f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a9c4f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a9c4f0

// @f4 0x140a9c520
namespace f4m_140a9c520 {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a9c520();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatTESFormArray::FUN_140a9c520()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a9c520

// @f4 0x140a9c560
namespace f4m_140a9c560 {
// src: PC_PDB_2019 0x140a9c560
// BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::~BSTArray() (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its small
// array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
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

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template class BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>;
}   // namespace f4m_140a9c560

// @f4 0x140a9c5f0
namespace f4m_140a9c5f0 {
struct InlineByteArray128 {
  uint32_t capacityFlags;
  union Storage {
    void *heap;
    uint8_t inlineBytes[128];
  } storage;
  BSTArrayBase elements;
  void *Data() {
    return capacityFlags & 0x80000000 ? storage.inlineBytes : storage.heap;
  }
};
static_assert(offsetof(InlineByteArray128, elements) == 0x88,
              "inline array layout");
extern void FUN_140aa1be0(InlineByteArray128 *array, uint32_t begin,
                          uint32_t end);
extern void FUN_141b11be0(InlineByteArray128 *array);
extern void FUN_141b10fc0(BSTArrayBase *array);
// src: reasoned — destroys the live inline-array range and releases its
// storage.
void DestroyInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    FUN_140aa1be0(array, 0, array->elements.size);
    FUN_141b11be0(array);
    array->elements.size = 0;
  }
  FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_140a9c5f0

// @f4 0x140a9c640
namespace f4m_140a9c640 {
void FUN_140aa1470(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140a9c640(void* apArg1)
{
    FUN_140aa1470(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140a9c640

// @f4 0x140a9c7b0
namespace f4m_140a9c7b0 {
extern "C" {
    void FUN_140a9da60(void* param);
}

void FUN_140a9c7b0(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        FUN_140a9da60(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140a9c7b0

// @f4 0x140a9c800
namespace f4m_140a9c800 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    RefCounted counted;
};

struct Object
{
    InnerObject* inner;
    bool flag;
};

void FUN_140a9c800(Object* object)
{
    if (object->flag)
    {
        InnerObject* inner = object->inner;
        if (inner != NULL)
        {
            RefCounted* counted = &inner->counted;
            if ((_InterlockedDecrement(&counted->refCount) & 0x3FF) == 0)
                counted->unknown008();
        }
        object->flag = false;
    }
}
}   // namespace f4m_140a9c800

// @f4 0x140a9c850
namespace f4m_140a9c850 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void FUN_140a9c850(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140a9c850

// @f4 0x140a9c920
namespace f4m_140a9c920 {
struct FUN_140a9c920_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct FUN_140a9c920_Object {
    uint8_t base[0x20];
    FUN_140a9c920_Counter counter;
};

struct FUN_140a9c920_Optional {
    FUN_140a9c920_Object* object;
    uint8_t hasValue;
};

// Clears the optional: drops the held reference, destroying the object when the count reaches zero, and marks it empty.
void FUN_140a9c920(FUN_140a9c920_Optional* optional)
{
    if (optional->hasValue) {
        FUN_140a9c920_Object* object = optional->object;
        if (object) {
            FUN_140a9c920_Counter* counter = &object->counter;
            if ((_InterlockedDecrement((long*)&counter->refCount) & 0x3ff) == 0) {
                counter->Destroy();
            }
        }
        optional->hasValue = 0;
    }
}
}   // namespace f4m_140a9c920

// @f4 0x140a9cae0
namespace f4m_140a9cae0 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)
void FUN_140a8c770(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void FUN_140a9cae0(OptionalStringRecord* optional)
{
    if (optional->present) {
        FUN_141b427e0(&optional->stringA0);
        FUN_141b41e60(&optional->string98);
        FUN_141b427e0(&optional->string90);
        FUN_140a8c770(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9cae0

// @f4 0x140a9cba0
namespace f4m_140a9cba0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b427e0(NiAVObject* object);

void FUN_140a9cba0(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b427e0(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a9cba0

// @f4 0x140a9cd20
namespace f4m_140a9cd20 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9cd20(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9cd20

// @f4 0x140a9cdc0
namespace f4m_140a9cdc0 {
struct ArrayStorage;
struct ArrayCount;

void FUN_141b111f0(ArrayStorage* storage) throw();
void FUN_141b11250(ArrayStorage* storage) throw();
void FUN_141b10fc0(ArrayCount* size) throw();

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ~ArrayStorage() throw()
    {
        FUN_141b11250(this);
    }
};

struct ArrayCount
{
    uint32_t count;

    ~ArrayCount() throw()
    {
        FUN_141b10fc0(this);
    }
};

struct BufferArray : ArrayStorage, ArrayCount
{
    __forceinline ~BufferArray() throw()
    {
        if (entries)
        {
            FUN_141b111f0(this);
            count = 0;
        }
    }
};

struct EffectBuffers
{
    void* owner;
    BufferArray pending;
    BufferArray active;
    BufferArray retired;

    __forceinline ~EffectBuffers() throw() {}
    void FUN_140a9cdc0();
};

void EffectBuffers::FUN_140a9cdc0()
{
    this->EffectBuffers::~EffectBuffers();
}
}   // namespace f4m_140a9cdc0

// @f4 0x140a9ce60
namespace f4m_140a9ce60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9ce60(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9ce60

// @f4 0x140a9cf00
namespace f4m_140a9cf00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9cf00(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9cf00

// @f4 0x140a9cfa0
namespace f4m_140a9cfa0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a9cfa0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a9cfa0
