// src/f4staging/f4blk_141dc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <xmmintrin.h>

// @f4 0x141dc8070
namespace f4m_141dc8070 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141dc8070Functor {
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
        Unknown141dc8070Functor functor;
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

class UnknownEvent141dc8070;
class Unknown141dc8070;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141dc8070 {
public:
    virtual ~UnknownSink141dc8070();
    virtual int ProcessEvent(const UnknownEvent141dc8070* event, Unknown141dc8070* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141dc8070 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141dc8070*> sinks;
    BSTArray<UnknownSink141dc8070*> pendingRegisters;
    BSTArray<UnknownSink141dc8070*> pendingUnregisters;
    int8_t notifying;

    void FUN_141dc8070(const UnknownEvent141dc8070* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141dc8070::FUN_141dc8070(const UnknownEvent141dc8070* event)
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
}   // namespace f4m_141dc8070

// @f4 0x141dc8480
namespace f4m_141dc8480 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141dc8480(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141dc8480

// @f4 0x141dc8640
namespace f4m_141dc8640 {
void FUN_141dc8640(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141dc8640

// @f4 0x141dc86a0
namespace f4m_141dc86a0 {
class SmallArray_141dc86a0
{
public:
    void FUN_141dc86a0(uint32_t index, uint32_t removeCount);

    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[0xa0];
    };
    BSTArrayBase base;          // 0xa8
};

void SmallArray_141dc86a0::FUN_141dc86a0(uint32_t index, uint32_t removeCount)
{
    uint32_t count = removeCount;
    uint32_t tail = base.size - index - removeCount;
    if (tail < count) count = tail;
    uint32_t newEnd = base.size - count;
    void* data = (flags & 0x80000000) ? (void*)inlineData : heapData;
    base.MoveItems(data, index, newEnd, count, 8);
    base.size -= removeCount;
}
}   // namespace f4m_141dc86a0

// @f4 0x141dc8710
namespace f4m_141dc8710 {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void HknpBodyPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(HknpBody*));
}
}   // namespace f4m_141dc8710

// @f4 0x141dc8770
namespace f4m_141dc8770 {
extern __declspec(thread) unsigned char g_146a8d539[];

struct Node {
    char pad0[24];
    int state;                  // +0x18
    char pad1c[28];
    void* lock;                 // +0x38
    char pad40[48];
    __m128 position;            // +0x70
    char pad80[48];
    __m128 velocity;            // +0xb0
};
struct Holder { char pad[16]; Node* node; };   // +0x10

__int64 FUN_141a6e260(Node*);
void FUN_141a6ebe0(__int64);
void FUN_141d6d890(void*);
void FUN_141d6d8b0(void*);
void FUN_141d6d8f0(void*);

void FUN_141dc8770(Holder* self, const __m128* pos)
{
    Node* n = self->node;
    if (n) {
        void* lock = n->lock;
        unsigned int mode = 1;
        if (g_146a8d539[0] == 0) {
            if (lock)
                FUN_141d6d890(lock);
        } else {
            lock = 0;
            mode = 2;
        }
        n->position = *pos;
        if (n->lock)
            FUN_141a6ebe0(FUN_141a6e260(n));
        self->node->velocity = _mm_setzero_ps();
        n->state = 0;
        if (lock) {
            if (mode == 0)
                FUN_141d6d8f0(lock);
            else
                FUN_141d6d8b0(lock);
        }
    }
}
}   // namespace f4m_141dc8770

// @f4 0x141dc8860
namespace f4m_141dc8860 {
// src: PC_PDB_2019 0x141dc8860 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, QAllocSize, QBuffer, Allocate, Reallocate, Deallocate and their parameters); the scrap
// heap pointer at 0 is not used here; a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount,
                    unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();

protected:
    uint8_t unknown000[0x8];
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, DecRefCount); the decremented count in a named local
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (the first base's size, 0x10; its members are not used here)
class hknpCharacterProxyListener
{
public:
    virtual ~hknpCharacterProxyListener();

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases: the controller's reference count sits in its second base, at 0x10)
class bhkCharacterController : public NiRefObject
{
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
};

// src: PDB 1.10.155 (member, the default constructor and the destructor)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and ConstructDefaultItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(NiPointer<bhkCharProxyController>));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(NiPointer<bhkCharProxyController>));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace f4m_141dc8860

// @f4 0x141dc89a0
namespace f4m_141dc89a0 {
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

void FUN_141dc8640(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141dc89a0(EventSinkLists* source, void* sink)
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
            FUN_141dc8640(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141dc89a0

// @f4 0x141dc8c60
namespace f4m_141dc8c60 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc8c60() {
}
}   // namespace f4m_141dc8c60

// @f4 0x141dc8c70
namespace f4m_141dc8c70 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc8c70() {
}
}   // namespace f4m_141dc8c70

// @f4 0x141dc8c80
namespace f4m_141dc8c80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};


void FUN_141dc8c80(Object* apArg1)
{
    apArg1->m18 = 0;
}
}   // namespace f4m_141dc8c80

// @f4 0x141dc8c90
namespace f4m_141dc8c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (hkMemoryRouter::s_memoryRouter, the TLS slot of the thread's router)
extern unsigned long DAT_145b02960;

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void slowBlockFree(void* p, int numBytes) throw();

public:
    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

// src: Havok (hkDeallocateStack)
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    __forceinline ~hkArray() { _clearAndDeallocate(Allocator::get()); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>)
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray() : m_initialCapacity(0)
    {
        this->m_data = 0;
        this->m_capacityAndFlags = hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

class hknpCharacterProxyInternals;

// src: Havok (hknpCharacterProxy)
class hknpCharacterProxy
{
public:
    // src: Havok (hknpCharacterProxy::TriggerShape)
    struct TriggerShape
    {
        unsigned int m_bodyId;      // 00
        unsigned int m_shapeKey;    // 04
        unsigned int m_flags;       // 08
    };

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy) throw();
};

// src: Havok (hknpCharacterProxyInternals)
class hknpCharacterProxyInternals
{
public:
    void updateOverlappingTriggers(const hkLocalArray<hknpCharacterProxy::TriggerShape>& triggers) throw();
};

// src: PC_PDB_2019 (hknpBSCharacterProxy)
class hknpBSCharacterProxy : public hknpCharacterProxy
{
public:
    void clearOverlappingTriggers();
};

// src: PC_PDB_2019 0x141dc8c90
void hknpBSCharacterProxy::clearOverlappingTriggers()
{
    hknpCharacterProxyInternals* internals = getInternals(this);
    hkLocalArray<TriggerShape> emptyTriggerA;
    internals->updateOverlappingTriggers(emptyTriggerA);
}
}   // namespace f4m_141dc8c90

// @f4 0x141dc8d70
namespace f4m_141dc8d70 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc8d70() {
}
}   // namespace f4m_141dc8d70

// @f4 0x141dc8d80
namespace f4m_141dc8d80 {
// Empty stub: returns immediately without touching any state.
void FUN_141dc8d80() {
}
}   // namespace f4m_141dc8d80

// @f4 0x141dc8d90
namespace f4m_141dc8d90 {
void* FUN_141a6e260(void* self);
void FUN_141a8b000(void* obj, float value, void* arg);

void FUN_141dc8d90(void* self, float value, void* arg)
{
    void* obj = FUN_141a6e260(self);
    FUN_141a8b000(obj, value, arg);
}
}   // namespace f4m_141dc8d90
