// src/f4staging/f4blk_141050000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14105f050
namespace f4m_14105f050 {
extern char DAT_142d60a48;
extern char DAT_142d60a88;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081050();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f050(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081050();
    owner = object;
    key = id;
    object->vtable = &DAT_142d60a48;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d60a88;
    return object;
}
}   // namespace f4m_14105f050

// @f4 0x14105f110
namespace f4m_14105f110 {
extern char DAT_142d5e7e8;
extern char DAT_142d5e828;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081110();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f110(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081110();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e7e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e828;
    return object;
}
}   // namespace f4m_14105f110

// @f4 0x14105f1d0
namespace f4m_14105f1d0 {
extern char DAT_142d5e4c8;
extern char DAT_142d5e508;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410811d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f1d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410811d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e4c8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e508;
    return object;
}
}   // namespace f4m_14105f1d0

// @f4 0x14105f290
namespace f4m_14105f290 {
extern char DAT_142d600e8;
extern char DAT_142d60128;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081290();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f290(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081290();
    owner = object;
    key = id;
    object->vtable = &DAT_142d600e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d60128;
    return object;
}
}   // namespace f4m_14105f290

// @f4 0x14105f350
namespace f4m_14105f350 {
extern char DAT_142d5de88;
extern char DAT_142d5dec8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081350();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f350(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081350();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5de88;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5dec8;
    return object;
}
}   // namespace f4m_14105f350

// @f4 0x14105f410
namespace f4m_14105f410 {
extern char DAT_142d5fe48;
extern char DAT_142d5fe88;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081410();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f410(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081410();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5fe48;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fe88;
    return object;
}
}   // namespace f4m_14105f410

// @f4 0x14105f4d0
namespace f4m_14105f4d0 {
extern char DAT_142d5fb28;
extern char DAT_142d5fb68;

struct CombatObjectRegistration {
    void* vtable;
};

struct CombatFactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct CombatFactoryRegistry {
    void* field_0000;
    CombatFactoryManager manager;
};

uint32_t FUN_1410814d0();
CombatFactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(CombatFactoryManager* manager);
bool FUN_14085b100(CombatFactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   CombatObjectRegistration** owner, bool* inserted);

// Registers the object with the combat factory manager, retrying until the registration is accepted.
CombatObjectRegistration* FUN_14105f4d0(CombatObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    CombatObjectRegistration* owner;

    uint32_t id = FUN_1410814d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5fb28;
    CombatFactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fb68;
    return object;
}
}   // namespace f4m_14105f4d0

// @f4 0x14105f590
namespace f4m_14105f590 {
extern char DAT_142d5f808;
extern char DAT_142d5f848;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081590();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f590(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081590();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f808;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f848;
    return object;
}
}   // namespace f4m_14105f590

// @f4 0x14105f650
namespace f4m_14105f650 {
extern char DAT_142d5eea8;
extern char DAT_142d5eee8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081650();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f650(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081650();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5eea8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5eee8;
    return object;
}
}   // namespace f4m_14105f650

// @f4 0x14105f710
namespace f4m_14105f710 {
extern char DAT_142d5eb88;
extern char DAT_142d5ebc8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081710();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f710(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081710();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5eb88;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ebc8;
    return object;
}
}   // namespace f4m_14105f710

// @f4 0x14105f7d0
namespace f4m_14105f7d0 {
extern char DAT_142d5f4e8;
extern char DAT_142d5f528;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1410817d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f7d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410817d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f4e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f528;
    return object;
}
}   // namespace f4m_14105f7d0

// @f4 0x14105f890
namespace f4m_14105f890 {
extern char DAT_142d5f1c8;
extern char DAT_142d5f208;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081890();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f890(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081890();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f1c8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f208;
    return object;
}
}   // namespace f4m_14105f890

// @f4 0x14105f950
namespace f4m_14105f950 {
extern char DAT_142d5dbe8;
extern char DAT_142d5dc28;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081950();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105f950(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081950();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5dbe8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5dc28;
    return object;
}
}   // namespace f4m_14105f950

// @f4 0x14105fa10
namespace f4m_14105fa10 {
extern char DAT_142d607a8;
extern char DAT_142d607e8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081a10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105fa10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081a10();
    owner = object;
    key = id;
    object->vtable = &DAT_142d607a8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d607e8;
    return object;
}
}   // namespace f4m_14105fa10

// @f4 0x14105fad0
namespace f4m_14105fad0 {
extern char DAT_142d60488;
extern char DAT_142d604c8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081ad0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105fad0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081ad0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d60488;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d604c8;
    return object;
}
}   // namespace f4m_14105fad0

// @f4 0x14105fb90
namespace f4m_14105fb90 {
class CombatInventoryItemScroll;
class CombatMagicCasterRestore;
class CombatObjectBase;
template<class Item, class Caster> class CombatInventoryItemMagicT;
template<class Product, class Base> struct BSTDerivedCreator;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t FUN_141081b90();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t type, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void FUN_14087a680(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = FUN_140879650()->table;
        uint32_t computedHash;
        FUN_141b107a0(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!FUN_14085b100(&table, table.entries, hash, &key, &factory, &replaced))
            FUN_14087a680(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* FUN_14105fb90();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> >::FUN_14105fb90()
{
    uint32_t type = FUN_141081b90();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace f4m_14105fb90

// @f4 0x14105fc50
namespace f4m_14105fc50 {
extern char DAT_142d60ac8;
extern char DAT_142d60b08;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081c50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105fc50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081c50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d60ac8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d60b08;
    return object;
}
}   // namespace f4m_14105fc50

// @f4 0x14105fd10
namespace f4m_14105fd10 {
class CombatInventoryItemScroll;
class CombatMagicCasterStagger;
class CombatObjectBase;
template<class Item, class Caster> class CombatInventoryItemMagicT;
template<class Product, class Base> struct BSTDerivedCreator;

struct FactoryEntry
{
    uint32_t type;
    void* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};
struct FactoryRegistry
{
    uint64_t lock;
    FactoryTable table;
};

uint32_t FUN_141081d10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t type, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
    const uint32_t* type, void* const* factory, bool* replaced);
void FUN_14087a680(FactoryTable* table);

template<class Key, class Product, unsigned InlineCapacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual void Create();

    __forceinline AutoRegisterFactory(const uint32_t& key, void* const& factory, bool& replaced)
    {
        const uint32_t type = key;
        FactoryTable& table = FUN_140879650()->table;
        uint32_t computedHash;
        FUN_141b107a0(&computedHash, type, 0);
        const uint32_t hash = computedHash;

        while (!FUN_14085b100(&table, table.entries, hash, &key, &factory, &replaced))
            FUN_14087a680(&table);
    }
};

template<class Product>
class AutoRegisterCombatObject :
    public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
        BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >
{
public:
    __forceinline AutoRegisterCombatObject(const uint32_t& key, void* const& factory, bool& replaced) :
        AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>,
            BSTCreateFactoryManager<unsigned, CombatObjectBase, 512> >(key, factory, replaced) {}
    virtual void Create();
    AutoRegisterCombatObject* FUN_14105fd10();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> >::FUN_14105fd10()
{
    uint32_t type = FUN_141081d10();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace f4m_14105fd10

// @f4 0x14105fdd0
namespace f4m_14105fdd0 {
extern char DAT_142d5e548;
extern char DAT_142d5e588;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081dd0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105fdd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081dd0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e548;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e588;
    return object;
}
}   // namespace f4m_14105fdd0

// @f4 0x14105fe90
namespace f4m_14105fe90 {
extern char DAT_142d60168;
extern char DAT_142d601a8;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081e90();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105fe90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081e90();
    owner = object;
    key = id;
    object->vtable = &DAT_142d60168;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d601a8;
    return object;
}
}   // namespace f4m_14105fe90

// @f4 0x14105ff50
namespace f4m_14105ff50 {
extern char DAT_142d5df08;
extern char DAT_142d5df48;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141081f50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105ff50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141081f50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5df08;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5df48;
    return object;
}


}   // namespace f4m_14105ff50
