// src/f4staging/f4blk_141200000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141203050
namespace f4m_141203050 {
extern char DAT_142d7b850;
extern char DAT_142d7b890;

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

uint32_t FUN_141223780();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203050(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223780();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b850;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b890;
    return object;
}
}   // namespace f4m_141203050

// @f4 0x141203110
namespace f4m_141203110 {
extern char DAT_142d7cc50;
extern char DAT_142d7cc90;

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

uint32_t FUN_141223860();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203110(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223860();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7cc50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7cc90;
    return object;
}
}   // namespace f4m_141203110

// @f4 0x1412031d0
namespace f4m_1412031d0 {
extern char DAT_142d7c250;
extern char DAT_142d7c290;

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

uint32_t FUN_141223940();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412031d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223940();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c250;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c290;
    return object;
}
}   // namespace f4m_1412031d0

// @f4 0x141203290
namespace f4m_141203290 {
struct CoveredPathCreator
{
    const void* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    CoveredPathCreator* creator;
    FactoryEntry* next;
};

struct CoveredPathFactoryTable
{
    uint32_t lastFreeIndex;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t state;
    FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct CombatFactoryManager
{
    void* registryState;
    CoveredPathFactoryTable table;
};

struct FactoryKeyPolicy
{
};

extern const void* DAT_142d7b350[];
extern const void* DAT_142d7b390[];

uint32_t FUN_141223a20();
CombatFactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(CoveredPathFactoryTable* table, FactoryEntry* entries,
                   uint32_t hash, const uint32_t& typeId,
                   CoveredPathCreator* const& creator, const FactoryKeyPolicy* policy);
void FUN_14087a680(CoveredPathFactoryTable* table);

CoveredPathCreator* FUN_141203290(CoveredPathCreator* creator)
{
    const uint32_t typeId = FUN_141223a20();
    CoveredPathCreator* registeredCreator = creator;
    uint32_t typeKey = typeId;
    creator->dispatch = DAT_142d7b350;
    CoveredPathFactoryTable& table = FUN_140879650()->table;
    uint32_t hash;
    FUN_141b107a0(&hash, typeId, 0);
    const uint32_t typeHash = hash;
    FactoryKeyPolicy policy;
    while (!FUN_14085b100(&table, table.entries, typeHash, typeKey, registeredCreator, &policy))
        FUN_14087a680(&table);
    creator->dispatch = DAT_142d7b390;
    return creator;
}
}   // namespace f4m_141203290

// @f4 0x141203350
namespace f4m_141203350 {
extern char DAT_142d7ae50;
extern char DAT_142d7ae90;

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

uint32_t FUN_141223b00();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203350(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223b00();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7ae50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7ae90;
    return object;
}
}   // namespace f4m_141203350

// @f4 0x141203410
namespace f4m_141203410 {
extern char DAT_142d7b0d0;
extern char DAT_142d7b110;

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

uint32_t FUN_141223be0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203410(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223be0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b0d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b110;
    return object;
}
}   // namespace f4m_141203410

// @f4 0x1412034d0
namespace f4m_1412034d0 {
extern char DAT_142d7bfd0;
extern char DAT_142d7c010;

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

uint32_t FUN_141223cc0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412034d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223cc0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bfd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c010;
    return object;
}
}   // namespace f4m_1412034d0

// @f4 0x141203590
namespace f4m_141203590 {
extern char DAT_142d7bad0;
extern char DAT_142d7bb10;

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

uint32_t FUN_141223da0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203590(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223da0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bad0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7bb10;
    return object;
}
}   // namespace f4m_141203590

// @f4 0x141203650
namespace f4m_141203650 {
extern char DAT_142d7bd50;
extern char DAT_142d7bd90;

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

uint32_t FUN_141223e80();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203650(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223e80();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bd50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7bd90;
    return object;
}
}   // namespace f4m_141203650

// @f4 0x141203710
namespace f4m_141203710 {
extern char DAT_142d7dc38;
extern char DAT_142d7dc78;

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

uint32_t FUN_141223f60();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203710(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141223f60();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7dc38;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7dc78;
    return object;
}
}   // namespace f4m_141203710

// @f4 0x1412037d0
namespace f4m_1412037d0 {
unsigned int FUN_1411027e0();
void* FUN_140879650();
void FUN_141b107a0(unsigned int* out, unsigned int key, unsigned int seed);
bool FUN_14085b100(void* table, void* nodes, unsigned int hash, unsigned int* key, void** value, void* slot);
void FUN_14087a680(void* table);

// One node of the combat object factory's class map.
struct CombatObjectFactoryNode {
    unsigned int key;
    void* value;
    CombatObjectFactoryNode* next;
};

// The factory's class map, with 512 nodes stored inline.
class CombatObjectFactoryTable {
public:
    unsigned int unk00;
    unsigned int capacity;
    unsigned int unk08;
    unsigned int unk0C;
    CombatObjectFactoryNode* freeList;
    CombatObjectFactoryNode nodes[512];
    CombatObjectFactoryNode* nodesPtr;
};

class CombatObjectFactoryManager {
public:
    BSSpinLock lock;
    CombatObjectFactoryTable table;
};

// Vtables of AutoRegisterFactory<...> and AutoRegisterCombatObject<...>.
// src: RTTI
extern char DAT_142d7d868;
extern char DAT_142d7d8a8;

// Inserts a class id and its object into the factory map, growing the map
// until the insert succeeds.
__forceinline bool InsertWithGrow(CombatObjectFactoryTable* table, unsigned int hash, unsigned int* key, void** value)
{
    bool wasInserted;
    while (!FUN_14085b100(table, table->nodesPtr, hash, key, value, &wasInserted))
    {
        FUN_14087a680(table);
    }
    return true;
}

// Registers a combat path class with the combat object factory: installs the
// factory vtable, inserts the class id with this object, then installs the
// combat object vtable.  src: RTTI (AutoRegisterFactory, AutoRegisterCombatObject)
void* FUN_1412037d0(void* object)
{
    unsigned int key = FUN_1411027e0();
    unsigned int hashKey = key;
    void* self = object;
    *(void**)object = &DAT_142d7d868;
    CombatObjectFactoryManager* manager = (CombatObjectFactoryManager*)FUN_140879650();
    CombatObjectFactoryTable* table = &manager->table;
    unsigned int hash;
    FUN_141b107a0(&hash, hashKey, 0);
    InsertWithGrow(table, hash, &key, &self);
    *(void**)object = &DAT_142d7d8a8;
    return object;
}
}   // namespace f4m_1412037d0

// @f4 0x141203890
namespace f4m_141203890 {
extern char DAT_142d7c950;
extern char DAT_142d7c990;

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

uint32_t FUN_141224010();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203890(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224010();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c950;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c990;
    return object;
}
}   // namespace f4m_141203890

// @f4 0x141203950
namespace f4m_141203950 {
extern char DAT_142d7c450;
extern char DAT_142d7c490;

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

uint32_t FUN_1412240f0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203950(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412240f0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c450;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c490;
    return object;
}
}   // namespace f4m_141203950

// @f4 0x141203a10
namespace f4m_141203a10 {
extern char DAT_142d7c6d0;
extern char DAT_142d7c710;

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

uint32_t FUN_1412241d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203a10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412241d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c6d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c710;
    return object;
}
}   // namespace f4m_141203a10

// @f4 0x141203ad0
namespace f4m_141203ad0 {
extern char DAT_142d7d350;
extern char DAT_142d7d390;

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

uint32_t FUN_1412242b0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203ad0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412242b0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d350;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d390;
    return object;
}
}   // namespace f4m_141203ad0

// @f4 0x141203b90
namespace f4m_141203b90 {
extern char DAT_142d7d0d0;
extern char DAT_142d7d110;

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

uint32_t FUN_141224390();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203b90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224390();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d0d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d110;
    return object;
}
}   // namespace f4m_141203b90

// @f4 0x141203c50
namespace f4m_141203c50 {
extern char DAT_142d7ce50;
extern char DAT_142d7ce90;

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

uint32_t FUN_141224470();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203c50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224470();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7ce50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7ce90;
    return object;
}
}   // namespace f4m_141203c50

// @f4 0x141203d10
namespace f4m_141203d10 {
extern char DAT_142d7b550;
extern char DAT_142d7b590;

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

uint32_t FUN_141224550();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203d10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224550();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b550;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b590;
    return object;
}
}   // namespace f4m_141203d10

// @f4 0x141203dd0
namespace f4m_141203dd0 {
extern char DAT_142d7b7d0;
extern char DAT_142d7b810;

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

uint32_t FUN_141224630();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203dd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224630();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b7d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b810;
    return object;
}
}   // namespace f4m_141203dd0

// @f4 0x141203e90
namespace f4m_141203e90 {
struct FactoryInsertHint
{
};

struct FactoryEntry
{
    uint32_t key;
    const void* value;
    FactoryEntry* next;
};

struct FactoryMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FactoryEntry* sentinel;
    FactoryEntry storage[512];
    FactoryEntry* entries;

    bool FUN_14085b100(FactoryEntry* table, uint32_t hash, const uint32_t& key, const void* const& value,
                       FactoryInsertHint& hint);
    void FUN_14087a680();
};

struct FactoryManager
{
    const void* const* vtable;
    FactoryMap creators;
};

uint32_t FUN_141224710();
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t& crc, uint32_t value, uint32_t seed);

extern const void* DAT_142d7cbd0[];
extern const void* DAT_142d7cc10[];

// Registers the creator for CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> with the
// combat object factory manager.
const void** AutoRegisterCombatObject_CombatPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(const void** self)  // src: RTTI
{
    uint32_t id = FUN_141224710();
    uint32_t key = id;
    const void* value = self;
    *self = DAT_142d7cbd0;
    FactoryMap& map = FUN_140879650()->creators;
    uint32_t crc;
    FUN_141b107a0(crc, id, 0);
    uint32_t hash = crc;
    FactoryInsertHint hint;
    while (!map.FUN_14085b100(map.entries, hash, key, value, hint))
        map.FUN_14087a680();
    *self = DAT_142d7cc10;
    return self;
}
}   // namespace f4m_141203e90

// @f4 0x141203f50
namespace f4m_141203f50 {

extern char DAT_142d7c1d0;
extern char DAT_142d7c210;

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

uint32_t FUN_1412247f0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141203f50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412247f0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c1d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c210;
    return object;
}

}   // namespace f4m_141203f50
