// src/f4staging/f4blk_1406f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1406fb070
namespace f4m_1406fb070 {
uint64_t FUN_1406faf80(uint64_t, uint64_t, uint32_t);

uint32_t FUN_1406fb070(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = FUN_1406faf80(value1, arg2, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(value3) = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1406fb070

// @f4 0x1406fb720
namespace f4m_1406fb720 {
struct BSFixedString_1406fb720 {
    const char* data;
};

struct _Obj_1406fb720 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406fb720 {
    void** vtbl;
    _Obj_1406fb720* GetObj() {
        typedef _Obj_1406fb720* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406fb720 {
    const char* key;
    _Val_1406fb720* val;
    _Entry_1406fb720* next;
};

extern "C" {
    extern BSFixedString_1406fb720 DAT_1459da1c0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406fb720 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406fb720* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406fb720* entries;

    _Entry_1406fb720* Find(uint32_t h, const BSFixedString_1406fb720& key) {
        _Entry_1406fb720* res = 0;
        if (entries) {
            _Entry_1406fb720* cur = &entries[h & (capacity - 1)];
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

extern "C" _Table_1406fb720* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406fb720() {
    _Table_1406fb720* tbl = FUN_140012080();
    const BSFixedString_1406fb720& k = DAT_1459da1c0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406fb720* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406fb720* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406fb720

// @f4 0x1406fb7e0
namespace f4m_1406fb7e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fb7e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fb7e0

// @f4 0x1406fb860
namespace f4m_1406fb860 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fb860(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fb860

// @f4 0x1406fb910
namespace f4m_1406fb910 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406fb910(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406fb910

// @f4 0x1406fb930
namespace f4m_1406fb930 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406fb930(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406fb930

// @f4 0x1406fb9c0
namespace f4m_1406fb9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406fb9c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1406fb9c0

// @f4 0x1406fba10
namespace f4m_1406fba10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406fba10(ManagedObject* const& object)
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
}   // namespace f4m_1406fba10

// @f4 0x1406fba90
namespace f4m_1406fba90 {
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
int FUN_1406fba90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fba90

// @f4 0x1406fbad0
namespace f4m_1406fbad0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406fbad0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406fbad0

// @f4 0x1406fbb10
namespace f4m_1406fbb10 {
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
int FUN_1406fbb10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406fbb10

// @f4 0x1406fbb60
namespace f4m_1406fbb60 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int FUN_1406fbb60(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_1406fbb60

// @f4 0x1406fbbc0
namespace f4m_1406fbbc0 {
class TESObjectREFR;

template <int IndexBits, int FlagBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

namespace BGSSandbox
{
enum PROCEDURE
{
    kNone = 0
};
}

class SandBoxTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;

    bool operator==(const SandBoxTarget& arOther) const
    {
        return hTarget.uiHandle == arOther.hTarget.uiHandle && eProcedure == arOther.eProcedure;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arValue);
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = ~0u;
        for (unsigned int i = 0; i < this->size && uiIndex == ~0u; ++i)
        {
            if ((*this)[i] == arValue)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x1406fbbc0
template <>
unsigned int AddUnique<SandBoxTarget, BSTArrayHeapAllocator>(
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator>& arArray,
    const SandBoxTarget& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == ~0u)
    {
        uiIndex = arArray.Add(arValue);
    }
    return uiIndex;
}
}   // namespace f4m_1406fbbc0

// @f4 0x1406fbc30
namespace f4m_1406fbc30 {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1406fbc30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_1406fbc30

// @f4 0x1406fbd70
namespace f4m_1406fbd70 {
class SandBoxTarget {
public:
    bool operator==(const SandBoxTarget& other) const {
        return targetKey == other.targetKey && targetIndex == other.targetIndex;
    }
private:
    unsigned targetKey;
    unsigned targetIndex;
    unsigned char remainingData[12];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& left, const U& right) const { return left == right; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1406fbd70
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSTArray<SandBoxTarget, BSTArrayHeapAllocator> Targets;
typedef ArrayEqualFunctor<SandBoxTarget, SandBoxTarget> Equal;
template unsigned Find<SandBoxTarget, Equal, BSTArrayHeapAllocator, SandBoxTarget>(
    const Targets&, const SandBoxTarget&, unsigned, const Equal&);
}   // namespace f4m_1406fbd70

// @f4 0x1406fbdd0
namespace f4m_1406fbdd0 {
struct Entry
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0xc];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int FUN_1406fbdd0(Object* object, const uint32_t* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = object->count;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            Entry* entries = object->entries;
            if (entries[index].first == target[0] && entries[index].second == target[1])
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1406fbdd0

// @f4 0x1406fbe20
namespace f4m_1406fbe20 {
struct Element
{
    uint8_t unknown000[0x8];
};

bool FUN_1406faf80(void* context, Element* element, uint32_t flags);

struct ElementArray
{
    uint8_t unknown000[0x20];
    Element** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

struct Result
{
    uint8_t* found;
    void* unknown008;
};

void FUN_1406fbe20(ElementArray* array, Result* result)
{
    Element** begin = array->count == 0 ? 0 : array->data;
    Element** end = array->count == 0 ? 0 : array->data + array->count;
    for (Element** entry = begin; entry != end; ++entry)
    {
        if (FUN_1406faf80(result->unknown008, *entry, 0))
        {
            *result->found = 1;
            break;
        }
    }
}
}   // namespace f4m_1406fbe20

// @f4 0x1406fbeb0
namespace f4m_1406fbeb0 {
class BGSProcedureSandbox;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSandbox, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406fbeb0

// @f4 0x1406fbf00
namespace f4m_1406fbf00 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf8558;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406fbf00(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf8558;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406fbf00

// @f4 0x1406fbf50
namespace f4m_1406fbf50 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406fbf50 {
    ParamArray_1406fbf50()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406fbf50();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406fbf50 {
    ParamList_1406fbf50() { flag = false; }

    ParamArray_1406fbf50 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406fbf50  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406fbf50

// @f4 0x1406fbfb0
namespace f4m_1406fbfb0 {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::BSTArray<uint,BSScrapArrayAllocator>(uint) (0x14004da30); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UintScrapBSTArray* FUN_1406fbfb0(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UintScrapBSTArray* UintScrapBSTArray::FUN_1406fbfb0(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(uint32_t));
    return this;
}
}   // namespace f4m_1406fbfb0
