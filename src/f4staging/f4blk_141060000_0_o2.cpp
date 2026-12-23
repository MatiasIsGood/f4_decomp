// src/f4staging/f4blk_141060000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141060010
namespace f4m_141060010 {
extern char DAT_142d5fd48;
extern char DAT_142d5fd88;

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

uint32_t FUN_141082010();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060010(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082010();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5fd48;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fd88;
    return object;
}
}   // namespace f4m_141060010

// @f4 0x1410600d0
namespace f4m_1410600d0 {
extern char DAT_142d5fa28;
extern char DAT_142d5fa68;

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

uint32_t FUN_1410820d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410600d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410820d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5fa28;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fa68;
    return object;
}
}   // namespace f4m_1410600d0

// @f4 0x141060190
namespace f4m_141060190 {
struct FactoryMapEntry {
    uint32_t key;
    uint32_t unk04;
    const void* value;
    FactoryMapEntry* next;
};

struct FactoryInsertHint {};

// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>::creators (a scatter table keyed by type id).
struct FactoryMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FactoryMapEntry* sentinel;
    FactoryMapEntry storage[512];
    FactoryMapEntry* entries;

    bool FUN_14085b100(FactoryMapEntry* table, uint32_t hash, const uint32_t& key, const void* const& value,
                       FactoryInsertHint& hint);
    void FUN_14087a680();
};

struct CombatObjectFactoryManager {
    void* vtable;
    FactoryMap creators;
};

uint32_t FUN_141082190();
CombatObjectFactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);

// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>, CombatObjectBase>, ...>
extern const void* DAT_142d5f708[];
// AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>>
extern const void* DAT_142d5f748[];

// Registers the chameleon staff caster creator under its type id with the combat object factory manager.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterChameleon(const void** self)  // src: RTTI
{
    uint32_t id = FUN_141082190();
    uint32_t key = id;
    const void* value = self;
    *self = DAT_142d5f708;
    FactoryMap& map = FUN_140879650()->creators;
    uint32_t crc;
    FUN_141b107a0(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.FUN_14085b100(map.entries, hash, key, value, hint))
        map.FUN_14087a680();
    *self = DAT_142d5f748;
    return self;
}
}   // namespace f4m_141060190

// @f4 0x141060250
namespace f4m_141060250 {
extern char DAT_142d5eda8;
extern char DAT_142d5ede8;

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

uint32_t FUN_141082250();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060250(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082250();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5eda8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ede8;
    return object;
}
}   // namespace f4m_141060250

// @f4 0x141060310
namespace f4m_141060310 {
extern char DAT_142d5ea88;
extern char DAT_142d5eac8;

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

uint32_t FUN_141082310();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060310(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082310();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5ea88;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5eac8;
    return object;
}
}   // namespace f4m_141060310

// @f4 0x1410603d0
namespace f4m_1410603d0 {
extern char DAT_142d5f3e8;
extern char DAT_142d5f428;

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

uint32_t FUN_1410823d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410603d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410823d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f3e8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f428;
    return object;
}
}   // namespace f4m_1410603d0

// @f4 0x141060490
namespace f4m_141060490 {
extern char DAT_142d5f0c8;
extern char DAT_142d5f108;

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

uint32_t FUN_141082490();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060490(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082490();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f0c8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f108;
    return object;
}
}   // namespace f4m_141060490

// @f4 0x141060550
namespace f4m_141060550 {
struct FactoryEntry
{
    uint32_t key;
    const void* value;
    FactoryEntry* next;
};

struct FactoryInsertHint
{
};

// Creator map of BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>: inline storage for 512 entries.
struct FactoryMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    FactoryEntry* sentinel;
    FactoryEntry storage[512];
    FactoryEntry* entries;

    bool FUN_14085b100(FactoryEntry* table, uint32_t hash, const uint32_t& key, const void* const& value, FactoryInsertHint& hint);
    void FUN_14087a680();
};

struct FactoryManager
{
    const void* const* vtable;
    FactoryMap creators;
};

uint32_t FUN_141082550();
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);

extern const void* DAT_142d5dae8[];
extern const void* DAT_142d5db28[];

// Constructor of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>>:
// the AutoRegisterFactory base registers this creator under the combat object's type id.
// src: RTTI (the AutoRegisterFactory and AutoRegisterCombatObject vtables stored by this constructor)
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterOffensive(const void** self)
{
    uint32_t id = FUN_141082550();
    uint32_t key = id;
    const void* value = self;
    *self = DAT_142d5dae8;
    FactoryMap& map = FUN_140879650()->creators;
    uint32_t crc;
    FUN_141b107a0(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.FUN_14085b100(map.entries, hash, key, value, hint))
        map.FUN_14087a680();
    *self = DAT_142d5db28;
    return self;
}
}   // namespace f4m_141060550

// @f4 0x141060610
namespace f4m_141060610 {
extern char DAT_142d606a8;
extern char DAT_142d606e8;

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

uint32_t FUN_141082610();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060610(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082610();
    owner = object;
    key = id;
    object->vtable = &DAT_142d606a8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d606e8;
    return object;
}
}   // namespace f4m_141060610

// @f4 0x1410606d0
namespace f4m_1410606d0 {
class CombatInventoryItemStaff;
class CombatMagicCasterReanimate;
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

uint32_t FUN_1410826d0();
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
    AutoRegisterCombatObject* FUN_1410606d0();
};

template<>
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >*
AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> >::FUN_1410606d0()
{
    uint32_t type = FUN_1410826d0();
    void* factory = this;
    bool replaced;
    this->AutoRegisterCombatObject::AutoRegisterCombatObject(type, factory, replaced);
    return this;
}
}   // namespace f4m_1410606d0

// @f4 0x141060790
namespace f4m_141060790 {
extern char DAT_142d5e128;
extern char DAT_142d5e168;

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

uint32_t FUN_141082790();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060790(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082790();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e128;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e168;
    return object;
}
}   // namespace f4m_141060790

// @f4 0x141060850
namespace f4m_141060850 {
extern char DAT_142d609c8;
extern char DAT_142d60a08;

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

uint32_t FUN_141082850();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060850(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082850();
    owner = object;
    key = id;
    object->vtable = &DAT_142d609c8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d60a08;
    return object;
}
}   // namespace f4m_141060850

// @f4 0x141060910
namespace f4m_141060910 {
extern char DAT_142d5e768;
extern char DAT_142d5e7a8;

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

uint32_t FUN_141082910();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060910(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082910();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e768;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e7a8;
    return object;
}
}   // namespace f4m_141060910

// @f4 0x1410609d0
namespace f4m_1410609d0 {
extern char DAT_142d5e448;
extern char DAT_142d5e488;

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

uint32_t FUN_1410829d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1410609d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1410829d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5e448;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e488;
    return object;
}
}   // namespace f4m_1410609d0

// @f4 0x141060a90
namespace f4m_141060a90 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<Staff, CasterTargetEffect>, ...>, ...>
// and AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>>
extern const void* const DAT_142d60068;
extern const void* const DAT_142d600a8;

// Combat object factory table: a fixed-size hash map of creators keyed by type id.
struct CombatObjectCreatorMap {
    uint8_t buckets[0x3018];
    void* sentinel;
};

unsigned int FUN_141082a90();
void* FUN_140879650();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_14085b100(CombatObjectCreatorMap* map, void* sentinel, unsigned int hash, const unsigned int* key,
                   const void* const* creator, void* inserted);
void FUN_14087a680(CombatObjectCreatorMap* map);

// src: RTTI AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff,
// CombatMagicCasterTargetEffect>> (constructor): registers the creator under its type id with the combat object
// factory manager, growing the table until the insert succeeds.
const void** AutoRegisterCombatObject_CombatInventoryItemStaffCasterTargetEffect(const void** creator)
{
    unsigned int typeId = FUN_141082a90();
    unsigned int key = typeId;
    *creator = &DAT_142d60068;
    const void* self = creator;
    CombatObjectCreatorMap* map =
        reinterpret_cast<CombatObjectCreatorMap*>(static_cast<char*>(FUN_140879650()) + 8);
    unsigned int hashed;
    FUN_141b107a0(&hashed, typeId, 0);
    unsigned int hash = hashed;
    char inserted;
    while (!FUN_14085b100(map, map->sentinel, hash, &key, &self, &inserted)) {
        FUN_14087a680(map);
    }
    *creator = &DAT_142d600a8;
    return creator;
}
}   // namespace f4m_141060a90

// @f4 0x141060b50
namespace f4m_141060b50 {
extern char DAT_142d5de08;
extern char DAT_142d5de48;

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

uint32_t FUN_141082b50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141060b50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141082b50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5de08;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5de48;
    return object;
}
}   // namespace f4m_141060b50

// @f4 0x141060c10
namespace f4m_141060c10 {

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

extern char DAT_142d5fc48;
extern char DAT_142d5fc88;
extern unsigned int DAT_145ad8108;
extern unsigned int DAT_145ad810c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141060c10(Registrant* object)
{
    if ((DAT_145ad810c & 1) == 0) {
        DAT_145ad810c |= 1;
        DAT_145ad8108 = FUN_14108a550("CombatMagicCasterArmor");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8108;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5fc48;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fc88;
    return object;
}








}   // namespace f4m_141060c10

// @f4 0x141060d00
namespace f4m_141060d00 {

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

extern char DAT_142d5f928;
extern char DAT_142d5f968;
extern unsigned int DAT_145ad8100;
extern unsigned int DAT_145ad8104;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141060d00(Registrant* object)
{
    if ((DAT_145ad8104 & 1) == 0) {
        DAT_145ad8104 |= 1;
        DAT_145ad8100 = FUN_14108a550("CombatMagicCasterBoundItem");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8100;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5f928;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f968;
    return object;
}








}   // namespace f4m_141060d00

// @f4 0x141060df0
namespace f4m_141060df0 {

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

extern char DAT_142d5f608;
extern char DAT_142d5f648;
extern unsigned int DAT_145ad80f8;
extern unsigned int DAT_145ad80fc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141060df0(Registrant* object)
{
    if ((DAT_145ad80fc & 1) == 0) {
        DAT_145ad80fc |= 1;
        DAT_145ad80f8 = FUN_14108a550("CombatMagicCasterChameleon");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80f8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5f608;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f648;
    return object;
}








}   // namespace f4m_141060df0

// @f4 0x141060ee0
namespace f4m_141060ee0 {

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

extern char DAT_142d5eca8;
extern char DAT_142d5ece8;
extern unsigned int DAT_145ad80e0;
extern unsigned int DAT_145ad80e4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141060ee0(Registrant* object)
{
    if ((DAT_145ad80e4 & 1) == 0) {
        DAT_145ad80e4 |= 1;
        DAT_145ad80e0 = FUN_14108a550("CombatMagicCasterCloak");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80e0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5eca8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ece8;
    return object;
}








}   // namespace f4m_141060ee0

// @f4 0x141060fd0
namespace f4m_141060fd0 {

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

extern char DAT_142d5e988;
extern char DAT_142d5e9c8;
extern unsigned int DAT_145ad80d8;
extern unsigned int DAT_145ad80dc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141060fd0(Registrant* object)
{
    if ((DAT_145ad80dc & 1) == 0) {
        DAT_145ad80dc |= 1;
        DAT_145ad80d8 = FUN_14108a550("CombatMagicCasterDisarm");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad80d8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5e988;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5e9c8;
    return object;
}








}   // namespace f4m_141060fd0
