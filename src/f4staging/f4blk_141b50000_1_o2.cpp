// src/f4staging/f4blk_141b50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141b51170
namespace f4m_141b51170 {
void FUN_141b41d70(void* apThis);

void* FUN_141b51170(void* apThis)
{
	FUN_141b41d70(apThis);
	return apThis;
}
}   // namespace f4m_141b51170

// @f4 0x141b51190
namespace f4m_141b51190 {
// src: PC_PDB_2019 0x141b51190
// <lambda_037b9db994ee83a1696f9f648c01023b>::operator()
// Original source file: BSSystem/BSJobs.cpp
//
// Reports whether a job's name differs from the name captured by this
// predicate. A null job compares against the empty string the lambda keeps
// in a lazily constructed function-local static.

class BSFixedString
{
public:
    BSFixedString(char const*) throw();
    ~BSFixedString() throw();

    char const* data;           // +0x00
};

extern "C" {
    extern int DAT_1458d4178;               // guard for the function-local static
    extern BSFixedString DAT_1458d4170;     // BSFixedString empty
    extern char DAT_142c4bb83[];            // ""
    void FUN_142b57d10();                   // atexit destructor for the static
}

struct Job
{
    char pad[0x60];
    BSFixedString name;         // +0x60
};

struct Lambda_037b9db994ee83a1696f9f648c01023b
{
    BSFixedString name;         // +0x00, captured by value

    int operator()(Job** apJobList);
};

// src: PC_PDB_2019 0x141b51190
int Lambda_037b9db994ee83a1696f9f648c01023b::operator()(Job** apJobList)
{
    Job* p = *apJobList;
    BSFixedString* n;
    if (p)
    {
        n = &p->name;
    }
    else
    {
        int guard = DAT_1458d4178;
        if (!(guard & 1))
        {
            DAT_1458d4178 = guard | 1;
            BSFixedString* e = &DAT_1458d4170;
            e->BSFixedString::BSFixedString(DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        n = &DAT_1458d4170;
    }
    return n->data != name.data;
}
}   // namespace f4m_141b51190

// @f4 0x141b51230
namespace f4m_141b51230 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern bool DAT_143846b74;

namespace BSJobs {
struct ThreadJobListState;
class JobListLocal {
public:
    char jobArraysAndName[0x68];
    void *ThreadSignOffEvent;
    __int64 lDoneGuards[4], CurrentJob, lNumThreadsSignedUp, lVersion;
    __int64 *lpWaitForGuard;
    void *pEventFlag;
    unsigned NumSyncs, LastSignalJob, CurrentDoneGuard, UsedThreads, Flags;
    unsigned char OverallPriority;

    bool canRun() const { return lpWaitForGuard ? *lpWaitForGuard <= 0 : true; }

private:
    friend class JobThread;
    int RunJobsInternal(unsigned, ThreadJobListState &, bool);
};
struct ThreadJobListState {
    JobListLocal *pJobList;
    int Version;
    unsigned SignalIndex, LastJobIndex, NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
};
struct SubmitJobDesc {
    JobListLocal *pJobList;
    unsigned JobIndexStart, SignalIndexStart;
    int Version;
};
class JobThread {
    class SubmitRingBuffer {
    public:
        struct Desc : SubmitJobDesc {
            long ToConsume, ToConsumeCommit;
            char cacheLineTail[32];
        };
        Desc BufferA[256];
        volatile unsigned __int64 Cursor;
        char cursorLineTail[56];
        volatile unsigned __int64 Committed;
        void AdvanceCursor();
    };
    char threadState[0x50];
    ThreadJobListState StateA[64];
    unsigned LinkA[64][2];
    void *pSemaphore;
    SubmitRingBuffer *pRingBuffer;
    unsigned __int64 NextRingFetch;
    unsigned NextAvailStateIndex, ActiveStateList, ThreadNum;
    volatile bool bShutDown;
    static const unsigned LinkNull = ~0u;
    unsigned ActivateNextAvail();
public:
    void OnResubmit(const ThreadJobListState &);
private:
    void RunJob();

    bool isActive(const SubmitJobDesc &desc) const {
        unsigned found = LinkNull;
        if (ActiveStateList != LinkNull) {
            unsigned i = ActiveStateList;
            do {
                JobListLocal *list = StateA[i].pJobList;
                if (list == desc.pJobList && static_cast<int>(list->lVersion) == desc.Version)
                    found = i;
                else
                    i = LinkA[i][0];
            } while (found == LinkNull && i != ActiveStateList);
        }
        return found != LinkNull;
    }

    void deactivate(unsigned selected) {
        unsigned next = LinkA[selected][0];
        if (next == selected)
            ActiveStateList = LinkNull;
        else {
            unsigned prev = LinkA[selected][1];
            if (ActiveStateList == selected)
                ActiveStateList = next;
            LinkA[next][1] = prev;
            LinkA[prev][0] = next;
        }
        LinkA[selected][0] = NextAvailStateIndex;
        LinkA[selected][1] = LinkNull;
        NextAvailStateIndex = selected;
    }
};

// src: PC_PDB_2019 0x141b51230
void JobThread::RunJob() {
    NextRingFetch = pRingBuffer->Cursor;
    bool done = false;
    while (!done) {
        done = bShutDown;
        if (done)
            break;
        if (NextAvailStateIndex != LinkNull) {
            SubmitRingBuffer *source = pRingBuffer;
            SubmitRingBuffer::Desc *item = 0;
            source->AdvanceCursor();
            while (NextRingFetch != source->Committed && !item) {
                const unsigned __int64 position = NextRingFetch;
                if (source->BufferA[position & 255].ToConsume > 0)
                    item = &source->BufferA[position & 255];
                else
                    NextRingFetch = position + 1;
            }
            if (item && !isActive(*item) && item->ToConsume > 0 &&
                _InterlockedDecrement(&item->ToConsume) >= 0) {
                int version = item->Version;
                unsigned signal = item->SignalIndexStart, start = item->JobIndexStart;
                ThreadJobListState &work = StateA[ActivateNextAvail()];
                work.pJobList = item->pJobList;
                work.Version = version;
                work.SignalIndex = signal;
                work.NextJobIndex = start;
                work.LastJobIndex = start;
                work.Priority = work.pJobList->OverallPriority;
                SubmitRingBuffer *owner = pRingBuffer;
                _InterlockedDecrement(&item->ToConsumeCommit);
                owner->AdvanceCursor();
            }
        }
        if (ActiveStateList == LinkNull)
            break;
        bool changed;
        do {
            unsigned selected = LinkNull, i = ActiveStateList;
            unsigned char priority = 255;
            changed = false;
            do {
                const ThreadJobListState &slot = StateA[i];
                if (slot.Priority < priority && slot.pJobList->canRun()) {
                    priority = slot.Priority;
                    selected = i;
                }
                i = LinkA[i][0];
            } while (i != ActiveStateList);
            if (selected != LinkNull) {
                bool singleJob = DAT_143846b74;
                if (!priority)
                    singleJob = false;
                ThreadJobListState &work = StateA[selected];
                int result = work.pJobList->RunJobsInternal(ThreadNum, work, singleJob);
                if (result & 16) {
                    OnResubmit(work);
                    changed = true;
                }
                if (result & 0x26) {
                    JobListLocal *list = work.pJobList;
                    if (list) {
                        if (!(result & 4) && !_InterlockedDecrement64(&list->lNumThreadsSignedUp))
                            SetEvent(list->ThreadSignOffEvent);
                        work.pJobList = 0;
                    }
                    deactivate(selected);
                    changed = true;
                }
            }
            changed &= ActiveStateList != LinkNull;
        } while (changed);
    }
}
} // namespace BSJobs
}   // namespace f4m_141b51230

// @f4 0x141b51540
namespace f4m_141b51540 {
namespace BSThread {
    enum StackSize {
        kDefault = 0
    };
}

namespace BSJobs {
    class JobThread {
    public:
        void Start(BSThread::StackSize aeStackSize, int32_t aiPriority, int32_t aiAffinity, uint32_t auiIndex);
    };
}

struct JobThreadConfig {
    BSThread::StackSize eStackSize;
    int32_t iPriority;
    int32_t iAffinity;
};

extern JobThreadConfig DAT_143846b80[];

struct JobThreadStartLambda {
    const uint32_t* pConfigCount;
    const JobThreadConfig* const* ppConfigs;

    bool FUN_141b51540(BSJobs::JobThread& arThread, uint32_t auiIndex) const;
};

bool JobThreadStartLambda::FUN_141b51540(BSJobs::JobThread& arThread, uint32_t auiIndex) const {
    const JobThreadConfig* pConfig = (auiIndex < *pConfigCount) ? &(*ppConfigs)[auiIndex] : &DAT_143846b80[auiIndex];
    arThread.Start(pConfig->eStackSize, pConfig->iPriority, pConfig->iAffinity, auiIndex);
    return true;
}
}   // namespace f4m_141b51540

// @f4 0x141b515f0
namespace f4m_141b515f0 {
void FUN_141b50dc0(void* ptr);

int32_t FUN_141b515f0(void* unused, const void** value)
{
    if (*value != nullptr)
        FUN_141b50dc0(const_cast<void*>(*value));
    return 1;
}
}   // namespace f4m_141b515f0

// @f4 0x141b51620
namespace f4m_141b51620 {
void FUN_141b50dc0(void* state);

struct Handle_141b51620 {
    void* state;  // 00
};

// src: reasoned; FUN_141b50dc0 on the held state when there is one; returns 1. Name unknown.
int FUN_141b51620(const Handle_141b51620* handle)
{
    void* state = handle->state;
    if (state) {
        FUN_141b50dc0(state);
    }
    return 1;
}
}   // namespace f4m_141b51620

// @f4 0x141b51660
namespace f4m_141b51660 {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_141b51660(int value);
};

uint32_t IntArray::FUN_141b51660(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace f4m_141b51660

// @f4 0x141b516c0
namespace f4m_141b516c0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};



unsigned int FUN_141b516c0(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned __int64)((unsigned int)auiArg1);
	}
	}
	return r0;
}
}   // namespace f4m_141b516c0

// @f4 0x141b51950
namespace f4m_141b51950 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b51950Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown141b51950Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown141b51950Iterator {
public:
    explicit Unknown141b51950Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141b51950Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141b51950Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown141b51950Item;

// A BSTArray of pointers on the heap allocator.
class Unknown141b51950Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown141b51950Item* T;

    Unknown141b51950Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown141b51950Iterator<const T>(first);
    }
    Unknown141b51950Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown141b51950Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown141b51950Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown141b51950Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return FUN_141b10f40(this, functor, capacity, count, sizeof(T));
    }

    void FUN_141b53c60(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool FUN_141b51950(const Unknown141b51950Array* source, Unknown141b51950Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->FUN_141b53c60(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_141b51950

// @f4 0x141b51ae0
namespace f4m_141b51ae0 {
// A pooled, shared string; two strings are the same when they share their data.
// src: shared symbol map (class name and constructor), modding community
class BSFixedString {
public:
    BSFixedString(const char* text) throw();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

int FUN_142936bcc(void (*function)()) throw();
void FUN_142b57d10();

// The once-only flag and the storage of the empty string below.  In the game they belong to a function-local
// static; here they are named by address so that they bind to the game's own.
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

// The empty string, built the first time it is asked for and ended at exit by FUN_142b57d10.
inline const BSFixedString& EmptyString()
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// What an entry is about; its name is at 0x60.
struct NamedThing {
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
    BSFixedString name;
};

// An entry of the list.
struct Entry {
    const BSFixedString& GetName() const { return thing ? thing->name : EmptyString(); }

    NamedThing* thing;
};

// Stops the walk at the first entry with a given name.
struct NameIsNot {
    uint32_t operator()(Entry* entry) const
    {
        if (entry->GetName() == name) {
            return 0;
        }
        return 1;
    }

    BSFixedString name;
};

// The entries, laid out as the engine's dynamic array.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Entry** begin() { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() { return empty() ? 0 : static_cast<Entry**>(data) + size; }

    uint32_t FUN_141b51ae0(NameIsNot& functor);
};

// Shows the functor every entry until it answers something other than 1 (go on): answers 0 when an entry has the
// name, 1 when none has.
uint32_t EntryArray::FUN_141b51ae0(NameIsNot& functor)
{
    uint32_t result = 1;
    Entry** entry = begin();
    Entry** last = end();
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141b51ae0

// @f4 0x141b51bc0
namespace f4m_141b51bc0 {
class NestedObject;

extern "C" void FUN_141b50dc0(NestedObject* object);

struct Entry
{
    NestedObject* nested;
};

struct ObjectArray
{
    Entry** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_141b51bc0(ObjectArray* array)
{
    Entry** current = array->count == 0 ? 0 : array->items;
    Entry** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        NestedObject* nested = entry->nested;
        if (nested)
            FUN_141b50dc0(nested);
    }
    return 1;
}
}   // namespace f4m_141b51bc0

// @f4 0x141b51c20
namespace f4m_141b51c20 {
extern unsigned char DAT_145be80b0[];
void FUN_141b41e60(void*);
void FUN_141b51ae0(void*, void*);

void FUN_141b51c20(void* apArg1)
{
    FUN_141b51ae0(DAT_145be80b0, apArg1);
    FUN_141b41e60(apArg1);
}
}   // namespace f4m_141b51c20

// @f4 0x141b51c50
namespace f4m_141b51c50 {
struct Registration {
    void* handler;
};

void FUN_141b50dc0(void* handler);

// A forward iterator over an array of pointers.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

// A global list of registrations.
struct RegistrationList {
    Registration** entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<Registration*> begin() { return ArrayIterator<Registration*>(!size ? 0 : entries); }
    ArrayIterator<Registration*> end() { return ArrayIterator<Registration*>(size ? entries + size : 0); }
};

extern RegistrationList DAT_145be80b0;

// Notifies every registered handler.
void FUN_141b51c50() {
    for (ArrayIterator<Registration*> it = DAT_145be80b0.begin(), end = DAT_145be80b0.end(); it != end; ++it) {
        if ((*it)->handler) {
            FUN_141b50dc0((*it)->handler);
        }
    }
}
}   // namespace f4m_141b51c50

// @f4 0x141b51cb0
namespace f4m_141b51cb0 {
struct SetupEntry_141b51cb0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct SetupBlock_141b51cb0 {
    uint32_t* count;
    SetupEntry_141b51cb0** items;
};

extern uint32_t DAT_145be808c;
extern unsigned char DAT_145be80d0[];
extern SetupEntry_141b51cb0 DAT_143846b80[];

void FUN_141b53e20(void* target, uint32_t a, uint32_t b, uint32_t c, uint32_t index);

void FUN_141b51cb0(SetupBlock_141b51cb0* block)
{
    for (uint32_t i = 0; i < DAT_145be808c; ++i) {
        SetupEntry_141b51cb0* entry;
        if (i < *block->count) {
            entry = (*block->items) + i;
        } else {
            entry = DAT_143846b80 + i;
        }
        FUN_141b53e20(DAT_145be80d0 + (size_t)i * 0xa78, entry->a, entry->b, entry->c, i);
    }
}
}   // namespace f4m_141b51cb0

// @f4 0x141b51da0
namespace f4m_141b51da0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_141b51da0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141b51da0

// @f4 0x141b51e00
namespace f4m_141b51e00 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries_141b51e00(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace f4m_141b51e00

// @f4 0x141b51e60
namespace f4m_141b51e60 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* FUN_141b51e60(BSTArray_1400a7ca0* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    FUN_141b10d50(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_141b51e60

// @f4 0x141b51ec0
namespace f4m_141b51ec0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_141b51ec0
{
    void* value;
};

// BSTArray<PointerEntry_141b51ec0, BSTArrayHeapAllocator>
struct PointerEntryArray_141b51ec0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_141b51ec0* FUN_141b51ec0(PointerEntryArray_141b51ec0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_141b51ec0));
    return array;
}
}   // namespace f4m_141b51ec0

// @f4 0x141b51f20
namespace f4m_141b51f20 {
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
RecordArray* FUN_141b51f20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141b51f20
