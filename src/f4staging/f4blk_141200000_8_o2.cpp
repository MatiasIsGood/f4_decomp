// src/f4staging/f4blk_141200000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141208010
namespace f4m_141208010 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocations;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141208010

// @f4 0x141208060
namespace f4m_141208060 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationRefs;
class CombatPathRequestWeightedMultiGoal;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141208060

// @f4 0x1412080b0
namespace f4m_1412080b0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d7dba0[];

struct Key1412080b0 {
    const void* data;
};

struct FactoryManager1412080b0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1412080b0* FUN_14028a410();
// Register a creator under a key.
void FUN_14028ab10(void* factories, const Key1412080b0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1412080b0 {
    const void* const* vftable;

    AutoRegisterFactory1412080b0* FUN_1412080b0(const Key1412080b0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1412080b0* AutoRegisterFactory1412080b0::FUN_1412080b0(const Key1412080b0& key)
{
    vftable = DAT_142d7dba0;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, key, self);
    return this;
}
}   // namespace f4m_1412080b0

// @f4 0x141208100
namespace f4m_141208100 {
// Forward declarations for callees // src: PDB 1.10.155
struct BSTFactoryManager { // src: PDB 1.10.155
    char pad_0[8];
    void* Factories; // offset 8
};

extern "C" BSTFactoryManager* __fastcall FUN_14028a410(void); // QInstance // src: PDB 1.10.155
extern "C" void __fastcall FUN_14028ab10(void* factories, unsigned int* identifier, void** creator); // SetAtImpl // src: PDB 1.10.155

extern const unsigned char DAT_142d7d7d0[]; // vftable // src: PDB 1.10.155

// AutoRegisterFactory template instantiation // src: PDB 1.10.155
struct AutoRegisterFactory_141208100 {
    const void* __vftable;
};

AutoRegisterFactory_141208100* __fastcall FUN_141208100(
    AutoRegisterFactory_141208100* pThis,
    unsigned int* aIdentifier) // src: PDB 1.10.155
{
    pThis->__vftable = (const void*)DAT_142d7d7d0;
    AutoRegisterFactory_141208100* thisa = pThis;
    BSTFactoryManager* pManager = FUN_14028a410();
    FUN_14028ab10(&pManager->Factories, aIdentifier, (void**)&thisa);
    return pThis;
}
}   // namespace f4m_141208100

// @f4 0x141208150
namespace f4m_141208150 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatApproachTargetPathController;
class CombatObjectBase;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141208150

// @f4 0x1412081a0
namespace f4m_1412081a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFollowTargetPathController;
class CombatObjectBase;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1412081a0

// @f4 0x1412081f0
namespace f4m_1412081f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingTweener;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1412081f0

// @f4 0x141208240
namespace f4m_141208240 {
class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_141208240

// @f4 0x141208300
namespace f4m_141208300 {
class CombatPathingGoalPolicyRetreat;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_141208300

// @f4 0x1412083c0
namespace f4m_1412083c0 {
extern const uint8_t DAT_142d7d750;
extern const uint8_t DAT_142d7d790;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1412083c0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7d750;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_142d7d790;
    return factory;
}
}   // namespace f4m_1412083c0

// @f4 0x141208480
namespace f4m_141208480 {
extern const uint8_t DAT_142d7dba0;
extern const uint8_t DAT_142d7dbe0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_141208480(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7dba0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d7dbe0;
    return factory;
}
}   // namespace f4m_141208480

// @f4 0x141208540
namespace f4m_141208540 {
extern const uint8_t DAT_142d7d7d0;
extern const uint8_t DAT_142d7d810;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_141208540(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7d7d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d7d810;
    return factory;
}
}   // namespace f4m_141208540

// @f4 0x141208600
namespace f4m_141208600 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141208600Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown141208600;

void FUN_141b10fd0(Unknown141208600* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown141208600Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown141208600Iterator {
public:
    explicit Unknown141208600Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown141208600Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown141208600Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown141208600 {
public:
    Unknown141208600(const Unknown141208600& other);

    Unknown141208600Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown141208600Iterator<const uint32_t>(first);
    }
    Unknown141208600Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown141208600Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown141208600Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown141208600Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown141208600::Unknown141208600(const Unknown141208600& other)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_141208600

// @f4 0x1412086f0
namespace f4m_1412086f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1412086f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1412086f0Functor& functor, uint32_t count, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aPt) : x(aPt.x), y(aPt.y), z(aPt.z) {}

    float x;
    float y;
    float z;
};

// Three values.  src: PC_PDB_2019 (BSTTuple3<unsigned int,float,NiPoint3>)
template <class T1, class T2, class T3>
struct BSTTuple3 {
    BSTTuple3(const BSTTuple3& aRhs) : first(aRhs.first), second(aRhs.second), third(aRhs.third) {}

    T1 first;
    T2 second;
    T3 third;
};
// A position in a BSTArray.
template <class T>
class Unknown1412086f0Iterator {
public:
    explicit Unknown1412086f0Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1412086f0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1412086f0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x1412086f0
template <class T, class Allocator>
class BSTArray {
public:
    Unknown1412086f0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown1412086f0Iterator<const T>(first);
    }
    Unknown1412086f0Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown1412086f0Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1412086f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown1412086f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x1412086f0
    BSTArray* FUN_1412086f0(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::FUN_1412086f0(const BSTArray& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<BSTTuple3<uint32_t, float, NiPoint3>, BSTArrayHeapAllocator>;
}   // namespace f4m_1412086f0

// @f4 0x141208800
namespace f4m_141208800 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141208800(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141208800

// @f4 0x141208820
namespace f4m_141208820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141208820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown141208820Functor& functor, uint32_t count, uint32_t itemSize);

// A BSPointerHandle<TESObjectREFR>.  src: PC_PDB_2019 0x141208820 (element type)
struct Unknown141208820Handle {
    Unknown141208820Handle(const Unknown141208820Handle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};

// A BSTTuple<BSPointerHandle<TESObjectREFR>, float>.  src: PC_PDB_2019 0x141208820 (element type)
struct Unknown141208820Tuple {
    Unknown141208820Tuple(const Unknown141208820Tuple& other) : first(other.first), second(other.second) {}

    Unknown141208820Handle first;
    float second;
};

// A BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x141208820
class Unknown141208820 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x141208820
    Unknown141208820* FUN_141208820(const Unknown141208820& aCopy);

    const Unknown141208820Tuple* begin() const
    {
        const Unknown141208820Tuple* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown141208820Tuple*>(allocator.data);
        }
        return first;
    }
    const Unknown141208820Tuple* end() const
    {
        const Unknown141208820Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown141208820Tuple*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown141208820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown141208820Tuple));
    }

    void Add(const Unknown141208820Tuple& item)
    {
        Unknown141208820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown141208820Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown141208820Tuple*>(allocator.data) + index) Unknown141208820Tuple(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown141208820* Unknown141208820::FUN_141208820(const Unknown141208820& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    const Unknown141208820Tuple* item = aCopy.begin();
    const Unknown141208820Tuple* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_141208820

// @f4 0x141208910
namespace f4m_141208910 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141208910Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown141208910Functor& functor, uint32_t count, uint32_t itemSize);

class TESWorldSpace;

// src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A position in a world space.  src: PC_PDB_2019 BGSWorldLocation
struct BGSWorldLocation {
    BGSWorldLocation(const BGSWorldLocation& arLocation) : kLocation(arLocation.kLocation), pWorldSpace(arLocation.pWorldSpace) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 BSTTuple<BGSWorldLocation,float>
struct Unknown141208910Tuple {
    Unknown141208910Tuple(const Unknown141208910Tuple& arTuple) : first(arTuple.first), second(arTuple.second) {}

    BGSWorldLocation first;
    float second;
};

// A position in the array.
class Unknown141208910Iterator {
public:
    explicit Unknown141208910Iterator(const Unknown141208910Tuple* item) : item(item) {}
    const Unknown141208910Tuple& operator*() const { return *item; }
    Unknown141208910Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141208910Iterator& other) const { return item != other.item; }

    const Unknown141208910Tuple* item;
};

// A BSTArray<BSTTuple<BGSWorldLocation,float> > on the heap allocator.
class Unknown141208910Array {
public:
    Unknown141208910Iterator begin() const
    {
        const Unknown141208910Tuple* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown141208910Tuple*>(allocator.data);
        }
        return Unknown141208910Iterator(first);
    }
    Unknown141208910Iterator end() const
    {
        const Unknown141208910Tuple* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown141208910Tuple*>(allocator.data) + base.size;
        }
        return Unknown141208910Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown141208910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(Unknown141208910Tuple));
    }

    void Add(const Unknown141208910Tuple& item)
    {
        Unknown141208910Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown141208910Tuple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown141208910Tuple*>(allocator.data) + index) Unknown141208910Tuple(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x141208910
    Unknown141208910Array* FUN_141208910(const Unknown141208910Array& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown141208910Array* Unknown141208910Array::FUN_141208910(const Unknown141208910Array& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_141208910

// @f4 0x141208a10
namespace f4m_141208a10 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141208a10: construct the array allocator and base, then return it.
void* FUN_141208a10(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141208a10
