// src/f4staging/f4blk_1410b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1410bf000
namespace f4m_1410bf000 {
struct TargetState_1410bf000
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	int m_unk68;
	int m_changedA;  // 6C
	int m_changedB;  // 70
};

struct TargetHub_1410bf000
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	TargetState_1410bf000* m_state;  // 68
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;

	void* m_unk000;
	void* m_unk008;
	void* m_unk010;
	void* m_unk018;
	void* m_unk020;
	void* m_unk028;
	void* m_unk030;
	void* m_unk038;
	void* m_unk040;
	void* m_unk048;
	void* m_unk050;
	void* m_unk058;
	void* m_unk060;
	void* m_unk068;
	void* m_unk070;
	void* m_unk078;
	void* m_unk080;
	void* m_unk088;
	void* m_unk090;
	void* m_unk098;
	void* m_unk0A0;
	void* m_unk0A8;
	void* m_unk0B0;
	void* m_unk0B8;
	void* m_unk0C0;
	void* m_unk0C8;
	void* m_unk0D0;
	void* m_unk0D8;
	void* m_unk0E0;
	void* m_unk0E8;
	void* m_unk0F0;
	void* m_unk0F8;
	void* m_unk100;
	void* m_unk108;
	void* m_unk110;
	void* m_unk118;
	void* m_unk120;
	void* m_unk128;
	void* m_unk130;
	void* m_unk138;
	void* m_unk140;
	int m_unk148;
	int m_mode;  // 14C
	void* m_unk150;
	TargetHub_1410bf000* m_hub;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorAccessors
{
};

class CombatBehavior : public CombatBehaviorAccessors
{
protected:
	bool CheckTargetChanged();
};

// src: PC_PDB_2019 0x1410bf000
bool CombatBehavior::CheckTargetChanged()
{
	if (DAT_146a8c8f0->m_mode == 1 && !DAT_146a8c8f0->GetInitialUpdate()) {
		TargetState_1410bf000* state = DAT_146a8c8f0->m_hub->m_state;
		return state->m_changedA != state->m_changedB ? true : false;
	}
	return false;
}
}   // namespace f4m_1410bf000

// @f4 0x1410bf070
namespace f4m_1410bf070 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_1410bfc60(int64_t a1,uint64_t a2);
uint64_t * FUN_1410c7710(uint64_t *a1,int64_t a2,uint64_t a3);
void FUN_1410c7c80(int64_t a1,uint64_t a2);
uint64_t FUN_141b0efd0(uint64_t, int, int, int);
void FUN_141b0f450(uint64_t, uint64_t);

int64_t FUN_1410bf070(uint64_t a1,uint32_t a2,char a3)
{
  int64_t l1;
  int64_t l2;
  
  l2 = *(int64_t *)(int64_t *) ((int64_t)&DAT_146a8c8f0);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(&DAT_1438cc980),(uint64_t)(&DAT_1438cce00));
  }
  l1 = FUN_141b0efd0((uint64_t)(&DAT_1438cc980),0x198,0,0);
  if (l1 != 0) {
    l2 = (int64_t)(FUN_1410c7710((uint64_t *)(l1),*(uint64_t *)(l2 + 0x158),l2));
  } else {
    l2 = 0;
  }
  l1 = *(int64_t *)(*(int64_t *)(int64_t *) ((int64_t)&DAT_146a8c8f0) + 0x138);
  *(uint32_t *)(l2 + 0x148) = 0;
  FUN_1410c7c80(l2,*(uint64_t *)(*(int64_t *)(l1 + 0x18) + (uint64_t)a2 * 8));
  *(int64_t *)(l2 + 0x140) = l1;
  if (a3 != '\0') {
    FUN_1410bfc60(*(uint64_t *)(l2 + 0x158),l2);
  }
  return l2;
}
}   // namespace f4m_1410bf070

// @f4 0x1410bf170
namespace f4m_1410bf170 {
extern __declspec(thread) int64_t DAT_146a8c8f0;
void FUN_1410c7c80(uint64_t, uint64_t);
void FUN_1410bfc60(uint64_t, uint64_t);

void FUN_1410bf170(uint64_t argument1,int64_t argument2,uint32_t argument3,char argument4)

{
  int64_t value1;
  value1 = *(int64_t *)
           (DAT_146a8c8f0 + 0x138);
  *(uint32_t *)(argument2 + 0x148) = 0;
  FUN_1410c7c80((uint64_t)(argument2),(uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x18) + (uint64_t)argument3 * 8)))
  ;
  *(int64_t *)(argument2 + 0x140) = value1;
  if (argument4 != '\0') {
    FUN_1410bfc60((uint64_t)(*(uint64_t *)(argument2 + 0x158)),(uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1410bf170

// @f4 0x1410bf200
namespace f4m_1410bf200 {
struct Self1410bf200 {
    void* f00; void* f08; void* f10; void* f18;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x20 is non-zero
bool FUN_1410bf200(Self1410bf200* self)
{
    return self->value > 0;
}
}   // namespace f4m_1410bf200

// @f4 0x1410bf210
namespace f4m_1410bf210 {
// FUN_1410bf210: true if the dword at 0x20 of self equals 1.
// src: reasoned â€” cmp immediate + sete bool test (Q4).
bool FUN_1410bf210(void* self) { return *(int*)((char*)self + 0x20) == 1; }
}   // namespace f4m_1410bf210

// @f4 0x1410bf220
namespace f4m_1410bf220 {
// src: reasoned - negated dword field test at 0x20
bool FUN_1410bf220(void* self)
{
    return !(*(int*)((char*)self + 0x20));
}
}   // namespace f4m_1410bf220

// @f4 0x1410bf230
namespace f4m_1410bf230 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410bf230(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410bf230

// @f4 0x1410bf240
namespace f4m_1410bf240 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410bf240(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bf240

// @f4 0x1410bf2c0
namespace f4m_1410bf2c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410bf2c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bf2c0

// @f4 0x1410bf350
namespace f4m_1410bf350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410bf350(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410bf350

// @f4 0x1410bf370
namespace f4m_1410bf370 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410bf370(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410bf370

// @f4 0x1410bf3c0
namespace f4m_1410bf3c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410bf3c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410bf3c0

// @f4 0x1410bf410
namespace f4m_1410bf410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410bf410(ManagedObject* const& object)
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
}   // namespace f4m_1410bf410

// @f4 0x1410bf510
namespace f4m_1410bf510 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410bf510(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bf510

// @f4 0x1410bf560
namespace f4m_1410bf560 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410bf560 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410bf560 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410bf560* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1410bf560* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410bf560(void* context, Entry1410bf560** item)
{
    EntryManager1410bf560* manager = DAT_1458cd0a0;
    Entry1410bf560* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410bf560

// @f4 0x1410bf5b0
namespace f4m_1410bf5b0 {
extern unsigned char DAT_1437cd2b4;     // scatter-table end sentinel (deadbeef)

// Stand-ins for the out-of-line constructors (FUN_141b10fd0, FUN_141b10d00).
struct Alloc_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    Alloc_FUN_141b10fd0();
};

struct ArrayBase_FUN_141b10d00 : BSTArrayBase
{
    ArrayBase_FUN_141b10d00();
    bool InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
};

bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

inline bool ArrayBase_FUN_141b10d00::InitialReserve(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize)
{
    return FUN_141b10d50(this, allocator, capacity, itemSize);
}

class CombatBehaviorThread;
class CombatController;

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> : public Alloc_FUN_141b10fd0, public ArrayBase_FUN_141b10d00
{
public:
    BSTArray()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        InitialReserve(functor, 0x20, 8);
    }
};

struct ScatterTable
{
    ScatterTable() : uiCount(0), uiMask(0), uiFreeIdx(0), pSentinel(&DAT_1437cd2b4), pEntries(0) {}

    uint32_t pad00[2];
    uint32_t uiFree;        // 0x08
    uint32_t uiCount;       // 0x0c
    uint32_t uiMask;        // 0x10
    uint32_t uiFreeIdx;     // 0x14
    unsigned char* pSentinel;   // 0x18
    void* pAllocator;       // 0x20
    void* pEntries;         // 0x28
};

class CombatBehaviorController
{
public:
    CombatBehaviorController(CombatController* apCombatController);

    ScatterTable ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: PC_PDB_2019 0x1410bf5b0
CombatBehaviorController::CombatBehaviorController(CombatController* apCombatController)
    : pDefaultThread(0), pCombatController(apCombatController), uiNextThreadID(0)
{
}
}   // namespace f4m_1410bf5b0

// @f4 0x1410bf690
namespace f4m_1410bf690 {
// Destructor of a combat-area record (class name unknown): clears it (FUN_1410bfa50), then destroys its two
// BSTArrays and the member at +8.

void FUN_141b10fc0(BSTArrayBase* base) throw();                 // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();   // ~BSTArrayHeapAllocator

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (layout from BSTArray.h)
struct HeapArray1410bf690
{
    ~HeapArray1410bf690() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Member1410bf690;
void FUN_1410c2010(Member1410bf690* member) throw();

struct Member1410bf690
{
    ~Member1410bf690() { FUN_1410c2010(this); }

    char unk00[0x28];
};

struct Record1410bf690
{
    ~Record1410bf690();
    void FUN_1410bfa50() throw();   // clear

    void* unk00;                 // 00
    Member1410bf690 member;      // 08
    HeapArray1410bf690 first;    // 30
    HeapArray1410bf690 second;   // 48
};

Record1410bf690::~Record1410bf690()
{
    FUN_1410bfa50();
}
}   // namespace f4m_1410bf690

// @f4 0x1410bf710
namespace f4m_1410bf710 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int* initState);

static inline void* HeapAlloc(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ChildNode;
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PointerArray children;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    ChildNode* node;
};

void FUN_1410bfa50(Owner* self);
ChildNode* FUN_1410c7710(ChildNode* mem, Owner* owner, uint32_t flag);
void FUN_1410c7c80(ChildNode* node, void* arg);

void FUN_1410bf710(Owner* self, void* arg)
{
    FUN_1410bfa50(self);
    ChildNode* node = (ChildNode*)HeapAlloc(0x198);
    if (node)
        node = FUN_1410c7710(node, self, 0);
    self->node = node;
    FUN_1410c7c80(node, arg);
    PointerArray* arr = &self->children;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        ChildNode** slot = (ChildNode**)arr->data + index;
        if (slot)
            *slot = self->node;
    }
}
}   // namespace f4m_1410bf710

// @f4 0x1410bf7e0
namespace f4m_1410bf7e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1410bf7e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A heap-allocated array of pointers.
template <class T>
class PointerArray_1410bf7e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t push_back(const T& value)
    {
        Unknown1410bf7e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }

    T pop_back()
    {
        uint32_t index = size - 1;
        T value = static_cast<T*>(data)[index];
        size = index;
        return value;
    }

    uint32_t find(T value) const
    {
        uint32_t found = 0xFFFFFFFF;
        uint32_t count = size;
        for (int32_t i = 0; static_cast<uint32_t>(i) < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(data)[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void remove(T value)
    {
        {
            uint32_t index = find(value);
            if (index != 0xFFFFFFFF) {
                if (size == 1) {
                    if (data) {
                        size = 0;
                    }
                } else {
                    MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
                    --size;
                }
            }
        }
    }

};

struct Task_1410bf7e0 {
    bool FUN_1410c7930();
    bool FUN_1410c79f0();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    void* owner;
    void* data;
};

// The task currently run by this thread.
extern __declspec(thread) Task_1410bf7e0* DAT_146a8c8f0;

struct TaskList_1410bf7e0 {
    void FUN_1410bf7e0();
    void FUN_1410bf710(void* data);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PointerArray_1410bf7e0<Task_1410bf7e0*> pending;
    PointerArray_1410bf7e0<Task_1410bf7e0*> queue;
    Task_1410bf7e0* last;
};

void TaskList_1410bf7e0::FUN_1410bf7e0()
{
    for (int32_t i = pending.size - 1; i >= 0; --i) {
        Task_1410bf7e0** items = static_cast<Task_1410bf7e0**>(pending.data);
        queue.push_back(items[i]);
    }
    while (queue.size) {
        Task_1410bf7e0* task = queue.pop_back();
        if (task->FUN_1410c7930()) {
            Task_1410bf7e0* saved = DAT_146a8c8f0;
            DAT_146a8c8f0 = task;
            while (!task->FUN_1410c79f0()) {
            }
            if (!task->owner) {
                pending.remove(task);
            }
            DAT_146a8c8f0 = saved;
        }
    }
    if (last && !last->owner && last->data) {
        FUN_1410bf710(last->data);
    }
}
}   // namespace f4m_1410bf7e0

// @f4 0x1410bf9c0
namespace f4m_1410bf9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    void* m138; // +0x138
};

extern __declspec(thread) void* DAT_146a8c8f0;
void FUN_1410c0000(void*, void*);
unsigned char FUN_1410c7930(void*, void*);
unsigned char FUN_1410c79f0(void*);

void FUN_1410bf9c0(void* apArg1, Object* apArg2)
{
    if ((FUN_1410c7930(apArg2, apArg2)) != 0)
    {
        void* value = DAT_146a8c8f0;
        DAT_146a8c8f0 = apArg2;
        do
        {
        } while (FUN_1410c79f0(apArg2) == 0);
        if (apArg2->m138 == 0)
        {
            FUN_1410c0000(apArg1, apArg2);
        }
        DAT_146a8c8f0 = value;
    }
}
}   // namespace f4m_1410bf9c0

// @f4 0x1410bfa50
namespace f4m_1410bfa50 {
class CombatBehaviorController;
class CombatBehaviorThread;
class MemoryManager;
class CombatBehaviorController {
public:
    void Abort();
    void RemoveThread(CombatBehaviorThread *);
};
class CombatBehaviorThread {
public:
    bool StartUpdate();
    bool Update();
    void Abort();
};
class MemoryManager {
    friend class CombatBehaviorController;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint64_t DAT_146a8c8f0;

uint32_t FUN_1410c2370(uint8_t *, uint8_t * *);
void FUN_1410c7810(uint8_t *);

// src: PC_PDB_2019 0x1410bfa50
void CombatBehaviorController::Abort()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint64_t v2;
    bool v3;

    if (*(int64_t *)(self + 0x60) != 0) {
        if (*(int64_t *)(*(int64_t *)(self + 0x60) + 0x138) != 0) {
            FUN_1410c2370((uint8_t *)(self + 0x48),(uint8_t **)(self + 0x60));
            ((CombatBehaviorThread *)(*(uint8_t **)(self + 0x60)))->Abort();
            while (*(int *)(self + 0x58) != 0) {
                v1 = *(uint8_t **)(*(int64_t *)(self + 0x48) + (uint64_t)(*(int *)(self + 0x58) - 1U) * 8);
                *(uint32_t *)(self + 0x58) = *(int *)(self + 0x58) - 1U;
                v3 = ((CombatBehaviorThread *)(v1))->StartUpdate();
                if (v3) {
                    v2 = DAT_146a8c8f0;
                    DAT_146a8c8f0 = (uint64_t)(v1);
                    do {
                        v3 = ((CombatBehaviorThread *)(v1))->Update();
                    } while (!v3);
                    if (*(int64_t *)(v1 + 0x138) == 0) {
                        ((CombatBehaviorController *)(self))->RemoveThread((CombatBehaviorThread *)(v1));
                    }
                    DAT_146a8c8f0 = v2;
                }
            }
        }
        v1 = *(uint8_t **)(self + 0x60);
        if (v1 != (uint8_t *)0x0) {
            FUN_1410c7810(v1);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x60) = 0;
    }
    return;
}
}   // namespace f4m_1410bfa50

// @f4 0x1410bfbb0
namespace f4m_1410bfbb0 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray_1410bfbb0 : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Item_1410bfbb0 {
    char pad[1];
};

struct Owner_1410bfbb0 {
    char pad00[0x60];
    void* source;               // 0x60

    void FUN_1410bfbb0(void* key);
};

void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_1410c0a50(Owner_1410bfbb0* owner, void* source, void* key, ScrapPtrArray_1410bfbb0* out) throw();
void FUN_1410c7e40(void* item) throw();

void Owner_1410bfbb0::FUN_1410bfbb0(void* key)
{
    if (source)
    {
        ScrapPtrArray_1410bfbb0 found;
        found.heap = 0;
        found.data = 0;
        found.capacity = 0;
        FUN_141b10d00(&found.entries);
        FUN_1410c0a50(this, source, key, &found);
        for (uint32_t i = 0; i < found.entries.size; ++i)
            FUN_1410c7e40(found.data[i]);
        if (found.data)
        {
            found.Deallocate();
            found.entries.size = 0;
        }
        FUN_141b10fc0(&found.entries);
    }
}
}   // namespace f4m_1410bfbb0

// @f4 0x1410bfc60
namespace f4m_1410bfc60 {
class BSFixedString;
class CombatBehaviorResource;
class CombatController;
class CombatBehaviorThread;

// src: PC_PDB_2019 0x1410bfc60
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 class name and size, reasoned field names for the scatter table.
template <class Key, class Value, class Traits>
class BSTHashMap {
    struct Entry;

    void* allocatorContext;
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    void* allocationContext;
    Entry* entries;
};

// src: PC_PDB_2019 0x1410bfc60
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name, constructs one element in a reserved slot.
    void ConstructItem(uint32_t index, const T& value)
    {
        new (static_cast<T*>(data) + index) T(value);
    }
};

// src: PC_PDB_2019 0x1410bfc60
class CombatBehaviorController {
public:
    void AddThread(CombatBehaviorThread* apThread);
    void QueueThread(CombatBehaviorThread* apThread);

private:
    BSTHashMap<BSFixedString, CombatBehaviorResource*, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
    uint32_t uiNextThreadID;
};

// src: reasoned name for the thread-local pointer to the currently executing behavior thread.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410bfc60
void CombatBehaviorController::AddThread(CombatBehaviorThread* apThread)
{
    CombatBehaviorThread* const& currentThread = DAT_146a8c8f0;
    uint32_t currentIndex = UINT32_MAX;
    if (DAT_146a8c8f0) {
        for (uint32_t i = 0; i < ThreadArray.size && currentIndex == UINT32_MAX; ++i) {
            if (static_cast<CombatBehaviorThread**>(ThreadArray.data)[i] == currentThread) {
                currentIndex = i;
            }
        }
    }

    const uint32_t lastIndex = ThreadArray.size - 1;
    // Q14: Read the capacity and buffer before calculating the insertion index.
    BSTArray<CombatBehaviorThread*>& threads = ThreadArray;
    const uint32_t capacity = threads.capacity;
    void* const items = ThreadArray.data;
    const uint32_t insertAfter = currentIndex < lastIndex ? currentIndex : lastIndex;
    const size_t index = insertAfter + 1;
    const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&threads);
    if (threads.InsertUninitialized(allocator, items, capacity, static_cast<uint32_t>(index), sizeof(apThread))) {
        threads.ConstructItem(static_cast<uint32_t>(index), apThread);
    }

    if (DAT_146a8c8f0) {
        QueueThread(apThread);
    }
}
}   // namespace f4m_1410bfc60

// @f4 0x1410bff20
namespace f4m_1410bff20 {
extern unsigned char DAT_142c4a948[];
extern __declspec(thread) void* DAT_146a8c8f0;

struct ThreadStack {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatBehaviorController {
    char pad0[0x48];
    ThreadStack currentThreadStack;
};

void FUN_1410c2f30(ThreadStack* stack, uint32_t index, uint32_t count);
uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

void FUN_1410bff20(CombatBehaviorController* self, void* thread)
{
    if (DAT_146a8c8f0 != 0) {
        ThreadStack* stack = &self->currentThreadStack;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < stack->base.size && index == 0xffffffff; ++i) {
            if (*(void**)((uint8_t*)stack->allocator.data + (size_t)i * 8) == thread)
                index = i;
        }
        if (index != 0xffffffff) {
            FUN_1410c2f30(stack, index, 1);
        }
        uint32_t capacity = stack->allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&stack->allocator);
        uint32_t result = FUN_141b10d80(&stack->base, functor, capacity, 8);
        if (result != 0xffffffff) {
            void** slot = (void**)((uint8_t*)stack->allocator.data + (size_t)result * 8);
            if (slot)
                *slot = thread;
        }
    }
}
}   // namespace f4m_1410bff20
