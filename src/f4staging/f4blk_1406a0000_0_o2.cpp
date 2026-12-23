// src/f4staging/f4blk_1406a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include "MemoryManager.h"
#include <vector>
#include <stdint.h>

// @f4 0x1406a0010
namespace f4m_1406a0010 {
extern void* DAT_1458cf080;
void FUN_14010e850(void*);

int FUN_1406a0010()
{
    FUN_14010e850(DAT_1458cf080);
    return 1;
}
}   // namespace f4m_1406a0010

// @f4 0x1406a0030
namespace f4m_1406a0030 {
extern void* DAT_1458cf080;
void FUN_14010e850(void*, void*);

int FUN_1406a0030(void* apArg1)
{
    FUN_14010e850(DAT_1458cf080, apArg1);
    return 1;
}
}   // namespace f4m_1406a0030

// @f4 0x1406a0080
namespace f4m_1406a0080 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a0080(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a0080

// @f4 0x1406a0100
namespace f4m_1406a0100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406a0100(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406a0100

// @f4 0x1406a0190
namespace f4m_1406a0190 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406a0190(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406a0190

// @f4 0x1406a01b0
namespace f4m_1406a01b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406a01b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406a01b0

// @f4 0x1406a0200
namespace f4m_1406a0200 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406a0200(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406a0200

// @f4 0x1406a0250
namespace f4m_1406a0250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406a0250(ManagedObject* const& object)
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
}   // namespace f4m_1406a0250

// @f4 0x1406a0420
namespace f4m_1406a0420 {
extern const void* const DAT_142cedc58[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0(uintptr_t* fields, const uintptr_t* source) {
    fields[0] = reinterpret_cast<uintptr_t>(DAT_142cedc58);
    fields[1] = source[0];
    return fields;
}
}   // namespace f4m_1406a0420

// @f4 0x1406a0440
namespace f4m_1406a0440 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* DAT_142cedc98[];

Object* FUN_1406a0440(Object* apThis, Source* apOther)
{
	apThis->pVtable = DAT_142cedc98;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace f4m_1406a0440

// @f4 0x1406a0460
namespace f4m_1406a0460 {
struct Object_1406a0460
{
    Object_1406a0460& FUN_1406a0460(const Object_1406a0460& other);

    void* value; // 0x00
};

// Assignment.
Object_1406a0460& Object_1406a0460::FUN_1406a0460(const Object_1406a0460& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1406a0460

// @f4 0x1406a0470
namespace f4m_1406a0470 {
extern const void* const DAT_142cedc58[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0_1406a0470(uintptr_t* fields, const uintptr_t* source) {
    fields[0] = reinterpret_cast<uintptr_t>(DAT_142cedc58);
    fields[1] = source[0];
    return fields;
}
}   // namespace f4m_1406a0470

// @f4 0x1406a0490
namespace f4m_1406a0490 {
struct Object_1406a0490
{
    Object_1406a0490& FUN_1406a0490(const Object_1406a0490& other);

    void* value; // 0x00
};

// Assignment.
Object_1406a0490& Object_1406a0490::FUN_1406a0490(const Object_1406a0490& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1406a0490

// @f4 0x1406a04a0
namespace f4m_1406a04a0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* DAT_142cedc98[];

Object* FUN_1406a04a0(Object* apThis, Source* apOther)
{
	apThis->pVtable = DAT_142cedc98;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace f4m_1406a04a0

// @f4 0x1406a04c0
namespace f4m_1406a04c0 {
// Forward declarations

extern const void * const DAT_142cedc58;

struct Callable_Object // src: PDB 1.10.155
{
    void *_Object;
};

struct Func_Impl_Base // src: PDB 1.10.155
{
    const void *__vftable;
    void *_Callee;
};

Func_Impl_Base * FUN_1406a04c0(Func_Impl_Base *pThis, const Callable_Object *_Val) // src: PDB 1.10.155
{
    pThis->__vftable = &DAT_142cedc58;
    pThis->_Callee = _Val->_Object;
    return pThis;
}
}   // namespace f4m_1406a04c0

// @f4 0x1406a04e0
namespace f4m_1406a04e0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* DAT_142cedc98[];

Object* FUN_1406a04e0(Object* apThis, Source* apOther)
{
	apThis->pVtable = DAT_142cedc98;
	apThis->u8 = apOther->u0;
	return apThis;
}
}   // namespace f4m_1406a04e0

// @f4 0x1406a0500
namespace f4m_1406a0500 {
// Returns the object itself.
void* FUN_1406a0500(void* self) { return self; }
}   // namespace f4m_1406a0500

// @f4 0x1406a0510
namespace f4m_1406a0510 {
// Returns the object itself.
void* FUN_1406a0510(void* self) { return self; }
}   // namespace f4m_1406a0510

// @f4 0x1406a0520
namespace f4m_1406a0520 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1406a0520(ElementArray* array, Element* const& element)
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
}   // namespace f4m_1406a0520

// @f4 0x1406a0600
namespace f4m_1406a0600 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1406a0600(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1406a0600

// @f4 0x1406a0650
namespace f4m_1406a0650 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1406a0650(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1406a0650

// @f4 0x1406a06a0
namespace f4m_1406a06a0 {
class Item;
class ItemProcessor;

extern "C" void FUN_14010e850(ItemProcessor* processor, Item* item);

extern ItemProcessor* DAT_1458cf080;

class ItemList
{
public:
    uint32_t FUN_1406a06a0();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::FUN_1406a06a0()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        FUN_14010e850(DAT_1458cf080, *begin);
    }
    return 1;
}
}   // namespace f4m_1406a06a0

// @f4 0x1406a0700
namespace f4m_1406a0700 {
// src: PC_PDB_2019 0x1406a0700

namespace BSContainer {
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

class Actor;
class ActorValueInfo;

class ActorValueInfo {
public:
    char pad00[0x48];
    std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> callback;  // +0x48
    char pad68[0x108];
    unsigned int type;                                                                  // +0x170
};

class Actor {
public:
    static void ConditionModifiedCallback(Actor*, ActorValueInfo const&, float, float, Actor*);
};

struct IterRef {
    ActorValueInfo** p;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

BSContainer::ForEachResult FUN_1406a0700(BSTArrayT<ActorValueInfo*, BSTArrayHeapAllocator> const* self) throw()
{
    IterRef it = { self->begin() };
    ActorValueInfo** last = self->end();
    for (; it.p != last; ++it.p) {
        ActorValueInfo* info = *it.p;
        if (info && info->type == 5) {
            std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> cb;
            cb = &Actor::ConditionModifiedCallback;
            info->callback = cb;
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_1406a0700

// @f4 0x1406a0820
namespace f4m_1406a0820 {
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
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x16c];
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiPad16c : 30;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Finds the actor value whose cache index matches; what the lambda in ActorValue.cpp captures, in order.
class lambda_65c0172ddb18be5e55824d96c346c9b4
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        const unsigned int uiIndex = (rCacheType == 0x10) ? apInfo->uiFullCacheIndex : apInfo->uiPermanentCacheIndex;
        if (uiIndex == ruiIndex)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& rCacheType;
    const unsigned int& ruiIndex;
    ActorValueInfo*& rpResult;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1406a0820
// ActorValue::ForEachActorValue<lambda_65c0172ddb18be5e55824d96c346c9b4>
void FUN_1406a0820(const lambda_65c0172ddb18be5e55824d96c346c9b4& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = DAT_1458cf080->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace f4m_1406a0820

// @f4 0x1406a0970
namespace f4m_1406a0970 {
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
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* DAT_1458cf080;    // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };


    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// The lambda in ActorValue.cpp that finds the actor value with an old index: what it captures, in order.
class lambda_d6fbed786a58c8691e84ae8a74d831b7
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == riOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& riOldActorValue;
    const ActorValueInfo*& rpResult;
};

// src: PC_PDB_2019 0x1406a0970
// ActorValue::ForEachActorValue<lambda_d6fbed786a58c8691e84ae8a74d831b7>
void FUN_1406a0970(const lambda_d6fbed786a58c8691e84ae8a74d831b7& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = DAT_1458cf080->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace f4m_1406a0970

// @f4 0x1406a0c00
namespace f4m_1406a0c00 {
// FUN_1406a0c00: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1406a0c00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1406a0c00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1406a0c00* FUN_1406a0c00(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1406a0c00) < a_count ||
               (block = HeapAllocate_1406a0c00(a_count * sizeof(Item_1406a0c00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1406a0c00*>(block);
}
}   // namespace f4m_1406a0c00

// @f4 0x1406a0c70
namespace f4m_1406a0c70 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned* initFence);                        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate     // src: PDB 1.10.155

// Allocates the heap block that backs a std::function wrapper around an
// actor-value member function pointer (three pointers per element).
void* FUN_1406a0c70(size_t count)
{
    void* result = nullptr;
    if (count != 0)
    {
        if (count > 0xAAAAAAAAAAAAAAALL)
            goto bad_alloc;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        result = FUN_141b0efd0(DAT_1438cc980, count * 24, 0, false);
        if (result == nullptr)
        {
bad_alloc:
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    return result;
}
}   // namespace f4m_1406a0c70

// @f4 0x1406a0cf0
namespace f4m_1406a0cf0 {
typedef uint64_t (*HelperCallback1406a0cf0_35)(uint64_t, uint64_t, float, float, uint64_t);

void FUN_1406a0cf0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const float value111 = *reinterpret_cast<const float*>(arg4);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg6);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg2);
    const float value411 = *reinterpret_cast<const float*>(arg5);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<HelperCallback1406a0cf0_35>(value451)(value301, arg3, value111, value411, value191);
}
}   // namespace f4m_1406a0cf0

// @f4 0x1406a0f20
namespace f4m_1406a0f20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406a0f20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406a0f20

// @f4 0x1406a0f50
namespace f4m_1406a0f50 {
class TESForm;
class ActorValueInfo;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<ActorValueInfo, 98>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(98, this);
}
}   // namespace f4m_1406a0f50
