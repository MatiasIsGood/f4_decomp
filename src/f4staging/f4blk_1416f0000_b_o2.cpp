// src/f4staging/f4blk_1416f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416fb010
namespace f4m_1416fb010 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_1416fb010() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_1416fb010() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_1416fb010

// @f4 0x1416fb050
namespace f4m_1416fb050 {
// Always false (a trivial override).
bool FUN_1416fb050()
{
    return false;
}
}   // namespace f4m_1416fb050

// @f4 0x1416fb060
namespace f4m_1416fb060 {
// 128-slot ring buffer shared between threads; the indices are volatile shared state.
struct Queue_1416fb060
{
    bool FUN_1416fb060() const;

    int Count() const
    {
        int w = writeIndex & 0x7f;
        int r = readIndex & 0x7f;
        return w >= r ? w - r : w - r + 0x80;
    }

    char pad000[0x600];
    volatile uint32_t readIndex;     // 0x600
    char pad604[0x700 - 0x604];
    volatile uint32_t writeIndex;    // 0x700
    char pad704[0xe38 - 0x704];
    uint32_t extra;                  // 0xe38
};

bool Queue_1416fb060::FUN_1416fb060() const
{
    bool has = Count() > 0;
    if (!has)
        has = extra != 0;
    return has;
}
}   // namespace f4m_1416fb060

// @f4 0x1416fb0a0
namespace f4m_1416fb0a0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_1416fb0a0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_1416fb0a0

// @f4 0x1416fb0c0
namespace f4m_1416fb0c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1416fb0c0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1416fb0c0

// @f4 0x1416fb0d0
namespace f4m_1416fb0d0 {
extern unsigned char DAT_145b035c0[];
extern void* DAT_145b03598;
void* FUN_1416f7960(void*);

void FUN_1416fb0d0()
{
    if (DAT_145b03598 == 0)
    {
        DAT_145b03598 = FUN_1416f7960(DAT_145b035c0);
    }
}
}   // namespace f4m_1416fb0d0

// @f4 0x1416fb140
namespace f4m_1416fb140 {
extern unsigned char DAT_145b035c0[];
extern void* DAT_145b03598;
void* FUN_1416f7960(void*);

void FUN_1416fb140()
{
    if (DAT_145b03598 == 0)
    {
        DAT_145b03598 = FUN_1416f7960(DAT_145b035c0);
    }
}
}   // namespace f4m_1416fb140

// @f4 0x1416fb1b0
namespace f4m_1416fb1b0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_1416fb1b0() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_1416fb1b0() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_1416fb1b0

// @f4 0x1416fb1e0
namespace f4m_1416fb1e0 {
// src: reasoned; a stub that reports no value.
int FUN_1416fb1e0()
{
    return 0;
}
}   // namespace f4m_1416fb1e0

// @f4 0x1416fb1f0
namespace f4m_1416fb1f0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_1416fb1f0() const;
};

int Owner::FUN_1416fb1f0() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_1416fb1f0

// @f4 0x1416fb220
namespace f4m_1416fb220 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03598;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_1416fb220() {
    if (DAT_145b03598) {
        DAT_145b03598->Destroy(false);
        DAT_145b03598 = nullptr;
    }
}
}   // namespace f4m_1416fb220

// @f4 0x1416fb250
namespace f4m_1416fb250 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* g_145a58600;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSBehaviorGraphSwapSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDM::KillSDM()
{
    if (g_145a58600) {
        g_145a58600->~BSBehaviorGraphSwapSingleton();
        g_145a58600 = nullptr;
    }
}
}   // namespace f4m_1416fb250

// @f4 0x1416fb280
namespace f4m_1416fb280 {
struct GlobalService {
    virtual void Destroy(unsigned flags);
};

extern "C" GlobalService* DAT_145b03598;

void FUN_1416fb280()
{
    if (DAT_145b03598) {
        DAT_145b03598->Destroy(0);
        DAT_145b03598 = 0;
    }
}
}   // namespace f4m_1416fb280

// @f4 0x1416fb2b0
namespace f4m_1416fb2b0 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* g_145a58600;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>
struct BSBehaviorGraphSwapSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDMBase::KillSDM()
{
    if (g_145a58600) {
        g_145a58600->~BSBehaviorGraphSwapSingleton();
        g_145a58600 = nullptr;
    }
}
}   // namespace f4m_1416fb2b0

// @f4 0x1416fb300
namespace f4m_1416fb300 {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_BehaviorGraphSwapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace f4m_1416fb300

// @f4 0x1416fb330
namespace f4m_1416fb330 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1416fb330 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1416fb330(LockFreePointerRing1416fb330* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1416fb330

// @f4 0x1416fb3e0
namespace f4m_1416fb3e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416fb3e0Functor {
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
        Unknown1416fb3e0Functor functor;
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

class UnknownEvent1416fb3e0;
class Unknown1416fb3e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1416fb3e0 {
public:
    virtual ~UnknownSink1416fb3e0();
    virtual int ProcessEvent(const UnknownEvent1416fb3e0* event, Unknown1416fb3e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1416fb3e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1416fb3e0*> sinks;
    BSTArray<UnknownSink1416fb3e0*> pendingRegisters;
    BSTArray<UnknownSink1416fb3e0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1416fb3e0(const UnknownEvent1416fb3e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1416fb3e0::FUN_1416fb3e0(const UnknownEvent1416fb3e0* event)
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
}   // namespace f4m_1416fb3e0

// @f4 0x1416fb740
namespace f4m_1416fb740 {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

extern void *FUN_1416fb330(void *self) throw();
extern void FUN_1416fc110(TransitionPtr &arItem) throw();
extern void FUN_1416f9e50(void *self, void *apElement) throw();
extern void FUN_1416faa90(void *self, bool abFreeMemory) throw();

struct ItemQueueData {
    char m_pad[0x200];
    char m_items[0x600];
    char m_free[0x600];

    __forceinline bool Pop(TransitionPtr &arItem) throw() {
        TransitionPtr *p = static_cast<TransitionPtr *>(FUN_1416fb330(m_items));
        if (p) {
            arItem = *p;
            FUN_1416fc110(*p);
            FUN_1416f9e50(m_free, p);
            return true;
        }
        return false;
    }
};
struct ItemArena {
    char m_head[0x28];
    TransitionPtr *m_pBegin;
    unsigned m_size;
    unsigned m_pad;
};

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    bool Pop(TransitionPtr &arItem) throw();
};

// src: PC_PDB_2019 0x1416fb740
bool QueueWithOverflow::Pop(TransitionPtr &arItem) {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.m_size) {
            arItem = *OverflowA.m_pBegin;
            FUN_1416faa90(&OverflowA, true);
            popped = true;
        }
    }
    return popped;
}
}   // namespace f4m_1416fb740

// @f4 0x1416fb910
namespace f4m_1416fb910 {
extern __declspec(thread) volatile int DAT_146a8c9c0;
void CleanupQueue_GlobalTransitionData_TouchMemoryContext() { DAT_146a8c9c0 = DAT_146a8c9c0; }
}   // namespace f4m_1416fb910

// @f4 0x1416fb930
namespace f4m_1416fb930 {
// Always false (a trivial override).
bool FUN_1416fb930()
{
    return false;
}
}   // namespace f4m_1416fb930

// @f4 0x1416fb940
namespace f4m_1416fb940 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416fb940 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1416fb940& operator=(const hkRefPtr_1416fb940& other)
    {
        if (other.object)
            other.object->addReference();
        if (object)
            object->removeReference();
        object = other.object;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (copy callback: assigns source to destination and reports success; the context is unused)
int AssignHavokReference_1416fb940(void* context, const hkRefPtr_1416fb940& source, hkRefPtr_1416fb940& destination)
{
    destination = source;
    return 0;
}
}   // namespace f4m_1416fb940

// @f4 0x1416fbd00
namespace f4m_1416fbd00 {
// src: reasoned - constant getter
int FUN_1416fbd00()
{
    return 0x40;
}
}   // namespace f4m_1416fbd00

// @f4 0x1416fbd10
namespace f4m_1416fbd10 {
// FUN_1416fbd10: returns zero.
int FUN_1416fbd10()
{
	return 0;
}
}   // namespace f4m_1416fbd10

// @f4 0x1416fbd20
namespace f4m_1416fbd20 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// src: reasoned name (drops one reference of a Havok object, if any)
void RemoveHavokReference_1416fbd20(hkReferencedObject* object)
{
    if (object)
        object->removeReference();
}
}   // namespace f4m_1416fbd20

// @f4 0x1416fbd60
namespace f4m_1416fbd60 {
struct Object;

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

void FUN_1416fabe0(Object*, uint32_t, uint32_t);
void FUN_141b10d10(int*, void*, uint32_t, uint32_t, uint32_t, uint32_t);  // BSTArrayBase::MoveItems (src: f4decomp symbol map)

void FUN_1416fbd60(Object* object, uint32_t value, uint32_t count)
{
    uint32_t index;
    uint32_t flags;

    index = object->unknown010 - value - count;
    flags = count;
    if (index < count)
    {
        flags = index;
    }
    FUN_1416fabe0(object, value, count);
    FUN_141b10d10(&object->unknown010, object->unknown000, value, object->unknown010 - flags, flags, 0x48);
    object->unknown010 = object->unknown010 - count;
}
}   // namespace f4m_1416fbd60

// @f4 0x1416fbde0
namespace f4m_1416fbde0 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1416fbde0(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1416fbde0

// @f4 0x1416fbe60
namespace f4m_1416fbe60 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1416fbe60(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1416fbe60

// @f4 0x1416fbee0
namespace f4m_1416fbee0 {
struct QueuePage20481416fbee0 {
    void* entries[256];
    QueuePage20481416fbee0* next;
};

struct PagedPointerQueue20481416fbee0 {
    QueuePage20481416fbee0* first;
    QueuePage20481416fbee0** tailLink;
    QueuePage20481416fbee0* last;
    QueuePage20481416fbee0* recycled;
    void** writeCursor;
    QueuePage20481416fbee0* readPage;
};

void FUN_141b137e0(PagedPointerQueue20481416fbee0* queue, QueuePage20481416fbee0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_1416fbee0(PagedPointerQueue20481416fbee0* queue, bool releaseMemory)
{
    QueuePage20481416fbee0* page = queue->first;
    QueuePage20481416fbee0* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage20481416fbee0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_1416fbee0

// @f4 0x1416fbf60
namespace f4m_1416fbf60 {
// One 32-entry block of a ChunkedQueue1416fbf60.
struct ChunkedQueueBlock1416fbf60 {
    uint32_t items[32];
    ChunkedQueueBlock1416fbf60* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator1416fbf60 {
    void* FUN_141b138a0(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue1416fbf60 {
    ChunkedQueueAllocator1416fbf60 allocator;
    ChunkedQueueBlock1416fbf60** tailLink;
    ChunkedQueueBlock1416fbf60* writeBlock;
    ChunkedQueueBlock1416fbf60* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock1416fbf60* headBlock;
    uint32_t count;

    uint32_t* AddEntry_1416fbf60();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue1416fbf60::AddEntry_1416fbf60()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock1416fbf60* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock1416fbf60*>(allocator.FUN_141b138a0(sizeof(ChunkedQueueBlock1416fbf60)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_1416fbf60

// @f4 0x1416fbff0
namespace f4m_1416fbff0 {
struct PoolBlock_1416fbff0
{
    void* items[32];
    PoolBlock_1416fbff0* next;
};

struct BlockPool_1416fbff0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1416fbff0** tailLink;
    PoolBlock_1416fbff0* current;
    PoolBlock_1416fbff0* freeList;
    void** cursor;
    PoolBlock_1416fbff0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_1416fbff0* pool, size_t size);

void** FUN_1416fbff0(BlockPool_1416fbff0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1416fbff0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1416fbff0*)FUN_141b138a0(pool, sizeof(PoolBlock_1416fbff0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1416fbff0
