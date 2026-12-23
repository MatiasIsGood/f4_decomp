// src/f4staging/f4blk_140410000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"

// @f4 0x14041e040
namespace f4m_14041e040 {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct ContainerObject
{
    uint32_t count;
    uint32_t pad04;
    TESBoundObject* obj;
};

struct InventoryStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class BGSInventoryItem
{
public:
    TESBoundObject* object;
    InventoryStack* stackData;

    uint32_t SumStackCounts() const;
};

struct RefTarget
{
    uint64_t unk00[31];
    void* fieldF8;
};

struct CountOwner
{
    RefTarget* ref;
    uint32_t* total;
};

struct ContainerVisitor
{
    BGSInventoryItem* item;
    CountOwner* owner;

    BSContainer::ForEachResult operator()(ContainerObject* entry) const
    {
        uint32_t count = entry->count;
        BGSInventoryItem* localItem = item;
        localItem->object = entry->obj;
        if (localItem->stackData)
        {
            localItem->stackData->count = count < 1 ? 1 : count;
        }
        CountOwner* localOwner = owner;
        BGSInventoryItem* itemArg = item;
        if (localOwner->ref->fieldF8 || itemArg->object->formType != 0x38)
        {
            *localOwner->total += itemArg->SumStackCounts();
        }
        return BSContainer::kContinue;
    }
};

class TESContainer
{
public:
    uint64_t baseFormComponent;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x14041e040
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerVisitor& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* entry = pContainerObjectsA[i];
        if (entry)
        {
            if (arFunc(entry) == BSContainer::kAbort)
            {
                return BSContainer::kAbort;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14041e040

// @f4 0x14041e0f0
namespace f4m_14041e0f0 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct StackNode
{
	unsigned char pad[0x20];
	unsigned int value;
};

struct BGSInventoryItem;

struct CountInventoryFunctor
{
	void* current;
};

struct BGSInventoryItem
{
	void* form;
	StackNode* stack;

	BSContainer::ForEachResult FUN_140421870(CountInventoryFunctor& functor);
};

struct Form
{
	unsigned char pad[0x1a];
	unsigned char formType;
};

struct Entry
{
	unsigned int count;
	unsigned int pad;
	void* form;
};

struct Closure
{
	BGSInventoryItem* item;
	CountInventoryFunctor* functor;
};

struct Container
{
	unsigned char pad[8];
	Entry** entries;
	unsigned int count;
};

BSContainer::ForEachResult FUN_14041e0f0(Container* self, Closure* closure)
{
	for (unsigned int i = 0; i < self->count; ++i)
	{
		Entry* entry = self->entries[i];
		if (!entry)
			continue;

		BGSInventoryItem* item = closure->item;
		CountInventoryFunctor* functor = closure->functor;
		unsigned int amount = entry->count;
		item->form = entry->form;
		if (item->stack)
		{
			if (amount < 1u)
				amount = 1u;
			item->stack->value = amount;
		}

		item = closure->item;
		functor = closure->functor;
		if (((Form*)item->form)->formType != 0x38)
		{
			functor->current = item->form;
			item->FUN_140421870(*functor);
			functor->current = 0;
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_14041e0f0

// @f4 0x14041e1a0
namespace f4m_14041e1a0 {
// src: PC_PDB_2019 0x14041e1a0 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and runs FindFormIDFunctor on it; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

class FindFormIDFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunc) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: PC_PDB_2019 (FindFormIDFunctor)
class FindFormIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject->formID == uiFormID)
            bFound = true;
        else if (!bSkipExtraLists)
            arItem.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t uiFormID;       // 00
    bool bSkipExtraLists;    // 04
    bool bFound;             // 05
};

// The lambda of the caller: captures the temporary item and the functor by reference.  Reasoned name.
struct ForEachContainerObjectFindFormID
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rFunctor(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    FindFormIDFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectFindFormID>(const ForEachContainerObjectFindFormID&);
}   // namespace f4m_14041e1a0

// @f4 0x14041e260
namespace f4m_14041e260 {
extern "C" void FUN_14041fa30(void* a, void* b);

struct Cls_14041e260 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
    uint32_t unk14;
};

struct Node_14041e260 {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct List_14041e260 {
    void* head;
    void* unk08;
};

struct Item_14041e260 {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

extern "C" uint32_t FUN_14041e260(Cls_14041e260* self, List_14041e260* list)
{
    uint32_t ebx = 0;
    uint32_t ebp = 1;
    if (self->count > ebx) {
        do {
            Node_14041e260* node = static_cast<Node_14041e260*>(self->data[ebx]);
            if (node != nullptr) {
                void* rcx = list->head;
                uint32_t edx = node->unk00;
                void* rax = node->unk08;
                void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8);
                *reinterpret_cast<void**>(rcx) = rax;
                if (r8 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    reinterpret_cast<Item_14041e260*>(r8)->unk20 = edx;
                }
                FUN_14041fa30(list->head, list->unk08);
            }
            ++ebx;
        } while (ebx < self->count);
        return ebp;
    }
    return 1;
}
}   // namespace f4m_14041e260

// @f4 0x14041e2f0
namespace f4m_14041e2f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

struct ContainerObject_14041e2f0
{
    uint32_t count;
    uint32_t pad04;
    void* item;
};

struct BGSInventoryStack_14041e2f0
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct BGSInventoryItem_14041e2f0
{
    void* object;
    BGSInventoryStack_14041e2f0* stackData;
};

struct TESBoundObject_14041e2f0
{
    uint8_t unk00[0xe0];
    void* form;
};

struct FindRefFunctor_14041e2f0
{
    TESBoundObject_14041e2f0* ref;
};

BSContainer::ForEachResult FUN_14041fc80(BGSInventoryItem_14041e2f0* item, FindRefFunctor_14041e2f0* functor);

struct Lambda_63fc9b834b1d800de286947d5b4937f8
{
    BGSInventoryItem_14041e2f0* item;
    FindRefFunctor_14041e2f0* functor;

    BSContainer::ForEachResult operator()(ContainerObject_14041e2f0* entry) const
    {
        BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
        if (entry)
        {
            uint32_t count = entry->count;
            BGSInventoryItem_14041e2f0* curItem = item;
            curItem->object = entry->item;
            BGSInventoryStack_14041e2f0* stack = curItem->stackData;
            if (stack)
            {
                if (count < 1)
                {
                    count = 1;
                }
                stack->count = count;
            }
            result = BSContainer::FOR_EACH_CONTINUE;
            if (item->object == functor->ref->form)
            {
                FUN_14041fc80(item, functor);
                result = BSContainer::FOR_EACH_STOP;
            }
        }
        return result;
    }
};

class TESContainer_14041e2f0
{
public:
    void* vtable;
    ContainerObject_14041e2f0** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult FUN_14041e2f0(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc);
};

// src: PC_PDB_2019 0x14041e2f0
BSContainer::ForEachResult TESContainer_14041e2f0::FUN_14041e2f0(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
    for (uint32_t index = 0; index < uiNumContainerObjects; ++index)
    {
        result = arFunc(pContainerObjectsA[index]);
        if (result != BSContainer::FOR_EACH_CONTINUE)
        {
            index = uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace f4m_14041e2f0

// @f4 0x14041e3a0
namespace f4m_14041e3a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The lambda of TESObjectREFR::HasAliasedObject: stops at the first item that is in a quest alias.
struct HasAliasedObjectFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        bool& rbResult = rbAliased;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.HasExtra(EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY))
        {
            rbResult = true;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    bool& rbAliased;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_674b5da7f809830817d51aab7b5088d5
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = Functor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const HasAliasedObjectFunctor Functor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x14041e3a0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_674b5da7f809830817d51aab7b5088d5>(const lambda_674b5da7f809830817d51aab7b5088d5& arFunc);
}   // namespace f4m_14041e3a0

// @f4 0x14041e450
namespace f4m_14041e450 {
struct Form_14041e450
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual uint32_t unk238();

    uint64_t field08;                              
    uint64_t field10;                              
    uint16_t field18;                              
    uint8_t kind;                                
};

struct Weight_14041e450
{
    uint64_t unk00;                              
    uint64_t field08;                              
    uint64_t field10;                              
    uint64_t field18;                              
    uint32_t unk20;                              
};

struct ContainerObject_14041e450
{
    uint32_t count;                              
    uint32_t unk04;                              
    Form_14041e450* form;                        
};

struct Capture_14041e450
{
    Form_14041e450* form;                        
    Weight_14041e450* weight;                    
};

struct ArFunc_14041e450
{
    Capture_14041e450* capture;                  
    uint32_t* flags;                             
};

struct Container_14041e450
{
    void* unk00;                                 
    ContainerObject_14041e450** objects;         
    uint32_t count;                              
    uint32_t unk14;                              
};

bool FUN_1401a6c20(const void* object, uint32_t index);

// src: PC_PDB_2019 0x14041e450
uint32_t FUN_14041e450(Container_14041e450* container, ArFunc_14041e450* arFunc)
{
    uint32_t index = 0;

    for (; index < container->count; ++index)
    {
        ContainerObject_14041e450* object = container->objects[index];
        if (object == 0)
            continue;

        uint32_t objectCount = object->count;
        Capture_14041e450* captureForStore = arFunc->capture;
        Form_14041e450* form = object->form;
        captureForStore->form = form;

        Weight_14041e450* weight = captureForStore->weight;
        if (weight != 0)
        {
            if (objectCount < 1u)
                objectCount = 1u;
            weight->unk20 = objectCount;
        }

        Capture_14041e450* capture = arFunc->capture;
        uint32_t* flags = arFunc->flags;
        if (capture->form == 0)
            continue;

        if (!FUN_1401a6c20(capture, 0))
            continue;

        Form_14041e450* currentForm = capture->form;
        uint32_t kind = currentForm->kind;
        if (kind == 0x22)
            continue;

        uint32_t code = kind - 0x2b;
        if (code <= 1u)
            continue;

        *flags |= currentForm->unk238();
    }

    return 1u;
}
}   // namespace f4m_14041e450

// @f4 0x14041e520
namespace f4m_14041e520 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class ExtraDataList;

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiUnknown0;   // meaning unknown
        unsigned int uiUnknown4;   // meaning unknown
        unsigned int uiUnknown8;   // meaning unknown
        unsigned int uiUnknownC;   // meaning unknown
        unsigned int uiUnknown10;  // meaning unknown
        unsigned int uiUnknown14;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        unsigned int uiUnknown1C;  // meaning unknown
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunc) const;
};

// Layout guessed from the one use site.
class FindOutfitFunctor {
public:
    void* pUnknown0;               // meaning unknown
    TESBoundObject* pFilterObject;  // guess
    bool bFound;                    // guess

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current)
    {
        if (!pFilterObject || pFilterObject == current.pObject)
            current.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

struct lambda_78193e8b5be37364e6f477ea2835835e {
    BGSInventoryItem& item;
    FindOutfitFunctor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.pStackData)
                current.pStackData->uiCount = count < 1 ? 1 : count;
            result = functor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14041e520
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_78193e8b5be37364e6f477ea2835835e&);
}   // namespace f4m_14041e520

// @f4 0x14041e5d0
namespace f4m_14041e5d0 {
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

uint32_t FUN_140428930(void* owner, Target* target);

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
        result = FUN_140428930(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14041e5d0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041e5d0

// @f4 0x14041e660
namespace f4m_14041e660 {
bool FUN_1400989a0(void* item);

// A list node; the head node also carries a use count.
struct Node_14041e660
{
    char pad00[0x10];
    Node_14041e660* next;       // 0x10
    void* item;                 // 0x18
    uint32_t useCount;          // 0x20
};

struct Context_14041e660
{
    uint64_t value;
    Node_14041e660* list;       // 0x08
};

struct Entry_14041e660
{
    uint32_t useCount;
    uint64_t value;             // 0x08
};

// Stores an entry into the context, then looks for a list item that passes FUN_1400989a0.
struct Visitor_14041e660
{
    Context_14041e660* context;
    bool* found;                // 0x08

    int operator()(Entry_14041e660* entry)
    {
        Context_14041e660* target = context;
        uint32_t useCount = entry->useCount;
        target->value = entry->value;
        if (Node_14041e660* head = target->list)
            head->useCount = useCount < 1 ? 1 : useCount;
        bool* result = found;
        int status = 1;
        for (Node_14041e660* node = context->list; status == 1 && node; node = node->next)
        {
            status = 1;
            if (FUN_1400989a0(node->item))
            {
                *result = true;
                status = 0;
            }
        }
        return *result == false;
    }
};

struct EntryArray_14041e660
{
    void* allocator;
    Entry_14041e660** entries;  // 0x08
    uint32_t count;             // 0x10
};

// Visits every non-null entry until the visitor stops; returns 1 when all were visited, 0 when stopped.
int FUN_14041e660(EntryArray_14041e660* array, Visitor_14041e660& visitor)
{
    int result = 1;
    for (uint32_t i = 0; i < array->count; ++i)
    {
        Entry_14041e660* entry = array->entries[i];
        int status = 1;
        if (entry)
            status = visitor(entry);
        result = status;
        if (status != 1)
            i = array->count;
    }
    return result;
}
}   // namespace f4m_14041e660

// @f4 0x14041e750
namespace f4m_14041e750 {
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

uint32_t FUN_140428930(void* owner, Target* target);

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
        result = FUN_140428930(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14041e750(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041e750

// @f4 0x14041e950
namespace f4m_14041e950 {
// src: PC_PDB_2019 0x14041e950 (Shared/TESForms/World/TESObjectREFR.cpp)
// BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda>(const lambda& arFunc), instantiated for the
// worn-item initialisation lambda: each container object is loaded into a scratch inventory item (count at least 1)
// and handed to an InitWornFunctor, whose call operator is inlined. The lambda type is compiler-named and cannot be
// bound, so the instantiation is written as a FUN_ member taking an equivalent named functor.

namespace BSContainer
{
// src: PC_PDB_2019
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESAmmo;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FORM_TYPE
    {
        kARMO = 29,
        kBOOK = 34,
        kLIGH = 43,
        kAMMO = 44
    };

    virtual ~TESForm();

    void* pSourceFiles;               // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

class InitWornFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, reduced)
    class Stack
    {
    public:
        virtual ~Stack();

        void* pNextStack;           // 08
        void* pExtra;               // 10
        void* pReserved;            // 18
        unsigned int iCount;        // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;

    // Reasoned name: points a scratch item at an object and gives its stack the count (at least one).
    void SetObject(TESBoundObject* apObject, unsigned int aiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->iCount = aiCount < 1 ? 1 : aiCount;
    }

    TESBoundObject* pObject;        // 00
    Stack* pStackData;              // 08
};

// src: PC_PDB_2019 (InitWornFunctor, reduced)
class InitWornFunctor
{
public:
    virtual ~InitWornFunctor();

    bool ItemQualifies(const BGSInventoryItem& arItem);

    __forceinline void operator()(const BGSInventoryItem& arItem)
    {
        if (ItemQualifies(arItem))
        {
            bAmmoEquipped = false;
            pItemForm = arItem.pObject;
            if (pItemForm)
            {
                switch (pItemForm->cFormType)
                {
                case TESForm::kARMO:
                case TESForm::kBOOK:
                case TESForm::kLIGH:
                    eItemType = pItemForm->cFormType;
                    arItem.ForEachStack(*this);
                    break;
                case TESForm::kAMMO:
                    (*ppBiped)->SetBipedAmmo((TESAmmo*)pItemForm);
                    bAmmoEquipped = true;
                    break;
                }
            }
        }
    }

    BipedAnim** ppBiped;            // 08
    unsigned int uiSlotMask;        // 10
    unsigned int eItemType;         // 14
    TESBoundObject* pItemForm;      // 18
    bool bFirstPerson;              // 20
    bool bAmmoEquipped;             // 21
};

// src: PC_PDB_2019 (TESContainer::ContainerObject, reduced)
struct ContainerObject
{
    unsigned int iCount;            // 00
    TESBoundObject* pObj;           // 08
};

// The worn-item lambda: its captures, by reference.
struct InitWornContainerObject
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        rItem.SetObject(apObject->pObj, apObject->iCount);
        rFunctor(rItem);
        return BSContainer::kContinue;
    }

    BGSInventoryItem& rItem;
    InitWornFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    virtual ~TESContainer();

    BSContainer::ForEachResult FUN_14041e950(const InitWornContainerObject& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

BSContainer::ForEachResult TESContainer::FUN_14041e950(const InitWornContainerObject& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
        {
            if (arFunc(pObject) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14041e950

// @f4 0x14041ea50
namespace f4m_14041ea50 {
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

uint32_t FUN_140428930(void* owner, Target* target);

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
        result = FUN_140428930(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14041ea50(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041ea50

// @f4 0x14041ec10
namespace f4m_14041ec10 {
struct Cls_14041ec10 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

struct Elem_14041ec10 {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct Outer_14041ec10 {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t FUN_1401a74f0(void* self, uint8_t flag);

extern "C" uint32_t FUN_14041ec10(Cls_14041ec10* self, Outer_14041ec10* outer)
{
    uint32_t ebx = 0;
    if (self->count > ebx) {
        uint32_t ebp = ebx + 1;
        do {
            Elem_14041ec10* elem = static_cast<Elem_14041ec10*>(self->data[ebx]);
            if (elem != nullptr) {
                uint32_t edx = elem->unk00;
                void* rcx = outer->unk00;
                void* rax = elem->unk08;
                *static_cast<void**>(rcx) = rax;
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 8);
                if (rax2 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax2) + 0x20) = edx;
                }
                void* rdx = outer->unk08;
                void* rcx2 = outer->unk00;
                uint32_t* rdi = *reinterpret_cast<uint32_t**>(rdx);
                uint32_t eax = FUN_1401a74f0(rcx2, static_cast<uint8_t>(ebp));
                *rdi += eax;
            }
            ++ebx;
        } while (ebx < self->count);
        return ebp;
    }
    return 1;
}
}   // namespace f4m_14041ec10

// @f4 0x14041ecb0
namespace f4m_14041ecb0 {
// Result of one visit in a for-each walk: stop the walk or go on to the next element.
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct ExtraDataList;

// Reads a 32-bit value from one kind of extra data in the list (0 when the list has none).
uint32_t FUN_14008b800(ExtraDataList* extra);

// One stack of an inventory item: a singly linked list of stacks, each with its own extra data and count.
struct InventoryStack {
    void* unk00;            // 00
    void* unk08;            // 08
    InventoryStack* next;   // 10
    ExtraDataList* extra;   // 18
    uint32_t count;         // 20
};

// An inventory item: the object and its first stack.
struct InventoryItem {
    void* object;               // 00
    InventoryStack* firstStack;  // 08
};

// One entry of a container: how many of which object.
struct ContainerEntry {
    uint32_t count;  // 00
    void* object;    // 08
};

// Finds the stack whose extra data value equals the key.
struct StackSearch {
    uint32_t key;          // 00
    void* foundObject;     // 08
    InventoryItem* item;   // 10
    uint32_t stackIndex;   // 18
    uint32_t stackCount;   // 1C
};

// What each container entry is visited with: a scratch item to fill and the search to run on it.
struct EntryVisitor {
    InventoryItem* item;   // 00
    StackSearch* search;   // 08
};

// A container's entry list.
struct ContainerEntries {
    void* unk00;               // 00
    ContainerEntry** entries;  // 08
    uint32_t entryCount;       // 10
};

// Loads each container entry into the visitor's item (at least one in its first stack) and runs the stack search
// on it; the walk stops at the first entry for which the search finds a stack.
ForEachResult FUN_14041ecb0(ContainerEntries* container, EntryVisitor* visitor)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < container->entryCount; ++i) {
        ContainerEntry* entry = container->entries[i];
        ForEachResult visit = kContinue;
        if (entry) {
            uint32_t count = entry->count;
            InventoryItem* item = visitor->item;
            item->object = entry->object;
            if (item->firstStack) {
                item->firstStack->count = count < 1 ? 1 : count;
            }
            StackSearch* search = visitor->search;
            search->item = visitor->item;
            search->stackIndex = 0;
            ForEachResult step = kContinue;
            InventoryStack* stack = search->item->firstStack;
            while (step == kContinue && stack) {
                if (FUN_14008b800(stack->extra) == search->key) {
                    search->foundObject = search->item->object;
                    search->stackCount = stack->count;
                    step = kStop;
                } else {
                    ++search->stackIndex;
                    search->foundObject = NULL;
                    search->stackCount = 0;
                    step = kContinue;
                }
                stack = stack->next;
            }
            visit = search->foundObject == NULL ? kContinue : kStop;
        }
        result = visit;
        if (result != kContinue) {
            i = container->entryCount;
        }
    }
    return result;
}
}   // namespace f4m_14041ecb0

// @f4 0x14041edc0
namespace f4m_14041edc0 {
struct ListEntry
{
    uint32_t quantity;
    void* object;
};

struct EntryDisplay
{
    void* vtable;
    void* owner;
    void* object;
    void* extraData;
    uint32_t quantity;
};

struct EntrySelection
{
    void* object;
    EntryDisplay* display;

    void SetEntry(void* newObject, uint32_t quantity)
    {
        object = newObject;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct EntryProcessor
{
    void* vtable;
    void* context;
    uint32_t result;
};

void FUN_14041fd20(EntrySelection* selection, EntryProcessor* processor);

struct EntryVisitor
{
    EntrySelection* selection;
    EntryProcessor* processor;

    uint32_t Visit(const ListEntry* entry)
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->SetEntry(entry->object, entry->quantity);
            EntryProcessor* currentProcessor = processor;
            FUN_14041fd20(selection, currentProcessor);
            result = currentProcessor->result;
        }
        return result;
    }
};

struct EntryList
{
    void* owner;
    ListEntry** entries;
    uint32_t count;
};

uint32_t FUN_14041edc0(const EntryList* list, EntryVisitor& visitor)
{
    const uint32_t continueVisiting = 1;
    uint32_t result = continueVisiting;
    for (uint32_t index = 0; index < list->count; ++index)
    {
        result = visitor.Visit(list->entries[index]);
        if (result != continueVisiting)
        {
            index = list->count;
        }
    }
    return result;
}
}   // namespace f4m_14041edc0

// @f4 0x14041ef50
namespace f4m_14041ef50 {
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

uint32_t FUN_140415890(void* owner, Target* target);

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
        result = FUN_140415890(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_14041ef50(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14041ef50

// @f4 0x14041efe0
namespace f4m_14041efe0 {
struct ItemEntry
{
	uint32_t count;
	void* item;
};

struct ItemExtra
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct ItemCursor
{
	void* item;
	ItemExtra* extra;
};

class ItemFunctor
{
public:
	virtual ~ItemFunctor();
	virtual uint32_t Visit(ItemCursor* cursor);
};

struct ItemVisitor
{
	ItemCursor* cursor;
	ItemFunctor* functor;
};

struct ItemEntryArray
{
	void* unk00;
	ItemEntry** entries;
	uint32_t size;
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t FUN_14041efe0(ItemEntryArray* entries, ItemVisitor* visitor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < entries->size; ++i)
	{
		uint32_t visit = 1;
		ItemEntry* entry = entries->entries[i];
		if (entry)
		{
			uint32_t count = entry->count;
			ItemCursor* cursor = visitor->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = visitor->functor->Visit(visitor->cursor);
		}
		result = visit;
		if (result != 1)
			i = entries->size;
	}
	return result;
}
}   // namespace f4m_14041efe0
