// src/f4staging/f4blk_1425e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>

// @f4 0x1425ec080
namespace f4m_1425ec080 {
// src: reasoned (16-byte element)
struct Element16_1425ec080
{
    uint64_t a;
    uint64_t b;
};

void FUN_1425ebbf0(Element16_1425ec080* first, Element16_1425ec080* mid, Element16_1425ec080* last, void* unused1, void* unused2);

// std::rotate-style: rotates [first, last) so mid comes first; returns where the old first element now lives.
Element16_1425ec080* FUN_1425ec080(Element16_1425ec080* first, Element16_1425ec080* mid, Element16_1425ec080* last)
{
    if (first != mid && mid != last)
    {
        FUN_1425ebbf0(first, mid, last, NULL, NULL);
    }
    return first + (last - mid);
}
}   // namespace f4m_1425ec080

// @f4 0x1425ec0d0
namespace f4m_1425ec0d0 {
struct UniquePtr {
    void* ptr;
    void (*del)(void*);

    void reset() { if (del) del(ptr); }
    ~UniquePtr() { reset(); }
    UniquePtr(UniquePtr&& rhs) : ptr(rhs.ptr), del(rhs.del) { rhs.ptr = 0; rhs.del = 0; }
    void Swap(UniquePtr& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        void* tp = ptr; ptr = rhs.ptr; rhs.ptr = tp;
        rhs.reset();
    }
    UniquePtr& operator=(UniquePtr&& rhs) {

        void (*td)(void*) = del; del = rhs.del; rhs.del = td;
        ptr = rhs.ptr; rhs.ptr = 0;
        rhs.reset();
        return *this;
    }
};

void FUN_1425ec0d0(UniquePtr& x, UniquePtr& y) {
    UniquePtr tmp((UniquePtr&&)x);
    x.Swap(y);
    y = (UniquePtr&&)tmp;
}
}   // namespace f4m_1425ec0d0

// @f4 0x1425ec180
namespace f4m_1425ec180 {
// src: PC_PDB_2019 0x1425ec180
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425ec180 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425ec180(void* apFirst, void* apLast);
};

void FUN_1425ec420(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425ec180::FixedVectorImpl_1425ec180(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1425ec420(this, apFirst, apLast);
}
}   // namespace f4m_1425ec180

// @f4 0x1425ec2b0
namespace f4m_1425ec2b0 {
extern void FUN_142642790(void*);
extern void FUN_142642770(void*);
extern void FUN_1425ec420(void*, const void*);
extern void FUN_1425ed090(void*);
extern void FUN_1425b0d40(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; Job(){FUN_142642770(this);} virtual ~Job(){FUN_142642790(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity; CollectionStorage():data(0),end(0),capacity(0){} ~CollectionStorage(){FUN_1425b0d40(this);} };
struct Collection : CollectionStorage { unsigned __int64 allocator; Collection(const Collection& other):CollectionStorage(),allocator(0){FUN_1425ec420(this,&other);} ~Collection(){FUN_1425ed090(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; Composite(const Collection&); virtual ~Composite(){} virtual void Execute(); };
}}
// src: RTTI Composite vtables and paired destructor, 0x1425ec2b0
bnet::_detail::Composite::Composite(const Collection& other):Job(),IJobCollection(),entries(other) {}
}   // namespace f4m_1425ec2b0

// @f4 0x1425ec320
namespace f4m_1425ec320 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* DAT_14304bd98[];
void FUN_142642770(Object* apThis);
extern void* DAT_14304bde8[];

Object* FUN_1425ec320(Object* apThis)
{
	FUN_142642770(apThis);
	apThis->pVtable = DAT_14304bd98;
	apThis->pVtable18 = DAT_14304bde8;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1425ec320

// @f4 0x1425ec370
namespace f4m_1425ec370 {
// src: PDB 1.10.155 0x1425ec370
// A fixed-vector destructor: clear the owned elements, then hand the object
// to the base destructor for buffer release.

void FUN_1425ed090(void* self);
void FUN_1425b0d40(void* self);

struct ElementGuard
{
    void* unused;
    ~ElementGuard()
    {
        FUN_1425b0d40(this);
    }
};

struct FixedVector
{
    ElementGuard elements;
    ~FixedVector()
    {
        FUN_1425ed090(this);
    }
};

void FUN_1425ec370(FixedVector* self)
{
    self->FixedVector::~FixedVector();
}
}   // namespace f4m_1425ec370

// @f4 0x1425ec3a0
namespace f4m_1425ec3a0 {
extern void FUN_142642790(void*);
extern void FUN_1425ed090(void*);
extern void FUN_1425b0d40(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; virtual ~Job(){FUN_142642790(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity, allocator; ~CollectionStorage(){FUN_1425b0d40(this);} };
struct Collection : CollectionStorage { ~Collection(){FUN_1425ed090(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; virtual ~Composite(); virtual void Execute(); };
}}
// src: RTTI Composite vtables and destructor member/base cleanup, 0x1425ec3a0
bnet::_detail::Composite::~Composite() {}
}   // namespace f4m_1425ec3a0

// @f4 0x1425ec410
namespace f4m_1425ec410 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304bd80[];
}

void FUN_1425ec410(void* self)
{
    *(void**)self = DAT_14304bd80;
}
}   // namespace f4m_1425ec410

// @f4 0x1425ec420
namespace f4m_1425ec420 {
struct OwnedEntry
{
    void* object;
    void (*release)(void* object);

    explicit OwnedEntry(OwnedEntry* source)
        : object(source->object), release(source->release)
    {
        source->object = 0;
        source->release = 0;
    }
};

struct InlineEntryArray;
void FUN_1425ed090(InlineEntryArray* array);
void FUN_1425b0d40(InlineEntryArray* array);

struct InlineEntryArray
{
    OwnedEntry* heapBegin;
    OwnedEntry* heapEnd;
    OwnedEntry* heapCapacityEnd;
    size_t inlineCount;

    OwnedEntry* InlineEntries() { return reinterpret_cast<OwnedEntry*>(this + 1); }
    InlineEntryArray* FUN_1425ec420(InlineEntryArray& source);
};

InlineEntryArray* InlineEntryArray::FUN_1425ec420(InlineEntryArray& source)
{
    FUN_1425ed090(this);
    if (source.heapBegin == source.heapEnd)
    {
        for (size_t index = 0; index < source.inlineCount; ++index)
            new (InlineEntries() + index) OwnedEntry(source.InlineEntries() + index);
        inlineCount = source.inlineCount;
        FUN_1425ed090(&source);
    }
    else
    {
        if (this != &source)
        {
            FUN_1425b0d40(this);
            heapBegin = source.heapBegin;
            heapEnd = source.heapEnd;
            heapCapacityEnd = source.heapCapacityEnd;
            source.heapBegin = 0;
            source.heapEnd = 0;
            source.heapCapacityEnd = 0;
        }
        inlineCount = source.inlineCount;
        source.inlineCount = 0;
    }
    return this;
}
}   // namespace f4m_1425ec420

// @f4 0x1425ec500
namespace f4m_1425ec500 {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* source)
{
    const CallbackOwnedPointer::Release sourceRelease = source->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425ec500

// @f4 0x1425ec570
namespace f4m_1425ec570 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void FUN_1425b0d40(Value* object);

Value* FUN_1425ec570(Value* object, Value* source)
{
    if (object != source)
    {
        FUN_1425b0d40(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace f4m_1425ec570

// @f4 0x1425ec6e0
namespace f4m_1425ec6e0 {
void FUN_1425ec3a0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425ec6e0(void* apArg1, int apArg2)
{
    FUN_1425ec3a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425ec6e0

// @f4 0x1425ec710
namespace f4m_1425ec710 {
// src: string "vector<T> too long".
extern const char DAT_142c67f50[];

namespace bnet
{
class Job;

// src: reasoned from the owned job pointer and its destruction callback.
struct FinishedJob
{
    Job* job;
    void (*destroy)(Job*);

    FinishedJob(FinishedJob&& other)
        : job(other.job), destroy(other.destroy)
    {
        other.job = nullptr;
        other.destroy = nullptr;
    }

    ~FinishedJob()
    {
        if (destroy)
            destroy(job);
        job = nullptr;
    }
};

// src: reasoned from the null check before destroying a finished job.
template <class T>
struct FinishedJobAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef FinishedJobAllocator<U> other;
    };

    void destroy(T* entry)
    {
        if (entry)
            entry->~T();
    }
};

typedef std::vector<FinishedJob, FinishedJobAllocator<FinishedJob>> FinishedJobVector;

// src: reasoned from the begin, end, and capacity pointers.
struct FinishedJobRange
{
    FinishedJob* first;
    FinishedJob* last;
    FinishedJob* storageEnd;
};

// src: reasoned from the cached size and ten inline entries.
struct FinishedJobList : FinishedJobRange
{
    static const size_t InlineCapacity = 10;
    size_t count;
    FinishedJob inlineJobs[InlineCapacity];
};

// src: reasoned from virtual collection and access to finished jobs.
class FinishedJobSource
{
public:
    virtual void CollectFinished();
    virtual void ClearFinished();
    virtual FinishedJobVector& GetFinishedJobs();
};

namespace _detail
{
// src: RTTI Composite; the collection call and finished-job storage describe its role.
class Composite
{
public:
    virtual ~Composite();
    virtual void Start();
    virtual void Update();
    virtual void Cancel();
    virtual bool IsFinished() const;
    virtual void CollectFinished();
    virtual void OnStart();
    virtual void OnFinish();
    virtual FinishedJobSource* GetCollection();

    void FUN_1425ec710();

private:
    Job* parentJob;
    void* collectionInterface;
    FinishedJobSource* collection;
    FinishedJobList finishedJobs;
};
}
}

void FUN_1425eca70(bnet::FinishedJobList* jobs, size_t capacity);
void FUN_1425ece70(bnet::FinishedJobList* jobs, size_t capacity);
void FUN_1425ecf50(bnet::FinishedJobRange* jobs, size_t additional);
void FUN_1425ed3c0(bnet::FinishedJobRange* jobs, bnet::FinishedJob&& job);

// src: reasoned from gathering finished jobs and moving them into the composite.
void bnet::_detail::Composite::FUN_1425ec710()
{
    FinishedJobSource* source = GetCollection();
    source->CollectFinished();
    FinishedJobVector& incoming = source->GetFinishedJobs();
    FinishedJobList* jobs = &finishedJobs;

    const size_t required = jobs->count + incoming.size();
    const size_t capacity = jobs->first != jobs->last
        ? static_cast<size_t>(jobs->storageEnd - jobs->first)
        : FinishedJobList::InlineCapacity;
    if (required > capacity && static_cast<size_t>(jobs->storageEnd - jobs->first) < required)
    {
        if (required > static_cast<size_t>(-1) / sizeof(FinishedJob))
            std::_Xlength_error(DAT_142c67f50);
        FUN_1425ece70(jobs, required);
    }

    for (auto job = incoming.begin(), end = incoming.end(); job != end; ++job)
    {
        FinishedJob* entry = &*job;
        if (jobs->first != jobs->last)
        {
            if (entry < jobs->last && jobs->first <= entry)
            {
                const ptrdiff_t index = entry - jobs->first;
                if (jobs->last == jobs->storageEnd)
                    FUN_1425ecf50(jobs, 1);
                // Q14: Resolve the source slot before constructing the new entry.
                FinishedJob* relocatedJob = jobs->first + index;
                new (jobs->last) FinishedJob(std::move(*relocatedJob));
            }
            else
            {
                if (jobs->last == jobs->storageEnd)
                    FUN_1425ecf50(jobs, 1);
                new (jobs->last) FinishedJob(std::move(*entry));
            }
            ++jobs->last;
            jobs->count = jobs->last - jobs->first;
        }
        else
        {
            const size_t nextCount = jobs->count + 1;
            if (nextCount > FinishedJobList::InlineCapacity)
            {
                FUN_1425eca70(jobs, nextCount);
                FUN_1425ed3c0(jobs, std::move(*entry));
                jobs->count = jobs->last - jobs->first;
            }
            else
            {
                // Q14: Reuse the checked count to compute the inline slot.
                new (&jobs->inlineJobs[nextCount - 1]) FinishedJob(std::move(*entry));
                ++jobs->count;
            }
        }
    }

    incoming.clear();
}
}   // namespace f4m_1425ec710

// @f4 0x1425ec940
namespace f4m_1425ec940 {
namespace bnet {
class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    uint64_t error;
    uint32_t started;
    uint32_t errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*); // guessed: second word swapped with the pointer
    void Swap(UniquePtr& kOther) {
        void (*pTempDeleter)(T*) = deleter; deleter = kOther.deleter; kOther.deleter = pTempDeleter;
        T* pTemp = ptr; ptr = kOther.ptr; kOther.ptr = pTemp;
    }
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T& operator[](size_t i) { return first != last ? first[i] : local[i]; }
};

namespace _detail {
class Composite;
}
}

bnet::UniquePtr<bnet::Job>* FUN_1425ecc90(bnet::_detail::Composite* pThis); // end() of the job vector
void FUN_1425ed4f0(bnet::SmallVector<bnet::UniquePtr<bnet::Job>, 10>* pVector, size_t uiCount); // resize

namespace bnet {
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}
}

// src: reasoned 0x1425ec940, Composite virtual slot 6: drop the finished jobs, keep the rest in order
void bnet::_detail::Composite::CollectFinished()
{
    bool bFoundFinished = false;
    size_t uiKept = 0;
    for (UniquePtr<Job>* pJob = jobs.begin(); pJob != FUN_1425ecc90(this); ++pJob) {
        if (pJob->ptr->IsFinished()) {
            bFoundFinished = true;
        } else {
            if (bFoundFinished) {
                jobs[uiKept].Swap(*pJob);
            }
            ++uiKept;
        }
    }
    FUN_1425ed4f0(&jobs, uiKept);
}
}   // namespace f4m_1425ec940

// @f4 0x1425eca10
namespace f4m_1425eca10 {
// One registered slot: a value and the callback that was registered with it.  src: reasoned name
struct CallbackSlot {
    void* value;                    // 0x00
    void (*callback)(void* value);  // 0x08
};

// A fixed-capacity table of callback slots.  src: reasoned name
struct CallbackTable {
    char pad00[0x18];
    uint64_t count;         // 0x18
    CallbackSlot slots[1];  // 0x20
};

// Fires every registered callback with its value, then clears the value.  src: reasoned name
void CallbackTable_Flush(CallbackTable* self)
{
    for (uint64_t i = 0; i < self->count; ++i) {
        CallbackSlot* slot = &self->slots[i];
        if (slot->callback != NULL)
            slot->callback(slot->value);
        slot->value = NULL;
    }
}
}   // namespace f4m_1425eca10

// @f4 0x1425eca70
namespace f4m_1425eca70 {
struct CallbackItem_1425eca70
{
    void* arg;
    void (*callback)(void*);
};

struct CallbackQueue_1425eca70
{
    CallbackItem_1425eca70* first;
    CallbackItem_1425eca70* last;
    CallbackItem_1425eca70* endCap;
    uint64_t count;
    CallbackItem_1425eca70 items[1];
};

extern char DAT_142c67f50;
extern void (*DAT_142c17850)(const char*);

void FUN_1425ece70(CallbackQueue_1425eca70* queue, uint64_t size);
void FUN_1425ecf50(CallbackQueue_1425eca70* queue, int flag);

void FUN_1425eca70(CallbackQueue_1425eca70* queue, uint64_t size)
{
    uint64_t capacity = queue->endCap - queue->first;
    if (capacity < size)
    {
        if (size > 0x0fffffffffffffffULL)
        {
            DAT_142c17850(&DAT_142c67f50);
            __assume(0);
        }
        FUN_1425ece70(queue, size);
    }

    for (uint64_t i = 0; i < queue->count; ++i)
    {
        CallbackItem_1425eca70* item = &queue->items[i];
        CallbackItem_1425eca70* last = queue->last;
        if (item < last && queue->first <= item)
        {
            uint64_t index = ((uintptr_t)item - (uintptr_t)queue->first) / sizeof(CallbackItem_1425eca70);
            if (last == queue->endCap)
                FUN_1425ecf50(queue, 1);
            CallbackItem_1425eca70* dst = queue->last;
            CallbackItem_1425eca70* src = queue->first + index;
            if (dst)
            {
                *dst = *src;
                src->arg = 0;
                src->callback = 0;
            }
        }
        else
        {
            if (last == queue->endCap)
                FUN_1425ecf50(queue, 1);
            CallbackItem_1425eca70* dst = queue->last;
            if (dst)
            {
                *dst = *item;
                item->arg = 0;
                item->callback = 0;
            }
        }
        ++queue->last;
    }

    for (uint64_t j = 0; j < queue->count; ++j)
    {
        CallbackItem_1425eca70* item = &queue->items[j];
        if (item->callback)
            item->callback(item->arg);
        item->arg = 0;
    }
}
}   // namespace f4m_1425eca70

// @f4 0x1425ecbc0
namespace f4m_1425ecbc0 {
struct HandlerEntry {
    void* handler;
    void* context;
};

// A vector that keeps its first elements inline; the heap pointer equals the marker while inline storage is used.
struct HandlerVector {
    HandlerEntry* heapData;
    HandlerEntry* inlineMarker;
    uint64_t capacity;
    uint64_t count;
    HandlerEntry inlineData[1];

    HandlerEntry* begin() { return heapData != inlineMarker ? heapData : inlineData; }
    HandlerEntry* end() { return heapData != inlineMarker ? heapData + count : inlineData + count; }
};

struct HandlerOwner;

void FUN_1425ec710(HandlerOwner* owner);
void FUN_1426427e0(void* handler);

struct HandlerOwner {
    uint8_t pad00[0x20];
    HandlerVector handlers;

    void FUN_1425ecbc0();
};

// Flushes pending work, then notifies every registered handler.
void HandlerOwner::FUN_1425ecbc0() {
    FUN_1425ec710(this);
    HandlerVector& list = handlers;
    for (HandlerEntry* it = list.begin(), *last = list.end(); it != last; ++it) {
        FUN_1426427e0(it->handler);
    }
}
}   // namespace f4m_1425ecbc0

// @f4 0x1425ecc30
namespace f4m_1425ecc30 {
struct Inner_1425ecc30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool IsReady(); // slot 4
};

struct Object_1425ecc30
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual Inner_1425ecc30* GetInner(); // slot 7

    bool FUN_1425ecc30();

    uint8_t       unk08[8];
    volatile long active;  // 0x10
    uint8_t       unk14[0x24];
    void*         pending; // 0x38
};

bool Object_1425ecc30::FUN_1425ecc30()
{
    if (_InterlockedOr(&active, 0) && !pending && GetInner()->IsReady())
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425ecc30

// @f4 0x1425ecc80
namespace f4m_1425ecc80 {
void FUN_1425ec710();

void FUN_1425ecc80(void)
{
    FUN_1425ec710();
    return;
}
}   // namespace f4m_1425ecc80

// @f4 0x1425ecc90
namespace f4m_1425ecc90 {
// A 16-byte slot.
struct Slot {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that uses its inline slots when begin equals end.
struct SlotStorage {
    Slot* begin;
    Slot* end;
    uint64_t unk10;
    uint64_t index;
    Slot inlineSlots[1];
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SlotStorage storage;
};

// FUN_1425ecc90: returns the slot at the storage's current index.  src: reasoned name (placeholder kept)
Slot* FUN_1425ecc90(Owner* self)
{
    SlotStorage* storage = &self->storage;
    if (storage->begin != storage->end)
        return &storage->begin[storage->index];
    return &storage->inlineSlots[storage->index];
}
}   // namespace f4m_1425ecc90

// @f4 0x1425eccc0
namespace f4m_1425eccc0 {
// Returns its argument unchanged.
void* FUN_1425eccc0(void* object)
{
    return object;
}
}   // namespace f4m_1425eccc0

// @f4 0x1425eccd0
namespace f4m_1425eccd0 {
// Returns its argument unchanged.
void* FUN_1425eccd0(void* object)
{
    return object;
}
}   // namespace f4m_1425eccd0

// @f4 0x1425ecce0
namespace f4m_1425ecce0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_1425ecce0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_1425ecce0

// @f4 0x1425eccf0
namespace f4m_1425eccf0 {
struct Object {
    uint8_t pad0[0x10];
    long value;
};

bool FUN_1425eccf0(Object* obj)
{
    return _InterlockedOr(&obj->value, 0) != 0;
}
}   // namespace f4m_1425eccf0

// @f4 0x1425ecd10
namespace f4m_1425ecd10 {
// Always true (a trivial override).
bool FUN_1425ecd10()
{
    return true;
}
}   // namespace f4m_1425ecd10

// @f4 0x1425ecd20
namespace f4m_1425ecd20 {
class TESForm {
public:
    bool FUN_1425ecd20();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425ecd20()
{
    return vtable != unk08;
}
}   // namespace f4m_1425ecd20

// @f4 0x1425ecd30
namespace f4m_1425ecd30 {
void* FUN_1425ecd30(void* value)
{
    return value;
}
}   // namespace f4m_1425ecd30

// @f4 0x1425ecd40
namespace f4m_1425ecd40 {
struct Cleanup;

struct ActionTable
{
    char pad[0x18];
    void (*invoke)(void*, Cleanup*);
};

struct Action
{
    ActionTable* table;
};

struct SourceTable
{
    char pad[0x40];
    Action* (*get)(void*);
};

struct Source
{
    SourceTable* table;
};

struct Cleanup
{
    void* object;
    void (*release)(void*);
    ~Cleanup()
    {
        if (release)
            release(object);
        object = 0;
    }
};

void FUN_1425ecd40(Source* source, Cleanup cleanup)
{
    Source* base = reinterpret_cast<Source*>(reinterpret_cast<char*>(source) - 0x18);
    Action* action = base->table->get(base);
    action->table->invoke(action, &cleanup);
}
}   // namespace f4m_1425ecd40

// @f4 0x1425ece70
namespace f4m_1425ece70 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct OwnedResource {
    void* object;
    void (*destroy)(void*);
    ~OwnedResource() {
        if (destroy) destroy(object);
        object = nullptr;
    }
};
typedef OwnedResource Element;
static_assert(sizeof(Element) == 16, "resource stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1425ebe20(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1425ebe20(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1425ece70 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1425ece70(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1425ece70::FUN_1425ece70(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1425ece70

// @f4 0x1425ecf50
namespace f4m_1425ecf50 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void FUN_1425ece70(Vector_1426a0a60* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426a05a0(const Vector_1426a0a60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by FUN_1425ece70).
void FUN_1425ecf50(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1425ece70(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1425ecf50

// @f4 0x1425ecfe0
namespace f4m_1425ecfe0 {
// A 16-byte element.
struct Element16_1425ecfe0
{
	void* unk00;
	void* unk08;
};

// An object holding a range of 16-byte elements as begin (+8) and end (+0x10) pointers.
struct ElementRange_1425ecfe0
{
	void* unk00;
	Element16_1425ecfe0* m_begin;  // 08
	Element16_1425ecfe0* m_end;    // 10

	__int64 FUN_1425ecfe0() const;
};

// Returns the number of elements in the range.
__int64 ElementRange_1425ecfe0::FUN_1425ecfe0() const
{
	return m_end - m_begin;
}
}   // namespace f4m_1425ecfe0

// @f4 0x1425ecff0
namespace f4m_1425ecff0 {
// FUN_1425ecff0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425ecff0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425ecff0
