// src/f4staging/f4blk_140f70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f74020
namespace f4m_140f74020 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class KillMoveStartHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<KillMoveStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<KillMoveStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74020

// @f4 0x140f74070
namespace f4m_140f74070 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class KnockdownHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<KnockdownHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<KnockdownHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74070

// @f4 0x140f740c0
namespace f4m_140f740c0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class KnockdownTargetHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<KnockdownTargetHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<KnockdownTargetHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f740c0

// @f4 0x140f74110
namespace f4m_140f74110 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class LeftHandSpellCastHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<LeftHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74110

// @f4 0x140f74160
namespace f4m_140f74160 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class LeftHandSpellFireHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<LeftHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<LeftHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74160

// @f4 0x140f741b0
namespace f4m_140f741b0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class LoopingActivateHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<LoopingActivateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<LoopingActivateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f741b0

// @f4 0x140f74200
namespace f4m_140f74200 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class MotionDrivenHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MotionDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MotionDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74200

// @f4 0x140f74250
namespace f4m_140f74250 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class MountDismountEndHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MountDismountEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MountDismountEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74250

// @f4 0x140f742a0
namespace f4m_140f742a0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class NPCAttachHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<NPCAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<NPCAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<NPCAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f742a0

// @f4 0x140f742f0
namespace f4m_140f742f0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class NPCDetachHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<NPCDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<NPCDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f742f0

// @f4 0x140f74340
namespace f4m_140f74340 {
class BSFixedString;
class Actor;
template <class Receiver, class Event>
class IHandlerFunctor;
typedef IHandlerFunctor<Actor, BSFixedString> Handler;
class PairedAttackDialogueHandler;

template <class Product, class Base>
struct BSTDerivedCreator {};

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

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140f66d10()->factories.FUN_140f8c1d0(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, Handler>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, Handler>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_140f74340(const BSFixedString& key);
};

typedef AutoRegisterCreator<PairedAttackDialogueHandler,
    BSTCreateFactoryManager<BSFixedString, Handler, 256> > PairedAttackDialogueCreator;

template <>
PairedAttackDialogueCreator* PairedAttackDialogueCreator::FUN_140f74340(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_140f74340

// @f4 0x140f74390
namespace f4m_140f74390 {
class Actor;
class BSFixedString;
class PairedStopHandler;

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

    AutoRegisterCreator* FUN_140f74390(const BSFixedString& key);
};

typedef AutoRegisterCreator<PairedStopHandler, BSTCreateFactoryManager<BSFixedString, ActorHandler, 256> >
    PairedStopCreator;

template <>
PairedStopCreator* PairedStopCreator::FUN_140f74390(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_140f74390

// @f4 0x140f743e0
namespace f4m_140f743e0 {
class Actor;
class BSFixedString;
class PerformActivationHandler;

// src: RTTI
template <class Owner, class Key>
class IHandlerFunctor;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The name-to-creator map; its layout is not known yet.
struct CreatorMap_140f743e0
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_140f743e0 creators; // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> HandlerFactory_140f743e0;

HandlerFactory_140f743e0* FUN_140f66d10(); // the handler factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given name.
    AutoRegisterFactory(const BSFixedString& name)
    {
        AutoRegisterFactory* self = this;
        FUN_140f8c1d0(&FUN_140f66d10()->creators, name, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString> >, HandlerFactory_140f743e0>
    HandlerRegisterFactory_140f743e0;

void FUN_140f8c1d0(CreatorMap_140f743e0* creators, const BSFixedString& name, HandlerRegisterFactory_140f743e0** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public HandlerRegisterFactory_140f743e0
{
public:
    AutoRegisterCreator(const BSFixedString& name);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the PerformActivation handler creator.
template <>
AutoRegisterCreator<PerformActivationHandler, HandlerFactory_140f743e0>::AutoRegisterCreator(const BSFixedString& name) :
    HandlerRegisterFactory_140f743e0(name)
{
}
}   // namespace f4m_140f743e0

// @f4 0x140f74430
namespace f4m_140f74430 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PickNewIdleHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PickNewIdleHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74430

// @f4 0x140f74480
namespace f4m_140f74480 {
// AutoRegisterCreator<PipboyBootSequenceHandler, ...>'s constructor: the AutoRegisterFactory base registers the
// object under its key in the factory manager's creator map, then the derived vtable is installed.
// src: RTTI (??_7?$AutoRegisterCreator@VPipboyBootSequenceHandler@@V?$BSTCreateFactoryManager@VBSFixedString@@V?$IHandlerFunctor@VActor@@VBSFixedString@@@@$0BAA@@@@@6B@)

class Actor;
class BSFixedString;
class PipboyBootSequenceHandler;

template <class Owner, class Key>
class IHandlerFunctor;

template <class Key, class Product, unsigned int Size>
class BSTCreateFactoryManager;

template <class T, class Base>
struct BSTDerivedCreator;

void* FUN_140f66d10();   // the factory manager singleton
void FUN_140f8c1d0(void* map, const BSFixedString& key, const void* const& creator);   // map insert

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const BSFixedString& key)
    {
        FUN_140f8c1d0(static_cast<char*>(FUN_140f66d10()) + 8, key, this);
    }
    virtual ~AutoRegisterFactory();
    virtual void* Create();
};

template <class T, class Manager>
struct AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<T, IHandlerFunctor<Actor, BSFixedString> >, Manager> {
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<T, IHandlerFunctor<Actor, BSFixedString> >, Manager>(key)
    {
    }
    virtual ~AutoRegisterCreator();
};

template AutoRegisterCreator<PipboyBootSequenceHandler,
                             BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> >::
    AutoRegisterCreator(const BSFixedString& key);
}   // namespace f4m_140f74480

// @f4 0x140f744d0
namespace f4m_140f744d0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PitchOverrideEndHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PitchOverrideEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f744d0

// @f4 0x140f74520
namespace f4m_140f74520 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PitchOverrideStartHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PitchOverrideStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74520

// @f4 0x140f74570
namespace f4m_140f74570 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerBedEnterHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerBedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74570

// @f4 0x140f745c0
namespace f4m_140f745c0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerChairEnterHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerChairEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f745c0

// @f4 0x140f74610
namespace f4m_140f74610 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerFastEquipSoundHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerFastEquipSoundHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74610

// @f4 0x140f74660
namespace f4m_140f74660 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerFurnitureExitHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74660

// @f4 0x140f746b0
namespace f4m_140f746b0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerSightedStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerSightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f746b0

// @f4 0x140f74700
namespace f4m_140f74700 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<PlayerSneakStateChangeHandler,BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256> > // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// Vftables of the temporary AutoRegisterFactory and the final AutoRegisterCreator. // src: PDB 1.10.155
extern char DAT_142d4ffc0[];
extern char DAT_142d4ffe0[];

extern "C" FactoryManager* FUN_140f66d10();                                          // src: PDB 1.10.155 - QInstance
extern "C" void FUN_140f8c1d0(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterCreator<PlayerSneakStateChangeHandler,...>::AutoRegisterCreator // src: PDB 1.10.155
Creator* FUN_140f74700(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = &DAT_142d4ffc0;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = FUN_140f66d10();
    FUN_140f8c1d0(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &DAT_142d4ffe0;
    return thisObj;
}
}   // namespace f4m_140f74700

// @f4 0x140f74750
namespace f4m_140f74750 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerTerminalEnterHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PlayerTerminalEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74750

// @f4 0x140f747a0
namespace f4m_140f747a0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RagdollAndGetUpHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RagdollAndGetUpHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f747a0

// @f4 0x140f747f0
namespace f4m_140f747f0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4eb88[];
extern const void* const DAT_142d4eba8[];

struct FixedString140f747f0 {
    const char* data;
};

struct FactoryManager140f747f0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f747f0* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f747f0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f747f0 {
    const void* const* vftable;

    AutoRegisterCreator140f747f0* FUN_140f747f0(const FixedString140f747f0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f747f0* AutoRegisterCreator140f747f0::FUN_140f747f0(const FixedString140f747f0& name)
{
    vftable = DAT_142d4eb88;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4eba8;
    return this;
}
}   // namespace f4m_140f747f0

// @f4 0x140f74840
namespace f4m_140f74840 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class ReadyStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ReadyStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74840

// @f4 0x140f74890
namespace f4m_140f74890 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RecoilStopHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RecoilStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74890

// @f4 0x140f748e0
namespace f4m_140f748e0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class ReevaluateGraphStateHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ReevaluateGraphStateHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f748e0

// @f4 0x140f74930
namespace f4m_140f74930 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RelaxedStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RelaxedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74930

// @f4 0x140f74980
namespace f4m_140f74980 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class ReloadCompleteHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ReloadCompleteHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74980

// @f4 0x140f749d0
namespace f4m_140f749d0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class ReloadStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ReloadStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f749d0

// @f4 0x140f74a20
namespace f4m_140f74a20 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RemoveRagdollHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RemoveRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RemoveRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74a20

// @f4 0x140f74a70
namespace f4m_140f74a70 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RightHandSpellCastHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RightHandSpellCastHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74a70

// @f4 0x140f74ac0
namespace f4m_140f74ac0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RightHandSpellFireHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<RightHandSpellFireHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<RightHandSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74ac0

// @f4 0x140f74b10
namespace f4m_140f74b10 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class SandManKillHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SandManKillHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74b10

// @f4 0x140f74b60
namespace f4m_140f74b60 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class SightedStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SightedStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74b60

// @f4 0x140f74bb0
namespace f4m_140f74bb0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class SneakStateChangeHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SneakStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74bb0

// @f4 0x140f74c00
namespace f4m_140f74c00 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class StaggeredStopHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<StaggeredStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74c00

// @f4 0x140f74c50
namespace f4m_140f74c50 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4efd8[];
extern const void* const DAT_142d4eff8[];

struct FixedString140f74c50 {
    const char* data;
};

struct FactoryManager140f74c50 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f74c50* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f74c50& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f74c50 {
    const void* const* vftable;

    AutoRegisterCreator140f74c50* FUN_140f74c50(const FixedString140f74c50& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f74c50* AutoRegisterCreator140f74c50::FUN_140f74c50(const FixedString140f74c50& name)
{
    vftable = DAT_142d4efd8;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4eff8;
    return this;
}
}   // namespace f4m_140f74c50

// @f4 0x140f74ca0
namespace f4m_140f74ca0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class StartPCapVoiceHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<StartPCapVoiceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74ca0

// @f4 0x140f74cf0
namespace f4m_140f74cf0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class StopFloatingHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<StopFloatingHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74cf0

// @f4 0x140f74d40
namespace f4m_140f74d40 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class StopMountCameraHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<StopMountCameraHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74d40

// @f4 0x140f74d90
namespace f4m_140f74d90 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class SyncDeferDeathHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SyncDeferDeathHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74d90

// @f4 0x140f74de0
namespace f4m_140f74de0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class SyncEarlyExitHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<SyncEarlyExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SyncEarlyExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SyncEarlyExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74de0

// @f4 0x140f74e30
namespace f4m_140f74e30 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UncullBoneHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<UncullBoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74e30

// @f4 0x140f74e80
namespace f4m_140f74e80 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d50230[];
extern const void* const DAT_142d50250[];

struct FixedString140f74e80 {
    const char* data;
};

struct FactoryManager140f74e80 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f74e80* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f74e80& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f74e80 {
    const void* const* vftable;

    AutoRegisterCreator140f74e80* FUN_140f74e80(const FixedString140f74e80& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f74e80* AutoRegisterCreator140f74e80::FUN_140f74e80(const FixedString140f74e80& name)
{
    vftable = DAT_142d50230;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d50250;
    return this;
}
}   // namespace f4m_140f74e80

// @f4 0x140f74ed0
namespace f4m_140f74ed0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UncullWeaponsHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<UncullWeaponsHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74ed0

// @f4 0x140f74f20
namespace f4m_140f74f20 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UpdateSightedHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<UpdateSightedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<UpdateSightedHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74f20

// @f4 0x140f74f70
namespace f4m_140f74f70 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UseStealthBoyHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<UseStealthBoyHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<UseStealthBoyHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74f70

// @f4 0x140f74fc0
namespace f4m_140f74fc0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UseStimpakHandler;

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
class AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString > > {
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
class AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<UseStimpakHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f74fc0
