// src/f4staging/f4blk_141b50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141b52050
namespace f4m_141b52050 {
// Windows: makes an event object.  src: Windows SDK (kernel32)
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset, int bInitialState,
    const char* lpName);

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString(const BSFixedString& arOther);
    const char* pData;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// A dynamic array on the heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    explicit BSTArray(uint32_t auiReserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, auiReserve, sizeof(T));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
// An event to wait on.  src: PC_PDB_2019 (class name and field)
class BSEventFlag {
public:
    BSEventFlag() : hEvent(CreateEventA(0, 0, 0, 0)) {}
    void* hEvent;
};

// The number of worker threads.  src: reasoned
extern uint32_t DAT_145be808c;

// The engine's jobs.  src: PC_PDB_2019 (namespace name)
namespace BSJobs {
    // A list of jobs run by the caller's threads.  src: PC_PDB_2019 (class name, field names and types)
    class JobListLocal {
    public:
        // One job.  src: PC_PDB_2019 (struct name); layout src: reasoned
        struct JobInstance {
            uint64_t pad00[3];
        };

        // src: PC_PDB_2019 (bound names)
        JobListLocal(const BSFixedString& arName, unsigned char aucPriority, unsigned int auiMaxThreads,
            unsigned int auiExtraJobs, unsigned int auiMaxJobs, BSEventFlag* apDoneFlag, bool abForceParallel);
        void Reset();

        BSTArray<JobInstance> JobA;                                 // +00
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;          // +18
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;    // +30
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;    // +48
        BSFixedString Name;                                          // +60
        BSEventFlag ThreadSignOffEvent;                              // +68
        BSTAtomicValue<__int64> lDoneGuards[4];                      // +70
        BSTAtomicValue<__int64> CurrentJob;                          // +90
        BSTAtomicValue<__int64> lNumThreadsSignedUp;                 // +98
        BSTAtomicValue<__int64> lVersion;                            // +A0
        BSTAtomicValue<__int64>* lpWaitForGuard;                     // +A8
        BSEventFlag* pEventFlag;                                     // +B0
        unsigned int NumSyncs;                                       // +B8
        unsigned int LastSignalJob;                                  // +BC
        unsigned int CurrentDoneGuard;                               // +C0
        unsigned int UsedThreads;                                    // +C4
        unsigned int Flags;                                          // +C8
        unsigned char OverallPriority;                               // +CC
    };
}

// Reserves room for the jobs, makes the sign-off event and decides whether the list runs in parallel.
// src: PC_PDB_2019 0x141b52050
BSJobs::JobListLocal::JobListLocal(const BSFixedString& arName, unsigned char aucPriority, unsigned int auiMaxThreads,
    unsigned int auiExtraJobs, unsigned int auiMaxJobs, BSEventFlag* apDoneFlag, bool abForceParallel) :
    JobA(auiMaxJobs * 2 + 1 + auiExtraJobs), SignalJobCountA(auiMaxJobs + 1), StalledJobCountA(auiMaxJobs + 1),
    Name(arName), lpWaitForGuard(0), pEventFlag(apDoneFlag), NumSyncs(0), LastSignalJob(0), CurrentDoneGuard(0),
    UsedThreads(auiMaxThreads < 32 ? auiMaxThreads : 32), Flags(0), OverallPriority(aucPriority)
{
    if (DAT_145be808c > 6 && (abForceParallel || UsedThreads > 6))
        Flags = 0x40;
    else
        Flags = 0;
    Reset();
}
}   // namespace f4m_141b52050

// @f4 0x141b52230
namespace f4m_141b52230 {
class BSCriticalSection { public: CRITICAL_SECTION cs; };
class BSThread {
public:
    BSThread();
    virtual ~BSThread();
    BSCriticalSection CriticalSection;
    void* m_ThreadHandle;
    void* m_ParentHandle;
    unsigned int m_ThreadID, m_ParentID;
    volatile bool bThreadIsActive;
};
class BSSemaphore;
namespace BSJobs {
class JobListLocal;
struct ThreadJobListState {
    JobListLocal* pJobList;
    int Version;
    unsigned int SignalIndex, LastJobIndex, NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
    ThreadJobListState() : pJobList(0), Version(-1), SignalIndex(0), LastJobIndex(0), NextJobIndex(0), bSingleThreaded(false), Priority(0) {}
};
class JobThread : public BSThread {
public:
    JobThread();
    virtual ~JobThread();
    struct SubmitRingBuffer;
    ThreadJobListState StateA[64];
    unsigned int LinkA[64][2];
    BSSemaphore* pSemaphore;
    SubmitRingBuffer* pRingBuffer;
    uint64_t NextRingFetch;
    unsigned int NextAvailStateIndex, ActiveStateList, ThreadNum;
    volatile bool bShutDown;
};
// src: PC_PDB_2019 0x141b52230
JobThread::JobThread()
    : pSemaphore(0), pRingBuffer(0), NextRingFetch(0), NextAvailStateIndex(0), ActiveStateList(~0u), ThreadNum(0), bShutDown(false)
{
    for (unsigned int index = 0; index < 63; ++index) {
        LinkA[index][0] = index + 1;
        LinkA[index][1] = ~0u;
    }
    LinkA[63][0] = LinkA[63][1] = ~0u;
}
}
}   // namespace f4m_141b52230

// @f4 0x141b523e0
namespace f4m_141b523e0 {
struct BSJobs_JobList;  // BSJobs::JobList
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b523e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSJobs_JobListPtrArray::FUN_141b523e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b523e0

// @f4 0x141b52420
namespace f4m_141b52420 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b52420();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSJobs_JobListLocal_JobInstanceArray::FUN_141b52420()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b52420

// @f4 0x141b52460
namespace f4m_141b52460 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b52460();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTAtomicValueUintArray::FUN_141b52460()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b52460

// @f4 0x141b524a0
namespace f4m_141b524a0 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b524a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTAtomicValueInt64Array::FUN_141b524a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b524a0

// @f4 0x141b52540
namespace f4m_141b52540 {
typedef void (*Callback)(void);
typedef void (*Callback2)(__int64, int, int);
typedef void (*Callback3)(__int64);
extern __int64 DAT_142c172a0;
extern __int64 DAT_142c17360;
extern __int64 DAT_142c17508;
void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);
void FUN_141b41e60(__int64);
void FUN_141b53ab0(__int64);

void FUN_141b52540(__int64 obj, int value)
{
    unsigned int value2;
    unsigned int value3;
    __int64 ptr;
    value2 = (unsigned int)*(int*)((char*)obj + 0xc8) >> 1;
    if (((unsigned char)~(unsigned char)(unsigned int)(unsigned char)value2 & 1) != 0) {
        if ((unsigned int)*(int*)((char*)obj + 0x10) > 0) {
            if (((unsigned char)value2 & 1) != 0) goto done;
            if (*(int*)((char*)obj + 0x28) == 0) goto done;
            again:
            value3 = *(int*)((char*)obj + 0x28);
            if (value3 == 0) {
                ptr = 0;
            } else {
                ptr = *(__int64*)((char*)obj + 0x18) + ((__int64)(value3 + -1) << 3);
            }
            if (*(__int64*)ptr > 0) {
                ((Callback)DAT_142c17360)();
                goto again;
            }
            _InterlockedIncrement64((__int64*)((char*)obj + 0xa0));
            if (*(__int64*)((char*)obj + 0x98) > 0) {
                do {
                    ((Callback2)DAT_142c172a0)(*(__int64*)((char*)obj + 0x68), (int)(value | (unsigned int)-1), 0);
                } while (*(__int64*)((char*)obj + 0x98) > 0);
            }
            FUN_141b53ab0(obj);
        }
        *(int*)((char*)obj + 0xc8) |= 2;
    }
    done:
    ((Callback3)DAT_142c17508)(*(__int64*)((char*)obj + 0x68));
    FUN_141b41e60(obj + 96);
    if (*(__int64*)((char*)obj + 0x48) != 0) {
        FUN_141b111f0(obj + 72);
        *(int*)((char*)obj + 0x58) = 0;
    }
    FUN_141b10fc0(obj + 88);
    FUN_141b11250(obj + 72);
    if (*(__int64*)((char*)obj + 0x30) != 0) {
        FUN_141b111f0(obj + 48);
        *(int*)((char*)obj + 0x40) = 0;
    }
    FUN_141b10fc0(obj + 64);
    FUN_141b11250(obj + 48);
    if (*(__int64*)((char*)obj + 0x18) != 0) {
        FUN_141b111f0(obj + 24);
        *(int*)((char*)obj + 0x28) = 0;
    }
    FUN_141b10fc0(obj + 40);
    FUN_141b11250(obj + 24);
    if (*(__int64*)obj != 0) {
        FUN_141b111f0(obj);
        *(int*)((char*)obj + 0x10) = 0;
    }
    FUN_141b10fc0(obj + 16);
    FUN_141b11250(obj);
}
}   // namespace f4m_141b52540

// @f4 0x141b52830
namespace f4m_141b52830 {
struct Entry_141b52830 { uint64_t first; int index; unsigned values[3]; unsigned short flags; };

void FUN_141b52830(Entry_141b52830* self)
{
    self->index = -1;
    self->first = 0;
    self->values[2] = self->values[1] = self->values[0] = 0;
    self->flags = 0;
}
}   // namespace f4m_141b52830

// @f4 0x141b52850
namespace f4m_141b52850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b52540(void*, int);

void* FUN_141b52850(void* apArg1, int apArg2)
{
    FUN_141b52540(apArg1, apArg2);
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
}   // namespace f4m_141b52850

// @f4 0x141b528b0
namespace f4m_141b528b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSJobs {
    class JobThread;
}

void FUN_141b159c0(BSJobs::JobThread* object);  // BSJobs::JobThread's destructor

// src: RTTI (slot 0 of BSJobs::JobThread's vtable, .?AVJobThread@BSJobs@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSJobs::JobThread* object, unsigned int flags)
{
    FUN_141b159c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b528b0

// @f4 0x141b52910
namespace f4m_141b52910 {
struct FreeListEntry_141b52910 {
    uint32_t next;
    uint32_t prev;
};

struct FreeList_141b52910 {
    uint8_t unk00[0x850];
    FreeListEntry_141b52910 entries[0x43];
    uint32_t head;
    uint32_t tail;
};

uint32_t FUN_141b52910(FreeList_141b52910* list)
{
    uint32_t index = list->head;
    uint32_t next = list->entries[index].next;
    list->head = next;

    if (list->tail == 0xFFFFFFFF) {
        list->entries[index].prev = index;
        list->entries[index].next = index;
        list->tail = index;
        return index;
    }

    uint32_t tailPrev = list->entries[list->tail].prev;
    list->entries[index].next = list->tail;
    list->entries[index].prev = tailPrev;
    list->entries[tailPrev].next = index;
    list->entries[list->tail].prev = index;
    return index;
}
}   // namespace f4m_141b52910

// @f4 0x141b52980
namespace f4m_141b52980 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141b52980(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141b52980(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b52980

// @f4 0x141b529e0
namespace f4m_141b529e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141b529e0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141b529e0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141b529e0

// @f4 0x141b52a20
namespace f4m_141b52a20 {
// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155

extern const unsigned char DAT_142c4a948[]; // allocator functor vftable

// BSTAtomicValue<__int64>  // src: PDB 1.10.155
struct AtomicValue {
    int64_t Value;
};

// BSTArray<BSTAtomicValue<__int64>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AtomicValueArray {
    AtomicValue* buffer;      // +0x00 pBuffer
    unsigned int allocSize;   // +0x08 iAllocSize
    unsigned int pad;         // +0x0c
    BSTArrayBase base;        // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor {
    const void* vftable;
    AtomicValueArray* owner;
};

unsigned int FUN_141b10d80(BSTArrayBase* base, HeapAllocatorFunctor* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int FUN_141b52a20(AtomicValueArray* array, const AtomicValue* value) // src: PDB 1.10.155
{
    HeapAllocatorFunctor functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = array;
    unsigned int index = FUN_141b10d80(&array->base, &functor, array->allocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        AtomicValue* dest = &array->buffer[index];
        if (dest != nullptr)
            dest->Value = value->Value;
    }
    return index;
}
}   // namespace f4m_141b52a20

// @f4 0x141b52a80
namespace f4m_141b52a80 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141b52a80(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_141b52a80

// @f4 0x141b52af0
namespace f4m_141b52af0 {
struct BSJobs_JobList;  // BSJobs::JobList

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSJobs_JobListPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSJobs_JobList*));
}
}   // namespace f4m_141b52af0

// @f4 0x141b52b30
namespace f4m_141b52b30 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSJobs_JobListLocal_JobInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSJobs::JobListLocal::JobInstance) */);
}
}   // namespace f4m_141b52b30

// @f4 0x141b52b70
namespace f4m_141b52b70 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTAtomicValueUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSTAtomicValue<uint>) */);
}
}   // namespace f4m_141b52b70

// @f4 0x141b52bb0
namespace f4m_141b52bb0 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTAtomicValueInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTAtomicValue<__int64>) */);
}
}   // namespace f4m_141b52bb0

// @f4 0x141b52bf0
namespace f4m_141b52bf0 {
// src: PC_PDB_2019 BSTAtomicValue
template <class T>
class BSTAtomicValue
{
public:
    union
    {
        T Value;
        volatile long long Raw;
    };

    uint64_t CompareAndSwap(T aNewValue, T aExpectedValue)
    {
        return static_cast<uint64_t>(
            _InterlockedCompareExchange64(
                &Raw,
                static_cast<long long>(aNewValue),
                static_cast<long long>(aExpectedValue)));
    }
};

namespace BSJobs
{
    class JobThread
    {
    public:
        // src: PC_PDB_2019 BSJobs::JobThread::SubmitRingBuffer
        class SubmitRingBuffer
        {
        public:
            struct Desc
            {
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
                uint32_t unk18;
                uint32_t uiState;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
            };

            Desc BufferA[256];
            BSTAtomicValue<volatile uint64_t> Cursor;
            uint64_t padCursor[7];
            volatile uint64_t Committed;
            uint64_t padCommitted[7];
            BSTAtomicValue<uint64_t> Claimed;

            void AdvanceCursor();
        };
    };

    // src: PC_PDB_2019 0x141b52bf0
    void JobThread::SubmitRingBuffer::AdvanceCursor()
    {
        uint64_t cursor = Cursor.Value;
        uint64_t committed = Committed;
        uint64_t old = cursor;
        uint64_t next = cursor + 1;
        while ((cursor & 0xff) != (committed & 0xff) && BufferA[cursor & 0xff].uiState == 0) {
            cursor = Cursor.CompareAndSwap(next, cursor);
            committed = Committed;
            if (cursor == old) {
                cursor = next;
            }
            old = cursor;
            next = cursor + 1;
        }
    }
}
}   // namespace f4m_141b52bf0

// @f4 0x141b52c70
namespace f4m_141b52c70 {
int64_t FUN_141b52c70(int64_t* target, int64_t addend)
{
    return _InterlockedExchangeAdd64(target, addend);
}
}   // namespace f4m_141b52c70

// @f4 0x141b52c80
namespace f4m_141b52c80 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t FUN_141b52c80(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b52c80

// @f4 0x141b52c90
namespace f4m_141b52c90 {
// src: reasoned; atomically decrements the 64-bit counter and returns the new value. Name unknown.
long long FUN_141b52c90(volatile long long* counter)
{
    return _InterlockedDecrement64(counter);
}
}   // namespace f4m_141b52c90

// @f4 0x141b52ca0
namespace f4m_141b52ca0 {
// src: reasoned; atomically increments the 64-bit counter and returns the new value (a second copy). Name unknown.
long long FUN_141b52ca0(volatile long long* counter)
{
    return _InterlockedIncrement64(counter);
}
}   // namespace f4m_141b52ca0

// @f4 0x141b52cb0
namespace f4m_141b52cb0 {
extern void (*DAT_142c17360)(void);

void FUN_141b52cb0(void)
{
    DAT_142c17360();
    return;
}
}   // namespace f4m_141b52cb0

// @f4 0x141b52cc0
namespace f4m_141b52cc0 {
// src: reasoned; a 64-byte entry
struct Entry_141b52cc0 {
    char data[0x40];
};

// src: reasoned; address of entry i (a byte index). Name unknown.
Entry_141b52cc0* FUN_141b52cc0(Entry_141b52cc0* table, unsigned char i)
{
    return &table[i];
}
}   // namespace f4m_141b52cc0

// @f4 0x141b52cd0
namespace f4m_141b52cd0 {
__int64 FUN_141b52cd0(volatile __int64* d, volatile __int64 cmp, volatile __int64 x) { return _InterlockedCompareExchange64(d, x, cmp); }
}   // namespace f4m_141b52cd0

// @f4 0x141b52cf0
namespace f4m_141b52cf0 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t FUN_141b52cf0(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b52cf0

// @f4 0x141b52d00
namespace f4m_141b52d00 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayStorage storage;
    uint32_t count;

    void FUN_141b52d00(bool releaseStorage);
};

void FUN_141b111f0(ArrayStorage* storage);

void EntryArray::FUN_141b52d00(bool releaseStorage)
{
    if (storage.entries)
    {
        if (releaseStorage)
            FUN_141b111f0(&storage);
        count = 0;
    }
}
}   // namespace f4m_141b52d00

// @f4 0x141b52d30
namespace f4m_141b52d30 {
struct BSJobs_JobListLocal_JobInstance;  // BSJobs::JobListLocal::JobInstance

// BSTArray<BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator>
struct BSJobs_JobListLocal_JobInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSJobs_JobListLocal_JobInstanceArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d30

// @f4 0x141b52d60
namespace f4m_141b52d60 {
struct BSTAtomicValueUint;  // BSTAtomicValue<uint>

// BSTArray<BSTAtomicValue<uint>, BSTArrayHeapAllocator>
struct BSTAtomicValueUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTAtomicValueUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d60

// @f4 0x141b52d90
namespace f4m_141b52d90 {
struct BSTAtomicValueInt64;  // BSTAtomicValue<__int64>

// BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator>
struct BSTAtomicValueInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTAtomicValueInt64Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b52d90

// @f4 0x141b52eb0
namespace f4m_141b52eb0 {
// Does nothing (an empty override or callback).
void FUN_141b52eb0()
{
}
}   // namespace f4m_141b52eb0

// @f4 0x141b52ec0
namespace f4m_141b52ec0 {
// Does nothing (an empty override or callback).
void FUN_141b52ec0()
{
}
}   // namespace f4m_141b52ec0

// @f4 0x141b52ed0
namespace f4m_141b52ed0 {
// Does nothing (an empty override or callback).
void FUN_141b52ed0()
{
}
}   // namespace f4m_141b52ed0

// @f4 0x141b52ee0
namespace f4m_141b52ee0 {
// Does nothing (an empty override or callback).
void FUN_141b52ee0()
{
}
}   // namespace f4m_141b52ee0

// @f4 0x141b52ef0
namespace f4m_141b52ef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BSJobs {
class JobListLocal;
class JobList {
public:
  JobListLocal *pLocal;
  void Wait();
};
class JobListLocal {
public:
  void Wait();
  bool IsFinished() const { return ((Flags >> 1) & 1) != 0; }
  static void Free(JobList *apJobList);

  char pad[200];
  unsigned int Flags;
  unsigned char OverallPriority;
};
inline void JobList::Wait() { if (pLocal) pLocal->Wait(); }
} // namespace BSJobs

struct JobListIterator {
  BSJobs::JobList **current;
  explicit JobListIterator(unsigned index);
  JobListIterator(const JobListIterator &rhs) : current(rhs.current) {}
  ~JobListIterator() {}
  JobListIterator &operator=(const JobListIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const JobListIterator &rhs) const { return current != rhs.current; }
};
extern long DAT_145be80c8;
struct JobListArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSJobs::JobList **data() const { return static_cast<BSJobs::JobList **>(allocator.data); }
};
extern JobListArray DAT_145be80b0;
inline JobListIterator::JobListIterator(unsigned index) {
  current = !DAT_145be80b0.count.size ? 0 : DAT_145be80b0.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct RemoveJobList {
  BSJobs::JobList *pJobList;
  VisitAction operator()(BSJobs::JobList *&apEntry, bool &remove) const {
    remove = apEntry == pJobList;
    return remove ? StopVisit : ContinueVisit;
  }
};

namespace BSJobs {
// src: PC_PDB_2019 0x141b52ef0
void JobListLocal::Free(JobList *apJobList) {
  if (apJobList) {
    bool bWait = !apJobList->pLocal->IsFinished();
    if (bWait)
      apJobList->Wait();
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&DAT_145be80c8, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
    RemoveJobList visit = {apJobList};
    VisitAction action = ContinueVisit;
    JobListIterator it(0);
    while (it != JobListIterator(DAT_145be80b0.count.size) && action == ContinueVisit) {
      bool remove;
      action = visit(*it.current, remove);
      if (remove) {
        unsigned index = static_cast<unsigned>(it.current - DAT_145be80b0.data());
        unsigned remaining = DAT_145be80b0.count.size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        DAT_145be80b0.count.MoveItems(DAT_145be80b0.data(), index, DAT_145be80b0.count.size - moved, moved,
                                      sizeof(JobList *));
        --DAT_145be80b0.count.size;
        it = JobListIterator(index);
      } else {
        ++it.current;
      }
    }
    _mm_mfence();
    _InterlockedExchange(&DAT_145be80c8, 0);
  }
}
} // namespace BSJobs
}   // namespace f4m_141b52ef0
