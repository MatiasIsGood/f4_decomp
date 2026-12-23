// src/f4staging/f4blk_140410000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140419010
namespace f4m_140419010 {
struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamEngine {
    uint64_t unk00;
    uint64_t pending;
    StreamHeader* header;
    uint32_t used;
};

void FUN_140421930(StreamHeader* header, StreamEngine* engine);

struct StreamPair {
    int32_t FUN_140419010(const StreamSource* source);

    StreamHeader* header;
    StreamEngine* engine;
};

// Resets the stream from source; returns whether nothing is pending.
int32_t StreamPair::FUN_140419010(const StreamSource* source) {
    int32_t result = 1;
    if (source) {
        StreamHeader* current = header;
        void* buffer = source->buffer;
        uint32_t bits = source->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        StreamHeader* h = header;
        StreamEngine* e = engine;
        e->header = h;
        e->used = 0;
        FUN_140421930(h, e);
        result = e->pending == 0;
    }
    return result;
}
}   // namespace f4m_140419010

// @f4 0x1404190b0
namespace f4m_1404190b0 {
struct ContainerItem {
    uint32_t count;
    uint32_t pad04;
    void* object;
};

struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class BGSInventoryItem {
public:
    void* object;
    InventoryStack* stackData;

    void Set(void* apObject, uint32_t auiCount) {
        object = apObject;
        if (stackData) {
            stackData->count = (auiCount < 1) ? 1 : auiCount;
        }
    }

    int32_t GetInventoryValue(bool abIncludeMods) const;
};

struct TotalValueCapture {
    int32_t& totalValue;
};

struct InventoryValueFunctor {
    BGSInventoryItem& item;
    TotalValueCapture* capture;

    uint32_t FUN_1404190b0(const ContainerItem* containerItem) const;
};

// src: reasoned
uint32_t InventoryValueFunctor::FUN_1404190b0(const ContainerItem* containerItem) const {
    if (containerItem) {
        item.Set(containerItem->object, containerItem->count);
        BGSInventoryItem& invItem = item;
        int32_t& total = capture->totalValue;
        total += invItem.GetInventoryValue(true);
    }
    return 1;
}
}   // namespace f4m_1404190b0

// @f4 0x140419130
namespace f4m_140419130 {
bool FUN_1401a6c20(void* item, int flags);
int FUN_1404281f0(void* container, void* item);

int FUN_140419130(void** container, void* item)
{
    if (FUN_1401a6c20(item, 0))
        return FUN_1404281f0(*container, item);
    return 1;
}
}   // namespace f4m_140419130

// @f4 0x140419190
namespace f4m_140419190 {
void FUN_140424370(void*, void*);

int FUN_140419190(void* apArg1, void* apArg2)
{
    FUN_140424370(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140419190

// @f4 0x1404191e0
namespace f4m_1404191e0 {
struct Form {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70();
    virtual uint32_t GetFlags();

    uint8_t pad8[0x12];
    uint8_t type;
};

struct Node {
    uint8_t pad0[0x20];
    uint32_t count;
};

struct Slot {
    Form* form;
    Node* node;
};

struct Src {
    uint32_t count;
    uint8_t pad4[0x4];
    Form* form;
};

struct Ctx {
    Slot* slot;
    uint32_t* out;
};

bool FUN_1401a6c20(Slot* a, int b);

uint32_t FUN_1404191e0(Ctx* ctx, Src* src)
{
    if (src) {
        Slot* slot = ctx->slot;
        uint32_t count = src->count;
        slot->form = src->form;
        Node* node = slot->node;
        if (node) {
            if (count < 1)
                count = 1;
            node->count = count;
        }
        Slot* s = ctx->slot;
        uint32_t* out = ctx->out;
        if (s->form) {
            if (FUN_1401a6c20(s, 0)) {
                Form* form = s->form;
                uint32_t type = form->type;
                if (type != 0x22 && (uint32_t)(type - 0x2b) > 1) {
                    *out |= form->GetFlags();
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1404191e0

// @f4 0x140419310
namespace f4m_140419310 {
struct ItemForm;
struct Inventory;
struct StackData;

struct ItemStack
{
    void* vtable;
    StackData* extraData;
    ItemStack* next;
    uint32_t stackId;
    uint32_t stackFlags;
    uint32_t count;
};

struct InventoryItem
{
    ItemForm* form;
    ItemStack* stack;

    void Set(ItemForm* itemForm, uint32_t count)
    {
        form = itemForm;
        if (stack)
        {
            stack->count = count < 1 ? 1 : count;
        }
    }
};

struct InventoryTarget
{
    bool includeFlaggedStacks;
    Inventory* inventory;
};

struct ItemVisitor
{
    InventoryItem* item;
    InventoryTarget* target;
};

struct ItemRecord
{
    uint32_t count;
    ItemForm* form;
};

bool FUN_1401a6c20(InventoryItem* item, uint32_t stackIndex);
void FUN_1401aba00(Inventory* inventory, InventoryItem* item);

uint32_t FUN_140419310(ItemVisitor* visitor, const ItemRecord* record)
{
    if (record)
    {
        visitor->item->Set(record->form, record->count);
        InventoryTarget* target = visitor->target;
        InventoryItem* item = visitor->item;
        if (target->includeFlaggedStacks || !FUN_1401a6c20(item, 0))
        {
            FUN_1401aba00(target->inventory, item);
        }
    }
    return 1;
}
}   // namespace f4m_140419310

// @f4 0x1404193b0
namespace f4m_1404193b0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1401ab2c0(void*, void*);
int FUN_1404193b0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1401ab2c0(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1404193b0

// @f4 0x140419410
namespace f4m_140419410 {
// Linked entry with three type bits at +0x24.
struct ListNode {
    void* unk00;
    void* unk08;
    ListNode* next;  // +0x10
    void* unk18;
    uint32_t unk20;
    uint8_t flags;   // +0x24
};

// Keyed item holding a list of entries.
struct KeyedItem {
    void* key;
    ListNode* entries;  // +0x08
};

bool FUN_1401a6c20(KeyedItem* item, bool strict);

// Search state: the key, how many entries to skip (-1 = any) and whether a typed entry was found.
struct EntrySearch {
    void* key;
    int32_t skip;
    bool found;  // +0x0C
};

struct EntrySearchVisitor {
    EntrySearch* search;

    int FUN_140419410(KeyedItem* item);
};

// Visits an item: for the searched key, walks its entries counting down skip, then records whether the entry is typed.
int EntrySearchVisitor::FUN_140419410(KeyedItem* item) {
    if (FUN_1401a6c20(item, false)) {
        EntrySearch* state = search;
        int result = 1;
        if (item->key == state->key) {
            ListNode* node = item->entries;
            int last;
            do {
                if (!node)
                    break;
                int visit = 1;
                bool any = state->skip == -1;
                if (!any && state->skip != 0) {
                    --state->skip;
                } else {
                    state->found = (node->flags & 7) != 0;
                    if (state->found || !any)
                        visit = 0;
                }
                last = visit;
                node = node->next;
            } while (last == 1);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140419410

// @f4 0x1404194d0
namespace f4m_1404194d0 {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

void FUN_14041fa30(Type2_0*, unsigned __int64, Type2_0*, unsigned int);

unsigned int FUN_1404194d0(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apArg1->u0;
	apThis->p0->u0 = apArg1->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	FUN_14041fa30(apThis->p0, apThis->u8, v0, v3);
	return 1;
	}
	return 1;
}
}   // namespace f4m_1404194d0

// @f4 0x140419550
namespace f4m_140419550 {
// Real name: <lambda_63fc9b834b1d800de286947d5b4937f8>::operator()  // src: PC_PDB_2019 0x140419550
// Field and parameter names from the PDB 1.10.155 decompilation of TESObjectREFR.cpp.
// Copies the referenced form into the inventory item, clamps the stack count to at
// least one, and walks the item's extra lists when the two forms are identical.

struct StackData_140419550
{
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct InventoryItem_140419550
{
    void* pObject;
    StackData_140419550* spStackData;
};

struct FindRefFunctor_140419550
{
    struct RefData_140419550
    {
        uint8_t pad[0xe0];
        void* pObjectReference;
    }* rRef;
};

struct FindRefLambda_140419550
{
    InventoryItem_140419550* ritem;
    FindRefFunctor_140419550* arFunctor;
};

struct ContainerObject_140419550
{
    uint32_t i_count;
    uint8_t pad[4];
    void* pObj;
};

void FUN_14041fc80(InventoryItem_140419550* item, FindRefFunctor_140419550* functor);

uint32_t FUN_140419550(FindRefLambda_140419550* closure, ContainerObject_140419550* container)
{
    uint32_t result = 1;
    do
    {
        if (container == nullptr)
            break;

        InventoryItem_140419550* ritem = closure->ritem;
        void* form = container->pObj;
        uint32_t i_count = container->i_count;
        ritem->pObject = form;

        StackData_140419550* pPtr = ritem->spStackData;
        if (pPtr != nullptr)
        {
            if (i_count < 1)
                i_count = 1;
            pPtr->uiCount = i_count;
        }

        InventoryItem_140419550* current = closure->ritem;
        if (current->pObject == closure->arFunctor->rRef->pObjectReference)
        {
            FUN_14041fc80(current, closure->arFunctor);
            result = 0;
        }
    } while (0);
    return result;
}
}   // namespace f4m_140419550

// @f4 0x140419640
namespace f4m_140419640 {
struct Limit_140419640
{
    char pad00[0x20];
    uint32_t value;         // 0x20
};

struct Target_140419640
{
    void* pointer;          // 0x00
    Limit_140419640* limit; // 0x08
};

struct Source_140419640
{
    uint32_t count;         // 0x00
    uint32_t pad04;
    void* pointer;          // 0x08
};

struct Temp_140419640
{
    char pad[0x10];
};

struct Result_140419640;
Result_140419640* FUN_1401a5eb0(Temp_140419640* out, Target_140419640* target);
int FUN_140417af0(void* owner, Result_140419640* result);

struct Holder_140419640
{
    Target_140419640* target;   // 0x00
    void* owner;                // 0x08

    int FUN_140419640(Source_140419640* src);
};

int Holder_140419640::FUN_140419640(Source_140419640* src)
{
    int result = 1;
    if (src)
    {
        Target_140419640* t = target;
        uint32_t count = src->count;
        t->pointer = src->pointer;
        if (t->limit)
            t->limit->value = count < 1 ? 1 : count;
        Temp_140419640 tmp;
        result = FUN_140417af0(owner, FUN_1401a5eb0(&tmp, target));
    }
    return result;
}
}   // namespace f4m_140419640

// @f4 0x1404196c0
namespace f4m_1404196c0 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Node_1404196c0
{
    char pad00[0x10];
    Node_1404196c0* next;       // 0x10
    char pad18[0x24 - 0x18];
    uint32_t flags;             // 0x24
};

struct Entry_1404196c0
{
    void* key;                  // 0x00
    Node_1404196c0* node;       // 0x08
};

struct Search_1404196c0
{
    void* key;                  // 0x00
    uint32_t index;             // 0x08
    uint32_t counter;           // 0x0c
};

struct Visitor_1404196c0
{
    Search_1404196c0* search;   // 0x00

    int FUN_1404196c0(Entry_1404196c0* entry);
};

int Visitor_1404196c0::FUN_1404196c0(Entry_1404196c0* entry)
{
    if (HasIndexedStackActivity(entry, 0)) {
        Search_1404196c0* s = search;
        int result = 1;
        if (entry->key == s->key) {
            Node_1404196c0* node = entry->node;
            do {
                if (!node) break;
                if (node->flags & 7)
                    s->index = s->counter;
                else
                    ++s->counter;
                node = node->next;
            } while (s->index == 0xffffffff);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_1404196c0

// @f4 0x140419760
namespace f4m_140419760 {
struct Inner_140419760
{
    uint8_t pad[0x20];
    uint32_t value;
};

struct Key_140419760
{
    uint8_t pad[0x14];
    uint32_t id;
};

struct Ctx_140419760
{
    Key_140419760* key;
    Inner_140419760* inner;
};

struct Node_140419760
{
    uint32_t id;
    uint8_t flag;
    uint8_t done;
};

struct Args_140419760
{
    Ctx_140419760* ctx;
    Node_140419760* node;
};

struct Elem_140419760
{
    uint32_t count;
    Key_140419760* key;
};

void FUN_14041fb30(Ctx_140419760* ctx, Node_140419760* node);

int FUN_140419760(Args_140419760* args, Elem_140419760* e)
{
    int result = 1;
    if (e)
    {
        Ctx_140419760* ctx = args->ctx;
        Key_140419760* key = e->key;
        uint32_t count = e->count;
        ctx->key = key;
        if (ctx->inner)
            ctx->inner->value = count < 1 ? 1 : count;
        Node_140419760* node = args->node;
        ctx = args->ctx;
        if (ctx->key->id == node->id)
        {
            node->done = 1;
        }
        else if (node->flag == 0)
        {
            FUN_14041fb30(ctx, node);
        }
        result = node->done == 0;
    }
    return result;
}
}   // namespace f4m_140419760

// @f4 0x140419810
namespace f4m_140419810 {
// src: PDB 1.10.155
struct TESBoundObject {
    char pad0[0x1a];
    unsigned char cFormType;
};

struct ContainerItemExtra;

struct ContainerObject {
    int count;
    TESBoundObject* obj;
    ContainerItemExtra* itemExtra;
};

struct CountInventoryFunctor {
    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

struct BGSInventoryItem {
    struct Stack {
        char pad0[0x20];
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* spStackData;
};

int FUN_140421870(BGSInventoryItem* item, CountInventoryFunctor* functor);

// Counts one container object's single stack into the shared count functor.
// src: PC_PDB_2019 0x140419810 (<lambda_1ebd4f6f68f7d468a14da7caac5dc4b8>::operator())
struct ForEachContainerObjectLambda {
    BGSInventoryItem* ritem;
    CountInventoryFunctor* arFunctor;

    int operator()(ContainerObject* apContObj);
};

int ForEachContainerObjectLambda::operator()(ContainerObject* apContObj)
{
    if (apContObj) {
        BGSInventoryItem* item = this->ritem;
        TESBoundObject* object = apContObj->obj;
        unsigned int count = apContObj->count;
        item->pObject = object;
        BGSInventoryItem::Stack* stack = item->spStackData;
        if (stack != nullptr) {
            if (count < 1)
                count = 1;
            stack->uiCount = count;
        }

        BGSInventoryItem* stackItem = this->ritem;
        CountInventoryFunctor* functor = this->arFunctor;
        object = stackItem->pObject;
        if (object->cFormType != 56) {
            functor->pObject = object;
            FUN_140421870(stackItem, functor);
            functor->pObject = nullptr;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140419810

// @f4 0x140419920
namespace f4m_140419920 {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;
struct Type4_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

struct Type4_8
{
	unsigned char u0;
};

unsigned char FUN_1401a6d20(Type2_0*, unsigned int, Type2_0*, unsigned int);

unsigned int FUN_140419920(Object* apThis, Arg1* apArg1)
{
	unsigned int v6;
	v6 = 1;
	if (apArg1)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apArg1->u0;
	apThis->p0->u0 = apArg1->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	Type4_8* v4 = apThis->p8;
	unsigned char r0 = FUN_1401a6d20(apThis->p0, 0x88, v0, v3);
	unsigned int v5;
	v5 = 1;
	if ((unsigned char)r0)
	{
	v4->u0 = 1;
	v5 = 0;
	}
	v6 = v5;
	}
	return v6;
}
}   // namespace f4m_140419920

// @f4 0x140419be0
namespace f4m_140419be0 {
// src: PC_PDB_2019 0x140419be0 (declaration types; members are read and written at byte offsets)

struct TESForm140419be0
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140419be0 : TESForm140419be0
{
};

struct TESObjectMISC140419be0 : TESBoundObject140419be0
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray140419be0;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t FUN_140154f60(void* array, const TESForm140419be0* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t FUN_14041a1f0(ComponentArray140419be0& array, TESForm140419be0* const& form);

// TESContainer::ContainerObject
struct ContainerObject140419be0
{
    uint32_t count;                 // 00
    TESBoundObject140419be0* obj;   // 08
};

struct CountHolder140419be0
{
    uint8_t unk00[0x20];
    uint32_t count;  // 20
};

// The object currently visited and where its count goes.
struct CurrentItem140419be0
{
    TESBoundObject140419be0* obj;  // 00
    CountHolder140419be0* holder;  // 08

    void Set(TESBoundObject140419be0* object, uint32_t count)
    {
        obj = object;
        if (holder) {
            holder->count = count < 1 ? 1 : count;
        }
    }
};

// Inner lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent140419be0
{
    TESForm140419be0*& component;
    ComponentArray140419be0& result;

    uint32_t operator()(TESBoundObject140419be0* const& item)
    {
        TESForm140419be0* form = item;
        TESObjectMISC140419be0* misc = (form && form->formType == TESObjectMISC140419be0::kFormType)
            ? form->As<TESObjectMISC140419be0>() : 0;
        if (misc && FUN_140154f60(misc->componentData, component)) {
            FUN_14041a1f0(result, item);
        }
        return 1;  // continue
    }
};

// Lambda over container entries: record the entry, then run the collector on its object.
struct VisitContainerObject140419be0
{
    CurrentItem140419be0& current;
    CollectItemsWithComponent140419be0& collect;

    uint32_t FUN_140419be0(ContainerObject140419be0* entry);
};

uint32_t VisitContainerObject140419be0::FUN_140419be0(ContainerObject140419be0* entry)
{
    if (entry) {
        current.Set(entry->obj, entry->count);
        collect(current.obj);
    }
    return 1;
}
}   // namespace f4m_140419be0

// @f4 0x140419cb0
namespace f4m_140419cb0 {
extern "C" uint32_t FUN_1401a61d0(void* obj);

struct LambdaStackForm {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct LambdaStackCount {
    uint8_t pad00[0x20];
    uint32_t count;
};

struct LambdaStackEntry {
    uint32_t count;
    LambdaStackForm* form;
};

struct LambdaHolder {
    LambdaStackForm* form;
    LambdaStackCount* count;
};

struct LambdaGuard {
    uint8_t pad00[0xf8];
    uint64_t value;
};

struct LambdaCounterBlock {
    LambdaGuard* guard;
    uint32_t* counter;
};

struct LambdaContext {
    LambdaHolder* holder;
    LambdaCounterBlock* counterBlock;
};

// src: PC_PDB_2019 0x140419cb0
uint32_t FUN_140419cb0(LambdaContext* context, LambdaStackEntry* entry)
{
    if (entry) {
        LambdaHolder* holder = context->holder;
        LambdaStackForm* form = (LambdaStackForm*)entry->form;
        uint32_t count = entry->count;
        holder->form = form;
        LambdaStackCount* stackCount = holder->count;
        if (stackCount) {
            if (count < 1) {
                count = 1;
            }
            stackCount->count = count;
        }
        LambdaCounterBlock* block = context->counterBlock;
        LambdaHolder* holderAgain = context->holder;
        if (block->guard->value != 0 || holderAgain->form->formType != 0x38) {
            uint32_t* counter = block->counter;
            *counter += FUN_1401a61d0(holderAgain);
        }
    }
    return 1;
}
}   // namespace f4m_140419cb0

// @f4 0x140419dc0
namespace f4m_140419dc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
};

unsigned char FUN_14014f320(void*);
unsigned int FUN_1401a61d0(void*);

int FUN_140419dc0(Object* apArg1, Object2* apArg2)
{
    int value7 = 1;
    if (apArg2 != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apArg2->m0;
        value->m0 = apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object5* value4 = apArg1->m8;
        int value6 = 1;
        if ((FUN_14014f320(value3->m0)) != 0)
        {
            unsigned int result = FUN_1401a61d0(value3);
            (&value4->m0)[0]->m0 = (int)result;
            value6 = 0;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace f4m_140419dc0

// @f4 0x140419ea0
namespace f4m_140419ea0 {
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
int FUN_140419ea0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140419ea0

// @f4 0x140419fa0
namespace f4m_140419fa0 {
extern "C" void FUN_1400ba4a0(void* self, void* arg, uint8_t flag);

struct Outer_140419fa0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Inner_140419fa0 {
    uint8_t* unk00;
    uint8_t* unk08;
};

extern "C" uint8_t FUN_140419fa0(Outer_140419fa0* self, void** arg)
{
    uint8_t* p = static_cast<uint8_t*>(self->unk10);
    FUN_1400ba4a0(self->unk08, arg, *p);
    Inner_140419fa0* inner = static_cast<Inner_140419fa0*>(self->unk00);
    uint8_t** slot = reinterpret_cast<uint8_t**>(inner->unk08);
    uint8_t* target = *slot;
    uint8_t* flagPtr = inner->unk00;
    *flagPtr = (*arg == target) ? 1 : 0;
    return (*inner->unk00 != 0) ? 1 : 0;
}
}   // namespace f4m_140419fa0
