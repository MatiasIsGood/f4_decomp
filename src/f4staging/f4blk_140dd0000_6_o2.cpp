// src/f4staging/f4blk_140dd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140dd61d0
namespace f4m_140dd61d0 {
// addr: 0x140dd61d0
// src: PC_PDB_2019 0x140dd61d0
// src: public symbol name, PC_PDB_2019 0x140dd61d0

// scene graph object carrying a collision object
struct ChildObject_140dd61d0
{
    char pad0[0x100];
    void* pCollisionObject;
};

// bhkUtilFunctions::RemovePhysicsSubSystemFromWorld
extern "C" void FUN_141d8bcd0(ChildObject_140dd61d0* apObject);

// BSContainer::ForEachResult
enum ForEachResult_140dd61d0
{
    kStop_140dd61d0 = 0,
    kContinue_140dd61d0 = 1
};

// visitor that removes each child from the physics world and records that it did
struct Functor_140dd61d0
{
    bool* pbResult;

    ForEachResult_140dd61d0 operator()(ChildObject_140dd61d0* apChild) const
    {
        if (apChild && apChild->pCollisionObject)
        {
            FUN_141d8bcd0(apChild);
            *pbResult = true;
        }
        return kContinue_140dd61d0;
    }
};

struct ChildOwner_140dd61d0
{
    char pad0[0x128];
    ChildObject_140dd61d0** ppChildren;
    unsigned short usMaxSize;
    unsigned short usSize;

    // ForEach
    ForEachResult_140dd61d0 FUN_140dd61d0(Functor_140dd61d0& arFunctor);
};

ForEachResult_140dd61d0 ChildOwner_140dd61d0::FUN_140dd61d0(Functor_140dd61d0& arFunctor)
{
    ForEachResult_140dd61d0 eResult = kContinue_140dd61d0;
    for (unsigned int i = 0; eResult == kContinue_140dd61d0; ++i)
    {
        if (i >= usSize)
        {
            break;
        }
        eResult = arFunctor(ppChildren[i]);
    }
    return eResult;
}
}   // namespace f4m_140dd61d0

// @f4 0x140dd6380
namespace f4m_140dd6380 {
struct Item;

struct DisplayQuantity
{
    std::aligned_storage<0x20, 8>::type displayState;
    uint32_t quantity;
};

struct InventorySelection
{
    Item* item;
    DisplayQuantity* display;

    void Set(Item* selectedItem, uint32_t quantity)
    {
        item = selectedItem;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct InventoryEntry
{
    uint32_t quantity;
    Item* item;
};

struct InventoryEntries
{
    void* owner;
    InventoryEntry** entries;
    uint32_t count;
};

struct InventoryVisitor;
uint32_t FUN_1401ab280(InventoryVisitor* visitor, InventorySelection* selection);

struct EntryVisit
{
    InventorySelection* selection;
    InventoryVisitor* visitor;

    uint32_t Visit(const InventoryEntry* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->Set(entry->item, entry->quantity);
            result = FUN_1401ab280(visitor, selection);
        }
        return result;
    }
};

uint32_t FUN_140dd6380(const InventoryEntries* inventory, const EntryVisit* visit)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        result = visit->Visit(inventory->entries[index]);
        if (result != 1)
        {
            index = inventory->count;
        }
    }
    return result;
}
}   // namespace f4m_140dd6380

// @f4 0x140dd6410
namespace f4m_140dd6410 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
 // ABI view of TESForm virtual slot48, until the full shared interface is available.
 bool IsMagicItem()const {typedef bool(*Call)(const TESForm*);return reinterpret_cast<Call>((*reinterpret_cast<void* const* const*>(this))[48])(this);}
};
class TESBoundObject:public TESForm {};
class MagicItem:public TESBoundObject {
public:
 // ABI view of MagicItem virtual slot113, verified against the current class vtables.
 bool IsFood()const {typedef bool(*Call)(const MagicItem*);return reinterpret_cast<Call>((*reinterpret_cast<void* const* const*>(this))[113])(this);}
};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source callback and its reference captures.
struct FindFoodObject {
 TESBoundObject*& food;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject*& foodOutput=food;
  TESBoundObject* object=item.pObject;
  if(object&&object->IsMagicItem()&&static_cast<MagicItem*>(item.pObject)->IsFood()) {
   foodOutput=item.pObject;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerFoodVisitor {
 BGSInventoryItem& item;FindFoodObject functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140dd6410
// src: reasoned names for the food-object visitor and captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerFoodVisitor>(const ContainerFoodVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}

}   // namespace f4m_140dd6410

// @f4 0x140dd6500
namespace f4m_140dd6500 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESObject:public TESForm {};
class TESBoundObject:public TESObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
    class Stack:public BSIntrusiveRefCounted {
    public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
    unsigned int SumStackCounts()const;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    template<class F>BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};
enum PACKAGE_OBJECT_TYPE {NoPackageObjectType=0};
class TESPackage {
public:
    static bool FormMatchesPackageObjectType(TESForm*,PACKAGE_OBJECT_TYPE);
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm*);
};
class AIProcess {public:void SetItemBeingUsed(TESBoundObject*);};
struct PackageItemCountVisitor {
    TESForm* form;
    PACKAGE_OBJECT_TYPE requestedType;
    int requestedCount;
    AIProcess* process;
    PACKAGE_OBJECT_TYPE matchedType;
    int count;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
        if((form && form==item.pObject) || (!form && requestedType!=NoPackageObjectType && TESPackage::FormMatchesPackageObjectType(item.pObject,requestedType))) {
            count+=item.SumStackCounts();
            if(process)process->SetItemBeingUsed(item.pObject);
            matchedType=TESPackage::GetObjectTypeFromForm(item.pObject);
        }
        return count<requestedCount?BSContainer::kContinue:BSContainer::kStop;
    }
};
struct ContainerPackageItemCountVisitor {
    BGSInventoryItem& item;
    PackageItemCountVisitor& functor;
    BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
        BSContainer::ForEachResult result=BSContainer::kContinue;
        if(entry) {
            unsigned int count=entry->uiCount;
            BGSInventoryItem& current=item;
            current.pObject=entry->pObject;
            if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
            result=functor(item);
        }
        return result;
    }
};
// src: PC_PDB_2019 0x140dd6500
// src: reasoned capture names for matching a package item request and accumulating its count
 template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerPackageItemCountVisitor>(const ContainerPackageItemCountVisitor& arFunc) {
    using namespace BSContainer;
    ForEachResult result=kContinue;
    for(unsigned int i=0;i<uiNumContainerObjects;++i) {
        result=arFunc(pContainerObjectsA[i]);
        if(result!=kContinue)i=uiNumContainerObjects;
    }
    return result;
}





}   // namespace f4m_140dd6500

// @f4 0x140dd6600
namespace f4m_140dd6600 {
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

uint32_t FUN_14071eb10(void* owner, Target* target);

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
        result = FUN_14071eb10(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140dd6600(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140dd6600

// @f4 0x140dd6690
namespace f4m_140dd6690 {
// addr: 0x140dd6690
// src: PC_PDB_2019 0x140dd6690
// src: public symbol name, PC_PDB_2019 0x140dd6690

struct Stack_140dd6690
{
    char pad0[0x20];
    unsigned int uiCount;
};

struct InventoryItem_140dd6690
{
    void* pObject;
    Stack_140dd6690* pStack;
};

extern "C" bool FUN_1401a6c20(const void* apItem, unsigned int auiIndex);
extern "C" unsigned int FUN_1401a61d0(const InventoryItem_140dd6690* apItem);

struct ContainerObject_140dd6690
{
    unsigned int uiCount;
    void* pForm;
};

enum ForEachResult_140dd6690
{
    kStop_140dd6690 = 0,
    kContinue_140dd6690 = 1
};

struct Outer_140dd6690
{
    void** ppTarget;
    bool* pbFound;
    bool* pbActive;
    unsigned short* pusTotal;
};

struct Lambda_140dd6690
{
    InventoryItem_140dd6690* pItem;
    Outer_140dd6690* pOuter;

    ForEachResult_140dd6690 operator()(ContainerObject_140dd6690* apObj) const
    {
        ForEachResult_140dd6690 eResult = kContinue_140dd6690;
        if (apObj)
        {
            unsigned int uiCount = apObj->uiCount;
            InventoryItem_140dd6690* pFirst = pItem;
            pFirst->pObject = apObj->pForm;
            Stack_140dd6690* pStack = pFirst->pStack;
            if (pStack)
            {
                pStack->uiCount = uiCount < 1 ? 1 : uiCount;
            }
            Outer_140dd6690* pO = pOuter;
            InventoryItem_140dd6690* pCur = pItem;
            eResult = kContinue_140dd6690;
            if (pCur->pObject == *pO->ppTarget)
            {
                *pO->pbFound = true;
                *pO->pbActive = FUN_1401a6c20(pCur, 0);
                *pO->pusTotal = (unsigned short)FUN_1401a61d0(pCur);
                eResult = kStop_140dd6690;
            }
        }
        return eResult;
    }
};

struct TESContainer_140dd6690
{
    char pad0[8];
    ContainerObject_140dd6690** ppObjects;
    unsigned int uiNum;

    ForEachResult_140dd6690 FUN_140dd6690(const Lambda_140dd6690& arFunc);
};

ForEachResult_140dd6690 TESContainer_140dd6690::FUN_140dd6690(const Lambda_140dd6690& arFunc)
{
    ForEachResult_140dd6690 eResult = kContinue_140dd6690;
    for (unsigned int i = 0; i < uiNum; ++i)
    {
        eResult = arFunc(ppObjects[i]);
        if (eResult != kContinue_140dd6690)
        {
            i = uiNum;
        }
    }
    return eResult;
}
}   // namespace f4m_140dd6690

// @f4 0x140dd6770
namespace f4m_140dd6770 {
struct Inner_140dd6770
{
    uint8_t pad[0x20];
    uint32_t value;
};

struct Ctx_140dd6770
{
    void* key;
    Inner_140dd6770* inner;
};

struct Node_140dd6770
{
    void* key;
    uint32_t count;
    uint8_t done;
};

struct Args_140dd6770
{
    Ctx_140dd6770* ctx;
    Node_140dd6770* node;
};

struct Elem_140dd6770
{
    uint32_t count;
    void* key;
};

void FUN_140dd8b30(Ctx_140dd6770* ctx, Node_140dd6770* node);

struct List_140dd6770
{
    uint8_t pad00[8];
    Elem_140dd6770** data;
    uint32_t size;

    int FUN_140dd6770(Args_140dd6770* args);
};

int List_140dd6770::FUN_140dd6770(Args_140dd6770* args)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i)
    {
        Elem_140dd6770* e = data[i];
        int r = 1;
        if (e)
        {
            Ctx_140dd6770* ctx = args->ctx;
            void* key = e->key;
            uint32_t count = e->count;
            ctx->key = key;
            if (ctx->inner)
                ctx->inner->value = count < 1 ? 1 : count;
            Node_140dd6770* node = args->node;
            ctx = args->ctx;
            if (ctx->key == node->key)
            {
                if (node->count != 0)
                    FUN_140dd8b30(ctx, node);
                else
                    node->done = 1;
            }
            r = node->done == 0;
        }
        result = r;
        if (r != 1)
            i = size;
    }
    return result;
}
}   // namespace f4m_140dd6770

// @f4 0x140dd6830
namespace f4m_140dd6830 {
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
uint32_t FUN_140dd6830(ItemEntryArray* entries, ItemVisitor* visitor)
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
}   // namespace f4m_140dd6830

// @f4 0x140dd68d0
namespace f4m_140dd68d0 {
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

uint32_t FUN_140de67e0(void* owner, Target* target);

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
        result = FUN_140de67e0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140dd68d0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140dd68d0

// @f4 0x140dd6960
namespace f4m_140dd6960 {
class TESForm
{
public:
    virtual void ClearForm();
};

struct Enchantment;
class TESEnchantableForm
{
public:
    virtual void ClearEnchantment();

    Enchantment* enchantment;
};

struct ExtraDataList;
struct EnchantmentList
{
    Enchantment** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Enchantment** GetIterator(uint32_t index)
    {
        Enchantment** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct EnchantmentSource
{
    virtual void Delete();
    virtual void Load();
    virtual void Save();
    virtual void Reset();
    virtual void Attach();
    virtual void Detach();
    virtual void Refresh();
    virtual EnchantmentList* GetEnchantments();
};

EnchantmentSource* FUN_14008a430(ExtraDataList* extraData);
Enchantment* FUN_140098fd0(ExtraDataList* extraData);
void FUN_140078140(Enchantment* enchantment);

void FUN_140dd6960(TESForm* form, ExtraDataList* extraData, EnchantmentSource* source)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (!enchantable)
        return;

    if (!source && extraData)
        source = FUN_14008a430(extraData);
    if (source)
    {
        EnchantmentList* list = source->GetEnchantments();
        if (list)
        {
            Enchantment** entry = list->GetIterator(0);
            Enchantment** end = list->GetIterator(list->count);
            while (entry != end)
            {
                if (*entry)
                    FUN_140078140(*entry);
                ++entry;
            }
        }
    }

    Enchantment* enchantment = enchantable->enchantment;
    if (!enchantment && extraData)
        enchantment = FUN_140098fd0(extraData);
    if (enchantment)
        FUN_140078140(enchantment);
}
}   // namespace f4m_140dd6960

// @f4 0x140dd6a30
namespace f4m_140dd6a30 {
class TESForm;
class TESEnchantableForm
{
public:
    virtual void v0();
    void* field08;      // 0x08
};

struct ItemList_140dd6a30
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

class Provider_140dd6a30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual ItemList_140dd6a30* GetItems();
};

void FUN_140078140(void* item);
Provider_140dd6a30* FUN_14008a430(void* a);
void* FUN_140098fd0(void* a);

class TESForm
{
public:
    virtual void v0();
};

void FUN_140dd6a30(TESForm* form, void* a, Provider_140dd6a30* provider)
{
    TESEnchantableForm* ench = dynamic_cast<TESEnchantableForm*>(form);
    if (ench)
    {
        if (!provider && a)
            provider = FUN_14008a430(a);
        if (provider)
        {
            ItemList_140dd6a30* list = provider->GetItems();
            if (list)
            {
                void** it = list->begin();
                void** last = list->end();
                for (; it != last; ++it)
                {
                    if (*it)
                        FUN_140078140(*it);
                }
            }
        }
        void* obj = ench->field08;
        if (!obj && a)
            obj = FUN_140098fd0(a);
        if (obj)
            FUN_140078140(obj);
    }
}
}   // namespace f4m_140dd6a30

// @f4 0x140dd6b00
namespace f4m_140dd6b00 {
// src: PC_PDB_2019 0x140dd6b00
// TESEnchantableForm::ForEachEnchantingOnForm<lambda> (Game/AI/Actor.cpp): run a functor on every enchantment of an
// item: the ones of its instance data first, then the form's own (or the extra data's) enchantment. The lambda of
// this instance unloads each enchantment.

class TESFileContainer
{
public:
    void* pArray;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;   // 08
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;        // 1A
};

class MagicItem
{
public:
    void Unload(bool abClearEffects);
};

class EnchantmentItem : public MagicItem
{
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to what is read here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data);
        return p;
    }
    T* end() const
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return p;
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*>* GetEnchantmentArray() const;

    unsigned int uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    EnchantmentItem* GetEnchantment() const;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    template <class F>
    static void ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra, const TBO_InstanceData* apData,
        const F& arFunc);

    EnchantmentItem* pFormEnchanting;   // 08
    unsigned short eCastingType;        // 10
    unsigned short iAmountofEnchantment; // 12
};

template <class F>
void TESEnchantableForm::ForEachEnchantingOnForm(TESForm* apForm, const ExtraDataList* apExtra,
    const TBO_InstanceData* apData, const F& arFunc)
{
    TESEnchantableForm* pEnchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEnchantable) {
        if (!apData && apExtra)
            apData = apExtra->GetInstanceData();
        if (apData) {
            const BSTArray<EnchantmentItem*>* pEnchantments = apData->GetEnchantmentArray();
            if (pEnchantments) {
                for (EnchantmentItem** it = pEnchantments->begin(), **itEnd = pEnchantments->end(); it != itEnd; ++it)
                    arFunc(*it);
            }
        }

        EnchantmentItem* pEnchantment = pEnchantable->pFormEnchanting;
        if (!pEnchantment && apExtra)
            pEnchantment = apExtra->GetEnchantment();
        if (pEnchantment)
            arFunc(pEnchantment);
    }
}

// The lambda of this instance (in Actor.cpp): unload every enchantment.
struct UnloadEnchantmentFunctor
{
    void operator()(EnchantmentItem* apEnchantment) const
    {
        if (apEnchantment)
            apEnchantment->Unload(true);
    }
};

template void TESEnchantableForm::ForEachEnchantingOnForm<UnloadEnchantmentFunctor>(TESForm* apForm,
    const ExtraDataList* apExtra, const TBO_InstanceData* apData, const UnloadEnchantmentFunctor& arFunc);
}   // namespace f4m_140dd6b00

// @f4 0x140dd6be0
namespace f4m_140dd6be0 {
extern "C" void* FUN_14013f6b0(void* self, uint32_t index);
extern "C" void FUN_140e1c0b0(void* rcx, void* rdx, void* r8, uint32_t r9d, void* stack20, uint32_t stack28, uint8_t stack30, uint8_t stack38, uint8_t stack40, uint8_t stack48, uint64_t stack50);
extern "C" void* DAT_1459d75c8;

struct Cls_140dd6be0 {
    uint32_t flags;
};

struct Cls_140dd6be0_arg {
    void** unk00;
    void* unk08;
};

extern "C" uint32_t FUN_140dd6be0(Cls_140dd6be0* self, Cls_140dd6be0_arg* arg)
{
    uint32_t edi = 0;
    uint32_t ebx = 1;
    do {
        if (self->flags & ebx) {
            void* rax = FUN_14013f6b0(arg->unk08, edi);
            void* rdx = *arg->unk00;
            void* r8 = arg->unk08;
            void* rcx = DAT_1459d75c8;
            FUN_140e1c0b0(rcx, rdx, r8, 1, rax, 0xffffffffU, 0, 0, 1, 0, 0);
        }
        ebx = (ebx << 1) | (ebx >> 31);
        ++edi;
    } while (edi < 3);
    return 1;
}
}   // namespace f4m_140dd6be0

// @f4 0x140dd6c90
namespace f4m_140dd6c90 {
namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kBreak = 1
};
}

typedef volatile long InterlockedLong;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock140dd6c90 {
    BSAutoLock140dd6c90(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock140dd6c90()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), 0, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};

struct BGSEquipIndex140dd6c90 {
    uint32_t index;
};

struct EquippedItemInfo140dd6c90 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct EquippedItem140dd6c90 {
    EquippedItemInfo140dd6c90* info;
    uint8_t pad08[0x10];
    BGSEquipIndex140dd6c90 equipIndex;
    uint8_t pad1c[0xc];
};

struct EquippedItemArray140dd6c90 {
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        EquippedItem140dd6c90* current;
        Iterator(EquippedItem140dd6c90* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        EquippedItem140dd6c90* operator*() const { return current; }
    };

    Iterator begin()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem140dd6c90*>(entries.data));
    }
    Iterator end()
    {
        return Iterator(entryCount.size == 0 ? 0 : static_cast<EquippedItem140dd6c90*>(entries.data) + entryCount.size);
    }
};

struct NiAVObject140dd6c90;

struct Actor140dd6c90 {
    NiAVObject140dd6c90* GetFireNode(BGSEquipIndex140dd6c90 equipIndex) const throw();
};

struct LambdaHolder140dd6c90 {
    Actor140dd6c90* actor;
};

struct Lambda140dd6c90 {
    LambdaHolder140dd6c90* holder;
};

class AIProcess140dd6c90 {
public:
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Lambda140dd6c90& arFunctor) const throw();
};

BSSpinLock* FUN_140e7ace0(const AIProcess140dd6c90* owner) throw();
EquippedItemArray140dd6c90* FUN_140e7ad00(const AIProcess140dd6c90* owner) throw();

extern "C" NiAVObject140dd6c90* FUN_140d979b0(Actor140dd6c90* actor, BGSEquipIndex140dd6c90 equipIndex) throw();

// src: PC_PDB_2019 0x140dd6c90
BSContainer::ForEachResult AIProcess140dd6c90::ForEachEquippedItem(unsigned char aeFormType, const Lambda140dd6c90& arFunctor) const throw()
{
    BSAutoLock140dd6c90 guard(FUN_140e7ace0(this));
    EquippedItemArray140dd6c90* array = FUN_140e7ad00(this);
    BSContainer::ForEachResult result = BSContainer::kBreak;
    if (array) {
        for (EquippedItemArray140dd6c90::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
            EquippedItem140dd6c90* item = *it;
            if (item->info->formType == aeFormType)
                FUN_140d979b0(arFunctor.holder->actor, item->equipIndex);
        }
    }
    return result;
}
}   // namespace f4m_140dd6c90

// @f4 0x140dd6f10
namespace f4m_140dd6f10 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall FUN_140e7ace0(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall FUN_140e7ad00(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dc8ed0(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall FUN_140dd6f10(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = FUN_140e7ace0(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = FUN_140e7ad00(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = FUN_140dc8ed0(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140dd6f10
