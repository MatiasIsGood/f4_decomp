// src/f4staging/f4blk_141050000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x141051030
namespace f4m_141051030 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c948;
extern char DAT_142d5c988;
extern unsigned int DAT_145ad7818;
extern unsigned int DAT_145ad781c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141051030(Registrant* object)
{
    if ((DAT_145ad781c & 1) == 0) {
        DAT_145ad781c |= 1;
        DAT_145ad7818 = FUN_14108a550("CombatInventoryItemGrenade");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7818;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c948;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5c988;
    return object;
}
}   // namespace f4m_141051030

// @f4 0x141051120
namespace f4m_141051120 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c848;
extern char DAT_142d5c888;
extern unsigned int DAT_145ad7800;
extern unsigned int DAT_145ad7804;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141051120(Registrant* object)
{
    if ((DAT_145ad7804 & 1) == 0) {
        DAT_145ad7804 |= 1;
        DAT_145ad7800 = FUN_14108a550("CombatInventoryItemMelee");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7800;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c848;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5c888;
    return object;
}
}   // namespace f4m_141051120

// @f4 0x141051210
namespace f4m_141051210 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5cac8;
extern char DAT_142d5cb08;
extern unsigned int DAT_145ad7828;
extern unsigned int DAT_145ad782c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141051210(Registrant* object)
{
    if ((DAT_145ad782c & 1) == 0) {
        DAT_145ad782c |= 1;
        DAT_145ad7828 = FUN_14108a550("CombatInventoryItemOneHandedBlock");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7828;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5cac8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5cb08;
    return object;
}
}   // namespace f4m_141051210

// @f4 0x141051300
namespace f4m_141051300 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c8c8;
extern char DAT_142d5c908;
extern unsigned int DAT_145ad7808;
extern unsigned int DAT_145ad780c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141051300(Registrant* object)
{
    if ((DAT_145ad780c & 1) == 0) {
        DAT_145ad780c |= 1;
        DAT_145ad7808 = FUN_14108a550("CombatInventoryItemRanged");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7808;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c8c8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5c908;
    return object;
}
}   // namespace f4m_141051300

// @f4 0x1410513f0
namespace f4m_1410513f0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5ca48;
extern char DAT_142d5ca88;
extern unsigned int DAT_145ad7820;
extern unsigned int DAT_145ad7824;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410513f0(Registrant* object)
{
    if ((DAT_145ad7824 & 1) == 0) {
        DAT_145ad7824 |= 1;
        DAT_145ad7820 = FUN_14108a550("CombatInventoryItemShield");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7820;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5ca48;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ca88;
    return object;
}
}   // namespace f4m_1410513f0

// @f4 0x1410514e0
namespace f4m_1410514e0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c9c8;
extern char DAT_142d5ca08;
extern unsigned int DAT_145ad7810;
extern unsigned int DAT_145ad7814;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410514e0(Registrant* object)
{
    if ((DAT_145ad7814 & 1) == 0) {
        DAT_145ad7814 |= 1;
        DAT_145ad7810 = FUN_14108a550("CombatInventoryItemThrown");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7810;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c9c8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ca08;
    return object;
}
}   // namespace f4m_1410514e0

// @f4 0x1410515d0
namespace f4m_1410515d0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5cb48;
extern char DAT_142d5cb88;
extern unsigned int DAT_145ad7830;
extern unsigned int DAT_145ad7834;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410515d0(Registrant* object)
{
    if ((DAT_145ad7834 & 1) == 0) {
        DAT_145ad7834 |= 1;
        DAT_145ad7830 = FUN_14108a550("CombatInventoryItemTorch");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7830;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5cb48;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5cb88;
    return object;
}
}   // namespace f4m_1410515d0

// @f4 0x1410516c0
namespace f4m_1410516c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410516c0

// @f4 0x141051710
namespace f4m_141051710 {
class CombatObjectBase;
class CombatInventoryItemMelee;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap_141051710
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_141051710 creators; // 0x08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatFactory_141051710;

CombatFactory_141051710* FUN_140879650();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given id.
    AutoRegisterFactory(const uint32_t& id)
    {
        AutoRegisterFactory* self = this;
        FUN_14087d810(&FUN_140879650()->creators, id, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, CombatFactory_141051710> MeleeRegisterFactory_141051710;

void FUN_14087d810(CreatorMap_141051710* creators, const uint32_t& id, MeleeRegisterFactory_141051710** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public MeleeRegisterFactory_141051710
{
public:
    AutoRegisterCreator(const uint32_t& id);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the melee item creator.
template <>
AutoRegisterCreator<CombatInventoryItemMelee, CombatFactory_141051710>::AutoRegisterCreator(const uint32_t& id) :
    MeleeRegisterFactory_141051710(id)
{
}
}   // namespace f4m_141051710

// @f4 0x141051760
namespace f4m_141051760 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141051760

// @f4 0x1410517b0
namespace f4m_1410517b0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d5c8c8[];
extern const void* const DAT_142d5c8e8[];

struct FixedString1410517b0 {
    const char* data;
};

struct FactoryManager1410517b0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410517b0* FUN_140879650();
// Register a creator under a name.
void FUN_14087d810(void* factories, const FixedString1410517b0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410517b0 {
    const void* const* vftable;

    AutoRegisterCreator1410517b0* FUN_1410517b0(const FixedString1410517b0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410517b0* AutoRegisterCreator1410517b0::FUN_1410517b0(const FixedString1410517b0& name)
{
    vftable = DAT_142d5c8c8;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, name, self);
    vftable = DAT_142d5c8e8;
    return this;
}
}   // namespace f4m_1410517b0

// @f4 0x141051800
namespace f4m_141051800 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141051800

// @f4 0x141051850
namespace f4m_141051850 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, ...> and
// AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d5c9c8;
extern const void* const DAT_142d5c9e8;

void* FUN_140879650();
void FUN_14087d810(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<...>> (constructor): registers
// the creator under its key with the combat object factory manager.
const void** AutoRegisterCreator_CombatInventoryItemThrown(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142d5c9c8;
    const void* self = creator;
    FUN_14087d810(static_cast<char*>(FUN_140879650()) + 8, key, &self);
    *creator = &DAT_142d5c9e8;
    return creator;
}
}   // namespace f4m_141051850

// @f4 0x1410518a0
namespace f4m_1410518a0 {
class CombatObjectBase;
class CombatInventoryItemTorch;

template <class Product, class Base>
struct BSTDerivedCreator;

template <class Key, class Product, int Capacity>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_14087d810(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140879650();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_140879650()->factories.FUN_14087d810(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* FUN_1410518a0(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatInventoryItemTorch,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > TorchCreator;

template <>
TorchCreator* TorchCreator::FUN_1410518a0(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1410518a0

// @f4 0x1410518f0
namespace f4m_1410518f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410518f0

// @f4 0x141051940
namespace f4m_141051940 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMelee;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141051940

// @f4 0x141051990
namespace f4m_141051990 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141051990

// @f4 0x1410519e0
namespace f4m_1410519e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemRanged;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410519e0

// @f4 0x141051a30
namespace f4m_141051a30 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141051a30

// @f4 0x141051a80
namespace f4m_141051a80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemThrown;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141051a80

// @f4 0x141051ad0
namespace f4m_141051ad0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemTorch;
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
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_141051ad0

// @f4 0x141051bf0
namespace f4m_141051bf0 {
uint64_t FUN_1402f7b50(uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4cc38[];
extern volatile long DAT_145c08e70;
extern unsigned char DAT_142d5c048[];

uint64_t FUN_141051bf0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142d5c048);
    FUN_1402f7b50((arg1 + 16), 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace f4m_141051bf0

// @f4 0x141051c50
namespace f4m_141051c50 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};

struct Source
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void FUN_14104da80(Object* apThis, Source* apOther);
extern void* DAT_142d5c0f8[];

Object* FUN_141051c50(Object* apThis, Source* apOther)
{
	FUN_14104da80(apThis, apOther);
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141051c50

// @f4 0x141051c90
namespace f4m_141051c90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c0f8[];
void FUN_1402f7bf0(void*, void*, void*);

void* FUN_141051c90(Object* apArg1, void* apArg2, void* apArg3, float apArg4)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d5c048;
    FUN_1402f7bf0(&apArg1->m10, apArg2, apArg3);
    apArg1->m20 = apArg4;
    (&apArg1->m24)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m0)[0] = DAT_142d5c0f8;
    apArg1->m38 = apArg3;
    return apArg1;
}
}   // namespace f4m_141051c90

// @f4 0x141051d10
namespace f4m_141051d10 {
// Object instance counter shared by the engine's reference-counted objects.
extern "C" volatile long DAT_145c08e70;

// Constructs the reference-holding subobject embedded at +0x10.
extern "C" void FUN_1402f7b50(void* self, void* first, void* second);

// Reference-counted root of the hierarchy.  // src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    virtual void Release();
    uint32_t refCount;      // +0x08
    NiRefObject();
};
inline NiRefObject::NiRefObject() : refCount(0)
{
    _InterlockedIncrement(&DAT_145c08e70);
}

// Two-pointer reference holder whose construction is delegated to a helper.
struct RefHolder {
    void* obj;              // +0x00
    void* other;            // +0x08
    RefHolder();
};
inline RefHolder::RefHolder()
{
    FUN_1402f7b50(this, 0, 0);
}

// Base inventory item.  // src: RTTI (??_7CombatInventoryItem@@6B@)
struct CombatInventoryItem : NiRefObject {
    virtual void Reset();
    RefHolder holder;       // +0x10
    CombatInventoryItem();
};
inline CombatInventoryItem::CombatInventoryItem() {}

// Plain-data tail of the composite item, laid out at +0x20.
struct ExtraFields {
    uint32_t reserved20;    // +0x20 (unused)
    uint32_t count;         // +0x24
    void* target;           // +0x28
    ExtraFields();
};
inline ExtraFields::ExtraFields() : count(0), target(nullptr) {}

// Composite inventory item.  // src: RTTI (??_7CombatInventoryItemComposite@@6B@)
struct CombatInventoryItemComposite : CombatInventoryItem, ExtraFields {
    virtual void Rebuild();
    uint32_t flags;         // +0x30
    CombatInventoryItemComposite();
};

CombatInventoryItemComposite::CombatInventoryItemComposite() : flags(0) {}
}   // namespace f4m_141051d10

// @f4 0x141051d70
namespace f4m_141051d70 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c418[];
void FUN_14104da80();

Object* FUN_141051d70(Object* apThis, Arg1* apArg1)
{
	FUN_14104da80();
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c278;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->pVtable = DAT_142d5c418;
	return apThis;
}
}   // namespace f4m_141051d70

// @f4 0x141051dd0
namespace f4m_141051dd0 {
// Live NiRefObject count.
extern long DAT_145c08e70;

class TESForm;
class TBO_InstanceData;

// A form plus its instance data; the instance data is reference counted.
struct ObjectInstance
{
    ObjectInstance(TESForm* form, TBO_InstanceData* data) { FUN_1402f7b50(form, data); }
    void FUN_1402f7b50(TESForm* form, TBO_InstanceData* data);

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatFormObject;
class CombatObjectSaveLoadManager;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;

// src: RTTI
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
public:
    CombatFormObject() {}
};

// src: RTTI
class CombatInventoryItem : public CombatFormObject
{
public:
    CombatInventoryItem() : instance(0, 0), unk24(0), unk28(0)
    {
        uint32_t* slot = &unk30;
        *slot = 0;
    }

    ObjectInstance instance;    // 10
    uint32_t unk20;             // 20
    uint32_t unk24;             // 24
    void* unk28;                // 28
    uint32_t unk30;             // 30
    uint32_t unk34;             // 34
    uint64_t unk38;             // 38
};

struct ZeroPointer
{
    ZeroPointer() : value(0) {}
    void* value;
};

// src: RTTI
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    CombatInventoryItemComposite() {}

    ZeroPointer unk40;          // 40
    uint64_t unk48;             // 48
};

// src: RTTI
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged() {}
};

// src: RTTI
class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown() {}
};

// src: RTTI
class CombatInventoryItemGrenade : public CombatInventoryItemThrown
{
public:
    CombatInventoryItemGrenade();
};

// src: RTTI (constructor of CombatInventoryItemGrenade)
CombatInventoryItemGrenade::CombatInventoryItemGrenade()
{
}
}   // namespace f4m_141051dd0

// @f4 0x141051e40
namespace f4m_141051e40 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void FUN_14104da80(Object* apThis, Source* apOther);
extern void* DAT_142d5c1a8[];

Object* FUN_141051e40(Object* apThis, Source* apOther)
{
	FUN_14104da80(apThis, apOther);
	apThis->pVtable = DAT_142d5c1a8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141051e40

// @f4 0x141051e80
namespace f4m_141051e80 {
// CombatInventoryItemMelee default constructor (src: RTTI)

extern long DAT_145c08e70;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* FUN_1402f7b50(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { FUN_1402f7b50(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    CombatInventoryItemMelee();
    virtual ~CombatInventoryItemMelee();
};

CombatInventoryItemMelee::CombatInventoryItemMelee()
{
}
}   // namespace f4m_141051e80

// @f4 0x141051ee0
namespace f4m_141051ee0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

extern void* DAT_142d5c4e8[];
extern void* DAT_142d5c5b8[];
void FUN_14104da80();

Object* FUN_141051ee0(Object* apThis, Arg1* apArg1)
{
	FUN_14104da80();
	apThis->pVtable = DAT_142d5c4e8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c5b8;
	return apThis;
}
}   // namespace f4m_141051ee0

// @f4 0x141051f20
namespace f4m_141051f20 {
// CombatInventoryItemOneHandedBlock default constructor (src: RTTI)

extern long DAT_145c08e70;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* FUN_1402f7b50(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141051f20
{
    CombatItemOwner_141051f20() { FUN_1402f7b50(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141051f20
{
    CombatItemTarget_141051f20() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141051f20 itemOwner;  // 10
    CombatItemTarget_141051f20 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock();
    virtual ~CombatInventoryItemOneHandedBlock();
};

CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock()
{
}
}   // namespace f4m_141051f20

// @f4 0x141051f80
namespace f4m_141051f80 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
void FUN_14104da80();

Object* FUN_141051f80(Object* apThis, Arg1* apArg1)
{
	FUN_14104da80();
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c278;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_141051f80

// @f4 0x141051fd0
namespace f4m_141051fd0 {
extern "C" uint8_t DAT_142c4cc38[];
extern "C" uint8_t DAT_142d5c048[];
extern "C" uint8_t DAT_142d5c278[];
extern "C" volatile long DAT_145c08e70;
extern "C" void FUN_1402f7b50(void* self, uint32_t a, uint32_t b);

struct Cls_141051fd0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x14];
    uint32_t unk24;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" Cls_141051fd0* FUN_141051fd0(Cls_141051fd0* self)
{
    self->vtable = DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    self->vtable = DAT_142d5c048;
    FUN_1402f7b50(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = nullptr;
    self->unk30 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&self->vtable)[0] = DAT_142d5c278;
    self->unk40 = nullptr;
    return self;
}
}   // namespace f4m_141051fd0
