// src/f4staging/f4blk_141b50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x141b53120
namespace f4m_141b53120 {
struct Triple {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Slot {
    char data[0xa78];
};

extern Triple DAT_143846b80[];
extern Slot DAT_145be80d0[];
extern uint32_t DAT_145be808c;

void FUN_141b53e20(Slot* slot, uint32_t a, uint32_t b, uint32_t c, uint32_t index);

void FUN_141b53120(Triple* entries, uint32_t count, uint32_t total)
{
    DAT_145be808c = total;
    for (uint32_t i = 0; i < DAT_145be808c; i++) {
        const Triple* src = (i < count) ? &entries[i] : &DAT_143846b80[i];
        FUN_141b53e20(&DAT_145be80d0[i], src->a, src->b, src->c, i);
    }
}
}   // namespace f4m_141b53120

// @f4 0x141b531c0
namespace f4m_141b531c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141b531c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141b531c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_141b531c0

// @f4 0x141b53200
namespace f4m_141b53200 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141b53200(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141b53200(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_141b53200

// @f4 0x141b53240
namespace f4m_141b53240 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141b53240(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141b53240(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_141b53240

// @f4 0x141b53280
namespace f4m_141b53280 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141b53280(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141b53280(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_141b53280

// @f4 0x141b532e0
namespace f4m_141b532e0 {
struct BSJobs_JobList;  // BSJobs::JobList

// BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>
struct BSJobs_JobListPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSJobs_JobListPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSJobs_JobList*));
}
}   // namespace f4m_141b532e0

// @f4 0x141b53310
namespace f4m_141b53310 {
void FUN_141b52bf0();

struct Desc
{
    uint8_t data[0x18];
    int count; // +0x18
    uint8_t remainder[0x24]; // +0x1c
};

struct SubmitRingBuffer
{
    Desc BufferA[256]; // +0x0
    uint64_t Cursor[8]; // +0x4000
    volatile uint64_t Committed; // +0x4040
    uint64_t Claimed; // +0x4080
};

Desc* FUN_141b53310(SubmitRingBuffer* this_, uint64_t* arLocalCursor)
{
    Desc* result = 0;
    FUN_141b52bf0();
    uint64_t committed = this_->Committed;
    while (*arLocalCursor != committed && result == 0)
    {
        uint64_t cursor = *arLocalCursor;
        if (this_->BufferA[(uint8_t)cursor].count > 0)
            result = &this_->BufferA[(uint8_t)cursor];
        else
            *arLocalCursor = cursor + 1;
        committed = this_->Committed;
    }
    return result;
}
}   // namespace f4m_141b53310

// @f4 0x141b53380
namespace f4m_141b53380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141b53380()
{
}
}   // namespace f4m_141b53380

// @f4 0x141b53390
namespace f4m_141b53390 {
extern unsigned int DAT_145be808c;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, int lReleaseCount, int* lpPreviousCount);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

struct BSSemaphore // src: PC_PDB_2019
{
    void* hSemaphore;
};

namespace BSJobs // src: PC_PDB_2019
{
    struct JobListLocal // src: PC_PDB_2019
    {
        BSTArray<void*, BSTArrayHeapAllocator> JobA;
        BSTArray<__int64, BSTArrayHeapAllocator> SignalJobCountA;
        BSTArray<__int64, BSTArrayHeapAllocator> SignalJobCountAStatic;
        BSTArray<unsigned int, BSTArrayHeapAllocator> StalledJobCountA;
        BSFixedString Name;
        void* hThreadSignOffEvent;
        __int64 lDoneGuards[4];
        __int64 CurrentJob;
        __int64 lNumThreadsSignedUp;
        __int64 lVersion;
        __int64* lpWaitForGuard;
        void* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned __int8 OverallPriority;
    };

    struct ThreadJobListState // src: PC_PDB_2019
    {
        JobListLocal* pJobList;
        int Version;
        unsigned int SignalIndex;
        unsigned int LastJobIndex;
        unsigned int NextJobIndex;
        bool bSingleThreaded;
        unsigned __int8 Priority;
    };

    struct SubmitJobDesc // src: PC_PDB_2019
    {
        JobListLocal* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    class JobThread // src: PC_PDB_2019
    {
    public:
        struct SubmitRingBuffer // src: PC_PDB_2019
        {
            // Q14: __declspec(noalias) mirrors interprocedural knowledge that TrySubmit does not modify caller aliases
            __declspec(noalias) bool TrySubmit(SubmitJobDesc const& arDesc, int aValue);
        };

        void OnResubmit(ThreadJobListState const& arState);

        void* vftable;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        ThreadJobListState StateA[64];
        unsigned int LinkA[64][2];
        BSSemaphore* pSemaphore;
        SubmitRingBuffer* pRingBuffer;
        unsigned __int64 NextRingFetch;
        unsigned int NextAvailStateIndex;
        unsigned int ActiveStateList;
        unsigned int ThreadNum;
        volatile bool bShutDown;
    };
}

// src: PC_PDB_2019 0x141b53390
void BSJobs::JobThread::OnResubmit(BSJobs::ThreadJobListState const& arState)
{
    BSJobs::SubmitJobDesc d;
    d.pJobList = arState.pJobList;
    d.JobIndexStart = arState.LastJobIndex;
    d.SignalIndexStart = arState.SignalIndex;
    d.Version = arState.Version;

    unsigned int value = static_cast<unsigned int*>(arState.pJobList->StalledJobCountA.data)[arState.SignalIndex - 1];
    // Q14: checking for any non-sign bit avoids CSE with the masked TrySubmit argument, matching test + btr
    if (value != 0u && value != 0x80000000u)
    {
        while (!this->pRingBuffer->TrySubmit(d, static_cast<int>(value & 0x7FFFFFFFu)))
        {
            ::ReleaseSemaphore(this->pSemaphore->hSemaphore, DAT_145be808c, nullptr);
            ::SwitchToThread();
            value = static_cast<unsigned int*>(arState.pJobList->StalledJobCountA.data)[arState.SignalIndex - 1];
        }
        ::ReleaseSemaphore(this->pSemaphore->hSemaphore, arState.pJobList->UsedThreads, nullptr);
    }
}
}   // namespace f4m_141b53390

// @f4 0x141b53470
namespace f4m_141b53470 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class T>
class BSTAtomicValue {
public:
    T value;
};

namespace BSStringPool { class Entry; }

class BSEventFlag {
public:
    void* hEvent;
};

namespace BSJobs {

class JobListLocal {
public:
    class JobInstance;

    BSTArray<JobInstance, BSTArrayHeapAllocator> JobA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
    BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
    BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
    BSFixedString Name;
    BSEventFlag ThreadSignOffEvent;
    BSTAtomicValue<__int64> lDoneGuards[4];
    BSTAtomicValue<__int64> CurrentJob;
    BSTAtomicValue<__int64> lNumThreadsSignedUp;
    BSTAtomicValue<__int64> lVersion;
    BSTAtomicValue<__int64>* lpWaitForGuard;
    BSEventFlag* pEventFlag;
    unsigned int NumSyncs;
    unsigned int LastSignalJob;
    unsigned int CurrentDoneGuard;
    unsigned int UsedThreads;
    unsigned int Flags;
    unsigned char OverallPriority;
};

// Submit descriptor handed to the ring buffers (field names are guesses).
struct SubmitJobDesc {
    JobListLocal* pJobList;
    unsigned int uiUnknown08;   // meaning unknown, zero on first submit
    unsigned int uiUnknown0C;   // meaning unknown, zero on first submit
    unsigned int uiVersion;     // the list version at submit time (guess)
};

class JobThread {
public:
    class SubmitRingBuffer {
    public:
        bool TrySubmit(const SubmitJobDesc& arDesc, int aiCount);
    };

    static void OnSubmit(JobListLocal* apJobList);
};

}  // namespace BSJobs

// Thin wrapper around a Win32 semaphore (only the handle is known).
class BSSemaphore {
public:
    HANDLE hSemaphore;   // name is a guess
};

extern BSSemaphore DAT_145c010c0;                                  // semaphore of the 26-thread pool (guess)
extern BSJobs::JobThread::SubmitRingBuffer DAT_145c01100;     // ring buffer of that pool (guess)
extern BSSemaphore DAT_145bfcfd0;                                  // semaphore of the job threads
extern BSJobs::JobThread::SubmitRingBuffer DAT_145bfd000;     // ring buffer of the job threads
extern unsigned int DAT_145be808c;                            // number of job threads

// src: PC_PDB_2019 0x141b53470
void BSJobs::JobThread::OnSubmit(BSJobs::JobListLocal* apJobList)
{
    unsigned int threads = apJobList->UsedThreads;
    SubmitJobDesc d = { apJobList, 0, 0, (unsigned int)apJobList->lVersion.value };

    bool bFlagBit6 = ((apJobList->Flags >> 6) & 1) != 0;
    if (bFlagBit6) {   // meaning of flag bit 6 unknown
        unsigned int count = threads < 26 ? threads : 26;
        _InterlockedExchangeAdd64(&apJobList->lNumThreadsSignedUp.value, count);
        while (!DAT_145c01100.TrySubmit(d, count)) {
            ReleaseSemaphore(DAT_145c010c0.hSemaphore, count, NULL);
            SwitchToThread();
        }
        ReleaseSemaphore(DAT_145c010c0.hSemaphore, count, NULL);
        threads -= count;
    }

    if (threads) {
        _InterlockedExchangeAdd64(&apJobList->lNumThreadsSignedUp.value, threads);
        while (!DAT_145bfd000.TrySubmit(d, threads)) {
            ReleaseSemaphore(DAT_145bfcfd0.hSemaphore, DAT_145be808c, NULL);
            SwitchToThread();
        }
        ReleaseSemaphore(DAT_145bfcfd0.hSemaphore, threads, NULL);
    }
}
}   // namespace f4m_141b53470

// @f4 0x141b53750
namespace f4m_141b53750 {
struct Object_141b53750 {
    void* unk00;                       
};

struct SourceObject_141b53750 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
    uint64_t unk48;                    
    uint64_t unk50;                    
    uint64_t unk58;                    
    Object_141b53750 name;      
};

struct Record_141b53750 {
    SourceObject_141b53750* unk00;     
};

void FUN_141b41d40(Object_141b53750* str, const char* text);
void FUN_141b41d70(Object_141b53750* dest, const Object_141b53750* src);
void FUN_141b41e60(Object_141b53750* str);
void FUN_141b51ae0(BSTArrayHeapAllocator* allocator, const Object_141b53750* name);
void FUN_142936bcc(const char* id);

extern Object_141b53750 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;
extern BSTArrayHeapAllocator DAT_145be80b0;
extern uint32_t DAT_145be80b8;
extern BSTArrayBase DAT_145be80c0;
extern uint32_t DAT_145be80c8;

void FUN_141b53750(Record_141b53750* record)
{
    SourceObject_141b53750* object = record->unk00;
    Object_141b53750* name;
    if (object != nullptr)
    {
        name = &object->name;
    }
    else
    {
        uint32_t flags = DAT_1458d4178;
        name = &DAT_1458d4170;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(name, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&DAT_145be80c8, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    Object_141b53750 local;
    FUN_141b41d70(&local, name);
    FUN_141b51ae0(&DAT_145be80b0, &local);
    FUN_141b41e60(&local);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145be80b0);
    uint32_t index = DAT_145be80c0.AddUninitialized(functor, DAT_145be80b8, 8);
    if (index != 0xFFFFFFFF)
    {
        void** slot = (void**)DAT_145be80b0.data + index;
        if (slot != nullptr)
            *slot = record;
    }

    _mm_mfence();
    _InterlockedExchange((long*)&DAT_145be80c8, 0);
}
}   // namespace f4m_141b53750

// @f4 0x141b53880
namespace f4m_141b53880 {
void FUN_141b53880(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141b53880

// @f4 0x141b538e0
namespace f4m_141b538e0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_141b538e0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_141b538e0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b538e0

// @f4 0x141b53980
namespace f4m_141b53980 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_141b53980(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_141b53980(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141b53980

// @f4 0x141b53a10
namespace f4m_141b53a10 {
void FUN_141b53a10(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b53a10

// @f4 0x141b53ab0
namespace f4m_141b53ab0 {
template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue& operator=(T aValue) { Value = aValue; return *this; }

    T Value;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const;

    T* QData() { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : QData()); }
    iterator end() { return iterator(size == 0 ? 0 : QData() + size); }

    void clear()
    {
        if (this->data)
            size = 0;
    }
};

namespace BSJobs
{
    class JobListLocal
    {
    public:
        void Reset();

        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> PendingA;      // +00
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> Remaining;     // +18
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> Initial;       // +30
        BSTArray<BSTAtomicValue<int>, BSTArrayHeapAllocator> Counters;          // +48
        char pad60[0x68 - 0x60];
        HANDLE hDoneEvent;                                                      // +68
        char pad70[0xa8 - 0x70];
        void* pUnkA8;                                                           // +A8
        char padB0[0xb8 - 0xb0];
        void* pUnkB8;                                                           // +B8
        unsigned int uiUnkC0;                                                   // +C0
        char padC4[0xc8 - 0xc4];
        volatile unsigned int uiFlags;                                                   // +C8
    };
}

// src: PC_PDB_2019 0x141b53ab0
void BSJobs::JobListLocal::Reset()
{
    if ((bool)((uiFlags >> 4) & 1))
    {
        Initial.CopyTo(Remaining);
        for (BSTArray<BSTAtomicValue<int>, BSTArrayHeapAllocator>::iterator it = Counters.begin(), itEnd = Counters.end(); it != itEnd; ++it)
            *it = 0;
    }
    else
    {
        PendingA.clear();
        Remaining.clear();
        Counters.clear();
        uiFlags &= ~8u;
        pUnkA8 = 0;
        pUnkB8 = 0;
    }
    ResetEvent(hDoneEvent);
    uiUnkC0 = 0;
    uiFlags = (uiFlags & ~4u) | 3;
}
}   // namespace f4m_141b53ab0

// @f4 0x141b53b90
namespace f4m_141b53b90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b53b90(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141b53b90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141b53b90

// @f4 0x141b53c60
namespace f4m_141b53c60 {
struct Array_141b53c60 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall FUN_141b10ff0(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall FUN_141b11070(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_141b53c60(uint64_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint64_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_141b53c60::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, a_newSize, sizeof(uint64_t));
        } else {
            ok = FUN_141b11070(this, a_newSize, size, 0, 0, sizeof(uint64_t));
        }
        if (ok) {
            ConstructRange_141b53c60(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_141b53c60(reinterpret_cast<uint64_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_141b53c60

// @f4 0x141b53db0
namespace f4m_141b53db0 {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, int, int*);

extern void* DAT_145bfcfd0;
extern void* DAT_145c010c0;
extern unsigned int DAT_145be808c;

struct JobThread
{
    unsigned char data[0xa74]; // +0x0
    volatile bool bShutDown; // +0xa74
    unsigned char tail[3]; // +0xa75

    void ShutDown()
    {
        if (!bShutDown)
            bShutDown = true;
    }
};
extern JobThread DAT_145be80d0[];

struct Flag
{
    volatile uint8_t value; // +0x0
};

void FUN_141b53db0(void)
{
    ReleaseSemaphore(DAT_145bfcfd0, 6, 0);
    ReleaseSemaphore(DAT_145c010c0, 0x1a, 0);
    Flag flag;
    unsigned int i = 0;
    flag.value = (uint8_t)i;
    for (; i < DAT_145be808c; ++i)
        DAT_145be80d0[i].ShutDown();
}
}   // namespace f4m_141b53db0

// @f4 0x141b53e20
namespace f4m_141b53e20 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void FUN_141b15a30(void* self, uint32_t a, const char* name);
extern "C" void FUN_141b15ba0(void* self, uint32_t a);
extern "C" void* DAT_145be80a0;
extern "C" uint8_t DAT_142e0f6d8[];
extern "C" uint8_t DAT_145c01100[];
extern "C" uint8_t DAT_145c010c0[];
extern "C" uint8_t DAT_145bfd000[];
extern "C" uint8_t DAT_145bfcfd0[];

struct Cls_141b53e20 {
    uint8_t unk00[0xa50];
    void* unk_a50;
    void* unk_a58;
    uint8_t unk_a60[0x10];
    uint32_t unk_a70;
};

extern "C" void FUN_141b53e20(Cls_141b53e20* self, uint32_t a, uint32_t b, uint32_t c, uint32_t index)
{
    char buffer[0x20];
    self->unk_a70 = index;
    FUN_1400431d0(buffer, 0x20, reinterpret_cast<const char*>(DAT_142e0f6d8), index);
    void* fn = DAT_145be80a0;
    if (fn != nullptr) {
        reinterpret_cast<void(*)(Cls_141b53e20*, uint32_t)>(fn)(self, index);
    }
    if (index >= 6) {
        self->unk_a58 = DAT_145c01100;
        self->unk_a50 = DAT_145c010c0;
    } else {
        self->unk_a58 = DAT_145bfd000;
        self->unk_a50 = DAT_145bfcfd0;
    }
    FUN_141b15a30(self, a, buffer);
    FUN_141b15ba0(self, c);
}
}   // namespace f4m_141b53e20

// @f4 0x141b53fe0
namespace f4m_141b53fe0 {
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

template <class T>
struct BSTAtomicValue
{
    T Value;

    T CompareAndSwap(T aNewValue, T aExpected)
    {
        return static_cast<T>(_InterlockedCompareExchange64(
            reinterpret_cast<__int64*>(&Value),
            static_cast<__int64>(aNewValue),
            static_cast<__int64>(aExpected)));
    }
};

namespace BSJobs
{
    class JobListLocal;

    struct SubmitJobDesc
    {
        JobListLocal* pJobList;
        unsigned int JobIndexStart;
        unsigned int SignalIndexStart;
        int Version;
    };

    class JobThread
    {
    public:
        class SubmitRingBuffer
        {
        public:
            struct __declspec(align(64)) Desc
            {
                Desc() {}
                Desc(const SubmitJobDesc& arDesc, int aToConsume)
                {
                    JobDesc = arDesc;
                    ToConsume.Value = aToConsume;
                    ToComplete.Value = aToConsume;
                }
                Desc& operator=(const Desc& arRhs)
                {
                    JobDesc = arRhs.JobDesc;
                    ToConsume.Value = arRhs.ToConsume.Value;
                    ToComplete.Value = arRhs.ToComplete.Value;
                    return *this;
                }
                SubmitJobDesc JobDesc;
                BSTAtomicValue<int> ToConsume;
                BSTAtomicValue<int> ToComplete;
            };

            void AdvanceCursor();
            bool TrySubmit(const SubmitJobDesc& arDesc, int aToConsume);

            Desc BufferA[256];
            __declspec(align(64)) BSTAtomicValue<volatile unsigned __int64> Cursor;
            __declspec(align(64)) volatile unsigned __int64 Committed;
            __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
        };
    };
}

// src: PC_PDB_2019 0x141b53fe0
bool BSJobs::JobThread::SubmitRingBuffer::TrySubmit(const SubmitJobDesc& arDesc, int aToConsume)
{
    AdvanceCursor();
    unsigned __int64 claimed = Claimed.Value;
    unsigned __int64 cursor = Cursor.Value;
    unsigned __int64 next = claimed + 1;
    bool bSubmitted = false;
    unsigned __int64 expected = claimed;
    while (!bSubmitted && static_cast<unsigned char>(cursor ^ next) != 0)
    {
        claimed = Claimed.CompareAndSwap(next, claimed);
        bSubmitted = (claimed == expected);
        if (bSubmitted)
        {
            Desc desc(arDesc, aToConsume);
            BufferA[expected & 0xFF] = desc;
            _mm_mfence();
            while (Committed != expected)
            {
                SwitchToThread();
            }
            Committed = next;
        }
        else
        {
            SwitchToThread();
            AdvanceCursor();
        }
        cursor = Cursor.Value;
        expected = claimed;
        next = claimed + 1;
    }
    return bSubmitted;
}
}   // namespace f4m_141b53fe0
