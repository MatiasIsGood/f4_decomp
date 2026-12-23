// src/f4staging/f4blk_140bb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140bb1030
namespace f4m_140bb1030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140bb1030(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bb1030

// @f4 0x140bb10b0
namespace f4m_140bb10b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb10b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb10b0

// @f4 0x140bb1130
namespace f4m_140bb1130 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb1130(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb1130

// @f4 0x140bb11b0
namespace f4m_140bb11b0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb11b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb11b0

// @f4 0x140bb1230
namespace f4m_140bb1230 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bb1230(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb1230

// @f4 0x140bb12c0
namespace f4m_140bb12c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb12c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bb12c0

// @f4 0x140bb1310
namespace f4m_140bb1310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb1310(ManagedObject* const& object)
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
}   // namespace f4m_140bb1310

// @f4 0x140bb1370
namespace f4m_140bb1370 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bb1370 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bb1370 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bb1370* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140bb1370* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bb1370(void* context, Entry140bb1370** item)
{
    EntryManager140bb1370* manager = DAT_1458cd0a0;
    Entry140bb1370* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bb1370

// @f4 0x140bb13c0
namespace f4m_140bb13c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bb13c0(ManagedObject* const& object)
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
}   // namespace f4m_140bb13c0

// @f4 0x140bb1420
namespace f4m_140bb1420 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140bb1420(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bb1420

// @f4 0x140bb1440
namespace f4m_140bb1440 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bb1440(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bb1440

// @f4 0x140bb1470
namespace f4m_140bb1470 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140bb1470(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bb1470

// @f4 0x140bb1490
namespace f4m_140bb1490 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bb1490(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bb1490

// @f4 0x140bb14e0
namespace f4m_140bb14e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bb14e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bb14e0

// @f4 0x140bb1500
namespace f4m_140bb1500 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bb1500(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bb1500

// @f4 0x140bb1570
namespace f4m_140bb1570 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140bb1570(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bb1570

// @f4 0x140bb15b0
namespace f4m_140bb15b0 {
void FUN_1400115b0(void* apArg1);

int FUN_140bb15b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140bb15b0

// @f4 0x140bb15f0
namespace f4m_140bb15f0 {
extern "C" uint32_t FUN_140bb3850(void* self, void* param);

struct FUN_140bb15f0_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t FUN_140bb15f0(FUN_140bb15f0_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = FUN_140bb3850(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace f4m_140bb15f0

// @f4 0x140bb1640
namespace f4m_140bb1640 {
// FUN_140bae650 is the shared helper this method delegates to.
void FUN_140bae650(void* a1, void* a2);

// Stand-in for the object that owns this method; the first member is the
// delegate target passed to FUN_140bae650.
class StandIn140bb1640 {
public:
    int FUN_140bb1640(void* a2);

    void* target;
};

int StandIn140bb1640::FUN_140bb1640(void* a2) {
    if (a2) {
        FUN_140bae650(target, a2);
    }
    return 1;
}
}   // namespace f4m_140bb1640

// @f4 0x140bb16f0
namespace f4m_140bb16f0 {
extern "C" {
    void FUN_140baea90(void* param_rcx);
}

int32_t FUN_140bb16f0(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        FUN_140baea90(val);
    }

    return 1;
}
}   // namespace f4m_140bb16f0

// @f4 0x140bb17b0
namespace f4m_140bb17b0 {
extern "C" uint32_t FUN_140bb3920(void* self, void* param);

struct FUN_140bb15f0_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t FUN_140bb17b0(FUN_140bb15f0_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = FUN_140bb3920(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace f4m_140bb17b0

// @f4 0x140bb1870
namespace f4m_140bb1870 {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* FUN_1402e8480(Arg2* a2);
extern void FUN_140b29a20(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int FUN_140bb1870(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = FUN_1402e8480(a2);
        FUN_140b29a20(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace f4m_140bb1870

// @f4 0x140bb1960
namespace f4m_140bb1960 {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* FUN_1402e8480(Arg2* a2);
extern void FUN_140b29a20(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int FUN_140bb1960(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = FUN_1402e8480(a2);
        FUN_140b29a20(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace f4m_140bb1960

// @f4 0x140bb1a50
namespace f4m_140bb1a50 {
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
int FUN_140bb1a50(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bb1a50

// @f4 0x140bb1aa0
namespace f4m_140bb1aa0 {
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

int32_t FUN_140bafc90(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_140bafc90(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_140bb1aa0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_140bb1aa0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140bb1aa0

// @f4 0x140bb1b30
namespace f4m_140bb1b30 {
void* FUN_14003ca20(uint32_t value);
int FUN_140bb1870(void* object, void* found, uint32_t* source);

int FUN_140bb1b30(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_140bb1870(*object, found, source);
    return 1;
}
}   // namespace f4m_140bb1b30

// @f4 0x140bb1b90
namespace f4m_140bb1b90 {
void* FUN_14003ca20(int id);
int FUN_140bb1960(void* a, void* b, int* c);

int FUN_140bb1b90(void** a, int* b) {
    void* p = FUN_14003ca20(*b);
    if (p) {
        return FUN_140bb1960(*a, p, b);
    }
    return 1;
}
}   // namespace f4m_140bb1b90

// @f4 0x140bb1be0
namespace f4m_140bb1be0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void FUN_140bebaa0(void* pDst, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_140bb1be0 {
    void* vftable;
    void* m_pArray;
};

struct Array_140bb1be0 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t FUN_140bb1be0(Array_140bb1be0* pThis, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_140bb1be0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38;
        if (pElem != nullptr) {
            FUN_140bebaa0(pElem, pArg2, pArg3, uArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_140bb1be0

// @f4 0x140bb1c80
namespace f4m_140bb1c80 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140bb1c80(ArrayWrapper* array, void* a, uint32_t b)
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
}   // namespace f4m_140bb1c80

// @f4 0x140bb1d40
namespace f4m_140bb1d40 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140bb1d40
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_140bb1d40

// @f4 0x140bb1ec0
namespace f4m_140bb1ec0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140bb1ec0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bb1ec0

// @f4 0x140bb1f10
namespace f4m_140bb1f10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140bb1f10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140bb1f10

// @f4 0x140bb1f60
namespace f4m_140bb1f60 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140bb1f60 {
    void* items[32];
    PointerBlock140bb1f60* next;
};

struct SegmentIterator140bb1f60 {
    void** current;
    PointerBlock140bb1f60* block;

    SegmentIterator140bb1f60(void** position, PointerBlock140bb1f60* owner) : current(position), block(owner) {}
    SegmentIterator140bb1f60(const SegmentIterator140bb1f60& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140bb1f60 {
    void* unk00;
    PointerBlock140bb1f60* readBlock;
    void* unk10;
    PointerBlock140bb1f60* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140bb1f60* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140bb1f60 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140bb1f60(Normalize(writeCursor), 0)
                                         : SegmentIterator140bb1f60(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140bb1f60(SegmentedPointerArray140bb1f60* array, void* const* value)
{
    int index = 0;
    SegmentIterator140bb1f60 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140bb1f60* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140bb1f60
