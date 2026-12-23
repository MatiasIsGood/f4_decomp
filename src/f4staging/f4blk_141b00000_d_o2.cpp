// src/f4staging/f4blk_141b00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b0d020
namespace f4m_141b0d020 {
// The class vtable.  src: symbol (??_7BSCompanionSocket@@6B@)
extern "C" char DAT_142e0a8c0[];

// Closes the socket.  src: traced callee
extern "C" void FUN_141b67100(void* self);

// Destroys the array sub-object at +0x10.  src: traced callee
extern "C" void FUN_141b0d480(void* pBase);

// The companion socket.  src: RTTI (BSCompanionSocket)
struct BSCompanionSocket {
    void* m_pVTable;               // +0x00
    uint8_t m_pad08[0x08];         // +0x08
    uint8_t m_kBase10[0x58];       // +0x10
    volatile bool m_bFlag68;       // +0x68
};

// Destroys the companion socket.  src: RTTI (BSCompanionSocket)
//
// The flag is volatile so cl materializes the bool with `movzx eax, byte ptr
// [rcx+0x68]; test al, al` after the vtable store, instead of hoisting a
// `cmp byte ptr [rcx+0x68], 0` above it.
void FUN_141b0d020(BSCompanionSocket* self)
{
    self->m_pVTable = DAT_142e0a8c0;

    if (self->m_bFlag68)
        FUN_141b67100(self);

    FUN_141b0d480(&self->m_kBase10);
}
}   // namespace f4m_141b0d020

// @f4 0x141b0d060
namespace f4m_141b0d060 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b0da20(void*);

void FUN_141b0d060(Object* apArg1)
{
    FUN_141b0da20(&apArg1->m10);
}
}   // namespace f4m_141b0d060

// @f4 0x141b0d070
namespace f4m_141b0d070 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b0dc30(void*);

void FUN_141b0d070(Object* apArg1)
{
    FUN_141b0dc30(&apArg1->m10);
}
}   // namespace f4m_141b0d070

// @f4 0x141b0d080
namespace f4m_141b0d080 {
extern uint32_t DAT_143846ff8;
extern uint32_t DAT_143846ffc;
extern uint32_t DAT_143847000;

bool FUN_141b0d080(uint32_t type, bool flag)
{
    if (DAT_143846ff8 == type || DAT_143846ffc == type || (DAT_143847000 == type && flag))
        return true;
    return false;
}
}   // namespace f4m_141b0d080

// @f4 0x141b0d0b0
namespace f4m_141b0d0b0 {
// The socket error.  src: PC_PDB_2019
class BSSocketError
{
public:
    int PlatformCode;
};

// The base socket.  src: PC_PDB_2019
class BSSocket
{
public:
    char pad008[8];
    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnected event.  src: reasoned
struct OnCompanionDisconnectedEvent
{
    bool m_bFlag;
};

// The disconnect event source.  src: reasoned
class EventSource
{
public:
    char pad000[0x58];
};
extern "C" void FUN_141b0d720(EventSource* self, const OnCompanionDisconnectedEvent* ev);

// The companion socket.  src: PC_PDB_2019
class BSCompanionSocket : public BSSocket
{
public:
    EventSource onDisconnectedEventSource;   // 0x10 (size 0x58)
    volatile bool bisConnected;              // 0x68

    virtual BSSocketError Send(const unsigned char* apBufferC, unsigned long long auiBufferSize);
};

// The disconnect error codes.  src: reasoned
extern "C" int DAT_143846ff8;
extern "C" int DAT_143846ffc;
extern "C" int DAT_143847000;

// src: PC_PDB_2019 0x141b0d0b0
BSSocketError BSCompanionSocket::Send(const unsigned char* apBufferC, unsigned long long auiBufferSize)
{
    BSSocketError err = BSSocket::Send(apBufferC, auiBufferSize);
    if (DAT_143846ff8 == err.PlatformCode
        || DAT_143846ffc == err.PlatformCode
        || DAT_143847000 == err.PlatformCode)
    {
        bisConnected = false;
        OnCompanionDisconnectedEvent ev;
        memset(&ev, 0, sizeof(ev));
        FUN_141b0d720(&onDisconnectedEventSource, &ev);
    }
    return err;
}
}   // namespace f4m_141b0d0b0

// @f4 0x141b0d110
namespace f4m_141b0d110 {
// src: modding community (BSResource::ErrorCode-style result: a 32-bit code, returned through the caller's buffer)
struct CompanionSocketResult {
    uint32_t code;

    CompanionSocketResult(const CompanionSocketResult& other) : code(other.code) {}
};

extern uint32_t DAT_145c05e64;  // the codes that mean the companion lost its connection
extern uint32_t DAT_143846ff8;
extern uint32_t DAT_143846ffc;

// src: reasoned layout: the connection-state event (one bool)
struct CompanionConnectionEvent {
    bool connected;

};

void FUN_141b0d720(void* connection, const CompanionConnectionEvent& event);  // sends the connection-state event

// src: RTTI (.?AVBSCompanionSocket@@); fields from this function
class CompanionSocketView {
public:
    CompanionSocketResult FUN_141b0d110(void* buffer, void* size, uint64_t* transferred);
    CompanionSocketResult FUN_141b671b0(void* buffer, void* size, uint64_t* transferred);  // the base socket's slot 1

    void* vtable;
    void* unk08;
    uint8_t connection[0x58];  // 10
    bool connected;            // 68
};

// src: RTTI (slot 1 of BSCompanionSocket's vtable); the function's name is not known. Runs the base socket's
// transfer and, when nothing moved and the result is one of the disconnect codes, marks the companion disconnected.
CompanionSocketResult CompanionSocketView::FUN_141b0d110(void* buffer, void* size, uint64_t* transferred)
{
    CompanionSocketResult result = FUN_141b671b0(buffer, size, transferred);
    if (*transferred == 0 && (DAT_145c05e64 == result.code || DAT_143846ff8 == result.code || DAT_143846ffc == result.code)) {
        connected = false;
        CompanionConnectionEvent event = CompanionConnectionEvent();
        FUN_141b0d720(connection, event);
    }
    return result;
}
}   // namespace f4m_141b0d110

// @f4 0x141b0d190
namespace f4m_141b0d190 {
struct OnCompanionDisconnected
{
    struct Event
    {
        uint8_t dummy;
    };
};

struct BSTEventSourceOnCompanionDisconnected
{
    void* listener0;
    void* listener8;
    void* listener10;
    void* listener18;
    void* listener20;
    void* listener28;
    void* listener30;
    void* listener38;
    void* listener40;
    void* listener48;
    void* listener50;
};

void FUN_141b0d720(BSTEventSourceOnCompanionDisconnected*, const OnCompanionDisconnected::Event&);

struct BSSocket
{
    void* vtable;
    void* socketData;
};

struct BSCompanionSocket : BSSocket
{
    BSTEventSourceOnCompanionDisconnected onDisconnectedEventSource;
    volatile bool bisConnected;

    void FUN_141b0d190();
};

void BSCompanionSocket::FUN_141b0d190()
{
    bisConnected = false;
    FUN_141b0d720(&onDisconnectedEventSource, OnCompanionDisconnected::Event());
}
}   // namespace f4m_141b0d190

// @f4 0x141b0d1c0
namespace f4m_141b0d1c0 {
// An empty tag object.
struct Tag141b0d1c0 {
};
struct Member141b0d1c0 {
    uint64_t value;
};
struct Owner141b0d1c0 {
    uint8_t pad00[0x10];
    Member141b0d1c0 member;   // 10
};
void FUN_141b0d720(Member141b0d1c0* member, const Tag141b0d1c0& tag);

void FUN_141b0d1c0(Owner141b0d1c0* owner)
{
    FUN_141b0d720(&owner->member, Tag141b0d1c0());
}
}   // namespace f4m_141b0d1c0

// @f4 0x141b0d210
namespace f4m_141b0d210 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b0d210(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b0d210

// @f4 0x141b0d260
namespace f4m_141b0d260 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b0d260(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b0d260

// @f4 0x141b0d2b0
namespace f4m_141b0d2b0 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OnCompanionDisconnected::Event>*, BSTEventSink<OnCompanionDisconnected::Event>*>: tells whether two items are the same.
struct BSTEventSinkOnCompanionDisconnected_EventEqualFunctor {
    bool operator()(const BSTEventSinkOnCompanionDisconnected_Event* a, const BSTEventSinkOnCompanionDisconnected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& array, BSTEventSinkOnCompanionDisconnected_Event*& key, BSTEventSinkOnCompanionDisconnected_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b0d2b0

// @f4 0x141b0d310
namespace f4m_141b0d310 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOnCompanionDisconnected_EventPtrArray& array, BSTEventSinkOnCompanionDisconnected_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b0d310

// @f4 0x141b0d370
namespace f4m_141b0d370 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141b0d370(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b0d370

// @f4 0x141b0d3b0
namespace f4m_141b0d3b0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B0D3B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B0D3B0();
};

// Starts unlocked with empty lists.
LockedLists141B0D3B0::LockedLists141B0D3B0() : flag(false)
{
}
}   // namespace f4m_141b0d3b0

// @f4 0x141b0d420
namespace f4m_141b0d420 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b0d420();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::FUN_141b0d420()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b0d420

// @f4 0x141b0d480
namespace f4m_141b0d480 {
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
void FUN_141b0d480(Object* object) {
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
}   // namespace f4m_141b0d480

// @f4 0x141b0d570
namespace f4m_141b0d570 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    uint32_t m10;
    uint8_t pad14[0x54];
    volatile unsigned char m68;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142e0a8c0[];
void FUN_141b0d480(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b67100(void*);

void* FUN_141b0d570(Object* apArg1, uint32_t apArg2)
{
    apArg1->m0 = DAT_142e0a8c0;
    if (apArg1->m68 != 0)
    {
        FUN_141b67100(apArg1);
    }
    FUN_141b0d480((uint8_t*)apArg1 + 0x10);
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
}   // namespace f4m_141b0d570

// @f4 0x141b0d5f0
namespace f4m_141b0d5f0 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkOnCompanionDisconnected_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkOnCompanionDisconnected_EventPtrArray::Add(BSTEventSinkOnCompanionDisconnected_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkOnCompanionDisconnected_Event**>(data)[index]) BSTEventSinkOnCompanionDisconnected_Event*(item);
    }
    return index;
}
}   // namespace f4m_141b0d5f0

// @f4 0x141b0d650
namespace f4m_141b0d650 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOnCompanionDisconnected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
}
}   // namespace f4m_141b0d650

// @f4 0x141b0d690
namespace f4m_141b0d690 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b0d690

// @f4 0x141b0d6d0
namespace f4m_141b0d6d0 {
class BSCompanionSocket;

void FUN_141b0d6d0(BSCompanionSocket*)
{
}
}   // namespace f4m_141b0d6d0

// @f4 0x141b0d6e0
namespace f4m_141b0d6e0 {
class BSSocket;

void FUN_141b0d6e0(BSSocket*)
{
}
}   // namespace f4m_141b0d6e0

// @f4 0x141b0d6f0
namespace f4m_141b0d6f0 {
struct BSTEventSinkOnCompanionDisconnected_Event;  // BSTEventSink<OnCompanionDisconnected::Event>

// BSTArray<BSTEventSink<OnCompanionDisconnected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkOnCompanionDisconnected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOnCompanionDisconnected_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkOnCompanionDisconnected_Event*));
}
}   // namespace f4m_141b0d6f0

// @f4 0x141b0d720
namespace f4m_141b0d720 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b0d720Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b0d720Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b0d720;
class Unknown141b0d720;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b0d720 {
public:
    virtual ~UnknownSink141b0d720();
    virtual int ProcessEvent(const UnknownEvent141b0d720* event, Unknown141b0d720* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b0d720 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b0d720*> sinks;
    BSTArray<UnknownSink141b0d720*> pendingRegisters;
    BSTArray<UnknownSink141b0d720*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b0d720(const UnknownEvent141b0d720* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b0d720::FUN_141b0d720(const UnknownEvent141b0d720* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b0d720

// @f4 0x141b0da20
namespace f4m_141b0da20 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_141b0da20(BSTEventSink* sink);
};

void BSTEventSource::FUN_141b0da20(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_141b0da20

// @f4 0x141b0dbd0
namespace f4m_141b0dbd0 {
void FUN_141b0dbd0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b0dbd0

// @f4 0x141b0dc30
namespace f4m_141b0dc30 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b0dbd0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b0dc30(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b0dbd0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b0dc30

// @f4 0x141b0de20
namespace f4m_141b0de20 {
struct Object;
struct Owner;
Owner* FUN_141b0ff10(Object* object);
void FUN_141b10040(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141b0de20(Object* object)
{
    FUN_141b10040(FUN_141b0ff10(object), object);
}
}   // namespace f4m_141b0de20

// @f4 0x141b0de50
namespace f4m_141b0de50 {
struct Object;
struct Owner;
Owner* FUN_141b0ff10(Object* object);
void FUN_141b10260(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141b0de50(Object* object)
{
    FUN_141b10260(FUN_141b0ff10(object), object);
}
}   // namespace f4m_141b0de50

// @f4 0x141b0de80
namespace f4m_141b0de80 {
// MemoryManager destructor: destroys the global store, its two owned stores and every heap, frees the heap tables
// and clears the heap map.

// Destroys the global store; the 2019 PC symbols give only a folded, unverified name for this address.
void FUN_141b1d0a0();

// A heap or store owned by the memory manager.  src: reasoned name
class UnkMemoryHeap
{
public:
    virtual ~UnkMemoryHeap();
};

// src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    ~MemoryManager();

    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    bool initialized;               // src: reasoned name
    uint16_t heapCount;             // src: reasoned name
    uint16_t blockHeapCount;        // src: reasoned name
    UnkMemoryHeap** heaps;          // src: reasoned name
    void* unk10;
    void* heapMap[127];             // src: reasoned name
    uint64_t unk410;
    UnkMemoryHeap** blockHeaps;     // src: reasoned name
    uint64_t unk420;
    uint64_t unk428;
    UnkMemoryHeap* unk430;
    UnkMemoryHeap* unk438;
};

// src: PC_PDB_2019 0x140003ec0
void FreeUnalignedMemory(MemoryManager* manager, void* block);

// src: PC_PDB_2019 0x141b0de80
MemoryManager::~MemoryManager()
{
    FUN_141b1d0a0();
    if (unk438) {
        unk438->~UnkMemoryHeap();
        unk438 = 0;
    }
    if (unk430) {
        unk430->~UnkMemoryHeap();
        unk430 = 0;
    }
    if (heaps) {
        while (heapCount > 0) {
            UnkMemoryHeap* heap = heaps[heapCount - 1];
            heaps[heapCount - 1] = 0;
            --heapCount;
            delete heap;
        }
        UnkMemoryHeap** heapTable = heaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), heapTable);
    }
    memset(heapMap, 0, sizeof(heapMap));
    initialized = false;
    if (unk10) {
        FreeUnalignedMemory(&MemoryManager::Instance(), unk10);
    }
    if (blockHeaps) {
        for (uint16_t i = 0; i < blockHeapCount - 1; ++i) {
            delete blockHeaps[i];
            blockHeaps[i] = 0;
        }
        UnkMemoryHeap** blockHeapTable = blockHeaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), blockHeapTable);
    }
}
}   // namespace f4m_141b0de80

// @f4 0x141b0dff0
namespace f4m_141b0dff0 {
extern __declspec(thread) bool DAT_146a8c8f9;

bool FUN_141b17060(void* stream, uint64_t unk1, uint64_t unk2, void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
void FUN_141b17760(void* stream);
void FUN_141b17b00(void* stream, uint64_t end);
void FUN_141b1c3a0(void* owner);

struct UnkStreamHost
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    void* unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* unk430;
    void* unk438;

    int32_t FUN_141b0eb00(void* source, int32_t previous, bool* handled, uint64_t offset);
    bool FUN_141b0dff0(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
};

bool UnkStreamHost::FUN_141b0dff0(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force)
{
    bool ok = false;
    if (unk438)
    {
        int32_t result = 0;
        bool handled = false;
        bool reopened = false;
        while (!(ok = FUN_141b17060(unk438, 0, 0, target, (uint32_t)offset, (uint32_t)size, context, retry, force)) && retry)
        {
            if (reopened)
            {
                DAT_146a8c8f9 = false;
                FUN_141b17760(unk438);
                result = FUN_141b0eb00(unk028, result, &handled, offset);
                DAT_146a8c8f9 = true;
            }
            else
            {
                if (unk430)
                    FUN_141b1c3a0(unk430);
                FUN_141b17760(unk438);
                FUN_141b17b00(unk438, offset + size);
                reopened = force;
                force = true;
            }
        }
    }
    return ok;
}
}   // namespace f4m_141b0dff0
