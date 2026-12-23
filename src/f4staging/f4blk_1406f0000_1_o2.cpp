// src/f4staging/f4blk_1406f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x1406f10e0
namespace f4m_1406f10e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f10e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f10e0

// @f4 0x1406f1160
namespace f4m_1406f1160 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f1160(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f1160

// @f4 0x1406f1210
namespace f4m_1406f1210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406f1210(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406f1210

// @f4 0x1406f1260
namespace f4m_1406f1260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406f1260(ManagedObject* const& object)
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
}   // namespace f4m_1406f1260

// @f4 0x1406f12e0
namespace f4m_1406f12e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406f12e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406f12e0

// @f4 0x1406f1300
namespace f4m_1406f1300 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406f1300(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406f1300

// @f4 0x1406f1390
namespace f4m_1406f1390 {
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
int FUN_1406f1390(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f1390

// @f4 0x1406f13d0
namespace f4m_1406f13d0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406f13d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406f13d0

// @f4 0x1406f1410
namespace f4m_1406f1410 {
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
int FUN_1406f1410(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406f1410

// @f4 0x1406f1460
namespace f4m_1406f1460 {
void FUN_142488de0(void* item, void* context);

struct Item
{
    uint8_t unk00[0x30];
};

struct Owner
{
    uint8_t unk00[8];
    Item* items;
};

void FUN_1406f1460(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    uint64_t wideIndex = index;
    Item* item = (Item*)((uint8_t*)owner->items + (wideIndex * 3) * 16);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
            FUN_142488de0(item, context);
        item = (Item*)((uint8_t*)item + 0x30);
    }
}
}   // namespace f4m_1406f1460

// @f4 0x1406f14c0
namespace f4m_1406f14c0 {
// Predicate applied to one array element; returns 1 on success.
extern int FUN_1406f18c0(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// FUN_1406f14c0: walks the array until the predicate reports a failure.
int FUN_1406f14c0(ItemArray* items, void* context)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = FUN_1406f18c0(context, it)) == 1)
        ++it;
    return result;
}
}   // namespace f4m_1406f14c0

// @f4 0x1406f1540
namespace f4m_1406f1540 {
struct FixedString;
struct ProcedureFactoryTable;
struct PatrolProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* DAT_142cf7b10[];
extern const void* DAT_142cf7b30[];

ProcedureFactoryManager* FUN_140012080();
void FUN_140012820(ProcedureFactoryTable* table, const FixedString& name,
                   PatrolProcedureCreator* const& creator);

struct PatrolProcedureCreator
{
    const void* dispatch;
    PatrolProcedureCreator* FUN_1406f1540(const FixedString& name);
};

PatrolProcedureCreator* PatrolProcedureCreator::FUN_1406f1540(const FixedString& name)
{
    dispatch = DAT_142cf7b10;
    PatrolProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = FUN_140012080();
    FUN_140012820(manager->Table(), name, creator);
    dispatch = DAT_142cf7b30;
    return this;
}
}   // namespace f4m_1406f1540

// @f4 0x1406f1590
namespace f4m_1406f1590 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf7b10;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406f1590(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf7b10;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406f1590

// @f4 0x1406f15e0
namespace f4m_1406f15e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406f15e0 {
    ParamArray_1406f15e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406f15e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406f15e0 {
    ParamList_1406f15e0() { flag = false; }

    ParamArray_1406f15e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406f15e0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406f15e0

// @f4 0x1406f1640
namespace f4m_1406f1640 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_1406f1640 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

struct Functor_1406f1640 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_1406f1640* FUN_1406f1640(BSScrapArrayAllocator_1406f1640* self, uint32_t count)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->array);
    Functor_1406f1640 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = self;
    FUN_141b10d50(&self->array, &functor, count, 0x30);
    return self;
}
}   // namespace f4m_1406f1640

// @f4 0x1406f16b0
namespace f4m_1406f16b0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* size);
bool FUN_141b10d50(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* FUN_1406f16b0(ScrapRecordArray* array, uint32_t initialCapacity)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    FUN_141b10d50(array, &allocator, initialCapacity, elementSize);
    return array;
}
}   // namespace f4m_1406f16b0

// @f4 0x1406f1730
namespace f4m_1406f1730 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePatrol)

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
class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    BGSProcedurePatrol();
};

BGSProcedurePatrol::BGSProcedurePatrol()
{
}
}   // namespace f4m_1406f1730

// @f4 0x1406f17d0
namespace f4m_1406f17d0 {
void FUN_1424891c0(void* item);
void FUN_141b114b0(void* owner);
void FUN_141b10fc0(void* base);

struct Item {
    char data[0x30];
};

struct Owner {
    char unk00[8];
    Item* items;
    char unk10[8];
    uint32_t count;
};

// FUN_1406f17d0: release the owned element array and clear the base.
void FUN_1406f17d0(Owner* self)
{
    Item* item = self->items;
    if (item) {
        uint32_t count = self->count;
        if (count) {
            size_t remaining = count;
            do {
                FUN_1424891c0(item);
                ++item;
            } while (--remaining);
        }
        FUN_141b114b0(self);
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
}
}   // namespace f4m_1406f17d0

// @f4 0x1406f1830
namespace f4m_1406f1830 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_1406f1830(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_1406f1830

// @f4 0x1406f18c0
namespace f4m_1406f18c0 {
struct BuildPathingLocationArrayFromRefs;
struct Object2;
struct Object3;
struct Object4;

struct BuildPathingLocationArrayFromRefs
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    int m18;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t DAT_142c496c8;
extern unsigned char DAT_142c49db8[];
extern void* DAT_1458cd038;
void* FUN_14000ac90(void*, void*);
void* FUN_140768620(void*, void*, void*);
int FUN_141b10d80(void*, void*, int, int);
void* FUN_142488de0(void*, void*);
void* FUN_1424891c0(void*);

int FUN_1406f18c0(BuildPathingLocationArrayFromRefs* apThis, void* ahRef)
{
    void* tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    unsigned char tmp4[48];
    tmp = 0;
    FUN_14000ac90(ahRef, &tmp);
    void* value15 = tmp;
    if (tmp != 0)
    {
        Object3* value2 = (Object3*)tmp;
        FUN_140768620(DAT_1458cd038, tmp2, tmp);
        Object2* value4 = apThis->m0;
        int value5 = apThis->m0->m10;
        void* value6 = &apThis->m0->m18;
        tmp3.m0 = DAT_142c49db8;
        tmp3.m8 = value4;
        int result3 = FUN_141b10d80(value6, &tmp3, value5, 0x30);
        tmp3.m0 = &DAT_142c496c8;
        if (result3 != -1)
        {
            if (((uint8_t*)value4->m8 + ((uint64_t)(uint32_t)result3 * 48)) != 0)
            {
                FUN_142488de0((uint8_t*)value4->m8 + ((uint64_t)(uint32_t)result3 * 48), tmp2);
            }
        }
        FUN_142488de0(tmp4, (uint8_t*)apThis->m0->m8 + ((((unsigned __int64)(unsigned int)(apThis->m0->m18 - 1)) * 3) << 4));
        FUN_1424891c0(tmp4);
        FUN_1424891c0(tmp2);
        Object4* sub = (Object4*)&value2->m20;
        long result8 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result8 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value15 = value2;
    }
    return 1;
}
}   // namespace f4m_1406f18c0

// @f4 0x1406f19e0
namespace f4m_1406f19e0 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePatrol_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406f19e0

// @f4 0x1406f1a30
namespace f4m_1406f1a30 {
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
void* FUN_1406f1a30(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406f1a30

// @f4 0x1406f1a80
namespace f4m_1406f1a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406f1a80(void* apArg1, int apArg2)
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
}   // namespace f4m_1406f1a80

// @f4 0x1406f1ae0
namespace f4m_1406f1ae0 {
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
void* FUN_1406f1ae0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406f1ae0

// @f4 0x1406f1b30
namespace f4m_1406f1b30 {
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
//   BSTDerivedCreator<BGSProcedurePatrol, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePatrol_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406f1b30

// @f4 0x1406f1b80
namespace f4m_1406f1b80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedurePatrol, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePatrol
{
public:
	virtual ~BGSProcedurePatrol() { FUN_140010cf0(this); }

	void* FUN_1406f1b80(unsigned int flags);
};

void* BGSProcedurePatrol::FUN_1406f1b80(unsigned int flags)
{
	this->BGSProcedurePatrol::~BGSProcedurePatrol();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406f1b80

// @f4 0x1406f1be0
namespace f4m_1406f1be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406f0260(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406f1be0(void* apArg1, int apArg2)
{
    FUN_1406f0260(apArg1, apArg2);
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
}   // namespace f4m_1406f1be0

// @f4 0x1406f1c40
namespace f4m_1406f1c40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_1406f1c40(void* apArg1, int apArg2)
{
    FUN_1424891c0(apArg1, apArg2);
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
}   // namespace f4m_1406f1c40

// @f4 0x1406f1ca0
namespace f4m_1406f1ca0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;
extern uint32_t FUN_141b10d80(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void FUN_142488de0(void* a_elem, const void* a_src);

struct Functor_1406f1ca0 {
    void* vftable;
    void* m_allocator;
};

struct Array_1406f1ca0 {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t FUN_1406f1ca0(Array_1406f1ca0* a_this, const void* a_src) {
    Functor_1406f1ca0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_allocator = a_this;
    uint32_t idx = FUN_141b10d80(a_this->m_o18, &functor, a_this->m_o10, 0x30);
    functor.vftable = &DAT_142c496c8;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) * 0x30);
    if (elem) {
        FUN_142488de0(elem, a_src);
    }
    return idx;
}
}   // namespace f4m_1406f1ca0

// @f4 0x1406f1da0
namespace f4m_1406f1da0 {
struct BSPathingLocation;  // BSPathingLocation
class ScrapHeap;

// BSTArray<BSPathingLocation, BSScrapArrayAllocator>
struct BSPathingLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace f4m_1406f1da0

// @f4 0x1406f1de0
namespace f4m_1406f1de0 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1406f1de0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424891c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406f1de0

// @f4 0x1406f1f20
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406f1f20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406f1f20(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406f1f20
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406f1f40
namespace f4m_1406f1f40 {
void FUN_1424891c0(void* element);

struct Element48_1406f1f40
{
    uint8_t unk00[0x30];
};

struct ElementOwner_1406f1f40
{
    void* unk00;
    Element48_1406f1f40* elements;
};

void FUN_1406f1f40(ElementOwner_1406f1f40* owner, uint32_t index, uint32_t count)
{
    Element48_1406f1f40* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1424891c0(element);
        ++element;
    }
}
}   // namespace f4m_1406f1f40

// @f4 0x1406f1fb0
namespace f4m_1406f1fb0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373fe90[];

uint8_t FUN_1406f1fb0(const void*, uint32_t index)
{
    return DAT_14373fe90[index].type;
}
}   // namespace f4m_1406f1fb0

// @f4 0x1406f1fd0
namespace f4m_1406f1fd0 {
struct Object_1406f1fd0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1406f1fd0(const Object_1406f1fd0* object)
{
    return object->value;
}
}   // namespace f4m_1406f1fd0

// @f4 0x1406f1fe0
namespace f4m_1406f1fe0 {
struct UnkObject {
    float unk00;
};

float FUN_1406f1fe0(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1406f1fe0

// @f4 0x1406f1ff0
namespace f4m_1406f1ff0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1406f1ff0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1406f1ff0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 48);
}
}   // namespace f4m_1406f1ff0
