// src/f4staging/f4blk_1406c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406c7010
namespace f4m_1406c7010 {
extern "C" long _InterlockedExchangeAdd(volatile long* Addend, long Value);

struct Actor_1406c7010;
struct TESRace_1406c7010;
struct RefInterface_1406c7010;

struct Keyword_1406c7010 {
    unsigned char unk00;
};

struct Handle_1406c7010 {
    unsigned char unk00;
};

struct RefVtable_1406c7010 {
    void* unk00;
    void (*release)(RefInterface_1406c7010* self);
};

struct RefInterface_1406c7010 {
    RefVtable_1406c7010* vtable;
    volatile long refCount;

    void DecRef()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            vtable->release(this);
    }
};

struct NiPointerHolder_1406c7010 {
    unsigned char unk00[0x20];
    RefInterface_1406c7010 ref;
};

struct SmartHolder_1406c7010 {
    NiPointerHolder_1406c7010* p;
};

struct ActorRef_1406c7010 {
    NiPointerHolder_1406c7010* volatile object;
};

struct ActorVtable_1406c7010 {
    unsigned char unk00[0x488];
    TESRace_1406c7010* (*getRace)(Actor_1406c7010* self);
};

struct Actor_1406c7010 {
    ActorVtable_1406c7010* vtable;
    unsigned char unk08[0x410];
    TESRace_1406c7010* raceCache;
};

struct TESRace_1406c7010 {
    unsigned char unk00;
};

struct ScrapAllocator_1406c7010 {
    void* unk00;
    void* data;
    unsigned int capacity;
};

struct BSTArrayBase_1406c7010 {
    unsigned int size;
};

struct Array_1406c7010 {
    ScrapAllocator_1406c7010 allocator;
    BSTArrayBase_1406c7010 base;
};

struct AllocatorFunctor_1406c7010 {
    void* vtable;
    ScrapAllocator_1406c7010* allocator;
};

struct BSFixedString {
    void* unk00;
    void* unk08;

    ~BSFixedString();
};

struct Interaction_1406c7010 {
    ScrapAllocator_1406c7010 allocator;
    BSTArrayBase_1406c7010 base;
    unsigned char unk1c[0xc];
    BSFixedString text;
};

struct SubInteraction_1406c7010 {
    unsigned char unk00[0x20];
};

struct EventFilter_1406c7010 {
    unsigned int unk00;
    unsigned char unk04;
    unsigned char unk05[3];
};

extern unsigned char DAT_142c49db8;

bool FUN_1409cc980(Actor_1406c7010& actor);
Keyword_1406c7010* FUN_1401e2a50();
bool FUN_140400050(Actor_1406c7010* actor, Keyword_1406c7010* keyword);
bool FUN_14000ab60(Handle_1406c7010& handle, ActorRef_1406c7010& pointer);
TESRace_1406c7010* FUN_1401e2c10();
void FUN_141b10d00(BSTArrayBase_1406c7010* base);
bool FUN_141b10d50(BSTArrayBase_1406c7010* base, AllocatorFunctor_1406c7010& functor, unsigned int itemSize, unsigned int count);
void FUN_1405aa0f0(EventFilter_1406c7010* filter);
unsigned int FUN_140d74630(Actor_1406c7010* actor);
void FUN_140199140(TESRace_1406c7010* race, unsigned int sex, bool useAlt, unsigned int role, unsigned int id, Actor_1406c7010* actor, const NiPointerHolder_1406c7010& target, const EventFilter_1406c7010* filter, Array_1406c7010* array);
void FUN_1407ff8b0(SubInteraction_1406c7010* item);
void FUN_141b114b0(ScrapAllocator_1406c7010* allocator);
void FUN_141b10fc0(BSTArrayBase_1406c7010* base);

// `anonymous namespace'::NeedToExitPowerArmorToUseTarget(Actor& arActor,
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahTarget)
// src: PC_PDB_2019 0x1406c7010
bool FUN_1406c7010(Actor_1406c7010* actor, Handle_1406c7010* handle)
{
    bool result = false;

    if (FUN_1409cc980(*actor))
    {
        Keyword_1406c7010* keyword = FUN_1401e2a50();
        if (!FUN_140400050(actor, keyword))
        {
            unsigned long long zero = 0;

            EventFilter_1406c7010 filter;
            ActorRef_1406c7010 smart;
            smart.object = (NiPointerHolder_1406c7010*)zero;
            FUN_14000ab60(*handle, smart);

            TESRace_1406c7010* actorRace = actor->vtable->getRace(actor);
            TESRace_1406c7010* powerRace = FUN_1401e2c10();
            TESRace_1406c7010* race;
            if (actorRace == powerRace)
                race = actor->raceCache;
            else
                race = FUN_1401e2c10();

            Array_1406c7010 array;
            array.allocator.unk00 = (void*)zero;
            array.allocator.data = (void*)zero;
            array.allocator.capacity = (unsigned int)zero;
            FUN_141b10d00(&array.base);

            AllocatorFunctor_1406c7010 functor;
            functor.vtable = &DAT_142c49db8;
            functor.allocator = &array.allocator;
            FUN_141b10d50(&array.base, functor, 9, 0x38);

            FUN_1405aa0f0(&filter);

            SmartHolder_1406c7010 smartObject; smartObject.p = smart.object;

            if (race)
            {
                FUN_140199140(race, FUN_140d74630(actor), false, 2, 0x8a, actor, *smartObject.p, &filter, &array);
            }

            unsigned int count = array.base.size;
            if (count != 0)
                result = true;

            if (array.allocator.data)
            {
                if (count != 0)
                {
                    Interaction_1406c7010* item = (Interaction_1406c7010*)array.allocator.data;
                    for (unsigned int i = 0; i != count; ++i)
                    {
                        item->text.~BSFixedString();
                        SubInteraction_1406c7010* sub = (SubInteraction_1406c7010*)item->allocator.data;
                        if (sub)
                        {
                            unsigned int subCount = item->base.size;
                            for (unsigned int j = 0; j < subCount; ++j)
                                FUN_1407ff8b0(&sub[j]);
                            FUN_141b114b0(&item->allocator);
                            item->base.size = (unsigned int)zero;
                        }
                        FUN_141b10fc0(&item->base);
                        ++item;
                    }
                }
                FUN_141b114b0(&array.allocator);
                array.base.size = (unsigned int)zero;
            }
            FUN_141b10fc0(&array.base);

            if (smartObject.p)
                smartObject.p->ref.DecRef();
        }
    }

    return result;
}
}   // namespace f4m_1406c7010

// @f4 0x1406c7320
namespace f4m_1406c7320 {
struct BSFixedString_1406c7320 {
    const char* data;
};

struct _Obj_1406c7320 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c7320 {
    void** vtbl;
    _Obj_1406c7320* GetObj() {
        typedef _Obj_1406c7320* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c7320 {
    const char* key;
    _Val_1406c7320* val;
    _Entry_1406c7320* next;
};

extern "C" {
    extern BSFixedString_1406c7320 DAT_145a030b0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c7320 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c7320* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c7320* entries;

    _Entry_1406c7320* Find(uint32_t h, const BSFixedString_1406c7320& key) {
        _Entry_1406c7320* res = 0;
        if (entries) {
            _Entry_1406c7320* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406c7320* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406c7320() {
    _Table_1406c7320* tbl = FUN_140012080();
    const BSFixedString_1406c7320& k = DAT_145a030b0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406c7320* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c7320* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c7320

// @f4 0x1406c73e0
namespace f4m_1406c73e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c73e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c73e0

// @f4 0x1406c7460
namespace f4m_1406c7460 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c7460(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c7460

// @f4 0x1406c74f0
namespace f4m_1406c74f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406c74f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406c74f0

// @f4 0x1406c7510
namespace f4m_1406c7510 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406c7510(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406c7510

// @f4 0x1406c7560
namespace f4m_1406c7560 {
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

bool FUN_1406c7560(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c7560

// @f4 0x1406c75b0
namespace f4m_1406c75b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406c75b0(ManagedObject* const& object)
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
}   // namespace f4m_1406c75b0

// @f4 0x1406c7650
namespace f4m_1406c7650 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c7650 {
    TESForm* form;
};

struct FormTypeCollector1406c7650 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406c7650* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c7650(FormTypeCollector1406c7650* collector, const FormEntry1406c7650& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c7650

// @f4 0x1406c7690
namespace f4m_1406c7690 {
void FUN_1400115b0(void* apArg1);

int FUN_1406c7690(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406c7690

// @f4 0x1406c76d0
namespace f4m_1406c76d0 {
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
int FUN_1406c76d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c76d0

// @f4 0x1406c7700
namespace f4m_1406c7700 {
class BGSProcedureActivate;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureActivate, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406c7700

// @f4 0x1406c7750
namespace f4m_1406c7750 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf2558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406c7750(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf2558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c7750

// @f4 0x1406c77a0
namespace f4m_1406c77a0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c77a0 {
    ParamArray_1406c77a0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406c77a0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c77a0 {
    ParamList_1406c77a0() { flag = false; }

    ParamArray_1406c77a0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c77a0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c77a0

// @f4 0x1406c7880
namespace f4m_1406c7880 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureActivate)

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
class BGSProcedureActivate : public BGSProcedureBase
{
public:
    BGSProcedureActivate();
};

BGSProcedureActivate::BGSProcedureActivate()
{
}
}   // namespace f4m_1406c7880

// @f4 0x1406c7940
namespace f4m_1406c7940 {
struct SharedCounted_1406c7940
{
    long refCount;
};

struct Inner_1406c7940
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct Holder_1406c7940
{
    SharedCounted_1406c7940* shared;
    Inner_1406c7940* inner;
};

void FUN_14000da30(SharedCounted_1406c7940* shared, int destroy);

void FUN_1406c7940(Holder_1406c7940* holder)
{
    Inner_1406c7940* inner = holder->inner;
    if (inner != 0)
    {
        if (_InterlockedDecrement(&inner->refCount) == 0)
            inner->unk00(1);
    }

    SharedCounted_1406c7940* shared = holder->shared;
    if (shared != 0)
    {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            FUN_14000da30(shared, 1);
    }
}
}   // namespace f4m_1406c7940

// @f4 0x1406c79d0
namespace f4m_1406c79d0 {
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
//   AutoRegisterCreator<BGSProcedureActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c79d0

// @f4 0x1406c7a20
namespace f4m_1406c7a20 {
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
void* FUN_1406c7a20(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406c7a20

// @f4 0x1406c7a70
namespace f4m_1406c7a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406c7a70(void* apArg1, int apArg2)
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
}   // namespace f4m_1406c7a70

// @f4 0x1406c7ad0
namespace f4m_1406c7ad0 {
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
void* FUN_1406c7ad0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406c7ad0

// @f4 0x1406c7b20
namespace f4m_1406c7b20 {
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
//   BSTDerivedCreator<BGSProcedureActivate, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c7b20

// @f4 0x1406c7b70
namespace f4m_1406c7b70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf2478;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406c7b70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf2478;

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
}   // namespace f4m_1406c7b70

// @f4 0x1406c7bc0
namespace f4m_1406c7bc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cf2490;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406c7bc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cf2490;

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
}   // namespace f4m_1406c7bc0

// @f4 0x1406c7c10
namespace f4m_1406c7c10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureActivate
{
public:
	virtual ~BGSProcedureActivate() { FUN_140010cf0(this); }

	void* FUN_1406c7c10(unsigned int flags);
};

void* BGSProcedureActivate::FUN_1406c7c10(unsigned int flags)
{
	this->BGSProcedureActivate::~BGSProcedureActivate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406c7c10

// @f4 0x1406c7c70
namespace f4m_1406c7c70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406c3d80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406c7c70(void* apArg1, int apArg2)
{
    FUN_1406c3d80(apArg1, apArg2);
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
}   // namespace f4m_1406c7c70

// @f4 0x1406c7d70
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c7d70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406c7d70(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406c7d70
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c7e10
namespace f4m_1406c7e10 {
struct FUN_1406c7e10_Param
{
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint32_t unk98;
    uint8_t unk9c[0x04];
    uint32_t unk0a0;
};

extern "C" uint64_t FUN_1406c7e10(FUN_1406c7e10_Param* self)
{
    uint32_t count = self->unk0a0;

    if (count == 0)
    {
        return 0;
    }

    uint64_t index = (uint64_t)(count - 1);
    uint64_t base = self->unk90;
    return base + (index * 9 * 8);
}
}   // namespace f4m_1406c7e10

// @f4 0x1406c7e30
namespace f4m_1406c7e30 {
struct Record_1406c7e30
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char FUN_1406c7e30(const Record_1406c7e30* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 2);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1406c7e30

// @f4 0x1406c7e40
namespace f4m_1406c7e40 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373bdb0[];

uint8_t FUN_1406c7e40(const void*, uint32_t index)
{
    return DAT_14373bdb0[index].type;
}
}   // namespace f4m_1406c7e40

// @f4 0x1406c7e60
namespace f4m_1406c7e60 {
struct Record_1406c7e60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int flags;
};
unsigned char FUN_1406c7e60(const Record_1406c7e60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1406c7e60

// @f4 0x1406c7f30
namespace f4m_1406c7f30 {
extern "C" {
    bool FUN_1406c7f30(void* param_rcx);
}

extern "C" bool FUN_1406c7f30(void* param_rcx) {
    struct UnkStruct {
        uint64_t unk00;
        uint32_t field_8;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint32_t val = self->field_8;
    bool result = ((val & 0x1c000) == 0x8000);

    return result;
}
}   // namespace f4m_1406c7f30

// @f4 0x1406c7f50
namespace f4m_1406c7f50 {
// A 72-byte entry with a sub-record at 0x38.
struct Entry_1406c7f50
{
    uint8_t unk00[0x38];
    uint8_t sub[0x10]; // 0x38
};

void FUN_1400dce30(void* target, Entry_1406c7f50* entry, void* sub, Entry_1406c7f50* next, void* nextSub, bool flag);

struct Object_1406c7f50
{
    void FUN_1406c7f50(uint32_t index, void* target);

    uint8_t          unk00[0x90];
    Entry_1406c7f50* entries; // 0x90
};

void Object_1406c7f50::FUN_1406c7f50(uint32_t index, void* target)
{
    Entry_1406c7f50* a = &entries[index];
    Entry_1406c7f50* b = &entries[index + 1];
    FUN_1400dce30(target, a, a->sub, b, b->sub, false);
}
}   // namespace f4m_1406c7f50

// @f4 0x1406c7fb0
namespace f4m_1406c7fb0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373bdb0[];

const char* FUN_1406c7fb0(const void*, uint32_t index)
{
    return DAT_14373bdb0[index].name;
}
}   // namespace f4m_1406c7fb0

// @f4 0x1406c7fd0
namespace f4m_1406c7fd0 {
extern "C" {
    extern void* DAT_14373bdb8[];
}

extern "C" void* FUN_1406c7fd0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373bdb8[index];
}
}   // namespace f4m_1406c7fd0

// @f4 0x1406c7ff0
namespace f4m_1406c7ff0 {
// FUN_1406c7ff0: calls virtual function 1 of the object in entry a_index of the table DAT_14373bdb8.
// src: reasoned (name unknown)
class Inner_1406c7ff0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c7ff0 {
    Inner_1406c7ff0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c7ff0 DAT_14373bdb8[];

struct Object_1406c7ff0 {
    uint64_t unk00;  // 00

    void FUN_1406c7ff0(uint32_t a_index);
};

void Object_1406c7ff0::FUN_1406c7ff0(uint32_t a_index)
{
    DAT_14373bdb8[a_index].object->Unk01();
}
}   // namespace f4m_1406c7ff0
