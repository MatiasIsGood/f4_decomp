// src/f4staging/f4blk_140640000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406440d0
namespace f4m_1406440d0 {
extern const void* const DAT_142cbbb98[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142cbbb98, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x4);
}
}   // namespace f4m_1406440d0

// @f4 0x140644110
namespace f4m_140644110 {
struct ActiveTriggers_TrapTriggerInfo;  // ActiveTriggers::TrapTriggerInfo

// BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>
struct ActiveTriggers_TrapTriggerInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ActiveTriggers_TrapTriggerInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(ActiveTriggers::TrapTriggerInfo) */);
}
}   // namespace f4m_140644110

// @f4 0x140644140
namespace f4m_140644140 {
extern "C" void FUN_141b10d10(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f4ce0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void FUN_140644140(Array_1405f4ce0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_140644140

// @f4 0x140644210
namespace f4m_140644210 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<4>*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
public:
    ~BSTArray() {
        if (this->GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<unsigned, 1> TriggerValues;

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

extern void FUN_140643f40(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140644210
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~TrapTriggerInfo();
            size = 0;
        }
    } else {
        FUN_140643f40(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(TrapTriggerInfo));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140644210

// @f4 0x1406442e0
namespace f4m_1406442e0 {
extern void FUN_140644210(void* self, uint32_t index, uint32_t count);

uint8_t** FUN_1406442e0(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    FUN_140644210(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_1406442e0

// @f4 0x140644370
namespace f4m_140644370 {
extern void FUN_140644400(void* self, uint32_t index, uint32_t count);

uint8_t** FUN_140644370(uint8_t** self, uint8_t** outIt, uint8_t* const* it)
{
    ptrdiff_t idx = (*it - *self) / 40;
    FUN_140644400(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace f4m_140644370

// @f4 0x140644400
namespace f4m_140644400 {
struct StringBuffer;
struct Record
{
    void* key;
    uint32_t stringFlags;
    StringBuffer* string;
    void* values;
    uint32_t valueCapacity;
    uint32_t valueCount;
};

struct RecordArray
{
    Record* records;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void FUN_140643f40(RecordArray* array, uint32_t index, uint32_t count);
void FUN_141b10d10(uint32_t* size, Record* records, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void FUN_140644400(RecordArray* array, uint32_t index, uint32_t count)
{
    const uint32_t following = array->count - index - count;
    const uint32_t moveCount = following < count ? following : count;
    FUN_140643f40(array, index, count);
    FUN_141b10d10(&array->count, array->records, index, array->count - moveCount, moveCount, sizeof(Record));
    array->count -= count;
}
}   // namespace f4m_140644400

// @f4 0x140644480
namespace f4m_140644480 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4_140644480(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}
}   // namespace f4m_140644480

// @f4 0x1406444e0
namespace f4m_1406444e0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1406444e0(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1406444e0

// @f4 0x140644560
namespace f4m_140644560 {
struct FormatState_140644560 {
    uint8_t unk00[0x90];
    void* formatter;
};

struct FormatArg_140644560 {
    uint8_t unk00[0x40];
    uint32_t data;
};

extern "C" int FUN_140642a70(void* formatter, void* arg, uint32_t* outCode);
extern "C" void FUN_14165d110(FormatState_140644560* state, void* arg);

void FUN_140644560(FormatState_140644560* state, void* arg)
{
    uint32_t code;
    if (FUN_140642a70(state->formatter, (uint8_t*)arg + 0x40, &code) != -1)
        FUN_14165d110(state, arg);
}
}   // namespace f4m_140644560

// @f4 0x1406445f0
namespace f4m_1406445f0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1406445f0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1406445f0

// @f4 0x140644660
namespace f4m_140644660 {
class bhkTrapListener;

bool FUN_140644660(const bhkTrapListener*)
{
    return false;
}
}   // namespace f4m_140644660

// @f4 0x140644670
namespace f4m_140644670 {
class bhkTrapListener;

bool FUN_140644670(const bhkTrapListener*)
{
    return false;
}
}   // namespace f4m_140644670

// @f4 0x140644680
namespace f4m_140644680 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};



Arg1* FUN_140644680(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 5) * 8);
	return apArg1;
}
}   // namespace f4m_140644680

// @f4 0x1406446b0
namespace f4m_1406446b0 {
struct Cls_1406446b0 {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint32_t size;
};

extern "C" void** FUN_1406446b0(Cls_1406446b0* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* target;
    if (self->flags & 0x80000000U) {
        target = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        target = self->data;
    }
    *result = static_cast<uint8_t*>(target) + (static_cast<uint64_t>(count) << 2);
    return result;
}
}   // namespace f4m_1406446b0

// @f4 0x1406446f0
namespace f4m_1406446f0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_1406446f0() const;
};

Position PagedBuffer::FUN_1406446f0() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_1406446f0

// @f4 0x140644730
namespace f4m_140644730 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
	char pad48[0x28];
	unsigned short u70;
	char pad72[0x16];
	unsigned __int64 u88;
};

struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};



void FUN_140644730(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u70;
	apThis->u4 = apArg1->u44;
	unsigned __int64 v0 = apArg1->u88;
	apThis->u8 = v0;
}
}   // namespace f4m_140644730

// @f4 0x140644750
namespace f4m_140644750 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140644750(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140644750

// @f4 0x140644770
namespace f4m_140644770 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140644770(void **item);
};

bool HolderStub::FUN_140644770(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140644770

// @f4 0x1406447b0
namespace f4m_1406447b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406447b0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406447b0

// @f4 0x1406447c0
namespace f4m_1406447c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406447c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406447c0

// @f4 0x140644810
namespace f4m_140644810 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140644810(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140644810

// @f4 0x140644860
namespace f4m_140644860 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_140644860
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class Base_FUN_140658b80
{
public:
    Base_FUN_140658b80() throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    char pad[8];                // 0x08
};

struct Ptr_140644860
{
    RefObject_140644860* p;
    Ptr_140644860() throw() : p(0) {}
    void Reset() throw()
    {
        RefObject_140644860* old = p;
        if (old)
        {
            p = 0;
            if (AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
};

class Atmosphere : public Base_FUN_140658b80
{
public:
    Atmosphere() throw();

    Ptr_140644860 a;            // 0x10
    Ptr_140644860 b;            // 0x18
    Ptr_140644860 c;            // 0x20
    Ptr_140644860 d;            // 0x28
    bool flag;                  // 0x30
};

Atmosphere::Atmosphere() throw()
{
    a.Reset();
    d.Reset();
    c.Reset();
    b.Reset();
    flag = true;
}
}   // namespace f4m_140644860

// @f4 0x140644920
namespace f4m_140644920 {
struct Atmosphere;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Atmosphere
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    Object2* m18; // +0x18
    Object5* m20; // +0x20
    Object4* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cbf5b8[];
void FUN_140658ba0(void*);

void FUN_140644920(Atmosphere* apThis)
{
    apThis->m0 = DAT_142cbf5b8;
    if (apThis->m18 != 0)
    {
        Object2* value = apThis->m18;
        apThis->m18 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value5 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value9 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value11 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object2* value13 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value15 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value15->vf1();
        }
    }
    FUN_140658ba0(apThis);
}
}   // namespace f4m_140644920

// @f4 0x140644a20
namespace f4m_140644a20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140644a20(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140644a20

// @f4 0x140644a30
namespace f4m_140644a30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140644a30(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140644a30

// @f4 0x140644a40
namespace f4m_140644a40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_140644a40(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140644a40
