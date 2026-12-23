// src/f4staging/f4blk_140e30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140e33040
namespace f4m_140e33040 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140e33960(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140e33960(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140e33040(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e33040

// @f4 0x140e332f0
namespace f4m_140e332f0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_140e32470(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_140e32560(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_140e332f0(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_140e32470(list, context, 0, last);
            if (pivot != 0)
                FUN_140e32560(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_140e32560(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140e332f0

// @f4 0x140e33370
namespace f4m_140e33370 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_140e32840(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_140e34400(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140e33370(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_140e32840(entries, entry);
    if (index != -1)
        FUN_140e34400(entries, index, entry);
    return index;
}
}   // namespace f4m_140e33370

// @f4 0x140e333b0
namespace f4m_140e333b0 {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
public:
    bool operator>(const EquippedItem& rhs) const { return EquipIndex > rhs.EquipIndex; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_140e34400(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140e333b0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_140e34400(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&);
}   // namespace f4m_140e333b0

// @f4 0x140e33450
namespace f4m_140e33450 {
struct InitializedOwner140e33450 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140e33450* FUN_140e33450(InitializedOwner140e33450* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140e33450

// @f4 0x140e334b0
namespace f4m_140e334b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140e334b0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140e334b0

// @f4 0x140e335a0
namespace f4m_140e335a0 {
// The base copy.  src: traced callee
extern "C" void FUN_1402f7bf0(void* self, const void* src);

// The reference-counted object.  src: reasoned name
struct RefCounted {
    void* m_pVTable;          // +0x00
    volatile long m_lCount;   // +0x08
};

// The holder.  src: reasoned name
struct Holder {
    void* m_pField0;         // +0x00
    void* m_pField8;         // +0x08
    void* m_pField10;        // +0x10
    uint32_t m_uField18;     // +0x18
    uint8_t m_pad1c[4];
    RefCounted* m_pField20;  // +0x20
};

// Copies the base and stores the arguments.  src: reasoned name
Holder* FUN_140e335a0(Holder* self, const void* src, void* a3, volatile uint32_t a4, RefCounted* a5)
{
    FUN_1402f7bf0(self, src);
    self->m_pField10 = a3;
    self->m_uField18 = a4;
    self->m_pField20 = a5;

    if (a5)
        _InterlockedIncrement(&a5->m_lCount);

    return self;
}
}   // namespace f4m_140e335a0

// @f4 0x140e335f0
namespace f4m_140e335f0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
	char pad3c[0x4];
	Member40_Object k40;
};

void FUN_141b10d00(void*);

Object* FUN_140e335f0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	FUN_141b10d00(&apThis->k40);
	return apThis;
}
}   // namespace f4m_140e335f0

// @f4 0x140e33630
namespace f4m_140e33630 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

void FUN_141b10d00(void*);

Object* FUN_140e33630(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	FUN_141b10d00(&apThis->k28);
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_140e33630

// @f4 0x140e33700
namespace f4m_140e33700 {
void FUN_140e340b0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_140e33700(void* apArg1)
{
    FUN_140e340b0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140e33700

// @f4 0x140e33720
namespace f4m_140e33720 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140e33720(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140e33720(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140e33720

// @f4 0x140e337c0
namespace f4m_140e337c0 {
void FUN_140e340b0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_140e337c0(void* apArg1)
{
    FUN_140e340b0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_140e337c0

// @f4 0x140e33800
namespace f4m_140e33800 {
extern "C" {
    void FUN_140e340b0(void* self, uint8_t param);
    void FUN_141b10fc0(void* self);
}

void FUN_140e33800(void* self) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x28;
    FUN_140e340b0(rbx, 1);
    FUN_141b10fc0(rbx + 0x18);
}
}   // namespace f4m_140e33800

// @f4 0x140e33830
namespace f4m_140e33830 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);  // frees the scrap block
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void FUN_140e33830(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
}
}   // namespace f4m_140e33830

// @f4 0x140e33860
namespace f4m_140e33860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140080790(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140e33860(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_140080790(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140e33860

// @f4 0x140e338c0
namespace f4m_140e338c0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e338c0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e338c0

// @f4 0x140e33960
#pragma push_macro("MemoryManager_140e33960")
namespace f4m_140e33960 {
// addr: 0x140e33960
// src: FUN_140e33960 PC_PDB_2019 0x140e33960, add matching inventory item to acquire results

struct Rec_140e33960
{
    volatile long refCount;
};

struct Stack_140e33960
{
    char pad[0x18];
    Rec_140e33960* pRecord;
};

struct Item_140e33960
{
    void* pObject;
    Stack_140e33960* spStack;
};

struct Entry_140e33960
{
    uint32_t handle;       // +0x00
    char pad0[4];
    void* pObject;         // +0x08
    uint32_t count;        // +0x10
    uint32_t maxCount;     // +0x14
    Rec_140e33960* pRecord;// +0x18
    uint32_t field20;      // +0x20
    uint8_t fa;
    uint8_t fb;
};

struct Results_140e33960
{
    char pad0[0x10];
    uint32_t objectType;   // +0x10
    char pad1[4];
    void* pForm;           // +0x18
    char pad2[8];
    char objectsToAcquire[8]; // +0x28
};

struct Helper_140e33960
{
    Results_140e33960* pResults;
    uint32_t hRef;
};

#define MemoryManager_140e33960 MemoryManager
class MemoryManager_140e33960
{
    friend uint32_t FUN_140e33960(Helper_140e33960*, Item_140e33960*);
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" bool FUN_14071e0c0(void* pForm, uint32_t type);
extern "C" uint32_t FUN_1401a61d0(Item_140e33960* item);
extern "C" uint32_t FUN_140e33f10(void* arr, Entry_140e33960* e);
extern "C" void FUN_140080790(Rec_140e33960* r);

uint32_t FUN_140e33960(Helper_140e33960* self, Item_140e33960* item)
{
    Results_140e33960* r = self->pResults;
    if (!(r->objectType && FUN_14071e0c0(item->pObject, r->objectType)) &&
        !(self->pResults->pForm && self->pResults->pForm == item->pObject) &&
        (self->pResults->objectType || self->pResults->pForm))
        return 1;

    Entry_140e33960 e;
    e.pRecord = 0;
    e.pObject = item->pObject;
    e.fa = 0;
    e.fb = 0;
    e.maxCount = 0x7fffffff;
    e.field20 = 2;
    e.handle = self->hRef;
    e.count = FUN_1401a61d0(item);
    if (Rec_140e33960* p = item->spStack->pRecord)
    {
        _InterlockedIncrement(&p->refCount);
        e.pRecord = p;
    }
    FUN_140e33f10(self->pResults->objectsToAcquire, &e);
    if (Rec_140e33960* q = e.pRecord)
    {
        if (_InterlockedDecrement(&q->refCount) == 0)
        {
            Rec_140e33960* q2 = e.pRecord;
            FUN_140080790(q2);
            if (DAT_1438cce00 != 2)
                MemoryManager_140e33960::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager_140e33960*)DAT_1438cc980)->Deallocate(q2, false);
        }
    }
    return 1;
}
}   // namespace f4m_140e33960
#pragma pop_macro("MemoryManager_140e33960")

// @f4 0x140e33cd0
namespace f4m_140e33cd0 {
extern "C" bool FUN_1401a6c20(void* self, uint32_t value);
extern "C" void FUN_14071e0c0(void* self, uint32_t value);

struct FUN_140e33cd0_Struct {
    uint64_t* unk00;
    uint8_t unk08;
};

extern "C" bool FUN_140e33cd0(FUN_140e33cd0_Struct* self, void* param)
{
    if (!FUN_1401a6c20(param, 0)) {
        uint64_t* p = self->unk00;
        uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (value != 0) {
            FUN_14071e0c0(*reinterpret_cast<void**>(param), value);
        }
    }
    return self->unk08 == 0;
}
}   // namespace f4m_140e33cd0

// @f4 0x140e33d20
namespace f4m_140e33d20 {
// An entry with an id and an optional text.  src: reasoned name
struct Entry {
    void* id;     // +0x00
    char pad08[8];
    void* text;   // +0x10
};

// Compares two texts.  src: reasoned name
extern "C" bool FUN_1405640f0(void* left, void* right);

// Reports whether two entries identify the same thing.  src: reasoned name
bool FUN_140e33d20(void* unused, Entry* left, Entry* right)
{
    return left->id == right->id &&
           (right->text == NULL || FUN_1405640f0(left->text, right->text) != 0);
}
}   // namespace f4m_140e33d20

// @f4 0x140e33d70
namespace f4m_140e33d70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct ReleasedObject;

void FUN_140e34810(ReleasedObject* object, uint64_t first, uint64_t second);

// Object whose teardown is one release call.
struct ReleasedObject
{
    ReleasedObject* FUN_140e33d70(uint32_t flags);
};

// Deleting destructor: releases the object's contents, then frees it when asked to.
ReleasedObject* ReleasedObject::FUN_140e33d70(uint32_t flags)
{
    FUN_140e34810(this, 0, 0);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140e33d70

// @f4 0x140e33dd0
namespace f4m_140e33dd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresInitActorAnimPose@@)
class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresInitActorAnimPose() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresInitActorAnimPose's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresInitActorAnimPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresInitActorAnimPose::~BGSVisitProceduresInitActorAnimPose();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33dd0

// @f4 0x140e33e20
namespace f4m_140e33e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresProcess@@)
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresProcess() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresProcess's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresProcess::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresProcess::~BGSVisitProceduresProcess();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33e20

// @f4 0x140e33e70
namespace f4m_140e33e70 {
// src: reasoned name (a ref-counted handle releaser: drops the owned block,
// optionally reports this object to the heap tracker as well).

extern "C" long _InterlockedDecrement(volatile long *Addend);

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

void FUN_140080790(void *block);
void FUN_141b0f450(void *heap, int32_t *state);
void FUN_141b0f2e0(void *heap, void *block, bool aligned);

// The heap-tracked block held by the owner; its first word is a ref count.
struct Block_140e33e70
{
    long refCount;  // 0x00
};

// Owner of one ref-counted block.  src: reasoned name (only +0x18 is used).
struct Owner_140e33e70
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    Block_140e33e70* block;  // 0x18
};

Owner_140e33e70* ReleaseOwner(Owner_140e33e70* self, uint32_t flags)
{
    Block_140e33e70* block = self->block;
    if (block) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            FUN_140080790(block);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140e33e70

// @f4 0x140e33f10
namespace f4m_140e33f10 {
struct RefCountedData {
    long refCount;
};

struct SharedPointer {
    SharedPointer(const SharedPointer& other) : object(other.object) {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    RefCountedData* object;
};

struct ScrapEntry {
    uint32_t id;
    void* ptr;
    uint32_t valueA;
    uint32_t valueB;
    SharedPointer shared;
    uint32_t valueC;
    uint8_t flagA;
    uint8_t flagB;
};

struct ScrapEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

// Appends a copy of the entry and returns its index, or -1 when the array cannot grow.
uint32_t FUN_140e33f10(ScrapEntryArray* self, const ScrapEntry* entry) {
    uint32_t currentCapacity = self->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, currentCapacity, sizeof(ScrapEntry));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapEntry*>(self->data)[index]) ScrapEntry(*entry);
    return index;
}
}   // namespace f4m_140e33f10

// @f4 0x140e33fc0
namespace f4m_140e33fc0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140e33fc0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140e33fc0
