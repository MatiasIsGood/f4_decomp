// src/f4staging/f4blk_141b50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141b50000
namespace f4m_141b50000 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_141b4fe90(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_141b50000(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_141b4fe90(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_141b50000

// @f4 0x141b50090
namespace f4m_141b50090 {
// Removes count items from index on in an array of pointers without keeping the order: the gap is filled from
// the end of the array.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    void FUN_141b50090(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void ItemArray::FUN_141b50090(uint32_t index, uint32_t count)
{
    uint32_t after = items.size - index - count;
    uint32_t moved = after < count ? after : count;
    items.MoveItems(allocator.data, index, items.size - moved, moved, sizeof(Item*));
    items.size -= count;
}
}   // namespace f4m_141b50090

// @f4 0x141b500f0
namespace f4m_141b500f0 {
extern "C" void FUN_141b4fda0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void FUN_141b500f0(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        FUN_141b4fda0(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_141b500f0

// @f4 0x141b50170
namespace f4m_141b50170 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct PointerArray_141b50170
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    void FUN_141b50170(uint32_t index);
};

// Frees the element's memory and removes it from the array, keeping the order.
void PointerArray_141b50170::FUN_141b50170(uint32_t index)
{
    void* memory = data[index];
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    uint32_t size = base.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;
    base.MoveItems(data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace f4m_141b50170

// @f4 0x141b50290
namespace f4m_141b50290 {
// The object allocated and registered here.  src: reasoned name
struct Object {
    char pad00[0xc8];
    uint32_t fieldc8;   // +0xc8
};

extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* manager, int32_t* state);
extern "C" Object* FUN_141b52050(Object* object, void* a2, bool a3, int32_t a4,
                                 uint32_t a5, uint32_t a6, uint64_t a8, bool a9);
extern "C" void FUN_141b53750(Object** out);

// Allocates and constructs the object, applies the flag and registers it.
// src: reasoned name
Object** FUN_141b50290(Object** out, void* a2, bool a3, int32_t a4,
                       uint32_t a5, uint32_t a6, bool a7, uint64_t a8, bool a9)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Object* object = (Object*)((MemoryManager*)DAT_1438cc980)->Allocate(0xd0, 0, false);
    if (object != NULL)
        object = FUN_141b52050(object, a2, a3, a4, a5, a6, a8, a9);

    *out = object;

    if (a7)
        object->fieldc8 |= 0x10;
    else
        object->fieldc8 &= ~0x10;

    FUN_141b53750(out);
    return out;
}
}   // namespace f4m_141b50290

// @f4 0x141b50370
namespace f4m_141b50370 {
extern "C" void FUN_141b52ef0(void* self);
extern "C" void FUN_141b52540(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b50370 {
    void* head;
};

extern "C" void FUN_141b50370(Cls_141b50370* self)
{
    FUN_141b52ef0(self);
    void* node = self->head;
    if (node != nullptr) {
        FUN_141b52540(node);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_141b50370

// @f4 0x141b50480
namespace f4m_141b50480 {
void FUN_141b50b40(void*);

void FUN_141b50480(void* apArg1)
{
    FUN_141b50b40(*(void**)apArg1);
}
}   // namespace f4m_141b50480

// @f4 0x141b50490
namespace f4m_141b50490 {
// src: reasoned layout of the shared state
struct State_141b50490 {
    char unk00[0xc4];
    unsigned int count;  // c4
    char unkc8[4];
    unsigned char mode;  // cc
};

struct Handle_141b50490 {
    State_141b50490* state;  // 00
};

// src: reasoned; sets the mode and the count (capped at 32). Name unknown.
void FUN_141b50490(const Handle_141b50490* handle, unsigned char mode, unsigned int count)
{
    State_141b50490* state = handle->state;
    state->mode = mode;
    state->count = count < 0x20 ? count : 0x20;
}
}   // namespace f4m_141b50490

// @f4 0x141b504c0
namespace f4m_141b504c0 {
// src: reasoned layout of the shared state
struct State_141b504c0 {
    char unk00[0xc4];
    unsigned int count;  // c4
};

struct Handle_141b504c0 {
    State_141b504c0* state;  // 00
};

// src: reasoned; 1 when the count is zero. Name unknown.
int FUN_141b504c0(const Handle_141b504c0* handle)
{
    return handle->state->count == 0;
}
}   // namespace f4m_141b504c0

// @f4 0x141b504e0
namespace f4m_141b504e0 {
// A base object whose value field sits at 0x10.
struct Base
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int value;
};

// An owner that holds the base object by pointer.
struct Owner
{
    Base* base;
};

// src: reasoned name (single-pointer field read).
int FUN_141b504e0(Owner* self)
{
    return self->base->value;
}
}   // namespace f4m_141b504e0

// @f4 0x141b504f0
namespace f4m_141b504f0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xc4];
	unsigned int uc4;
};



unsigned int FUN_141b504f0(Object* apThis)
{

	return apThis->p0->uc4;
}
}   // namespace f4m_141b504f0

// @f4 0x141b50500
namespace f4m_141b50500 {
struct FUN_141b50500_Object;
void FUN_141b50cc0(FUN_141b50500_Object* a, FUN_141b50500_Object* b);

// Reasoned: a reference; calls FUN_141b50cc0 with its object and the other reference's object (or NULL).
struct FUN_141b50500_Ref
{
    FUN_141b50500_Object* object;
    void FUN_141b50500(const FUN_141b50500_Ref* other) const;
};

void FUN_141b50500_Ref::FUN_141b50500(const FUN_141b50500_Ref* other) const
{
    FUN_141b50cc0(object, other ? other->object : NULL);
}
}   // namespace f4m_141b50500

// @f4 0x141b50520
namespace f4m_141b50520 {
void FUN_141b50dc0(void* apObject);

void FUN_141b50520(void** apThis)
{
	if (*apThis)
		FUN_141b50dc0(*apThis);
}
}   // namespace f4m_141b50520

// @f4 0x141b50540
namespace f4m_141b50540 {
bool FUN_141b54110(void* state);

struct Handle_141b50540 {
    void* state;  // 00
};

// src: reasoned; FUN_141b54110 on the state, or true without one. Name unknown.
bool FUN_141b50540(const Handle_141b50540* handle)
{
    void* state = handle->state;
    if (state) {
        return FUN_141b54110(state);
    }
    return true;
}
}   // namespace f4m_141b50540

// @f4 0x141b50560
namespace f4m_141b50560 {
void FUN_141b53ab0(void* apObject);

void FUN_141b50560(void** apThis)
{
	if (*apThis)
		FUN_141b53ab0(*apThis);
}
}   // namespace f4m_141b50560

// @f4 0x141b50580
namespace f4m_141b50580 {
struct Object
{
    uint8_t unknown000[0xC8];
    uint32_t flags;
};

struct Wrapper
{
    Object* object;
};

bool FUN_141b50580(const Wrapper* wrapper)
{
    Object* object = wrapper->object;
    uint32_t flags = object->flags;
    flags >>= 1;
    return (uint8_t)~flags & 1;
}
}   // namespace f4m_141b50580

// @f4 0x141b505a0
namespace f4m_141b505a0 {
extern "C" void FUN_141b41d40(void* self, void* name);
extern "C" void FUN_142936bcc(void* self);
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b57d10;

extern "C" void* FUN_141b505a0(void* self)
{
    void* p = *reinterpret_cast<void**>(self);
    if (p != nullptr) {
        return reinterpret_cast<uint8_t*>(p) + 0x60;
    }
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_141b505a0

// @f4 0x141b50630
namespace f4m_141b50630 {
struct Worker;
void FUN_141b50dc0(Worker* worker);

struct WorkerSlot {
    Worker* worker;
};

struct WorkerList {
    struct iterator {
        explicit iterator(WorkerSlot** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        WorkerSlot* operator*() const { return *current; }
        WorkerSlot** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    WorkerSlot** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern WorkerList DAT_145be80b0;

// Wakes every registered worker.
void FUN_141b50630() {
    for (WorkerList::iterator it = DAT_145be80b0.begin(), last = DAT_145be80b0.end(); it != last; ++it) {
        if ((*it)->worker) {
            FUN_141b50dc0((*it)->worker);
        }
    }
}
}   // namespace f4m_141b50630

// @f4 0x141b50690
namespace f4m_141b50690 {
// FUN_141b50690: starts the job system with a_threadCount workers (clamped to 1..32 and to the
// number of available processors), recording the processor information globally first.

struct ProcessorInfo
{
    ProcessorInfo() {}

    uint32_t value00;
    uint32_t value04;
    uint32_t processorCount;
    unsigned char pad0c[0x34];
};

ProcessorInfo FUN_141b50830();

extern uint32_t DAT_145be8090;
extern uint32_t DAT_145be8094;
extern uint32_t DAT_145be8098;

struct JobSystem
{
    void FUN_141b50690(uint32_t a_arg, uint32_t a_threadCount);
    void FUN_141b53120(uint32_t a_arg, uint32_t a_threadCount);
};

void JobSystem::FUN_141b50690(uint32_t a_arg, uint32_t a_threadCount)
{
    uint32_t threads = a_threadCount;
    if (a_threadCount - 1 > 0x1f) {
        threads = 0x20;
    }
    uint32_t workers;
    {
        ProcessorInfo info = FUN_141b50830();
        DAT_145be8094 = info.value04;
        DAT_145be8090 = info.processorCount;
        DAT_145be8098 = info.value00;
        workers = threads < info.processorCount ? threads : info.processorCount;
    }
    FUN_141b53120(a_arg, workers);
}
}   // namespace f4m_141b50690

// @f4 0x141b50710
namespace f4m_141b50710 {
void FUN_141b53db0();

void FUN_141b50710(void)
{
    FUN_141b53db0();
    return;
}
}   // namespace f4m_141b50710

// @f4 0x141b50720
namespace f4m_141b50720 {
extern void* DAT_145be80a0;

void FUN_141b50720(void* rcx)
{
    DAT_145be80a0 = rcx;
}
}   // namespace f4m_141b50720

// @f4 0x141b50730
namespace f4m_141b50730 {
extern void* DAT_145be80a8;

void FUN_141b50730(void* rcx)
{
    DAT_145be80a8 = rcx;
}
}   // namespace f4m_141b50730

// @f4 0x141b50740
namespace f4m_141b50740 {
// mov eax, dword ptr [rip -> DAT_145be808c]. // src: reasoned name

extern "C" { extern int DAT_145be808c; }

int FUN_141b50740(void)
{
    return DAT_145be808c;
}
}   // namespace f4m_141b50740

// @f4 0x141b50750
namespace f4m_141b50750 {
// src: reasoned; a 0xa78-byte slot
struct Slot_141b50750 {
    char data[0xa78];
};

extern unsigned int DAT_145be808c;
extern Slot_141b50750 DAT_145be80d0[];

// src: reasoned; the global slot for the index, or null past the count. Name unknown.
Slot_141b50750* FUN_141b50750(unsigned int index)
{
    if (index < DAT_145be808c) {
        return &DAT_145be80d0[index];
    }
    return 0;
}
}   // namespace f4m_141b50750

// @f4 0x141b50780
namespace f4m_141b50780 {
// mov byte ptr [rip -> DAT_143846b74], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_143846b74; }

void FUN_141b50780(char v)
{
    DAT_143846b74 = v;
}
}   // namespace f4m_141b50780

// @f4 0x141b50790
namespace f4m_141b50790 {
namespace BSJobs
{
    unsigned int CountSetBits(unsigned __int64 bitMask);
}

// src: PC_PDB_2019 0x141b50790
unsigned int BSJobs::CountSetBits(unsigned __int64 bitMask)
{
    unsigned int count = 0;
    unsigned __int64 mask = 0x8000000000000000ULL;
    for (int i = 0; i < 64; ++i)
    {
        count += ((bitMask & mask) != 0);
        mask >>= 1;
    }
    return count;
}
}   // namespace f4m_141b50790

// @f4 0x141b50a40
namespace f4m_141b50a40 {
struct Localm48;
struct Arg1;
struct Object;
struct Arg2;

struct Localm48
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x34];
};

struct Arg1
{
	unsigned int u0;
};

struct Object
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

void FUN_141b50830(void*);

void FUN_141b50a40(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	Localm48 kLocalm48;
	FUN_141b50830(&kLocalm48);
	apArg1->u0 = kLocalm48.u4;
	apThis->u0 = kLocalm48.u8;
	unsigned int v0 = kLocalm48.u0;
	apArg2->u0 = v0;
}
}   // namespace f4m_141b50a40

// @f4 0x141b50cc0
namespace f4m_141b50cc0 {
struct JobListLocal;

struct ThreadJobListState
{
    void* p0;
    int v8;
    int vc;
    int v10;
    int v14;
    unsigned char v18;
    unsigned char v19;
};

struct JobListLocal
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x7c];
    int64_t m90;
    uint8_t pad98[0x8];
    int ma0;
    char pada4[0x4];
    void* ma8;
    void* mb0;
    uint8_t padb8[0x8];
    unsigned int mc0;
    unsigned int mc4;
    unsigned int mc8;
};

void FUN_141b51030(JobListLocal*);
void FUN_141b50e60(JobListLocal*, unsigned int, ThreadJobListState&, bool);
void FUN_141b53470(JobListLocal*);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

void FUN_141b50cc0(JobListLocal* self, JobListLocal* apWaitForJobList, bool abSingleThreaded)
{
    self->m90 = 0;
    unsigned int& usedThreads = self->mc4;
    bool empty = (usedThreads == 0);
    abSingleThreaded = abSingleThreaded | empty;
    self->mc8 &= 0xfffffffd;

    if (self->m10 != 0)
    {
        FUN_141b51030(self);
        if (apWaitForJobList != 0)
        {
            unsigned int c = apWaitForJobList->mc0;
            self->ma8 = (void*)((uint8_t*)apWaitForJobList + ((uint64_t)c + 0xe) * 8);
        }
        else
        {
            self->ma8 = 0;
        }
        unsigned int idx = (self->mc0 + 1) & 3;
        self->mc0 = idx;
        *((__int64*)((uint8_t*)self + 0x70) + idx) = 1;

        if (abSingleThreaded)
        {
            ThreadJobListState state;
            state.p0 = 0;
            *(__int64*)&state.vc = 0;
            state.v8 = self->ma0;
            state.v14 = 0;
            state.v18 = abSingleThreaded;
            state.v19 = 0;
            FUN_141b50e60(self, 0, state, false);
        }
        else
        {
            FUN_141b53470(self);
        }
    }
    else
    {
        void* eventFlag = self->mb0;
        if (eventFlag != 0)
        {
            SetEvent(*((void**)eventFlag));
        }
    }
}
}   // namespace f4m_141b50cc0

// @f4 0x141b50dc0
namespace f4m_141b50dc0 {
namespace BSJobs
{
	class JobListLocal  // src: RTTI
	{
	public:
		void Reset();
		void FUN_141b50dc0();

		bool IsFinished() const { return ((flags >> 1) & 1) != 0; }

		uint8_t  unk00[0x10];
		uint32_t jobCount;    // 10
		uint32_t pad14;       // 14
		int64_t* slots;       // 18
		uint8_t  unk20[8];
		uint32_t slotCount;   // 28
		uint8_t  unk2C[0x3C];
		HANDLE   doneEvent;   // 68
		uint8_t  unk70[0x28];
		int64_t  pending;     // 98
		int64_t  waiters;     // A0
		uint8_t  unkA8[0x20];
		uint32_t flags;       // C8
	};
}

void BSJobs::JobListLocal::FUN_141b50dc0()
{
	if (jobCount > 0) {
		if (IsFinished() || slotCount == 0)
			return;
		while (*(slotCount == 0 ? 0 : &slots[slotCount - 1]) > 0)
			SwitchToThread();
		_InterlockedIncrement64(&waiters);
		while (pending > 0)
			WaitForSingleObjectEx(doneEvent, INFINITE, FALSE);
		Reset();
	}
	flags |= 2;
}
}   // namespace f4m_141b50dc0
