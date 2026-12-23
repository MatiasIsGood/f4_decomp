// src/f4staging/f4blk_140710000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140716140
namespace f4m_140716140 {
void FUN_140011500(void* target);

int32_t FUN_140716140(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_140716140

// @f4 0x140716170
namespace f4m_140716170 {
void FUN_1400115b0(void* target);

int32_t FUN_140716170(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_140716170

// @f4 0x140716190
namespace f4m_140716190 {
struct BSFixedString_140716190 {
    const char* data;
};

struct _Obj_140716190 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140716190 {
    void** vtbl;
    _Obj_140716190* GetObj() {
        typedef _Obj_140716190* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140716190 {
    const char* key;
    _Val_140716190* val;
    _Entry_140716190* next;
};

extern "C" {
    extern BSFixedString_140716190 DAT_145a03240;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140716190 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140716190* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140716190* entries;

    _Entry_140716190* Find(uint32_t h, const BSFixedString_140716190& key) {
        _Entry_140716190* res = 0;
        if (entries) {
            _Entry_140716190* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_140716190* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140716190() {
    _Table_140716190* tbl = FUN_140012080();
    const BSFixedString_140716190& k = DAT_145a03240;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_140716190* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140716190* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140716190

// @f4 0x140716250
namespace f4m_140716250 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140716250(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140716250

// @f4 0x1407162d0
namespace f4m_1407162d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407162d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407162d0

// @f4 0x140716380
namespace f4m_140716380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140716380(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140716380

// @f4 0x1407163d0
namespace f4m_1407163d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407163d0(ManagedObject* const& object)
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
}   // namespace f4m_1407163d0

// @f4 0x140716450
namespace f4m_140716450 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140716450(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140716450

// @f4 0x140716470
namespace f4m_140716470 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140716470(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140716470

// @f4 0x1407164c0
namespace f4m_1407164c0 {
// src: modding community (TESForm_1407164c0, formType at 0x1A)
struct TESForm_1407164c0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_1407164c0* const& form);

struct FormTypeFilter_1407164c0
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_1407164c0(const FormTypeFilter_1407164c0* filter, TESForm_1407164c0* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1407164c0

// @f4 0x140716500
namespace f4m_140716500 {
void FUN_1400115b0(void* apArg1);

int FUN_140716500(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140716500

// @f4 0x140716540
namespace f4m_140716540 {
struct Form_140716540
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140716540
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140716540** form);

struct Functor_140716540
{
    const uint8_t* formType;
    Collector_140716540** collector;

    uint32_t operator()(Form_140716540** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140716540(Functor_140716540* self, Form_140716540** form)
{
    return (*self)(form);
}
}   // namespace f4m_140716540

// @f4 0x140716590
namespace f4m_140716590 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140716590(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140716590

// @f4 0x1407165d0
namespace f4m_1407165d0 {
class BGSProcedureWander;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureWander, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureWander, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1407165d0

// @f4 0x140716620
namespace f4m_140716620 {
class BGSProcedureWander;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureWander, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    FUN_140012080()->creators.FUN_140012820(key, creator);
}
}   // namespace f4m_140716620

// @f4 0x140716670
namespace f4m_140716670 {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void FUN_141b10fd0(HeapArrayStorage* storage) throw();
void FUN_141b10d00(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    virtual void Evaluate();
    ConditionArray conditions;

    struct Target
    {
        uint32_t id;
        void* object;

        Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureBase() throw() {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template<class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base
{
public:
    virtual void Evaluate();

    __forceinline BGSProcedureTyped() throw() {}
};

typedef BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> WanderProcedure;

WanderProcedure* FUN_140716670(WanderProcedure* procedure)
{
    procedure->WanderProcedure::BGSProcedureTyped();
    return procedure;
}
}   // namespace f4m_140716670

// @f4 0x140716700
namespace f4m_140716700 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureWander)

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
class BGSProcedureWander : public BGSProcedureBase
{
public:
    BGSProcedureWander();
};

BGSProcedureWander::BGSProcedureWander()
{
}
}   // namespace f4m_140716700

// @f4 0x1407167e0
namespace f4m_1407167e0 {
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
void* FUN_1407167e0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407167e0

// @f4 0x140716830
namespace f4m_140716830 {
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
void* FUN_140716830(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140716830

// @f4 0x140716880
namespace f4m_140716880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140716880(void* apArg1, int apArg2)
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
}   // namespace f4m_140716880

// @f4 0x1407168e0
namespace f4m_1407168e0 {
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
void* FUN_1407168e0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407168e0

// @f4 0x140716930
namespace f4m_140716930 {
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
//   BSTDerivedCreator<BGSProcedureWander, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureWander_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_140716930

// @f4 0x140716980
namespace f4m_140716980 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureWander, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureWander
{
public:
	virtual ~BGSProcedureWander() { FUN_140010cf0(this); }

	void* FUN_140716980(unsigned int flags);
};

void* BGSProcedureWander::FUN_140716980(unsigned int flags)
{
	this->BGSProcedureWander::~BGSProcedureWander();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140716980

// @f4 0x1407169e0
namespace f4m_1407169e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfb2f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140715180(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1407169e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfb2f8;
    FUN_140715180(apArg1, apArg2);
    if (apArg1->m20 != 0)
    {
        Object2* value2 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace f4m_1407169e0

// @f4 0x140716b20
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140716b20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_140716b20(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_140716b20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140716b40
namespace f4m_140716b40 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143742910[];

unsigned char FUN_140716b40(void* apThis, unsigned int auiIndex)
{
	return DAT_143742910[auiIndex].ucValue;
}
}   // namespace f4m_140716b40

// @f4 0x140716b60
namespace f4m_140716b60 {
extern "C" char DAT_143742900[];

void* FUN_140716b60(void* self, unsigned i) { return *(void**)(DAT_143742900 + (unsigned __int64)i * 24); }
}   // namespace f4m_140716b60

// @f4 0x140716b80
namespace f4m_140716b80 {
extern "C" char DAT_143742908[];

void* FUN_140716b80(void* self, unsigned i) { return *(void**)(DAT_143742908 + (unsigned __int64)i * 24); }
}   // namespace f4m_140716b80

// @f4 0x140716ba0
namespace f4m_140716ba0 {
// FUN_140716ba0: calls virtual function 1 of the object in entry a_index of the table DAT_143742908.
// src: reasoned (name unknown)
class Inner_140716ba0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140716ba0 {
    Inner_140716ba0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140716ba0 DAT_143742908[];

struct Object_140716ba0 {
    uint64_t unk00;  // 00

    void FUN_140716ba0(uint32_t a_index);
};

void Object_140716ba0::FUN_140716ba0(uint32_t a_index)
{
    DAT_143742908[a_index].object->Unk01();
}
}   // namespace f4m_140716ba0

// @f4 0x140716bc0
namespace f4m_140716bc0 {
// FUN_140716bc0: 8 bytes.
// Returns the byte stored at offset 0x183 in the object pointed to by its argument.
uint8_t FUN_140716bc0(void* a)
{
    return *(uint8_t*)((char*)a + 0x183);
}
}   // namespace f4m_140716bc0

// @f4 0x140716bd0
namespace f4m_140716bd0 {
class BSFixedString;
extern BSFixedString DAT_145a03240;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureWanderParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes> {
public:
    virtual const BSFixedString& FUN_140716bd0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureWanderParamTypes>::FUN_140716bd0() const
{
    return DAT_145a03240;
}
}   // namespace f4m_140716bd0

// @f4 0x140716be0
namespace f4m_140716be0 {
// src: reasoned name

extern unsigned char DAT_145a03248[];

void* FUN_140716be0()
{
    return DAT_145a03248;
}
}   // namespace f4m_140716be0

// @f4 0x140716bf0
namespace f4m_140716bf0 {
// src: reasoned name

extern unsigned char DAT_145a03240[];

void* FUN_140716bf0()
{
    return DAT_145a03240;
}
}   // namespace f4m_140716bf0

// @f4 0x140716c00
namespace f4m_140716c00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140716c00(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_140716c00

// @f4 0x140716c20
namespace f4m_140716c20 {
// FUN_140716c20: sets the float at +0x17C.
// src: reasoned (name unknown)
struct Object_140716c20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint32_t unk178;  // 178
    float    value;  // 17C

    void FUN_140716c20(float a_value);
};

void Object_140716c20::FUN_140716c20(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140716c20

// @f4 0x140716c30
namespace f4m_140716c30 {
// FUN_140716c30: sets the float at +0x178.
// src: reasoned (name unknown)
struct Object_140716c30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    float    value;  // 178

    void FUN_140716c30(float a_value);
};

void Object_140716c30::FUN_140716c30(float a_value)
{
    value = a_value;
}
}   // namespace f4m_140716c30

// @f4 0x140716c40
namespace f4m_140716c40 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void FUN_1424891f0(void*);

void FUN_140716c40(Object* apArg1)
{
    FUN_1424891f0(&apArg1->m8);
}
}   // namespace f4m_140716c40

// @f4 0x140716c50
namespace f4m_140716c50 {
struct Object
{
    uint8_t unknown000[0x180];
    uint8_t unknown180;
    uint8_t unknown181;
};

void FUN_140716c50(Object* object, uint8_t value)
{
    object->unknown181 = value;
    if (value != 0)
    {
        object->unknown180 = 0;
    }
}
}   // namespace f4m_140716c50

// @f4 0x140716c70
namespace f4m_140716c70 {
struct Object
{
    uint8_t unknown000[0x180];
    uint8_t unknown180;
    uint8_t unknown181;
};

void FUN_140716c70(Object* object, uint8_t value)
{
    object->unknown180 = value;
    if (value != 0)
        object->unknown181 = 0;
}
}   // namespace f4m_140716c70

// @f4 0x140716c90
namespace f4m_140716c90 {
struct Obj {
    char m_pad[0x182];
    unsigned char m_value;
};

void FUN_140716c90(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140716c90

// @f4 0x140716ca0
namespace f4m_140716ca0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140716ca0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140716ca0

// @f4 0x140716cc0
namespace f4m_140716cc0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140716cc0(void **item);
};

bool HolderStub::FUN_140716cc0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140716cc0

// @f4 0x140716d00
namespace f4m_140716d00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140716d00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140716d00

// @f4 0x140716d10
namespace f4m_140716d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140716d10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140716d10

// @f4 0x140716d60
namespace f4m_140716d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140716d60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140716d60

// @f4 0x140716db0
namespace f4m_140716db0 {
struct Info_140716db0
{
    char pad00[0x24];
    uint32_t flags;             // 0x24

    bool IsActive() const { return (uint8_t)(flags >> 3) & 1; }
};

struct Node_140716db0
{
    char pad00[0x18];
    Info_140716db0* info;       // 0x18
    char pad20[0x33 - 0x20];
    uint8_t stop;               // 0x33
};

struct Item_140716db0
{
    Node_140716db0* node;       // 0x00
};

class Visitor_140716db0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Visit(Item_140716db0* item);   // slot 12
};

class BGSVisitProceduresProcess_140716db0
{
public:
    virtual void v00();
    virtual void FUN_140716db0(Visitor_140716db0* visitor, Item_140716db0* item);   // slot 1

    bool active;                // 0x08
};

void BGSVisitProceduresProcess_140716db0::FUN_140716db0(Visitor_140716db0* visitor, Item_140716db0* item)
{
    if (item->node->info->IsActive())
        active = true;
    visitor->Visit(item);
    if (item->node->stop)
        active = false;
}
}   // namespace f4m_140716db0

// @f4 0x140716e10
namespace f4m_140716e10 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_142c93808[];
extern uint8_t DAT_142cfb518[];
uint64_t FUN_140005480();
uint64_t FUN_140004370(uint64_t, uint64_t);

void FUN_140716e10(uint64_t *argument1)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  value1 = (int64_t *)argument1[1];
  *argument1 = (uint64_t)DAT_142cfb518;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    value3 = FUN_140005480();
    value4 = (int64_t *)FUN_140004370((uint64_t)(value3),(uint64_t)(value2));
    if (value4 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));
    }
  }
  argument1[1] = 0;
  *argument1 = (uint64_t)DAT_142c93808;
  return;
}
}   // namespace f4m_140716e10

// @f4 0x140716e90
namespace f4m_140716e90 {
struct Ctx_140716e90 {
    char pad[0x32];
    uint8_t flag;
};

struct Visitor_140716e90;

struct Target_140716e90 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Process(Ctx_140716e90** ctx, Visitor_140716e90* visitor);
};

struct Visitor_140716e90 {
    virtual void v0();
    virtual void FUN_140716e90(Target_140716e90* target, Ctx_140716e90** ctx);
    char pad[0x21 - 0x8];
    uint8_t stop;
};

void Visitor_140716e90::FUN_140716e90(Target_140716e90* target, Ctx_140716e90** ctx) {
    if (!stop) {
        target->Process(ctx, this);
        if (stop)
            (*ctx)->flag = 0;
    }
}
}   // namespace f4m_140716e90

// @f4 0x140716ee0
namespace f4m_140716ee0 {
class BGSVisitProceduresInitActorLocation;
class IAIWorldLocation;
struct Owner_140004370;
void * ScatterTableFindValue_140004370(Owner_140004370 *, unsigned __int64 const &);
class BGSVisitProceduresInitActorLocation {
public:
    void SetInitialLocation(IAIWorldLocation const * apLoc);
};

uint8_t * FUN_140005480();

// src: PC_PDB_2019 0x140716ee0
void BGSVisitProceduresInitActorLocation::SetInitialLocation(IAIWorldLocation const * apLoc)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoc;
    int64_t *v1;
    uint64_t *p_Var2;
    int64_t *v4;
    uint64_t v5;

    if (a1 != (uint8_t *)0x0) {
        v1 = *(int64_t **)(self + 8);
        if (v1 != (int64_t *)0x0) {
            p_Var2 = (uint64_t *)(*(uint64_t (**)(int64_t *))(*v1 + 0xb8))(v1);
            v4 = (int64_t *)(((uint8_t *)(ScatterTableFindValue_140004370((Owner_140004370 *)((uint8_t *)(FUN_140005480())), *(unsigned __int64 const *)(p_Var2)))));
            if (v4 != (int64_t *)0x0) {
                (*(void (**)(int64_t *, int64_t *))(*v4 + 0x10))(v4,v1);
            }
        }
        v5 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
        self[0x21] = (uint8_t)0x1;
        *(uint64_t *)(self + 8) = v5;
    }
    return;
}
}   // namespace f4m_140716ee0

// @f4 0x140716f70
namespace f4m_140716f70 {
struct Record_140716f70
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18;
    unsigned char field20;
    unsigned char assigned;
};

// src: reasoned - stores a nonnull object pointer and marks the record as assigned.
void AssignNonnullObject(Record_140716f70* record, void* object)
{
    if (object)
    {
        record->object = object;
        record->assigned = 1;
    }
}
}   // namespace f4m_140716f70

// @f4 0x140716f90
namespace f4m_140716f90 {
struct HandleTarget {
    uint64_t pad00;
    uint32_t refFlags;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad04;
    HandleTarget* obj;
};

extern "C" HandleEntry DAT_1438cd030[];

struct HandleOwner {
    uint8_t pad00[0x18];
    uint32_t handle;
    uint8_t pad1c[5];
    uint8_t valid;
};

static __forceinline bool IsValidHandle(uint32_t h) {
    uint32_t idx = h & 0x1fffff;
    HandleEntry& e = DAT_1438cd030[idx];
    if (!(e.flags & (1u << 26))) {
        return false;
    }
    if (((e.flags ^ h) & 0x3e00000) != 0) {
        return false;
    }
    return (e.obj->refFlags >> 11) == idx;
}

extern "C" void FUN_140716f90(HandleOwner* self, const uint32_t* handlePtr) {
    uint32_t h = *handlePtr;
    if (IsValidHandle(h)) {
        self->handle = h;
        self->valid = 1;
    }
}
}   // namespace f4m_140716f90

// @f4 0x140716ff0
namespace f4m_140716ff0 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};



void FUN_140716ff0(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->V11(auiArg2);
}
}   // namespace f4m_140716ff0
