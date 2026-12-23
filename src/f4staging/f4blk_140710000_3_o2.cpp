// src/f4staging/f4blk_140710000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140713100
namespace f4m_140713100 {
class LockedKeyCollection;
class KeyTable140713100;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140713010(KeyTable140713100* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140713100(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140713100* table = reinterpret_cast<KeyTable140713100*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140713010(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140713100

// @f4 0x140713140
namespace f4m_140713140 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cfaae8[];
extern const void* const DAT_142cfab08[];

struct FixedString140713140 {
    const char* data;
};

struct FactoryManager140713140 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140713140* FUN_140012080();
// Register a creator under a name.
void FUN_140012820(void* factories, const FixedString140713140& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140713140 {
    const void* const* vftable;

    AutoRegisterCreator140713140* FUN_140713140(const FixedString140713140& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140713140* AutoRegisterCreator140713140::FUN_140713140(const FixedString140713140& name)
{
    vftable = DAT_142cfaae8;
    void* self = this;
    FUN_140012820(FUN_140012080()->factories, name, self);
    vftable = DAT_142cfab08;
    return this;
}
}   // namespace f4m_140713140

// @f4 0x140713190
namespace f4m_140713190 {
class BGSProcedureUseWeapon;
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
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    FUN_140012080()->creators.FUN_140012820(key, creator);
}
}   // namespace f4m_140713190

// @f4 0x1407131e0
namespace f4m_1407131e0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1407131e0 {
    ParamArray_1407131e0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1407131e0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1407131e0 {
    ParamList_1407131e0() { flag = false; }

    ParamArray_1407131e0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1407131e0  params;  // 08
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1407131e0

// @f4 0x140713240
namespace f4m_140713240 {
// A BSScrapArray of 16-byte items: the allocator first, then the element count.
struct BSScrapArray16 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scrap array and reserves room for capacity items.
BSScrapArray16* FUN_140713240(BSScrapArray16* array, uint32_t capacity) {
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 16);
    return array;
}
}   // namespace f4m_140713240

// @f4 0x1407132b0
namespace f4m_1407132b0 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is FUN_141b10d00 (listed in BSTArray.h).
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

void FUN_141b10d50(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_1407132b0 : public BSScrapArrayAllocator
{
public:
    explicit ScrapArray_1407132b0(uint32_t initialCapacity);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

// Constructs an empty scrap array of 16-byte items with room for initialCapacity items.
ScrapArray_1407132b0::ScrapArray_1407132b0(uint32_t initialCapacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, initialCapacity, 0x10);
}
}   // namespace f4m_1407132b0

// @f4 0x140713370
namespace f4m_140713370 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseWeapon)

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
class BGSProcedureUseWeapon : public BGSProcedureBase
{
public:
    BGSProcedureUseWeapon();
};

BGSProcedureUseWeapon::BGSProcedureUseWeapon()
{
}
}   // namespace f4m_140713370

// @f4 0x1407133c0
namespace f4m_1407133c0 {
// EquippedWeapon layout: two counted-pointer words at +0/+8, a qword at +0x10,
// an int at +0x18 and a qword at +0x20.
struct EquippedWeapon {
    void* ptr00;
    void* ptr08;
    unsigned long long field10;
    volatile int field18;
    volatile unsigned long long field20;
};

extern void FUN_1402f7b50(EquippedWeapon* self, void* first, void* second);

// src: PC_PDB_2019 0x1407133c0
EquippedWeapon* FUN_1407133c0(EquippedWeapon* self)
{
    FUN_1402f7b50(self, 0, 0);
    self->field10 = 0;
    self->field18 = -1;
    self->field20 = 0;
    return self;
}
}   // namespace f4m_1407133c0

// @f4 0x1407133f0
namespace f4m_1407133f0 {
// Initialises the base object.  src: reasoned name
extern "C" void FUN_1402f7b50(void* aSelf, void* a2, void* a3);

// The object being constructed.  src: reasoned name
struct Self
{
    char pad000[0x10];
    void* m_p10;          // 0x10
    int m_i18;            // 0x18
    char pad01C[0x04];
    void* m_p20;          // 0x20
};

// Constructs the object.  src: reasoned name
Self* FUN_1407133f0(Self* self)
{
    FUN_1402f7b50(self, NULL, NULL);
    void** p10 = &self->m_p10;
    *p10 = NULL;
    self->m_i18 = -1;
    void** p20 = &self->m_p20;
    *p20 = NULL;
    return self;
}
}   // namespace f4m_1407133f0

// @f4 0x140713470
namespace f4m_140713470 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObject_140713470 {
    virtual void v0();
    virtual void Destroy();
    long refCount;
};

struct Elem_140713470 {
    RefObject_140713470* ptr;
    uint64_t extra;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct ScrapArray_140713470 {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    void FUN_140713470();
};

void ScrapArray_140713470::FUN_140713470()
{
    Elem_140713470* e = (Elem_140713470*)allocator.data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                RefObject_140713470* p = e->ptr;
                if (p) {
                    if (AtomicDecrement(&p->refCount) == 0)
                        p->Destroy();
                }
                ++e;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140713470

// @f4 0x140713530
namespace f4m_140713530 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140713530_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140713530_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_140713530(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface140713530_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface140713530_39*>(value341)->Invoke(1);
        }
    }
}
}   // namespace f4m_140713530

// @f4 0x140713580
namespace f4m_140713580 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140713580(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140713580

// @f4 0x1407135c0
namespace f4m_1407135c0 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class EquippedItemData;

class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedItem
{
public:
    // src: PC_PDB_2019 0x1407135c0
    EquippedItem& operator=(const EquippedItem&);

    BGSObjectInstance Item;
    uint64_t unknown010;
    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};

class EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x1407135c0 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedItem& EquippedItem::operator=(const EquippedItem& rhs)
{
    this->Item = rhs.Item;
    this->unknown010 = rhs.unknown010;
    this->unknown018 = rhs.unknown018;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace f4m_1407135c0

// @f4 0x140713620
namespace f4m_140713620 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class EquippedItemData;

class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedWeapon
{
public:
    // src: PC_PDB_2019 0x140713620
    EquippedWeapon& operator=(const EquippedWeapon&);

    BGSObjectInstance Item;
    uint64_t unknown010;
    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};

class EquippedItemData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x140713620 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedWeapon& EquippedWeapon::operator=(const EquippedWeapon& rhs)
{
    this->Item = rhs.Item;
    this->unknown010 = rhs.unknown010;
    this->unknown018 = rhs.unknown018;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace f4m_140713620

// @f4 0x1407136c0
namespace f4m_1407136c0 {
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
void* FUN_1407136c0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407136c0

// @f4 0x140713710
namespace f4m_140713710 {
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
void* FUN_140713710(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140713710

// @f4 0x140713760
namespace f4m_140713760 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140713760(void* apArg1, int apArg2)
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
}   // namespace f4m_140713760

// @f4 0x1407137c0
namespace f4m_1407137c0 {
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
void* FUN_1407137c0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407137c0

// @f4 0x140713810
namespace f4m_140713810 {
class IProcedure;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator base for procedure factories.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_140713810(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace f4m_140713810

// @f4 0x140713860
namespace f4m_140713860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfa948;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140713860(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfa948;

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
}   // namespace f4m_140713860

// @f4 0x1407138b0
namespace f4m_1407138b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* FUN_1407138b0(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1407138b0

// @f4 0x140713920
namespace f4m_140713920 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureUseWeapon, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseWeapon
{
public:
	virtual ~BGSProcedureUseWeapon() { FUN_140010cf0(this); }

	void* FUN_140713920(unsigned int flags);
};

void* BGSProcedureUseWeapon::FUN_140713920(unsigned int flags)
{
	this->BGSProcedureUseWeapon::~BGSProcedureUseWeapon();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140713920

// @f4 0x140713980
namespace f4m_140713980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49808[];
extern unsigned char DAT_142cfa948[];
extern unsigned char DAT_142cfa968[];
extern unsigned char DAT_142cfa9b8[];
extern unsigned char DAT_1438cc980[];
void* FUN_14034a990(void*);
void* FUN_140711a40(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140713980(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfa968;
    apArg1->m8 = DAT_142cfa9b8;
    FUN_140711a40(apArg1, apArg2);
    FUN_14034a990(&apArg1->m8);
    apArg1->m8 = DAT_142cfa948;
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
}   // namespace f4m_140713980

// @f4 0x140713a20
namespace f4m_140713a20 {
struct BSTTupleNiPointerBGSAttackDataFloat;  // BSTTuple<NiPointer<BGSAttackData>,float>
class ScrapHeap;

// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>, BSScrapArrayAllocator>
struct BSTTupleNiPointerBGSAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerBGSAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<BGSAttackData>,float>) */);
}
}   // namespace f4m_140713a20

// @f4 0x140713a60
namespace f4m_140713a60 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BGSAttackData : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140713a60
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace f4m_140713a60

// @f4 0x140713b80
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_140713b80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_140713b80(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_140713b80
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140713ba0
namespace f4m_140713ba0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSAttackData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140713ba0
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_140713ba0

// @f4 0x140713bf0
namespace f4m_140713bf0 {
// src: PC_PDB_2019 0x140713bf0
// AIProcess::GetEquippedWeapon (Shared/AI/BGSProcedureUseWeapon.cpp): the item equipped at the index when it is a
// weapon; otherwise the result is reset to an empty item and false is returned.

class TBO_InstanceData;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FormType
    {
        kWEAP = 0x2b
    };

    char pad00[0x1a];
    unsigned char formType;    // 1a
};

// src: PC_PDB_2019 (TBO_InstanceData, intrusively ref-counted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData) {
            long count = _InterlockedDecrement(&pData->iRefCount);
            if (count == 0)
                delete pData;
        }
    }

    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;   // 08
};

class BGSEquipSlot;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 (EquippedItemData, intrusively ref-counted, reduced)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pObject;
        if (pOld != arOther.pObject) {
            T* pNew = arOther.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;                    // 00
    const BGSEquipSlot* pEquipSlot;             // 10
    BGSEquipIndex kEquipIndex;                  // 18
    BSTSmartPointer<EquippedItemData> spData;   // 20
};

// src: PC_PDB_2019 (EquippedWeapon)
class EquippedWeapon : public EquippedItem
{
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const;
};

bool AIProcess::GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw()
{
    bool bResult = GetEquippedItem(aEquipIndex, arWeapon) && arWeapon.kItem.pObject->formType == TESForm::kWEAP;
    if (!bResult)
        arWeapon = EquippedWeapon();
    return bResult;
}
}   // namespace f4m_140713bf0

// @f4 0x140713ce0
namespace f4m_140713ce0 {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b DAT_143742130[];

unsigned char FUN_140713ce0(void* apThis, unsigned int auiIndex)
{
	return DAT_143742130[auiIndex].ucValue;
}
}   // namespace f4m_140713ce0

// @f4 0x140713d00
namespace f4m_140713d00 {
// FUN_140713d00: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140713d00 {
    void FUN_140713d00(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_140713d00::FUN_140713d00(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_140713d00

// @f4 0x140713d40
namespace f4m_140713d40 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_140713d40(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_140713d40

// @f4 0x140713d70
namespace f4m_140713d70 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_143742120[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_140713d70(const void* object, uint32_t index)
{
    return DAT_143742120[index].name;
}
}   // namespace f4m_140713d70

// @f4 0x140713d90
namespace f4m_140713d90 {
extern "C" char DAT_143742128[];

void* FUN_140713d90(void* self, unsigned i) { return *(void**)(DAT_143742128 + (unsigned __int64)i * 24); }
}   // namespace f4m_140713d90

// @f4 0x140713db0
namespace f4m_140713db0 {
// FUN_140713db0: calls virtual function 1 of the object in entry a_index of the table DAT_143742128.
// src: reasoned (name unknown)
class Inner_140713db0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_140713db0 {
    Inner_140713db0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_140713db0 DAT_143742128[];

struct Object_140713db0 {
    uint64_t unk00;  // 00

    void FUN_140713db0(uint32_t a_index);
};

void Object_140713db0::FUN_140713db0(uint32_t a_index)
{
    DAT_143742128[a_index].object->Unk01();
}
}   // namespace f4m_140713db0

// @f4 0x140713dd0
namespace f4m_140713dd0 {
bool FUN_140713dd0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    return (((value1 >> 14) & 15) - 1) <= 2;
}
}   // namespace f4m_140713dd0

// @f4 0x140713df0
namespace f4m_140713df0 {
class BSFixedString;
extern BSFixedString DAT_145a03220;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> {
public:
    virtual const BSFixedString& FUN_140713df0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::FUN_140713df0() const
{
    return DAT_145a03220;
}
}   // namespace f4m_140713df0

// @f4 0x140713e00
namespace f4m_140713e00 {
class BSFixedString;
extern BSFixedString DAT_145a03228;

class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_140713e00() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::FUN_140713e00() const
{
    return DAT_145a03228;
}
}   // namespace f4m_140713e00

// @f4 0x140713e10
namespace f4m_140713e10 {
// src: reasoned name

extern unsigned char DAT_145a03220[];

void* FUN_140713e10()
{
    return DAT_145a03220;
}
}   // namespace f4m_140713e10

// @f4 0x140713e20
namespace f4m_140713e20 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSAttackData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140713e20
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140713e20

// @f4 0x140713f50
namespace f4m_140713f50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140713f50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140713f50

// @f4 0x140713fa0
namespace f4m_140713fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140713fa0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140713fa0

// @f4 0x140713ff0
namespace f4m_140713ff0 {
// src: RTTI .?AVBGSProcedureWait@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureWait {
public:
    virtual uint32_t FUN_140713ff0();  // vtable slot 17
    virtual bool FUN_140714b60();  // vtable slot 32
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureWait::FUN_140713ff0()
{
    return 2;
}
}   // namespace f4m_140713ff0
