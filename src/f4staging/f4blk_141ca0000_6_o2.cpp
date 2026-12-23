// src/f4staging/f4blk_141ca0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x141ca6060
namespace f4m_141ca6060 {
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
void FUN_141ca6060(Object* object) {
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
}   // namespace f4m_141ca6060

// @f4 0x141ca6110
namespace f4m_141ca6110 {
void FUN_141b159c0(void* object);

class BSTaskThread
{
public:
    virtual void unknown000();

    ~BSTaskThread()
    {
        CloseHandle(threadHandle);
        FUN_141b159c0(this);
    }

    uint8_t unknown008[0x80];
    HANDLE threadHandle;
};

void FUN_141ca6110(BSTaskThread* object)
{
    object->~BSTaskThread();
}
}   // namespace f4m_141ca6110

// @f4 0x141ca6140
namespace f4m_141ca6140 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_141ca6140(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_141ca6140

// @f4 0x141ca6280
namespace f4m_141ca6280 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e2e338[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_141ca6280(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e2e338;
    CloseHandle(apArg1->m88);
    FUN_141b159c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141ca6280

// @f4 0x141ca62f0
namespace f4m_141ca62f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141ca62f0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_141ca62f0

// @f4 0x141ca6340
namespace f4m_141ca6340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ca2f60(void*, int);

void* FUN_141ca6340(void* apArg1, int apArg2)
{
    FUN_141ca2f60(apArg1, apArg2);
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
}   // namespace f4m_141ca6340

// @f4 0x141ca63a0
namespace f4m_141ca63a0 {
extern const unsigned char DAT_142e2e338[];  // BSTaskThread vtable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];         // MemoryManager initialization buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                // MemoryManager initialization fence  // src: PDB 1.10.155

extern "C" __declspec(dllimport) int CloseHandle(void* hObject);  // src: PDB 1.10.155

void FUN_141b159c0(void* thread);  // BSThread::~BSThread  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* memory, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, unsigned* fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: PDB 1.10.155 (IOManagerThread : BSTaskThread; only the members this function touches).
struct IOManagerThread
{
    const void* vftable;  // 0x00
    char pad08[0x80];     // 0x08
    void* taskEvent;      // 0x88, TaskEvent.hEvent
};

// IOManagerThread::`scalar deleting destructor'  // src: PDB 1.10.155
IOManagerThread* FUN_141ca63a0(IOManagerThread* self, int flags)
{
    self->vftable = DAT_142e2e338;
    CloseHandle(self->taskEvent);
    FUN_141b159c0(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141ca63a0

// @f4 0x141ca6410
namespace f4m_141ca6410 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IOSystemTask, vtable slot 0 is its scalar deleting destructor)
class IOSystemTask
{
public:
	virtual ~IOSystemTask() {}

	void* FUN_141ca6410(unsigned int flags);
};

void* IOSystemTask::FUN_141ca6410(unsigned int flags)
{
	this->IOSystemTask::~IOSystemTask();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141ca6410

// @f4 0x141ca6460
namespace f4m_141ca6460 {
extern volatile long DAT_145fff090;
extern const void* const DAT_142e2e368[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI IOTask; REASONED destroys the object and conditionally releases its storage.
void* DeleteIOTask(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e2e368;
    _InterlockedDecrement(&DAT_145fff090);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141ca6460

// @f4 0x141ca64d0
namespace f4m_141ca64d0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141ca64d0(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141ca64d0(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141ca64d0

// @f4 0x141ca6530
namespace f4m_141ca6530 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTaskManagerWaitAction* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::Add(BSTEventSinkBSTaskManagerWaitAction* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTaskManagerWaitAction**>(data)[index]) BSTEventSinkBSTaskManagerWaitAction*(item);
    }
    return index;
}
}   // namespace f4m_141ca6530

// @f4 0x141ca6590
namespace f4m_141ca6590 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace f4m_141ca6590

// @f4 0x141ca65d0
namespace f4m_141ca65d0 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTaskManagerWaitActionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTaskManagerWaitAction*));
}
}   // namespace f4m_141ca65d0

// @f4 0x141ca6610
namespace f4m_141ca6610 {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IOManager_DBEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(IOManager::DBEntry) */);
}
}   // namespace f4m_141ca6610

// @f4 0x141ca6660
namespace f4m_141ca6660 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca6660

// @f4 0x141ca6690
namespace f4m_141ca6690 {
struct BSTEventSinkBSTaskManagerWaitAction;  // BSTEventSink<BSTaskManagerWaitAction>

// BSTArray<BSTEventSink<BSTaskManagerWaitAction>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerWaitActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTaskManagerWaitActionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca6690

// @f4 0x141ca66c0
namespace f4m_141ca66c0 {
struct IOManager_DBEntry;  // IOManager::DBEntry

// BSTArray<IOManager::DBEntry, BSTArrayHeapAllocator>
struct IOManager_DBEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IOManager_DBEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ca66c0

// @f4 0x141ca66f0
namespace f4m_141ca66f0 {
// FUN_141ca66f0: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141ca66f0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141ca66f0 {
    void FUN_141ca66f0();

    uint64_t       table[0x200];  // 0
    Bucket_141ca66f0 buckets[4];    // 1000
};

void Object_141ca66f0::FUN_141ca66f0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141ca66f0

// @f4 0x141ca67d0
namespace f4m_141ca67d0 {
class IOTask {
public:
    virtual ~IOTask();
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
};

struct IOManagerScheduleAccess {
    static uint64_t GetKey(const IOTask* n) { return n->iKey; }
};

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x141ca67d0
template <>
void BSTIntrusiveRBTree<IOTask, uint64_t, IOManagerScheduleAccess>::Insert(
    IOTask*& arpTreeRoot,
    IOTask* apInsertNode,
    IOTask*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    IOTask* pparent;
    IOTask* pcurrent = arpTreeRoot;
    uint64_t insertKey = IOManagerScheduleAccess::GetKey(apInsertNode);
    bool found = false;
    do {        uint64_t curKey = IOManagerScheduleAccess::GetKey(pcurrent);

        pparent = pcurrent;
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        IOTask* cur = apInsertNode;
        IOTask* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->uiParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < IOManagerScheduleAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if ((~par->uiParentAndBlack & 1) != 0) {
            for (;;) {
                IOTask* grandParent = reinterpret_cast<IOTask*>(par->uiParentAndBlack & ~static_cast<uintptr_t>(1));
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141ca67d0

// @f4 0x141ca6910
namespace f4m_141ca6910 {
struct BSTEventSinkBSTaskManagerTaskCycleComleteEvent;  // BSTEventSink<BSTaskManagerTaskCycleComleteEvent>

// BSTArray<BSTEventSink<BSTaskManagerTaskCycleComleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTaskManagerTaskCycleComleteEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTaskManagerTaskCycleComleteEvent*));
}
}   // namespace f4m_141ca6910

// @f4 0x141ca6940
namespace f4m_141ca6940 {
struct ArrayEntry;

int FUN_141b10d10(uint32_t* count, ArrayEntry** entries,
    uint32_t destination, uint32_t source, uint32_t moveCount, uint32_t entrySize);

struct PointerArray {
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int FUN_141ca6940(uint32_t destination, uint32_t source, uint32_t moveCount);
};

int PointerArray::FUN_141ca6940(uint32_t destination, uint32_t source, uint32_t moveCount)
{
    return FUN_141b10d10(&count, entries, destination, source, moveCount, sizeof(*entries));
}
}   // namespace f4m_141ca6940

// @f4 0x141ca6970
namespace f4m_141ca6970 {
struct Queue_141ca6970
{
    void* slots[512];      // 0x0000
    volatile long readIndex;    // 0x1000
    uint8_t pad1004[0x7c];
    volatile long cleanIndex;   // 0x1080
    uint8_t pad1084[0x7c];
    volatile long writeIndex;   // 0x1100

    void* FUN_141ca6970();
};

void* Queue_141ca6970::FUN_141ca6970()
{
    long read = readIndex;
    while (read != writeIndex)
    {
        if (_InterlockedCompareExchange(&readIndex, read + 1, read) == read)
        {
            void* item = slots[read & 0x1ff];
            slots[read & 0x1ff] = 0;
            _mm_mfence();
            long clean = cleanIndex;
            while (slots[cleanIndex & 0x1ff] == 0)
            {
                if (cleanIndex == readIndex)
                    break;
                if (_InterlockedCompareExchange(&cleanIndex, clean + 1, clean) != clean)
                    break;
                clean = cleanIndex;
            }
            return item;
        }
        read = readIndex;
    }
    return 0;
}
}   // namespace f4m_141ca6970

// @f4 0x141ca6a30
namespace f4m_141ca6a30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ca6a30Functor {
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
        Unknown141ca6a30Functor functor;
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

class UnknownEvent141ca6a30;
class Unknown141ca6a30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ca6a30 {
public:
    virtual ~UnknownSink141ca6a30();
    virtual int ProcessEvent(const UnknownEvent141ca6a30* event, Unknown141ca6a30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ca6a30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ca6a30*> sinks;
    BSTArray<UnknownSink141ca6a30*> pendingRegisters;
    BSTArray<UnknownSink141ca6a30*> pendingUnregisters;
    int8_t notifying;

    void FUN_141ca6a30(const UnknownEvent141ca6a30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ca6a30::FUN_141ca6a30(const UnknownEvent141ca6a30* event)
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
}   // namespace f4m_141ca6a30

// @f4 0x141ca6d30
namespace f4m_141ca6d30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141ca6d30Functor {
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
        Unknown141ca6d30Functor functor;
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

class UnknownEvent141ca6d30;
class Unknown141ca6d30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141ca6d30 {
public:
    virtual ~UnknownSink141ca6d30();
    virtual int ProcessEvent(const UnknownEvent141ca6d30* event, Unknown141ca6d30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141ca6d30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141ca6d30*> sinks;
    BSTArray<UnknownSink141ca6d30*> pendingRegisters;
    BSTArray<UnknownSink141ca6d30*> pendingUnregisters;
    int8_t notifying;

    void FUN_141ca6d30(const UnknownEvent141ca6d30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141ca6d30::FUN_141ca6d30(const UnknownEvent141ca6d30* event)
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
}   // namespace f4m_141ca6d30
