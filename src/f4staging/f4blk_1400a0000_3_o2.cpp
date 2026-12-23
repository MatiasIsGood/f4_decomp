// src/f4staging/f4blk_1400a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <atomic>
#include "BSTArray.h"
#include <new>

// @f4 0x1400a3010
namespace f4m_1400a3010 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400a3010(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400a3010

// @f4 0x1400a3090
namespace f4m_1400a3090 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400a3090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400a3090

// @f4 0x1400a3110
namespace f4m_1400a3110 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400a3110(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400a3110

// @f4 0x1400a31c0
namespace f4m_1400a31c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400a31c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400a31c0

// @f4 0x1400a3210
namespace f4m_1400a3210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400a3210(ManagedObject* const& object)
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
}   // namespace f4m_1400a3210

// @f4 0x1400a3290
namespace f4m_1400a3290 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1400a3290(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400a3290

// @f4 0x1400a32b0
namespace f4m_1400a32b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1400a32b0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400a32b0

// @f4 0x1400a32e0
namespace f4m_1400a32e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400a32e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400a32e0

// @f4 0x1400a3330
namespace f4m_1400a3330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400a3330(ManagedObject* const& object)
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
}   // namespace f4m_1400a3330

// @f4 0x1400a33f0
namespace f4m_1400a33f0 {
struct FormOutputArray;
struct FormFilterContext {
    const uint8_t* type;
    FormOutputArray** output;
};
extern void FUN_140011500(FormOutputArray* output, TESForm* const* form);

// src: reasoned name; appends each form of the requested type and continues traversal.
uint32_t CollectMatchingForms(FormFilterContext* context, TESForm* const* form)
{
    if ((*form)->cFormType == *context->type)
        FUN_140011500(*context->output, form);
    return 1;
}
}   // namespace f4m_1400a33f0

// @f4 0x1400a3430
namespace f4m_1400a3430 {
extern "C" void FUN_1400115b0(void*);
struct W { void* p; };
int FUN_1400a3430(W* self)
{
    FUN_1400115b0(*(void**)self->p);
    return 1;
}
}   // namespace f4m_1400a3430

// @f4 0x1400a3470
namespace f4m_1400a3470 {
struct ExtraDataList;
struct FormResolver;
struct ObjectReference;
struct Keyword;

struct LinkedReferenceEntry
{
    Keyword* keyword;
};

ObjectReference* FUN_1400ba4a0(FormResolver* resolver, LinkedReferenceEntry* entry, bool resolve);
void FUN_14008e0d0(ExtraDataList* extras, ObjectReference* target, Keyword* keyword, bool persistent);

struct LinkedReferenceVisitor
{
    ExtraDataList* const* extras;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t FUN_1400a3470(LinkedReferenceEntry* entry);
};

uint32_t LinkedReferenceVisitor::FUN_1400a3470(LinkedReferenceEntry* entry)
{
    ObjectReference* target = FUN_1400ba4a0(resolver, entry, *resolve);
    FUN_14008e0d0(*extras, target, entry->keyword, false);
    return 1;
}
}   // namespace f4m_1400a3470

// @f4 0x1400a34e0
namespace f4m_1400a34e0 {
// FUN_1400a34e0: search visitor: resolves the item; when it is the wanted target, reports the
// item through the optional output and marks the search done. Returns 1 to continue (not yet
// found), 0 to stop.

struct SearchState
{
    bool* found;
    void* target;
    void** output;
};

void* FUN_1400ba4a0(void* a_context, void* const* a_item, unsigned char a_mode);

struct SearchVisitor
{
    unsigned int FUN_1400a34e0(void* const* a_item);

    SearchState* state;
    void* context;
    unsigned char* mode;
};

unsigned int SearchVisitor::FUN_1400a34e0(void* const* a_item)
{
    void* resolved = FUN_1400ba4a0(context, a_item, *mode);
    SearchState* search = state;
    if (resolved == search->target) {
        if (search->output) {
            *search->output = *a_item;
        }
        *search->found = true;
    }
    return *search->found == false;
}
}   // namespace f4m_1400a34e0

// @f4 0x1400a3560
namespace f4m_1400a3560 {
extern "C" {
void* FUN_1400ba4a0(void* context, void** entry, uint32_t selector);
void* FUN_14008dc80(void* owner, void* entry, bool resolve);
void FUN_14008df50(void* collection, uint32_t* key, void* entry);
}

// src: reasoned name
int AddEntryToResolvedCollection(void*** context, void** entry)
{
    void* resolved = FUN_1400ba4a0(
        context[1], entry, *reinterpret_cast<const uint8_t*>(context[2]));
    void* value = *entry;
    void** source = context[0];

    if (resolved && FUN_14008dc80(source[0], value, true) != resolved) {
        uint32_t key = *static_cast<const uint32_t*>(source[1]);
        FUN_14008df50(static_cast<void**>(resolved)[32], &key, value);
    }

    return 1;
}
}   // namespace f4m_1400a3560

// @f4 0x1400a3600
namespace f4m_1400a3600 {
struct Object;
struct Type1_10;
struct Arg1;
struct Type3_0;
struct Result0;
struct Local8;

struct Object
{
	Type3_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
};

struct Type1_10
{
	unsigned char u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

Result0* FUN_1400ba4a0(unsigned __int64, Arg1*, unsigned int);
unsigned __int64 FUN_140411410(unsigned __int64, void*);
void FUN_14008dda0(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_1400a3600(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Result0* r0 = FUN_1400ba4a0(apThis->u8, apArg1, apThis->p10->u0);
	unsigned __int64 v0 = apArg1->u0;
	Type3_0* v1 = apThis->p0;
	if (r0)
	{
	unsigned __int64 v2 = r0->u100;
	unsigned __int64 r1 = FUN_140411410(v1->u0, &kLocal8);
	FUN_14008dda0(v2, r1, v0);
	}
	return 1;
}
}   // namespace f4m_1400a3600

// @f4 0x1400a3690
namespace f4m_1400a3690 {
struct ExtraDataList;
struct LookupContext;
struct LookupEntry;

struct ObjectReference
{
    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(
            reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceVisitor
{
    ObjectReference** selectedReference;
    LookupContext* lookupContext;
    const uint8_t* entryType;
};

struct ReferenceHandle
{
    uint32_t value;
};

ObjectReference* FUN_1400ba4a0(LookupContext* context, LookupEntry* entry, uint8_t type);
const ReferenceHandle* FUN_140411410(ObjectReference* reference, ReferenceHandle* handle);
void FUN_14008df50(ExtraDataList* extras, const ReferenceHandle* handle, const void* matchingEntry);

uint32_t FUN_1400a3690(ReferenceVisitor* visitor, LookupEntry* entry)
{
    ObjectReference* target = FUN_1400ba4a0(visitor->lookupContext, entry, *visitor->entryType);
    ObjectReference** selectedReference = visitor->selectedReference;
    if (target)
    {
        ExtraDataList* extras = target->GetExtraData();
        ReferenceHandle handle;
        FUN_14008df50(extras, FUN_140411410(*selectedReference, &handle), 0);
    }
    return 1;
}
}   // namespace f4m_1400a3690

// @f4 0x1400a3710
namespace f4m_1400a3710 {
void FUN_14008df50(__int64, __int64, int);
void FUN_140098db0(__int64, __int64);
unsigned char FUN_1400ba410(__int64);
__int64 FUN_1400ba4a0(__int64, __int64, int);
__int64 FUN_140411410(__int64, __int64);

int FUN_1400a3710(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;

    unsigned int v1054;
    __int64 v1055;

    __int64 v1070;
    __int64 v1071;
    unsigned int v1087;
    __int64 v_lh0;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1007 = (unsigned int)(*(unsigned char*)((char*)(v1004)));
    v1008 = (__int64)((__int64)(a1));
    v1013 = (__int64)FUN_1400ba4a0((__int64)(v1006), (__int64)((__int64)(a1)), (int)((int)(v1007)));

    v1023 = (__int64)(v1013); v1024 = (__int64)(*(__int64*)((char*)(v1008))); v1022 = (__int64)(*(__int64*)((char*)(v1005)));
    if (v1013 != (__int64)0) {

        v1029 = (unsigned char)FUN_1400ba410((__int64)(v1024));
        if (v1029 == (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1022)));
            v1039 = (__int64)(*(__int64*)((char*)(v1023) + 256));
            v1040 = (__int64)((__int64)&v_lh0);
            ;
            v1054 = (unsigned int)((unsigned int)0);
            v1055 = (__int64)(v1039);
            ;
            FUN_14008df50((__int64)(v1055), (__int64)(FUN_140411410((__int64)(v1038), (__int64)(v1040))), (int)((int)(v1054)));
        }
        v1070 = (__int64)(*(__int64*)((char*)(v1022)));
        v1071 = (__int64)(*(__int64*)((char*)(v1023) + 256));
        FUN_140098db0((__int64)(v1071), (__int64)(v1070));
    }
    v1087 = (unsigned int)((int)1);
    return (int)((int)(v1087));
}
}   // namespace f4m_1400a3710

// @f4 0x1400a37c0
namespace f4m_1400a37c0 {
extern "C" {
void* FUN_1400ba4a0(void* context, void** value, uint32_t index);
void* FUN_140411410(void* source, void** result);
void FUN_14008dda0(void* destination, void* result, void* value);
}

// src: reasoned name
int ForwardValueToIndexedDestination(void*** state, void** value)
{
    void* entry = FUN_1400ba4a0(state[1], value,
                               *reinterpret_cast<const uint8_t*>(state[2]));
    void* savedValue = *value;
    void** source = state[0];

    if (entry) {
        void* destination = static_cast<void**>(entry)[0x100 / sizeof(void*)];
        void* result;
        FUN_14008dda0(destination, FUN_140411410(*source, &result), savedValue);
    }

    return 1;
}
}   // namespace f4m_1400a37c0

// @f4 0x1400a38c0
namespace f4m_1400a38c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1400a38c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1400a38c0

// @f4 0x1400a3910
namespace f4m_1400a3910 {
// addr: 0x1400a3910
// src: reasoned

struct TESForm_1400a3910
{
    uint8_t unk00[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
    bool IsFlag4() const { return (flags >> 4) & 1; }
};

TESForm_1400a3910* FUN_14003ca20(uint32_t formID);

struct FormEntry_1400a3910
{
    uint32_t formID;
    uint16_t unk04;
    uint8_t unk06;
};

struct VisitContext_1400a3910
{
    bool* skipFlagged;
    TESForm_1400a3910*** out;

    int Visit(TESForm_1400a3910* form, const FormEntry_1400a3910* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlag7()))
        {
            TESForm_1400a3910*** target = out;
            if (form->IsFlag4())
                **target = form;
            result = **target == 0;
        }
        return result;
    }
};

struct EntryVisitor_1400a3910
{
    VisitContext_1400a3910* context;

    int FUN_1400a3910(const FormEntry_1400a3910* entry);
};

int EntryVisitor_1400a3910::FUN_1400a3910(const FormEntry_1400a3910* entry)
{
    int result = 1;
    TESForm_1400a3910* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1400a3910

// @f4 0x1400a39d0
namespace f4m_1400a39d0 {
struct Pair {
    uint32_t first;
    uint32_t second;
};

struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1400a39d0(PairArray* self, uint32_t first, uint32_t second)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t idx = self->base.AddUninitialized(functor, self->allocator.capacity, sizeof(Pair));
    if (idx != 0xFFFFFFFFu) {
        Pair* data = (Pair*)self->allocator.data;
        Pair* elem = &data[idx];
        if (elem) {
            elem->first = first;
            elem->second = second;
        }
    }
    return idx;
}
}   // namespace f4m_1400a39d0

// @f4 0x1400a3a40
namespace f4m_1400a3a40 {
// One record of an ExtraMissingRefIDs list: the form id and its value.
struct MissingRefIDEntry {
    uint32_t formID;
    float value;
};

// The array's small-block allocator: a capacity word whose top bit marks that the single
// element lives in the block itself rather than in a heap allocation.  include/ does not
// model this allocator type yet.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        MissingRefIDEntry* heapData;
        MissingRefIDEntry inlineData;
    };
};

// The array itself: allocator first, then the shared element count.
struct MissingRefIDArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

uint32_t FUN_1400a3a40(MissingRefIDArray* self, uint32_t formID, float value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(MissingRefIDEntry));
    if (index != 0xFFFFFFFF) {
        MissingRefIDEntry* data = (self->allocator.capacityAndFlags & 0x80000000)
            ? &self->allocator.inlineData
            : self->allocator.heapData;
        MissingRefIDEntry* entry = data + index;
        if (entry) {
            entry->formID = formID;
            entry->value = value;
        }
    }
    return index;
}
}   // namespace f4m_1400a3a40

// @f4 0x1400a3ae0
namespace f4m_1400a3ae0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1400a3ae0(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3ae0

// @f4 0x1400a3b90
namespace f4m_1400a3b90 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1400a3b90(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3b90

// @f4 0x1400a3c40
namespace f4m_1400a3c40 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1400a3c40(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3c40

// @f4 0x1400a3cf0
namespace f4m_1400a3cf0 {
struct Key_1400a3cf0 {
    uint64_t id;        // 0x00
    uint32_t extra;     // 0x08
    uint32_t pad0c;
};

struct Entry_1400a3cf0 {
    uint64_t id;
    uint32_t extra;
    uint32_t pad0c;
};

struct Table_1400a3cf0;
uint32_t FUN_1400b0af0(Table_1400a3cf0* table, Key_1400a3cf0* key);

struct Table_1400a3cf0 {
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union {
        Entry_1400a3cf0* external;  // 0x08
        char inlineData[16];
    };
    uint32_t size;              // 0x18

    uint32_t FUN_1400a3cf0(Key_1400a3cf0* key);
};

uint32_t Table_1400a3cf0::FUN_1400a3cf0(Key_1400a3cf0* key)
{
    uint32_t found = 0xffffffff;
    uint32_t n = size;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        Entry_1400a3cf0* base = (flags & 0x80000000) ? (Entry_1400a3cf0*)inlineData : external;
        Entry_1400a3cf0* e = &base[i];
        if (e->id == key->id && e->extra == key->extra)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = FUN_1400b0af0(this, key);
    return result;
}
}   // namespace f4m_1400a3cf0

// @f4 0x1400a3f80
namespace f4m_1400a3f80 {
class ScrapHeap; // src: reasoned name for the arena's backing heap

// src: PC_PDB_2019 0x141b41d70
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw(); // Q14: The copy constructor cannot throw.

private:
    const char* text; // src: reasoned name for the interned string pointer
};

// src: PC_PDB_2019 0x141b138a0
struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int size) const;

    ScrapHeap* heap; // src: reasoned name for the arena's backing heap
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize]; // src: reasoned name for the page's object storage
        Page* next;        // src: reasoned name for the page link
    };

public:
    unsigned int Add(const T& item) // src: PC_PDB_2019, member symbols
    {
        const unsigned int index = Size;
        new (Reserve()) T(item);
        return index;
    }

private:
    void* Reserve() // src: PC_PDB_2019, member symbol
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + PageSize)) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->next;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }

            if (page) {
                page->next = nullptr;
                *ppTail = page;
                ppTail = &page->next;
            } else {
                // Q14: Preserve the explicit null result when no page is available.
                page = nullptr;
            }

            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = pCurrAddPos;
            }
        }

        char* position = pCurrAddPos;
        ++Size;
        pCurrAddPos += sizeof(T);
        return position;
    }

    // src: PC_PDB_2019 0x1400a3f80
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019, const return type of BSTArray::begin and BSTArray::end
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item = nullptr) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item; // src: reasoned name for the current array element
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> first;
        if (size) {
            first = BSTArrayConstIterator<T>(static_cast<const T*>(data));
        }
        return first;
    }

    BSTArrayConstIterator<T> end() const
    {
        // Q14: Choose the past-the-end pointer before constructing the iterator.
        const T* last;
        if (!size) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }

    template <class U, class ArenaAllocator, unsigned int PageSize>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, PageSize>& arDestObjectArena) const;
};

// src: PC_PDB_2019 0x1400a3f80
template <>
template <>
bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const
{
    BSTArrayConstIterator<BSFixedString> item = begin();
    const BSTArrayConstIterator<BSFixedString> last = end();

    for (; item != last; ++item) {
        arDestObjectArena.Add(*item);
    }

    return true;
}
}   // namespace f4m_1400a3f80
