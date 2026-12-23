// src/f4staging/f4blk_141470000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1414740b0
namespace f4m_1414740b0 {
// The engine's array, instantiated for a heap block from BSTArray.h.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

// The CRT element-copy routine the timer code reaches through a pointer.
extern int (*DAT_142c18048)(void* dst, size_t dstSize, const void* src, size_t count);

namespace GameScript
{
    namespace Internal
    {
        // One queued script timer: its reference count, then the time it runs at.
        class ScriptTimer
        {
        public:
            uint32_t refCount;
            uint32_t time;
        };
    }
}

// The reference-count policy a smart pointer to a script timer uses.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // Orders queued timers by their run time; a null timer sorts after everything.
        struct ScriptTimerCompare
        {
            bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& a,
                            const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& b) const
            {
                return a && b && a->time <= b->time;
            }
        };
    }
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> TimerPtr;

// src: PC_PDB_2019 0x1414740b0
template <>
unsigned int BSTBinaryHeap<TimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TimerPtr tempBuffer;
    DAT_142c18048(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if ((*this)(HeapArray[parent], tempBuffer))
            break;
        DAT_142c18048(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        DAT_142c18048(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_1414740b0

// @f4 0x141474180
namespace f4m_141474180 {
struct RefObj_141474180
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct Elem_141474180
{
    uint32_t a;
    uint32_t b;
    RefObj_141474180* object;
};

struct Array_141474180
{
    Elem_141474180* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

bool FUN_141474180(Array_141474180* self, Elem_141474180* out)
{
    if (self->size == 0)
        return false;
    Elem_141474180* first = self->data;
    out->a = first->a;
    out->b = first->b;
    RefObj_141474180* newObj = first->object;
    RefObj_141474180* old = out->object;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        out->object = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }
    return true;
}
}   // namespace f4m_141474180

// @f4 0x1414741e0
namespace f4m_1414741e0 {
// A reference-counted object (count at +0).
struct Counted_1414741e0
{
    volatile long refCount;     // 0x00
};

// Destroys the object (called with 1 when the last reference goes away).
void FUN_141473080(Counted_1414741e0* object, int flags);

// A smart pointer to a counted object.
struct CountedPtr_1414741e0
{
    CountedPtr_1414741e0& operator=(const CountedPtr_1414741e0& other)
    {
        Counted_1414741e0* newObject = other.object;
        Counted_1414741e0* oldObject = object;
        if (newObject != oldObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
                FUN_141473080(oldObject, 1);
        }
        return *this;
    }

    Counted_1414741e0* object;
};

struct PtrArray_1414741e0
{
    CountedPtr_1414741e0* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

// Copies the first element into out; false when the array is empty.
bool FUN_1414741e0(PtrArray_1414741e0* array, CountedPtr_1414741e0* out)
{
    if (array->size == 0)
        return false;
    *out = array->data[0];
    return true;
}
}   // namespace f4m_1414741e0

// @f4 0x141474230
namespace f4m_141474230 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141474230_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t FUN_141474230(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value41 != 0)) {
        return 0;
    } else {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value171);
        *reinterpret_cast<uint32_t*>(arg2) = value201;
        const uint32_t value241 = *reinterpret_cast<const uint32_t*>(value171 + 0x4);
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value241;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value171 + 0x8);
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        if (!(value301 == value341)) {
            if (!(value301 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value301)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value301;
            if (!(value341 == 0)) {
                const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedExchangeAdd(&reinterpret_cast<InterlockedWord4At8*>(value341)->value, static_cast<long>((static_cast<uint32_t>(value301) | 0xffffffffu))));
                if (!((atomicValue641 - 1) != 0)) {
                    const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value341);
                    reinterpret_cast<DispatchInterface141474230_51*>(value341)->Invoke(1);
                }
            }
        }
        return 1;
    }
}
}   // namespace f4m_141474230

// @f4 0x141474290
namespace f4m_141474290 {
struct ScriptResource
{
    volatile long references;
};

ScriptResource* FUN_141473080(ScriptResource* resource, uint32_t flags);

struct ResourceRef
{
    ScriptResource* resource;

    void Assign(ScriptResource* replacement)
    {
        ScriptResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous)
            {
                const long remaining = _InterlockedExchangeAdd(&previous->references, -1) - 1;
                if (!remaining)
                    FUN_141473080(previous, 1);
            }
        }
    }
};

struct ResourceArray
{
    ResourceRef* entries;
    size_t capacity;
    uint32_t count;

    bool FUN_141474290(ResourceRef& output) const;
};

bool ResourceArray::FUN_141474290(ResourceRef& output) const
{
    if (count == 0)
        return false;
    output.Assign(entries[0].resource);
    return true;
}
}   // namespace f4m_141474290

// @f4 0x141474300
namespace f4m_141474300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


void* FUN_141473d80(Object*, int);
void* FUN_141474590(Object*, int, int);
void* FUN_141b11260(void*, void*, void*, int);

bool FUN_141474300(Object* apArg1)
{
    unsigned char tmp[16];
    if (apArg1->m10 == 0)
    {
        return 0;
    }
    if (apArg1->m10 == 1)
    {
        FUN_141474590(apArg1, 0, apArg1->m10);
        return true;
    }
    FUN_141b11260(apArg1->m0, (uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4), tmp, 0x10);
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        Object3* value4 = sub->m8;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8->m8, -1);
        if ((result3 - 1) == 0)
        {
            value4->vf0(1);
        }
    }
    --apArg1->m10;
    FUN_141473d80(apArg1, 0);
    return true;
}
}   // namespace f4m_141474300

// @f4 0x141474390
namespace f4m_141474390 {
// The reference-count policy of BSTSmartPointer: the count lives in the pointed-to object.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

namespace GameScript
{
    namespace Internal
    {
        // A timer waiting on the script timer heap.  src: PDB 2019-10-20
        class ScriptTimer
        {
        public:
            volatile long m_lRefCount; // 0x00
            uint32_t m_uiFireTime;     // 0x04

            ~ScriptTimer();
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// The deleting destructor of ScriptTimer, bound at the address the game calls.  src: PC_PDB_2019
void FUN_141473080(GameScript::Internal::ScriptTimer* apTimer, unsigned int auiFlags);

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }

    ~BSTSmartPointer()
    {
        T* const pObject = m_pObject;
        if (pObject == nullptr)
            return;
        if (_InterlockedDecrement(&pObject->m_lRefCount) == 0)
            FUN_141473080(pObject, 1);
    }
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> ScriptTimerPtr;

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t auiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00

protected:
    bool PopImpl();
};

// Takes the top timer off the heap: the last timer replaces it, the popped timer is released and the replacement sinks
// to where it belongs.  src: PC_PDB_2019 0x141474390
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PopImpl()
{
    if (HeapArray.size == 0)
        return false;

    if (HeapArray.size == 1)
    {
        HeapArray.RemoveFast(0, 1);
        return true;
    }

    ScriptTimerPtr* const pRoot = &HeapArray[0];
    ScriptTimerPtr* const pLast = &HeapArray[HeapArray.size - 1];

    GameScript::Internal::ScriptTimer* const pFirst = pRoot->m_pObject;
    pRoot->m_pObject = pLast->m_pObject;
    pLast->m_pObject = pFirst;

    HeapArray[HeapArray.size - 1].~ScriptTimerPtr();
    --HeapArray.size;

    MoveDown(0);
    return true;
}

template bool BSTBinaryHeap<ScriptTimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PopImpl();
}   // namespace f4m_141474390

// @f4 0x141474410
namespace f4m_141474410 {
// The array the entry is pushed into; only passed through to the helpers here.
struct Array;

int FUN_141473210(Array* self, const void* value);
void FUN_141473ff0(Array* self, int index);

// Appends a value to the array and reorders the heap when the insertion landed.
bool FUN_141474410(Array* self, const void* value)
{
    int index = FUN_141473210(self, value);
    bool inserted = index != -1;
    if (inserted)
        FUN_141473ff0(self, index);
    return inserted;
}
}   // namespace f4m_141474410

// @f4 0x141474460
namespace f4m_141474460 {
int FUN_141473210(void* list);
void FUN_141473ff0(void* list, int index);

// src: reasoned; finds the index (FUN_141473210) and removes it (FUN_141473ff0); true when it was found. Name unknown.
bool FUN_141474460(void* list)
{
    int index = FUN_141473210(list);
    bool found = index != -1;
    if (found) {
        FUN_141473ff0(list, index);
    }
    return found;
}
}   // namespace f4m_141474460

// @f4 0x1414744a0
namespace f4m_1414744a0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];

// MoveUp restores heap order after an insertion  // src: PDB 1.10.155
extern void FUN_1414740b0(void* heap, uint32_t index);

namespace {

struct ScriptTimerRef {
    void* pPtr;
};

struct TimerHeapArray {
    ScriptTimerRef* pBuffer;
    uint32_t iAllocSize;
    uint32_t reserved;
    BSTArrayBase base;
};

struct TimerHeap {
    TimerHeapArray heapArray;
};

struct AllocatorFunctorStorage {
    const void* vftable;
    TimerHeap* allocator;
};

}  // namespace

// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PushImpl  // src: PDB 1.10.155
bool FUN_1414744a0(TimerHeap* this_, const ScriptTimerRef* arElement)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = this_;
    uint32_t index = this_->heapArray.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor),
        this_->heapArray.iAllocSize, 8);
    arFunctor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu) {
        ScriptTimerRef* element = &this_->heapArray.pBuffer[index];
        if (element != nullptr) {
            element->pPtr = arElement->pPtr;
            if (arElement->pPtr != nullptr)
                _InterlockedIncrement(reinterpret_cast<long*>(arElement->pPtr));
        }
    }
    bool ok = (index != 0xFFFFFFFFu);
    if (ok)
        FUN_1414740b0(this_, index);
    return ok;
}
}   // namespace f4m_1414744a0

// @f4 0x141474590
namespace f4m_141474590 {
// Reference-counted script VM a waiting timer keeps alive.  src: PDB 1.10.155
struct TimerVMHandle {
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// One timer queue entry: target time, stack id and the VM handle.  src: PDB 1.10.155
struct WaitingTimer {
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    TimerVMHandle* pVM;  // offset 8
};

// BSTArray<WaitingTimer, BSTArrayHeapAllocator>: allocator then array base.  src: PDB 1.10.155
struct WaitingTimerArray {
    BSTArrayHeapAllocator allocator;  // offset 0: data, capacity
    BSTArrayBase base;                // offset 0x10: size
};

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
void FUN_141474590(WaitingTimerArray* arr, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t auiCount = aiHowMany;
    if (arr->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = arr->base.size - aiIndex - aiHowMany;

    WaitingTimer* elem = (WaitingTimer*)arr->allocator.data + aiIndex;
    if (aiHowMany != 0) {
        int64_t i = aiHowMany;
        do {
            TimerVMHandle* vm = elem->pVM;
            if (vm && _InterlockedDecrement(&vm->refCount) == 0)
                vm->Release(1);
            ++elem;
        } while (--i != 0);
    }

    arr->base.MoveItems(arr->allocator.data, aiIndex, arr->base.size - auiCount, auiCount, sizeof(WaitingTimer));
    arr->base.size -= aiHowMany;
}
}   // namespace f4m_141474590

// @f4 0x141474650
namespace f4m_141474650 {
struct RefObj_141474650 {
    volatile long refCount;
};

struct Arr_141474650 {
    RefObj_141474650** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void FUN_141473080(RefObj_141474650* obj, uint32_t flag);

void FUN_141474650(Arr_141474650* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    RefObj_141474650** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            RefObj_141474650* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    FUN_141473080(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(RefObj_141474650*));
    arr->base.size -= count;
}
}   // namespace f4m_141474650

// @f4 0x141474710
namespace f4m_141474710 {
struct Object_141474710;
struct Object2_141474710;
struct Object3_141474710;

struct Object_141474710
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_141474710
{
    uint8_t pad0[0x8];
    Object3_141474710* m8; // +0x8
};

struct Object3_141474710
{
    virtual void unk0(int);
    int m8; // +0x8
};



void FUN_141474710(Object_141474710* apArg1)
{
    Object2_141474710* sub = (Object2_141474710*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        Object3_141474710* value2 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value2->unk0(1);
        }
    }
    --apArg1->m10;
}
}   // namespace f4m_141474710

// @f4 0x141474750
namespace f4m_141474750 {
struct Counted_141474750 {
    volatile long refCount;  // 00
};

void FUN_141473080(Counted_141474750* object, unsigned int flags);

struct Array_141474750 {
    Counted_141474750** items;  // 00
    void* unk08;                // 08
    unsigned int count;         // 10
};

// src: reasoned; drops the last item (releasing its reference through FUN_141473080). Name unknown.
void FUN_141474750(Array_141474750* array)
{
    Counted_141474750* object = array->items[array->count - 1];
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        FUN_141473080(object, 1);
    }
    --array->count;
}
}   // namespace f4m_141474750

// @f4 0x141474790
namespace f4m_141474790 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_141474790(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_141474790

// @f4 0x1414747f0
namespace f4m_1414747f0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_1414747f0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_1414747f0

// @f4 0x141474910
namespace f4m_141474910 {
// src: PC_PDB_2019 0x141474910
extern void* DAT_143826568; // scatter table sentinel (0xdeadbeef)

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* DAT_1458d3308; // GameVM::pinstanceS

struct TESTrackedStatsEvent;
namespace BSEventNotifyControl { enum Type { kContinue }; }
template <class Event> class BSTEventSource;

template <class Event> class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl::Type ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};
namespace GameScript { class TrackedStatsEventHandler; }
extern GameScript::TrackedStatsEventHandler* DAT_145add3c8; // pinstanceS

template <class T, class Buffer> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145add3c8 = static_cast<T*>(this); }
    char cPad;
};

struct BSSpinLock_141474910
{
    volatile unsigned int uiOwningThread;
    volatile unsigned int uiLockCount;
    BSSpinLock_141474910() : uiOwningThread(0), uiLockCount(0) {}
};

struct ScatterTable_141474910
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_141474910() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_143826568), pEntries(0) {}
};

namespace GameScript {

class TrackedStatsEventHandler : public BSTEventSink<TESTrackedStatsEvent>, public BSTSingletonSDM<TrackedStatsEventHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TrackedStatsEventHandler();
    virtual BSEventNotifyControl::Type ProcessEvent(const TESTrackedStatsEvent& arEvent, BSTEventSource<TESTrackedStatsEvent>* apSource);

    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0x10
    BSSpinLock_141474910 kLock;                      // +0x18
    ScatterTable_141474910 kTable;                   // +0x20
};

TrackedStatsEventHandler::TrackedStatsEventHandler()
{
    spVM = DAT_1458d3308->spVM;
}

}
}   // namespace f4m_141474910

// @f4 0x1414749b0
namespace f4m_1414749b0 {
struct ScriptVM;
struct StatBindings;
struct StatBinding;
typedef void (*ReleaseStatBinding)(StatBinding*, void**);

struct RefCounted
{
    virtual ~RefCounted();
    long referenceCount;
};

struct TrackedStatsEventHandler
{
    const void* const* dispatch;
    ScriptVM* vm;
    RefCounted* listener;
    void* eventSource;
    void* subscription;

    StatBindings* Bindings()
    {
        const size_t bindingsOffset = 0x28;
        return reinterpret_cast<StatBindings*>(reinterpret_cast<unsigned char*>(this) + bindingsOffset);
    }
};

extern ScriptVM* DAT_145add3c8;
extern const void* const DAT_142db5ba8[];
extern const void* const DAT_142d2a260[];

void DAT_141479610(StatBinding* binding, void** payload);
void FUN_141477500(StatBindings* bindings, ReleaseStatBinding release, bool freeStorage);

void FUN_1414749b0(TrackedStatsEventHandler* handler)
{
    handler->dispatch = DAT_142db5ba8;
    FUN_141477500(handler->Bindings(), DAT_141479610, true);

    RefCounted* listener = handler->listener;
    if (listener && _InterlockedDecrement(&listener->referenceCount) == 0)
        delete listener;

    handler->dispatch = DAT_142d2a260;
    DAT_145add3c8 = 0;
}
}   // namespace f4m_1414749b0

// @f4 0x141474a10
namespace f4m_141474a10 {
void FUN_140437910();

void FUN_141474a10(void)
{
    FUN_140437910();
    return;
}
}   // namespace f4m_141474a10

// @f4 0x141474a20
namespace f4m_141474a20 {
void FUN_140437940();

void FUN_141474a20(void)
{
    FUN_140437940();
    return;
}
}   // namespace f4m_141474a20

// @f4 0x141474a30
namespace f4m_141474a30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474a30
{
    explicit ScopedMemoryContext_141474a30(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141474a30() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474a30
{
    explicit BSAutoLock_141474a30(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141474a30() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void FUN_141479610();   // callback passed to the table

struct Owner_141474a30
{
    struct Table
    {
        void FUN_141477500(void (*callback)(), void* argument) throw();
    };

    void FUN_141474a30();

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table table;                    // 0x28
};

// Under the lock and memory context 0x12, runs the table's FUN_141477500 with the FUN_141479610 callback.
void Owner_141474a30::FUN_141474a30()
{
    ScopedMemoryContext_141474a30 memoryContext(0x12);
    BSAutoLock_141474a30 guard(&lock);
    table.FUN_141477500(FUN_141479610, 0);
}
}   // namespace f4m_141474a30

// @f4 0x141474ad0
namespace f4m_141474ad0 {
extern "C" {
bool __fastcall FUN_141477ab0(const void* map, const void* cmp, const void* keyFn, const void* saveLoad, const void* rw, void* storage);
}

class TrackedStatsEventHandler_141474ad0 {
public:
    void* sink;
    uint64_t singleton;
    void* spVM;
    BSSpinLock TrackedStatsLock;
    uint64_t RegisteredObjects[6];

    bool __fastcall SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const;
};

struct CompareFunctor_141474ad0 {};

// src: PC_PDB_2019 0x141474ad0
bool __fastcall TrackedStatsEventHandler_141474ad0::SaveGame(const void* aSaveLoadInterface, const void* aHandleReaderWriter, void* arStorage) const {
    BSAutoLock<BSSpinLock> guard((BSSpinLock&)TrackedStatsLock);
    CompareFunctor_141474ad0 compareFunctor;
    void* saveKeyFunctor = arStorage;
    return FUN_141477ab0(RegisteredObjects, &compareFunctor, &saveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage);
}
}   // namespace f4m_141474ad0

// @f4 0x141474c60
namespace f4m_141474c60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141474c60
{
    explicit ScopedMemoryContext_141474c60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141474c60() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSAutoLock_141474c60
{
    explicit BSAutoLock_141474c60(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~BSAutoLock_141474c60() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString;
class BSTSmartPointerObject;

bool FUN_1401e1600(const BSFixedString& name, int& value) throw();            // MiscStatManager::GetValue
void FUN_141475080(const BSTSmartPointerObject* object, const BSFixedString& stat, int value, void* vm) throw();

struct AddLambda_141474c60
{
    const BSTSmartPointerObject* object;
    int threshold;
};

struct StatsTable_141474c60
{
    void FUN_1414766e0(const BSFixedString& stat, AddLambda_141474c60* fn) throw();
};

namespace GameScript {

class TrackedStatsEventHandler
{
public:
    bool RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold);

    void* vtable;                   // 0x00
    char pad08[8];
    void* spVM;                     // 0x10
    BSSpinLock TrackedStatsLock;    // 0x18
    StatsTable_141474c60 RegisteredObjects;   // 0x20
};

// src: PC_PDB_2019 0x141474c60
bool TrackedStatsEventHandler::RegisterObjForEvent(const BSTSmartPointerObject& aspObject, const BSFixedString& aStat, int aThreshold)
{
    ScopedMemoryContext_141474c60 memoryContext(0x12);
    BSAutoLock_141474c60 guard(&TrackedStatsLock);
    int currentValue = 0;
    bool found = FUN_1401e1600(aStat, currentValue);
    if (found) {
        if (currentValue >= aThreshold) {
            FUN_141475080(&aspObject, aStat, currentValue, spVM);
        } else {
            AddLambda_141474c60 fn = { &aspObject, aThreshold };
            RegisteredObjects.FUN_1414766e0(aStat, &fn);
        }
    }
    return found;
}

}
}   // namespace f4m_141474c60

// @f4 0x141474d50
namespace f4m_141474d50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474d50
{
    explicit ScopedMemoryContext_141474d50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141474d50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474d50
{
    explicit BSAutoLock_141474d50(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141474d50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_141474d50
{
    void FUN_1414773f0(void* arg, void* context) throw();
};

class Handler_141474d50
{
public:
    void FUN_141474d50(void* event, void* arg);

    void* vtable;
    char pad08[0x18 - 0x8];
    BSSpinLock lock;
    Table_141474d50 table;
};

void Handler_141474d50::FUN_141474d50(void* event, void* arg)
{
    ScopedMemoryContext_141474d50 memoryContext(0x12);
    BSAutoLock_141474d50 guard(&lock);
    void* context = event;
    table.FUN_1414773f0(arg, &context);
}
}   // namespace f4m_141474d50

// @f4 0x141474e00
namespace f4m_141474e00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474e00
{
    explicit ScopedMemoryContext_141474e00(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141474e00() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474e00
{
    explicit BSAutoLock_141474e00(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141474e00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_141474e00
{
    void FUN_141476d30(void** arg) throw();
};

struct Handler_141474e00
{
    void FUN_141474e00(void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    char pad20[0x28 - 0x20];
    Table_141474e00 table;          // 0x28
};

void Handler_141474e00::FUN_141474e00(void* source)
{
    ScopedMemoryContext_141474e00 memoryContext(0x12);
    BSAutoLock_141474e00 guard(&lock);
    void* arg = source;
    table.FUN_141476d30(&arg);
}
}   // namespace f4m_141474e00

// @f4 0x141474ea0
namespace f4m_141474ea0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141474ea0
{
    explicit ScopedMemoryContext_141474ea0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141474ea0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141474ea0
{
    explicit BSAutoLock_141474ea0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141474ea0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

namespace GameScript
{

struct TrackedStatsEvent;

// src: RTTI (class name)
class TrackedStatsEventHandler
{
public:
    struct Context
    {
        const TrackedStatsEvent* event;
        TrackedStatsEventHandler* handler;
    };

    struct Table
    {
        void FUN_1414772c0(const TrackedStatsEvent* event, Context* context) throw();
    };

    uint32_t FUN_141474ea0(const TrackedStatsEvent* event, void* source);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18
    Table table;                    // 0x20
};

// Virtual slot 1 (ProcessEvent): under the lock and memory context 0x12, hands the event to the tracked-stat table.
uint32_t TrackedStatsEventHandler::FUN_141474ea0(const TrackedStatsEvent* event, void* source)
{
    ScopedMemoryContext_141474ea0 memoryContext(0x12);
    BSAutoLock_141474ea0 guard(&lock);
    Context context = { event, this };
    table.FUN_1414772c0(event, &context);
    return 0;
}

}
}   // namespace f4m_141474ea0

// @f4 0x141474f60
namespace f4m_141474f60 {
struct BSString_141474f60 {
    char buf[0x40];
    char* data;
    uint32_t size;
    uint32_t cap;
};

struct Functor_141474f60 {
    void* vft;
    void** pArg;
    uint64_t f10;
};

struct Args_141474f60 {
    uint64_t a3;
    uint64_t a4;
    void* a5;
    BSString_141474f60* str;
};

extern "C" {
extern void* DAT_142d8e0e0;
extern void* DAT_142db5ca8;
void __fastcall FUN_140a18c60(BSString_141474f60* s, void* fmt, void* a2);
void __fastcall FUN_14270a120(Functor_141474f60* fn);
void __fastcall FUN_141b41ca0(uint64_t* s);
void __fastcall FUN_14270a8f0(void* a5, Functor_141474f60* fn, uint32_t z);
void __fastcall FUN_141b41e60(uint64_t* s);
void __fastcall FUN_14270a140(Functor_141474f60* fn);
void __fastcall FUN_1414770b0(void* map, Args_141474f60* args);
}

class TrackedStatsEventHandler_141474f60 {
public:
    uint64_t f00[3];
    BSSpinLock lock;
    uint64_t f20;
    uint64_t map[4];

    void __fastcall DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5);
};

// src: PC_PDB_2019 0x141474f60
void __fastcall TrackedStatsEventHandler_141474f60::DumpEventInformationToLog(void* a2, uint64_t a3, uint64_t a4, void* a5) {
    BSString_141474f60 str;
    str.data = 0;
    str.size = 0;
    FUN_140a18c60(&str, &DAT_142d8e0e0, a2);
    {
        void* argCopy = a2;
        Functor_141474f60 fn;
        FUN_14270a120(&fn);
        fn.vft = &DAT_142db5ca8;
        fn.pArg = &argCopy;
        FUN_141b41ca0(&fn.f10);
        FUN_14270a8f0(a5, &fn, 0);
        FUN_141b41e60(&fn.f10);
        FUN_14270a140(&fn);
    }
    BSAutoLock<BSSpinLock> guard(lock);
    Args_141474f60 args;
    args.a3 = a3;
    args.a4 = a4;
    args.a5 = a5;
    args.str = &str;
    FUN_1414770b0(map, &args);
}
}   // namespace f4m_141474f60
