// src/f4staging/f4blk_1402a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1402af2a0
namespace f4m_1402af2a0 {
struct Object;
struct Arg;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    uint32_t* value;
    Arg* arg;
};

void FUN_1402ba9b0(Target* target, Pack* pack);

// Runs the worker on the target with the argument and value.
void FUN_1402af2a0(Object* object, Arg* arg, Target* target, uint32_t value)
{
    Pack pack = { &value, arg };
    FUN_1402ba9b0(target, &pack);
}
}   // namespace f4m_1402af2a0

// @f4 0x1402af9e0
namespace f4m_1402af9e0 {
// Constructor of an alias-area data block (next to the BGSRefCollectionAlias code): runs the base part's constructor
// (FUN_1402ad630), constructs two BSTArrays and clears the two pointers after them. Class name unknown.

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase()

template <class T>
struct HeapArray
{
    HeapArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct AliasDataBase1402ad630;
AliasDataBase1402ad630* FUN_1402ad630(AliasDataBase1402ad630* base) throw();

struct AliasDataBase1402ad630
{
    AliasDataBase1402ad630() { FUN_1402ad630(this); }

    char unk00[0xa0];
};

struct AliasData1402af9e0 : AliasDataBase1402ad630
{
    AliasData1402af9e0();

    HeapArray<void*> first;     // a0
    HeapArray<void*> second;    // b8
    void* unkd0;                // d0
    void* unkd8;                // d8
};

AliasData1402af9e0::AliasData1402af9e0() : unkd0(0), unkd8(0)
{
}
}   // namespace f4m_1402af9e0

// @f4 0x1402afae0
namespace f4m_1402afae0 {
namespace BSTLocklessQueue {
template <class T, int Capacity, int Mode>
class PtrMultiProdCons {
  __declspec(align(64)) T *QueueA[Capacity];
  volatile unsigned uiQueueStart;
  char startIsolation[124];
  volatile unsigned uiQueueFetched;
  char fetchedIsolation[124];
  volatile unsigned uiQueueEnd;
  char endIsolation[124];
  volatile unsigned uiQueueAlloced;
  char allocationIsolation[124];

public:
  PtrMultiProdCons() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
  }
};
}

template <class T> struct BSTAtomicValue {
  T value;
  BSTAtomicValue() : value(0) {}
};

extern void FUN_1402bdd50(void *self, void *apElement);

class BGSDismembermentManager {
public:
  class DismemberState {
  public:
    unsigned char stateData[0xe0];
  };

  struct DismemberStateRing {
    BSTLocklessQueue::PtrMultiProdCons<DismemberState, 256, 0> Free;
    DismemberState BufferA[128];
    DismemberState *PendingA[256];
    __declspec(align(64)) BSTAtomicValue<unsigned __int64> Claimed;
    __declspec(align(64)) volatile unsigned __int64 Committed;
    __declspec(align(64)) unsigned __int64 ProcessCursor;
    __declspec(align(64)) volatile unsigned __int64 PostProcessCursor;
    __declspec(align(128)) BSTAtomicValue<unsigned __int64> ConsumptionBarrier;

    DismemberStateRing();
  };
};

// src: PC_PDB_2019 0x1402afae0
BGSDismembermentManager::DismemberStateRing::DismemberStateRing() : Committed(0), ProcessCursor(0), PostProcessCursor(0) {
  DismemberState *pBegin = BufferA;
  DismemberState *pEnd = pBegin + 128;
  for (DismemberState *pState = pBegin; pState != pEnd; ++pState)
    FUN_1402bdd50(&Free, pState);
  DismemberState **ppBegin = PendingA;
  DismemberState **ppEnd = ppBegin + 256;
  for (DismemberState **ppPending = ppBegin; ppPending != ppEnd; ++ppPending)
    *ppPending = 0;
}
}   // namespace f4m_1402afae0

// @f4 0x1402afe90
namespace f4m_1402afe90 {
void FUN_1402afa50(void*, void*);
void FUN_1402bdd50(void*, void*);

void FUN_1402afe90(void* apArg1, void* apArg2)
{
    FUN_1402afa50(apArg2, apArg2);
    FUN_1402bdd50(apArg1, apArg2);
}
}   // namespace f4m_1402afe90

// @f4 0x1402afed0
namespace f4m_1402afed0 {
// addr: 0x1402afed0
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
struct Manager_1402afed0 { uint8_t pad[0x8300]; volatile int64_t lock; };
// src: reasoned lock acquire with backoff
void FUN_1402afed0(Manager_1402afed0* self)
{
    const uint64_t mask = 0xefffffffffffffffULL;
    uint32_t spins = 0;
    uint64_t exp = self->lock & mask;
    uint64_t old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    while (old != exp) {
        uint32_t ms;
        if (spins < 10000) { ++spins; ms = 0; }
        else ms = 1;
        Sleep(ms);
        exp = old & mask;
        old = _InterlockedCompareExchange64(&self->lock, exp + 1, exp);
    }
}
}   // namespace f4m_1402afed0

// @f4 0x1402aff70
namespace f4m_1402aff70 {
// Runs the visit FUN_1402ba7f0 over the source's container with a context made of the arguments, then reports
// whether the result collected anything.

struct VisitResult
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t count;  // 10
};

struct VisitSource
{
	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint64_t unk20;     // 20
	uint64_t unk28;     // 28
	uint64_t unk30;     // 30
	uint64_t unk38;     // 38
	uint64_t unk40;     // 40
	void* container;    // 48
};

struct VisitContext
{
	uint32_t* filter;      // 00
	VisitSource* source;   // 08
	void* data;            // 10
	VisitResult* result;   // 18
};

void FUN_1402ba7f0(void* a_container, VisitContext* a_context);

struct VisitRunner
{
	bool FUN_1402aff70(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter);
};

bool VisitRunner::FUN_1402aff70(VisitSource* a_source, void* a_data, VisitResult* a_result, uint32_t a_filter)
{
	VisitContext context = { &a_filter, a_source, a_data, a_result };
	FUN_1402ba7f0(a_source->container, &context);
	return a_result->count ? true : false;
}
}   // namespace f4m_1402aff70

// @f4 0x1402affc0
namespace f4m_1402affc0 {
// Shared float constant read at the start of the function.
extern float DAT_142c48d68;

// Callee taking a context pointer, a parameter record and a value.
void FUN_1402b85f0(void* context, void* record, uint64_t value);

// Forwards the value and the extra argument to FUN_1402b85f0 through a record of references
// and returns the flag the callee sets.
bool FUN_1402affc0(void* unused, void* ref, uint64_t value, void* context, uint64_t extra)
{
    float scale = DAT_142c48d68;
    bool done = false;

    uint64_t args[5] = {
        value,
        (uint64_t)&ref,
        extra,
        (uint64_t)&scale,
        (uint64_t)&done,
    };

    FUN_1402b85f0(context, args, value);
    return done;
}
}   // namespace f4m_1402affc0
