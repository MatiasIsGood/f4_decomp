// src/f4staging/f4blk_1406d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x1406d3000
namespace f4m_1406d3000 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406d3000(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406d3000

// @f4 0x1406d3090
namespace f4m_1406d3090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406d3090(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406d3090

// @f4 0x1406d30e0
namespace f4m_1406d30e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406d30e0(ManagedObject* const& object)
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
}   // namespace f4m_1406d30e0

// @f4 0x1406d3160
namespace f4m_1406d3160 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1406d3160(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d3160

// @f4 0x1406d31a0
namespace f4m_1406d31a0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406d31a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406d31a0

// @f4 0x1406d31e0
namespace f4m_1406d31e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool FUN_1401a6c20(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Collects the objects a procedure may pick.  src: PC_PDB_2019 (ValidateAndAddToObjectListFunctor; its done flag at 0x20)
class ValidateAndAddToObjectListFunctor
{
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abEquipped);

    // Adds the item's object; stops once the list is complete.
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        TESBoundObject* pObject = arItem.pObject;
        const bool bEquipped = arItem.FUN_1401a6c20(0);
        if (ValidateAndAddToObjectList(pObject, bEquipped) && bDone)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    char cData[0x20];
    bool bDone;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// The lambda of TESContainer::ForEachContainerObject used in BGSProcedureFind.cpp: loads a base container entry into
// the scratch item and hands it to the functor.
class ContainerObjectLambda
{
public:
    BSContainer::ForEachResult FUN_1406d31e0(const ContainerObject* apObject) const;

    BGSInventoryItem& rScratchItem;
    ValidateAndAddToObjectListFunctor& rFunctor;
};

// src: PC_PDB_2019 0x1406d31e0
BSContainer::ForEachResult ContainerObjectLambda::FUN_1406d31e0(const ContainerObject* apObject) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (apObject)
    {
        BGSInventoryItem& rItem = rScratchItem;
        const unsigned int uiCount = apObject->uiCount;
        rItem.pObject = apObject->pObject;
        if (rItem.pStackData)
            rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
        eResult = rFunctor(rScratchItem);
    }
    return eResult;
}
}   // namespace f4m_1406d31e0

// @f4 0x1406d32a0
namespace f4m_1406d32a0 {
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
int FUN_1406d32a0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406d32a0

// @f4 0x1406d32f0
namespace f4m_1406d32f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESBoundObject* object;
    void* stacks;
};

// src: modding community (Buffout 4 PDB)
bool HasIndexedStackActivity(const void* item, uint32_t stackIndex);

// Adds valid inventory objects to a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ValidateAndAddToObjectListFunctor {
    // ValidateAndAddToObjectListFunctor::ValidateAndAddToObjectList  // src: modding community (Buffout 4 PDB)
    bool FUN_1406d2bb0(TESBoundObject* object, bool active);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        if (FUN_1406d2bb0(object, HasIndexedStackActivity(&item, 0)) && stopAtFirst) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x20];
    bool stopAtFirst;  // src: reasoned (+0x20)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ValidateAndAddToObjectListFunctor>(ValidateAndAddToObjectListFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1406d32f0

// @f4 0x1406d33a0
namespace f4m_1406d33a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1406d33a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1406d33a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1406d33a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1406d33a0 {
    explicit ReadLockGuard1406d33a0(ReadWriteLock1406d33a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1406d33a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1406d33a0* lock;
};

struct Collection1406d33a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1406d33a0 lock;  // 78

    void FUN_1406d33a0(void* argument);
};
// Work on the items with `argument`.
void FUN_1406d32f0(void* items, void* argument) throw();

// Run FUN_1406d32f0 on the items under the read lock.
void Collection1406d33a0::FUN_1406d33a0(void* argument)
{
    ReadLockGuard1406d33a0 guard(&lock);
    FUN_1406d32f0(items, argument);
}
}   // namespace f4m_1406d33a0

// @f4 0x1406d33f0
namespace f4m_1406d33f0 {
class TESBoundObject;

struct Element_1406d33f0 {
    uint32_t value;
    TESBoundObject* pointer;
};

struct LimitHolder_1406d33f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t limit;
};

struct Context_1406d33f0 {
    TESBoundObject* current;
    LimitHolder_1406d33f0* holder;
};

class ValidateAndAddToObjectListFunctor {
public:
    bool ValidateAndAddToObjectList(TESBoundObject* apObject, bool abFlag);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t flag;
};

struct Array_1406d33f0 {
    void* unk00;
    Element_1406d33f0** items;
    uint32_t count;
};

struct Wrapper_1406d33f0 {
    Context_1406d33f0* context;
    ValidateAndAddToObjectListFunctor* state;
};

bool HasIndexedStackActivity(const void* apContext, unsigned int auiFlags);

struct Visitor_1406d33f0 {
    Wrapper_1406d33f0* captures;

    uint32_t operator()(Element_1406d33f0* element) const
    {
        uint32_t result = 1;
        if (element != 0) {
            Context_1406d33f0* ctx = captures->context;
            TESBoundObject* pointer = element->pointer;
            uint32_t value = element->value;
            ctx->current = pointer;
            LimitHolder_1406d33f0* holder = ctx->holder;
            if (holder != 0) {
                uint32_t limited = value < 1u ? 1u : value;
                holder->limit = limited;
            }
            Context_1406d33f0* ctx2 = captures->context;
            ValidateAndAddToObjectListFunctor* state = captures->state;
            TESBoundObject* current = ctx2->current;
            bool check = HasIndexedStackActivity(ctx2, 0);
            if (!state->ValidateAndAddToObjectList(current, check) || state->flag == 0)
                result = 1;
            else
                result = 0;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1406d33f0
uint32_t FUN_1406d33f0(Array_1406d33f0* array, Wrapper_1406d33f0* wrapper)
{
    Visitor_1406d33f0 visitor = { wrapper };
    uint32_t result = 1;
    uint32_t i = 0;
    for (; i < array->count; ++i) {
        result = visitor(array->items[i]);
        if (result != 1u)
            i = array->count;
    }
    return result;
}
}   // namespace f4m_1406d33f0

// @f4 0x1406d3550
namespace f4m_1406d3550 {
// src: RTTI (the vtables this constructor stores, from the shared symbol map)
class BGSProcedureFind;
class BSFixedString;
class IProcedure;

struct FactoryMap
{
    uint8_t unknown000[8];
};

template <class T, class U, unsigned int N>
class BSTCreateFactoryManager
{
public:
    uint8_t unknown000[8];
    FactoryMap creators;
};

template <class T, class U>
struct BSTDerivedCreator
{
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    explicit AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, IProcedure>, Manager>
{
public:
    explicit AutoRegisterCreator(const BSFixedString& name);
    virtual ~AutoRegisterCreator();
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> Manager;
typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFind, IProcedure>, Manager> Factory;

Manager* FUN_140012080();
void FUN_140012820(FactoryMap* creators, const BSFixedString& name, Factory* const& factory);

template <>
inline Factory::AutoRegisterFactory(const BSFixedString& name)
{
    FUN_140012820(&FUN_140012080()->creators, name, this);
}

template <>
AutoRegisterCreator<BGSProcedureFind, Manager>::AutoRegisterCreator(const BSFixedString& name)
    : Factory(name)
{
}
}   // namespace f4m_1406d3550

// @f4 0x1406d35a0
namespace f4m_1406d35a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf3c88;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406d35a0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf3c88;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d35a0

// @f4 0x1406d3600
namespace f4m_1406d3600 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d3600 {
    ParamArray_1406d3600()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406d3600();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d3600 {
    ParamList_1406d3600() { flag = false; }

    ParamArray_1406d3600 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d3600  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d3600

// @f4 0x1406d3660
namespace f4m_1406d3660 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureFind)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureFind : public BGSProcedureBase
{
public:
    BGSProcedureFind();
};

BGSProcedureFind::BGSProcedureFind()
{
}
}   // namespace f4m_1406d3660

// @f4 0x1406d3790
namespace f4m_1406d3790 {
extern "C" uint8_t FUN_1401a6c20(void* self, uint32_t flags);
extern "C" bool FUN_1406d2bb0(void* self, void* a, uint8_t b);

struct Cls_1406d3790 {
    uint8_t unk00[0x20];
    uint8_t f20;
};

extern "C" uint32_t FUN_1406d3790(Cls_1406d3790* self, void** arg)
{
    void* rbx = *arg;
    uint8_t al = FUN_1401a6c20(arg, 0);
    if (FUN_1406d2bb0(self, rbx, al)) {
        if (self->f20 != 0) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1406d3790

// @f4 0x1406d37f0
namespace f4m_1406d37f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d37f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d37f0

// @f4 0x1406d3840
namespace f4m_1406d3840 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d3840(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d3840

// @f4 0x1406d3890
namespace f4m_1406d3890 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d3890(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d3890

// @f4 0x1406d38e0
namespace f4m_1406d38e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406d38e0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406d38e0

// @f4 0x1406d3940
namespace f4m_1406d3940 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFind, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFind_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406d3940

// @f4 0x1406d3990
namespace f4m_1406d3990 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureFind, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFind
{
public:
	virtual ~BGSProcedureFind() { FUN_140010cf0(this); }

	void* FUN_1406d3990(unsigned int flags);
};

void* BGSProcedureFind::FUN_1406d3990(unsigned int flags)
{
	this->BGSProcedureFind::~BGSProcedureFind();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406d3990

// @f4 0x1406d3a90
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406d3a90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406d3a90(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406d3a90
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d3ab0
namespace f4m_1406d3ab0 {
// src: reasoned name

extern unsigned char DAT_145a03000[];

void* FUN_1406d3ab0()
{
    return DAT_145a03000;
}
}   // namespace f4m_1406d3ab0

// @f4 0x1406d3ac0
namespace f4m_1406d3ac0 {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t FUN_1406d1b60();  // vtable slot 17
    virtual bool FUN_1406d3ac0();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureFind::FUN_1406d3ac0()
{
    return true;
}
}   // namespace f4m_1406d3ac0

// @f4 0x1406d3ad0
namespace f4m_1406d3ad0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d020[];

uint8_t FUN_1406d3ad0(const void*, uint32_t index)
{
    return DAT_14373d020[index].type;
}
}   // namespace f4m_1406d3ad0

// @f4 0x1406d3af0
namespace f4m_1406d3af0 {
// src: reasoned name

extern unsigned char DAT_145a03000[];

void* FUN_1406d3af0()
{
    return DAT_145a03000;
}
}   // namespace f4m_1406d3af0

// @f4 0x1406d3b00
namespace f4m_1406d3b00 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d020[];

const char* FUN_1406d3b00(const void*, uint32_t index)
{
    return DAT_14373d020[index].name;
}
}   // namespace f4m_1406d3b00

// @f4 0x1406d3b20
namespace f4m_1406d3b20 {
extern "C" {
    extern void* DAT_14373d028[];
}

extern "C" void* FUN_1406d3b20(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d028[index];
}
}   // namespace f4m_1406d3b20

// @f4 0x1406d3b40
namespace f4m_1406d3b40 {
// FUN_1406d3b40: calls virtual function 1 of the object in entry a_index of the table DAT_14373d028.
// src: reasoned (name unknown)
class Inner_1406d3b40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406d3b40 {
    Inner_1406d3b40* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406d3b40 DAT_14373d028[];

struct Object_1406d3b40 {
    uint64_t unk00;  // 00

    void FUN_1406d3b40(uint32_t a_index);
};

void Object_1406d3b40::FUN_1406d3b40(uint32_t a_index)
{
    DAT_14373d028[a_index].object->Unk01();
}
}   // namespace f4m_1406d3b40

// @f4 0x1406d3b60
namespace f4m_1406d3b60 {
extern int DAT_145a05298;
extern unsigned char DAT_142cf3c10[];
extern void* DAT_145a05290;
void* FUN_142936bcc(void (*)());
void FUN_142bb9d90();

void* FUN_1406d3b60()
{
    if ((DAT_145a05298 & 1) == 0)
    {
        DAT_145a05298 = DAT_145a05298 | 1;
        DAT_145a05290 = DAT_142cf3c10;
        FUN_142936bcc(FUN_142bb9d90);
    }
    return &DAT_145a05290;
}
}   // namespace f4m_1406d3b60

// @f4 0x1406d3bc0
namespace f4m_1406d3bc0 {
class BSFixedString;
extern BSFixedString DAT_145a03100;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFindParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes> {
public:
    virtual const BSFixedString& FUN_1406d3bc0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>::FUN_1406d3bc0() const
{
    return DAT_145a03100;
}
}   // namespace f4m_1406d3bc0

// @f4 0x1406d3bd0
namespace f4m_1406d3bd0 {
// src: reasoned name

extern unsigned char DAT_145a03100[];

void* FUN_1406d3bd0()
{
    return DAT_145a03100;
}
}   // namespace f4m_1406d3bd0

// @f4 0x1406d3be0
namespace f4m_1406d3be0 {
struct Node_1406d3be0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char value;
};
struct Record_1406d3be0
{
    Node_1406d3be0* target;
};
void FUN_1406d3be0(Record_1406d3be0* record, unsigned char value)
{
    record->target->value = value;
}
}   // namespace f4m_1406d3be0

// @f4 0x1406d3bf0
namespace f4m_1406d3bf0 {
// An object with a byte field at 0x32; the words below it are not read here.
struct SetterTarget
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t value;   // 0x32
};

// Stores a byte into the object's field at 0x32.
void FUN_1406d3bf0(SetterTarget* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d3bf0

// @f4 0x1406d3c00
namespace f4m_1406d3c00 {
// An object with a byte field at 0x20; the words below it are not read here.
struct ByteFieldObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t value;   // 0x20
};

// Stores a byte into the object's field at 0x20.
void FUN_1406d3c00(ByteFieldObject* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d3c00

// @f4 0x1406d3c10
namespace f4m_1406d3c10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406d3c10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406d3c10

// @f4 0x1406d3c30
namespace f4m_1406d3c30 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406d3c30(void **item);
};

bool HolderStub::FUN_1406d3c30(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406d3c30

// @f4 0x1406d3c70
namespace f4m_1406d3c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406d3c70(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d3c70

// @f4 0x1406d3c80
namespace f4m_1406d3c80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d3c80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d3c80

// @f4 0x1406d3cd0
namespace f4m_1406d3cd0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406d3cd0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406d3cd0

// @f4 0x1406d3d20
namespace f4m_1406d3d20 {
// src: RTTI .?AVBGSProcedureFlee@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlee {
public:
    virtual uint32_t FUN_1406d3d20();  // vtable slot 17
};

// Returns the constant 11 for this class.
uint32_t BGSProcedureFlee::FUN_1406d3d20()
{
    return 11;
}
}   // namespace f4m_1406d3d20

// @f4 0x1406d3d30
namespace f4m_1406d3d30 {
struct ActorProcess
{
    void FUN_140e73bd0(bool enabled);
};

struct Actor
{
    uint8_t actorState[0x300];
    ActorProcess* process;

    uint32_t FUN_140db8920();
};

struct PackageData;

struct ProcedureFlag
{
    void* dispatch;
    uint8_t flags;

    bool IsEnabled() const { return (flags & 2) ? true : false; }
};

struct ProcedureArgumentList
{
    ProcedureFlag* FUN_1406c09e0(uint32_t index, PackageData* package);
};

struct ProcedureSubject
{
    Actor* actor;
    void* state;
    PackageData* package;
};

struct ProcedureContext
{
    ProcedureSubject* subject;
};

struct Procedure
{
    void* dispatch;
    ProcedureArgumentList arguments;

    void FUN_1406d4220(ProcedureContext& context);
    void FUN_1406d43f0(ProcedureContext& context);
    void FUN_1406d3d30(ProcedureContext& context);
};

void Procedure::FUN_1406d3d30(ProcedureContext& context)
{
    ProcedureSubject* subject = context.subject;
    Actor* actor = subject->actor;
    ActorProcess* process = actor->process;
    if (process)
    {
        ProcedureFlag* setting = arguments.FUN_1406c09e0(9, subject->package);
        process->FUN_140e73bd0(setting ? setting->IsEnabled() : true);
        switch (actor->FUN_140db8920())
        {
        case 0:
            FUN_1406d4220(context);
            break;
        case 1:
        case 2:
        case 3:
            FUN_1406d43f0(context);
            break;
        }
    }
}
}   // namespace f4m_1406d3d30

// @f4 0x1406d3dd0
namespace f4m_1406d3dd0 {
class BGSProcedureFlee; // src: RTTI
class IProcedure;       // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureFlee, IProcedure>         ProcedureFleeCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03110;
extern "C" uint64_t      DAT_145a05300;
extern "C" uint32_t      DAT_145a05308;
extern "C" void          DAT_142bb9f60();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureFleeFactory() // src: RTTI
{
    DAT_145a03110.Assign( "Flee" );

    if ( ( DAT_145a05308 & 1 ) == 0 )
    {
        DAT_145a05308 |= 1;
        void* self = new ( &DAT_145a05300 )
            AutoRegisterFactory<ProcedureFleeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03110.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03110, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05300 ) AutoRegisterCreator<BGSProcedureFlee, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9f60 );
    }
}
}   // namespace f4m_1406d3dd0

// @f4 0x1406d3f00
namespace f4m_1406d3f00 {
class Actor;
class TESPackage;
class TESObjectREFR;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin();
  BSTArrayConstIterator<ObjectListItem> End() const;
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class FloatData : public IPackageData {
public:
  float value;
};

class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void LocationMethod1();
  virtual void LocationMethod2();
  virtual void LocationMethod3();
  virtual void LocationMethod4();
  virtual void LocationMethod5();
  virtual void LocationMethod6();
  virtual void LocationMethod7();
  virtual void LocationMethod8();
  virtual void LocationMethod9();
  virtual void LocationMethod10();
  virtual void LocationMethod11();
  virtual void LocationMethod12();
  virtual void LocationMethod13();
  virtual void LocationMethod14();
  virtual void LocationMethod15();
  virtual void LocationMethod16();
  virtual void LocationMethod17();
  virtual ObjectHandle GetReference() const;
  virtual bool IsValid() const;
  virtual void LocationMethod20();
  virtual void LocationMethod21();
  virtual void SetRadius(float);
  virtual const BSFixedString &GetTypeName() const;
};
struct LocationCreator {
  virtual ~LocationCreator();
  virtual IAIWorldLocation *Create() const;
  virtual void Destroy(const IAIWorldLocation *) const;
};
extern void *FUN_140005480();
extern const LocationCreator *FUN_140004370(void *, const BSFixedString &);
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
class BGSProcedureFleeExecState {
public:
  void *typeInfo;
  const IAIWorldLocation *pLocation;
  class BGSProcedureTravelExecState *pTravelExecState;
  class BSPathingRequest *spRequest;
  NiPoint3 pFleePoint;
  float fFleeDist, fFleeDestinationRadius, fAvoidNodeRadius, fDialogueTimer,
      fMaxDistRemaining;
  struct AvoidList : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  ObjectHandle hTeleportDoor, hRefFleeTo;
  bool bFleeSucceeded, bUseDynamicGoalLocation, bForgetDeadThreats, bQuiet,
      bFaceFleeTarget;

protected:
  void AddAvoidedRef(ObjectHandle ahRef);
  friend class BGSProcedureFlee;
};

class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureFleeExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  class IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const;
};

extern const float DAT_14371b438, DAT_143727470;

class BGSProcedureFlee : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const {
    return Parameters.FUN_1406c09e0(index, context.Data());
  }

  float GetFloat(const BGSProcessContext &context, unsigned index,
                 float fallback) const {
    FloatData *param = static_cast<FloatData *>(Param(context, index));
    return param ? param->value : fallback;
  }
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Param(context, index);
    return pParam ? pParam->Boolean() : false;
  }

protected:
  void UpdateExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d3f00
void BGSProcedureFlee::UpdateExecState(BGSProcessContext &arContext) const {
  BGSProcedureFleeExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  BGSPackageDataList &data = *arContext.package->data;
  if (pState->AvoidRefsA.size == 0) {
    TargetData *pTarget =
        static_cast<TargetData *>(Parameters.FUN_1406c09e0(0, data));
    if (pTarget) {
      TargetContext targContext(actor, arContext.package->package);
      ObjectListIterInterface *pList = pTarget->GetObjectList();
      if (pList) {
        BSTArrayIterator<ObjectListItem> iter = pList->Begin();
        BSTArrayConstIterator<ObjectListItem> end = pList->End();
        for (; iter.current != end.current; ++iter.current)
          pState->AddAvoidedRef(iter.current->GetTarget(targContext));
      } else {
        pState->AddAvoidedRef(pTarget->GetTarget(targContext));
      }
    }
  }
  const float minimumRadius = DAT_14371b438;
  pState->fFleeDestinationRadius = GetFloat(arContext, 3, minimumRadius);
  pState->fAvoidNodeRadius = GetFloat(arContext, 4, minimumRadius);
  pState->fFleeDist = GetFloat(arContext, 5, DAT_143727470);
  pState->bUseDynamicGoalLocation = GetBool(arContext, 2);
  pState->bForgetDeadThreats = GetBool(arContext, 7);
  pState->bQuiet = GetBool(arContext, 8);
  pState->bFaceFleeTarget = GetBool(arContext, 10);
  pState->fFleeDestinationRadius =
      pState->fFleeDestinationRadius > minimumRadius
          ? pState->fFleeDestinationRadius
          : minimumRadius;
  if (pState->bUseDynamicGoalLocation) {
    const IAIWorldLocation *location = pState->pLocation;
    if (location) {
      const BSFixedString &name = location->GetTypeName();
      const LocationCreator *factory = FUN_140004370(FUN_140005480(), name);
      if (factory)
        factory->Destroy(location);
    }
    pState->pLocation = 0;
  } else if (!pState->pLocation || !pState->pLocation->IsValid()) {
    AllocateLocation(arContext, 1, pState->pLocation);
    if (pState->pLocation && pState->pLocation->IsValid())
      pState->hRefFleeTo = pState->pLocation->GetReference();
    else {
      pState->bUseDynamicGoalLocation = true;
      ObjectHandle cleared =
          BSPointerHandleManagerInterface<TESObjectREFR,
                                          HandleManager>::CreateHandle(0);
      pState->hRefFleeTo = cleared;
    }
  }
}
}   // namespace f4m_1406d3f00
