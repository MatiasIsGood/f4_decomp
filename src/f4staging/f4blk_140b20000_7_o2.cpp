// src/f4staging/f4blk_140b20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <cstdint>
#include "BSTArray.h"
#include <BSTArray.h>

// @f4 0x140b272e0
namespace f4m_140b272e0 {
template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T>
class BSScrapArray {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
};

class BGSKeyword {};

class BGSInventoryItem {
public:
    class Stack;
    Stack const* GetStackAt(unsigned int index) const;
};

namespace UIUtils {
bool ShouldShowModSlot(BGSKeyword const* keyword, BGSInventoryItem const* item,
                       BGSInventoryItem::Stack const* stack,
                       BSScrapArray<NiPointer<TESObjectREFR>> const& refs);
}

class FormRef {
public:
    unsigned int unk0;
    unsigned int unk4;
    unsigned int flags;
    unsigned int unkC;
    void* value;
};

class LambdaState {
public:
    bool* result;
    BGSInventoryItem** item;
    FormRef* form;
    BSScrapArray<NiPointer<TESObjectREFR>>* refs;
};

bool FUN_140b272e0(LambdaState* self, BGSKeyword const* keyword) {
    FormRef* form = self->form;
    void* idPtr;
    if ((form->flags & 0x80000000u) != 0)
        idPtr = reinterpret_cast<char*>(form) + 0x10;
    else
        idPtr = form->value;
    unsigned short index = *static_cast<unsigned short*>(idPtr);

    BGSInventoryItem::Stack const* stack = (*self->item)->GetStackAt(index);

    bool show = UIUtils::ShouldShowModSlot(keyword, *self->item, stack, *self->refs);
    *self->result = show;
    return *self->result == 0;
}
}   // namespace f4m_140b272e0

// @f4 0x140b27370
namespace f4m_140b27370 {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSInventoryItem;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

// One row of an inventory list: the item's handle and the stacks it shows.
// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    unsigned int uiHandleID;                                                                  // 0x00
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<sizeof(void*)> > StackIndices;      // 0x08
};

// The menu fields the callback reads.
class InventoryMenuData
{
public:
    char cMenuData[0x2f8];
    void* pPendingItem;               // 0x2f8
    char cMenuData2[0xf0];
    unsigned int uiItemHandleID;      // 0x3f0
    unsigned int uiStackIndex;        // 0x3f4
};

// The entry callback: takes the filter flag of the entry that shows the menu's item and stack.
// src: PC_PDB_2019 (<lambda_ff017d0328a708522381027773876886>, ExamineMenu.cpp)
class lambda_ff017d0328a708522381027773876886
{
public:
    BSContainer::ForEachResult FUN_140b27370(const InventoryUserUIInterfaceEntry& arEntry) const;

    InventoryMenuData* pMenu;
    int* piFilterFlag;
};

// src: PC_PDB_2019 0x140b27370
BSContainer::ForEachResult lambda_ff017d0328a708522381027773876886::FUN_140b27370(const InventoryUserUIInterfaceEntry& arEntry) const
{
    if (DAT_1458d4980->RequestInventoryItem(arEntry.uiHandleID) && arEntry.uiHandleID == pMenu->uiItemHandleID
        && arEntry.StackIndices.Find(pMenu->uiStackIndex) != (uint32_t)-1 && !pMenu->pPendingItem)
    {
        *piFilterFlag = arEntry.GetFilterFlag();
    }
    return *piFilterFlag ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140b27370

// @f4 0x140b27430
namespace f4m_140b27430 {
void FUN_1403fbb00(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* DAT_145aa4388;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b27430(void* p0, char* p1)
{
    uint64_t l58;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p1 + 0x8));
    char* v2 = DAT_145aa4388;
    char* v3 = *reinterpret_cast<char**>(p1);
    l58 = 0;
    FUN_1403fbb00(v2, v3, &l58, v1, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b27430

// @f4 0x140b27480
namespace f4m_140b27480 {
void FUN_1403fbb00(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* DAT_145aa4388;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b27480(char* p0)
{
    uint64_t l50;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p0);
    char* v3 = DAT_145aa4388;
    l50 = 0;
    FUN_1403fbb00(v3, v2, &l50, v1, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b27480

// @f4 0x140b27590
namespace f4m_140b27590 {
struct Self
{
    uint64_t m_uField0;
};

struct Pair { uint64_t a; uint64_t b; Pair() {} };

extern "C" void* FUN_1402e8480(void* a2);
extern "C" void FUN_140b2ddf0(void* p, void* x);

int FUN_140b27590(Self* a1, void* a2)
{
    void* r = FUN_1402e8480(a2);
    if (r)
    {
        Pair tmp;
        tmp.a = a1->m_uField0;
        FUN_140b2ddf0(&tmp, *(void**)((char*)r + 0x50));
    }
    return 1;
}
}   // namespace f4m_140b27590

// @f4 0x140b275f0
namespace f4m_140b275f0 {
class TESFile;
class TESForm {
public:
    virtual ~TESForm();
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;

    static TESForm* GetFormByNumericID(uint32_t);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSListForm : public TESForm {
public:
    BSTArray<TESForm*> arrayOfForms;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// The capture names and the item type are inferred from the form ID comparison.
class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

struct lambda_97e1174ecee85f203e836bde3cd9e043 {
    BGSInventoryItem* const& item;
    bool& found;
    uint32_t& recipeID;

    BSContainer::ForEachResult operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const;
};

// src: PC_PDB_2019 0x140b275f0
BSContainer::ForEachResult lambda_97e1174ecee85f203e836bde3cd9e043::operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const
{
    const BGSListForm* list = static_cast<BGSListForm*>(TESForm::GetFormByNumericID(aCreatedItemID));
    BGSInventoryItem* const& selected = item;
    bool& matched = found;
    uint32_t& result = recipeID;
    const BSTArray<TESForm*>& forms = list->arrayOfForms;
    TESForm* const* first;
    if (forms.size == 0)
        first = 0;
    else
        first = static_cast<TESForm* const*>(forms.data);

    TESForm* const* last;
    if (forms.size == 0)
        last = 0;
    else
        last = static_cast<TESForm* const*>(forms.data) + forms.size;

    for (; first != last; ++first) {
        TESForm* form = *first;
        if (form->iFormID == selected->pObject->iFormID) {
            matched = true;
            result = aRecipeID;
        }
        if (matched)
            break;
    }
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b275f0

// @f4 0x140b276b0
namespace f4m_140b276b0 {
struct TESForm;

struct CountEntry {
    TESForm* form;
    int32_t count;
    uint32_t unk0c;
};

struct CountList {
    CountEntry* begin() const { return size == 0 ? 0 : data; }
    CountEntry* end() const { return size == 0 ? 0 : data + size; }

    uint64_t unk00;
    CountEntry* data;
    uint64_t capacity;
    uint32_t size;
};

void FUN_14021ea30(CountList* list, TESForm* form, int32_t count);

struct CountHolder {
    CountList* list;
};

struct CountVisitor {
    uint32_t FUN_140b276b0(TESForm* form, int32_t count);

    CountHolder* holder;
};

// Adds count to every entry for form, appending a new entry when there is none.
uint32_t CountVisitor::FUN_140b276b0(TESForm* form, int32_t count) {
    CountHolder* target = holder;
    if (form && count) {
        CountList* list = target->list;
        bool missing = true;
        for (CountEntry* it = list->begin(), *last = list->end(); it != last; ++it) {
            if (it->form == form) {
                it->count += count;
                missing = false;
            }
        }
        if (missing) {
            FUN_14021ea30(target->list, form, count);
        }
    }
    return 1;
}
}   // namespace f4m_140b276b0

// @f4 0x140b27740
namespace f4m_140b27740 {
// addr: 0x140b27740
// src: reasoned from PC_PDB_2019 0x140b27740
// <lambda_e475e2b74d475665d07d3ddc33e0a023>::operator()(apForm, aCount)

class TESForm;

struct Tuple_140b27740
{
    TESForm* first;
    uint32_t second;
};

struct Array_140b27740
{
    void* allocator;
    Tuple_140b27740* data;
    uint32_t capacity;
    uint32_t pad_14;
    uint32_t size;
};

extern "C" uint32_t FUN_14021ea30(Array_140b27740* items, TESForm* apForm, uint32_t aCount);

struct Closure_140b27740
{
    Array_140b27740** items;
};

uint32_t FUN_140b27740(Closure_140b27740* self, TESForm* apForm, uint32_t aCount)
{
    Array_140b27740*& items = *self->items;

    if (apForm && aCount)
    {
        Array_140b27740* arr = items;
        bool notFound = true;
        Tuple_140b27740* it = 0;
        if (arr->size) it = arr->data;
        Tuple_140b27740* last = 0;
        if (arr->size) last = arr->data + arr->size;
        for (; it != last; ++it)
        {
            if (it->first == apForm)
            {
                it->second += aCount;
                notFound = false;
            }
        }
        if (notFound)
            FUN_14021ea30(items, apForm, aCount);
    }
    return 1;
}
}   // namespace f4m_140b27740

// @f4 0x140b27aa0
namespace f4m_140b27aa0 {
// src: PDB layouts for WorkbenchMenuBase::ModChoiceData, BGSMod::Attachment::Mod,
// BGSConstructibleObject (pRequiredItemA at +0x50) and TESFullName (GetFullName at +0x20/+0x40 in Mod).
extern "C" int strcmp(const char* left, const char* right);

class TESForm
{
public:
    virtual ~TESForm();
    char pad_0008[0x18];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(void* apForm);
    virtual void CopyComponent(void* apCopy);
    virtual void CopyComponent(void* apCopy, TESForm* apForm);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    void* strFullName;
};

class TESBoundObject
{
};

class TESObjectMISC : public TESBoundObject
{
};

class BGSConstructibleObject
{
public:
    char pad_0000[0x50];
    void* pRequiredItemA;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            TESObjectMISC* GetLooseMod() const;
        };
    }
}

class ExtraDataList
{
public:
    ExtraDataList();
    char pad_0000[0x28];
};

struct Record_140080790
{
    char bytes[0x28];
};

void ClearEmbeddedList(Record_140080790* apRecord);

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& aExtraDataList);
}

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;    // 0x8
        char pad_0010[0x20];
        unsigned char cRank;                      // 0x30
        unsigned char Index;                      // 0x31
        char pad_0032[6];
    };
};

// Compares two mod choices for sorting: choices without a recipe sort first, and
// a missing/loose recipe requirement, inventory value, full name and rank break ties.
// Single-exit form (library L0808): every path assigns result and shares one return.
int FUN_140b27aa0(void* sortFunctor, const WorkbenchMenuBase::ModChoiceData* left, const WorkbenchMenuBase::ModChoiceData* right)
{
    (void)sortFunctor;
    int result = 0;
    if (!left->pRecipe)
        result = -1;
    else if (!right->pRecipe)
        result = 1;
    else
    {
        BGSMod::Attachment::Mod* leftMod = left->pMod;
        BGSMod::Attachment::Mod* rightMod = right->pMod;
        if (leftMod && rightMod)
        {
            bool leftNoRequiredItems = left->pRecipe->pRequiredItemA == nullptr;
            bool rightNoRequiredItems = right->pRecipe->pRequiredItemA == nullptr;
            if (leftNoRequiredItems != rightNoRequiredItems)
                result = leftNoRequiredItems ? -1 : 1;
            else
            {
                TESObjectMISC* leftLooseMod = leftMod->GetLooseMod();
                TESObjectMISC* rightLooseMod = rightMod->GetLooseMod();

                ExtraDataList extraDataList;
                int leftInventoryValue = BGSInventoryItemUtils::GetInventoryValue(leftLooseMod, extraDataList);
                int rightInventoryValue = BGSInventoryItemUtils::GetInventoryValue(rightLooseMod, extraDataList);

                if (leftLooseMod && rightLooseMod && leftInventoryValue != rightInventoryValue)
                    result = leftInventoryValue > rightInventoryValue;
                else
                {
                    const char* rightName = rightMod->GetFullName();
                    const char* leftName = leftMod->GetFullName();
                    result = strcmp(leftName, rightName);
                    if (!result && left->cRank != right->cRank)
                        result = left->cRank > right->cRank ? 1 : -1;
                }
                ClearEmbeddedList(reinterpret_cast<Record_140080790*>(&extraDataList));
            }
        }
    }
    return result;
}
}   // namespace f4m_140b27aa0

// @f4 0x140b27c60
namespace f4m_140b27c60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b27c60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27c60

// @f4 0x140b27ce0
namespace f4m_140b27ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b27ce0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27ce0

// @f4 0x140b27d60
namespace f4m_140b27d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b27d60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27d60

// @f4 0x140b27de0
namespace f4m_140b27de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b27de0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27de0

// @f4 0x140b27e60
namespace f4m_140b27e60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b27e60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27e60

// @f4 0x140b27ef0
namespace f4m_140b27ef0 {
// The global table that owns object registrations.  src: modding community
extern "C" void* DAT_1438ccfd0;

// Adds an object to one of the table's sub-tables.  src: reasoned name from the call site
extern "C" void FUN_1400041b0(void* table, void* object);

struct TrackedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct TrackedObjectHandle {
    TrackedObject* object;
};

// Registers the object when its category bits name one of the two tracked groups.
// src: no RTTI descriptor or string binds to this address; placeholder name.
bool FUN_140b27ef0(void* unused, TrackedObjectHandle* handle)
{
    TrackedObject* object = handle->object;
    void* table = DAT_1438ccfd0;
    uint32_t flags = object->flags;
    uint32_t category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        FUN_1400041b0((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace f4m_140b27ef0

// @f4 0x140b27f40
namespace f4m_140b27f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b27f40(ManagedObject* const& object)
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
}   // namespace f4m_140b27f40

// @f4 0x140b27fa0
namespace f4m_140b27fa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b27fa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b27fa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b27fa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140b27fa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b27fa0(void* context, Entry140b27fa0** item)
{
    EntryManager140b27fa0* manager = DAT_1458cd0a0;
    Entry140b27fa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b27fa0

// @f4 0x140b27ff0
namespace f4m_140b27ff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b27ff0(ManagedObject* const& object)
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
}   // namespace f4m_140b27ff0
