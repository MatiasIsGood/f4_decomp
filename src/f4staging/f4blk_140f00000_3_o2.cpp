// src/f4staging/f4blk_140f00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140f03160
namespace f4m_140f03160 {
// src: PC_PDB_2019 0x140f03160

// ProcessLists destructor: frees the seven global crime lists, clears the
// queued lists and the static arrays, then destroys every member array.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle) throw();

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1458cee98;

void FUN_141b0f450(MemoryManager* heap, int* initState) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

static inline void HeapFree(void* memory)
{
    MemoryManager* heap = &DAT_1438cc980;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(heap, &DAT_1438cce00);
    heap->Deallocate(memory, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    uint32_t refCount;
};

class BSIntrusiveRefCounted_FUN_140f03160 {
public:
    virtual ~BSIntrusiveRefCounted_FUN_140f03160() throw();

    uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm_FUN_140f03160 {
public:
    virtual ~TESForm_FUN_140f03160();

    void* unk08;
    void* unk10;
    void* unk18;
};

class TESObjectREFR : public TESForm_FUN_140f03160, public BSHandleRefObject {
};

struct RefPointer {
    NiRefObject* ptr;

    ~RefPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct OwnedPointer {
    BSIntrusiveRefCounted_FUN_140f03160* ptr;

    ~OwnedPointer()
    {
        BSIntrusiveRefCounted_FUN_140f03160* object = ptr;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            delete object;
    }
};

struct RefEntry {
    TESObjectREFR* ref;
    uint64_t unk08;

    ~RefEntry()
    {
        if (ref)
            ref->DecRefHandle();
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        T* items = (T*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct DetectionArray_FUN_140f1aa10 : BSTArrayHeapAllocator, BSTArrayBase {
};

void FUN_140f1aa10(DetectionArray_FUN_140f1aa10* array, uint32_t first, uint32_t count) throw();

struct ProcessItem_FUN_140f501a0 {
    uint64_t unk00;
};

void FUN_140f501a0(ProcessItem_FUN_140f501a0* item) throw();

struct ProcessListNode_FUN_1400aa840 {
    ProcessItem_FUN_140f501a0* item;
    ProcessListNode_FUN_1400aa840* next;
};

void FUN_1400aa840(ProcessListNode_FUN_1400aa840* node) throw();

static inline bool HasItem(const ProcessListNode_FUN_1400aa840* list)
{
    return list->item != 0;
}

struct QueueNode_FUN_140f187e0 {
    uint32_t count;
    QueueNode_FUN_140f187e0* next;

    ~QueueNode_FUN_140f187e0();

    static void operator delete(void* memory) { HeapFree(memory); }

    __forceinline void Clear()
    {
        while (next) {
            QueueNode_FUN_140f187e0* rest = next->next;
            next->next = 0;
            delete next;
            next = rest;
        }
        count = 0;
    }
};

void FUN_140f187e0(QueueNode_FUN_140f187e0* node) throw();

inline QueueNode_FUN_140f187e0::~QueueNode_FUN_140f187e0()
{
    FUN_140f187e0(this);
}

struct Map_FUN_140f18740 {
    void* unk00;
    void* unk08;
};

void FUN_140f18740(Map_FUN_140f18740* map) throw();

struct MapHolder {
    Map_FUN_140f18740 map;

    ~MapHolder() { FUN_140f18740(&map); }
};

struct ThreadEvent {
    void* handle;

    ~ThreadEvent() { CloseHandle(handle); }
};

template <class Q>
__forceinline void ClearQueue(Q& arQueue)
{
    while (arQueue.next) {
        Q* rest = arQueue.next->next;
        arQueue.next->next = 0;
        delete arQueue.next;
        arQueue.next = rest;
    }
    arQueue.count = 0;
}

extern DetectionArray_FUN_140f1aa10 DAT_145ac8ed8;
extern BSTArray<RefEntry> DAT_145ad2780;
extern BSTArray<uint32_t> DAT_145ad2798;
extern BSTArray<RefPointer> DAT_145ad27b0;

struct PositionPlayerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

struct ProcessListsSingleton {
    ~ProcessListsSingleton() { DAT_1458cee98 = 0; }
};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public ProcessListsSingleton {
public:
    virtual ~ProcessLists() throw();
    virtual int ProcessEvent(const PositionPlayerEvent& event, void* source);

    uint64_t unk08;
    ThreadEvent MovementSyncSema;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<uint32_t> HighActorHandleArray;
    BSTArray<uint32_t> LowActorHandleArray;
    BSTArray<uint32_t> MiddleHighActorHandleArray;
    BSTArray<uint32_t> MiddleLowActorHandleArray;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ProcessListNode_FUN_1400aa840* GlobalCrimeListArray[7];
    BSTArray<RefPointer> GlobalTempEffectA;
    uint64_t unk110;
    BSTArray<RefPointer> MagicEffectA;
    uint64_t unk130;
    BSTArray<RefPointer> InterfaceEffectA;
    uint64_t unk150;
    MapHolder ReferenceMuzzleFlashList;
    BSTArray<uint32_t> TempShouldMoveArray;
    QueueNode_FUN_140f187e0 AliveActorList;
    QueueNode_FUN_140f187e0 IdleChatterActorList;
    QueueNode_FUN_140f187e0 RandomDialogueActorList;
    BSTArray<uint32_t> InitPackageLocationsQueue;
    uint64_t unk1C8;
    BSTArray<uint32_t> InitAnimPositionQueue;
    BSTArray<OwnedPointer> SyncPositionQueue;
};

ProcessLists::~ProcessLists() throw()
{
    ProcessListNode_FUN_1400aa840** it = GlobalCrimeListArray;
    ProcessListNode_FUN_1400aa840** end = it + 7;
    for (; it != end; ++it) {
        ProcessListNode_FUN_1400aa840* list = *it;
        while (list && list->item) {
            ProcessItem_FUN_140f501a0* item = list->item;
            FUN_140f501a0(item);
            HeapFree(item);
            ProcessListNode_FUN_1400aa840* next = list->next;
            if (next) {
                list->next = next->next;
                list->item = next->item;
                next->next = 0;
                FUN_1400aa840(next);
                HeapFree(next);
            } else {
                list->item = 0;
            }
        }
        if (list) {
            FUN_1400aa840(list);
            HeapFree(list);
        }
    }
    AliveActorList.Clear();
    if (DAT_145ac8ed8.data) {
        FUN_140f1aa10(&DAT_145ac8ed8, 0, DAT_145ac8ed8.size);
        DAT_145ac8ed8.Deallocate();
        DAT_145ac8ed8.size = 0;
    }
    DAT_145ad2780.Clear();
    DAT_145ad2798.Clear();
    DAT_145ad27b0.Clear();
    IdleChatterActorList.Clear();
}
}   // namespace f4m_140f03160

// @f4 0x140f03790
namespace f4m_140f03790 {
// src: PC_PDB_2019 0x140f03790

class Actor;
class HandleManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};


template <class T, class Alloc> class BSTArray {
public:
    Alloc m_alloc;
    unsigned int m_size;
};

template <class T, class Alloc>
unsigned int AddUnique(BSTArray<T, Alloc>& arr, const T& item);
extern "C" BSSpinLock DAT_145ac8ed0;
extern "C" unsigned int DAT_145ac8ed4;

enum PROCESS_TYPE { PROCESS_TYPE_DUMMY };

class ProcessLists {
    char m_pad00[0xa0];
    BSTArray<ActorPtrHandle, BSTArrayHeapAllocator >* m_arrays[8];
    char m_pad100[0x536 - 0x100];
public:
    void AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList);
};

// src: PC_PDB_2019 0x140f03790
void ProcessLists::AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList)
{
    DAT_145ac8ed0.Lock();
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    struct ActorRef { Actor* p; };
    ActorRef ar = { spactor };
    if (ar.p) {
        AddUnique<ActorPtrHandle, BSTArrayHeapAllocator>(*m_arrays[aWhichList], ahActor);
        releaseRefr(ar.p);
    }
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03790

// @f4 0x140f03850
namespace f4m_140f03850 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) : H(r) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(const T& item) const
    {
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < size && idx == (uint32_t)-1; ++i)
            if (((T*)data)[i] == item)
                idx = i;
        return idx;
    }
    void Push(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
        uint32_t idx = AddUninitialized(f, capacity, sizeof(T));
        if (idx != (uint32_t)-1)
        {
            T* p = (T*)data + idx;
            if (p)
                *(uint32_t*)p = item.uiHandle;
        }
    }
};

enum PROCESS_TYPE {};

extern BSSpinLock DAT_145ac8ed0;

class ProcessLists
{
public:
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);

    char pad[0xa0];
    HandleArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f03850
void ProcessLists::AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList)
{
    DAT_145ac8ed0.Lock();
    if (AllProcessArrays[aWhichList]->Find(ahActor) == (uint32_t)-1)
        AllProcessArrays[aWhichList]->Push(ahActor);
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03850

// @f4 0x140f03950
namespace f4m_140f03950 {
// The engine's global lock guarding the owner's arrays.  src: reasoned name
extern "C" BSSpinLock DAT_145ac8ed0;

// The global lock's acquire side.  src: traced callee
extern "C" void FUN_1400244d0(void* lock, uint32_t flags);

// Removes a run of elements from an int array.  src: traced callee
extern "C" void FUN_140025be0(void* array, uint32_t index, uint32_t count);

// One int array: the heap allocator block followed by the shared array base.
// src: reasoned name
struct IntArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner holding one array per index.  src: reasoned name
struct Owner {
    char pad00[0xa0];
    IntArray* arrays[1];              // +0xa0
};

// Removes the first occurrence of a value from one of the owner's indexed
// arrays, under the global lock.  src: reasoned name
void FUN_140f03950(Owner* self, const int32_t* value, int index)
{
    FUN_1400244d0(&DAT_145ac8ed0, 0);

    if (index < 4 && index != -1) {
        IntArray* array = self->arrays[index];

        int found = -1;
        for (uint32_t i = 0; i < array->base.size; ++i) {
            if (found != -1)
                break;
            if (((int32_t*)array->allocator.data)[i] == *value)
                found = i;
        }

        if (found != -1)
            FUN_140025be0(array, found, 1);
    }

    // Release the global lock: the last holder clears the owner as well.
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03950

// @f4 0x140f03c50
namespace f4m_140f03c50 {
// Reasoned: an event sink: handles events of kind 4; always continues.
struct FUN_140f03c50_Sink
{
    void FUN_140f04650(const int32_t* kind);
    int32_t FUN_140f03c50(const int32_t* kind);
};

int32_t FUN_140f03c50_Sink::FUN_140f03c50(const int32_t* kind)
{
    if (*kind == 4)
        FUN_140f04650(kind);
    return 0;
}
}   // namespace f4m_140f03c50
