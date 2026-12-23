// src/f4staging/f4blk_140aa0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140aa1050
namespace f4m_140aa1050 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b38;
extern char DAT_145a65df0;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a9be40(void* table, char* name);
void FUN_140aa37e0(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140aa1050(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b38)
            DAT_145a65b38 = FUN_140a9be40(&DAT_145a65df0, DAT_1458cec18 + 0x10);
        FUN_140aa37e0(&DAT_145a65b38->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b38)
            DAT_145a65b38 = FUN_140a9be40(&DAT_145a65df0, DAT_1458cec18 + 0x10);
        FUN_140aa37e0(&DAT_145a65b38->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140aa1050

// @f4 0x140aa1120
namespace f4m_140aa1120 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_140aa1120(SmallArray8* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140aa1120

// @f4 0x140aa1160
namespace f4m_140aa1160 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1160

// @f4 0x140aa1190
namespace f4m_140aa1190 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1190

// @f4 0x140aa11c0
namespace f4m_140aa11c0 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa11c0

// @f4 0x140aa11f0
namespace f4m_140aa11f0 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa11f0

// @f4 0x140aa1220
namespace f4m_140aa1220 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1220

// @f4 0x140aa1250
namespace f4m_140aa1250 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1250

// @f4 0x140aa1280
namespace f4m_140aa1280 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkIsPipboyActiveEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1280

// @f4 0x140aa12b0
namespace f4m_140aa12b0 {
struct Buffer
{
    void* data;
    uint64_t capacity;
    uint32_t size;
};

void FUN_141b111f0(Buffer* buffer);

void FUN_140aa12b0(Buffer* buffer, bool release)
{
    if (buffer->data)
    {
        if (release)
            FUN_141b111f0(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_140aa12b0

// @f4 0x140aa12e0
namespace f4m_140aa12e0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRolloverSuppressedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa12e0

// @f4 0x140aa1310
namespace f4m_140aa1310 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140aa1310(bool enable);
};

void NiCamera::FUN_140aa1310(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140aa1310

// @f4 0x140aa1340
namespace f4m_140aa1340 {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatTESFormArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1340

// @f4 0x140aa1370
namespace f4m_140aa1370 {
// src: PC_PDB_2019 0x140aa1370
// void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::Clear(bool abFreeMemory) (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its
// small array) and, when asked, frees the scrap storage.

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

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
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

template void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>::Clear(
    bool abFreeMemory);
}   // namespace f4m_140aa1370

// @f4 0x140aa1410
namespace f4m_140aa1410 {
extern "C" void FUN_140aa1be0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b11be0(void* self);

struct Cls_140aa1410 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x78];
    uint32_t count88;
};

extern "C" void FUN_140aa1410(Cls_140aa1410* self, uint8_t flag)
{
    void* p;
    if (self->flags & 0x80000000U) {
        p = &self->data;
    } else {
        p = self->data;
    }
    if (p != nullptr) {
        FUN_140aa1be0(self, 0, self->count88);
        if (flag != 0) {
            FUN_141b11be0(self);
        }
        self->count88 = 0;
    }
}
}   // namespace f4m_140aa1410

// @f4 0x140aa1550
namespace f4m_140aa1550 {
extern "C" {
    void FUN_140a9da60(void* param);
}

void FUN_140aa1550(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        FUN_140a9da60(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140aa1550

// @f4 0x140aa1570
namespace f4m_140aa1570 {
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
void FUN_140aa1570(OptionalHandleRef* optional)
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
}   // namespace f4m_140aa1570

// @f4 0x140aa15e0
namespace f4m_140aa15e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140aa0e00(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140aa15e0(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140aa0e00(source);
}
}   // namespace f4m_140aa15e0

// @f4 0x140aa16f0
namespace f4m_140aa16f0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140aa1050(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140aa16f0(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140aa1050(source);
}
}   // namespace f4m_140aa16f0

// @f4 0x140aa1760
namespace f4m_140aa1760 {
class BSFixedStringCS {
    const char* data;
};

class InventoryItemDisplayData;
extern InventoryItemDisplayData* FUN_140aece00(InventoryItemDisplayData*);

class InventoryItemDisplayData {
    BSFixedStringCS itemName;
    unsigned itemCount;
    unsigned equipState;
    unsigned filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140aa1760
void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            FUN_140aece00(next);
}
}   // namespace f4m_140aa1760

// @f4 0x140aa18e0
namespace f4m_140aa18e0 {
// addr: 0x140aa18e0
// src: reasoned name, PC_PDB_2019 0x140aa18e0

extern "C" char DAT_142c4bb83[];
extern "C" bool FUN_140044040(void* apString, const char* apText, unsigned __int64 auiLength);

struct RefCounted_140aa18e0
{
    void* vtbl;
    long refCount;
};

struct ButtonInfo_140aa18e0
{
    char* pString;
    unsigned short uiLength;
    unsigned short uiCapacity;
    RefCounted_140aa18e0* pObject;
    unsigned int uiValue;
    bool bFlag;
};

struct BSTOptional_140aa18e0
{
    ButtonInfo_140aa18e0 value;
    bool hasValue;
};

void FUN_140aa18e0(BSTOptional_140aa18e0* self, const ButtonInfo_140aa18e0& arValue)
{
    if (self) {
        ButtonInfo_140aa18e0* pInfo = &self->value;
        pInfo->pString = 0;
        pInfo->uiLength = 0;
        pInfo->uiCapacity = 0;
        FUN_140044040(pInfo, arValue.pString ? arValue.pString : DAT_142c4bb83, 0);
        pInfo->pObject = arValue.pObject;
        if (arValue.pObject)
            _InterlockedIncrement(&arValue.pObject->refCount);
        pInfo->uiValue = arValue.uiValue;
        pInfo->bFlag = arValue.bFlag;
    }
    self->hasValue = true;
}
}   // namespace f4m_140aa18e0

// @f4 0x140aa19a0
namespace f4m_140aa19a0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b427c0(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140aa19a0(OptionalPlacedF8* optional)
{
    if (optional) {
        FUN_141b427c0(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140aa19a0

// @f4 0x140aa19f0
namespace f4m_140aa19f0 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_140aa19f0(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_140aa19f0

// @f4 0x140aa1a00
namespace f4m_140aa1a00 {
void FUN_141b11be0();

void FUN_140aa1a00(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140aa1a00

// @f4 0x140aa1a10
namespace f4m_140aa1a10 {
// FUN_140aa1a10: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a10 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a10();
};

void Object_140aa1a10::FUN_140aa1a10()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a10

// @f4 0x140aa1a20
namespace f4m_140aa1a20 {
// FUN_140aa1a20: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a20 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a20();
};

void Object_140aa1a20::FUN_140aa1a20()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a20

// @f4 0x140aa1a30
namespace f4m_140aa1a30 {
// FUN_140aa1a30: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a30 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a30();
};

void Object_140aa1a30::FUN_140aa1a30()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a30

// @f4 0x140aa1a40
namespace f4m_140aa1a40 {
struct Object_140aa1a40
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_140aa1a40();
};

// Calls virtual function 0 with 0.
void Object_140aa1a40::FUN_140aa1a40()
{
    Call(0);
}
}   // namespace f4m_140aa1a40

// @f4 0x140aa1a50
namespace f4m_140aa1a50 {
// FUN_140aa1a50: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a50 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a50();
};

void Object_140aa1a50::FUN_140aa1a50()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a50

// @f4 0x140aa1a60
namespace f4m_140aa1a60 {
// FUN_140aa1a60: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a60 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a60();
};

void Object_140aa1a60::FUN_140aa1a60()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a60

// @f4 0x140aa1a70
namespace f4m_140aa1a70 {
// FUN_140aa1a70: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a70 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a70();
};

void Object_140aa1a70::FUN_140aa1a70()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a70

// @f4 0x140aa1a80
namespace f4m_140aa1a80 {
// FUN_140aa1a80: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a80 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aa1a80();
};

void Object_140aa1a80::FUN_140aa1a80()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a80

// @f4 0x140aa1a90
namespace f4m_140aa1a90 {
// Does nothing (an empty override or callback).
void FUN_140aa1a90()
{
}
}   // namespace f4m_140aa1a90

// @f4 0x140aa1aa0
namespace f4m_140aa1aa0 {
// Does nothing (an empty override or callback).
void FUN_140aa1aa0()
{
}
}   // namespace f4m_140aa1aa0

// @f4 0x140aa1ab0
namespace f4m_140aa1ab0 {
// Does nothing (an empty override or callback).
void FUN_140aa1ab0()
{
}
}   // namespace f4m_140aa1ab0

// @f4 0x140aa1ac0
namespace f4m_140aa1ac0 {
// Does nothing (an empty override or callback).
void FUN_140aa1ac0()
{
}
}   // namespace f4m_140aa1ac0

// @f4 0x140aa1ad0
namespace f4m_140aa1ad0 {
// Does nothing (an empty override or callback).
void FUN_140aa1ad0()
{
}
}   // namespace f4m_140aa1ad0

// @f4 0x140aa1ae0
namespace f4m_140aa1ae0 {
// Does nothing (an empty override or callback).
void FUN_140aa1ae0()
{
}
}   // namespace f4m_140aa1ae0

// @f4 0x140aa1af0
namespace f4m_140aa1af0 {
// Does nothing (an empty override or callback).
void FUN_140aa1af0()
{
}
}   // namespace f4m_140aa1af0

// @f4 0x140aa1b00
namespace f4m_140aa1b00 {
// Does nothing (an empty override or callback).
void FUN_140aa1b00()
{
}
}   // namespace f4m_140aa1b00

// @f4 0x140aa1b10
namespace f4m_140aa1b10 {
// Does nothing (an empty override or callback).
void FUN_140aa1b10()
{
}
}   // namespace f4m_140aa1b10

// @f4 0x140aa1b20
namespace f4m_140aa1b20 {
// Does nothing (an empty override or callback).
void FUN_140aa1b20()
{
}
}   // namespace f4m_140aa1b20

// @f4 0x140aa1b30
namespace f4m_140aa1b30 {
// Does nothing (an empty override or callback).
void FUN_140aa1b30()
{
}
}   // namespace f4m_140aa1b30

// @f4 0x140aa1b40
namespace f4m_140aa1b40 {
// Does nothing (an empty override or callback).
void FUN_140aa1b40()
{
}
}   // namespace f4m_140aa1b40

// @f4 0x140aa1b50
namespace f4m_140aa1b50 {
// Does nothing (an empty override or callback).
void FUN_140aa1b50()
{
}
}   // namespace f4m_140aa1b50

// @f4 0x140aa1b60
namespace f4m_140aa1b60 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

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

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<8>*) throw();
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

class BGSInventoryItem {
public:
    class Stack;
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > StackEntry;

template<>
// src: PC_PDB_2019 0x140aa1b60
void BSTArray<StackEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    StackEntry* next = static_cast<StackEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~StackEntry();
}
}   // namespace f4m_140aa1b60

// @f4 0x140aa1be0
namespace f4m_140aa1be0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140aa1be0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

struct Elem_140aa1be0 {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
};

struct RefCounted_140aa1be0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140aa1be0(Cls_140aa1be0* self, uint32_t index, uint32_t count)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    Elem_140aa1be0* elem = reinterpret_cast<Elem_140aa1be0*>(reinterpret_cast<uint8_t*>(base) + (static_cast<uint64_t>(index) << 5));
    if (count == 0) {
        return;
    }
    uint64_t n = count;
    do {
        void* rc = elem->unk10;
        if (rc != nullptr) {
            RefCounted_140aa1be0* r = reinterpret_cast<RefCounted_140aa1be0*>(rc);
            if (_InterlockedDecrement(&r->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        void* ptr = elem->unk00;
        if (ptr != nullptr) {
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
            elem->unk00 = nullptr;
        }
        elem = reinterpret_cast<Elem_140aa1be0*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
        --n;
    } while (n != 0);
}
}   // namespace f4m_140aa1be0

// @f4 0x140aa1d40
namespace f4m_140aa1d40 {
// An object with a byte flag at +0x20.  src: reasoned name
struct Object {
    char unknown000[0x20];
    uint8_t flag;

    void FUN_140aa1d40();
};

void FUN_140a9da60(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_140aa1d40()
{
    FUN_140a9da60(this);
    flag = 0;
}
}   // namespace f4m_140aa1d40

// @f4 0x140aa1d60
namespace f4m_140aa1d60 {
extern "C" void FUN_140aa1d60(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* ref = *reinterpret_cast<uint8_t**>(p);
    if (ref != nullptr) {
        ref += 0x20;
        long prev = _InterlockedExchangeAdd(reinterpret_cast<long*>(ref + 8), -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            typedef void (*ReleaseFunc)(void*);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vtable[1]);
            func(ref);
        }
    }
    p[8] = 0;
}
}   // namespace f4m_140aa1d60

// @f4 0x140aa1e00
namespace f4m_140aa1e00 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140aa1e00(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140aa1e00

// @f4 0x140aa1e80
namespace f4m_140aa1e80 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts8 {
    BSTSmallArrayHeapAllocator<0x8> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x2
// bytes through the small-array allocator's functor.
void FUN_140aa1e80(SmallArrayParts8* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8>>(&array->allocator), count, 0x2);
}
}   // namespace f4m_140aa1e80

// @f4 0x140aa1ec0
namespace f4m_140aa1ec0 {
extern const void* const DAT_142d18d38[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142d18d38, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0x18);
}
}   // namespace f4m_140aa1ec0

// @f4 0x140aa1f00
namespace f4m_140aa1f00 {
// The small-array allocator: the flags/count word at +0x00 and the inline
// elements at +0x08.  src: reasoned name
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t m_uiFlags;   // +0x00
    uint32_t m_uiPad04;   // +0x04
    union {
        void* m_pData;          // +0x08 (heap form)
        uint16_t m_auInline[4]; // +0x08 (inline form)
    };
};

// The small array: the allocator header and the base at +0x10.  src: reasoned name
struct SmallArray {
    BSTSmallArrayHeapAllocator<8> m_kAllocator;  // +0x00
    BSTArrayBase m_kBase;                        // +0x10
};

// Inserts an uninitialised slot and moves the tail.  src: traced callee
extern "C" bool FUN_141b10e10(BSTArrayBase* pBase, void* pFunctor, void* pData,
                              uint32_t uiCount, uint32_t uiIndex,
                              uint32_t uiItemSize);

// Inserts the value at the index.  src: reasoned name
bool FUN_140aa1f00(SmallArray* self, uint32_t uiIndex, uint16_t* pValue)
{
    int32_t iFlags = self->m_kAllocator.m_uiFlags;
    uint32_t uiCount = iFlags & 0x7fffffff;
    void* pData = (iFlags < 0) ? (void*)self->m_kAllocator.m_auInline
                               : self->m_kAllocator.m_pData;

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >
        functor(&self->m_kAllocator);
    bool ok = FUN_141b10e10(&self->m_kBase, &functor, pData, uiCount, uiIndex,
                            sizeof(uint16_t));
    if (ok)
    {
        uint16_t* pSlot = (uint16_t*)((self->m_kAllocator.m_uiFlags & 0x80000000)
                                          ? (void*)self->m_kAllocator.m_auInline
                                          : self->m_kAllocator.m_pData) + uiIndex;
        if (pSlot != NULL)
            *pSlot = *pValue;
    }

    return ok;
}
}   // namespace f4m_140aa1f00
