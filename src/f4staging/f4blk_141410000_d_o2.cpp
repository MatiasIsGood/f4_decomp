// src/f4staging/f4blk_141410000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x14141d0e0
namespace f4m_14141d0e0 {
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

uint32_t FUN_141419c60(void* owner, Target* target);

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
        result = FUN_141419c60(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d0e0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d0e0

// @f4 0x14141d170
namespace f4m_14141d170 {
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

uint32_t FUN_1414199c0(void* owner, Target* target);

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
        result = FUN_1414199c0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d170(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d170

// @f4 0x14141d200
namespace f4m_14141d200 {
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

uint32_t FUN_141418930(void* owner, Target* target);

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
        result = FUN_141418930(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d200(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d200

// @f4 0x14141d290
namespace f4m_14141d290 {
struct Target14141d290 {
    char unk00[0x20];
    uint32_t count;
};

struct VisitContext14141d290 {
    void* current;
    Target14141d290* target;

    void SetCurrent(uint32_t count, void* object) {
        current = object;
        if (target)
            target->count = count < 1 ? 1 : count;
    }
};

struct Entry14141d290 {
    uint32_t count;
    void* object;
};

struct EntryList14141d290 {
    void* unk00;
    Entry14141d290** entries;
    uint32_t size;
};



int FUN_141419a80(void* owner, VisitContext14141d290* context);

struct Visitor14141d290 {
    VisitContext14141d290* context;
    void* owner;

    int Visit(Entry14141d290* entry) {
        int result = 1;
        if (entry) {
            context->SetCurrent(entry->count, entry->object);
            result = FUN_141419a80(owner, context);
        }
        return result;
    }
};

// src: reasoned name (visits each entry until the callback stops returning 1)
int FUN_14141d290(EntryList14141d290* list, Visitor14141d290* visitor) {
    int result = 1;
    for (uint32_t i = 0; i < list->size; ++i) {
        result = visitor->Visit(list->entries[i]);
        if (result != 1)
            i = list->size;
    }
    return result;
}
}   // namespace f4m_14141d290

// @f4 0x14141d320
namespace f4m_14141d320 {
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

uint32_t FUN_141419d80(void* owner, Target* target);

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
        result = FUN_141419d80(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d320(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d320

// @f4 0x14141d3b0
namespace f4m_14141d3b0 {
struct Form;
struct InventoryVisitor;
struct InventoryExtraData;

struct InventoryEntry
{
    uint32_t quantity;
    Form* form;
};

struct InventoryStack
{
    void* operations;
    void* owner;
    InventoryStack* next;
    InventoryExtraData* extraData;
    uint32_t quantity;
};

struct InventorySelection
{
    Form* form;
    InventoryStack* stack;

    void Set(const InventoryEntry& entry)
    {
        Form* selectedForm = entry.form;
        const uint32_t quantity = entry.quantity;
        form = selectedForm;
        if (stack)
            stack->quantity = quantity < 1 ? 1 : quantity;
    }
};

struct InventoryTraversal
{
    InventorySelection* selection;
    InventoryVisitor* visitor;
};

struct InventoryEntries
{
    void* allocator;
    InventoryEntry** entries;
    uint32_t count;
};

uint32_t FUN_141419ba0(InventoryVisitor* visitor, InventorySelection* selection);

inline uint32_t VisitEntry(InventoryTraversal& traversal, const InventoryEntry* entry)
{
    uint32_t result = 1;
    if (entry)
    {
        traversal.selection->Set(*entry);
        result = FUN_141419ba0(traversal.visitor, traversal.selection);
    }
    return result;
}

uint32_t FUN_14141d3b0(const InventoryEntries* inventory, InventoryTraversal& traversal)
{
    const uint32_t continueTraversal = 1;
    uint32_t result = continueTraversal;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        const InventoryEntry* entry = inventory->entries[index];
        const uint32_t visited = VisitEntry(traversal, entry);
        result = visited;
        if (visited != continueTraversal)
            index = inventory->count;
    }
    return result;
}
}   // namespace f4m_14141d3b0

// @f4 0x14141d440
namespace f4m_14141d440 {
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

uint32_t FUN_140401180(void* owner, Target* target);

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
        result = FUN_140401180(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d440(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d440

// @f4 0x14141d4d0
namespace f4m_14141d4d0 {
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

uint32_t FUN_141418b30(void* owner, Target* target);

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
        result = FUN_141418b30(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d4d0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d4d0

// @f4 0x14141d560
namespace f4m_14141d560 {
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

uint32_t FUN_1413fb990(void* owner, Target* target);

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
        result = FUN_1413fb990(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14141d560(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14141d560

// @f4 0x14141d6e0
namespace f4m_14141d6e0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_141407cc0(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_14141d6e0(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_141407cc0(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_14141d6e0

// @f4 0x14141d770
namespace f4m_14141d770 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_141407580(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_14141d770(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_141407580(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_14141d770

// @f4 0x14141d800
namespace f4m_14141d800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    unsigned int m30;
    uint8_t pad34[0x4];
    Object5* m38;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object6
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

Object6* FUN_140152c90(int);
Object4* FUN_1413f00d0(void*);

void FUN_14141d800(Object* apArg1, Object3* apArg2)
{
    int value4 = 0;
    int cur = value4;
    if (apArg1->m30 > (unsigned int)value4)
    {
        Object2* sub;
        do
        {
            sub = (Object2*)(((void**)apArg1->m20)[(unsigned int)cur]);
            if (sub != 0 && sub->m1a == 4)
            {
                Object4* result = (Object4*)FUN_1413f00d0(apArg2->m0);
                if (result != 0)
                {
                    result->m0 = sub;
                }
            }
            cur = cur + 1;
        } while (((unsigned int)cur) < apArg1->m30);
    }
    if (apArg1->m38 != 0 && apArg1->m38->m10 > (unsigned int)value4)
    {
        Object5* cur2 = apArg1->m38;
        int cur3 = value4;
        Object6* result2;
        do
        {
            result2 = (Object6*)(FUN_140152c90(((int*)cur2->m0)[(unsigned int)cur3]));
            if (result2 != 0 && result2->m1a == 4)
            {
                Object4* result3 = (Object4*)FUN_1413f00d0(apArg2->m0);
                if (result3 != 0)
                {
                    result3->m0 = result2;
                }
            }
            cur2 = apArg1->m38;
            cur3 = cur3 + 1;
        } while (((unsigned int)cur3) < cur2->m10);
    }
}
}   // namespace f4m_14141d800

// @f4 0x14141d8c0
namespace f4m_14141d8c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESFile;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14141d8c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A position in a BSTArray.
template <class T>
class Unknown14141d8c0Iterator {
public:
    explicit Unknown14141d8c0Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown14141d8c0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14141d8c0Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown14141d8c0Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown14141d8c0Iterator<T>(first);
    }
    Unknown14141d8c0Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown14141d8c0Iterator<T>(last);
    }
};

// A BSScrapArray<TESForm*>.
class Unknown14141d8c0FormArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESForm* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (static_cast<TESForm**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESForm* const& item)
    {
        Unknown14141d8c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(data) + index) TESForm*(item);
        }
    }
};

// The capture of the lambda: the list of forms filled.
struct Unknown14141d8c0Lambda {
    Unknown14141d8c0FormArray* pFormsA;
};

// A list of forms.  src: PC_PDB_2019 0x14141d8c0
class BGSListForm : public TESForm {
public:
    // Collects each form of type 4 in the list once.  src: PC_PDB_2019 0x14141d8c0 (BGSListForm::ForEachInList)
    void FUN_14141d8c0(const Unknown14141d8c0Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::FUN_14141d8c0(const Unknown14141d8c0Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 4) {
            Unknown14141d8c0FormArray& rFormsA = *arFunc.pFormsA;
            if (rFormsA.GetItemIndex(pListForm) == 0xffffffff) {
                rFormsA.Add(pListForm);
            }
        }
    }
}
}   // namespace f4m_14141d8c0

// @f4 0x14141d9d0
namespace f4m_14141d9d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown14141d9d0ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14141d9d0Functor {
    const void* const* vtable;
    Unknown14141d9d0ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown14141d9d0ScrapArray : public Unknown14141d9d0ScrapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESForm* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (static_cast<TESForm* const*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESForm* const& item)
    {
        Unknown14141d9d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
        }
    }
};

// The lambda's captures: the array each matching form is added to once.
struct Unknown14141d9d0Lambda {
    Unknown14141d9d0ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown14141d9d0Iterator {
public:
    explicit Unknown14141d9d0Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown14141d9d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14141d9d0Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown14141d9d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown14141d9d0Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown14141d9d0Iterator(first);
    }
    Unknown14141d9d0Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown14141d9d0Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x14141d9d0 (BGSListForm::ForEachInList<lambda>)
    void FUN_14141d9d0(const Unknown14141d9d0Lambda& arFunc);

    Unknown14141d9d0Array arrayOfForms;
};

void BGSListForm::FUN_14141d9d0(const Unknown14141d9d0Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            Unknown14141d9d0ScrapArray& rForms = arFunc.rForms;
            if (rForms.GetItemIndex(apForm) == 0xffffffff) {
                rForms.Add(apForm);
            }
        }
    }
}
}   // namespace f4m_14141d9d0

// @f4 0x14141daf0
namespace f4m_14141daf0 {
// FUN_14141daf0: adds every bound object of a form list to a calced-object array
struct CALCED_OBJECT;
template <class T> class BSScrapArray;
class TESBoundObject;
class ContainerItemExtra;
struct INSTANCE_FILTER;

class TESLeveledList
{
public:
    static TESLeveledList* AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCalcedObjects, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apFilter, const char* apName);
};

class TESForm
{
public:
    virtual void vf000();
    bool IsBoundObject() const { return (*(bool (**)(const TESForm*))((*(char**)this) + 0x170))(this); }
};

struct Functor_14141daf0
{
    BSScrapArray<CALCED_OBJECT>* pCalcedObjects;
    int* piCount;
};

template <class T> class FormArray_14141daf0
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    void FUN_14141daf0(Functor_14141daf0& arFunctor) const;
    char pad00[0x20];
    T* pData;             // +0x20
    unsigned int uiCapacity;
    unsigned int pad2c;
    unsigned int uiSize;  // +0x30
};

template <class T> void FormArray_14141daf0<T>::FUN_14141daf0(Functor_14141daf0& arFunctor) const
{
    for (T* it = begin(), *last = end(); it != last; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && pForm->IsBoundObject())
            TESLeveledList::AddCalcedObject(*arFunctor.pCalcedObjects, (TESBoundObject*)pForm, *arFunctor.piCount, 0, 0, 0);
    }
}

template void FormArray_14141daf0<TESForm*>::FUN_14141daf0(Functor_14141daf0&) const;
}   // namespace f4m_14141daf0

// @f4 0x14141db90
namespace f4m_14141db90 {
int FUN_1413fd3b0(void* visitor, void* item) throw();

struct List_14141db90
{
    char pad00[0x20];
    void** data;                // 0x20
    char pad28[8];
    uint32_t size;              // 0x30

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

void FUN_14141db90(List_14141db90* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        if (FUN_1413fd3b0(visitor, *it) == 0)
            break;
    }
}
}   // namespace f4m_14141db90

// @f4 0x14141df50
namespace f4m_14141df50 {
// The inner object whose members are updated under a spin lock.  src: reasoned name
struct LockedInner
{
    unsigned char unknown00[0x58];  // 0x00
    unsigned char field58[0x20];    // 0x58
    BSSpinLock lock;                // 0x78
};

// The object that owns the inner object and the manager looked up when it is absent.
// src: reasoned name
struct LockedOwner
{
    unsigned char unknown00[0xe0];  // 0x00
    void* manager;                  // 0xe0
    unsigned char unknownE8[0x10];  // 0xe8
    LockedInner* inner;             // 0xf8

    void Update(void* arg, bool skip);
};

// The pair handed to the manager's update.  src: reasoned name
struct UpdatePair
{
    void* first;   // 0x00
    void* second;  // 0x08
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
extern "C" void* FUN_1404011f0(LockedOwner* owner);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_14141cbb0(void* target, void* arg);
extern "C" void FUN_14141d320(void* manager, UpdatePair* pair);

// Updates the inner object under its lock, or hands the update to the manager when
// the owner has no inner object.
// src: reasoned name
void LockedOwner::Update(void* arg, bool skip)
{
    LockedInner* inner = this->inner;
    if (inner)
    {
        BSSpinLock* lock = &inner->lock;
        FUN_141b10930(lock);
        FUN_14141cbb0(inner->field58, arg);
        if (lock)
            FUN_141b10bf0(lock);
    }
    else if (!skip)
    {
        void* manager = FUN_1404011f0(this);
        if (manager)
        {
            UpdatePair pair;
            pair.first = FUN_1401a5f80();
            pair.second = arg;
            FUN_14141d320(manager, &pair);
        }
    }
}
}   // namespace f4m_14141df50
