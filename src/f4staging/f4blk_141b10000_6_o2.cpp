// src/f4staging/f4blk_141b10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141b16060
namespace f4m_141b16060 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b16060(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b16060

// @f4 0x141b160b0
namespace f4m_141b160b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b160b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b160b0

// @f4 0x141b16100
namespace f4m_141b16100 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSCoreMessage::Event>*, BSTEventSink<BSCoreMessage::Event>*>: tells whether two items are the same.
struct BSTEventSinkBSCoreMessage_EventEqualFunctor {
    bool operator()(const BSTEventSinkBSCoreMessage_Event* a, const BSTEventSinkBSCoreMessage_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& array, BSTEventSinkBSCoreMessage_Event*& key, BSTEventSinkBSCoreMessage_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSCoreMessage_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b16100

// @f4 0x141b16160
namespace f4m_141b16160 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSCoreMessage_EventPtrArray& array, BSTEventSinkBSCoreMessage_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSCoreMessage_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b16160

// @f4 0x141b161c0
namespace f4m_141b161c0 {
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
RecordArray* FUN_141b161c0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b161c0

// @f4 0x141b161e0
namespace f4m_141b161e0 {
// src: PC_PDB_2019 0x141b161e0

// kernel32 InitializeCriticalSection, through its import slot
extern void (__stdcall* DAT_142c17540)(void* pCriticalSection);

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

// A Win32 critical section (40 bytes).
class BSCriticalSection
{
public:
    BSCriticalSection() { DAT_142c17540(&kCriticalSection); }

    struct CriticalSection
    {
        void* pDebugInfo;
        long lLockCount;
        long lRecursionCount;
        void* hOwningThread;
        void* hLockSemaphore;
        unsigned __int64 uiSpinCount;
    } kCriticalSection;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

template <class Event>
class BSTEventSink;

namespace BSCoreMessage
{
    struct Event;
}

template <class Event>
class BSTEventSource
{
public:
    BSTEventSource();

    BSCriticalSection mLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <>
BSTEventSource<BSCoreMessage::Event>::BSTEventSource() : cNotifying(0)
{
}
}   // namespace f4m_141b161e0

// @f4 0x141b16250
namespace f4m_141b16250 {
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

// The Windows critical section, as the Windows SDK defines it.  src: public documentation
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* section);

// A critical section owned by an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSCriticalSection {
    BSCriticalSection() { InitializeCriticalSection(&section); }

    CRITICAL_SECTION section;
};

// The message handlers and which kinds are on.  src: reasoned (.data)
extern void* DAT_145b5b720[4];
extern bool DAT_145b5b740[2];
extern bool DAT_145b5b748[10];

namespace BSCoreMessage {
// Sends the engine's core messages.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class MessageSource {
public:
    MessageSource();

    BSCriticalSection section;
    BSTArray handlers;
    BSTArray pending;
    BSTArray queued;
    bool sending;
};

// src: modding community (Buffout 4 PDB)
MessageSource::MessageSource() : sending(false)
{
    DAT_145b5b720[0] = 0;
    DAT_145b5b720[1] = 0;
    DAT_145b5b720[2] = 0;
    DAT_145b5b720[3] = 0;
    DAT_145b5b740[0] = false;
    DAT_145b5b740[1] = false;
    for (int i = 0; i < 10; ++i) {
        DAT_145b5b748[i] = true;
    }
}
}
}   // namespace f4m_141b16250

// @f4 0x141b162f0
namespace f4m_141b162f0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b162f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSCoreMessage_EventPtrArray::FUN_141b162f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b162f0

// @f4 0x141b16330
namespace f4m_141b16330 {
struct HeapArray_141b16330
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedArrays_141b16330
{
    uint8_t unk00[0x28];
    HeapArray_141b16330 first;    
    HeapArray_141b16330 second;   
    HeapArray_141b16330 third;    
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_141b16330(HeapArray_141b16330* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void FUN_141b16330(LockedArrays_141b16330* object)
{
    ClearArray_141b16330(&object->third);
    ClearArray_141b16330(&object->second);
    ClearArray_141b16330(&object->first);
    DeleteCriticalSection((CRITICAL_SECTION*)object);
}
}   // namespace f4m_141b16330

// @f4 0x141b16410
namespace f4m_141b16410 {
struct BSTHeapPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// src: reasoned name from adding an uninitialized pointer slot and copying the supplied pointer.
uint32_t AppendBSTHeapPointer(BSTHeapPointerArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    const uint32_t index = array->elements.AddUninitialized(allocator, array->allocator.capacity, sizeof(value));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_141b16410

// @f4 0x141b16470
namespace f4m_141b16470 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSCoreMessage_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace f4m_141b16470

// @f4 0x141b164b0
namespace f4m_141b164b0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSCoreMessage_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b164b0

// @f4 0x141b164f0
namespace f4m_141b164f0 {
struct BSTEventSinkBSCoreMessage_Event;  // BSTEventSink<BSCoreMessage::Event>

// BSTArray<BSTEventSink<BSCoreMessage::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSCoreMessage_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSCoreMessage_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSCoreMessage_Event*));
}
}   // namespace f4m_141b164f0

// @f4 0x141b16520
namespace f4m_141b16520 {
extern "C" {
extern uint32_t DAT_145b5bb60;
extern uint32_t DAT_145b5bbe8;
extern char DAT_145b5bb70[];
extern char DAT_142bfd3a0[];
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void FUN_141b16250(void* arg);
void FUN_142936bcc(void* arg);
}

// Initializes the global object on first use and returns it.
char* FUN_141b16520()
{
    uint32_t prev = DAT_145b5bb60;
    if (prev != 2) {
        prev = static_cast<uint32_t>(_InterlockedCompareExchange(
            reinterpret_cast<long*>(&DAT_145b5bb60), 1, 0));
        if (prev == 1) {
            uint32_t spins = 0;
            do {
                unsigned long ms;
                if (spins < 10000) {
                    ++spins;
                    ms = 0;
                } else {
                    ms = 1;
                }
                Sleep(ms);
                prev = DAT_145b5bb60;
            } while (prev == 1);
        }
    }
    uint32_t flag = DAT_145b5bbe8;
    if (!(flag & 1)) {
        DAT_145b5bbe8 = flag | 1;
        FUN_141b16250(DAT_145b5bb70);
        FUN_142936bcc(&DAT_142bfd3a0);
    }
    if (prev == 0) {
        _mm_mfence();
        DAT_145b5bb60 = 2;
    }
    return DAT_145b5bb70;
}
}   // namespace f4m_141b16520

// @f4 0x141b165d0
namespace f4m_141b165d0 {
struct Listener;

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Listener** Items() { return (Listener**)data; }

    __forceinline uint32_t Find(Listener* item)
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i) {
            if (found != 0xffffffff)
                break;
            if (Items()[i] == item)
                found = i;
        }
        return found;
    }

    __forceinline void AddUnique(Listener* item)
    {
        if (Find(item) != 0xffffffff)
            return;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff) {
            Listener** slot = &Items()[index];
            if (slot)
                *slot = item;
        }
    }

    __forceinline void Remove(Listener* item)
    {
        uint32_t index = 0xffffffff;
        uint32_t total = size;
        for (uint32_t i = 0; i < total; ++i) {
            if (index != 0xffffffff)
                break;
            if (Items()[i] == item)
                index = i;
        }
        if (index == 0xffffffff)
            return;
        uint32_t count = 1;
        uint32_t remaining = total - index - 1;
        if (remaining < count)
            count = remaining;
        MoveItems(data, index, total - count, count, 8);
        --size;
    }
};

struct ListenerHub {
    CRITICAL_SECTION cs;
    ListenerArray primary;
    ListenerArray pending;
    ListenerArray registered;
    uint8_t usePending;
    char pad[7];

    void FUN_141b165d0(Listener* listener);
};

void ListenerHub::FUN_141b165d0(Listener* listener)
{
    if (!listener)
        return;
    EnterCriticalSection(&cs);
    if (usePending > 0)
        pending.AddUnique(listener);
    else
        primary.AddUnique(listener);
    registered.Remove(listener);
    LeaveCriticalSection(&cs);
}
}   // namespace f4m_141b165d0

// @f4 0x141b16750
namespace f4m_141b16750 {
void FUN_141b16750(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b16750

// @f4 0x141b167b0
namespace f4m_141b167b0 {
struct TrackedPointerArray {  // src: reasoned name from the stored pointer entries
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct TrackedPointerLists {  // src: reasoned name from the synchronized pointer arrays
    CRITICAL_SECTION lock;
    TrackedPointerArray active;
    TrackedPointerArray pending;
    TrackedPointerArray deferred;
    uint8_t deferRemoval;
};

void FUN_141b16750(TrackedPointerArray* entries, uint32_t index, uint32_t count);

// src: reasoned name from the pointer removal and deferral operations
void RemoveTrackedPointer(TrackedPointerLists* lists, void* entry)
{
    if (!entry)
        return;

    EnterCriticalSection(&lists->lock);

    uint32_t index = UINT32_MAX;
    if (lists->deferRemoval > 0) {
        TrackedPointerArray& entries = lists->deferred;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == entry)
                index = i;
        }

        if (index == UINT32_MAX) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entries.allocator);
            const uint32_t slot = entries.array.AddUninitialized(
                allocator, entries.allocator.capacity, sizeof(entry));
            if (slot != UINT32_MAX)
                new (&static_cast<void**>(entries.allocator.data)[slot]) void*(entry);
        }
    } else {
        TrackedPointerArray& entries = lists->active;
        for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i) {
            if (static_cast<void**>(entries.allocator.data)[i] == entry)
                index = i;
        }

        if (index != UINT32_MAX)
            FUN_141b16750(&entries, index, 1);
    }

    TrackedPointerArray& entries = lists->pending;
    index = UINT32_MAX;
    size_t position = 0;
    for (uint32_t i = 0; i < entries.array.size && index == UINT32_MAX; ++i, ++position) {
        if (static_cast<void**>(entries.allocator.data)[position] == entry)
            index = i;
    }

    if (index != UINT32_MAX) {
        const uint32_t remaining = entries.array.size - index - 1;
        const uint32_t moveCount = remaining < 1 ? remaining : 1;
        entries.array.MoveItems(entries.allocator.data, index, entries.array.size - moveCount,
                               moveCount, sizeof(entry));
        --entries.array.size;
    }

    LeaveCriticalSection(&lists->lock);
}
}   // namespace f4m_141b167b0

// @f4 0x141b16930
namespace f4m_141b16930 {
extern unsigned int DAT_143845970;

// src: reasoned; stores the value, capped at 64. Name unknown.
void FUN_141b16930(unsigned int value)
{
    DAT_143845970 = value < 0x40 ? value : 0x40;
}
}   // namespace f4m_141b16930

// @f4 0x141b16950
namespace f4m_141b16950 {
// Rounds value up to the next power of two (a power of two is returned unchanged).  src: reasoned name
unsigned int RoundUpToPowerOfTwo(unsigned int value)
{
    --value;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    return value + 1;
}
}   // namespace f4m_141b16950

// @f4 0x141b16980
namespace f4m_141b16980 {
// Reasoned: fills a run of 32-bit values with -1.
void FUN_141b16980(uint32_t* values, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        values[i] = 0xFFFFFFFF;
}
}   // namespace f4m_141b16980

// @f4 0x141b169b0
namespace f4m_141b169b0 {
// src: PC_PDB_2019 0x141b169b0
// BSTSmallIndexScatterTableUtil::ResizeTable: grow the index table to the next power of two (at least 2), or clear
// the existing one when it is already big enough. Returns the table's size.

extern char DAT_1438cc980[];          // MemoryManager singleton storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its init state (uiinitFence)
extern unsigned int DAT_143845978[];  // the shared empty table every new scatter table starts with

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

    static void Free(void* apMemory)
    {
        GetSingleton().Deallocate(apMemory, false);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

struct BSTSmallIndexScatterTableUtil
{
    static unsigned int* NewTable(unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize, unsigned int auiNewSize);
};

// Smallest power of two that is >= auiValue.
inline unsigned int NextPowerOfTwo(unsigned int auiValue)
{
    unsigned int uiValue = auiValue - 1;
    uiValue |= uiValue >> 1;
    uiValue |= uiValue >> 2;
    uiValue |= uiValue >> 4;
    uiValue |= uiValue >> 8;
    uiValue |= uiValue >> 16;
    return uiValue + 1;
}

unsigned int BSTSmallIndexScatterTableUtil::ResizeTable(unsigned int*& arpTableA, unsigned int auiOldSize,
    unsigned int auiNewSize)
{
    unsigned int uiSize = auiNewSize > 2 ? NextPowerOfTwo(auiNewSize) : 2;
    if (auiOldSize < uiSize) {
        unsigned int* pOldTable = arpTableA;
        arpTableA = NewTable(uiSize);
        if (pOldTable != DAT_143845978)
            MemoryManager::Free(pOldTable);
    } else if (arpTableA == DAT_143845978) {
        arpTableA = NewTable(uiSize);
    } else {
        unsigned int* pTable = arpTableA;
        for (unsigned int i = 0; i < auiOldSize; ++i)
            pTable[i] = 0xFFFFFFFF;
        uiSize = auiOldSize;
    }
    return uiSize;
}
}   // namespace f4m_141b169b0

// @f4 0x141b16ab0
namespace f4m_141b16ab0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

uint32_t* FUN_141b16ab0(uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    uint32_t* data = (uint32_t*)DAT_1438cc980.Allocate((uint64_t)count * sizeof(uint32_t), 0, false);
    for (uint32_t i = 0; i < count; ++i)
        data[i] = 0xffffffff;
    return data;
}
}   // namespace f4m_141b16ab0

// @f4 0x141b16b20
namespace f4m_141b16b20 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" char DAT_143845978;

extern "C" void FUN_141b16b20(void* self)
{
    if (self == &DAT_143845978) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, self, false);
}
}   // namespace f4m_141b16b20

// @f4 0x141b16bb0
namespace f4m_141b16bb0 {
namespace CompactingStore
{
    struct StoreBlock
    {
        char unk00[8];
        long refCount;
    };

    class HandleType;

    class Accessor
    {
    public:
        StoreBlock* pStoreBlock;
        void* pAddress;
    private:
        friend class HandleType;
        static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
    };

    class HandleType
    {
    public:
        StoreBlock* pStoreBlock;
        void FUN_141b16bb0(Accessor& arAccess) const;
    };

    void HandleType::FUN_141b16bb0(Accessor& arAccess) const
    {
        if (arAccess.pStoreBlock != pStoreBlock)
        {
            if (arAccess.pStoreBlock)
                _InterlockedDecrement(&arAccess.pStoreBlock->refCount);
            StoreBlock* blk = pStoreBlock;
            arAccess.pStoreBlock = blk;
            arAccess.pAddress = blk ? Accessor::BeginStoreBlockAccess(blk) : 0;
        }
    }
}
}   // namespace f4m_141b16bb0

// @f4 0x141b16c20
namespace f4m_141b16c20 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_141b16c20(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141b16c20

// @f4 0x141b16c40
namespace f4m_141b16c40 {
extern "C" {
    void* FUN_141b16de0(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* FUN_141b16c40(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = FUN_141b16de0(value);
    return self;
}
}   // namespace f4m_141b16c40

// @f4 0x141b16ca0
namespace f4m_141b16ca0 {
void* FUN_141b16de0(void* object);

struct Pair_141b16ca0 {
    void* object;  // 00
    void* extra;   // 08
};

// src: reasoned; copies the object and derives its companion with FUN_141b16de0 (null without one). Name unknown.
Pair_141b16ca0* FUN_141b16ca0(Pair_141b16ca0* pair, void* const* object)
{
    void* p = *object;
    pair->object = p;
    if (p) {
        pair->extra = FUN_141b16de0(p);
        return pair;
    }
    pair->extra = 0;
    return pair;
}
}   // namespace f4m_141b16ca0

// @f4 0x141b16ce0
namespace f4m_141b16ce0 {
// src: reasoned; a held object with a reference count at +8
struct Counted_141b16ce0 {
    void* vtable;            // 00
    volatile long refCount;  // 08
};

struct Holder_141b16ce0 {
    Counted_141b16ce0* object;  // 00
};

// src: reasoned; drops one reference from the held object when there is one. Name unknown.
void FUN_141b16ce0(const Holder_141b16ce0* holder)
{
    Counted_141b16ce0* object = holder->object;
    if (object) {
        _InterlockedDecrement(&object->refCount);
    }
}
}   // namespace f4m_141b16ce0

// @f4 0x141b16d00
namespace f4m_141b16d00 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct Object
{
    RefCounted* target;
    uint64_t unknown008;
};

Object* FUN_141b16d00(Object* object, Object* source)
{
    RefCounted* current = object->target;
    if (source->target != current)
    {
        if (current)
            _InterlockedDecrement(&current->refCount);
        object->target = source->target;
        object->unknown008 = source->unknown008;
        source->target = nullptr;
        source->unknown008 = 0;
    }
    return object;
}
}   // namespace f4m_141b16d00

// @f4 0x141b16d40
namespace f4m_141b16d40 {
extern "C" void* FUN_141b16de0(void* self);

struct FUN_141b16d40_RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
    uint32_t unk0c;
};

struct FUN_141b16d40_Struct {
    FUN_141b16d40_RefCounted* unk00;
    void* unk08;
};

extern "C" FUN_141b16d40_Struct* FUN_141b16d40(FUN_141b16d40_Struct* self, FUN_141b16d40_Struct* other)
{
    FUN_141b16d40_RefCounted* old = self->unk00;
    if (old != other->unk00) {
        if (old != nullptr) {
            _InterlockedDecrement(&old->refCount);
        }
        FUN_141b16d40_RefCounted* next = other->unk00;
        self->unk00 = next;
        void* result;
        if (next != nullptr) {
            result = FUN_141b16de0(next);
        } else {
            result = nullptr;
        }
        self->unk08 = result;
    }
    return self;
}
}   // namespace f4m_141b16d40

// @f4 0x141b16d90
namespace f4m_141b16d90 {
struct Object_141b16d90
{
    void*         vtable;
    volatile long refCount; // 0x08
};

void* FUN_141b16de0(Object_141b16d90* object);

// A handle: the object (counted) and its cached data.
struct Handle_141b16d90
{
    Object_141b16d90* object; // 0x00
    void*             data;   // 0x08
};

struct Source_141b16d90
{
    void FUN_141b16d90(Handle_141b16d90* handle) const; // assign into the handle

    Object_141b16d90* object; // 0x00
};

void Source_141b16d90::FUN_141b16d90(Handle_141b16d90* handle) const
{
    if (object != handle->object)
    {
        if (handle->object)
        {
            _InterlockedDecrement(&handle->object->refCount);
        }
        handle->object = object;
        handle->data = object ? FUN_141b16de0(object) : NULL;
    }
}
}   // namespace f4m_141b16d90

// @f4 0x141b16de0
namespace f4m_141b16de0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off between attempts: yields for the first 10000 tries, then sleeps.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// Pointer guarded by a reader count (low 31 bits) and a writer bit (bit 31).
struct ReadGuardedPointer
{
    void* object;
    uint32_t lockState;

    void* FUN_141b16de0();
};

// Registers one more reader, spinning while a writer holds the lock, and returns the pointer.
void* ReadGuardedPointer::FUN_141b16de0()
{
    SpinWait wait = { 0 };
    uint32_t expected = lockState & 0x7FFFFFFF;
    bool acquired = false;
    while (!acquired)
    {
        uint32_t current = _InterlockedCompareExchange(reinterpret_cast<long*>(&lockState), expected + 1, expected);
        if (current == expected)
        {
            acquired = true;
        }
        else
        {
            expected = current & 0x7FFFFFFF;
            wait.Wait();
        }
    }
    return object;
}
}   // namespace f4m_141b16de0

// @f4 0x141b16e60
namespace f4m_141b16e60 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    Object2* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    unsigned char m38;
    uint8_t pad39[0x20f];
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    int m270;
    uint8_t pad274[0x4];
    void* m278;
    int m280;
    uint8_t pad284[0x4];
    void* m288;
    int m290;
    uint8_t pad294[0x4];
    int m298;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142e0afd0[];
void FUN_141b1df80(void*, void*, void*);
extern "C" void* FUN_142936d38(void*, int, uintptr_t);

extern "C" uint32_t (__stdcall *DAT_142c175c0)();
extern "C" uint32_t (__stdcall *DAT_142c17528)();
extern "C" void* (__stdcall *DAT_142c17410)(void*, uintptr_t, uintptr_t, uint32_t);

Object* FUN_141b16e60(Object* apArg1, void* apArg2, void* apArg3)
{
    void* value3 = apArg3;
    void* value2 = apArg2;
    Object* value1 = apArg1;
    FUN_141b1df80(value1, value2, value3);
    int zero = 0;
    *(void**)value1 = (void*)DAT_142e0afd0;
    (&value1->m8)[0] = zero;
    (&value1->m10)[0] = (Object2*)(uintptr_t)zero;
    (&value1->m18)[0] = (void*)(uintptr_t)zero;
    (&value1->m20)[0] = (void*)(uintptr_t)zero;
    (&value1->m28)[0] = (void*)(uintptr_t)zero;
    (&value1->m30)[0] = (void*)(uintptr_t)zero;
    (&value1->m248)[0] = (void*)(uintptr_t)zero;
    (&value1->m250)[0] = (void*)(uintptr_t)zero;
    (&value1->m258)[0] = (void*)(uintptr_t)zero;
    (&value1->m260)[0] = (void*)(uintptr_t)zero;
    (&value1->m268)[0] = (void*)(uintptr_t)zero;
    uint32_t value4 = DAT_142c175c0();
    (&value1->m278)[0] = (void*)(uintptr_t)zero;
    (&value1->m280)[0] = zero;
    (&value1->m288)[0] = (void*)(uintptr_t)zero;
    *(void**)((uint8_t*)value1 + 0x290) = (void*)(uintptr_t)zero;
    (&value1->m270)[0] = (int)value4;
    uint32_t value5 = DAT_142c17528();
    (&value1->m298)[0] = value5;

    uint32_t value6;
    uint32_t value7;
    if ((uint64_t)value2 <= 0x10000)
    {
        value6 = 0x20000;
        value7 = 0x10000;
    }
    else
    {
        value6 = ((uint32_t)(uint64_t)value2 + 0xffff) & 0xffff0000;
        if ((uint64_t)value3 <= 0x10000)
        {
            value7 = 0x10000;
        }
        else
        {
            value7 = ((uint32_t)(uint64_t)value3 + 0xffff) & 0xffff0000;
            value7 = value7 - 0x10000;
        }
    }

    uint32_t value8save = value6;
    void* value8 = DAT_142c17410(0, value6, 0x2000, 4);
    void* value9 = (uint8_t*)value8 + value7;
    (&value1->m10)[0] = (Object2*)value8;
    (&value1->m20)[0] = value9;
    (&value1->m18)[0] = value9;
    DAT_142c17410(value8, value7, 0x1000, 4);

    Object2* value11 = value1->m10;
    void* value12 = (uint8_t*)value11 + value8save;
    (&value1->m28)[0] = value12;
    (&value1->m260)[0] = (uint8_t*)value12 - 0x10;
    void* value13 = (uint8_t*)value12 - 0x10000;
    (&value1->m258)[0] = value13;
    DAT_142c17410(value13, 0x10000, 0x1000, 4);

    Object2* value14 = value1->m10;
    (&value14->m0)[0] = (void*)(uintptr_t)value7;
    (&value14->m10)[0] = value14;
    (&value14->m8)[0] = value14;
    (&value1->m248)[0] = value14;
    (&value1->m30)[0] = value14;
    (&value1->m290)[0] = 1;
    (&value1->m288)[0] = (void*)(uintptr_t)value7;
    FUN_142936d38(&value1->m38, 0, 0x210);
    return value1;
}
}   // namespace f4m_141b16e60
