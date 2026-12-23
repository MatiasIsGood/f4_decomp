// src/f4staging/f4blk_140e60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e67010
namespace f4m_140e67010 {
class Visitor
{
public:
    uint32_t FUN_140e61b60(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140e67010(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140e67010(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140e61b60(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67010

// @f4 0x140e67090
namespace f4m_140e67090 {
struct Form
{
    const void* const* methods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct FormMatchEntry
{
    Form* form;
    void* extraData;
    void* context;
    uint32_t count;
    void* reference;
};

struct ScratchMatchArray;

struct FormTypeFilter
{
    const uint8_t* type;
    ScratchMatchArray** matches;
};

uint32_t FUN_140011500(ScratchMatchArray* matches, const FormMatchEntry* entry);

struct FormMatchArray
{
    FormMatchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t length;

    const FormMatchEntry* GetIterator(uint32_t index, uint32_t count) const
    {
        const FormMatchEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t FUN_140e67090(const FormTypeFilter& filter) const;
};

uint32_t FormMatchArray::FUN_140e67090(const FormTypeFilter& filter) const
{
    const uint32_t count = length;
    const FormMatchEntry* entry = GetIterator(0, count);
    const FormMatchEntry* end = GetIterator(count, count);

    for (; entry != end; ++entry)
    {
        if (entry->form->type == *filter.type)
            FUN_140011500(*filter.matches, entry);
    }
    return 1;
}
}   // namespace f4m_140e67090

// @f4 0x140e67110
namespace f4m_140e67110 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e67490(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e67110(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e67490(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67110

// @f4 0x140e671a0
namespace f4m_140e671a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;
    uint8_t pad08[0x20];
};

struct EquipVisitContext;

// Visits one equipped item that passed the form type filter.
BSContainer::ForEachResult FUN_140e64090(EquipVisitContext* pContext, const EquippedItem* pItem);

// The closure that forwards every equipped item of the requested form type.
struct EquippedItemLambda7b855bfb
{
    const uint8_t* pFormType;
    EquipVisitContext* pContext;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const
    {
        if (item.pObject->formType == *pFormType)
            return FUN_140e64090(pContext, &item);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140e671a0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<EquippedItemLambda7b855bfb>(const EquippedItemLambda7b855bfb& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140e671a0

// @f4 0x140e67240
namespace f4m_140e67240 {
class FilteredElement;
class FilterVisitor;

bool FUN_140fc91c0(FilteredElement** element);                         // whether the element takes part
uint32_t FUN_140e65170(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (FUN_140fc91c0(element)) {
        result = FUN_140e65170(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140e67240(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e67240

// @f4 0x140e672e0
namespace f4m_140e672e0 {
// src: PC_PDB_2019 0x140e672e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor {
public:
    void ReparentWeapon(TESObjectWEAP const*, BGSEquipIndex, bool);
};

template <class T>
class BGSObjectInstanceT {
};

class EquippedWeaponData {
public:
    void GenerateFireLocationData(Actor const&, BGSObjectInstanceT<TESObjectWEAP> const&, BGSEquipIndex);
};

class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

class WeaponHolder {
public:
    Actor** actor;
    bool const* flag;
};

class LambdaFunctor {
public:
    unsigned char const* type;
    WeaponHolder** holder;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140e672e0(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            WeaponHolder* h = *functor.holder;
            (*h->actor)->ReparentWeapon(it->object, it->equipIndex, *h->flag);
            it->weaponData->GenerateFireLocationData(**h->actor, *(BGSObjectInstanceT<TESObjectWEAP> const*)it, it->equipIndex);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140e672e0

// @f4 0x140e67390
namespace f4m_140e67390 {
struct Arg_140e67390 { void* value; };
struct NodeA_140e67390;
struct NodeB_140e67390;
void FUN_140e679c0(NodeA_140e67390* node, Arg_140e67390* arg);
void FUN_140e67880(NodeB_140e67390* node, Arg_140e67390* arg);

struct Entry_140e67390
{
    NodeA_140e67390* a;
    NodeB_140e67390* b;
    char pad[0x10];
};

struct Owner_140e67390
{
    char pad0[8];
    Entry_140e67390* data;   // 0x08
    char pad1[8];
    uint32_t size;           // 0x18

    Entry_140e67390* begin() { return size == 0 ? 0 : data; }
    Entry_140e67390* end() { return size == 0 ? 0 : data + size; }

    int FUN_140e67390(Arg_140e67390* argp);
};

int Owner_140e67390::FUN_140e67390(Arg_140e67390* argp)
{
    Entry_140e67390* it = begin();
    Entry_140e67390* last = end();
    for (; it != last; ++it)
    {
        Arg_140e67390 arg = *argp;
        if (it->a)
            FUN_140e679c0(it->a, &arg);
        if (it->b)
            FUN_140e67880(it->b, &arg);
    }
    return 1;
}
}   // namespace f4m_140e67390

// @f4 0x140e67410
namespace f4m_140e67410 {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t FUN_1406a23e0(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t FUN_140e67410(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140e67410(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->FUN_1406a23e0(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e67410

// @f4 0x140e67490
namespace f4m_140e67490 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140e67490(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140e67490(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e67490

// @f4 0x140e67560
namespace f4m_140e67560 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* FUN_140e7ace0(void* object);
void* FUN_140e7ad00(void* object);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
uint32_t FUN_140e672e0(void* object, PointerPair* pair);

uint32_t FUN_140e67560(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = FUN_140e7ace0(object);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    uint32_t result;
    void* target = FUN_140e7ad00(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = FUN_140e672e0(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140e67560

// @f4 0x140e67610
namespace f4m_140e67610 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* FUN_140e7ace0(void* container);
EntryArray* FUN_140e7ad00(void* container);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140011500(void* target, ListEntry* entry);

int FUN_140e67610(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = FUN_140e7ace0(container);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    EntryArray* entries = FUN_140e7ad00(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                FUN_140011500(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_140e67610

// @f4 0x140e676f0
namespace f4m_140e676f0 {
// addr: 0x140e676f0
// src: PC_PDB_2019 0x140e676f0
// src: public symbol name, PC_PDB_2019 0x140e676f0
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

struct EquippedItemInfo_140e676f0 {
    uint8_t unknown00[0x1a];
    uint8_t formType;
};

struct EquippedItem_140e676f0 {
    EquippedItemInfo_140e676f0* pInfo;
    uint8_t unknown08[0x20];
};

struct EquippedItemArray_140e676f0 {
    EquippedItem_140e676f0* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

struct Functor_140e676f0;
struct AIProcess_140e676f0;

uint32_t FUN_140e64090(const Functor_140e676f0& arFunctor, EquippedItem_140e676f0* apItem);
BSSpinLock* FUN_140e7ace0(const AIProcess_140e676f0* apProcess);
EquippedItemArray_140e676f0* FUN_140e7ad00(const AIProcess_140e676f0* apProcess);

uint32_t FUN_140e676f0(const AIProcess_140e676f0* apProcess, uint8_t aeFormType, const Functor_140e676f0& arFunctor)
{
    BSSpinLock* pLock = FUN_140e7ace0(apProcess);
    if (pLock)
        pLock->Lock();
    EquippedItemArray_140e676f0* pArray = FUN_140e7ad00(apProcess);
    uint32_t eResult;
    if (!pArray) {
        eResult = 1;
    } else {
        eResult = 1;
        EquippedItem_140e676f0* pIter = 0;
        if (pArray->uiSize)
            pIter = pArray->pData;
        EquippedItem_140e676f0* pEnd = !pArray->uiSize ? 0 : pArray->pData + pArray->uiSize;
        for (; pIter != pEnd; ++pIter) {
            if (pIter->pInfo->formType == aeFormType) {
                eResult = FUN_140e64090(arFunctor, pIter);
                if (eResult != 1)
                    break;
            } else {
                eResult = 1;
            }
        }
    }
    if (pLock)
        pLock->Unlock();
    return eResult;
}
}   // namespace f4m_140e676f0

// @f4 0x140e677e0
namespace f4m_140e677e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140e677e0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140e672e0(void*, void**);

int FUN_140e677e0(Rel140e677e0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140e677e0* obj = (Rel140e677e0*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140e672e0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140e677e0

// @f4 0x140e67880
namespace f4m_140e67880 {
struct NameString {
    const char* text;
    uint64_t extra;
};

struct SharedObject {
    virtual void Destroy(int deleteFlag);
    volatile long refCount;
};

struct Resolver {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual bool Resolve(SharedObject** result);
};

struct Context {
    char pad[0x48];
    Resolver resolver;
};

struct NameList {
    char pad[0x34];
    uint8_t count;
    char pad35[3];
    NameString names[1];
};

extern NameString DAT_1458d5420;
extern NameString DAT_1458d5428;

const char* FUN_141b41fe0(const void* str);
uint32_t FUN_141b42170(const void* str);
void FUN_140f92a20(SharedObject** target, const char* key, const char* value, Context* context);

void FUN_140e67880(NameList* list, Context** pContext)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        const char* dot = strchr(FUN_141b41fe0(&list->names[i]), '.');
        if (!dot)
            continue;
        const char* prefix = FUN_141b41fe0(&DAT_1458d5420);
        const char* name = FUN_141b41fe0(&list->names[i]);
        if (_strnicmp(name, prefix, FUN_141b42170(&DAT_1458d5420)) != 0)
            continue;
        SharedObject* object = 0;
        if ((*pContext)->resolver.Resolve(&object)) {
            FUN_140f92a20(&object, FUN_141b41fe0(&DAT_1458d5420), dot + 1, *pContext);
            FUN_140f92a20(&object, FUN_141b41fe0(&DAT_1458d5428), dot + 1, *pContext);
        }
        SharedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
}
}   // namespace f4m_140e67880

// @f4 0x140e67b00
namespace f4m_140e67b00 {
// src: reasoned name — a small holder with two optional callback/pointer slots.
void FUN_140e679c0(void* a);
void FUN_140e67880(void* a, void* b);

struct CallbackHolder {
    void* first;   // offset 0
    void* second;  // offset 8
};

void FUN_140e67b00(CallbackHolder* self, void* arg) {
    if (self->first)
        FUN_140e679c0(self->first);
    if (self->second)
        FUN_140e67880(self->second, arg);
}
}   // namespace f4m_140e67b00

// @f4 0x140e67c30
namespace f4m_140e67c30 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;
class HandleManager;
class TESObjectREFR;

template <class Object, class Manager>
class BSPointerHandleManagerInterface;

template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 (iterator type returned by array removal)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

private:
    T* item;
};

// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140e65170 by the placeholder name.
class Lambda_140e65170 {
public:
    ForEachResult FUN_140e65170(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return FUN_140e65170(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140e67c30
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda_140e65170& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace f4m_140e67c30

// @f4 0x140e67dd0
namespace f4m_140e67dd0 {
class LockedKeyCollection;
class KeyTable140e67dd0;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140e67b40(KeyTable140e67dd0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140e67dd0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140e67dd0* table = reinterpret_cast<KeyTable140e67dd0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140e67b40(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140e67dd0
