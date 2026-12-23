// src/f4staging/f4blk_140f70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f73030
namespace f4m_140f73030 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BowZoomStartHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BowZoomStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73030

// @f4 0x140f73080
namespace f4m_140f73080 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BowZoomStopHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BowZoomStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BowZoomStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73080

// @f4 0x140f730d0
namespace f4m_140f730d0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CameraOverrideStartHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CameraOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f730d0

// @f4 0x140f73120
namespace f4m_140f73120 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CameraOverrideStopHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CameraOverrideStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73120

// @f4 0x140f73170
namespace f4m_140f73170 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CameraShakeHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CameraShakeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73170

// @f4 0x140f731c0
namespace f4m_140f731c0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class ChairEnterHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f731c0

// @f4 0x140f73210
namespace f4m_140f73210 {
class BSFixedString;
struct HandlerRegistry;
struct HandlerFactoryManager
{
    const void* dispatch;
    HandlerRegistry* Registry()
    {
        return reinterpret_cast<HandlerRegistry*>(this + 1);
    }
};

struct ChairExitRegistration
{
    const void* const* dispatch;

    ChairExitRegistration* FUN_140f73210(const BSFixedString& name);
};

extern const void* const DAT_142d4d6b0[];
extern const void* const DAT_142d4d6d0[];

HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const BSFixedString& name,
                   ChairExitRegistration* const& creator);

ChairExitRegistration* ChairExitRegistration::FUN_140f73210(const BSFixedString& name)
{
    dispatch = DAT_142d4d6b0;
    ChairExitRegistration* creator = this;
    FUN_140f8c1d0(FUN_140f66d10()->Registry(), name, creator);
    dispatch = DAT_142d4d6d0;
    return this;
}
}   // namespace f4m_140f73210

// @f4 0x140f73260
namespace f4m_140f73260 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CullFurnitureBoneHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CullFurnitureBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73260

// @f4 0x140f732b0
namespace f4m_140f732b0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CullWeaponsHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<CullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f732b0

// @f4 0x140f73300
namespace f4m_140f73300 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DeathEmoteHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DeathEmoteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DeathEmoteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73300

// @f4 0x140f73350
namespace f4m_140f73350 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DeathStopHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DeathStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DeathStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73350

// @f4 0x140f733a0
namespace f4m_140f733a0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DesyncInteractionHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DesyncInteractionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f733a0

// @f4 0x140f733f0
namespace f4m_140f733f0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DisableCharacterBumperHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DisableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DisableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f733f0

// @f4 0x140f73440
namespace f4m_140f73440 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DisableCharacterPitchHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DisableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DisableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73440

// @f4 0x140f73490
namespace f4m_140f73490 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DisableCollisionHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DisableCollisionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DisableCollisionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73490

// @f4 0x140f734e0
namespace f4m_140f734e0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DoNotInterruptAnimationHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DoNotInterruptAnimationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<DoNotInterruptAnimationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f734e0

// @f4 0x140f73530
namespace f4m_140f73530 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class EjectShellCasingHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<EjectShellCasingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<EjectShellCasingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<EjectShellCasingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73530

// @f4 0x140f73580
namespace f4m_140f73580 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class EnableCharacterBumperHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<EnableCharacterBumperHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<EnableCharacterBumperHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73580

// @f4 0x140f735d0
namespace f4m_140f735d0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class EnableCharacterPitchHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<EnableCharacterPitchHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<EnableCharacterPitchHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f735d0

// @f4 0x140f73620
namespace f4m_140f73620 {
class BSFixedString;

// BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256>: the creator map sits at +8.
struct HandlerCreatorMap {
    void FUN_140f8c1d0(const BSFixedString& name, const void* const& creator);
};

struct HandlerFactoryManager {
    void* vtable;
    HandlerCreatorMap creators;
};

HandlerFactoryManager* FUN_140f66d10();

// AutoRegisterFactory<BSTDerivedCreator<EnableCollisionHandler, IHandlerFunctor<Actor, BSFixedString>>, ...>
extern const void* DAT_142d4eee8[];
// AutoRegisterCreator<EnableCollisionHandler, BSTCreateFactoryManager<...>>
extern const void* DAT_142d4ef08[];

// Registers the EnableCollisionHandler creator under its name with the actor handler factory manager.
const void** AutoRegisterCreator_EnableCollisionHandler(const void** self, const BSFixedString& name)  // src: RTTI
{
    *self = DAT_142d4eee8;
    const void* creator = self;
    FUN_140f66d10()->creators.FUN_140f8c1d0(name, creator);
    *self = DAT_142d4ef08;
    return self;
}
}   // namespace f4m_140f73620

// @f4 0x140f73670
namespace f4m_140f73670 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4e470[];
extern const void* const DAT_142d4e490[];

struct FixedString140f73670 {
    const char* data;
};

struct FactoryManager140f73670 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f73670* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f73670& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f73670 {
    const void* const* vftable;

    AutoRegisterCreator140f73670* FUN_140f73670(const FixedString140f73670& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f73670* AutoRegisterCreator140f73670::FUN_140f73670(const FixedString140f73670& name)
{
    vftable = DAT_142d4e470;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4e490;
    return this;
}
}   // namespace f4m_140f73670

// @f4 0x140f736c0
namespace f4m_140f736c0 {
// src: RTTI (vtable symbols of AutoRegisterCreator<FaceEmotionalIdleHandler, BSTCreateFactoryManager<...>>
// and of its AutoRegisterFactory base). Constructor: sets the base vtable, registers the object with the
// factory manager under the key, then sets the derived vtable and returns the object.

extern char DAT_142d50708[];  // vtable of AutoRegisterFactory<BSTDerivedCreator<FaceEmotionalIdleHandler, ...>>
extern char DAT_142d50728[];  // vtable of AutoRegisterCreator<FaceEmotionalIdleHandler, ...>

void* FUN_140f66d10(void* self);
void FUN_140f8c1d0(void* registry, const void* key, void** slot);

void* AutoRegisterCreator_FaceEmotionalIdleHandler_Init(void* self, const void* key) {
    *static_cast<void**>(self) = DAT_142d50708;
    void* owner = self;
    char* registry = static_cast<char*>(FUN_140f66d10(self));
    FUN_140f8c1d0(registry + 8, key, &owner);
    *static_cast<void**>(self) = DAT_142d50728;
    return self;
}
}   // namespace f4m_140f736c0

// @f4 0x140f73710
namespace f4m_140f73710 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightActionEndHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightActionEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightActionEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73710

// @f4 0x140f73760
namespace f4m_140f73760 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightActionEntryEndHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightActionEntryEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightActionEntryEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73760

// @f4 0x140f737b0
namespace f4m_140f737b0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightActionGrabHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightActionGrabHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightActionGrabHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f737b0

// @f4 0x140f73800
namespace f4m_140f73800 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightActionHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightActionHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightActionHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73800

// @f4 0x140f73850
namespace f4m_140f73850 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightActionReleaseHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightActionReleaseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightActionReleaseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73850

// @f4 0x140f738a0
namespace f4m_140f738a0 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table  // src: PDB 1.10.155
};

// AutoRegisterCreator<FlightCrashLandStartHandler,BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256> > // src: PDB 1.10.155
struct Creator
{
    const unsigned char* vftable;   // +0
};

extern const unsigned char DAT_142d4dfc0[];   // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern const unsigned char DAT_142d4dfe0[];   // src: PDB 1.10.155 — AutoRegisterCreator vftable

extern "C" FactoryManager* FUN_140f66d10();   // src: PDB 1.10.155 — QInstance
extern "C" void FUN_140f8c1d0(void* table, const BSFixedString* id, Creator** outCreator);   // src: PDB 1.10.155 — SetAtImpl

// AutoRegisterCreator<FlightCrashLandStartHandler,...>::AutoRegisterCreator // src: PDB 1.10.155
// Registers the crash-land-start handler with the shared factory manager.
Creator* FUN_140f738a0(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = DAT_142d4dfc0;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = FUN_140f66d10();
    FUN_140f8c1d0(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = DAT_142d4dfe0;
    return thisObj;
}
}   // namespace f4m_140f738a0

// @f4 0x140f738f0
namespace f4m_140f738f0 {
// The registering object: a vtable, then the factory it registers with.
// src: reasoned name (RTTI: AutoRegisterFactory / AutoRegisterCreator)
struct AutoRegister {
    void* vtbl;  // 0x00
};

extern "C" void* DAT_142d4da88;  // ??_7AutoRegisterFactory...
extern "C" void* DAT_142d4daa8;  // ??_7AutoRegisterCreator...
// The factory manager singleton: an unknown word, then the factory.  src: reasoned name
struct FactoryManager {
    void* unknown00;  // 0x00
    void* factory;    // 0x08
};

extern "C" FactoryManager* FUN_140f66d10();
extern "C" void FUN_140f8c1d0(void* factory, void* name, void** owner);

// Installs the factory vtable, registers the creator with the factory manager and
// then switches to the creator vtable.  src: reasoned name
AutoRegister* RegisterFlightCruisingHandler(AutoRegister* self, void* name)
{
    self->vtbl = &DAT_142d4da88;
    AutoRegister* owner = self;
    FactoryManager* manager = FUN_140f66d10();
    FUN_140f8c1d0(&manager->factory, name, (void**)&owner);
    self->vtbl = &DAT_142d4daa8;
    return self;
}
}   // namespace f4m_140f738f0

// @f4 0x140f73940
namespace f4m_140f73940 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightHoveringHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightHoveringHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightHoveringHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73940

// @f4 0x140f73990
namespace f4m_140f73990 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightLandEndHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightLandEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightLandEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73990

// @f4 0x140f739e0
namespace f4m_140f739e0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightLandHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightLandHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightLandHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f739e0

// @f4 0x140f73a30
namespace f4m_140f73a30 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightLandingHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightLandingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightLandingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73a30

// @f4 0x140f73a80
namespace f4m_140f73a80 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightPerchingHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightPerchingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightPerchingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73a80

// @f4 0x140f73ad0
namespace f4m_140f73ad0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class FlightTakeOffHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<FlightTakeOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<FlightTakeOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73ad0

// @f4 0x140f73b20
namespace f4m_140f73b20 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class GetUpEndHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<GetUpEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<GetUpEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73b20

// @f4 0x140f73b70
namespace f4m_140f73b70 {
class Actor;
class BSFixedString;
class GetUpStartHandler;

template <class Subject, class Key>
class IHandlerFunctor;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140f8c1d0(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140f66d10();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    explicit AutoRegisterFactory(const BSFixedString& key)
    {
        Manager::FUN_140f66d10()->factories.FUN_140f8c1d0(key, this);
    }
};

typedef IHandlerFunctor<Actor, BSFixedString> ActorHandler;

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, ActorHandler>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    explicit AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, ActorHandler>, Manager>(key) {}

    AutoRegisterCreator* FUN_140f73b70(const BSFixedString& key);
};

typedef AutoRegisterCreator<GetUpStartHandler, BSTCreateFactoryManager<BSFixedString, ActorHandler, 256> >
    GetUpStartCreator;

template <>
GetUpStartCreator* GetUpStartCreator::FUN_140f73b70(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_140f73b70

// @f4 0x140f73bc0
namespace f4m_140f73bc0 {
// Vtables
extern const unsigned char DAT_142d4fec8[];
extern const unsigned char DAT_142d4fee8[];

// Callees
void * __fastcall FUN_140f66d10(void);
void __fastcall FUN_140f8c1d0(void *factories, const void *identifier, const void **creator);

struct AutoRegisterCreator_140f73bc0 {
    const void *vftable;
};

AutoRegisterCreator_140f73bc0 * __fastcall FUN_140f73bc0(
    AutoRegisterCreator_140f73bc0 *pThis,
    const void *arIdentifier)
{
    *(const void **)pThis = DAT_142d4fec8;
    AutoRegisterCreator_140f73bc0 *thisa = pThis;
    void *v4 = FUN_140f66d10();
    FUN_140f8c1d0((void *)((uint64_t)v4 + 8), arIdentifier, (const void **)&thisa);
    *(const void **)pThis = DAT_142d4fee8;
    return pThis;
}
}   // namespace f4m_140f73bc0

// @f4 0x140f73c10
namespace f4m_140f73c10 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class HeadTrackingOffHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<HeadTrackingOffHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOffHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73c10

// @f4 0x140f73c60
namespace f4m_140f73c60 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class HeadTrackingOnHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<HeadTrackingOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<HeadTrackingOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73c60

// @f4 0x140f73cb0
namespace f4m_140f73cb0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d50420[];
extern const void* const DAT_142d50440[];

struct FixedString140f73cb0 {
    const char* data;
};

struct FactoryManager140f73cb0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f73cb0* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f73cb0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f73cb0 {
    const void* const* vftable;

    AutoRegisterCreator140f73cb0* FUN_140f73cb0(const FixedString140f73cb0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f73cb0* AutoRegisterCreator140f73cb0::FUN_140f73cb0(const FixedString140f73cb0& name)
{
    vftable = DAT_142d50420;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d50440;
    return this;
}
}   // namespace f4m_140f73cb0

// @f4 0x140f73d00
namespace f4m_140f73d00 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class HeadTrackingRotationOnHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<HeadTrackingRotationOnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<HeadTrackingRotationOnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73d00

// @f4 0x140f73d50
namespace f4m_140f73d50 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class HitFrameHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<HitFrameHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<HitFrameHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73d50

// @f4 0x140f73da0
namespace f4m_140f73da0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class HolotapeLoadedHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<HolotapeLoadedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<HolotapeLoadedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73da0

// @f4 0x140f73df0
namespace f4m_140f73df0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class IdleDialogueEnterHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IdleDialogueEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IdleDialogueEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73df0

// @f4 0x140f73e40
namespace f4m_140f73e40 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class IdleDialogueExitHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IdleDialogueExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IdleDialogueExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73e40

// @f4 0x140f73e90
namespace f4m_140f73e90 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class IdleFlavorHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IdleFlavorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IdleFlavorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73e90

// @f4 0x140f73ee0
namespace f4m_140f73ee0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class InterruptCastHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<InterruptCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<InterruptCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73ee0

// @f4 0x140f73f30
namespace f4m_140f73f30 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class JumpAnimEventHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<JumpAnimEventHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<JumpAnimEventHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73f30

// @f4 0x140f73f80
namespace f4m_140f73f80 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class KillActorHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<KillActorHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<KillActorHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73f80

// @f4 0x140f73fd0
namespace f4m_140f73fd0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class KillMoveEndHandler;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<KillMoveEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<KillMoveEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f73fd0
