// src/f4staging/f4blk_141120000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141121010
namespace f4m_141121010 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121010

// @f4 0x141121060
namespace f4m_141121060 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121060

// @f4 0x1411210b0
namespace f4m_1411210b0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411210b0

// @f4 0x141121100
namespace f4m_141121100 {
class CombatObjectBase;
class CombatPath;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathDestinationActor;

template <class Path>
class CombatSharedPathT;

template <class Goal, class Search>
class CombatPathRequestGeneric;

template <class Path, class Request, class Destination>
class CombatPathT;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    struct FactoryMap
    {
        void FUN_14087d810(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140879650();
    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        void* factory = this;
        Manager::FUN_140879650()->factories.FUN_14087d810(key, factory);
    }

    AutoRegisterFactory* FUN_141121100(const uint32_t& key);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,
    CombatPathingSearchPolicyDistract> DistractRequest;
typedef CombatPathT<CombatSharedPathT<CombatPath>, DistractRequest,
    CombatPathDestinationActor> DistractPath;
typedef AutoRegisterFactory<BSTDerivedCreator<DistractPath, CombatObjectBase>,
    BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512> > DistractPathFactory;

template <>
DistractPathFactory* DistractPathFactory::FUN_141121100(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_141121100

// @f4 0x141121150
namespace f4m_141121150 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class T0>
class CombatSharedPathT;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121150

// @f4 0x1411211a0
namespace f4m_1411211a0 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142d6c070;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140879650(AutoRegisterFactory* object);
void FUN_14087d810(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1411211a0(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142d6c070;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140879650(object);
    FUN_14087d810(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1411211a0

// @f4 0x1411211f0
namespace f4m_1411211f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411211f0

// @f4 0x141121240
namespace f4m_141121240 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121240

// @f4 0x141121290
namespace f4m_141121290 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121290

// @f4 0x1411212e0
namespace f4m_1411212e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411212e0

// @f4 0x141121330
namespace f4m_141121330 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationActor;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >, CombatPathDestinationActor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121330

// @f4 0x141121380
namespace f4m_141121380 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationLocation;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >, CombatPathDestinationLocation >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141121380

// @f4 0x1411213d0
namespace f4m_1411213d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyDistract;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyDistract;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1411213d0

// @f4 0x141121420
namespace f4m_141121420 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFlank;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyFlank;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_141121420

// @f4 0x141121470
namespace f4m_141121470 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFlankDistant;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_141121470

// @f4 0x1411214c0
namespace f4m_1411214c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatFlankingSearchData;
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
AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411214c0

// @f4 0x141121510
namespace f4m_141121510 {
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_141121510

// @f4 0x1411215d0
namespace f4m_1411215d0 {
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411215d0

// @f4 0x141121690
namespace f4m_141121690 {
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyStandard;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_141121690

// @f4 0x141121750
namespace f4m_141121750 {
extern const uint8_t DAT_142d6c2f0;
extern const uint8_t DAT_142d6c330;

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
Factory* FUN_141121750(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d6c2f0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d6c330;
    return factory;
}
}   // namespace f4m_141121750

// @f4 0x141121810
namespace f4m_141121810 {
extern const uint8_t DAT_142d6bae0;
extern const uint8_t DAT_142d6bb20;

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
Factory* FUN_141121810(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d6bae0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d6bb20;
    return factory;
}
}   // namespace f4m_141121810

// @f4 0x1411218d0
namespace f4m_1411218d0 {
extern const uint8_t DAT_142d6bed8;
extern const uint8_t DAT_142d6bf18;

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
Factory* FUN_1411218d0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d6bed8;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d6bf18;
    return factory;
}
}   // namespace f4m_1411218d0

// @f4 0x141121b00
namespace f4m_141121b00 {
void FUN_141124170(void* apThis);

void* FUN_141121b00(void* apThis)
{
	FUN_141124170(apThis);
	return apThis;
}
}   // namespace f4m_141121b00

// @f4 0x141121b40
namespace f4m_141121b40 {
void FUN_141124170(void* apThis);

void* FUN_141121b40(void* apThis)
{
	FUN_141124170(apThis);
	return apThis;
}
}   // namespace f4m_141121b40

// @f4 0x141121b60
namespace f4m_141121b60 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d6d9e8[];
void FUN_1410cb900();

Object* FUN_141121b60(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d6d9e8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141121b60

// @f4 0x141121bb0
namespace f4m_141121bb0 {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();
};

class CombatBehaviorContextFlankingMovement;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextFlankingMovement@@@@6B@)
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNode();
    virtual ~CombatBehaviorTreeCreateContextNode();
};

template <>
CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::CombatBehaviorTreeCreateContextNode()
{
}
}   // namespace f4m_141121bb0

// @f4 0x141121be0
namespace f4m_141121be0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d6d988[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float(CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d6d988;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_141121be0

// @f4 0x141121c20
namespace f4m_141121c20 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d6d808;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141121c20(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d6d808;
    return object;
}
}   // namespace f4m_141121c20

// @f4 0x141121c50
namespace f4m_141121c50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d688[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121c50();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121c50()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d688;
    return this;
}
}   // namespace f4m_141121c50

// @f4 0x141121c80
namespace f4m_141121c80 {
struct FlankBehaviorNode
{
    const void* dispatch;
};

extern const void* DAT_142d6d748[];
void FUN_1410cb900(FlankBehaviorNode* node);

FlankBehaviorNode* FUN_141121c80(FlankBehaviorNode* node)
{
    FUN_1410cb900(node);
    node->dispatch = DAT_142d6d748;
    return node;
}
}   // namespace f4m_141121c80

// @f4 0x141121cb0
namespace f4m_141121cb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d8c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121cb0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121cb0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d8c8;
    return this;
}
}   // namespace f4m_141121cb0

// @f4 0x141121ce0
namespace f4m_141121ce0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d5c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121ce0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121ce0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d5c8;
    return this;
}
}   // namespace f4m_141121ce0

// @f4 0x141121d10
namespace f4m_141121d10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d7a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121d10();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121d10()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d7a8;
    return this;
}
}   // namespace f4m_141121d10

// @f4 0x141121d40
namespace f4m_141121d40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d628[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121d40();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121d40()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d628;
    return this;
}
}   // namespace f4m_141121d40

// @f4 0x141121d70
namespace f4m_141121d70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d6e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121d70();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121d70()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d6e8;
    return this;
}
}   // namespace f4m_141121d70

// @f4 0x141121da0
namespace f4m_141121da0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d868[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121da0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121da0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d868;
    return this;
}
}   // namespace f4m_141121da0

// @f4 0x141121dd0
namespace f4m_141121dd0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d568[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121dd0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121dd0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d568;
    return this;
}
}   // namespace f4m_141121dd0

// @f4 0x141121e00
namespace f4m_141121e00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6d928[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141121e00();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141121e00()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6d928;
    return this;
}
}   // namespace f4m_141121e00

// @f4 0x141121e30
namespace f4m_141121e30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

extern "C" uint8_t DAT_14374dd40[];
extern "C" unsigned char DAT_142d6dda8[];
void* FUN_1411e6950(void*);
void* FUN_1411ec750(void*, void*);
void* FUN_141139700(Object2*, void*);

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t m14;
    uint8_t pad15[0x3];
    void* m18;
    void* m20;
    bool pad28[0xc];
    uint32_t m3c;
    void* m34;
    void* __restrict m40;
    char pad48[0x8];
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual bool vf8(void*);
};

struct Object4
{
    bool pad0[0x170];
    Object3* m170;
};

struct Object
{
    void* vftable;
    char pad8[0x168];
    Object3* m170;
    bool pad178[0x50];
    int m1c8;
    int8_t pad1cc[0x4];
    Object4* m1d0;
    uint8_t pad1d8[0x20u];
    void* m1f8;
    Object2 m200;
};

void* FUN_141121e30(Object* __restrict apArg1)
{
    FUN_1411e6950(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub;
    apArg1->m1f8 = 0;
    sub = &apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 65536;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m50 = 0;
    (&sub->m40)[0] = DAT_14374dd40;
    sub->m58 = 0;
    sub->m5c = 0;
    apArg1->vftable = DAT_142d6dda8;
    if (!((apArg1->m170)->vf8(apArg1)))
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = (Object4*)(apArg1);
    auto t1 = apArg1->m170;
    FUN_1411ec750(&apArg1->m1d0, ((((t1)))));
    FUN_141139700(sub, apArg1);
    return apArg1;
}
}   // namespace f4m_141121e30

// @f4 0x141121f00
namespace f4m_141121f00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x168];
    Object3* __restrict m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    void* m1d0;
    uint8_t pad1d8[0x20];
    void* m1f8;
    unsigned char m200;
};

struct Object2
{
    Object4* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    Object7* m18;
    void* m20;
    int8_t pad28[0xc];
    int m3c;
    void* __restrict m34;
    void* __restrict m40;
    uint8_t pad48[0x8];
    void* m50;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    uint8_t pad0[0x168];
    Object6* __restrict m168;
    Object5* m170;
};

struct Object5
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object7
{
    uint8_t pad0[0x44];
    float m44;
};

extern float DAT_14371f6a0;
extern unsigned char DAT_142d6dd48[];
extern unsigned char DAT_14374dd40[];
void* FUN_14111a9d0(void*, void*, void*);
void* FUN_14111c2e0(Object2*, void*);
void* FUN_1411e6950(void*);
void* FUN_1411ec750(void*, void*);

void* FUN_141121f00(Object* apArg1)
{
    FUN_1411e6950(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1f8 = 0;
    Object2* sub = (Object2*)&apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m40 = DAT_14374dd40;
    sub->m50 = 0;
    apArg1->m0 = DAT_142d6dd48;
    unsigned char result2 = ((apArg1->m170))->vf8(apArg1);
    if (result2 == 0)
    {
        (&apArg1->m1c8)[0] = 2;
    }
    apArg1->m1d0 = apArg1;
    FUN_1411ec750(&apArg1->m1d0, (&apArg1->m170)[0]);
    FUN_14111c2e0(sub, apArg1);
    {
      auto t1 = sub->m18;
      FUN_14111a9d0(t1, &sub->m0->m168->m18, &sub->m0->m170->m58);
    }
    FUN_14111c2e0(sub, apArg1);
    (&sub->m18->m44)[0] = DAT_14371f6a0;
    return apArg1;
}
}   // namespace f4m_141121f00
