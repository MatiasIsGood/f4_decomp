// src/f4staging/f4blk_1409d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1409d7010
namespace f4m_1409d7010 {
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

int32_t FUN_1409d3e50(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409d3e50(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409d7010(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409d7010(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d7010

// @f4 0x1409d70a0
namespace f4m_1409d70a0 {
struct BaseForm {
    void* vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct CountedItem {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t count;
};

struct VisitParam {
    uint32_t count;
    BaseForm* form;
};

struct VisitContext {
    BaseForm* form;
    CountedItem* item;
};

struct NameHolder {
    void* first;
};

struct VisitClosure {
    VisitContext* context;
    NameHolder* holder;
};

struct ApplyArgs {
    BaseForm** form;
    void* first;
};

void FUN_1409db610(VisitContext* context, ApplyArgs* args);

// FUN_1409d70a0: records the visited form and count, and applies it when it is the expected form type.
int32_t FUN_1409d70a0(VisitClosure* self, VisitParam* param)
{
    if (param) {
        VisitContext* context = self->context;
        BaseForm* paramForm = param->form;
        uint32_t count = param->count;
        context->form = paramForm;
        if (context->item) {
            if (count < 1)
                count = 1;
            context->item->count = count;
        }
        VisitContext* current = self->context;
        BaseForm* form = current->form;
        if (form && form->formType == 0x1d) {
            BaseForm* local = form;
            ApplyArgs args;
            args.first = self->holder->first;
            args.form = &local;
            FUN_1409db610(current, &args);
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1409d70a0

// @f4 0x1409d7140
namespace f4m_1409d7140 {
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

int32_t FUN_1409d4d40(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409d4d40(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409d7140(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409d7140(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d7140

// @f4 0x1409d71c0
namespace f4m_1409d71c0 {
void* FUN_14003ca20(uint32_t value);
int FUN_1409d6c00(void* object, void* found, uint32_t* source);

int FUN_1409d71c0(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_1409d6c00(*object, found, source);
    return 1;
}
}   // namespace f4m_1409d71c0

// @f4 0x1409d7230
namespace f4m_1409d7230 {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t type;
};

struct ItemSelection
{
    uint32_t quantity;
    Form* form;
};

struct StackData
{
    void* dispatch;
    void* next;
    void* instanceData;
    void* extraData;
    uint32_t quantity;
};

struct SelectedItem
{
    Form* form;
    StackData* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
        {
            stack->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct SelectionContext;
struct ActorVisit
{
    Form* const* actor;
    SelectionContext* context;
};

void FUN_1409dbb30(SelectedItem* item, const ActorVisit& visit);

struct ItemVisitor
{
    SelectedItem* item;
    SelectionContext** context;

    uint32_t FUN_1409d7230(const ItemSelection* selection);
};

uint32_t ItemVisitor::FUN_1409d7230(const ItemSelection* selection)
{
    if (selection)
    {
        item->Set(selection->form, selection->quantity);
        SelectedItem* selectedItem = item;
        Form* form = selectedItem->form;
        if (form && form->type == 0x1d)
        {
            SelectionContext** visitContext = context;
            Form* actor = form;
            ActorVisit visit;
            visit.context = *visitContext;
            visit.actor = &actor;
            FUN_1409dbb30(selectedItem, visit);
        }
    }
    return 1;
}
}   // namespace f4m_1409d7230

// @f4 0x1409d72b0
namespace f4m_1409d72b0 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_1409d72b0(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1409d72b0

// @f4 0x1409d7310
namespace f4m_1409d7310 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_1401a5e80(void* a1, void* a2, void* a3);

struct Functor_1409d7310 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall FUN_1409d7310(void* pThis, void* a2, void* a3) {
    Functor_1409d7310 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
        if (elem) {
            FUN_1401a5e80(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace f4m_1409d7310

// @f4 0x1409d73a0
namespace f4m_1409d73a0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_1409d73a0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_1409d73a0(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_1409d73a0::FUN_1409d73a0(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_1409d73a0

// @f4 0x1409d7410
namespace f4m_1409d7410 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_1409d7410(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1409d7410

// @f4 0x1409d7500
namespace f4m_1409d7500 {
void FUN_1401a5eb0(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void FUN_1409d7500(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            FUN_1401a5eb0(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1409d7500

// @f4 0x1409d7580
namespace f4m_1409d7580 {
void FUN_1401a5e80(void* item, void* arg1, void* arg2);

struct Item16_1409d7580 {
    void* unk00;
    void* unk08;
};

struct ItemArrayOwner_1409d7580 {
    Item16_1409d7580* items;
};

void FUN_1409d7580(ItemArrayOwner_1409d7580* owner, uint32_t startIndex, uint32_t count, void* arg1, void* arg2)
{
    Item16_1409d7580* item = &owner->items[startIndex];
    for (uint32_t i = 0; i < count; ++i) {
        if (item != 0) {
            FUN_1401a5e80(item, arg1, arg2);
        }
        ++item;
    }
}
}   // namespace f4m_1409d7580

// @f4 0x1409d7620
namespace f4m_1409d7620 {
int32_t FUN_1409d7620(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1409d7620

// @f4 0x1409d7670
namespace f4m_1409d7670 {
// Lookup by object pointer among the handle slots of the owner.
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

// Finds the index of the slot whose object pointer matches the key's, or -1.
int FUN_1409d7670(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1409d7670

// @f4 0x1409d76c0
namespace f4m_1409d76c0 {
struct Visitor_1409d76c0;

// A 16-byte entry.
struct Entry_1409d76c0
{
    uint64_t unk00;
    uint64_t unk08;
};

uint32_t FUN_1409dc680(Visitor_1409d76c0* visitor, Entry_1409d76c0* entry); // 1 to continue

struct List_1409d76c0
{
    uint32_t FUN_1409d76c0(Visitor_1409d76c0* visitor);

    Entry_1409d76c0* begin() { return size == 0 ? NULL : entries; }
    Entry_1409d76c0* end() { return size == 0 ? NULL : entries + size; }

    Entry_1409d76c0* entries; // 0x00
    uint64_t         unk08;
    uint32_t         size;    // 0x10
};

// Visits every entry until the visitor returns something other than 1, and returns that.
uint32_t List_1409d76c0::FUN_1409d76c0(Visitor_1409d76c0* visitor)
{
    uint32_t result = 1;
    for (Entry_1409d76c0& entry : *this)
    {
        result = FUN_1409dc680(visitor, &entry);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d76c0

// @f4 0x1409d7730
namespace f4m_1409d7730 {
// addr: 0x1409d7730
// src: reasoned, PC_PDB_2019 0x1409d7730
// BSTArray<TESObjectARMO::ArmorAddon>::ForEach with SetAddonTextureDegradeFunctor


enum SEX_1409d7730
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class TESModel_1409d7730;

bool FUN_1409d4780(TESModel_1409d7730* apModel, void* apData);

class TESObjectARMA_1409d7730
{
public:
    TESModel_1409d7730* FUN_14032f090(SEX_1409d7730 aeSex);
    TESModel_1409d7730* FUN_14032f0e0(SEX_1409d7730 aeSex);
};

struct ArmorAddon_1409d7730
{
    uint16_t usIndex;           // 0x00
    TESObjectARMA_1409d7730* pArmorAddon; // 0x08
};

enum ForEachResult_1409d7730
{
    kStop = 0,
    kContinue = 1
};

struct SetAddonTextureDegradeFunctor_1409d7730
{
    SEX_1409d7730 eSex;       // 0x00
    bool bResult;   // 0x04

    ForEachResult_1409d7730 operator()(const ArmorAddon_1409d7730& arAddon)
    {
        TESObjectARMA_1409d7730* pAddon = arAddon.pArmorAddon;
        if (pAddon)
        {
            TESModel_1409d7730* pModel = pAddon->FUN_14032f090(eSex);
            if (pModel)
                bResult = FUN_1409d4780(pModel, 0);
            pModel = pAddon->FUN_14032f0e0(eSex);
            if (pModel)
                bResult = FUN_1409d4780(pModel, 0);
        }
        return bResult ? kContinue : kStop;
    }
};

struct Array_1409d7730
{
    ArmorAddon_1409d7730* pData;    // 0x00
    uint32_t uiCapacity;            // 0x08
    uint32_t uiPad;                 // 0x0c
    uint32_t uiSize;                // 0x10

    ForEachResult_1409d7730 FUN_1409d7730(SetAddonTextureDegradeFunctor_1409d7730& arFunctor) const;
    bool empty() const { return uiSize == 0; }
    ArmorAddon_1409d7730* begin() const { return empty() ? 0 : pData; }
    ArmorAddon_1409d7730* end() const { return empty() ? 0 : pData + uiSize; }
};

ForEachResult_1409d7730 Array_1409d7730::FUN_1409d7730(SetAddonTextureDegradeFunctor_1409d7730& arFunctor) const
{
    ForEachResult_1409d7730 eResult = kContinue;
    ArmorAddon_1409d7730* pIter = begin();
    ArmorAddon_1409d7730* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1409d7730

// @f4 0x1409d7800
namespace f4m_1409d7800 {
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

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad00[0x10];
        Stack* pNextStack;
    };

    unsigned int GetStackCount() const;

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = pStackData;
        while (pStack)
        {
            arFunctor(*pStack, eResult);
            pStack = pStack->pNextStack;
            if (eResult == BSContainer::kContinue)
                continue;
            break;
        }
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::Stack::IsUIEqual
bool FUN_1401a5900(const BGSInventoryItem::Stack* apStack, const BGSInventoryItem::Stack* apOther);

// Counts the stacks before the first one that looks the same in the UI as the reference item's stack.
struct CountStacksBeforeFunctor
{
    __forceinline void operator()(const BGSInventoryItem::Stack& arStack, BSContainer::ForEachResult& arResult) const
    {
        if (FUN_1401a5900(rItem.pStackData, &arStack))
            arResult = BSContainer::kStop;
        else
            ++ruiCount;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// The lambda in PowerArmor.cpp: finds the stack index of the reference item among the inventory's items of the same form.
struct FindStackIndexFunctor
{
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arItem.pObject == rItem.pObject)
        {
            CountStacksBeforeFunctor kCounter = { rItem, ruiCount };
            eResult = arItem.ForEachStack(kCounter);
            if (ruiCount >= arItem.GetStackCount())
                ruiCount = 0;
        }
        return eResult;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1409d7800
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindStackIndexFunctor>(const FindStackIndexFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1409d7800

// @f4 0x1409d78f0
namespace f4m_1409d78f0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7800(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d78f0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7800(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d78f0

// @f4 0x1409d7940
namespace f4m_1409d7940 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1409d4c70(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d7940(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d4c70(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7940

// @f4 0x1409d79b0
namespace f4m_1409d79b0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7940(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d79b0(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7940(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d79b0

// @f4 0x1409d7a00
namespace f4m_1409d7a00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BGSKeyword;
class TESRace;
class EnchantmentItem;
class DestructibleObjectData;
class BGSEquipSlot;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSInstanceNamingRules;
class BGSTransform;
class BGSMaterialSwap;

// PowerArmor::GetFrameKeyword (unbound in f4decomp_symbols.json)
extern "C" BGSKeyword* FUN_1401e2a30();

class TESObjectREFR
{
public:
    bool WornHasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct BGSLocalizedString
{
    BSFixedString cString;
};

struct BGSLocalizedStringDL
{
    uint32_t uiID;
};

class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString FullName;
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t usAmountofEnchantment;
    uint16_t usCastingType;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel
{
};

class TESModelRDT : public TESModel
{
};

class BGSModelMaterialSwap : public TESModelTextureSwap
{
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture
{
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    TESIcon Icon;
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT ConstraintTemplate;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipSlot* pEquipSlot;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint32_t uiBipedObjectSlots;
    uint32_t uiArmorType;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    BGSImpactDataSet* pBlockBashImpactDataSet;
    BGSMaterialType* pAltBlockMaterialType;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& aFunctor) const
    {
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            if (aFunctor(pKeywordsA[i]) == BSContainer::Stop)
                i = uiNumKeywords;
        }
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    BGSInstanceNamingRules* pInstanceNamingRules;
};

class TESObjectARMO :
    public TESBoundObject,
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
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
    };

    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

struct ArmorFindFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO** ppOut;
    bool* pbFound;
};

struct KeywordMatchFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO* pArmor;
    TESObjectARMO** ppOut;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        if (apKeyword != FUN_1401e2a30() && pRef->WornHasKeyword(apKeyword))
        {
            *ppOut = pArmor;
            *pbFound = true;
        }
        return *pbFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1409d7a00
template <>
template <>
BSContainer::ForEachResult BSTArray<TESObjectARMO*, BSScrapArrayAllocator>::ForEach<ArmorFindFunctor>(const ArmorFindFunctor& aFunctor) const
{
    BSContainer::ForEachResult eRes = BSContainer::Continue;
    iterator it = { begin() };
    TESObjectARMO** pEnd = end();
    for (; it.pCur != pEnd; ++it.pCur)
    {
        TESObjectARMO* pArmor = *it.pCur;
        KeywordMatchFunctor kMatch;
        kMatch.pRef = aFunctor.pRef;
        kMatch.pArmor = pArmor;
        kMatch.ppOut = aFunctor.ppOut;
        kMatch.pbFound = aFunctor.pbFound;
        pArmor->ForEachKeyword(kMatch);
        BGSKeyword* pDefault = pArmor->GetDefaultKeyword();
        if (pDefault && pDefault != FUN_1401e2a30() && kMatch.pRef->WornHasKeyword(pDefault))
        {
            *kMatch.ppOut = pArmor;
            *kMatch.pbFound = true;
        }
        eRes = *aFunctor.pbFound ? BSContainer::Stop : BSContainer::Continue;
        if (eRes != BSContainer::Continue)
            break;
    }
    return eRes;
}
}   // namespace f4m_1409d7a00

// @f4 0x1409d7b50
namespace f4m_1409d7b50 {
struct Element
{
    uint8_t unknown000[0x58];
};

class Visitor
{
public:
    uint32_t FUN_1409d5b80(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1409d7b50(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1409d7b50(Visitor* visitor)
{
    Element* element = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    uint32_t result = 1;
    while (element != end)
    {
        result = visitor->FUN_1409d5b80(element);
        if (result != 1)
            break;
        ++element;
    }
    return result;
}
}   // namespace f4m_1409d7b50

// @f4 0x1409d7bc0
namespace f4m_1409d7bc0 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t FUN_1409d1200(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1409d7bc0(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1409d7bc0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1409d1200(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7bc0

// @f4 0x1409d7c30
namespace f4m_1409d7c30 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct QueueAddonsFunctor;

void* FUN_1401e2a10();

struct ArmorAddonEquipCheck
{
    virtual void unk00();
    virtual bool IsValid(void* apContext, bool abFlag);
};

struct ArmorAddonArray
{
    BSContainer::ForEachResult FUN_1409d76c0(QueueAddonsFunctor& arFunctor) const;
};

struct TESObjectARMO
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x210 - 0x1b];
    ArmorAddonEquipCheck kEquipCheck;
    uint8_t unk218[0x2a8 - 0x218];
    ArmorAddonArray kAddons;
};

struct InventoryStack
{
    uint8_t unk00[0x10];
    InventoryStack* pNextStack;
    uint8_t unk18[0x24 - 0x18];
    uint16_t usFlags;

    bool IsEquipped() const { return ((usFlags >> 4) & 1) != 0; }
    bool HasSlotFlags() const { return (usFlags & 7) != 0; }
};

struct BGSInventoryItem
{
    TESObjectARMO* pObject;
    InventoryStack* pStackData;
};

struct QueueArmorAddonsClosure
{
    QueueAddonsFunctor& rFunctor;

    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESObjectARMO* pArmor = arItem.pObject;
        if (pArmor && pArmor->formType == 0x1D)
        {
            QueueAddonsFunctor& rAddonFunctor = rFunctor;
            InventoryStack* pStack = arItem.pStackData;
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            do
            {
                if (!pStack)
                    break;
                if (pStack->IsEquipped() || (pStack->HasSlotFlags() && !pArmor->kEquipCheck.IsValid(FUN_1401e2a10(), false)))
                {
                    ArmorAddonArray* pAddons = &pArmor->kAddons;
                    if (pAddons)
                        pAddons->FUN_1409d76c0(rAddonFunctor);
                }
                eResult = BSContainer::kContinue;
                pStack = pStack->pNextStack;
            } while (eResult == BSContainer::kContinue);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1409d7c30
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<QueueArmorAddonsClosure>(const QueueArmorAddonsClosure& arFunctor) const
{
    for (auto& rItem : *this)
    {
        if (arFunctor(rItem) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409d7c30

// @f4 0x1409d7d20
namespace f4m_1409d7d20 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7c30(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d7d20(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7c30(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d7d20

// @f4 0x1409d7d70
namespace f4m_1409d7d70 {
struct Handler_1409d7d70
{
    char pad00[0x208];
};

struct Item_1409d7d70
{
    char pad00[0x208];
    Handler_1409d7d70 handler;      // 0x208 (address passed on)
};

struct Packet_1409d7d70
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
    Item_1409d7d70** item;          // 0x18
};

struct Visitor_1409d7d70
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
};

void FUN_1409dacf0(void* handler, Packet_1409d7d70* packet) throw();

struct ItemList_1409d7d70
{
    char pad00[8];
    Item_1409d7d70** data;          // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t size;                  // 0x18

    Item_1409d7d70** begin() { return size == 0 ? 0 : data; }
    Item_1409d7d70** end() { return size == 0 ? 0 : data + size; }

    int FUN_1409d7d70(Visitor_1409d7d70* visitor);
};

int ItemList_1409d7d70::FUN_1409d7d70(Visitor_1409d7d70* visitor)
{
    Item_1409d7d70** it = begin();
    Item_1409d7d70** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        Item_1409d7d70* item = *it;
        Packet_1409d7d70 packet = { visitor->first, visitor->cancel, visitor->third, &item };
        FUN_1409dacf0(&item->handler, &packet);
        result = *visitor->cancel == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7d70

// @f4 0x1409d7e30
namespace f4m_1409d7e30 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1409d3100(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1409d7e30(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1409d7e30(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_1409d3100(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7e30

// @f4 0x1409d7ea0
namespace f4m_1409d7ea0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1409d5610(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d7ea0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d5610(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7ea0

// @f4 0x1409d7f10
namespace f4m_1409d7f10 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1409d34a0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d7f10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d34a0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7f10

// @f4 0x1409d7f80
namespace f4m_1409d7f80 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7f10(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d7f80(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7f10(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d7f80

// @f4 0x1409d7fd0
namespace f4m_1409d7fd0 {
struct ItemForm;
struct Actor;
struct InventoryManager;

struct ItemInstanceData
{
    virtual void DeleteThis(uint32_t flags);
    long references;
};

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct ItemIterator
{
    ItemForm** position;

    explicit ItemIterator(ItemForm** start) : position(start) {}
    ItemForm*& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const ItemIterator& end) const { return position != end.position; }
};

struct ItemArray
{
    void* dispatch;
    ItemForm** entries;
    uint64_t capacity;
    uint32_t count;
};

struct ActorReference
{
    void* dispatch;
    Actor* actor;
};

struct Visitor
{
    ActorReference* target;
};

extern InventoryManager* DAT_1459d75c8;
void FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);
void FUN_140e1c0b0(InventoryManager* manager, Actor* actor, ObjectInstance* instance, uint32_t count,
                  void* extra, int32_t slot, bool silent, bool force, bool playSound, bool defer, void* request);

uint32_t FUN_1409d7fd0(const ItemArray* items, Visitor* visitor)
{
    const uint32_t count = items->count;
    ItemForm** begin = 0;
    if (count)
        begin = items->entries;
    ItemIterator current(begin);
    ItemIterator end(count == 0 ? 0 : items->entries + count);

    for (; current != end; ++current)
    {
        ItemIterator& cursor = current;
        ObjectInstance instance;
        FUN_1402f7b50(&instance, *cursor, 0);
        FUN_140e1c0b0(DAT_1459d75c8, visitor->target->actor, &instance, 1,
                     0, -1, false, true, false, false, 0);
        ItemInstanceData* data = instance.data;
        if (data && !_InterlockedDecrement(&data->references))
            data->DeleteThis(1);
    }
    return 1;
}
}   // namespace f4m_1409d7fd0
