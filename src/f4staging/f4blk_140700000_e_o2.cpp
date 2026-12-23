// src/f4staging/f4blk_140700000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x14070e080
namespace f4m_14070e080 {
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
int FUN_14070e080(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14070e080

// @f4 0x14070e120
namespace f4m_14070e120 {
struct Procedure;
struct Actor;
struct ProcedureContext;

struct ProcedureVisitor
{
    Actor* actor;
    ProcedureContext* context;
};

struct ProcedureList
{
    Procedure** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Procedure** Iterator(uint32_t index, uint32_t entryCount) const
    {
        Procedure** iterator = 0;
        if (entryCount)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t FUN_14070e270(Procedure* procedure, Actor* actor, ProcedureContext* context);

uint32_t FUN_14070e120(const ProcedureList* procedures, const ProcedureVisitor* visitor)
{
    uint32_t status = 1;
    const uint32_t count = procedures->count;
    Procedure** current = procedures->Iterator(0, count);
    Procedure** end = procedures->Iterator(count, count);
    for (; current != end; ++current)
    {
        status = FUN_14070e270(*current, visitor->actor, visitor->context);
        if (status != 1)
        {
            break;
        }
    }
    return status;
}
}   // namespace f4m_14070e120

// @f4 0x14070e1b0
namespace f4m_14070e1b0 {
// A 16-byte element of the visited array.
struct VisitedPair14070e1b0 {
    void* first;
    void* second;
};

struct VisitedPairArray14070e1b0 {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        VisitedPair14070e1b0* current;
        Iterator(VisitedPair14070e1b0* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        VisitedPair14070e1b0* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data)); }
    Iterator end()
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data) + itemCount.size);
    }
};

int FUN_14071eb10(void* visitor, VisitedPair14070e1b0* item);

// src: reasoned name (passes each element to the visitor; stops at the first result other than continue)
int FUN_14070e1b0(VisitedPairArray14070e1b0* array, void* visitor)
{
    int result = 1;
    for (VisitedPairArray14070e1b0::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        result = FUN_14071eb10(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14070e1b0

// @f4 0x14070e220
namespace f4m_14070e220 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14070e220 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock14070e220* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock14070e220* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14070e220 {
    explicit ReadLockGuard14070e220(ReadWriteLock14070e220* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard14070e220() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock14070e220* lock;
};

struct Collection14070e220 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14070e220 lock;  // 78

    void FUN_14070e220(void* argument);
};
// Work on the items with `argument`.
void FUN_14070e1b0(void* items, void* argument) throw();

// Run FUN_14070e1b0 on the items under the read lock.
void Collection14070e220::FUN_14070e220(void* argument)
{
    ReadLockGuard14070e220 guard(&lock);
    FUN_14070e1b0(items, argument);
}
}   // namespace f4m_14070e220

// @f4 0x14070e270
namespace f4m_14070e270 {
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
uint32_t FUN_14070e270(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_14070e270(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_14070e270

// @f4 0x14070e340
namespace f4m_14070e340 {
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
uint32_t FUN_14070e340(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_14070e340

// @f4 0x14070e550
namespace f4m_14070e550 {
class LockedKeyCollection;
class KeyTable14070e550;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14070e3d0(KeyTable14070e550* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_14070e550(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable14070e550* table = reinterpret_cast<KeyTable14070e550*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_14070e3d0(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_14070e550

// @f4 0x14070e590
namespace f4m_14070e590 {
// FUN_14070e590: reads a form ID from the save stream and resolves it to a MagicItem (null when
// the form is missing or not a MagicItem). Returns whether the read succeeded.

class MagicItem : public TESForm
{
};

class LoadStream;

bool FUN_140d06bc0(LoadStream* a_stream, unsigned int* a_formID);
TESForm* FUN_140152c90(unsigned int a_formID);

bool FUN_14070e590(LoadStream* a_stream, MagicItem** a_item)
{
    unsigned int formID = 0;
    bool result = FUN_140d06bc0(a_stream, &formID);
    *a_item = dynamic_cast<MagicItem*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_14070e590

// @f4 0x14070e5f0
namespace f4m_14070e5f0 {
class BGSProcedureUseMagic;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureUseMagic, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_14070e5f0

// @f4 0x14070e640
namespace f4m_14070e640 {
// The constructor of the factory that registers the BGSProcedureUseMagic creator with the procedure factory
// manager under its name (class names from RTTI).

class BSFixedString;
class IProcedure;
class BGSProcedureUseMagic;

template <class Derived, class Base>
struct BSTDerivedCreator  // src: RTTI
{
    virtual Base* Create() const;
};

class CreatorTable
{
public:
    void FUN_140012820(const BSFixedString& name, const void* const& creator);  // inserts name -> creator
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager  // src: RTTI
{
public:
    void* unknown000;
    CreatorTable creators;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;

ProcedureFactoryManager* FUN_140012080();  // the manager singleton

template <class Creator, class Manager>
class AutoRegisterFactory : public Creator  // src: RTTI
{
public:
    AutoRegisterFactory(const BSFixedString& name);
};

template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, ProcedureFactoryManager>::AutoRegisterFactory(
    const BSFixedString& name)
{
    FUN_140012080()->creators.FUN_140012820(name, this);
}
}   // namespace f4m_14070e640

// @f4 0x14070e690
namespace f4m_14070e690 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_14070e690 {
    ParamArray_14070e690()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_14070e690();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_14070e690 {
    ParamList_14070e690() { flag = false; }

    ParamArray_14070e690 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_14070e690  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped();
}   // namespace f4m_14070e690

// @f4 0x14070e710
namespace f4m_14070e710 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseMagic)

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
class BGSProcedureUseMagic : public BGSProcedureBase
{
public:
    BGSProcedureUseMagic();
};

BGSProcedureUseMagic::BGSProcedureUseMagic()
{
}
}   // namespace f4m_14070e710

// @f4 0x14070e7f0
namespace f4m_14070e7f0 {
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
void* FUN_14070e7f0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14070e7f0

// @f4 0x14070e840
namespace f4m_14070e840 {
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
void* FUN_14070e840(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14070e840

// @f4 0x14070e890
namespace f4m_14070e890 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14070e890(void* apArg1, int apArg2)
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
}   // namespace f4m_14070e890

// @f4 0x14070e8f0
namespace f4m_14070e8f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14070e8f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_14070e8f0

// @f4 0x14070e940
namespace f4m_14070e940 {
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
//   BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUseMagic_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_14070e940

// @f4 0x14070e990
namespace f4m_14070e990 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfa168;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14070e990(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfa168;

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
}   // namespace f4m_14070e990

// @f4 0x14070e9e0
namespace f4m_14070e9e0 {
class BGSProcedureUseMagic;
void FUN_140010cf0(BGSProcedureUseMagic* procedure);   // base procedure destructor

// src: RTTI BGSProcedureUseMagic
class BGSProcedureUseMagic {
public:
    virtual ~BGSProcedureUseMagic() { FUN_140010cf0(this); }
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BGSProcedureUseMagic vtable slot 0, the scalar deleting destructor)
BGSProcedureUseMagic* BGSProcedureUseMagic_ScalarDeletingDestructor(BGSProcedureUseMagic* procedure, uint32_t flags)
{
    procedure->BGSProcedureUseMagic::~BGSProcedureUseMagic();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, procedure, 0);
    }
    return procedure;
}
}   // namespace f4m_14070e9e0

// @f4 0x14070ea40
namespace f4m_14070ea40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfa168[];
extern unsigned char DAT_142cfa188[];
extern unsigned char DAT_142cfa1d8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140437780(void*);
void* FUN_14070d000(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14070ea40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfa188;
    apArg1->m8 = DAT_142cfa1d8;
    FUN_14070d000(apArg1, apArg2);
    FUN_140437780(&apArg1->m8);
    apArg1->m8 = DAT_142cfa168;
    apArg1->m0 = DAT_142c49808;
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
}   // namespace f4m_14070ea40

// @f4 0x14070eb80
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_14070eb80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_14070eb80(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_14070eb80
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x14070eba0
namespace f4m_14070eba0 {
uint64_t FUN_140e11730();
typedef uint64_t (*HelperCallback14070eba0_2b)(uint64_t, uint32_t);

void FUN_14070eba0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_140e11730();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x3e0);
    reinterpret_cast<HelperCallback14070eba0_2b>(value3)(arg1, static_cast<uint32_t>(callResult1));
    return;
}
}   // namespace f4m_14070eba0

// @f4 0x14070ebd0
namespace f4m_14070ebd0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143741b50[];

unsigned char FUN_14070ebd0(void* apThis, unsigned int auiIndex)
{
	return DAT_143741b50[auiIndex].ucValue;
}
}   // namespace f4m_14070ebd0

// @f4 0x14070ebf0
namespace f4m_14070ebf0 {
extern "C" {
    extern void* DAT_143741b40[];
}

extern "C" void* FUN_14070ebf0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741b40[index];
}
}   // namespace f4m_14070ebf0

// @f4 0x14070ec10
namespace f4m_14070ec10 {
extern "C" {
    extern void* DAT_143741b48[];
}

extern "C" void* FUN_14070ec10(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_143741b48[index];
}
}   // namespace f4m_14070ec10

// @f4 0x14070ec30
namespace f4m_14070ec30 {
// FUN_14070ec30: calls virtual function 1 of the object in entry a_index of the table DAT_143741b48.
// src: reasoned (name unknown)
class Inner_14070ec30 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_14070ec30 {
    Inner_14070ec30* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_14070ec30 DAT_143741b48[];

struct Object_14070ec30 {
    uint64_t unk00;  // 00

    void FUN_14070ec30(uint32_t a_index);
};

void Object_14070ec30::FUN_14070ec30(uint32_t a_index)
{
    DAT_143741b48[a_index].object->Unk01();
}
}   // namespace f4m_14070ec30

// @f4 0x14070ec50
namespace f4m_14070ec50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14070ec50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14070ec50

// @f4 0x14070ec60
namespace f4m_14070ec60 {
// FUN_14070ec60: whether the pointer at +0x28 is set.
// src: reasoned (name unknown)
struct Object_14070ec60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28

    bool FUN_14070ec60();
};

bool Object_14070ec60::FUN_14070ec60()
{
    return value != 0;
}
}   // namespace f4m_14070ec60

// @f4 0x14070ec70
namespace f4m_14070ec70 {
struct Object_14070ec70
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

// Returns the 32-bit field at offset 0x30.
uint32_t FUN_14070ec70(const Object_14070ec70* object)
{
    return object->value;
}
}   // namespace f4m_14070ec70

// @f4 0x14070ec80
namespace f4m_14070ec80 {
// FUN_14070ec80: returns entry a_index of the pointer array whose data is at +0x20.
// src: reasoned (name unknown)
struct Object_14070ec80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   data;  // 20

    void* FUN_14070ec80(uint32_t a_index);
};

void* Object_14070ec80::FUN_14070ec80(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_14070ec80

// @f4 0x14070ec90
namespace f4m_14070ec90 {
class BSFixedString;
extern BSFixedString DAT_145a03210;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseMagicParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes> {
public:
    virtual const BSFixedString& FUN_14070ec90() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::FUN_14070ec90() const
{
    return DAT_145a03210;
}
}   // namespace f4m_14070ec90

// @f4 0x14070eca0
namespace f4m_14070eca0 {
class BSFixedString;
extern BSFixedString DAT_145a03218;

class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_14070eca0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::FUN_14070eca0() const
{
    return DAT_145a03218;
}
}   // namespace f4m_14070eca0

// @f4 0x14070ecb0
namespace f4m_14070ecb0 {
// src: reasoned name

extern unsigned char DAT_145a03210[];

void* FUN_14070ecb0()
{
    return DAT_145a03210;
}
}   // namespace f4m_14070ecb0

// @f4 0x14070ecc0
namespace f4m_14070ecc0 {
uint64_t *FUN_14070ecc0(uint64_t *destination, uint64_t first,
                        uint64_t second) {
  destination[0] = first;
  destination[1] = second;
  return destination;
}
}   // namespace f4m_14070ecc0

// @f4 0x14070ece0
namespace f4m_14070ece0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14070ece0(void **item);
};

bool HolderStub::FUN_14070ece0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14070ece0

// @f4 0x14070ed20
namespace f4m_14070ed20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14070ed20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14070ed20

// @f4 0x14070ed30
namespace f4m_14070ed30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14070ed30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14070ed30

// @f4 0x14070ed80
namespace f4m_14070ed80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14070ed80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14070ed80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14070ed80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14070ed80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14070ed80(void* context, Entry14070ed80** item)
{
    EntryManager14070ed80* manager = DAT_1458cd0a0;
    Entry14070ed80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14070ed80

// @f4 0x14070edd0
namespace f4m_14070edd0 {
// src: RTTI .?AVBGSProcedureUseWeapon@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseWeapon {
public:
    virtual uint32_t FUN_14070edd0();  // vtable slot 17
};

// Returns the constant 20 for this class.
uint32_t BGSProcedureUseWeapon::FUN_14070edd0()
{
    return 20;
}
}   // namespace f4m_14070edd0
