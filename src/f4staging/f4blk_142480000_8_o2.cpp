// src/f4staging/f4blk_142480000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142488010
namespace f4m_142488010 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSMusicEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace f4m_142488010

// @f4 0x142488050
namespace f4m_142488050 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIMusicTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIMusicType*));
}
}   // namespace f4m_142488050

// @f4 0x1424880a0
namespace f4m_1424880a0 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMusicEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424880a0

// @f4 0x1424880d0
namespace f4m_1424880d0 {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIMusicTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424880d0

// @f4 0x142488100
namespace f4m_142488100 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_142488100(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_142488100

// @f4 0x142488140
namespace f4m_142488140 {
// src: REASONED; Clears the array and optionally frees its storage.
void FUN_142488140(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_142488140

// @f4 0x142488180
namespace f4m_142488180 {
// Does nothing (an empty override or callback).
void FUN_142488180()
{
}
}   // namespace f4m_142488180

// @f4 0x142488190
namespace f4m_142488190 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To4(uint32_t* fields) {
    fields[18] = 0x4;
}
}   // namespace f4m_142488190

// @f4 0x1424881a0
namespace f4m_1424881a0 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To2(uint32_t* fields) {
    fields[18] = 0x2;
}
}   // namespace f4m_1424881a0

// @f4 0x1424881b0
namespace f4m_1424881b0 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To1(uint32_t* fields) {
    fields[18] = 0x1;
}
}   // namespace f4m_1424881b0

// @f4 0x1424881c0
namespace f4m_1424881c0 {
// Does nothing (an empty override or callback).
void FUN_1424881c0()
{
}
}   // namespace f4m_1424881c0

// @f4 0x1424881d0
namespace f4m_1424881d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void FUN_1424881d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_1424881d0

// @f4 0x1424881e0
namespace f4m_1424881e0 {
// FUN_1424881e0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1424881e0 {
    uint64_t* data;  // 00

    uint64_t* FUN_1424881e0(uint32_t a_index);
};

uint64_t* Object_1424881e0::FUN_1424881e0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1424881e0

// @f4 0x1424881f0
namespace f4m_1424881f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1424881f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1424881f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_1424881f0

// @f4 0x142488230
namespace f4m_142488230 {
// BSIMusicType: PC_PDB_2019 class layout (fields up to the priority)
class BSIMusicType {
public:
    virtual ~BSIMusicType();

    uint32_t uiFlags;     // 0x08
    uint8_t ucPriority;   // 0x0c
};

namespace {
// Orders music types so the lowest priority value sits on top; an empty slot always rises.
struct TrackPriorityCompareFunctor {
    bool operator()(BSIMusicType* apLeft, BSIMusicType* apRight) const
    {
        if (!apLeft)
            return true;
        if (!apRight)
            return false;
        return apLeft->ucPriority > apRight->ucPriority;
    }
};
}

// PC_PDB_2019 class layout: BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    uint32_t MoveDown(uint32_t aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x142488230
template <>
uint32_t BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= HeapArray.size / 2)
        return aiIndex;
    char tempBuffer[sizeof(BSIMusicType*)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer));
    uint32_t uiStart = aiIndex;
    while (aiIndex < HeapArray.size / 2) {
        uint32_t uiChild = aiIndex * 2 + 1;
        if (uiChild < HeapArray.size - 1) {
            BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
            if ((*this)(pItems[uiChild], pItems[uiChild + 1]))
                ++uiChild;
        }
        BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
        if ((*this)(pItems[uiChild], *reinterpret_cast<BSIMusicType**>(tempBuffer)))
            break;
        memcpy_s(&pItems[aiIndex], sizeof(BSIMusicType*), &pItems[uiChild], sizeof(BSIMusicType*));
        aiIndex = uiChild;
    }
    if (aiIndex != uiStart)
        memcpy_s(&static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_142488230

// @f4 0x142488350
namespace f4m_142488350 {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMusicEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace f4m_142488350

// @f4 0x142488380
namespace f4m_142488380 {
// src: PC_PDB_2019 0x142488380

// BSIMusicType: one of the music types the manager can play. The heap only reads the priority, the byte at 0x0C.
// src: PDB 1.10.155 (the names)
class BSIMusicType
{
public:
    void* pVTable;       // 0x00
    uint32_t uiFlags;    // 0x08
    uint8_t ucPriority;  // 0x0C
};

// TrackPriorityCompareFunctor: whether apLeft comes before apRight in the heap: the higher priority first, and a
// missing track ahead of any other. src: PC_PDB_2019 0x142488380 (its own copy in the image is 0x1424871f0)
namespace
{
    struct TrackPriorityCompareFunctor
    {
        bool operator()(const BSIMusicType* apLeft, const BSIMusicType* apRight) const
        {
            if (apLeft == nullptr)
                return true;
            if (apRight == nullptr)
                return false;
            return apLeft->ucPriority > apRight->ucPriority;
        }
    };
}

// BSTBinaryHeap: the entries of a BSTArray, kept in heap order by TCompare. src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, TAllocator> HeapArray;  // 0x00
};

// Moves the entry at aiIndex up while its parent comes before it, and returns the index the entry ends at.
// The entry is copied aside as raw bytes, the size of one T.
// src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
unsigned int BSTBinaryHeap<T, TCompare, TAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    uint8_t tempBuffer[sizeof(T)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    // Q14: `> 0`, not `!= 0`: for the compiler only the greater-than is a condition of its own, so the loop keeps
    // its entry check after the first copy.
    while (aiIndex > 0)
    {
        unsigned int parentIndex = (aiIndex - 1) >> 1;
        if (!(*this)(static_cast<T*>(HeapArray.data)[parentIndex], *reinterpret_cast<T*>(tempBuffer)))
            break;

        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer),
                 &static_cast<T*>(HeapArray.data)[parentIndex], sizeof(tempBuffer));
        aiIndex = parentIndex;
    }

    if (aiIndex != origIndex)
        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));

    return aiIndex;
}

// The music manager's track heap is the instance the image keeps at this address.
template unsigned int BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex);
}   // namespace f4m_142488380

// @f4 0x142488450
namespace f4m_142488450 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown142488450Functor {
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
        Unknown142488450Functor functor;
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

class UnknownEvent142488450;
class Unknown142488450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink142488450 {
public:
    virtual ~UnknownSink142488450();
    virtual int ProcessEvent(const UnknownEvent142488450* event, Unknown142488450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown142488450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink142488450*> sinks;
    BSTArray<UnknownSink142488450*> pendingRegisters;
    BSTArray<UnknownSink142488450*> pendingUnregisters;
    int8_t notifying;

    void FUN_142488450(const UnknownEvent142488450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown142488450::FUN_142488450(const UnknownEvent142488450* event)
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
}   // namespace f4m_142488450

// @f4 0x1424887d0
namespace f4m_1424887d0 {
struct Handler;

inline void* operator new(size_t, void* where) { return where; }

struct HandlerList {
    bool FUN_1424887d0(Handler* const* handler);
    void FUN_142488380(uint32_t index);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends handler and notifies.
bool HandlerList::FUN_1424887d0(Handler* const* handler) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Handler*));
    if (index != 0xffffffff) {
        new (&static_cast<Handler**>(allocator.data)[index]) Handler*(*handler);
    }
    bool added = index != 0xffffffff;
    if (added) {
        FUN_142488380(index);
    }
    return added;
}
}   // namespace f4m_1424887d0

// @f4 0x1424888c0
namespace f4m_1424888c0 {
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
    void FUN_1424888c0(BSTEventSink* sink);
};

void BSTEventSource::FUN_1424888c0(BSTEventSink* sink) {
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
}   // namespace f4m_1424888c0

// @f4 0x142488a80
namespace f4m_142488a80 {
void FUN_142488a80(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_142488a80

// @f4 0x142488ae0
namespace f4m_142488ae0 {
class BSIMusicType;

// Binary heap of music types ordered by track priority, stored in a heap-allocated array.
struct MusicTypeHeap
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSIMusicType** Items() const { return static_cast<BSIMusicType**>(allocator.data); }

    void RemoveImpl(BSIMusicType* const& arElement);
};

void FUN_142488230(MusicTypeHeap* heap, uint32_t index);

// src: PC_PDB_2019 0x142488ae0
void MusicTypeHeap::RemoveImpl(BSIMusicType* const& arElement)
{
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (Items()[i] == arElement)
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                base.size = last;
            }
            else
            {
                BSIMusicType*& slot = Items()[i];
                BSIMusicType*& lastSlot = Items()[last];
                BSIMusicType* removed = slot;
                slot = lastSlot;
                lastSlot = removed;
                --base.size;
                FUN_142488230(this, i);
            }
            count = base.size;
            i = count;
        }
    }
}
}   // namespace f4m_142488ae0

// @f4 0x142488ba0
namespace f4m_142488ba0 {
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

void FUN_142488a80(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_142488ba0(EventSinkLists* source, void* sink)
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
            FUN_142488a80(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_142488ba0

// @f4 0x142488da0
namespace f4m_142488da0 {
uint32_t * FUN_142488da0(uint32_t *argument1)



{

  *argument1 = 0x7f7fffff;

  argument1[1] = 0x7f7fffff;

  argument1[2] = 0x7f7fffff;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = 0;

  argument1[10] = 0xffff;

  return argument1;

}
}   // namespace f4m_142488da0

// @f4 0x142488de0
namespace f4m_142488de0 {
struct RefCounted_142488de0 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Cls_142488de0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_142488de0* unk20;
    uint16_t unk28;
    uint8_t unk2a;
    uint8_t unk2b;
};

extern "C" Cls_142488de0* FUN_142488de0(Cls_142488de0* self, Cls_142488de0* src)
{
    self->unk00 = src->unk00;
    self->unk04 = src->unk04;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    RefCounted_142488de0* p = src->unk20;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->unk28 = src->unk28;
    self->unk2a = src->unk2a;
    self->unk2b = src->unk2b;
    return self;
}
}   // namespace f4m_142488de0

// @f4 0x142488e40
namespace f4m_142488e40 {
struct Shared_142488e40 {
    uint32_t pad00;
    uint32_t pad04;
    volatile long refCount;     // 0x08
};

struct Owner_142488e40 {
    char pad00[0x50];
    Shared_142488e40* shared;   // 0x50
};

struct Source_142488e40 {
    Owner_142488e40* owner;     // 0x00
    uint16_t id;                // 0x08
    char pad0a[6];
    float pos[3];               // 0x10
};

struct Result_142488e40 {
    float pos[3];               // 0x00
    char pad0c[4];
    Owner_142488e40* owner;     // 0x10
    void* pad18;                // 0x18
    Shared_142488e40* shared;   // 0x20
    uint16_t id;                // 0x28
    bool flagA;                 // 0x2a
    bool flagB;                 // 0x2b
};

Result_142488e40* FUN_142488e40(Result_142488e40* self, const Source_142488e40* src) {
    self->pos[0] = src->pos[0];
    self->pos[1] = src->pos[1];
    self->pos[2] = src->pos[2];
    Owner_142488e40* owner = src->owner;
    self->pad18 = 0;
    self->owner = owner;
    self->shared = owner->shared;
    Shared_142488e40* shared = owner->shared;
    if (shared)
        _InterlockedIncrement(&shared->refCount);
    uint16_t id = src->id;
    self->flagA = true;
    self->flagB = false;
    self->id = id;
    return self;
}
}   // namespace f4m_142488e40

// @f4 0x142488e90
namespace f4m_142488e90 {
struct Counted_142488e90
{
    virtual void* Destroy(uint32_t flags);

    volatile long refCount;     // 0x08
};

// Intrusive smart pointer: assignment adds a reference to the new object and drops the old one.
struct CountedPtr_142488e90
{
    CountedPtr_142488e90() throw() : object(0) {}

    CountedPtr_142488e90& operator=(Counted_142488e90* other)
    {
        Counted_142488e90* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
        return *this;
    }

    Counted_142488e90* object;
};

struct Node_142488e90
{
    uint8_t pad[0x50];
    Counted_142488e90* counted; // 0x50
};

struct Src_142488e90
{
    void* handle;               // 0x00
    uint16_t word;              // 0x08
    uint8_t pad0a[6];
    uint32_t a;                 // 0x10
    uint32_t b;                 // 0x14
    uint32_t c;                 // 0x18
};

Node_142488e90* FUN_1424acdf0(void* handle);

struct Dest_FUN_142488e90
{
    Dest_FUN_142488e90(const Src_142488e90& src);

    uint32_t a;                 // 0x00
    uint32_t b;                 // 0x04
    uint32_t c;                 // 0x08
    uint32_t pad0c;
    Node_142488e90* node;       // 0x10
    uint64_t zero18;            // 0x18
    CountedPtr_142488e90 counted;   // 0x20
    uint16_t word;              // 0x28
    bool flag2a;                // 0x2a
    bool flag2b;                // 0x2b
};

Dest_FUN_142488e90::Dest_FUN_142488e90(const Src_142488e90& src)
    : a(src.a), b(src.b), c(src.c),
      node(src.handle ? FUN_1424acdf0(src.handle) : 0),
      zero18(0), word(src.word), flag2a(true), flag2b(false)
{
    if (node)
        counted = node->counted;
}
}   // namespace f4m_142488e90

// @f4 0x142488f30
namespace f4m_142488f30 {
struct RefObject
{
    virtual ~RefObject();
    long m_iRefCount;
};

struct RefOwner
{
    char pad0[0x50];
    RefObject* m_pField50;
};

extern "C" RefOwner* FUN_1424acdf0(void* aHandle);

struct RefSource
{
    void* m_pField00;
    unsigned short volatile m_usField08;
    char pad0A[0x0E];
    float m_fField18;
    float m_fField1C;
    float m_fField20;
};

struct RefTarget
{
    float m_fField00;
    float m_fField04;
    float m_fField08;
    char pad0C[0x04];
    RefOwner* m_pField10;
    void* m_pField18;
    RefObject* m_pField20;
    unsigned short m_usField28;
    unsigned char m_ucField2A;
    unsigned char m_ucField2B;
};

RefTarget* FUN_142488f30(RefTarget* self, const RefSource* src)
{
    self->m_fField00 = src->m_fField18;
    self->m_fField04 = src->m_fField1C;
    self->m_fField08 = src->m_fField20;

    self->m_pField10 = src->m_pField00 ? FUN_1424acdf0(src->m_pField00) : NULL;
    self->m_pField18 = NULL;
    self->m_pField20 = NULL;
    self->m_usField28 = src->m_usField08;
    self->m_ucField2A = 1;
    self->m_ucField2B = 0;

    if (self->m_pField10)
    {
        RefObject* p = self->m_pField10->m_pField50;
        RefObject* old = self->m_pField20;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->m_iRefCount);
            self->m_pField20 = p;
            if (old && _InterlockedDecrement(&old->m_iRefCount) == 0)
                delete old;
        }
    }
    return self;
}
}   // namespace f4m_142488f30

// @f4 0x142488fd0
namespace f4m_142488fd0 {
struct Resource;
struct ResourceSource
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ResourceResult
{
    Resource** entries;
    void* allocator;
    uint32_t count;
};

struct ResourceProvider
{
    virtual void Destroy();
    virtual ResourceResult* Resolve(ResourceSource* source);
};

extern ResourceProvider* DAT_1458ceb18;

struct ResourceKey
{
    uint32_t id;
    uint32_t type;
    uint32_t category;

    void CopyFrom(const ResourceKey& source)
    {
        id = source.id;
        type = source.type;
        category = source.category;
    }
};

struct ResourceLookup
{
    ResourceKey key;
    Resource* directResource;
    ResourceResult* results;
    ResourceSource* source;
    union
    {
        uint32_t packedState;
        struct
        {
            uint16_t index;
            uint8_t flags;
            uint8_t status;
        };
    };
};

ResourceLookup* FUN_142488fd0(ResourceLookup* lookup, const ResourceKey& key,
                              ResourceSource* const& source)
{
    lookup->key.CopyFrom(key);
    lookup->source = source;
    if (source)
        _InterlockedIncrement(&source->referenceCount);
    lookup->packedState = 0xffff;

    if (source)
    {
        ResourceResult* results = DAT_1458ceb18->Resolve(source);
        lookup->results = results;
        if (results && results->count == 1)
        {
            Resource* resource = results->entries[0];
            lookup->results = 0;
            lookup->flags |= 1;
            lookup->directResource = resource;
        }
        else
        {
            lookup->directResource = 0;
            lookup->flags &= ~1;
        }
    }
    else
    {
        lookup->directResource = 0;
        lookup->results = 0;
    }

    return lookup;
}
}   // namespace f4m_142488fd0
