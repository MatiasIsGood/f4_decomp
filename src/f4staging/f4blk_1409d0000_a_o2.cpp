// src/f4staging/f4blk_1409d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1409da020
namespace f4m_1409da020 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409da020 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock1409da020* lock) throw();
void FUN_141b10bf0(EntryLock1409da020* lock) throw();

struct ReadLockGuard1409da020 {
    EntryLock1409da020* lock;
    ReadLockGuard1409da020(EntryLock1409da020* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard1409da020()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409da020 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409da020 {
    uint8_t unk00[0x58];
    Entry1409da020* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409da020 lock;

    inline Entry1409da020* Begin() { return !count ? 0 : entries; }
    inline Entry1409da020* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409da020 {
    uint8_t unk00[0xf8];
    EntryList1409da020* list;
};

struct EntryVisitor1409da020;

bool FUN_1401a6c20(Entry1409da020* entry, void* filter) throw();
uint32_t FUN_1409dc5a0(EntryVisitor1409da020* visitor, Entry1409da020* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409da020(EntryOwner1409da020* owner, EntryVisitor1409da020* visitor)
{
    EntryList1409da020* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409da020 guard(&list->lock);
    struct { Entry1409da020* p; } it;
    it.p = list->Begin();
    Entry1409da020* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_1409dc5a0(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409da020

// @f4 0x1409da0d0
namespace f4m_1409da0d0 {
// addr: 0x1409da0d0
// src: public symbol PC_PDB_2019 0x1409da0d0
// TESDataHandler::ForEachFormOfType with a lambda taking TESForm*

enum ForEachResult_1409da0d0
{
    kStop = 0,
    kContinue = 1
};

template <class T>
struct Array_1409da0d0
{
    T* pData;            // 0x00
    uint32_t uiCapacity; // 0x08
    uint32_t uiPad;      // 0x0c
    uint32_t uiSize;     // 0x10

    bool empty() const { return uiSize == 0; }
    struct Iterator_1409da0d0
    {
        T* pCur;

        Iterator_1409da0d0(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        Iterator_1409da0d0& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator_1409da0d0& arOther) const { return pCur != arOther.pCur; }
    };

    Iterator_1409da0d0 begin() { return Iterator_1409da0d0(empty() ? 0 : pData); }
    Iterator_1409da0d0 end() { return Iterator_1409da0d0(empty() ? 0 : pData + uiSize); }
};

struct TESForm_1409da0d0;

struct Pair_1409da0d0
{
    TESForm_1409da0d0* pKey; // 0x00
    void* pValue;            // 0x08
};

struct TESForm_1409da0d0
{
    char pad00[0x10];
    uint32_t uiFlags;  // 0x10
    uint32_t uiFormID; // 0x14
    char pad18[2];
    uint8_t ucFormType; // 0x1a
    char pad1b[0x35];
    Array_1409da0d0<Pair_1409da0d0>* pList; // 0x50
    char pad58[8];
    TESForm_1409da0d0* pLinked; // 0x60

    bool IsDeleted() const { return (uiFlags >> 5) & 1; }
};

struct Lambda_1409da0d0
{
    TESForm_1409da0d0* pKeyword;
    TESForm_1409da0d0** ppOut;

    ForEachResult_1409da0d0 operator()(TESForm_1409da0d0* apForm) const
    {
        TESForm_1409da0d0* pForm = apForm;
        if (pForm->ucFormType == 0x8f && !pForm->IsDeleted())
        {
            Array_1409da0d0<Pair_1409da0d0>* pList = pForm->pList;
            if (pList)
            {
                Array_1409da0d0<Pair_1409da0d0>::Iterator_1409da0d0 kIter = pList->begin();
                if (kIter != pList->end())
                {
                    TESForm_1409da0d0* pKey = (*kIter).pKey;
                    if (pKey && pKey->uiFormID == pKeyword->uiFormID)
                    {
                        TESForm_1409da0d0* pLinked = pForm->pLinked;
                        if (pLinked && pLinked->ucFormType == 0x90)
                            *ppOut = pLinked;
                    }
                }
            }
        }
        return static_cast<ForEachResult_1409da0d0>(*ppOut == 0);
    }
};

class TESDataHandler_1409da0d0
{
public:
    char pad00[0x68];
    Array_1409da0d0<TESForm_1409da0d0*> kFormArrays[1];

    void FUN_1409da0d0(int aeType, Lambda_1409da0d0& arFunc);
};

void TESDataHandler_1409da0d0::FUN_1409da0d0(int aeType, Lambda_1409da0d0& arFunc)
{
    for (TESForm_1409da0d0* pForm : kFormArrays[aeType])
    {
        ForEachResult_1409da0d0 eResult = kContinue;
        if (pForm)
            eResult = arFunc(pForm);
        if (eResult == kStop)
            break;
    }
}
}   // namespace f4m_1409da0d0

// @f4 0x1409da1b0
namespace f4m_1409da1b0 {
struct ListItem;

struct ListItemVisitor {
    int FUN_1409d3700(ListItem* item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ItemLists {
    void FUN_1409da1b0(int list, ListItemVisitor* visitor);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    ItemArray lists[1];
};

// Visits every non-null item of one list until the visitor returns 0.
void ItemLists::FUN_1409da1b0(int list, ListItemVisitor* visitor)
{
    ItemArray& a = lists[list];
    ListItem** it = 0;
    if (a.size) {
        it = (ListItem**)a.data;
    }
    ListItem** end = 0;
    if (a.size) {
        end = (ListItem**)a.data + a.size;
    }
    for (; it != end; ++it) {
        if (*it && !visitor->FUN_1409d3700(*it)) {
            break;
        }
    }
}
}   // namespace f4m_1409da1b0

// @f4 0x1409da220
namespace f4m_1409da220 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1409d5f00(void* context, void* item);

void FUN_1409da220(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1409d5f00(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1409da220

// @f4 0x1409da290
namespace f4m_1409da290 {
struct Item_1409da290;
int FUN_1409d15b0(void* visitor, Item_1409da290* item);

struct ItemList_1409da290
{
    Item_1409da290** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_1409da290** begin() { return size == 0 ? 0 : data; }
    Item_1409da290** end() { return size == 0 ? 0 : data + size; }
};

struct Owner_1409da290
{
    char pad000[0x68];
    ItemList_1409da290 lists[1];    // 0x68, stride 0x18
};

void FUN_1409da290(Owner_1409da290* owner, int listIndex, void* visitor)
{
    ItemList_1409da290& list = owner->lists[listIndex];
    Item_1409da290** it = list.begin();
    Item_1409da290** last = list.end();
    for (; it != last; ++it)
    {
        if (*it && !FUN_1409d15b0(visitor, *it))
            break;
    }
}
}   // namespace f4m_1409da290

// @f4 0x1409da300
namespace f4m_1409da300 {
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

int FUN_1409d4b50(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_1409da300(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_1409d4b50(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_1409da300

// @f4 0x1409da390
namespace f4m_1409da390 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

enum ENUM_FORM_ID
{
    FORM_TYPE_OBJECT_MOD = 0x90,   // 'OMOD'
};

// One required item of a recipe (the form and its count).  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>)
struct RequiredItem
{
    TESForm* pForm;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50, its created item at 0x60)
class BGSConstructibleObject : public TESForm
{
public:
    char cCOBJ[0x50 - sizeof(TESForm)];
    BSTArray<RequiredItem>* pRequiredItems;
    void* pConditions;
    TESForm* pCreatedItem;
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

// The lambda in PowerArmor.cpp that finds the mod a recipe makes from the given item (its first required item).
class lambda_9b9aee67d2484279ab02a0f5cf121028
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (!apForm->IsDeleted())
        {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
            BSTArray<RequiredItem>* pItems = pRecipe->pRequiredItems;
            if (pItems)
            {
                BSTArray<RequiredItem>::const_iterator it = pItems->begin();
                if (it != pItems->end() && it->pForm && it->pForm->iFormID == rpItem->iFormID)
                {
                    TESForm* pCreated = pRecipe->pCreatedItem;
                    if (pCreated && pCreated->cFormType == FORM_TYPE_OBJECT_MOD)
                        rpMod = pCreated;
                }
            }
        }
        return rpMod ? BSContainer::Stop : BSContainer::Continue;
    }

    TESForm* const& rpItem;
    TESForm*& rpMod;
};

// Skips the empty entries of a form array.
template <class F>
struct NonNullFormVisitor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
            return rFunctor(apForm);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Calls the functor for each form of a type until it stops.
// src: PC_PDB_2019 0x1409da390
template <class F>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    const NonNullFormVisitor<F> kVisitor = { arFunc };
    const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
    {
        if (kVisitor(*it) == BSContainer::Stop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<lambda_9b9aee67d2484279ab02a0f5cf121028>(ENUM_FORM_ID aeType,
                                                                                       const lambda_9b9aee67d2484279ab02a0f5cf121028& arFunc);
}   // namespace f4m_1409da390

// @f4 0x1409da460
namespace f4m_1409da460 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:
 unsigned char FormType()const{return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this)+26);}
 unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}
 bool TestFlag(unsigned bit)const{
  // src: PC_PDB_2019 TESForm::iFormFlags16; L0521 measured byte-truncated test.
  unsigned flags=*reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+16);
  unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;
 }
};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace PowerArmor {TESForm* GetFirstRequiredItem(BGSConstructibleObject&);}
class RequiredItemFinder {public:const TESForm*search;TESForm*&found;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1409da460
// lambda_af355c13c65c76f03114d427f24dce2f capture equivalent RequiredItemFinder.
template<>void TESDataHandler::ForEachFormOfType<RequiredItemFinder>(ENUM_FORM_ID type,const RequiredItemFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f&&!form->TestFlag(5)){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created&&created->FormID()==functor.search->FormID()){
     TESForm*required=PowerArmor::GetFirstRequiredItem(*recipe);if(required)functor.found=required;
    }
   }
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1409da460

// @f4 0x1409da510
namespace f4m_1409da510 {
struct Element_1409da510 {
    char pad000[0x16c];
    uint32_t flags; 
    uint32_t kind; 
};

struct Embedded_1409da510 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(int amount, Element_1409da510* element, float value);
};

struct Target_1409da510 {
    char pad000[0x58];
    Embedded_1409da510 sub58; 
};

struct Holder_1409da510 {
    uint64_t unk00; 
    float* values; 
};

struct Source_1409da510 {
    Holder_1409da510* holder; 
    uint32_t* index; 
    Target_1409da510* target; 
};

struct Criteria_1409da510 {
    uint32_t code; 
};

struct Context_1409da510 {
    Criteria_1409da510* criteria; 
    Source_1409da510* source; 
};

struct Entry_1409da510 {
    Element_1409da510** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
    Element_1409da510** begin() const { return !size ? 0 : data; }
    Element_1409da510** end() const { return !size ? 0 : data + size; }
};

struct Collection_1409da510 {
    char pad000[0x68];
    Entry_1409da510 entries[1]; 
};

// src: PC_PDB_2019 0x1409da510
void FUN_1409da510(Collection_1409da510* collection, int index, Context_1409da510* context)
{
    const Entry_1409da510& rArray = collection->entries[index];
    Element_1409da510** begin = rArray.begin();
    Element_1409da510** end = rArray.end();


    for (Element_1409da510** current = begin; current != end; ++current) {
        Element_1409da510* element = *current;
        if (element == 0)
            continue;

        uint32_t code = context->criteria->code;
        if (code != 10 && element->kind != code)
            continue;
        if ((bool)((element->flags >> 1) & 1))
            continue;

        Source_1409da510* source = context->source;
        uint32_t position = *source->index;
        float value = source->holder->values[position];
        if (!(value > 0.0f))
            source->target->sub58.unk30(2, element, value - 1.0f);
        ++*source->index;
    }
}
}   // namespace f4m_1409da510

// @f4 0x1409da600
namespace f4m_1409da600 {
// Scatter table entry: 0x10 bytes // src: reasoned
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

// Scatter table base // src: PDB 1.10.155
struct ScatterTable {
    char pad_00[4];
    uint32_t uiSize;       // +0x04 (number of buckets)
    char pad_08[0x18];
    ScatterEntry* pTable;  // +0x20
};

// Lambda functor (callee) // src: PDB 1.10.155
struct Lambda_Functor;

// Lambda operator() returns int, takes (functor*, key, out_value_ptr) // src: reasoned
int __fastcall FUN_1409d2c70(Lambda_Functor* aFunctor, uint32_t aKey, uint32_t* apValue);

void __fastcall FUN_1409da600(ScatterTable* self, const Lambda_Functor* aFunctor) {
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = self->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    int result;

    if (entries != nullptr) {
        current = entries;
        scanEnd = &entries[self->uiSize];
        while (current < scanEnd ? current->next == end : false) {
            ++current;
        }
    }
    if (self->pTable != nullptr) {
        end = &self->pTable[self->uiSize];
    }

    result = 1;
    while (current != end) {
        if (result != 1) {
            break;
        }
        uint32_t key = current->key;
        uint32_t value = current->value;
        result = FUN_1409d2c70(const_cast<Lambda_Functor*>(aFunctor), key, &value);
        do {
            ++current;
        } while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1409da600

// @f4 0x1409da980
namespace f4m_1409da980 {
// The lambda of PowerArmor::SwitchToPowerArmor passed in by the caller.  src: PDB 1.10.155
struct SwitchToPowerArmorItemFunctor;

// BGSInventoryItem as this unit only passes its pointer around.  src: PDB 1.10.155
struct BGSInventoryItem;

// The plain container of a reference without an inventory list.  src: PDB 1.10.155
struct TESContainer;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>, the item array of an inventory list.  src: PDB 1.10.155
struct InventoryItemArray {
    void* items;
    uint32_t capacity;
    uint32_t size;
    char pad70[0x10];
};

// The members of BGSInventoryList this function touches.  src: PDB 1.10.155
struct BGSInventoryList {
    char pad58[0x58];
    InventoryItemArray DataA;  // +0x58
    BSSpinLock RWLock;         // +0x78
};

// The members of TESObjectREFR this function touches.  src: PDB 1.10.155
struct TESObjectREFR {
    char padF8[0xF8];
    BGSInventoryList* pInventoryList;  // +0xF8
};

// The lambda installed over a plain container: the scratch item plus the caller's functor.
struct ContainerItemFunctor {
    BGSInventoryItem* ritem;                            // the item the container list is visited with
    const SwitchToPowerArmorItemFunctor* arFunctor;     // forwarded to the array visit
};

BGSInventoryItem* FUN_1401a5f80();  // BGSInventoryItem::GetScratchItem  // src: PDB 1.10.155
TESContainer* FUN_1404011f0(TESObjectREFR* apRefr);  // TESObjectREFR::HasContainer  // src: PDB 1.10.155
void FUN_1409d8380(InventoryItemArray* apItems, const SwitchToPowerArmorItemFunctor* apFunctor);
// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SwitchToPowerArmor lambda>  // src: PDB 1.10.155
void FUN_1409d9a50(TESContainer* apContainer, ContainerItemFunctor* apFunctor);
// TESContainer::ForEachContainerObject<ForEachInventoryItem lambda>  // src: PDB 1.10.155
void FUN_141b10930(BSSpinLock* apLock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void FUN_141b10bf0(BSSpinLock* apLock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// Visits every inventory item of a reference: the real inventory list under a read lock, or the scratch
// item of the plain container as one entry.  // src: PDB 1.10.155
void FUN_1409da980(TESObjectREFR* apRefr, const SwitchToPowerArmorItemFunctor* arFunctor,
                   bool abSkipIfOriginalContainer)
{
    BGSInventoryList* pInventoryList = apRefr->pInventoryList;
    if (pInventoryList != nullptr) {
        BSSpinLock* pRWLock = &pInventoryList->RWLock;
        FUN_141b10930(pRWLock);
        FUN_1409d8380(&pInventoryList->DataA, arFunctor);
        if (pRWLock != nullptr) {
            FUN_141b10bf0(pRWLock);
        }
    } else if (!abSkipIfOriginalContainer) {
        TESContainer* pContainer = FUN_1404011f0(apRefr);
        if (pContainer != nullptr) {
            ContainerItemFunctor arFunc;
            arFunc.ritem = FUN_1401a5f80();
            arFunc.arFunctor = arFunctor;
            FUN_1409d9a50(pContainer, &arFunc);
        }
    }
}
}   // namespace f4m_1409da980

// @f4 0x1409dacf0
namespace f4m_1409dacf0 {
class BGSKeyword;
class TBO_InstanceData;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(class TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent, class TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm : public BaseFormComponent
{
public:
    unsigned char pad08[0x12];
    unsigned char formType;  // 0x1a
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& arFunc) const;

    BGSKeyword** pKeywordsA;     // 0x10
    unsigned int uiNumKeywords;  // 0x18
};

class TESObjectARMO : public TESForm
{
public:
    unsigned char pad20[0x1e8];
    BGSKeywordForm keywordForm;  // 0x208
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> outfitItems;  // 0x20
};

// The lambda in PowerArmor.cpp: looks for an outfit armor that has the keyword and returns the frame armor if one does.
struct FindFrameArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        const BSTArray<TESForm*, BSTArrayHeapAllocator>* pItems = &poutfit->outfitItems;
        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), itEnd = pItems->end(); it != itEnd; ++it)
        {
            TESForm* pItem = *it;
            if (pItem->formType == 0x1d && static_cast<TESObjectARMO*>(pItem)->keywordForm.HasKeyword(apKeyword, 0))
            {
                bFound = true;
                break;
            }
        }
        bfoundFrame = bFound;
        if (bfoundFrame)
            preturnArmor = apFrameArmor;
        return bfoundFrame ? BSContainer::kStop : BSContainer::kContinue;
    }

    BGSOutfit*& poutfit;
    bool& bfoundFrame;
    TESObjectARMO*& preturnArmor;
    TESObjectARMO*& apFrameArmor;
};

// src: PC_PDB_2019 0x1409dacf0
template <>
void BGSKeywordForm::ForEachKeyword<FindFrameArmorFunctor>(const FindFrameArmorFunctor& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == BSContainer::kStop)
            i = uiNumKeywords;
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace f4m_1409dacf0

// @f4 0x1409dae60
namespace f4m_1409dae60 {
struct Container_1409dae60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();   
    void* field08;
    void** items;                 
    uint32_t count;               
};

struct Context_1409dae60 {
    void* outPtr;                 
    void** srcPtr;                
    void** flagPtr;               
    uint8_t* flag;                
};

void* FUN_1401e2a30();
bool FUN_140400050(void* a, void* b);

void FUN_1409dae60(Container_1409dae60* container, Context_1409dae60* context)
{
    for (uint32_t i = 0; i < container->count; ++i) {
        void* item = container->items[i];
        if (item != FUN_1401e2a30() && FUN_140400050(context->outPtr, item)) {
            *context->srcPtr = *context->flagPtr;
            *context->flag = 1;
        }
        if (*context->flag)
            i = container->count;
    }

    void* current = container->unk38();
    if (current != 0 && current != FUN_1401e2a30() && FUN_140400050(context->outPtr, current)) {
        *context->srcPtr = *context->flagPtr;
        *context->flag = 1;
    }
}
}   // namespace f4m_1409dae60

// @f4 0x1409daf20
namespace f4m_1409daf20 {
extern "C" uint64_t FUN_140569070(uint32_t a, uint16_t b);

struct Cls_1409daf20 {
    uint16_t* data;
    uint32_t unk08;
};

struct Cls_1409daf20_b {
    void* unk00;
    uint8_t* flag;
};

struct Cls_1409daf20_c {
    uint8_t unk00[0xc0];
    uint16_t unk_c0;
};

extern "C" void FUN_1409daf20(Cls_1409daf20* self, Cls_1409daf20_b* other)
{
    uint32_t i = 0;
    if (self->unk08 <= i) {
        return;
    }
    do {
        uint16_t* data = self->data;
        uint16_t v = data[i];
        uint64_t rdi = FUN_140569070(2, v);
        Cls_1409daf20_c* p = *reinterpret_cast<Cls_1409daf20_c**>(other->unk00);
        uint64_t rax = FUN_140569070(2, p->unk_c0);
        if (rdi == rax) {
            *other->flag = 1;
        }
        if (*other->flag != 0) {
            break;
        }
        ++i;
    } while (i < self->unk08);
}
}   // namespace f4m_1409daf20

// @f4 0x1409dafa0
namespace f4m_1409dafa0 {
class ValueOwner;
class PassedValue;

void FUN_1409db220(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409dafa0(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409db220(owner, &copy);
}
}   // namespace f4m_1409dafa0

// @f4 0x1409dafc0
namespace f4m_1409dafc0 {
class ValueOwner;
class PassedValue;

void FUN_1409db130(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409dafc0(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409db130(owner, &copy);
}
}   // namespace f4m_1409dafc0

// @f4 0x1409dafe0
namespace f4m_1409dafe0 {
struct MaterialData;
struct MaterialVisitor;

void FUN_1409db310(MaterialData* data, MaterialVisitor* const& visitor);

void FUN_1409dafe0(MaterialData* data, MaterialVisitor* visitor)
{
    MaterialVisitor* activeVisitor = visitor;
    FUN_1409db310(data, activeVisitor);
}
}   // namespace f4m_1409dafe0
