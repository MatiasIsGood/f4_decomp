// src/f4staging/f4blk_142860000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142861000
namespace f4m_142861000 {
struct Job_142861000 {
    char data[0x38];
};
extern void* DAT_146723a48;
extern Job_142861000 DAT_146723aa0[3];
void FUN_142860fa0(void* job);
void FUN_141b503d0(void* pool, void (*run)(void* job), Job_142861000* job, void* extra);
void FUN_141b50500(void* pool, void* a, void* b);

// Queues the three jobs at 0x146723aa0 on the pool at 0x146723a48, then runs it (FUN_141b50500).
void FUN_142861000()
{
    Job_142861000* job = DAT_146723aa0;
    for (size_t n = 3; n; --n) {
        FUN_141b503d0(DAT_146723a48, FUN_142860fa0, job, 0);
        ++job;
    }
    FUN_141b50500(DAT_146723a48, 0, 0);
}
}   // namespace f4m_142861000

// @f4 0x142861070
namespace f4m_142861070 {
extern "C" bool FUN_141d0b400(char* self);
extern "C" void FUN_141d0b410(char* self);
extern "C" void FUN_141b50520(void* handle);
extern "C" void* DAT_142c172a0;
extern "C" void* DAT_146723ad0;
extern "C" void* DAT_146723a48;

extern "C" char DAT_1461e0900;

extern "C" void FUN_142861070()
{
    bool flag = FUN_141d0b400(&DAT_1461e0900);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(&DAT_146723ad0);
    uint64_t count = 3;
    do {
        void* handle = *reinterpret_cast<void**>(rbx);
        reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t, uint32_t)>(DAT_142c172a0)(handle, 0xFFFFFFFFU, 0);
        rbx += 0x38;
        --count;
    } while (count != 0);
    FUN_141b50520(DAT_146723a48);
    if (flag) {
        FUN_141d0b410(&DAT_1461e0900);
    }
}
}   // namespace f4m_142861070

// @f4 0x1428610f0
namespace f4m_1428610f0 {
// A pair of pointers, the item type of the array below.
struct PointerPair_1428610f0 {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray_1428610f0 : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair_1428610f0& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair_1428610f0));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair_1428610f0*>(data)[index]) PointerPair_1428610f0(a_item);
        return index;
    }

    uint32_t FUN_1428610f0(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray_1428610f0::FUN_1428610f0(void* a_first, void* a_second)
{
    PointerPair_1428610f0 item;
    item.second = a_second;
    item.first = a_first;
    return Add(item);
}
}   // namespace f4m_1428610f0

// @f4 0x142861160
namespace f4m_142861160 {
struct Entry {
    void* a;
    void* b;
    void* c;
    uint32_t d;
    uint8_t e;

    Entry(void* a_, void* b_, void* c_, uint32_t d_, uint8_t e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(void* a, void* b, uint32_t d, void* c, uint8_t e);
};

uint32_t EntryArray::Add(void* a, void* b, uint32_t d, void* c, uint8_t e)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x20);
    if (index != 0xFFFFFFFF) {
        void* slot = (uint8_t*)data + (uint64_t)index * 0x20;
        new (slot) Entry(a, b, c, d, e);
    }
    return index;
}
}   // namespace f4m_142861160

// @f4 0x1428611f0
namespace f4m_1428611f0 {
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
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x7];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};



unsigned int FUN_1428611f0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x38);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned int)auiArg2;
	v1->u18 = (unsigned char)((unsigned char)auiArg4);
	v1->u10 = auiArg3;
	v1->u20 = 0;
	v1->u28 = 0;
	v1->u30 = 0;
	}
	}
	return r0;
}
}   // namespace f4m_1428611f0

// @f4 0x142861280
namespace f4m_142861280 {
// Record identified by the 64-bit key at +0x140.
struct Record
{
    uint64_t GetKey() const { return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(this) + 0x140); }
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(Record* const& record) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<Record**>(data)[i]->GetKey() == record->GetKey())
                index = i;
        }
        return index;
    }

    uint32_t Append(Record* const& record)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Record*));
        if (index != 0xFFFFFFFF)
            new (static_cast<Record**>(data) + index) Record*(record);
        return index;
    }

    uint32_t FUN_142861280(Record* const& record);
};

// Returns the index of the record with the same key, appending the record when there is none.
uint32_t RecordArray::FUN_142861280(Record* const& record)
{
    uint32_t index = Find(record);
    if (index == 0xFFFFFFFF)
        index = Append(record);
    return index;
}
}   // namespace f4m_142861280

// @f4 0x142861440
namespace f4m_142861440 {
struct Object_142861440
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    Object_142861440* unk140;
};

struct Array_142861440
{
    Object_142861440** items;
    uint64_t unk08;
    uint32_t size;
};

uint32_t FUN_142861440(Array_142861440* array, Object_142861440** key, uint32_t start)
{
    uint32_t found = UINT32_MAX;
    uint32_t index = start;
    while (index < array->size && found == UINT32_MAX)
    {
        Object_142861440* item = array->items[index];
        if (item->unk140 == (*key)->unk140)
            found = index;
        ++index;
    }
    return found;
}
}   // namespace f4m_142861440

// @f4 0x1428614a0
namespace f4m_1428614a0 {
struct Object_1428614a0
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    void* unk140;   
};

struct Array_1428614a0
{
    Object_1428614a0** items;   
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;              
};

uint32_t FUN_1428614a0(Array_1428614a0* array, Object_1428614a0** target)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < array->size && found == UINT32_MAX; ++i)
    {
        Object_1428614a0* item = array->items[i];
        if (item->unk140 == (*target)->unk140)
            found = i;
    }
    return found;
}
}   // namespace f4m_1428614a0

// @f4 0x142861500
namespace f4m_142861500 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142861500: construct the array allocator and base, then return it.
void* FUN_142861500(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861500

// @f4 0x142861520
namespace f4m_142861520 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142861520: construct the array allocator and base, then return it.
void* FUN_142861520(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861520

// @f4 0x142861540
namespace f4m_142861540 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142861540: construct the array allocator and base, then return it.
void* FUN_142861540(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861540

// @f4 0x142861560
namespace f4m_142861560 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142861560: construct the array allocator and base, then return it.
void* FUN_142861560(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142861560

// @f4 0x142861590
namespace f4m_142861590 {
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

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset, int initialState, const char* name);

namespace BSMTAManager {
// The jobs of one render thread.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class JobData {
public:
    JobData();

    BSTArray jobs;
    BSTArray done;
    void* event;
};

// src: modding community (Buffout 4 PDB)
JobData::JobData() : event(CreateEventA(0, 0, 0, 0))
{
}
}
}   // namespace f4m_142861590

// @f4 0x142861640
namespace f4m_142861640 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142861640();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_CalculateBoneMatricesTaskArray::FUN_142861640()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142861640

// @f4 0x142861680
namespace f4m_142861680 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142861680();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterBatchRendererPassTaskArray::FUN_142861680()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142861680

// @f4 0x1428616c0
namespace f4m_1428616c0 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1428616c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::FUN_1428616c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1428616c0

// @f4 0x142861700
namespace f4m_142861700 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142861700();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSMTAManager_RegisterObjectTaskArray::FUN_142861700()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142861700

// @f4 0x142861740
namespace f4m_142861740 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_142861740(int64_t *argument1)
{
  CloseHandle((void *)(argument1[6]));
  if (argument1[3] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 5));
  FUN_141b11250((uint64_t)(argument1 + 3));
  if (*argument1 != 0) {
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142861740

// @f4 0x142861840
namespace f4m_142861840 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_142861840(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_142861840(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_142861840

// @f4 0x1428618a0
namespace f4m_1428618a0 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_CalculateBoneMatricesTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSMTAManager::CalculateBoneMatricesTask) */);
}
}   // namespace f4m_1428618a0

// @f4 0x1428618e0
namespace f4m_1428618e0 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterBatchRendererPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMTAManager::RegisterBatchRendererPassTask) */);
}
}   // namespace f4m_1428618e0

// @f4 0x142861920
namespace f4m_142861920 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterGeometryGroupPassTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSMTAManager::RegisterGeometryGroupPassTask) */);
}
}   // namespace f4m_142861920

// @f4 0x142861960
namespace f4m_142861960 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMTAManager_RegisterObjectTaskArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSMTAManager::RegisterObjectTask) */);
}
}   // namespace f4m_142861960

// @f4 0x1428619a0
namespace f4m_1428619a0 {
struct BSMTAManager_CalculateBoneMatricesTask;  // BSMTAManager::CalculateBoneMatricesTask

// BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>
struct BSMTAManager_CalculateBoneMatricesTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_CalculateBoneMatricesTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428619a0

// @f4 0x1428619d0
namespace f4m_1428619d0 {
struct BSMTAManager_RegisterBatchRendererPassTask;  // BSMTAManager::RegisterBatchRendererPassTask

// BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterBatchRendererPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterBatchRendererPassTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1428619d0

// @f4 0x142861a00
namespace f4m_142861a00 {
struct BSMTAManager_RegisterGeometryGroupPassTask;  // BSMTAManager::RegisterGeometryGroupPassTask

// BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterGeometryGroupPassTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterGeometryGroupPassTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142861a00

// @f4 0x142861a30
namespace f4m_142861a30 {
struct BSMTAManager_RegisterObjectTask;  // BSMTAManager::RegisterObjectTask

// BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>
struct BSMTAManager_RegisterObjectTaskArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSMTAManager_RegisterObjectTaskArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142861a30

// @f4 0x142861a60
namespace f4m_142861a60 {
// Does nothing (an empty override or callback).
void FUN_142861a60()
{
}
}   // namespace f4m_142861a60

// @f4 0x142861a70
namespace f4m_142861a70 {
// Does nothing (an empty override or callback).
void FUN_142861a70()
{
}
}   // namespace f4m_142861a70

// @f4 0x142861a80
namespace f4m_142861a80 {
// Does nothing (an empty override or callback).
void FUN_142861a80()
{
}
}   // namespace f4m_142861a80

// @f4 0x142861a90
namespace f4m_142861a90 {
// Does nothing (an empty override or callback).
void FUN_142861a90()
{
}
}   // namespace f4m_142861a90

// @f4 0x142861aa0
namespace f4m_142861aa0 {
void FUN_141d23a20(void*);

void FUN_142861aa0(void* apArg1)
{
    FUN_141d23a20(*(void**)apArg1);
}
}   // namespace f4m_142861aa0

// @f4 0x142861ab0
namespace f4m_142861ab0 {
void FUN_1428818e0(void* first, void* second);

struct Pair {
    void FUN_142861ab0();

    void* first;
    void* second;
};

// Forwards the pair's two values to the shared routine.
void Pair::FUN_142861ab0()
{
    FUN_1428818e0(first, second);
}
}   // namespace f4m_142861ab0

// @f4 0x142861ac0
namespace f4m_142861ac0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned char u1c;
};

void FUN_142881940(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned char);

void FUN_142861ac0(Object* apThis)
{
	unsigned char v0 = apThis->u1c;
	FUN_142881940(apThis->u0, apThis->u8, apThis->u18, apThis->u10, (unsigned char)v0);
}
}   // namespace f4m_142861ac0

// @f4 0x142861af0
namespace f4m_142861af0 {
extern __declspec(thread) uint8_t DAT_146a8d560;
extern __declspec(thread) uint32_t DAT_146a8d564;
extern __declspec(thread) void* DAT_146a8d568;

struct TaskRunner
{
    virtual ~TaskRunner();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Run(void* task);
};

extern TaskRunner* DAT_146723a50;

struct TaskContext
{
    void* task;
    uint32_t id;
    void* context;
    uint8_t flag;

    void FUN_142861af0();
};

// Runs the task with this thread's context values swapped in, then restores them.
void TaskContext::FUN_142861af0()
{
    uint32_t* idSlot = &DAT_146a8d564;
    uint32_t savedId = *idSlot;
    *idSlot = id;
    void** contextSlot = &DAT_146a8d568;
    void* savedContext = *contextSlot;
    *contextSlot = context;
    uint8_t* flagSlot = &DAT_146a8d560;
    uint8_t savedFlag = *flagSlot;
    *flagSlot = flag;
    DAT_146723a50->Run(task);
    *idSlot = savedId;
    *contextSlot = savedContext;
    *flagSlot = savedFlag;
}
}   // namespace f4m_142861af0

// @f4 0x142861ba0
namespace f4m_142861ba0 {
struct HeapArray_142861ba0 : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair_142861ba0 { HeapArray_142861ba0 first; HeapArray_142861ba0 second; void Clear(); };
void ArrayPair_142861ba0::Clear() { first.Clear(); second.Clear(); }
}   // namespace f4m_142861ba0

// @f4 0x142861c70
namespace f4m_142861c70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142861c70(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142861c70(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_142861c70

// @f4 0x142861cb0
namespace f4m_142861cb0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_142861cb0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_142861cb0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 56);
}
}   // namespace f4m_142861cb0

// @f4 0x142861d60
namespace f4m_142861d60 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel142861d60 {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

extern Rel142861d60* DAT_146723b90;
extern Rel142861d60* DAT_146723b98;

void FUN_142861d60()
{
    Rel142861d60* o = DAT_146723b90;
    if (o) {
        DAT_146723b90 = 0;
        if (_InterlockedDecrement(&o->refc) == 0) {
            o->Slot1();
        }
    }
    Rel142861d60* o2 = DAT_146723b98;
    if (o2) {
        DAT_146723b98 = 0;
        if (_InterlockedDecrement(&o2->refc) == 0) {
            o2->Slot1();
        }
    }
}
}   // namespace f4m_142861d60

// @f4 0x142861dc0
namespace f4m_142861dc0 {
extern void* DAT_1438c95d0;
extern void* DAT_1438c95e8;
extern unsigned char DAT_146723b90[];
extern unsigned char DAT_146723b98[];

void FUN_1427d61f0(void*, bool, void*, int, uint8_t, uint8_t);

void FUN_142861dc0()
{
    FUN_1427d61f0(DAT_1438c95d0, true, DAT_146723b90, 0, 0, 0);
    FUN_1427d61f0(DAT_1438c95e8, true, DAT_146723b98, 0, 0, 0);
}
}   // namespace f4m_142861dc0

// @f4 0x142861e20
namespace f4m_142861e20 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

extern RefCounted* DAT_146723b90;
extern RefCounted* DAT_146723b98;

void FUN_142861e20()
{
    RefCounted* first = DAT_146723b90;
    if (first != NULL)
    {
        DAT_146723b90 = NULL;
        if (_InterlockedDecrement(&first->refCount) == 0)
            first->unknown008();
    }
    RefCounted* second = DAT_146723b98;
    if (second != NULL)
    {
        DAT_146723b98 = NULL;
        if (_InterlockedDecrement(&second->refCount) == 0)
            second->unknown008();
    }
}
}   // namespace f4m_142861e20

// @f4 0x142861e80
namespace f4m_142861e80 {
extern "C" void FUN_142890c10(void* self, const char* name);
extern "C" void* DAT_143098328;
extern "C" void* DAT_143098398;
extern "C" void* DAT_146723b88;

struct BSDFPrePassShader_142861e80 {
    void* vtable;
    uint64_t unk08;
    void* vtableReload;
    uint32_t unk18;
};

extern "C" BSDFPrePassShader_142861e80* FUN_142861e80(BSDFPrePassShader_142861e80* self)
{
    FUN_142890c10(self, "DFPrepass");
    self->unk18 = 4;
    self->vtable = &DAT_143098328;
    self->vtableReload = &DAT_143098398;
    DAT_146723b88 = self;
    return self;
}
}   // namespace f4m_142861e80

// @f4 0x142861f00
namespace f4m_142861f00 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern uint32_t DAT_1438c9560;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSDFPrePassShader {
    void FUN_142861f00(uint32_t technique);
};

void FUN_142892020(BSDFPrePassShader* shader);

void BSDFPrePassShader::FUN_142861f00(uint32_t technique)
{
    if (technique & 0x1000) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.StateB0() != 0) {
            state.Dirty() |= 4;
            state.StateB0() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        uint32_t mode = DAT_1438c9560;
        if (state.BlendMode() != mode) {
            state.Dirty() |= 4;
            state.BlendMode() = mode;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    FUN_142892020(this);
}
}   // namespace f4m_142861f00
