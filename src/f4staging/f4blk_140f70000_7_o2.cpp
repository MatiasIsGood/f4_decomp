// src/f4staging/f4blk_140f70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140f77040
namespace f4m_140f77040 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PairedAttackDialogueHandler;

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
AutoRegisterFactory<BSTDerivedCreator<PairedAttackDialogueHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77040

// @f4 0x140f77090
namespace f4m_140f77090 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PairedStopHandler;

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
AutoRegisterFactory<BSTDerivedCreator<PairedStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77090

// @f4 0x140f770e0
namespace f4m_140f770e0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PerformActivationHandler;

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
AutoRegisterFactory<BSTDerivedCreator<PerformActivationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f770e0

// @f4 0x140f77130
namespace f4m_140f77130 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PickNewIdleHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77130

// @f4 0x140f77180
namespace f4m_140f77180 {
// Constructor that registers a Pipboy boot-sequence handler creator with its
// handler factory manager. Names come from the executable's RTTI (vftable
// ??_7?$AutoRegisterFactory@...@6B@ at 0x142d50610).  src: RTTI
extern "C" char DAT_142d50610[];

extern "C" void* FUN_140f66d10(void* self);
extern "C" void FUN_140f8c1d0(void* obj, void* arg, void** selfOut);

void* PipboyBootFactoryAutoRegisterCtor(void* self, void* arg)
{
    *(void**)self = &DAT_142d50610;
    void* local = self;
    void* p = FUN_140f66d10(self);
    FUN_140f8c1d0((void*)((uintptr_t)p + 8), arg, &local);
    return self;
}
}   // namespace f4m_140f77180

// @f4 0x140f771d0
namespace f4m_140f771d0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PitchOverrideEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f771d0

// @f4 0x140f77220
namespace f4m_140f77220 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PitchOverrideStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77220

// @f4 0x140f77270
namespace f4m_140f77270 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PlayerBedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77270

// @f4 0x140f772c0
namespace f4m_140f772c0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PlayerChairEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f772c0

// @f4 0x140f77310
namespace f4m_140f77310 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PlayerFastEquipSoundHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77310

// @f4 0x140f77360
namespace f4m_140f77360 {
struct FUN_140f77360_Registrar {
    void** vtable;
};

struct FUN_140f77360_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_140f77360_Manager* FUN_140f66d10();
void FUN_140f8c1d0(void* factories, const char* name, FUN_140f77360_Registrar** creator);

extern void* DAT_142d4d918[];

// Constructor: sets the vtable and registers this creator with the factory manager under the given name.
FUN_140f77360_Registrar* FUN_140f77360(FUN_140f77360_Registrar* self, const char* name)
{
    FUN_140f77360_Registrar* creator = self;
    self->vtable = DAT_142d4d918;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, &creator);
    return self;
}
}   // namespace f4m_140f77360

// @f4 0x140f773b0
namespace f4m_140f773b0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PlayerSightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f773b0

// @f4 0x140f77400
namespace f4m_140f77400 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class PlayerSneakStateChangeHandler;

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
AutoRegisterFactory<BSTDerivedCreator<PlayerSneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77400

// @f4 0x140f77450
namespace f4m_140f77450 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PlayerTerminalEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77450

// @f4 0x140f774a0
namespace f4m_140f774a0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<RagdollAndGetUpHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f774a0

// @f4 0x140f774f0
namespace f4m_140f774f0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class RagdollStartHandler;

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
AutoRegisterFactory<BSTDerivedCreator<RagdollStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f774f0

// @f4 0x140f77540
namespace f4m_140f77540 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ReadyStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77540

// @f4 0x140f77590
namespace f4m_140f77590 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<RecoilStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77590

// @f4 0x140f775e0
namespace f4m_140f775e0 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler,IHandlerFunctor<Actor,BSFixedString> >,...> // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

extern char DAT_142d500b8[];   // vftable of the temporary AutoRegisterFactory  src: PDB 1.10.155

extern "C" FactoryManager* FUN_140f66d10();                                          // src: PDB 1.10.155 - QInstance
extern "C" void FUN_140f8c1d0(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 - SetAtImpl

// AutoRegisterFactory<BSTDerivedCreator<ReevaluateGraphStateHandler,...>,...>::AutoRegisterFactory // src: PDB 1.10.155
Creator* FUN_140f775e0(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = DAT_142d500b8;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = FUN_140f66d10();
    FUN_140f8c1d0(&instance->factories, arIdentifier, &registeredCreator);

    return thisObj;
}
}   // namespace f4m_140f775e0

// @f4 0x140f77630
namespace f4m_140f77630 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<RelaxedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77630

// @f4 0x140f77680
namespace f4m_140f77680 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ReloadCompleteHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77680

// @f4 0x140f776d0
namespace f4m_140f776d0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<ReloadStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f776d0

// @f4 0x140f77720
namespace f4m_140f77720 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<RemoveRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77720

// @f4 0x140f77770
namespace f4m_140f77770 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<RightHandSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77770

// @f4 0x140f777c0
namespace f4m_140f777c0 {
struct BSFixedString;
struct HandlerRegistry {};
struct HandlerFactoryManager
{
    const void* vtable;
    HandlerRegistry handlers;
};
struct RightHandSpellFireRegistration
{
    const void* vtable;
};

extern const void* const DAT_142d4cf10[];
HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const BSFixedString& name,
                   RightHandSpellFireRegistration* const& creator);

RightHandSpellFireRegistration* FUN_140f777c0(RightHandSpellFireRegistration* registration, const BSFixedString& name)
{
    registration->vtable = DAT_142d4cf10;
    RightHandSpellFireRegistration* creator = registration;
    FUN_140f8c1d0(&FUN_140f66d10()->handlers, name, creator);
    return registration;
}
}   // namespace f4m_140f777c0

// @f4 0x140f77810
namespace f4m_140f77810 {
class Actor;
class BSFixedString;
class SandManKillHandler;

template <class Receiver, class Key>
class IHandlerFunctor;

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    // Hash map from key to factory.
    class FactoryMap
    {
    public:
        void FUN_140f8c1d0(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140f66d10();

    void* vtable;
    FactoryMap factories;
};

// Factory that registers itself with the manager under its key when constructed.
template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        Manager::FUN_140f66d10()->factories.FUN_140f8c1d0(key, this);
    }

    AutoRegisterFactory* FUN_140f77810(const BSFixedString& key);
};

typedef AutoRegisterFactory<
    BSTDerivedCreator<SandManKillHandler, IHandlerFunctor<Actor, BSFixedString> >,
    BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> >
    SandManKillFactory;

// Constructs the factory for the Sandman kill handler and registers it under key.
template <>
SandManKillFactory* SandManKillFactory::FUN_140f77810(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_140f77810

// @f4 0x140f77860
namespace f4m_140f77860 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SightedStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77860

// @f4 0x140f778b0
namespace f4m_140f778b0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SneakStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f778b0

// @f4 0x140f77900
namespace f4m_140f77900 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<StaggeredStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77900

// @f4 0x140f77950
namespace f4m_140f77950 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class StartFloatingHandler;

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
AutoRegisterFactory<BSTDerivedCreator<StartFloatingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77950

// @f4 0x140f779a0
namespace f4m_140f779a0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<StartPCapVoiceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f779a0

// @f4 0x140f779f0
namespace f4m_140f779f0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<StopFloatingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f779f0

// @f4 0x140f77a40
namespace f4m_140f77a40 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<StopMountCameraHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77a40

// @f4 0x140f77a90
namespace f4m_140f77a90 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<SyncDeferDeathHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77a90

// @f4 0x140f77ae0
namespace f4m_140f77ae0 {
class Actor;                  // src: RTTI
class SyncEarlyExitHandler;   // src: RTTI

// Handles one animation event for an actor.  src: RTTI
template <class Target, class Event>
class IHandlerFunctor;

// Creates a Derived as its Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// Keeps the factories of Base by key.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager;

typedef IHandlerFunctor<Actor, BSFixedString> ActorHandler;
typedef BSTCreateFactoryManager<BSFixedString, ActorHandler, 256> HandlerFactoryManager;

// The manager's factories by name; only its place in the manager is used here.
struct HandlerFactoryMap {
    void* table;
};

struct HandlerFactoryManagerData {
    void* vtable;
    HandlerFactoryMap factories;
};

// What the manager stores: something that creates an actor's handler.
class IHandlerFactory {
public:
    virtual ActorHandler* Create() = 0;
};

HandlerFactoryManagerData* FUN_140f66d10();  // the handler factory manager singleton
void FUN_140f8c1d0(HandlerFactoryMap* factories, const BSFixedString& name, IHandlerFactory* const& factory);  // adds a factory

// A factory that registers itself under its name with the manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public IHandlerFactory {
public:
    AutoRegisterFactory(const BSFixedString& name);
    virtual ActorHandler* Create();
};

template <class Creator, class Manager>
AutoRegisterFactory<Creator, Manager>::AutoRegisterFactory(const BSFixedString& name)
{
    FUN_140f8c1d0(&FUN_140f66d10()->factories, name, this);
}

template AutoRegisterFactory<BSTDerivedCreator<SyncEarlyExitHandler, ActorHandler>, HandlerFactoryManager>::AutoRegisterFactory(
    const BSFixedString& name);
}   // namespace f4m_140f77ae0

// @f4 0x140f77b30
namespace f4m_140f77b30 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<UncullBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77b30

// @f4 0x140f77b80
namespace f4m_140f77b80 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class UncullFurnitureBoneHandler;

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
AutoRegisterFactory<BSTDerivedCreator<UncullFurnitureBoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77b80

// @f4 0x140f77bd0
namespace f4m_140f77bd0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<UncullWeaponsHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77bd0

// @f4 0x140f77c20
namespace f4m_140f77c20 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<UpdateSightedHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77c20

// @f4 0x140f77c70
namespace f4m_140f77c70 {
struct BSFixedString;
struct HandlerRegistry {};
struct HandlerFactoryManager
{
    const void* vtable;
    HandlerRegistry handlers;
};
struct StealthBoyRegistration
{
    const void* vtable;
};

extern const void* const DAT_142d50800[];
HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const BSFixedString& name,
                   StealthBoyRegistration* const& creator);

StealthBoyRegistration* FUN_140f77c70(StealthBoyRegistration* registration, const BSFixedString& name)
{
    registration->vtable = DAT_142d50800;
    StealthBoyRegistration* creator = registration;
    FUN_140f8c1d0(&FUN_140f66d10()->handlers, name, creator);
    return registration;
}
}   // namespace f4m_140f77c70

// @f4 0x140f77cc0
namespace f4m_140f77cc0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<UseStimpakHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77cc0

// @f4 0x140f77d10
namespace f4m_140f77d10 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<VoiceSpellCastHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77d10

// @f4 0x140f77d60
namespace f4m_140f77d60 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<VoiceSpellFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77d60

// @f4 0x140f77db0
namespace f4m_140f77db0 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<WeaponAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77db0

// @f4 0x140f77e00
namespace f4m_140f77e00 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<WeaponBeginDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77e00

// @f4 0x140f77e50
namespace f4m_140f77e50 {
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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<WeaponBeginSheatheHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77e50

// @f4 0x140f77ea0
namespace f4m_140f77ea0 {
// Virtual table of the auto-registered handler factory for WeaponDetachHandler.
extern uint8_t DAT_142d50b50[];

uint8_t* FUN_140f66d10(uint8_t* object);
void FUN_140f8c1d0(uint8_t* subobject, uint8_t* arg, uint8_t** owner);

// Installs the factory's vtable, runs the base setup, then registers the object through its subobject at offset 8.
uint8_t* FUN_140f77ea0(uint8_t* self, uint8_t* arg) {
    *reinterpret_cast<void**>(self) = DAT_142d50b50;
    uint8_t* owner = self;
    uint8_t* base = FUN_140f66d10(self);
    FUN_140f8c1d0(base + 8, arg, &owner);
    return self;
}
}   // namespace f4m_140f77ea0

// @f4 0x140f77ef0
namespace f4m_140f77ef0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d4d278[];

struct Key140f77ef0 {
    const void* data;
};

struct FactoryManager140f77ef0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager140f77ef0* FUN_140f66d10();
// Register a creator under a key.
void FUN_140f8c1d0(void* factories, const Key140f77ef0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory140f77ef0 {
    const void* const* vftable;

    AutoRegisterFactory140f77ef0* FUN_140f77ef0(const Key140f77ef0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory140f77ef0* AutoRegisterFactory140f77ef0::FUN_140f77ef0(const Key140f77ef0& key)
{
    vftable = DAT_142d4d278;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, key, self);
    return this;
}
}   // namespace f4m_140f77ef0

// @f4 0x140f77f40
namespace f4m_140f77f40 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponFireHandler;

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
AutoRegisterFactory<BSTDerivedCreator<WeaponFireHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77f40

// @f4 0x140f77f90
namespace f4m_140f77f90 {
struct FUN_140f77f90_Registrar {
    void** vtable;
};

struct FUN_140f77f90_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_140f77f90_Manager* FUN_140f66d10();
void FUN_140f8c1d0(void* factories, const char* name, FUN_140f77f90_Registrar** creator);

extern void* DAT_142d4d2f0[];

// Constructor: sets the vtable and registers this creator with the factory manager under the given name.
FUN_140f77f90_Registrar* FUN_140f77f90(FUN_140f77f90_Registrar* self, const char* name)
{
    FUN_140f77f90_Registrar* creator = self;
    self->vtable = DAT_142d4d2f0;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, &creator);
    return self;
}
}   // namespace f4m_140f77f90

// @f4 0x140f77fe0
namespace f4m_140f77fe0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;
class WeaponSwingHandler;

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
AutoRegisterFactory<BSTDerivedCreator<WeaponSwingHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
    FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
}
}   // namespace f4m_140f77fe0
