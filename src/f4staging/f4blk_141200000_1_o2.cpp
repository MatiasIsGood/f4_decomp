// src/f4staging/f4blk_141200000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141201010
namespace f4m_141201010 {
// AutoRegisterCombatObject<CombatPathT<...> > registers a combat object creator
// under its class type.  src: PDB 1.10.155

extern const unsigned char DAT_142d7cad0[];   // registration base vtable  src: PDB 1.10.155
extern const unsigned char DAT_142d7cb10[];   // registered creator vtable  src: PDB 1.10.155

unsigned int FUN_141221a20();  // CombatPathT<...>::GetClassType  src: PDB 1.10.155
void* FUN_140879650();         // factory manager singleton  src: PDB 1.10.155
void FUN_141b107a0(unsigned int* crc, unsigned int key, unsigned int seed);  // CRC32  src: PDB 1.10.155

// One entry of the factory's scatter table.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager: its scatter table follows the header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that discards the previous bucket value.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool FUN_14085b100(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void FUN_14087a680(FactoryScatterTable* table);  // Rehash

void* FUN_141201010(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int crcInput;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    classType = FUN_141221a20();
    value = self;
    crcInput = classType;
    key = classType;
    *(void**)self = (void*)DAT_142d7cad0;

    manager = (FactoryManager*)FUN_140879650();
    table = &manager->factories;
    FUN_141b107a0(&crc, crcInput, 0);
    hash = crc;
    entries = table->entries;

    // Insert the pair, growing the table until a free bucket takes it.
    while (!FUN_14085b100(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        FUN_14087a680(table);
        entries = table->entries;
    }

    *(void**)self = (void*)DAT_142d7cb10;
    return self;
}
}   // namespace f4m_141201010

// @f4 0x1412010d0
namespace f4m_1412010d0 {
extern char DAT_142d7c5d0;
extern char DAT_142d7c610;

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

uint32_t FUN_141221ad0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412010d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221ad0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c5d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c610;
    return object;
}
}   // namespace f4m_1412010d0

// @f4 0x141201190
namespace f4m_141201190 {
extern char DAT_142d7c850;
extern char DAT_142d7c890;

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

uint32_t FUN_141221b80();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201190(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221b80();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c850;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c890;
    return object;
}
}   // namespace f4m_141201190

// @f4 0x141201250
namespace f4m_141201250 {
extern char DAT_142d7d4d0;
extern char DAT_142d7d510;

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

uint32_t FUN_141221c30();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201250(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221c30();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d4d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d510;
    return object;
}
}   // namespace f4m_141201250

// @f4 0x141201310
namespace f4m_141201310 {
extern char DAT_142d7d250;
extern char DAT_142d7d290;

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

uint32_t FUN_141221ce0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201310(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221ce0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d250;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d290;
    return object;
}
}   // namespace f4m_141201310

// @f4 0x1412013d0
namespace f4m_1412013d0 {
extern char DAT_142d7cfd0;
extern char DAT_142d7d010;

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

uint32_t FUN_141221d90();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412013d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221d90();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7cfd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d010;
    return object;
}
}   // namespace f4m_1412013d0

// @f4 0x141201490
namespace f4m_141201490 {
extern char DAT_142d7b6d0;
extern char DAT_142d7b710;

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

uint32_t FUN_141221e40();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201490(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221e40();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b6d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b710;
    return object;
}
}   // namespace f4m_141201490

// @f4 0x141201550
namespace f4m_141201550 {
extern char DAT_142d7b950;
extern char DAT_142d7b990;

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

uint32_t FUN_141221ef0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201550(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221ef0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b950;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b990;
    return object;
}
}   // namespace f4m_141201550

// @f4 0x141201610
namespace f4m_141201610 {
extern char DAT_142d7cd50;
extern char DAT_142d7cd90;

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

uint32_t FUN_141221fa0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201610(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141221fa0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7cd50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7cd90;
    return object;
}
}   // namespace f4m_141201610

// @f4 0x1412016d0
namespace f4m_1412016d0 {
extern char DAT_142d7c350;
extern char DAT_142d7c390;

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

uint32_t FUN_141222050();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412016d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222050();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c350;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c390;
    return object;
}
}   // namespace f4m_1412016d0

// @f4 0x141201790
namespace f4m_141201790 {
extern char DAT_142d7b450;
extern char DAT_142d7b490;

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

uint32_t FUN_141222100();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201790(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222100();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b450;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b490;
    return object;
}
}   // namespace f4m_141201790

// @f4 0x141201850
namespace f4m_141201850 {
extern char DAT_142d7af50;
extern char DAT_142d7af90;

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

uint32_t FUN_1412221b0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201850(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412221b0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7af50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7af90;
    return object;
}
}   // namespace f4m_141201850

// @f4 0x141201910
namespace f4m_141201910 {
extern char DAT_142d7b1d0;
extern char DAT_142d7b210;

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

uint32_t FUN_141222260();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201910(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222260();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b1d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b210;
    return object;
}
}   // namespace f4m_141201910

// @f4 0x1412019d0
namespace f4m_1412019d0 {
extern char DAT_142d7c0d0;
extern char DAT_142d7c110;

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

uint32_t FUN_141222310();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412019d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222310();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c0d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c110;
    return object;
}
}   // namespace f4m_1412019d0

// @f4 0x141201a90
namespace f4m_141201a90 {
extern char DAT_142d7bbd0;
extern char DAT_142d7bc10;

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

uint32_t FUN_1412223c0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201a90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412223c0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bbd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7bc10;
    return object;
}
}   // namespace f4m_141201a90

// @f4 0x141201b50
namespace f4m_141201b50 {
extern char DAT_142d7be50;
extern char DAT_142d7be90;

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

uint32_t FUN_141222470();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201b50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222470();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7be50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7be90;
    return object;
}
}   // namespace f4m_141201b50

// @f4 0x141201c10
namespace f4m_141201c10 {
extern char DAT_142d7dd38;
extern char DAT_142d7dd78;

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

uint32_t FUN_141222520();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201c10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222520();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7dd38;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7dd78;
    return object;
}
}   // namespace f4m_141201c10

// @f4 0x141201cd0
namespace f4m_141201cd0 {
extern char DAT_142d7d968;
extern char DAT_142d7d9a8;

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

uint32_t FUN_1411026a0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201cd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1411026a0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d968;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d9a8;
    return object;
}
}   // namespace f4m_141201cd0

// @f4 0x141201d90
namespace f4m_141201d90 {
extern char DAT_142d7ca50;
extern char DAT_142d7ca90;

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

uint32_t FUN_1412225b0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201d90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412225b0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7ca50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7ca90;
    return object;
}
}   // namespace f4m_141201d90

// @f4 0x141201e50
namespace f4m_141201e50 {
// AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestFlight,CombatPathDestinationLocation> > registers a combat
// object creator under its class type.  src: PDB 1.10.155

extern const unsigned char DAT_142d7c550[];   // registration base vtable  src: PDB 1.10.155
extern const unsigned char DAT_142d7c590[];   // registered creator vtable  src: PDB 1.10.155

unsigned int FUN_141222660();  // GetClassType  src: PDB 1.10.155
void* FUN_140879650();         // factory manager singleton  src: PDB 1.10.155
void FUN_141b107a0(unsigned int* crc, unsigned int key, unsigned int seed);  // CRC32  src: PDB 1.10.155

// One entry of the factory's scatter table.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager: its scatter table follows the header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that discards the previous bucket value.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool FUN_14085b100(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void FUN_14087a680(FactoryScatterTable* table);  // Rehash

void* FUN_141201e50(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int crcInput;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    classType = FUN_141222660();
    value = self;
    crcInput = classType;
    key = classType;
    *(void**)self = (void*)DAT_142d7c550;

    manager = (FactoryManager*)FUN_140879650();
    table = &manager->factories;
    FUN_141b107a0(&crc, crcInput, 0);
    hash = crc;
    entries = table->entries;

    // Insert the pair, growing the table until a free bucket takes it.
    while (!FUN_14085b100(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        FUN_14087a680(table);
        entries = table->entries;
    }

    *(void**)self = (void*)DAT_142d7c590;
    return self;
}
}   // namespace f4m_141201e50

// @f4 0x141201f10
namespace f4m_141201f10 {

extern char DAT_142d7c7d0;
extern char DAT_142d7c810;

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

uint32_t FUN_141222710();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201f10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141222710();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7c7d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7c810;
    return object;
}

}   // namespace f4m_141201f10

// @f4 0x141201fd0
namespace f4m_141201fd0 {

extern char DAT_142d7d450;
extern char DAT_142d7d490;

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

uint32_t FUN_1412227c0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141201fd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412227c0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7d450;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d490;
    return object;
}

}   // namespace f4m_141201fd0
