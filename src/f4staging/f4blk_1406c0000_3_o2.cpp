// src/f4staging/f4blk_1406c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1406c3000
namespace f4m_1406c3000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406c3000(ManagedObject* const& object)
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
}   // namespace f4m_1406c3000

// @f4 0x1406c3080
namespace f4m_1406c3080 {
class TESForm;
class FormEntryArray;

struct FormEntry1406c3080 {
    TESForm* form;
};

struct FormTypeCollector1406c3080 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406c3080* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406c3080(FormTypeCollector1406c3080* collector, const FormEntry1406c3080& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406c3080

// @f4 0x1406c30c0
namespace f4m_1406c30c0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406c30c0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406c30c0

// @f4 0x1406c3100
namespace f4m_1406c3100 {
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
int FUN_1406c3100(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406c3100

// @f4 0x1406c3140
namespace f4m_1406c3140 {
class IAITarget;

void* PackageDataArray_GetAt_1406c09e0(void* array, uint32_t index, void* package);

// What a procedure runs with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BGSProcessContext {
    struct Data {
        uint8_t pad00[0x10];
        void* package;  // src: reasoned
    };

    Data* data;
};

// A package procedure.  src: modding community (Buffout 4 PDB)
class BGSProcedureBase {
public:
    template <class T>
    T* GetParam(BGSProcessContext& context, uint32_t index);

    void* vtable;  // src: reasoned
    uint8_t parameters[8];  // src: reasoned
};

// One parameter as a target (the target interface sits 8 bytes into the parameter object).  src: modding community
// (Buffout 4 PDB, name); body src: reasoned
template <>
IAITarget* BGSProcedureBase::GetParam<IAITarget>(BGSProcessContext& context, uint32_t index)
{
    void* package = context.data->package;
    void* parameter = PackageDataArray_GetAt_1406c09e0(parameters, index, package);
    if (parameter) {
        return reinterpret_cast<IAITarget*>(static_cast<uint8_t*>(parameter) - 8);
    }
    return 0;
}
}   // namespace f4m_1406c3140

// @f4 0x1406c3170
namespace f4m_1406c3170 {
class BSFixedString;
class IProcedure;
class BGSProcedureAcquire;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140012820(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140012080();

    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140012080()->factories.FUN_140012820(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1406c3170(const BSFixedString& key);
};

typedef AutoRegisterCreator<BGSProcedureAcquire,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > AcquireCreator;

template <>
AcquireCreator* AcquireCreator::FUN_1406c3170(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1406c3170

// @f4 0x1406c31c0
namespace f4m_1406c31c0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf2040;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406c31c0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf2040;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406c31c0

// @f4 0x1406c3210
namespace f4m_1406c3210 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406c3210 {
    ParamArray_1406c3210()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406c3210();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406c3210 {
    ParamList_1406c3210() { flag = false; }

    ParamArray_1406c3210 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406c3210  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406c3210

// @f4 0x1406c3270
namespace f4m_1406c3270 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c58b88;

struct BSTSmallArrayHeapAllocator_1406c3270 {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor_1406c3270 {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator_1406c3270* FUN_1406c3270(BSTSmallArrayHeapAllocator_1406c3270* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    FUN_141b10d00(&self->array);
    Functor_1406c3270 functor;
    functor.vtable = &DAT_142c58b88;
    functor.allocator = self;
    FUN_141b10d50(&self->array, &functor, count, 8);
    return self;
}
}   // namespace f4m_1406c3270

// @f4 0x1406c32f0
namespace f4m_1406c32f0 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c58b88;

struct BSTSmallArrayHeapAllocator_1406c3270 {
    uint32_t capacity;
    uint32_t pad04;
    uint64_t unk08[0x7f];
    uint64_t unk400;
    BSTArrayBase array;
};

struct Functor_1406c3270 {
    void* vtable;
    void* allocator;
};

extern "C" BSTSmallArrayHeapAllocator_1406c3270* FUN_1406c32f0(BSTSmallArrayHeapAllocator_1406c3270* self, uint32_t count)
{
    self->capacity = 0x80000000U;
    FUN_141b10d00(&self->array);
    Functor_1406c3270 functor;
    functor.vtable = &DAT_142c58b88;
    functor.allocator = self;
    FUN_141b10d50(&self->array, &functor, count, 8);
    return self;
}
}   // namespace f4m_1406c32f0

// @f4 0x1406c3360
namespace f4m_1406c3360 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureAcquire)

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
class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    BGSProcedureAcquire();
};

BGSProcedureAcquire::BGSProcedureAcquire()
{
}
}   // namespace f4m_1406c3360

// @f4 0x1406c3440
namespace f4m_1406c3440 {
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
//   AutoRegisterCreator<BGSProcedureAcquire, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c3440

// @f4 0x1406c3490
namespace f4m_1406c3490 {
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
void* FUN_1406c3490(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406c3490

// @f4 0x1406c34e0
namespace f4m_1406c34e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406c34e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1406c34e0

// @f4 0x1406c3540
namespace f4m_1406c3540 {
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
void* FUN_1406c3540(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406c3540

// @f4 0x1406c3590
namespace f4m_1406c3590 {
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
//   BSTDerivedCreator<BGSProcedureAcquire, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureAcquire_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406c3590

// @f4 0x1406c35e0
namespace f4m_1406c35e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureAcquire, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureAcquire
{
public:
	virtual ~BGSProcedureAcquire() { FUN_140010cf0(this); }

	void* FUN_1406c35e0(unsigned int flags);
};

void* BGSProcedureAcquire::FUN_1406c35e0(unsigned int flags)
{
	this->BGSProcedureAcquire::~BGSProcedureAcquire();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406c35e0

// @f4 0x1406c3640
namespace f4m_1406c3640 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cf1f88[];
extern uint8_t DAT_142c49808[];
void FUN_1406c25c0(void* ptr);
void FUN_1406b1df0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1406c3640(void** self, uint32_t flags) {
    self[0] = DAT_142cf1f88;
    FUN_1406c25c0(self);
    FUN_1406b1df0(reinterpret_cast<uint8_t*>(self) + 40);
    self[0] = DAT_142c49808;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406c3640

// @f4 0x1406c3760
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c3760 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406c3760(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406c3760
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c3780
namespace f4m_1406c3780 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373b9e0[];

uint8_t FUN_1406c3780(const void*, uint32_t index)
{
    return DAT_14373b9e0[index].type;
}
}   // namespace f4m_1406c3780

// @f4 0x1406c37a0
namespace f4m_1406c37a0 {
// A small-buffer heap allocator: a flag/capacity word, then a block that is
// either the heap pointer or the N bytes of inline storage.  src: RTTI (the
// class key of the allocator functor's vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;      // 0x00
    uint32_t capacity;   // 0x04
    union {
        void* data;      // 0x08, when the block lives on the heap
        char buffer[N];  // 0x08, otherwise
    };
};

// An 8-byte-element array whose allocator is stored first and whose element
// count follows it.  src: reasoned name (0x410-byte array object)
struct SmallPointerArray {
    BSTSmallArrayHeapAllocator<0x400> alloc;   // 0x00
    BSTArrayBase base;                         // 0x408
};

extern "C" bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Reserves room for capacity pointers in the array's small-buffer allocator.
// src: reasoned name (array reservation)
void SmallPointerArray_Reserve(SmallPointerArray* self, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(&self->alloc);
    FUN_141b10d50(&self->base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1406c37a0

// @f4 0x1406c37e0
namespace f4m_1406c37e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373b9e0[];

const char* FUN_1406c37e0(const void*, uint32_t index)
{
    return DAT_14373b9e0[index].name;
}
}   // namespace f4m_1406c37e0

// @f4 0x1406c3800
namespace f4m_1406c3800 {
extern "C" {
    extern void* DAT_14373b9e8[];
}

extern "C" void* FUN_1406c3800(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373b9e8[index];
}
}   // namespace f4m_1406c3800

// @f4 0x1406c3820
namespace f4m_1406c3820 {
// FUN_1406c3820: calls virtual function 1 of the object in entry a_index of the table DAT_14373b9e8.
// src: reasoned (name unknown)
class Inner_1406c3820 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c3820 {
    Inner_1406c3820* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c3820 DAT_14373b9e8[];

struct Object_1406c3820 {
    uint64_t unk00;  // 00

    void FUN_1406c3820(uint32_t a_index);
};

void Object_1406c3820::FUN_1406c3820(uint32_t a_index)
{
    DAT_14373b9e8[a_index].object->Unk01();
}
}   // namespace f4m_1406c3820

// @f4 0x1406c3840
namespace f4m_1406c3840 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_1406c3840(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406c3840

// @f4 0x1406c3850
namespace f4m_1406c3850 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int FUN_1406c3850(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_1406c3850

// @f4 0x1406c3860
namespace f4m_1406c3860 {
class BSFixedString;
extern BSFixedString DAT_145a030a0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes> {
public:
    virtual const BSFixedString& FUN_1406c3860() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>::FUN_1406c3860() const
{
    return DAT_145a030a0;
}
}   // namespace f4m_1406c3860

// @f4 0x1406c3870
namespace f4m_1406c3870 {
class BSFixedString;
extern BSFixedString DAT_145a030a8;

class BGSProcedureAcquireExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406c3870() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>::FUN_1406c3870() const
{
    return DAT_145a030a8;
}
}   // namespace f4m_1406c3870

// @f4 0x1406c3880
namespace f4m_1406c3880 {
// src: reasoned name

extern unsigned char DAT_145a030a0[];

void* FUN_1406c3880()
{
    return DAT_145a030a0;
}
}   // namespace f4m_1406c3880

// @f4 0x1406c3890
namespace f4m_1406c3890 {
// Reads the pointer the object keeps at offset 0; no other part of the type is visible here.
void* FUN_1406c3890(void** object)
{
    return *object;
}
}   // namespace f4m_1406c3890

// @f4 0x1406c38a0
namespace f4m_1406c38a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406c38a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406c38a0

// @f4 0x1406c38c0
namespace f4m_1406c38c0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406c38c0(void **item);
};

bool HolderStub::FUN_1406c38c0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406c38c0

// @f4 0x1406c3900
namespace f4m_1406c3900 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406c3900(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c3900

// @f4 0x1406c3910
namespace f4m_1406c3910 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c3910(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c3910

// @f4 0x1406c3960
namespace f4m_1406c3960 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406c3960(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c3960

// @f4 0x1406c39b0
namespace f4m_1406c39b0 {
// src: RTTI .?AVBGSProcedureActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureActivate {
public:
    virtual uint32_t FUN_1406c39b0();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureActivate::FUN_1406c39b0()
{
    return 2;
}
}   // namespace f4m_1406c39b0

// @f4 0x1406c39c0
namespace f4m_1406c39c0 {
// src: PC_PDB_2019 0x1406c39c0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1406c09e0(uint8_t*, uint32_t, uint8_t*);
void FUN_1406c66b0(uint8_t*, uint8_t*);

void FUN_1406c39c0(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint32_t v4;
    uint8_t* v5;
    uint8_t* v6;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t r8;
    uint8_t* t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t r12;
    uint64_t t13;
    uint64_t t14;
    uint64_t t15;
    uint8_t* r16;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    t3 = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)((uint8_t*)l18) = t2;
    *(uint64_t*)((uint8_t*)l18 + 0x8) = t1;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) == (uint64_t)0)) {
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
        r5 = FUN_1406c09e0((self + 0x8), 0, (uint8_t*)t4);
        if (((uint64_t)r5 != (uint64_t)0)) {
            v0 = (r5 - 0x8);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = (uint64_t)v0;
        v1 = v0;
    } else {
        v1 = (uint8_t*)t2;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) == (uint64_t)0)) {
        t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30);
        if ((t6 != (uint64_t)0)) {
            t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t6);
            r8 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x28))(t6, ((uint8_t*)l18));
            t9 = *(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x28);
            *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = r8;
            v2 = (uint8_t*)r8;
        } else {
            v2 = v1;
        }
        v3 = v2;
    } else {
        v3 = v1;
    }
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40);
    if ((t10 != (uint64_t)0)) {
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
        r12 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x98))(t10);
        if (((uint8_t)r12 == (uint8_t)0x0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) != (uint64_t)0)) {
                FUN_1406c66b0((uint8_t*)t3, a1);
            }
        }
    } else {
        t13 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30);
        if ((t13 != (uint64_t)0)) {
            FUN_1406c66b0((uint8_t*)t3, a1);
        }
    }
    if (((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) < 0)) {
        t14 = *(uint64_t*)(a1);
        t15 = *(uint64_t*)((uint8_t*)(uint8_t*)t14 + 0x10);
        r16 = FUN_1406c09e0((self + 0x8), 1, (uint8_t*)t15);
        if (((uint64_t)r16 != (uint64_t)0)) {
            v4 = *(uint32_t*)(r16 + 0x10);
            v5 = r16;
        } else {
            v4 = 1;
            v5 = 0;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = v4;
        v6 = (uint8_t*)v4;
    } else {
        v6 = a1;
    }
}
}   // namespace f4m_1406c39c0

// @f4 0x1406c3aa0
namespace f4m_1406c3aa0 {
extern "C" void FUN_140716ee0(void* self, void* arg);

struct VTable_1406c3aa0 {
    void* unk00[9];
    void* func48;
    void* unk50[9];
    bool (*func98)(void*);
};

struct Obj_1406c3aa0 {
    VTable_1406c3aa0* vtable;
};

struct Inner_1406c3aa0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Arg_1406c3aa0 {
    uint64_t unk00;
    Inner_1406c3aa0* inner;
};

extern "C" void FUN_1406c3aa0(Obj_1406c3aa0* self, Arg_1406c3aa0* arg, void* param3)
{
    Inner_1406c3aa0* inner = arg->inner;
    void* obj40 = inner->unk40;
    bool flag = false;
    if (obj40 != nullptr) {
        VTable_1406c3aa0* vt = *reinterpret_cast<VTable_1406c3aa0**>(obj40);
        flag = vt->func98(obj40);
    }
    if (!flag) {
        VTable_1406c3aa0* vt = self->vtable;
        reinterpret_cast<void (*)(Obj_1406c3aa0*, Arg_1406c3aa0*)>(vt->func48)(self, arg);
    }
    void* obj40b = inner->unk40;
    if (obj40b != nullptr) {
        VTable_1406c3aa0* vt = *reinterpret_cast<VTable_1406c3aa0**>(obj40b);
        if (vt->func98(obj40b)) {
            FUN_140716ee0(param3, inner->unk40);
        }
    }
}
}   // namespace f4m_1406c3aa0

// @f4 0x1406c3b20
namespace f4m_1406c3b20 {
extern "C" void FUN_1406c3f40(void* self, void* arg);

struct Cls_1406c3b20 {
    void* vtable;
};

struct Inner_1406c3b20 {
    uint8_t unk00[0x30];
    void* unk30;
    void* unk38;
    void* unk40;
};

struct Arg_1406c3b20 {
    uint8_t unk00[8];
    Inner_1406c3b20* unk08;
};

extern "C" void FUN_1406c3b20(Cls_1406c3b20* self, Arg_1406c3b20* arg)
{
    Inner_1406c3b20* inner = arg->unk08;
    if (inner->unk30 != nullptr && inner->unk38 != nullptr && inner->unk40 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(inner->unk40);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(inner->unk40)) {
            FUN_1406c3f40(inner, arg);
            return;
        }
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[9])(self, arg);
    FUN_1406c3f40(inner, arg);
}
}   // namespace f4m_1406c3b20

// @f4 0x1406c3b90
namespace f4m_1406c3b90 {
class BGSProcedureActivate; // src: RTTI
class IProcedure;           // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureActivate, IProcedure>     ProcedureActivateCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a030b0;
extern "C" uint64_t      DAT_145a05040;
extern "C" uint32_t      DAT_145a05048;
extern "C" void          DAT_142bb9520();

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

void RegisterProcedureActivateFactory() // src: RTTI
{
    DAT_145a030b0.Assign( "Activate" );

    if ( ( DAT_145a05048 & 1 ) == 0 )
    {
        DAT_145a05048 |= 1;
        void* self = new ( &DAT_145a05040 )
            AutoRegisterFactory<ProcedureActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a030b0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a030b0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05040 ) AutoRegisterCreator<BGSProcedureActivate, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9520 );
    }
}
}   // namespace f4m_1406c3b90

// @f4 0x1406c3cc0
namespace f4m_1406c3cc0 {
struct Object
{
	void** pVtable;
	void** pVtable8;
	void** pVtable10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned char u28;
	char pad29[0x7];
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
	volatile unsigned __int64 u48;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned int u5c;
	volatile unsigned int u60;
	volatile unsigned char u64;
};
extern void* DAT_142cf24a8[];
extern void* DAT_142cf24f8[];
extern void* DAT_142cf2510[];

Object* FUN_1406c3cc0(Object* apThis)
{
	apThis->pVtable = DAT_142cf24a8;
	apThis->pVtable8 = DAT_142cf24f8;
	apThis->pVtable10 = DAT_142cf2510;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u5c = 0;
	apThis->u64 = 0;
	apThis->u58 = 0xffffffff;
	apThis->u60 = 0x10000;
	return apThis;
}
}   // namespace f4m_1406c3cc0

// @f4 0x1406c3d20
namespace f4m_1406c3d20 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	char pad48[0x10];
	unsigned int u58;
	unsigned int u5c;
	unsigned char u60;
	unsigned char u61;
};



void FUN_1406c3d20(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned char auiArg5)
{
	apThis->u30 = auiArg1;
	apThis->u38 = auiArg3;
	apThis->u40 = auiArg4;
	apThis->u58 = (unsigned int)auiArg2;
	apThis->u5c = 0;
	apThis->u60 = 0;
	apThis->u61 = (unsigned char)((unsigned char)auiArg5);
}
}   // namespace f4m_1406c3d20

// @f4 0x1406c3d50
namespace f4m_1406c3d50 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
	char pad40[0x18];
	unsigned int u58;
	unsigned int u5c;
	unsigned char u60;
};

void FUN_1406c66b0();

void FUN_1406c3d50(Object* apThis, void*, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	apThis->u30 = auiArg2;
	apThis->u58 = (unsigned int)auiArg3;
	apThis->u5c = 0;
	apThis->u60 = 0;
	apThis->u38 = auiArg4;
	FUN_1406c66b0();
}
}   // namespace f4m_1406c3d50

// @f4 0x1406c3d80
namespace f4m_1406c3d80 {
struct Object;
class Type1_48;
class Type2_20;
struct Type3_18;

struct Object
{
	void** pVtable;
	void** pVtable8;
	void** pVtable10;
	Type3_18* p18;
	Type2_20* p20;
	char pad28[0x20];
	Type1_48* p48;
};

class Type1_48
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type2_20
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type3_18
{
	volatile long u0;
};

extern void* DAT_142cf24a8[];
extern void* DAT_142cf24f8[];
extern void* DAT_142cf2510[];
extern void* DAT_142cf2490[];
extern void* DAT_142cf2478[];
extern void* DAT_142c49808[];
void FUN_1406c3e30();
void FUN_14000da30(Type3_18*, unsigned int);

void FUN_1406c3d80(Object* apThis)
{
	apThis->pVtable = DAT_142cf24a8;
	apThis->pVtable8 = DAT_142cf24f8;
	apThis->pVtable10 = DAT_142cf2510;
	FUN_1406c3e30();
	Type1_48* v0 = apThis->p48;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	Type2_20* v1 = apThis->p20;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_18* v2 = apThis->p18;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	FUN_14000da30(v2, 1);
	}
	}
	apThis->pVtable10 = DAT_142cf2490;
	apThis->pVtable8 = DAT_142cf2478;
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406c3d80

// @f4 0x1406c3f40
namespace f4m_1406c3f40 {
class Actor
{
public:
    int FUN_140db8920() const;   // Actor::GetProcessLevel
};

class IAITarget;
class TESBoundObject;

class IAIWorldLocation
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual bool IsValid() const;   // slot 0x98 / 8 = 19
};

class BGSProcessParams
{
public:
    Actor* GetActor() const { return pActor; }
    Actor* pActor;
};

class IProcedureTreeExecState;

class BGSProcessContext
{
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;          // 0x00
    IProcedureTreeExecState& rExecState;// 0x08
    bool bNodeDone;                     // 0x10
    bool bNodeSucceeded;                // 0x11
    bool bSuccessCompletesPackage;      // 0x12
};

class BGSProcedureActivateExecState
{
public:
    void Process(BGSProcessContext& arContext);
protected:
    void ProcessHigh(BGSProcessContext& arContext);
    void ProcessLow(BGSProcessContext& arContext);
public:
    char pad00[0x30];
    IAITarget* pActivateItem;               // 0x30
    TESBoundObject* pActivateObject;        // 0x38
    const IAIWorldLocation* pLocation;      // 0x40
};

// src: PC_PDB_2019 0x1406c3f40
void BGSProcedureActivateExecState::Process(BGSProcessContext& arContext)
{
    if (pActivateItem && pActivateObject && pLocation && pLocation->IsValid())
    {
        switch (arContext.rParams.GetActor()->FUN_140db8920())
        {
        case 0:
        case 1:
            ProcessHigh(arContext);
            break;
        case 2:
        case 3:
            ProcessLow(arContext);
            break;
        }
    }
    else
    {
        arContext.SetNodeFailed();
    }
}
}   // namespace f4m_1406c3f40

// @f4 0x1406c3fd0
namespace f4m_1406c3fd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_1406c3fd0(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_1406c3fd0

// @f4 0x1406c3fe0
namespace f4m_1406c3fe0 {
struct RefCounted_1406c3fe0 {
    void** vtable;
    long refCount;
};

extern "C" void FUN_1406c3fe0(uint8_t* self, RefCounted_1406c3fe0** src)
{
    RefCounted_1406c3fe0* incoming = *src;
    RefCounted_1406c3fe0* current = *reinterpret_cast<RefCounted_1406c3fe0**>(self + 0x48);
    if (incoming == current) {
        return;
    }
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *reinterpret_cast<RefCounted_1406c3fe0**>(self + 0x48) = incoming;
    if (current != nullptr) {
        if (_InterlockedDecrement(&current->refCount) == 0) {
            void (*dtor)(RefCounted_1406c3fe0*, int) = reinterpret_cast<void (*)(RefCounted_1406c3fe0*, int)>(current->vtable[0]);
            dtor(current, 1);
        }
    }
}
}   // namespace f4m_1406c3fe0
