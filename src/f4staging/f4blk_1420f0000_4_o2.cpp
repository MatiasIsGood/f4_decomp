// src/f4staging/f4blk_1420f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1420f4160
namespace f4m_1420f4160 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ApplyColorUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >* g_146577df0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ApplyColorUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_146577df0) {
        g_146577df0->~EventSource();
        g_146577df0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1420f4160

// @f4 0x1420f4210
namespace f4m_1420f4210 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1420f4210(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1420f4210

// @f4 0x1420f43c0
namespace f4m_1420f43c0 {
void FUN_1420f43c0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1420f43c0

// @f4 0x1420f4420
namespace f4m_1420f4420 {
struct Block_1420f4420 {
    uint64_t raw[0x280 / 8];
    Block_1420f4420* next;
};

struct BlockQueue_1420f4420 {
    uint64_t unk00;
    Block_1420f4420* head;
    Block_1420f4420** tailPtr;
    Block_1420f4420* tail;
    Block_1420f4420* freeList;
    uint64_t unk28;
    Block_1420f4420* cur;

    void FUN_141b138c0(Block_1420f4420* blk);
    void FUN_1420f4420(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_1420f4420::FUN_1420f4420(bool freeBlock) {
    Block_1420f4420* blk = head;
    Block_1420f4420* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_1420f4420

// @f4 0x1420f44a0
namespace f4m_1420f44a0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x280];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1420f44a0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x280) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x288);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x14;
    return slot;
}
}   // namespace f4m_1420f44a0

// @f4 0x1420f4550
namespace f4m_1420f4550 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_1420f43c0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_1420f4550(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_1420f43c0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1420f4550

// @f4 0x1420f4720
namespace f4m_1420f4720 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280_1420f4720(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1420f4720

// @f4 0x1420f4800
namespace f4m_1420f4800 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f4800(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f4800(const ObjectPtr& other)
{
    if (other.object)
        FUN_1421281b0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f4800

// @f4 0x1420f48b0
namespace f4m_1420f48b0 {
struct RenderNodeState
{
    const void* dispatch;
    uint16_t kind;
    uint16_t flags;
    float transform[3][4];
    void* parent;
    void* renderContext;
    void* changeList;
    uint64_t changeState;
    void* effects;
    uint64_t effectState;
    void* cache;
    void* mask;
    void* previous;
    void* next;
    RenderNodeState() throw();
};

struct RenderMaterial;
struct RenderMaterialPtr
{
    RenderMaterial* material;
    RenderMaterialPtr() throw() : material(0) {}
};

struct RenderNode : RenderNodeState
{
    void* geometry;
    RenderMaterialPtr material;
    RenderNode() throw();
};

extern const void* DAT_142eb44e0[];
void FUN_142061c50(RenderNodeState* node, uint16_t kind) throw();

inline RenderNodeState::RenderNodeState() throw()
{
    FUN_142061c50(this, 2);
    dispatch = DAT_142eb44e0;
}

inline RenderNode::RenderNode() throw()
{
    geometry = 0;
}

RenderNode* FUN_1420f48b0(RenderNode* storage)
{
    return new (storage) RenderNode();
}
}   // namespace f4m_1420f48b0

// @f4 0x1420f4910
namespace f4m_1420f4910 {
extern "C" void FUN_142061b30(void* self);
extern "C" void FUN_1421cca60(void* dst, void* src);
extern "C" void* DAT_142eb44e0;

struct Cls_1420f4910 {
    void* vtable;
    uint8_t unk08[0x88];
    uint8_t unk90[0x10];
};

extern "C" Cls_1420f4910* FUN_1420f4910(Cls_1420f4910* self, Cls_1420f4910* other)
{
    if (self != nullptr) {
        FUN_142061b30(self);
        self->vtable = &DAT_142eb44e0;
        FUN_1421cca60(self->unk90, other->unk90);
        return self;
    }
    return nullptr;
}
}   // namespace f4m_1420f4910

// @f4 0x1420f4980
namespace f4m_1420f4980 {
struct Object;
class Type1_0;
struct Result0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual Result0* V10(unsigned int, unsigned int);
};

struct Result0
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};

extern char DAT_142eb44e0[];
void FUN_142061c50(Result0*, unsigned int);
void FUN_142141270(Object*, Result0*);

void FUN_1420f4980(Object* apThis)
{
	Result0* r0 = apThis->p0->V10(0xa0, 0);
	if (r0)
	{
	FUN_142061c50(r0, 2);
	r0->p0 = DAT_142eb44e0;
	r0->u98 = 0;
	r0->u90 = 0;
	}
	FUN_142141270(apThis, r0);
}
}   // namespace f4m_1420f4980

// @f4 0x1420f49f0
namespace f4m_1420f49f0 {
struct MovieInstance;
struct MovieHeap;
struct MovieContext;
struct AllocationInfo;

struct MovieHeapDispatch {
    void (*heapMethods[10])();
    void* (*Allocate)(MovieHeap* heap, size_t size, const AllocationInfo* info);
};

struct MovieHeap {
    const MovieHeapDispatch* dispatch;
};

extern void FUN_1420f7e30(MovieInstance* instance);
extern void FUN_142141270(MovieContext* context, MovieInstance* instance);

struct MovieContext {
    MovieHeap* heap;

    void FUN_1420f49f0();
};

void MovieContext::FUN_1420f49f0() {
    const size_t instanceSize = 0xd0;
    MovieInstance* instance = static_cast<MovieInstance*>(
        heap->dispatch->Allocate(heap, instanceSize, 0));
    if (instance) {
        FUN_1420f7e30(instance);
    }
    return FUN_142141270(this, instance);
}
}   // namespace f4m_1420f49f0

// @f4 0x1420f4e70
namespace f4m_1420f4e70 {
namespace Scaleform {
namespace GFx {
// Orders interactive objects for tab focus.  src: modding community (Buffout 4 PDB)
struct AutoTabSortFunctor {
    bool reverse;  // src: reasoned (one byte passed by value)
};
}

// ArrayDH<Ptr<GFx::InteractiveObject>,327,ArrayDefaultPolicy>: a Scaleform array.  src: modding community (Buffout 4
// PDB, name); layout src: Scaleform (ArrayDataBase: data, size)
struct InteractiveObjectArray {
    void* data;
    size_t size;
};

namespace Alg {
// QuickSortSliced  src: modding community (Buffout 4 PDB)
void FUN_1420f4eb0(InteractiveObjectArray& arr, size_t start, size_t end, GFx::AutoTabSortFunctor less);

// Sorts the whole array.  src: Scaleform (Alg::QuickSort)
void QuickSort(InteractiveObjectArray& arr, GFx::AutoTabSortFunctor less)
{
    FUN_1420f4eb0(arr, 0, arr.size, less);
}
}
}
}   // namespace f4m_1420f4e70

// @f4 0x1420f4e90
namespace f4m_1420f4e90 {
namespace Scaleform {
namespace GFx {
// Orders interactive objects for tab focus.  src: modding community (Buffout 4 PDB)
struct TabIndexSortFunctor {
    bool reverse;  // src: reasoned (one byte passed by value)
};
}

// ArrayDH<Ptr<GFx::InteractiveObject>,327,ArrayDefaultPolicy>: a Scaleform array.  src: modding community (Buffout 4
// PDB, name); layout src: Scaleform (ArrayDataBase: data, size)
struct InteractiveObjectArray {
    void* data;
    size_t size;
};

namespace Alg {
// QuickSortSliced  src: modding community (Buffout 4 PDB)
void FUN_1420f5380(InteractiveObjectArray& arr, size_t start, size_t end, GFx::TabIndexSortFunctor less);

// Sorts the whole array.  src: Scaleform (Alg::QuickSort)
void QuickSort(InteractiveObjectArray& arr, GFx::TabIndexSortFunctor less)
{
    FUN_1420f5380(arr, 0, arr.size, less);
}
}
}
}   // namespace f4m_1420f4e90
