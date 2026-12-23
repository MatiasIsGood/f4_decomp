// src/f4staging/f4blk_140f70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f75010
namespace f4m_140f75010 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class VoiceSpellCastHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<VoiceSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f75010

// @f4 0x140f75060
namespace f4m_140f75060 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class VoiceSpellFireHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<VoiceSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f75060

// @f4 0x140f750b0
namespace f4m_140f750b0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponAttachHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f750b0

// @f4 0x140f75100
namespace f4m_140f75100 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponBeginDrawHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponBeginDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f75100

// @f4 0x140f75150
namespace f4m_140f75150 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponBeginSheatheHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponBeginSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f75150

// @f4 0x140f751a0
namespace f4m_140f751a0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponDetachHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f751a0

// @f4 0x140f751f0
namespace f4m_140f751f0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponDrawHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f751f0

// @f4 0x140f75240
namespace f4m_140f75240 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4f818[];
extern const void* const DAT_142d4f838[];

struct FixedString140f75240 {
    const char* data;
};

struct FactoryManager140f75240 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f75240* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f75240& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f75240 {
    const void* const* vftable;

    AutoRegisterCreator140f75240* FUN_140f75240(const FixedString140f75240& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f75240* AutoRegisterCreator140f75240::FUN_140f75240(const FixedString140f75240& name)
{
    vftable = DAT_142d4f818;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4f838;
    return this;
}
}   // namespace f4m_140f75240

// @f4 0x140f75290
namespace f4m_140f75290 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponSheatheHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<WeaponSheatheHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<WeaponSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f75290

// @f4 0x140f752e0
namespace f4m_140f752e0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4cc38[];
extern const void* const DAT_142d4cc58[];

struct FixedString140f752e0 {
    const char* data;
};

struct FactoryManager140f752e0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f752e0* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f752e0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f752e0 {
    const void* const* vftable;

    AutoRegisterCreator140f752e0* FUN_140f752e0(const FixedString140f752e0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f752e0* AutoRegisterCreator140f752e0::FUN_140f752e0(const FixedString140f752e0& name)
{
    vftable = DAT_142d4cc38;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4cc58;
    return this;
}
}   // namespace f4m_140f752e0

// @f4 0x140f75330
namespace f4m_140f75330 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4f7a0[];
extern const void* const DAT_142d4f7c0[];

struct FixedString140f75330 {
    const char* data;
};

struct FactoryManager140f75330 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f75330* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f75330& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f75330 {
    const void* const* vftable;

    AutoRegisterCreator140f75330* FUN_140f75330(const FixedString140f75330& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f75330* AutoRegisterCreator140f75330::FUN_140f75330(const FixedString140f75330& name)
{
    vftable = DAT_142d4f7a0;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4f7c0;
    return this;
}
}   // namespace f4m_140f75330

// @f4 0x140f75380
namespace f4m_140f75380 {
class ActionActivateDoneHandler;
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75380

// @f4 0x140f753d0
namespace f4m_140f753d0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d4ea98[];

struct Key140f753d0 {
    const void* data;
};

struct FactoryManager140f753d0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager140f753d0* FUN_140f66d10();
// Register a creator under a key.
void FUN_140f8c1d0(void* factories, const Key140f753d0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory140f753d0 {
    const void* const* vftable;

    AutoRegisterFactory140f753d0* FUN_140f753d0(const Key140f753d0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory140f753d0* AutoRegisterFactory140f753d0::FUN_140f753d0(const Key140f753d0& key)
{
    vftable = DAT_142d4ea98;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, key, self);
    return this;
}
}   // namespace f4m_140f753d0

// @f4 0x140f75420
namespace f4m_140f75420 {
class Actor;
class AlertStateChangeHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AlertStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75420

// @f4 0x140f75470
namespace f4m_140f75470 {
class Actor;
class AllowRotationHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75470

// @f4 0x140f754c0
namespace f4m_140f754c0 {
class Actor;
class AnimatedCameraDeltaStartHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f754c0

// @f4 0x140f75510
namespace f4m_140f75510 {
class Actor;
class AnimatedCameraEndHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75510

// @f4 0x140f75560
namespace f4m_140f75560 {
class Actor;
class AnimatedCameraStartHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75560

// @f4 0x140f755b0
namespace f4m_140f755b0 {
class Actor;
class AnimationDrivenHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f755b0

// @f4 0x140f75600
namespace f4m_140f75600 {
class Actor;
class AnimationObjectDrawHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75600

// @f4 0x140f75650
namespace f4m_140f75650 {
class Actor;
class AnimationObjectLoadHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75650

// @f4 0x140f756a0
namespace f4m_140f756a0 {
class Actor;
class AnticipateAttackHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f756a0

// @f4 0x140f756f0
namespace f4m_140f756f0 {
class Actor;
class ArrowAttachHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f756f0

// @f4 0x140f75740
namespace f4m_140f75740 {
class Actor;
class ArrowDetachHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75740

// @f4 0x140f75790
namespace f4m_140f75790 {
class Actor;
class AttachReferenceHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75790

// @f4 0x140f757e0
namespace f4m_140f757e0 {
class Actor;
class AttackStateChangeHandler0;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f757e0

// @f4 0x140f75830
namespace f4m_140f75830 {
class Actor;
class AttackStateChangeHandler1;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75830

// @f4 0x140f75880
namespace f4m_140f75880 {
class Actor;
class AttackStateChangeHandler2;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75880

// @f4 0x140f758d0
namespace f4m_140f758d0 {
struct HandlerFactoryRegistration
{
    const void* vtable;
};

struct HandlerFactoryEntry
{
    const char* name;
    HandlerFactoryRegistration* creator;
    HandlerFactoryEntry* next;
};

struct HandlerFactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const HandlerFactoryEntry* chainEnd;
    HandlerFactoryEntry inlineEntries[256];
    HandlerFactoryEntry* entries;
};
struct HandlerFactoryManager
{
    const void* vtable;
    HandlerFactoryTable table;
};

struct BSFixedString;
extern const char DAT_142d4fc68;
HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerFactoryTable* table, const BSFixedString& name,
                   HandlerFactoryRegistration* const& creator);

HandlerFactoryRegistration* FUN_140f758d0(HandlerFactoryRegistration* registration, const BSFixedString& name)
{
    registration->vtable = &DAT_142d4fc68;
    HandlerFactoryRegistration* creator = registration;
    HandlerFactoryManager* manager = FUN_140f66d10();
    FUN_140f8c1d0(&manager->table, name, creator);
    return registration;
}
}   // namespace f4m_140f758d0

// @f4 0x140f75920
namespace f4m_140f75920 {
class Actor;
class AttackStateChangeHandler4;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75920

// @f4 0x140f75970
namespace f4m_140f75970 {
class Actor;
class AttackStateChangeHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75970

// @f4 0x140f759c0
namespace f4m_140f759c0 {
class Actor;
class AttackStopHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f759c0

// @f4 0x140f75a10
namespace f4m_140f75a10 {
class Actor;
class AttackWinEndHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75a10

// @f4 0x140f75a60
namespace f4m_140f75a60 {
class Actor;
class AttackWinStartHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AttackWinStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75a60

// @f4 0x140f75ab0
namespace f4m_140f75ab0 {
class Actor;
class BSFixedString;
class AwakeSoundFadeHandler;

// src: RTTI
template <class Owner, class Key>
class IHandlerFunctor;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The name-to-creator map; its layout is not known yet.
struct CreatorMap_140f75ab0
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_140f75ab0 creators; // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> HandlerFactory_140f75ab0;

HandlerFactory_140f75ab0* FUN_140f66d10(); // the handler factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& name);
    virtual ~AutoRegisterFactory();
};

typedef AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString> >, HandlerFactory_140f75ab0>
    HandlerRegisterFactory_140f75ab0;

void FUN_140f8c1d0(CreatorMap_140f75ab0* creators, const BSFixedString& name, HandlerRegisterFactory_140f75ab0** creator);

// Registers this creator with the handler factory under the given name.
template <>
HandlerRegisterFactory_140f75ab0::AutoRegisterFactory(const BSFixedString& name)
{
    AutoRegisterFactory* self = this;
    FUN_140f8c1d0(&FUN_140f66d10()->creators, name, &self);
}
}   // namespace f4m_140f75ab0

// @f4 0x140f75b00
namespace f4m_140f75b00 {
class Actor;
class AwakeSoundPauseHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75b00

// @f4 0x140f75b50
namespace f4m_140f75b50 {
class AwakeSoundResumeHandler;
class Actor;
class BSFixedString;

template<class Target, class Key>
class IHandlerFunctor;

template<class Product, class Interface>
struct BSTDerivedCreator;

template<class Key, class Product, unsigned BucketCount>
class BSTCreateFactoryManager;

struct CreatorTable
{
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    uint32_t entryCount;
    const void* chainEnd;
};
typedef IHandlerFunctor<Actor, BSFixedString> ActorHandler;
typedef BSTCreateFactoryManager<BSFixedString, ActorHandler, 256> ActorHandlerManager;

struct ActorHandlerRegistry
{
    uint64_t lockState;
    CreatorTable table;
};

ActorHandlerRegistry* FUN_140f66d10();

template<class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, ActorHandler>,
                            ActorHandlerManager> AwakeSoundResumeFactory;

void FUN_140f8c1d0(CreatorTable* table, const BSFixedString& name,
                  AwakeSoundResumeFactory* const* creator);

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& name)
    {
        AutoRegisterFactory* creator = this;
        ActorHandlerRegistry* registry = FUN_140f66d10();
        FUN_140f8c1d0(&registry->table, name, &creator);
    }

    virtual ~AutoRegisterFactory();

    AutoRegisterFactory* FUN_140f75b50(const BSFixedString& name);
};

template<>
AwakeSoundResumeFactory* AwakeSoundResumeFactory::FUN_140f75b50(const BSFixedString& name)
{
    this->AutoRegisterFactory::AutoRegisterFactory(name);
    return this;
}
}   // namespace f4m_140f75b50

// @f4 0x140f75ba0
namespace f4m_140f75ba0 {
struct BSFixedString;
struct HandlerRegistry {};
struct HandlerFactoryManager
{
    const void* vtable;
    HandlerRegistry handlers;
};
struct AwakeSoundStopRegistration
{
    const void* vtable;
};

extern const void* const DAT_142d508f0[];
HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const BSFixedString& name,
                   AwakeSoundStopRegistration* const& creator);

AwakeSoundStopRegistration* FUN_140f75ba0(AwakeSoundStopRegistration* registration, const BSFixedString& name)
{
    registration->vtable = DAT_142d508f0;
    AwakeSoundStopRegistration* creator = registration;
    FUN_140f8c1d0(&FUN_140f66d10()->handlers, name, creator);
    return registration;
}
}   // namespace f4m_140f75ba0

// @f4 0x140f75bf0
namespace f4m_140f75bf0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BedEnterHandler;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75bf0

// @f4 0x140f75c40
namespace f4m_140f75c40 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BedFurnitureExitHandler;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75c40

// @f4 0x140f75c90
namespace f4m_140f75c90 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BowDrawnHandler;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75c90

// @f4 0x140f75ce0
namespace f4m_140f75ce0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BowReleaseHandler;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BowReleaseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75ce0

// @f4 0x140f75d30
namespace f4m_140f75d30 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BowZoomStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75d30

// @f4 0x140f75d80
namespace f4m_140f75d80 {
extern const void* DAT_142d4e380[];

struct BowZoomStopFactoryStorage
{
    const void* vtable;
};

struct HandlerFactoryManagerStorage
{
    void* vtable;
    void* registry;
};

extern HandlerFactoryManagerStorage* FUN_140f66d10();
extern void FUN_140f8c1d0(void* registry, void* name, BowZoomStopFactoryStorage** factory);

// src: RTTI AutoRegisterFactory for BowZoomStopHandler; reasoned registration name.
BowZoomStopFactoryStorage* RegisterBowZoomStopHandlerFactory(
    BowZoomStopFactoryStorage* factory, void* name)
{
    factory->vtable = DAT_142d4e380;
    BowZoomStopFactoryStorage* registeredFactory = factory;
    HandlerFactoryManagerStorage* manager = FUN_140f66d10();
    FUN_140f8c1d0(&manager->registry, name, &registeredFactory);
    return factory;
}
}   // namespace f4m_140f75d80

// @f4 0x140f75dd0
namespace f4m_140f75dd0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75dd0

// @f4 0x140f75e20
namespace f4m_140f75e20 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CameraOverrideStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75e20

// @f4 0x140f75e70
namespace f4m_140f75e70 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CameraShakeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75e70

// @f4 0x140f75ec0
namespace f4m_140f75ec0 {
// Vtable of the factory registrant; its address is taken, not read.
extern char DAT_142d4d5c8[];

extern void* FUN_140f66d10(void* self);
extern void FUN_140f8c1d0(void* registry, void* key, void** owner);

// Installs the vtable, runs the base initializer and registers the instance.
void* FUN_140f75ec0(void* self, void* key) {
    *(void**)self = (void*)DAT_142d4d5c8;
    void* owner = self;
    void* base = FUN_140f66d10(self);
    FUN_140f8c1d0((char*)base + 8, key, &owner);
    return self;
}
}   // namespace f4m_140f75ec0

// @f4 0x140f75f10
namespace f4m_140f75f10 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class ChairFurnitureExitHandler;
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ChairFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75f10

// @f4 0x140f75f60
namespace f4m_140f75f60 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f75f60

// @f4 0x140f75fb0
namespace f4m_140f75fb0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d502b0[];

struct Key140f75fb0 {
    const void* data;
};

struct FactoryManager140f75fb0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager140f75fb0* FUN_140f66d10();
// Register a creator under a key.
void FUN_140f8c1d0(void* factories, const Key140f75fb0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory140f75fb0 {
    const void* const* vftable;

    AutoRegisterFactory140f75fb0* FUN_140f75fb0(const Key140f75fb0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory140f75fb0* AutoRegisterFactory140f75fb0::FUN_140f75fb0(const Key140f75fb0& key)
{
    vftable = DAT_142d502b0;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, key, self);
    return this;
}
}   // namespace f4m_140f75fb0
