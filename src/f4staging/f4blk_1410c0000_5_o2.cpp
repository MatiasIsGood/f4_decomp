// src/f4staging/f4blk_1410c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x1410c5020
namespace f4m_1410c5020 {
extern "C" void* FUN_140871540(void* self);

struct Self
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void* V9();
};

bool FUN_1410c5020(Self* self)
{
    void** p = (void**)FUN_140871540(self);
    void** r = (void**)self->V9();
    return *r == *p;
}
}   // namespace f4m_1410c5020

// @f4 0x1410c5060
namespace f4m_1410c5060 {
extern float DAT_145ac7a08;

struct Range
{
    float minimum;
    float maximum;

    Range() : minimum(-FLT_MAX), maximum(-FLT_MAX)
    {
    }

    Range* FUN_1410c5060(float maximumValue);
};

Range* Range::FUN_1410c5060(float maximumValue)
{
    this->Range::Range();
    const float minimumValue = DAT_145ac7a08;
    maximum = maximumValue;
    minimum = minimumValue;
    return this;
}
}   // namespace f4m_1410c5060

// @f4 0x1410c5090
namespace f4m_1410c5090 {
struct CombatBehaviorThread;

extern float DAT_145ac7a08;
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

struct TimerState_1410c5090
{
    float startTime;   
    float duration;    
};

void FUN_1410c5090(TimerState_1410c5090* timer)
{
    float remaining = DAT_145ac7a08 - timer->startTime;
    if (remaining >= timer->duration)
        FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410c5090

// @f4 0x1410c50d0
namespace f4m_1410c50d0 {
void FUN_140e8f060();

void FUN_1410c50d0(void)
{
    FUN_140e8f060();
    return;
}
}   // namespace f4m_1410c50d0

// @f4 0x1410c50e0
namespace f4m_1410c50e0 {
void FUN_140e8f110();

void FUN_1410c50e0(void)
{
    FUN_140e8f110();
    return;
}
}   // namespace f4m_1410c50e0

// @f4 0x1410c50f0
namespace f4m_1410c50f0 {
extern __declspec(thread) int64_t DAT_146a8c8f0;

void FUN_1410c50f0(void)

{
  uint32_t *destination1;
  destination1 = (uint32_t *)(DAT_146a8c8f0
                   + 0x150);
  *destination1 = *destination1 | 1;
  return;
}
}   // namespace f4m_1410c50f0

// @f4 0x1410c5120
namespace f4m_1410c5120 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410c5120(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410c5120

// @f4 0x1410c5130
namespace f4m_1410c5130 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c5130(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c5130

// @f4 0x1410c51b0
namespace f4m_1410c51b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c51b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c51b0

// @f4 0x1410c5240
namespace f4m_1410c5240 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410c5240(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c5240

// @f4 0x1410c5260
namespace f4m_1410c5260 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410c5260(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c5260

// @f4 0x1410c52b0
namespace f4m_1410c52b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c52b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c52b0

// @f4 0x1410c5300
namespace f4m_1410c5300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c5300(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c5300

// @f4 0x1410c5360
namespace f4m_1410c5360 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
	float f4;
};



unsigned int FUN_1410c5360(Object* apThis, unsigned int auiArg1, float afArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm28, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg2;
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_1410c5360

// @f4 0x1410c5400
namespace f4m_1410c5400 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_1410c5400(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_1410c5400

// @f4 0x1410c5470
namespace f4m_1410c5470 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
class BSTTupleUintFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleUintFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleUintFloatScrapBSTArray* BSTTupleUintFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<uint,float>) */);
    return this;
}
}   // namespace f4m_1410c5470

// @f4 0x1410c5590
namespace f4m_1410c5590 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1410c5590 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1410c5590(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1410c5590::FUN_1410c5590(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1410c5590

// @f4 0x1410c5600
namespace f4m_1410c5600 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1410c5600(Iterator pos);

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

Iterator PointerArray::FUN_1410c5600(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1410c5600

// @f4 0x1410c5770
namespace f4m_1410c5770 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c5770(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c5770

// @f4 0x1410c57c0
namespace f4m_1410c57c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c57c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c57c0

// @f4 0x1410c58a0
namespace f4m_1410c58a0 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d66048[];
extern uint32_t DAT_145c08e70;
void FUN_1410c0360(uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_1410c58a0(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142d66048;
  FUN_1410c0360((uint64_t)(argument1[2]),(uint64_t)(argument1));
  if (argument1[8] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 8));
    *(uint32_t *)(argument1 + 10) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 10));
  FUN_141b11250((uint64_t)(argument1 + 8));
  if (argument1[5] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 5));
    *(uint32_t *)(argument1 + 7) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 7));
  FUN_141b11250((uint64_t)(argument1 + 5));
  FUN_141b41e60((uint64_t)(argument1 + 3));
  *argument1 = (uint64_t)DAT_142c4cc38;
  _InterlockedDecrement((long *)(&DAT_145c08e70));
  return;
}
}   // namespace f4m_1410c58a0

// @f4 0x1410c5a90
namespace f4m_1410c5a90 {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The plain heap block, with its buffer accessor inline.
class BSTArrayInlineHeapAllocator : public BSTArrayHeapAllocator
{
public:
    void* QBuffer() { return data; }
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayInlineHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
    T& Last() { return (*this)[size - 1]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    // a tuple keyed by its second value
    bool operator==(const T2& arSecond) const { return arSecond == second; }

    T1 first;
    T2 second;
};

class CombatBehaviorController;


// src: PC_PDB_2019 (CombatBehaviorThread, 408 bytes; only the child threads are used here)
class CombatBehaviorThread
{
public:
    bool CheckParent(const CombatBehaviorThread* apThread) const;
    bool CheckRelated(const CombatBehaviorThread* apThread) const;
    void Abort();

    char cThreadData[0x148];
    int eStatus;                                                                            // 0x148 STATUS
    char cThreadData2[0x14];
    CombatBehaviorThread* pParentThread;                                                    // 0x160
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<4 * sizeof(CombatBehaviorThread*)> > ChildThreadArray;   // 0x168
};

// src: PC_PDB_2019 (CombatBehaviorResource, 88 bytes)
class CombatBehaviorResource
{
public:
    void ReleaseResource(CombatBehaviorThread* apThread);
    void ClearOwner(CombatBehaviorThread* apThread);

    char cRefObjectData[0x10];                                                              // NiRefObject base
    CombatBehaviorController* pController;                                                  // 0x10
    char cResourceID[8];                                                                    // 0x18 BSFixedString
    CombatBehaviorThread* pOwner;                                                           // 0x20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                                 // 0x28
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*> > ThreadArray;                   // 0x40
};

// src: PC_PDB_2019 0x1410c5a90
void CombatBehaviorResource::ReleaseResource(CombatBehaviorThread* apThread)
{
    const unsigned int uiIndex = ThreadArray.Find(apThread);
    if (uiIndex != (unsigned int)-1)
        ThreadArray.RemoveAt(uiIndex);
    if (pOwner && ThreadArray.GetSize())
    {
        if (pOwner->pParentThread == apThread)
            ClearOwner(pOwner);
        else if (pOwner->eStatus != 2 && (pOwner == apThread || apThread->CheckParent(pOwner)))
        {
            if (!ThreadArray.Last().second->CheckRelated(pOwner))
                pOwner->Abort();
        }
    }
}
}   // namespace f4m_1410c5a90

// @f4 0x1410c5ba0
namespace f4m_1410c5ba0 {
// Offers a node as the best candidate: unless the top entry of the stack (+0x40, count at +0x50) is blocked (id -1),
// a node accepted by FUN_1410c5940 (with its key at +0x160) replaces the current best (+0x20) when there is none or
// FUN_1410c7d50 doesn't prefer the current one. Returns whether the node is now the best. Real names unknown.

struct Node1410c5ba0
{
    bool FUN_1410c7d50(Node1410c5ba0* other);

    char unk000[0x160];
    void* key;   // 160
};

struct StackEntry1410c5ba0
{
    uint32_t id;      // 00
    uint32_t unk04;   // 04
    void* data;       // 08
};

struct EntryStack1410c5ba0
{
    bool empty() const { return size == 0; }
    const StackEntry1410c5ba0& back() const { return data[size - 1]; }

    StackEntry1410c5ba0* data;   // 00
    uint32_t capacity;           // 08
    uint32_t unk0c;              // 0c
    uint32_t size;               // 10
};

struct Selector1410c5ba0
{
    bool Offer(Node1410c5ba0* node);
    bool FUN_1410c5940(void* key, uint32_t index, bool flag);

    char unk00[0x20];
    Node1410c5ba0* best;           // 20
    char unk28[0x40 - 0x28];
    EntryStack1410c5ba0 stack;     // 40
};

bool Selector1410c5ba0::Offer(Node1410c5ba0* node)
{
    if (stack.empty() || stack.back().id < 0xffffffff) {
        if (FUN_1410c5940(node->key, 0xffffffff, true)) {
            if (!best || !node->FUN_1410c7d50(best))
                best = node;
        }
    }
    return best == node;
}
}   // namespace f4m_1410c5ba0

// @f4 0x1410c5c20
namespace f4m_1410c5c20 {
// src: reasoned
struct Actor_1410c5c20
{
    uint8_t unk000[0x160];
    void*   process; // 0x160
};

// src: reasoned
struct Watcher_1410c5c20
{
    void FUN_1410c5c20(Actor_1410c5c20* actor);
    void FUN_1410c5a90(void* process);

    uint8_t          unk00[0x20];
    Actor_1410c5c20* actor; // 0x20
};

// Passes on the actor's process when it is the watched actor.
void Watcher_1410c5c20::FUN_1410c5c20(Actor_1410c5c20* other)
{
    if (actor == other)
    {
        FUN_1410c5a90(other->process);
    }
}
}   // namespace f4m_1410c5c20

// @f4 0x1410c5c40
namespace f4m_1410c5c40 {
struct ScriptRequest;
struct ScriptThread;
struct RequestAllocator;
extern const void* const DAT_142c4a948[];

struct PendingRequest
{
    uint32_t stackId;
    ScriptRequest* request;

    explicit PendingRequest(ScriptRequest* pending) : stackId(UINT32_MAX), request(pending) {}
};

struct PendingRequests
{
    PendingRequest* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void Push(ScriptRequest* request);
};

struct RequestAllocator
{
    const void* const* dispatch;
    PendingRequests* array;
};

uint32_t FUN_141b10d80(uint32_t* count, RequestAllocator* allocator,
    uint32_t capacity, uint32_t entrySize);

inline void PendingRequests::Push(ScriptRequest* request)
{
    RequestAllocator allocator = { DAT_142c4a948, this };
    uint32_t index = FUN_141b10d80(&count, &allocator, capacity, sizeof(PendingRequest));
    if (index != UINT32_MAX)
        new (entries + index) PendingRequest(request);
}

struct ScriptRequestQueue
{
    unsigned char schedulerState[0x20];
    ScriptThread* activeThread;
    ScriptThread** threads;
    uint32_t threadCapacity;
    uint32_t allocatorFlags;
    uint32_t threadCount;
    PendingRequests pending;

    bool FUN_1410c5c40(ScriptRequest* request);
};

void FUN_1410c5e80(ScriptRequestQueue* queue, ScriptThread* activeThread);

bool ScriptRequestQueue::FUN_1410c5c40(ScriptRequest* request)
{
    pending.Push(request);
    bool wasIdle = threadCount == 0;
    FUN_1410c5e80(this, activeThread);
    return wasIdle;
}
}   // namespace f4m_1410c5c40

// @f4 0x1410c5cd0
namespace f4m_1410c5cd0 {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// The plain heap block, with its buffer accessor inline.
class BSTArrayInlineHeapAllocator : public BSTArrayHeapAllocator
{
public:
    void* QBuffer() { return data; }
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayInlineHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
    T& Last() { return (*this)[size - 1]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    // a tuple keyed by its second value
    bool operator==(const T2& arSecond) const { return arSecond == second; }

    T1 first;
    T2 second;
};

class CombatBehaviorController;

// src: PC_PDB_2019 (CombatBehaviorThread, 408 bytes; only the child threads are used here)
class CombatBehaviorThread
{
public:
    char cThreadData[0x168];
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<4 * sizeof(CombatBehaviorThread*)> > ChildThreadArray;   // 0x168
};

// src: PC_PDB_2019 (CombatBehaviorResource, 88 bytes)
class CombatBehaviorResource
{
public:
    void FinishReset(CombatBehaviorThread* apThread);

    char cRefObjectData[0x10];                                                              // NiRefObject base
    CombatBehaviorController* pController;                                                  // 0x10
    char cResourceID[8];                                                                    // 0x18 BSFixedString
    CombatBehaviorThread* pOwner;                                                           // 0x20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                                 // 0x28
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*> > ThreadArray;                   // 0x40
};

// src: PC_PDB_2019 0x1410c5cd0
void CombatBehaviorResource::FinishReset(CombatBehaviorThread* apThread)
{
    const unsigned int uiIndex = ThreadArray.Find(apThread);
    if (uiIndex != (unsigned int)-1)
        ThreadArray.RemoveAt(uiIndex);
    if (!pOwner && ThreadArray.GetSize())
        pOwner = ThreadArray.Last().second->ChildThreadArray[0];
}
}   // namespace f4m_1410c5cd0

// @f4 0x1410c5da0
namespace f4m_1410c5da0 {
// src: PC_PDB_2019 CombatBehaviorThread
struct CombatBehaviorThread;

// src: PC_PDB_2019 0x1410c7d50 (CombatBehaviorThread::CheckParent)
bool FUN_1410c7d50(const CombatBehaviorThread* apThis, const CombatBehaviorThread* apThread);

struct ThreadEntry_1410c5da0 {
    uint32_t uiPriority;
    CombatBehaviorThread* pThread;
};

struct ThreadArray_1410c5da0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ThreadEntry_1410c5da0& operator[](uint32_t auiIndex) {
        ThreadEntry_1410c5da0* const pEntries = static_cast<ThreadEntry_1410c5da0*>(allocator.data);
        return pEntries[auiIndex];
    }
};

// src: RTTI
class CombatBehaviorResource {
public:
    uint32_t ChangePriority(const CombatBehaviorThread& arThread, uint32_t auiPriority);

    char pad00[0x40];
    ThreadArray_1410c5da0 ThreadArray;
};

// src: PC_PDB_2019 0x1410c5da0
uint32_t CombatBehaviorResource::ChangePriority(const CombatBehaviorThread& arThread, uint32_t auiPriority)
{
    const uint32_t uiCount = ThreadArray.base.size;
    const uint32_t uiLast = uiCount - 1;
    uint32_t uiOld = 0;
    if (uiCount != 0) {
        if (FUN_1410c7d50(&arThread, ThreadArray[uiLast].pThread)
            && (uiLast == 0 || ThreadArray[uiLast - 1].uiPriority <= auiPriority)) {
            uiOld = ThreadArray[uiLast].uiPriority;
            ThreadArray[uiLast].uiPriority = auiPriority;
        }
    }
    return uiOld;
}
}   // namespace f4m_1410c5da0

// @f4 0x1410c5e40
namespace f4m_1410c5e40 {
extern "C" bool FUN_1410c7d50(void* self, void* arg);

struct FUN_1410c5e40_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1410c5e40(FUN_1410c5e40_Struct* self, void* arg)
{
    void* existing = self->unk20;
    if (existing != nullptr) {
        if (FUN_1410c7d50(arg, existing)) {
            return;
        }
    }
    self->unk20 = arg;
}
}   // namespace f4m_1410c5e40

// @f4 0x1410c5e80
namespace f4m_1410c5e80 {
struct Entry_FUN_1410c5e80 { void* first; void* second; };

void FUN_1410c7f30(void* n);
bool FUN_1410c7d80(void* n, void* x);
void FUN_1410c7e40(void* n);
void FUN_1410c7de0(void* x);

template <class T>
struct Arr_FUN_1410c5e80
{
    T* data;
    uint32_t cap;
    uint32_t pad2;
    uint32_t size;
    uint32_t pad3;
    bool empty() const { return size == 0; }
    T& back() { return data[size - 1]; }
};

struct Owner_FUN_1410c5e80
{
    char pad0[0x20];
    void* current;                                  // 0x20
    Arr_FUN_1410c5e80<void*> stack;                 // 0x28 (data,cap,size at 0x38)
    Arr_FUN_1410c5e80<Entry_FUN_1410c5e80> entries; // 0x40

    void FUN_1410c5e80(void* item);
};

void Owner_FUN_1410c5e80::FUN_1410c5e80(void* item)
{
    if (item == current)
    {
        current = 0;
        if (!entries.empty())
        {
            void* x = entries.back().second;
            if (!stack.empty())
            {
                current = stack.back();
                FUN_1410c7f30(current);
                if (!FUN_1410c7d80(current, x))
                    FUN_1410c7e40(current);
                --stack.size;
            }
            else
            {
                FUN_1410c7de0(x);
            }
        }
    }
}
}   // namespace f4m_1410c5e80

// @f4 0x1410c5f10
namespace f4m_1410c5f10 {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorController;

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    uint8_t pad00[0x154];
    uint32_t uiThreadID;            // 154
};

// src: PC_PDB_2019 (CombatBehaviorResource)
class CombatBehaviorResource : public NiRefObject
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    __forceinline uint32_t OwnerThreadID() const { uint32_t id; if (pOwner) id = pOwner->uiThreadID; else id = (uint32_t)-1; return id; }

    CombatBehaviorController* pController;                                  // 10
    BSFixedString ResourceID;                                               // 18
    CombatBehaviorThread* pOwner;                                           // 20
    BSTArray<CombatBehaviorThread*> InterruptedThreadStack;                 // 28
    BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*> > ThreadArray;      // 40
};

// src: PC_PDB_2019 0x1410c5f10
void CombatBehaviorResource::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t uiownerThreadID = OwnerThreadID();
    apSaveGameBuffer->Write(uiownerThreadID);
    {
        const BSTArray<CombatBehaviorThread*>* threads = &InterruptedThreadStack;
        const uint32_t count = threads ? InterruptedThreadStack.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t uithreadID = (*threads)[i]->uiThreadID;
            apSaveGameBuffer->Write(uithreadID);
        }
    }
    {
        const BSTArray<BSTTuple<uint32_t, CombatBehaviorThread*> >* threads = &ThreadArray;
        const uint32_t count = threads ? ThreadArray.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(count);
        for (uint32_t i = 0; i < count; ++i) {
            const BSTTuple<uint32_t, CombatBehaviorThread*>& entry = (*threads)[i];
            apSaveGameBuffer->Write(entry.first);
            uint32_t uithreadID = entry.second->uiThreadID;
            apSaveGameBuffer->Write(uithreadID);
        }
    }
}
}   // namespace f4m_1410c5f10
