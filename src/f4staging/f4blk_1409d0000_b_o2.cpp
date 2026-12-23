// src/f4staging/f4blk_1409d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x1409db000
namespace f4m_1409db000 {
class ValueOwner;
class PassedValue;

void FUN_1409db020(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409db000(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409db020(owner, &copy);
}
}   // namespace f4m_1409db000

// @f4 0x1409db020
namespace f4m_1409db020 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_1409db020 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1409db020 {
    uint32_t formId;    
    uint16_t unk04;     
    uint8_t unk06;      
    uint8_t unk07;      
};

struct FormRecord_1409db020 {
    void* unk00;        
    void* unk08;        
    uint32_t flags;     
    uint32_t unk14;     
    uint16_t unk18;     
    uint8_t unk1a;      
};

struct Inner_1409db020 {
    void** unk00;       
    void** unk08;       
    void** unk10;       
};

struct Context_1409db020 {
    uint8_t* unk00;     
    Inner_1409db020* unk08;   
};

struct TableOwner_1409db020 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1409db020* table;   
};

bool FUN_1402f3360(FormRecord_1409db020* record, void* a, int c, void* b);
void FUN_14003bf70(void* a, FormRecord_1409db020* record, int b, uint8_t c, uint8_t d);

void FUN_1409db020(void* object, void* contextPtr)
{
    TableOwner_1409db020* owner = (TableOwner_1409db020*)object;
    Context_1409db020** context = (Context_1409db020**)contextPtr;
    RecordTable_1409db020* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1409db020* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1409db020*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1409db020* entry = &entries[index];
        FormRecord_1409db020* record = (FormRecord_1409db020*)FUN_14003ca20(entry->formId);
        if (record == 0)
            continue;

        Context_1409db020* ctx = *context;
        if (entry->unk06 != 0)
            continue;
        if (*ctx->unk00 != 0)
        {
            uint32_t flags = record->flags;
            if ((uint8_t)(flags >> 7) & 1)
                continue;
        }

        Inner_1409db020* inner = ctx->unk08;
        if (FUN_1402f3360(record, *inner->unk00, 0, *inner->unk08))
        {
            FUN_14003bf70(*inner->unk10, record, 0, 1, 1);
        }
    }
}
}   // namespace f4m_1409db020

// @f4 0x1409db130
namespace f4m_1409db130 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1409d3d10(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1409db130(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1409d3d10(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409db130

// @f4 0x1409db220
namespace f4m_1409db220 {
// The target's name is unknown; no RTTI or string in the executable identifies it.
// FUN_1409db220 (standards Q9).

namespace {

struct Record {
    uint32_t data;
};

struct Entry {
    uint32_t id;
    uint8_t type;
    uint8_t reserved0;
    uint8_t flags;
    uint8_t reserved1;
};

struct Table {
    uint8_t* data;
    uint32_t first;
};

struct Inner {
    uint8_t enabled;
};

struct Holder {
    Inner* inner;
    void* sink;
};

struct Flags {
    uint8_t padding[0x10];
    uint32_t bits;
};

} // namespace

extern "C" {
void* FUN_14003ca20(uint32_t id);
uint32_t FUN_1409d4d40(void* sink, void* object, uint8_t type);
}

void FUN_1409db220(void* owner, void* arg2)
{
    Table* table = *reinterpret_cast<Table**>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    if (!table)
        return;

    uint8_t* base = table->data;
    uint32_t count;
    uint8_t* entries;

    if (base)
    {
        uint8_t* rec = base + table->first;
        if (rec)
        {
            uint32_t total = 0;
            uint32_t seen = 0;
            while (seen < 1)
            {
                const Record* r = reinterpret_cast<const Record*>(rec);
                uint8_t marker = reinterpret_cast<const uint8_t*>(r)[3];
                if (marker == 0)
                {
                    entries = base + total;
                    count = (r->data >> 3) & 0x1fffff;
                    goto found;
                }
                if (marker == 0xff)
                    break;
                total += r->data & 0xffffff;
                ++seen;
                rec += 4;
            }
        }
    }
    entries = 0;
    count = 0;

found:
    for (uint32_t i = 0; i < count; ++i)
    {
        const Entry* e = reinterpret_cast<const Entry*>(entries) + i;
        void* object = FUN_14003ca20(e->id);
        if (!object)
            continue;
        Holder* holder = *reinterpret_cast<Holder**>(arg2);
        if (e->flags != 0)
            continue;
        if (holder->inner->enabled)
        {
            uint8_t bit = (uint8_t)(reinterpret_cast<const Flags*>(object)->bits >> 7);
            if ((bit & 1) != 0) continue;
        }
        uint8_t type = e->type;
        if (!FUN_1409d4d40(holder->sink, object, type))
            break;
    }
}
}   // namespace f4m_1409db220

// @f4 0x1409db310
namespace f4m_1409db310 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1409d3e50(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1409db310(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1409d3e50(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409db310

// @f4 0x1409db430
namespace f4m_1409db430 {
struct TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t ui;
        int32_t i;
        float f;
    };
}

template <typename T1, typename T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct FormValueAccumulator
{
    TESForm* const& targetForm;
    float& totalValue;
    bool& foundMatch;

    BSContainer::ForEachResult operator()(const TESForm* apForm, BGSTypedFormValuePair::SharedVal aVal) const
    {
        if (targetForm == apForm)
        {
            totalValue += static_cast<float>(aVal.ui);
            foundMatch = true;
        }
        return foundMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <typename T>
struct BSTArray
{
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ptr = 0) : p(ptr) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    T* pData;
    uint32_t uiAllocSize;
    uint32_t uiReserved;
    uint32_t uiSize;

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

namespace BGSTypedFormValuePair
{
    // src: PC_PDB_2019 0x1409db430
    void ForEachPair(
        const FormValueAccumulator& arFunc,
        const BSTArray<BSTTuple<TESForm*, SharedVal> >* apPairs)
    {
        if (apPairs)
        {
            for (const auto& rPair : *apPairs)
            {
                if (arFunc(rPair.first, rPair.second) == BSContainer::kStop)
                {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1409db430

// @f4 0x1409db540
namespace f4m_1409db540 {
struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    ListNode* next; // +0x10
    uint64_t unk18;
    uint32_t unk20;
    uint8_t flags; // +0x24
};

struct ListOwner {
    uint64_t unk00;
    ListNode* head; // +0x08
};

// Walks a chain of nodes, counting those whose low flag bits are clear
// until a node with one of those bits set is reached or the chain ends.
int FUN_1409db540(ListOwner* owner, int** counter) {
    int result = 1;
    ListNode* node = owner->head;
    do {
        if (!node) break;
        bool b = (node->flags & 7) != 0;
        if (!b) {
            ++**counter;
        }
        node = node->next;
        result = !b;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1409db540

// @f4 0x1409db580
namespace f4m_1409db580 {
// addr: 0x1409db580
// src: reasoned from the lambda body and the inventory stack list layout

struct Stack1409db580
{
    char pad0[0x10];
    Stack1409db580* next;      // +0x10
    void* extra;               // +0x18
};

struct Item1409db580
{
    void* obj;
    Stack1409db580* stacks;    // +8
};

struct Lambda1409db580
{
    void** pList;              // +0
    int* pFlag;                // +8
    Item1409db580* item;       // +0x10
    int* pCount;               // +0x18
};

extern "C" bool FUN_1400828b0(void*, void*);
extern "C" char* FUN_1401a7c70(Item1409db580*, unsigned int);

int FUN_1409db580(Item1409db580* self, Lambda1409db580* fn)
{
    int r = 1;
    Stack1409db580* s = self->stacks;
    do
    {
        if (!s)
            break;
        if (*fn->pList && FUN_1400828b0(*fn->pList, s->extra))
        {
            *fn->pFlag = 0;
        }
        else
        {
            char* st = FUN_1401a7c70(fn->item, 0);
            if (*(unsigned int*)(st + 0x20) > 1)
            {
                *fn->pCount = 0;
                *fn->pFlag = 0;
            }
        }
        if (*fn->pFlag == 1)
            ++*fn->pCount;
        r = *fn->pFlag;
        s = s->next;
    } while (r == 1);
    return r;
}
}   // namespace f4m_1409db580

// @f4 0x1409db610
namespace f4m_1409db610 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over QueueAddonsFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct QueueAddonsFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over QueueAddonsFunctor has
// no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<QueueAddonsFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_1409d76c0(QueueAddonsFunctor& functor) const;
};

class BGSKeyword;
class TBO_InstanceData;

// src: PDB 1.10.155 (the virtual destructor)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases); private stand-ins until include/ has them
class TESForm : public BaseFormComponent
{
    uint8_t unknown008[0x18];
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};

class BGSEquipType : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBipedObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBlockBashData : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* FUN_1401e2a10();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonQueuer
{
    ReequipAddonQueuer(TESObjectARMO*& parmor, QueueAddonsFunctor& functor) : parmor(parmor), functor(functor) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(FUN_1401e2a10(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->FUN_1409d76c0(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    QueueAddonsFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonQueuer>(const ReequipAddonQueuer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_1409db610

// @f4 0x1409dba70
namespace f4m_1409dba70 {
// src: PDB 1.10.155 (BGSInventoryItem, BGSInventoryItem::Stack)
struct BGSInventoryItem_Stack;

struct BGSInventoryItem_Stack {
	char pad00[0x10];
	BGSInventoryItem_Stack* spNextStack; // +0x10
};

struct BGSInventoryItem {
	void* pObject;                       // +0x00
	BGSInventoryItem_Stack* spStackData; // +0x08 (BSTSmartPointer pPtr)
};

// src: PDB 1.10.155 (lambda functor layout from pseudocode)
struct FUN_1409dba70_Functor {
	BGSInventoryItem* arMovedItem; // +0x00
	uint32_t* containerResult;     // +0x08
	uint32_t* uistackcount;        // +0x10
};

// src: PDB 1.10.155 (BGSInventoryItem::Stack::operator==)
extern "C" bool FUN_1401a5900(BGSInventoryItem_Stack* left, BGSInventoryItem_Stack* right);

// src: PDB 1.10.155 (BGSInventoryItem::ForEachStack<<lambda_8668ebd2aa7400067419c532a6b8e0de>>)
__int64 FUN_1409dba70(BGSInventoryItem* self, FUN_1409dba70_Functor* arFunctor)
{
	BGSInventoryItem_Stack* pStack = self->spStackData;
	__int64 result = 1;

	do {
		if (pStack == nullptr) {
			break;
		}
		BGSInventoryItem_Stack* movedStack = arFunctor->arMovedItem->spStackData;
		if (FUN_1401a5900(movedStack, pStack)) {
			*arFunctor->containerResult = 0;
		} else {
			++*arFunctor->uistackcount;
		}
		pStack = pStack->spNextStack;
		result = *arFunctor->containerResult;
	} while ((unsigned int)result == 1);

	return result;
}
}   // namespace f4m_1409dba70

// @f4 0x1409dbb30
namespace f4m_1409dbb30 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one ForEachArmorAddonToBeReequipped's lambda over the inventory items passes to this ForEachStack
// instance, for ForEachArmorAddonToBeReequipped's instance over SetAddonTextureDegradeFunctor.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

namespace
{
struct SetAddonTextureDegradeFunctor;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types); ForEach's instance over
// SetAddonTextureDegradeFunctor has no map name and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray::ForEach<SetAddonTextureDegradeFunctor> (src: PDB 1.10.155)
    BSContainer::ForEachResult FUN_1409d7730(SetAddonTextureDegradeFunctor& functor) const;
};

class BGSKeyword;
class TBO_InstanceData;

// src: PDB 1.10.155 (the virtual destructor)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases); private stand-ins until include/ has them
class TESForm : public BaseFormComponent
{
    uint8_t unknown008[0x18];
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
    uint8_t unknown020[0x48];
};

class TESFullName : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESRaceForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class TESEnchantableForm : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class TESBipedModelForm : public BaseFormComponent
{
    uint8_t unknown008[0x100];
};

class BGSEquipType : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBipedObjectForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

class BGSBlockBashData : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (bases, HasKeyword); a private stand-in until include/ has it
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

private:
    uint8_t unknown010[0x10];
};

class TESDescription : public BaseFormComponent
{
    uint8_t unknown008[0x10];
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, the nested addon type, ModelArray, GetModelArray); a private stand-in until include/ has it
class TESObjectARMO : public TESBoundObject,
                      public TESFullName,
                      public TESRaceForm,
                      public TESEnchantableForm,
                      public BGSDestructibleObjectForm,
                      public BGSPickupPutdownSounds,
                      public TESBipedModelForm,
                      public BGSEquipType,
                      public BGSBipedObjectForm,
                      public BGSBlockBashData,
                      public BGSKeywordForm,
                      public TESDescription,
                      public BGSInstanceNamingRulesForm
{
public:
    struct ArmorAddon;

    const BSTArray<ArmorAddon, BSTArrayHeapAllocator>* GetModelArray() const { return &ModelArray; }

private:
    uint8_t unknown250[0x58];
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    uint8_t unknown2c0[0x20];
};

// PowerArmor::GetArmorKeyword (src: PDB 1.10.155)
BGSKeyword* FUN_1401e2a10();

// src: PDB 1.10.155 (members, the nested stack with its flags, its virtual destructor, members, QNext, IsFlagSet and
// IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_INDEX_1 = 0,
            INV_SLOT_INDEX_2 = 1,
            INV_SLOT_INDEX_3 = 2,
            INV_EQUIP_STATE_LOCKED = 3,
            INV_SHOULD_EQUIP = 4,
            INV_TEMPORARY = 5,
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        bool IsFlagSet(Flag aeFlag) const { return (usFlags & (1 << aeFlag)) != 0; }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0xC];
        unsigned short usFlags;
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachArmorAddonToBeReequipped's lambda, which passes the armor's addons to the
// functor for every stack that should be equipped, or is equipped while the armor lacks the power armor keyword
struct ReequipAddonDegradeSetter
{
    ReequipAddonDegradeSetter(TESObjectARMO*& parmor, SetAddonTextureDegradeFunctor& functor)
        : parmor(parmor), functor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsFlagSet(BGSInventoryItem::Stack::INV_SHOULD_EQUIP) ||
            (arStack.IsEquipped() && parmor && !parmor->HasKeyword(FUN_1401e2a10(), 0)))
        {
            if (parmor)
            {
                const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* modelArray = parmor->GetModelArray();
                if (modelArray)
                    modelArray->FUN_1409d7730(functor);
            }
        }
        return BSContainer::Continue;
    }

    TESObjectARMO*& parmor;
    SetAddonTextureDegradeFunctor& functor;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<ReequipAddonDegradeSetter>(
    const ReequipAddonDegradeSetter& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_1409dbb30

// @f4 0x1409dbbd0
namespace f4m_1409dbbd0 {
class BSExtraData;
class TBO_InstanceData;
class BGSMod;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
    void* vtable;
    uint32_t uiSlots;
};

class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void FUN_1409db020(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

struct lambda_1409dbbd0 {
    BSContainer::ForEachResult operator()(Stack& arStack) const;
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};


__forceinline BSContainer::ForEachResult lambda_1409dbbd0::operator()(Stack& arStack) const
{
    BGSObjectInstance* pInstance = rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &rIgnoredInstance || rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { rModList, pInstanceData, rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            FUN_1409db020(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}

struct InventoryItem {
    void* pObject;
    Stack* pStackData;
};

BSContainer::ForEachResult FUN_1409dbbd0(InventoryItem* apItem, const lambda_1409dbbd0& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    Stack* pStack = apItem->pStackData;
    while (eResult == BSContainer::FER_CONTINUE && pStack) {
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace f4m_1409dbbd0

// @f4 0x1409dbd10
namespace f4m_1409dbd10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409dbd10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409dbd10* FUN_1409dbd10();
};

extern void FUN_141b10d00(void*);

Cls1409dbd10* Cls1409dbd10::FUN_1409dbd10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409dbd10

// @f4 0x1409dbd40
namespace f4m_1409dbd40 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1409dbd40(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbd40

// @f4 0x1409dbdb0
namespace f4m_1409dbdb0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1409dbdb0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbdb0

// @f4 0x1409dbe20
namespace f4m_1409dbe20 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* FUN_1409dbe20(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409dbe20

// @f4 0x1409dbe90
namespace f4m_1409dbe90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409dbe90 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409dbe90* FUN_1409dbe90();
};

extern void FUN_141b10d00(void*);

Cls1409dbe90* Cls1409dbe90::FUN_1409dbe90()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409dbe90

// @f4 0x1409dbec0
namespace f4m_1409dbec0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1409dbec0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbec0

// @f4 0x1409dbf30
namespace f4m_1409dbf30 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_1409dbf30(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbf30

// @f4 0x1409dbfa0
namespace f4m_1409dbfa0 {
// BSTArrayBase constructor (zeroes the size).
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
// Allocates room for the first count items through the functor (does nothing for zero).
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// One 16-byte element.
struct ScrapArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapEntryArray* FUN_1409dbfa0(uint32_t count);
};

// Constructs an empty scrap-heap array with room reserved for count entries.
ScrapEntryArray* ScrapEntryArray::FUN_1409dbfa0(uint32_t count) {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(ScrapArrayEntry));
    return this;
}
}   // namespace f4m_1409dbfa0
