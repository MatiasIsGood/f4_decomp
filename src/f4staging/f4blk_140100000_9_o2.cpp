// src/f4staging/f4blk_140100000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109010
namespace f4m_140109010 {
// A 64-byte node of the pool; nodes are chained through next.
struct PoolNode
{
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
    PoolNode* next;
};

void FUN_141b41ed0(uint64_t* destination, const uint64_t* source);

// Per-node record kept in a parallel table: a kind byte and a value.
struct PoolRecord
{
    uint8_t kind;
    uint64_t value;

    void Assign(const PoolRecord& other)
    {
        kind = other.kind;
        FUN_141b41ed0(&value, &other.value);
    }
};

struct NodePool
{
    uint8_t header[0x20000];
    PoolNode nodes[0x3010];
    PoolRecord records[1];

    PoolNode* FUN_140109010(PoolNode* node, PoolRecord* out);
};

// Copies the node's record to out, unlinks the node and returns the node that followed it.
PoolNode* NodePool::FUN_140109010(PoolNode* node, PoolRecord* out)
{
    PoolNode* following = node->next;
    out->Assign(records[(uint32_t)(node - nodes)]);
    node->next = 0;
    return following;
}
}   // namespace f4m_140109010

// @f4 0x140109070
namespace f4m_140109070 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140109070(BSTEventSinkCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::FUN_140109070(BSTEventSinkCellAttachDetachEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCellAttachDetachEvent**>(data)[index]) BSTEventSinkCellAttachDetachEvent*(item);
    }
    return index;
}
}   // namespace f4m_140109070

// @f4 0x1401090d0
namespace f4m_1401090d0 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1401090d0(BSTEventSinkLoadingStatusChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::FUN_1401090d0(BSTEventSinkLoadingStatusChanged_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLoadingStatusChanged_Event**>(data)[index]) BSTEventSinkLoadingStatusChanged_Event*(item);
    }
    return index;
}
}   // namespace f4m_1401090d0

// @f4 0x140109130
namespace f4m_140109130 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140109130(ScrapArray* array, void** element)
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
}   // namespace f4m_140109130

// @f4 0x140109190
namespace f4m_140109190 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140109190(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140109190

// @f4 0x1401091f0
namespace f4m_1401091f0 {
class TESObjectREFR
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    unsigned char m_pad_0000[0x28];         // +0x00
    long m_refCount;                        // +0x28
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};

class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x1401091f0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>;
}   // namespace f4m_1401091f0

// @f4 0x140109260
namespace f4m_140109260 {
struct LockFreeQueue_140109260 {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_140109260(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140109260::FUN_140109260(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3fff] = item;
    long tail = writeTail;
    if (items[tail & 0x3fff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3fff]);
    }
}
}   // namespace f4m_140109260

// @f4 0x140109330
namespace f4m_140109330 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace f4m_140109330

// @f4 0x140109370
namespace f4m_140109370 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
}
}   // namespace f4m_140109370

// @f4 0x1401093b0
namespace f4m_1401093b0 {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace f4m_1401093b0

// @f4 0x1401093f0
namespace f4m_1401093f0 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace f4m_1401093f0

// @f4 0x140109430
namespace f4m_140109430 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESActorBaseUshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
}
}   // namespace f4m_140109430

// @f4 0x140109470
namespace f4m_140109470 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>
class ScrapHeap;

// BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>
struct NiPointerTESObjectREFRArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_140109470

// @f4 0x1401094d0
namespace f4m_1401094d0 {
// The record whose member at +0x20 is handed on.
struct Record094d0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context094d0
{
	void* m_value;  // 00

	~Context094d0() {}
};

void FUN_141c9c950(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void FUN_1401094d0(Context094d0 a_context, void* a_first, void* a_second, void* a_third, Record094d0* a_record)
{
	FUN_141c9c950(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1401094d0

// @f4 0x140109540
namespace f4m_140109540 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCellAttachDetachEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109540

// @f4 0x140109570
namespace f4m_140109570 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109570

// @f4 0x1401095a0
namespace f4m_1401095a0 {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDefaultObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401095a0

// @f4 0x1401095d0
namespace f4m_1401095d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401095d0(bool enable);
};

void NiCamera::FUN_1401095d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401095d0

// @f4 0x140109600
namespace f4m_140109600 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectCELLPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109600

// @f4 0x140109630
namespace f4m_140109630 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectREFRPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109630

// @f4 0x140109660
namespace f4m_140109660 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESActorBaseUshortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109660

// @f4 0x140109690
namespace f4m_140109690 {
// FUN_140109690: empties a scrap array of counted reference pointers: when it has a buffer, destroys each element
// (releasing its reference), gives the buffer back when asked, and sets the size to 0. The references' objects have
// their BSHandleRefObject part (CommonLibF4 BSHandleRefObject.h: the count in the low 10 bits) at +0x20; the array
// follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); private stand-ins until include/ has them.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    void FUN_141b114b0();   // gives the buffer back to the scrap heap

    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    void FUN_140109690(bool release);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void ReferenceArray::FUN_140109690(bool release)
{
    if (allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(allocator._data);
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        if (release)
            allocator.FUN_141b114b0();
        base.size = 0;
    }
}
}   // namespace f4m_140109690

// @f4 0x140109950
namespace f4m_140109950 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_140109950(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_140109950

// @f4 0x1401099a0
namespace f4m_1401099a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_1401099a0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1401099a0

// @f4 0x1401099f0
namespace f4m_1401099f0 {
struct Resource;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b6d030(Resource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1401099f0(void*, Resource* resource)
{
    if (resource)
    {
        FUN_141b6d030(resource);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1401099f0

// @f4 0x140109a50
namespace f4m_140109a50 {
// Does nothing (an empty override or callback).
void FUN_140109a50()
{
}
}   // namespace f4m_140109a50

// @f4 0x140109a60
namespace f4m_140109a60 {
// Does nothing (an empty override or callback).
void FUN_140109a60()
{
}
}   // namespace f4m_140109a60

// @f4 0x140109a70
namespace f4m_140109a70 {
// Does nothing (an empty override or callback).
void FUN_140109a70()
{
}
}   // namespace f4m_140109a70

// @f4 0x140109a80
namespace f4m_140109a80 {
// Does nothing (an empty override or callback).
void FUN_140109a80()
{
}
}   // namespace f4m_140109a80

// @f4 0x140109a90
namespace f4m_140109a90 {
// Does nothing (an empty override or callback).
void FUN_140109a90()
{
}
}   // namespace f4m_140109a90

// @f4 0x140109aa0
namespace f4m_140109aa0 {
// Does nothing (an empty override or callback).
void FUN_140109aa0()
{
}
}   // namespace f4m_140109aa0

// @f4 0x140109ab0
namespace f4m_140109ab0 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void FUN_140109ab0(uint32_t startIdx, uint32_t count);
};

void Container::FUN_140109ab0(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_140109ab0

// @f4 0x140109b20
namespace f4m_140109b20 {
// Does nothing (an empty override or callback).
void FUN_140109b20()
{
}
}   // namespace f4m_140109b20

// @f4 0x140109b30
namespace f4m_140109b30 {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace f4m_140109b30

// @f4 0x140109b40
namespace f4m_140109b40 {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace f4m_140109b40

// @f4 0x140109b50
namespace f4m_140109b50 {
struct BSFixedString { void* p; ~BSFixedString() throw(); };
void FUN_141b41ca0(BSFixedString*) throw();
struct Info { bool flag; BSFixedString name; Info() throw() : flag(false) { FUN_141b41ca0(&name); } };
struct Clip { char pad[0xc]; unsigned int flags; };
struct Graph { void* FUN_14010b270(Clip*, Info*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void FUN_14010a8d0(Clip*, Info*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int FUN_140109b50(Clip* const& clip);
};
int Caps::FUN_140109b50(Clip* const& clip) {
    Clip* c = clip;
    int result = 0;
    unsigned int s = c->flags & 0x70000000;
    if (s == 0x10000000 || s == 0x20000000) {
        Mgr* m = &mgr;
        {
            Info info;
            if (m->graph.FUN_14010b270(c, &info)) m->FUN_14010a8d0(c, &info, 0);
        }
        s = c->flags & 0x70000000;
        if (s != 0x30000000 && s != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace f4m_140109b50

// @f4 0x140109c00
namespace f4m_140109c00 {
extern "C" {
void FUN_141b41ca0(uint64_t* scope);
void* FUN_14010b270(void* entries, const void* key, bool* found);
void FUN_14010a8d0(void* owner, const void* key, bool* found, bool notify);
void FUN_141b41e60(uint64_t* scope);
}

// src: reasoned name
void RemoveRegisteredEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    FUN_141b41ca0(&state.scope);
    if (FUN_14010b270(owner + 0x100, key, &state.found)) {
        FUN_14010a8d0(owner, key, &state.found, false);
    }
    FUN_141b41e60(&state.scope);
}
}   // namespace f4m_140109c00

// @f4 0x140109d10
namespace f4m_140109d10 {
extern "C" const uint8_t* FUN_1403b30f0(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = FUN_1403b30f0(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}
}   // namespace f4m_140109d10

// @f4 0x140109f40
namespace f4m_140109f40 {
class ShadowSceneNode;
extern ShadowSceneNode* DAT_146721b70[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return DAT_146721b70[sceneGraphIndex];
}
}   // namespace f4m_140109f40

// @f4 0x140109f50
namespace f4m_140109f50 {
// The object the accessor reads from. Only one access is visible, so only two things about
// the layout are claimed: the flag sits at +0x40, and it is the top bit of a 16-bit flag
// unit whose other seven bits are read elsewhere. A byte-wide unit would shift and be done;
// the shift-then-mask form needs the wider unit.
struct FlagWordOwner
{
    char reserved[0x40];
    unsigned short lowBits : 7;
    unsigned short highBit : 1;
};

// Reads bit 7 of the flag unit at +0x40 and returns it as 0 or 1. Nothing here says whether
// the caller treats that 0 or 1 as a flag, so the answer is left at the width it is read at.
unsigned char FUN_140109f50(FlagWordOwner* owner)
{
    return owner->highBit;
}
}   // namespace f4m_140109f50

// @f4 0x140109f60
namespace f4m_140109f60 {
struct WordField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint16_t unk10;   // 0x10
    uint16_t word12;  // 0x12
};

uint16_t FUN_140109f60(WordField* self)
{
    return self->word12;
}
}   // namespace f4m_140109f60

// @f4 0x140109f70
namespace f4m_140109f70 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* FUN_140109f70(Obj* self) { return self->m_value; }
}   // namespace f4m_140109f70

// @f4 0x140109f80
namespace f4m_140109f80 {
extern "C" void* FUN_1401046b0(void* self);
// src: PC_PDB_2019 0x140109f80
void* FUN_140109f80(void* self) { return FUN_1401046b0(self); }
}   // namespace f4m_140109f80

// @f4 0x140109f90
namespace f4m_140109f90 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_140109f90(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140109f90

// @f4 0x140109fa0
namespace f4m_140109fa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_140109fa0(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140109fa0

// @f4 0x140109fb0
namespace f4m_140109fb0 {
enum SaveLoadThreadFlags { kDisallowChanges = 1 };

// This query uses only the low byte of the thread's save/load flags.
extern __declspec(thread) unsigned char DAT_146a8c8bc;

class BGSSaveLoadGame {
public:
    bool GetThreadAllowChanges() const;
};

// src: PC_PDB_2019 0x140109fb0
bool BGSSaveLoadGame::GetThreadAllowChanges() const {
    const bool allowed = (DAT_146a8c8bc & kDisallowChanges) == 0;
    return allowed;
}
}   // namespace f4m_140109fb0

// @f4 0x140109fe0
namespace f4m_140109fe0 {
extern "C" float DAT_146721b98[];

float FUN_140109fe0(int32_t index)
{
    float val = DAT_146721b98[index];
    return val;
}
}   // namespace f4m_140109fe0

// @f4 0x140109ff0
namespace f4m_140109ff0 {
struct Record_140109ff0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_140109ff0(const Record_140109ff0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 4);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140109ff0
