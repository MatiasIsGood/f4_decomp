// src/f4staging/f4blk_140b20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstddef>

// @f4 0x140b290b0
namespace f4m_140b290b0 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void FUN_140b2dfb0(WorkSection* section, void* context);

int FUN_140b290b0(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    FUN_140b2dfb0(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140b290b0

// @f4 0x140b294b0
namespace f4m_140b294b0 {
// src: reasoned name. Per-entry callback: looks up the entry's form by id; unless the entry is flagged (+6) or (when asked) the form
// has flag bit 7 set, converts it with FUN_1402e8480 and adds the result's +0x50 data through the captured list
// reference. Always continues.

struct TESForm
{
    bool HasFlag7() const { return (flags >> 7) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Converted
{
    char unk00[0x50];
    void* data;       // 50
};

TESForm* FUN_14003ca20(uint32_t formID);
Converted* FUN_1402e8480(TESForm* form);

struct ListRef
{
    void FUN_140b2ddf0(void* data);

    void* list;
};

struct FormIdEntry
{
    uint32_t formID;  // 00
    uint16_t unk04;   // 04
    bool skip;        // 06
};

struct Captures
{
    const bool* skipFlagged;
    ListRef* target;
};

struct AddFormDataFunctor
{
    Captures* captures;

    int operator()(const FormIdEntry& entry);
};

int AddFormDataFunctor::operator()(const FormIdEntry& entry)
{
    TESForm* form = FUN_14003ca20(entry.formID);
    if (form) {
        Captures* c = captures;
        if (!entry.skip && (!*c->skipFlagged || !form->HasFlag7())) {
            ListRef* target = c->target;
            Converted* converted = FUN_1402e8480(form);
            if (converted) {
                ListRef ref = *target;
                ref.FUN_140b2ddf0(converted->data);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b294b0

// @f4 0x140b297a0
namespace f4m_140b297a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_140b288d0(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_140b288d0(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_140b297a0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_140b297a0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b297a0

// @f4 0x140b29820
namespace f4m_140b29820 {
struct Form_140b29820;
struct Event_140b29820;

Form_140b29820* FUN_14003ca20(uint32_t id) throw();

struct Target_140b29820
{
    int FUN_140b290b0(Form_140b29820* form, Event_140b29820* event) throw();
};

struct Handler_140b29820
{
    int FUN_140b29820(Event_140b29820* event);

    Target_140b29820* target;       // 0x00
};

struct Event_140b29820
{
    uint32_t formId;                // 0x00
};

int Handler_140b29820::FUN_140b29820(Event_140b29820* event)
{
    Form_140b29820* form = FUN_14003ca20(event->formId);
    if (form)
        return target->FUN_140b290b0(form, event);
    return 1;
}
}   // namespace f4m_140b29820

// @f4 0x140b298e0
namespace f4m_140b298e0 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* FUN_140b298e0(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_140b298e0

// @f4 0x140b29920
namespace f4m_140b29920 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int FUN_141b10d80(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void FUN_140beb980(void* pElem, unsigned int arg2, void* arg3, unsigned char arg4);

struct Struct_140b29920 {
    char* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140b29920 {
    void* vftable;
    void* m_o08;
};

unsigned int FUN_140b29920(Struct_140b29920* pThis, void* arg2, void* arg3, unsigned char arg4) {
    Functor_140b29920 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = FUN_141b10d80(pThis->m_o10, &functor, pThis->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = pThis->m_o00 + (unsigned long long)idx * 0x38;
        if (elem) {
            FUN_140beb980(elem, 0, arg3, arg4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29920

// @f4 0x140b299b0
namespace f4m_140b299b0 {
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
	unsigned char u8;
	char pad09[0x7];
};



unsigned int FUN_140b299b0(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned char)((unsigned char)auiArg2);
	}
	}
	return r0;
}
}   // namespace f4m_140b299b0

// @f4 0x140b29a20
namespace f4m_140b29a20 {
struct Functor_140b29a20 {
    void* vftable;
    void* alloc;
};

struct Obj_140b29a20 {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void FUN_140beb980(void* slot, void* a2, void* a3, uint8_t a4);

uint32_t FUN_140b29a20(Obj_140b29a20* self, void* a2, void* a3, uint8_t a4) {
    Functor_140b29a20 functor;
    functor.vftable = &DAT_142c4a948;
    functor.alloc = self;
    uint32_t idx = FUN_141b10d80(&self->m_o10, &functor, self->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x38;
        if (slot) {
            FUN_140beb980(slot, a2, a3, a4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29a20

// @f4 0x140b29ac0
namespace f4m_140b29ac0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140b29ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_140b29ac0(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140b29ac0::FUN_140b29ac0(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140b29ac0

// @f4 0x140b29b30
namespace f4m_140b29b30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140b29b30(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b29b30

// @f4 0x140b29b90
namespace f4m_140b29b90 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140b29b90(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140b29b90

// @f4 0x140b29cf0
namespace f4m_140b29cf0 {
namespace BSTArrayInternal { void SwapElements(void* a, void* b, void* temp, uint32_t size); }

struct ModChoiceData { char data[0x38]; };

template <class T, class A>
class BSTArray : public A
{
public:
    BSTArrayBase base;
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    void Swap(uint32_t i, uint32_t j)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[i], &(*this)[j], &temp, sizeof(T));
    }
};

class ModChoiceLess
{
public:
    int FUN_140b27aa0(const ModChoiceData& a, const ModChoiceData& b) const;
};

// src: PC_PDB_2019 0x140b29cf0
unsigned int FUN_140b29cf0(BSTArray<ModChoiceData, BSTArrayHeapAllocator>& arArray, const ModChoiceLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    ModChoiceData& pivot = arArray[aiLowIndex];
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    while (i < j)
    {
        while (i < j && arFunctor.FUN_140b27aa0(arArray[j], pivot) > 0)
            --j;
        while (i < j && arFunctor.FUN_140b27aa0(arArray[i], pivot) <= 0)
            ++i;
        if (i < j)
            arArray.Swap(i, j);
    }
    arArray.Swap(aiLowIndex, j);
    return j;
}
}   // namespace f4m_140b29cf0

// @f4 0x140b29de0
namespace f4m_140b29de0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140b29cf0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140b29de0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140b29cf0(range, items, low, high);
        if (split != 0) {
            FUN_140b29de0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b29de0

// @f4 0x140b29ff0
namespace f4m_140b29ff0 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* FUN_140beb980(ModChoice*, const BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char);

template<> template<>
// src: PC_PDB_2019 0x140b29ff0
void BSTArray<ModChoice>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, std::nullptr_t aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            FUN_140beb980(next, aP0, aP1, aP2);
    }
}
}   // namespace f4m_140b29ff0
