// src/f4staging/f4blk_1405c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1405c4040
namespace f4m_1405c4040 {
struct VisitContext;

// Visited item; its list lives at 0x88 and its category at 0xc5.
struct VisitedItem
{
    uint8_t headerData[0x88];
    uint8_t list[0x3d];  // 0x88
    uint8_t category;    // 0xc5
};

// Captured state of the visitor: an optional category filter plus the slots it reports through.
struct CategoryVisitor
{
    const bool* filterEnabled;
    const uint8_t* category;      // 0x08
    VisitedItem** current;        // 0x10
    bool* currentFlag;            // 0x18
    VisitContext* context;        // 0x20
};

void FUN_1405c7f50(void* list, VisitContext* context);

// Visits one item: when it passes the filter, publishes it, processes its list, then clears the current item.
uint32_t FUN_1405c4040(CategoryVisitor* visitor, VisitedItem* item, uint32_t index, bool flag)
{
    if (!*visitor->filterEnabled || item->category == *visitor->category)
    {
        *visitor->current = item;
        *visitor->currentFlag = flag;
        FUN_1405c7f50(item->list, visitor->context);
        *visitor->current = 0;
        *visitor->currentFlag = true;
    }
    return 1;
}
}   // namespace f4m_1405c4040

// @f4 0x1405c4110
namespace f4m_1405c4110 {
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
int FUN_1405c4110(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1405c4110

// @f4 0x1405c41d0
namespace f4m_1405c41d0 {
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

extern void FUN_1405c7f50(WorkSection* section, void* context);

int FUN_1405c41d0(WorkerContext* context, WorkItem* item, WorkRequest* request)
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
    FUN_1405c7f50(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_1405c41d0

// @f4 0x1405c4270
namespace f4m_1405c4270 {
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

int32_t FUN_1405c3f70(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1405c3f70(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1405c4270(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1405c4270(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1405c4270

// @f4 0x1405c42f0
namespace f4m_1405c42f0 {
void* FUN_14003ca20(uint32_t value);
int FUN_1405c41d0(void* object, void* found, uint32_t* source);

int FUN_1405c42f0(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_1405c41d0(*object, found, source);
    return 1;
}
}   // namespace f4m_1405c42f0

// @f4 0x1405c4340
namespace f4m_1405c4340 {
struct FUN_1405c4340_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" FUN_1405c4340_Struct* FUN_1405c4340(FUN_1405c4340_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace f4m_1405c4340

// @f4 0x1405c43c0
namespace f4m_1405c43c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* FUN_1405d2650(void*, void*);

int FUN_1405c43c0(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(FUN_1405d2650(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace f4m_1405c43c0

// @f4 0x1405c4410
namespace f4m_1405c4410 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1405c4410 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1405c4410::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1405c4410

// @f4 0x1405c44c0
namespace f4m_1405c44c0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1405c44c0(ElementArray* array, Element* const& element)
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
}   // namespace f4m_1405c44c0

// @f4 0x1405c4570
namespace f4m_1405c4570 {
struct Arg2;
struct Arg1;

struct Arg2
{
	short u0;
};

struct Arg1
{
	short u0;
};

unsigned short FUN_1402fbcc0(unsigned __int64, unsigned int, unsigned int);

void FUN_1405c4570(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned short r0 = FUN_1402fbcc0(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace f4m_1405c4570

// @f4 0x1405c4590
namespace f4m_1405c4590 {
struct SortItem_1405c4590;

typedef int (*ItemCompare_1405c4590)(SortItem_1405c4590* const* a, SortItem_1405c4590* const* b);

struct SortArray_1405c4590
{
    void* allocator;            // 0x00
    SortItem_1405c4590** data;  // 0x08
};

static inline void SwapItems_1405c4590(SortItem_1405c4590** a, SortItem_1405c4590** b)
{
    SortItem_1405c4590* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t FUN_1405c4590(SortArray_1405c4590* self, ItemCompare_1405c4590 compare, uint32_t low, uint32_t high)
{
    SortItem_1405c4590** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_1405c4590** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_1405c4590** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_1405c4590(&self->data[j], &self->data[i]);
    }
    SwapItems_1405c4590(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace f4m_1405c4590

// @f4 0x1405c4660
namespace f4m_1405c4660 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1405c4590(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1405c4660(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1405c4590(sorter, data, low, high);
            if (pivot != 0)
                FUN_1405c4660(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405c4660

// @f4 0x1405c4710
namespace f4m_1405c4710 {
struct SceneObject
{
    void* vtable;
    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    SceneObject* parent;
};

struct NodeSearch;

bool FUN_1405c33f0(NodeSearch* search, const SceneObject* node);

SceneObject* FUN_1405c4710(SceneObject* node, NodeSearch* search)
{
    SceneObject* result = 0;
    if (node)
    {
        result = FUN_1405c33f0(search, node) ? FUN_1405c4710(node->parent, search) : node;
    }
    return result;
}
}   // namespace f4m_1405c4710

// @f4 0x1405c4770
namespace f4m_1405c4770 {
// A node in the managed list; its successor link sits at offset 0x30.
struct ListNode {
    char pad[0x30];
    ListNode* next;
};

// The owning container: a lock word, a held block, and the list head.
struct Owner {
    char pad0[8];
    uint32_t field8;
    uint32_t padC;
    void* field10;
    ListNode* head;
};

void FUN_1405c47d0(Owner* self, void* block, void* arg, bool flag);
void FUN_141b138c0(Owner* self, ListNode* node);

void FUN_1405c4770(Owner* self, void* arg, bool flag) {
    FUN_1405c47d0(self, &self->field10, arg, flag);
    if (flag) {
        ListNode* node = self->head;
        while (node) {
            ListNode* old = node;
            node = node->next;
            FUN_141b138c0(self, old);
        }
    }
    self->field8 = 0;
}
}   // namespace f4m_1405c4770

// @f4 0x1405c47d0
namespace f4m_1405c47d0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_1405c47d0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_1405c47d0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_1405c47d0(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1405c47d0

// @f4 0x1405c48d0
namespace f4m_1405c48d0 {
struct ScatterEntry_1405c48d0
{
    unsigned int key;
    float value;
    ScatterEntry_1405c48d0* next;
};

struct ExtractValueFunctor_1405c48d0
{
    float* pValue;
    bool operator()(const float& v) { *pValue = v; return true; }
};

struct ScatterKernel_1405c48d0
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry_1405c48d0* pTerminator;

    bool FUN_1405c48d0(ScatterEntry_1405c48d0* apTable, unsigned int auiHashValue,
                       const unsigned int& arKey, ExtractValueFunctor_1405c48d0& arFunctor);
};

// addr: 0x1405c48d0
// src: PC_PDB_2019 0x1405c48d0
// src: public symbol name, PC_PDB_2019 0x1405c48d0
bool ScatterKernel_1405c48d0::FUN_1405c48d0(ScatterEntry_1405c48d0* apTable, unsigned int auiHashValue,
                                            const unsigned int& arKey, ExtractValueFunctor_1405c48d0& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry_1405c48d0* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry_1405c48d0* pPrev = 0;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(pEntry->value);
                    if (bRemoved) {
                        ScatterEntry_1405c48d0* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            pEntry->next = 0;
                        } else {
                            pEntry->next = 0;
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace f4m_1405c48d0

// @f4 0x1405c49b0
namespace f4m_1405c49b0 {
struct ScatterTableEntry1405c49b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405c49b0* next;
};

struct ScatterTable1405c49b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405c49b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405c49b0(ScatterTable1405c49b0* table, ScatterTableEntry1405c49b0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405c49b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405c49b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405c49b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c49b0

// @f4 0x1405c4a90
namespace f4m_1405c4a90 {
struct ScatterTableEntry1405c4a90
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405c4a90* next;
};

struct ScatterTable1405c4a90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405c4a90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405c4a90(ScatterTable1405c4a90* table, ScatterTableEntry1405c4a90* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405c4a90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405c4a90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405c4a90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4a90

// @f4 0x1405c4b70
namespace f4m_1405c4b70 {
struct ScatterEntry_1405c4b70 {
    uint32_t key;
    uint32_t val;
    uint8_t padVal[32];
    ScatterEntry_1405c4b70* next;
};

struct OutFunctor_1405c4b70 {
    uint32_t* outVal;
};

struct ScatterTable_1405c4b70 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_1405c4b70* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1405c4b70* entries, uint32_t hash, const uint32_t& key, OutFunctor_1405c4b70& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x1405c4b70
bool ScatterTable_1405c4b70::ConditionalRemoveAt(ScatterEntry_1405c4b70* entries, uint32_t hash, const uint32_t& key, OutFunctor_1405c4b70& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1405c4b70* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_1405c4b70* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    (void)out;
                    ScatterEntry_1405c4b70* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_1405c4b70), next, sizeof(ScatterEntry_1405c4b70));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4b70

// @f4 0x1405c4c40
namespace f4m_1405c4c40 {
struct ScatterEntry {
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
};

bool FUN_1405c4c40(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key)
{
    bool removed = false;
    if (entries) {
        ScatterEntry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next) {
            const void* wanted = key;
            ScatterEntry* previous = 0;
            do {
                if (entry->key == wanted) {
                    ScatterEntry* successor = entry->next;
                    removed = true;
                    if (successor == table->chainEnd) {
                        if (previous)
                            previous->next = table->chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), successor, sizeof(*entry));
                        successor->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4c40

// @f4 0x1405c4d10
namespace f4m_1405c4d10 {
extern "C" {
    int __fastcall FUN_1405c3020(void* ctx, uint32_t key, float val, bool* removeFlag);
    void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry_1405c4d10 {
    uint32_t key;
    float val;
    Entry_1405c4d10* next;
};

struct Table_1405c4d10 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_1405c4d10* sentinel;
    uint64_t pad18;
    Entry_1405c4d10* entries;
    void ForEachRemovable(void* ctx);
};

// Iterates scatter-table float entries with a visitor callback and erases flagged items.
// src: PC_PDB_2019 0x1405c4d10
void Table_1405c4d10::ForEachRemovable(void* ctx) {
    Entry_1405c4d10* cur = 0;
    Entry_1405c4d10* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c4d10* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        cont = FUN_1405c3020(ctx, cur->key, cur->val, &removeItem);
        if (removeItem) {
            Entry_1405c4d10* next = cur->next;
            if (next) {
                Entry_1405c4d10* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    Entry_1405c4d10* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1405c4d10

// @f4 0x1405c4e80
namespace f4m_1405c4e80 {
extern "C" {
void* __fastcall FUN_140604490(void* owner, uint32_t key);
void* __fastcall FUN_140606590(void* owner, uint32_t key);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1405c4e80
    void PruneMissingMorphs(void*** ctx);
};
void IterTable::PruneMissingMorphs(void*** ctx) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        if (!FUN_140604490(**ctx, k) && !FUN_140606590(**ctx, k)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1405c4e80
