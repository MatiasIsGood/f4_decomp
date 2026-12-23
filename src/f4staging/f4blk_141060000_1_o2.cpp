// src/f4staging/f4blk_141060000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410610c0
namespace f4m_1410610c0 {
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

extern char DAT_142d5f2e8;
extern char DAT_142d5f328;
extern unsigned int DAT_145ad80f0;
extern unsigned int DAT_145ad80f4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410610c0(Registrant* object)
{
    if ((DAT_145ad80f4 & 1) == 0) {
        DAT_145ad80f4 |= 1;
        DAT_145ad80f0 = FUN_14108a550("CombatMagicCasterInvisibility");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80f0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5f2e8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f328;
    return object;
}
}   // namespace f4m_1410610c0

// @f4 0x1410611b0
namespace f4m_1410611b0 {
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

extern char DAT_142d5efc8;
extern char DAT_142d5f008;
extern unsigned int DAT_145ad80e8;
extern unsigned int DAT_145ad80ec;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410611b0(Registrant* object)
{
    if ((DAT_145ad80ec & 1) == 0) {
        DAT_145ad80ec |= 1;
        DAT_145ad80e8 = FUN_14108a550("CombatMagicCasterLight");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80e8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5efc8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f008;
    return object;
}
}   // namespace f4m_1410611b0

// @f4 0x1410612a0
namespace f4m_1410612a0 {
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

extern char DAT_142d5d9e8;
extern char DAT_142d5da28;
extern unsigned int DAT_145ad80b0;
extern unsigned int DAT_145ad80b4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410612a0(Registrant* object)
{
    if ((DAT_145ad80b4 & 1) == 0) {
        DAT_145ad80b4 |= 1;
        DAT_145ad80b0 = FUN_14108a550("CombatMagicCasterOffensive");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80b0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5d9e8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5da28;
    return object;
}
}   // namespace f4m_1410612a0

// @f4 0x141061390
namespace f4m_141061390 {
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

extern char DAT_142d605a8;
extern char DAT_142d605e8;
extern unsigned int DAT_145ad8120;
extern unsigned int DAT_145ad8124;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061390(Registrant* object)
{
    if ((DAT_145ad8124 & 1) == 0) {
        DAT_145ad8124 |= 1;
        DAT_145ad8120 = FUN_14108a550("CombatMagicCasterParalyze");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8120;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d605a8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d605e8;
    return object;
}
}   // namespace f4m_141061390

// @f4 0x141061480
namespace f4m_141061480 {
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

extern char DAT_142d60288;
extern char DAT_142d602c8;
extern unsigned int DAT_145ad8118;
extern unsigned int DAT_145ad811c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061480(Registrant* object)
{
    if ((DAT_145ad811c & 1) == 0) {
        DAT_145ad811c |= 1;
        DAT_145ad8118 = FUN_14108a550("CombatMagicCasterReanimate");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8118;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d60288;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d602c8;
    return object;
}
}   // namespace f4m_141061480

// @f4 0x141061570
namespace f4m_141061570 {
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

extern char DAT_142d5e028;
extern char DAT_142d5e068;
extern unsigned int DAT_145ad80c0;
extern unsigned int DAT_145ad80c4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061570(Registrant* object)
{
    if ((DAT_145ad80c4 & 1) == 0) {
        DAT_145ad80c4 |= 1;
        DAT_145ad80c0 = FUN_14108a550("CombatMagicCasterRestore");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80c0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5e028;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e068;
    return object;
}
}   // namespace f4m_141061570

// @f4 0x141061660
namespace f4m_141061660 {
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

extern char DAT_142d608c8;
extern char DAT_142d60908;
extern unsigned int DAT_145ad8128;
extern unsigned int DAT_145ad812c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061660(Registrant* object)
{
    if ((DAT_145ad812c & 1) == 0) {
        DAT_145ad812c |= 1;
        DAT_145ad8128 = FUN_14108a550("CombatMagicCasterScript");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8128;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d608c8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d60908;
    return object;
}
}   // namespace f4m_141061660

// @f4 0x141061750
namespace f4m_141061750 {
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

extern char DAT_142d5e668;
extern char DAT_142d5e6a8;
extern unsigned int DAT_145ad80d0;
extern unsigned int DAT_145ad80d4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061750(Registrant* object)
{
    if ((DAT_145ad80d4 & 1) == 0) {
        DAT_145ad80d4 |= 1;
        DAT_145ad80d0 = FUN_14108a550("CombatMagicCasterStagger");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80d0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5e668;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e6a8;
    return object;
}
}   // namespace f4m_141061750

// @f4 0x141061840
namespace f4m_141061840 {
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

extern char DAT_142d5e348;
extern char DAT_142d5e388;
extern unsigned int DAT_145ad80c8;
extern unsigned int DAT_145ad80cc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061840(Registrant* object)
{
    if ((DAT_145ad80cc & 1) == 0) {
        DAT_145ad80cc |= 1;
        DAT_145ad80c8 = FUN_14108a550("CombatMagicCasterSummon");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80c8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5e348;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e388;
    return object;
}
}   // namespace f4m_141061840

// @f4 0x141061930
namespace f4m_141061930 {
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

extern char DAT_142d5ff68;
extern char DAT_142d5ffa8;
extern unsigned int DAT_145ad8110;
extern unsigned int DAT_145ad8114;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061930(Registrant* object)
{
    if ((DAT_145ad8114 & 1) == 0) {
        DAT_145ad8114 |= 1;
        DAT_145ad8110 = FUN_14108a550("CombatMagicCasterTargetEffect");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8110;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5ff68;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ffa8;
    return object;
}
}   // namespace f4m_141061930

// @f4 0x141061a20
namespace f4m_141061a20 {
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

extern char DAT_142d5dd08;
extern char DAT_142d5dd48;
extern unsigned int DAT_145ad80b8;
extern unsigned int DAT_145ad80bc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141061a20(Registrant* object)
{
    if ((DAT_145ad80bc & 1) == 0) {
        DAT_145ad80bc |= 1;
        DAT_145ad80b8 = FUN_14108a550("CombatMagicCasterWard");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80b8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5dd08;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5dd48;
    return object;
}
}   // namespace f4m_141061a20

// @f4 0x141061b10
namespace f4m_141061b10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterArmor;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061b10

// @f4 0x141061b60
namespace f4m_141061b60 {
struct RegisteredCreator
{
    const void* vtable;

    void Register(const uint32_t& type);
    RegisteredCreator* FUN_141061b60(const uint32_t& type);
};

struct CreatorTable;
struct FactoryManager
{
    void* vtable;
    CreatorTable* Table() { return reinterpret_cast<CreatorTable*>(this + 1); }
};

extern const void* const DAT_142d5f9a8[];
extern const void* const DAT_142d5f9c8[];
FactoryManager* FUN_140879650();
void FUN_14087d810(CreatorTable* table, const uint32_t& type, RegisteredCreator* const& creator);

inline void RegisteredCreator::Register(const uint32_t& type)
{
    vtable = DAT_142d5f9a8;
    RegisteredCreator* creator = this;
    FUN_14087d810(FUN_140879650()->Table(), type, creator);
}

RegisteredCreator* RegisteredCreator::FUN_141061b60(const uint32_t& type)
{
    Register(type);
    vtable = DAT_142d5f9c8;
    return this;
}
}   // namespace f4m_141061b60

// @f4 0x141061bb0
namespace f4m_141061bb0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterChameleon;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061bb0

// @f4 0x141061c00
namespace f4m_141061c00 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterCloak;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061c00

// @f4 0x141061c50
namespace f4m_141061c50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterDisarm;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061c50

// @f4 0x141061ca0
namespace f4m_141061ca0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterInvisibility;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061ca0

// @f4 0x141061cf0
namespace f4m_141061cf0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterLight;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061cf0

// @f4 0x141061d40
namespace f4m_141061d40 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterOffensive;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061d40

// @f4 0x141061d90
namespace f4m_141061d90 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterParalyze;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061d90

// @f4 0x141061de0
namespace f4m_141061de0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterReanimate;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061de0

// @f4 0x141061e30
namespace f4m_141061e30 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d5e0a8[];
extern const void* const DAT_142d5e0c8[];

struct FixedString141061e30 {
    const char* data;
};

struct FactoryManager141061e30 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager141061e30* FUN_140879650();
// Register a creator under a name.
void FUN_14087d810(void* factories, const FixedString141061e30& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator141061e30 {
    const void* const* vftable;

    AutoRegisterCreator141061e30* FUN_141061e30(const FixedString141061e30& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator141061e30* AutoRegisterCreator141061e30::FUN_141061e30(const FixedString141061e30& name)
{
    vftable = DAT_142d5e0a8;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, name, self);
    vftable = DAT_142d5e0c8;
    return this;
}
}   // namespace f4m_141061e30

// @f4 0x141061e80
namespace f4m_141061e80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterScript;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061e80

// @f4 0x141061ed0
namespace f4m_141061ed0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterStagger;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061ed0

// @f4 0x141061f20
namespace f4m_141061f20 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterSummon;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061f20

// @f4 0x141061f70
namespace f4m_141061f70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterTargetEffect;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061f70

// @f4 0x141061fc0
namespace f4m_141061fc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMagic;
template <class T0, class T1>
class CombatInventoryItemMagicT;
class CombatMagicCasterWard;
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
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase > {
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
class AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141061fc0
