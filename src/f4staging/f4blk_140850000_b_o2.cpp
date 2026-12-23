// src/f4staging/f4blk_140850000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14085b100
namespace f4m_14085b100 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1408729d0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_14085b100(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1408729d0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14085b100

// @f4 0x14085b410
namespace f4m_14085b410 {
struct PagedTree;
struct TreeKey;
struct TreeValue;
struct TreeInsertContext;

bool FUN_14085a680(PagedTree*, const TreeKey*, const TreeValue*, TreeInsertContext*, bool);

bool FUN_14085b410(PagedTree* tree, const TreeKey* key, const TreeValue* value,
    TreeInsertContext* context)
{
    return FUN_14085a680(tree, key, value, context, false);
}
}   // namespace f4m_14085b410

// @f4 0x14085b430
namespace f4m_14085b430 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14085af90(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14087a570(Object* object);

// Retries an operation until it succeeds.
void FUN_14085b430(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14085af90(object, object->field_20, value, id, arg, extra))
        FUN_14087a570(object);
}
}   // namespace f4m_14085b430

// @f4 0x14085b4c0
namespace f4m_14085b4c0 {
extern "C" {
void FUN_141b107a0(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char FUN_14085b100(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_14087a680(void* self);
}

struct EntryOwner_14085b4c0
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_14085b4c0(EntryOwner_14085b4c0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b107a0(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = FUN_14085b100(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_14087a680(self);
        result = FUN_14085b100(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_14085b4c0

// @f4 0x14085b560
namespace f4m_14085b560 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14085b270(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14087a730(Object* object);

// Retries an operation until it succeeds.
void FUN_14085b560(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14085b270(object, object->field_20, value, id, arg, extra))
        FUN_14087a730(object);
}
}   // namespace f4m_14085b560

// @f4 0x14085b5f0
namespace f4m_14085b5f0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_140858f90(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_140876880(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_14085b5f0(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_140858f90(entries, entry);
    if (index != -1)
        FUN_140876880(entries, index, entry);
    return index;
}
}   // namespace f4m_14085b5f0

// @f4 0x14085b630
namespace f4m_14085b630 {
extern "C" void FUN_14086c050(void* self, uint32_t size);

struct Buf_14085b630 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
};

extern "C" void FUN_14085b630(Buf_14085b630* self, const void* src)
{
    uint32_t oldSize = self->size;
    uint32_t newSize = oldSize + 0x10;
    FUN_14086c050(self, newSize);
    uint32_t prev = self->size;
    self->size = newSize;
    uint8_t* dest = self->data + prev;
    const uint64_t* s = static_cast<const uint64_t*>(src);
    *reinterpret_cast<uint64_t*>(dest) = s[0];
    *reinterpret_cast<uint64_t*>(dest + 8) = s[1];
}
}   // namespace f4m_14085b630

// @f4 0x14085b750
namespace f4m_14085b750 {
extern char DAT_142d099d0;
extern char DAT_142d09a10;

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

uint32_t FUN_140871900();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085b750(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871900();
    owner = object;
    key = id;
    object->vtable = &DAT_142d099d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09a10;
    return object;
}
}   // namespace f4m_14085b750

// @f4 0x14085b810
namespace f4m_14085b810 {
extern char DAT_142d09de8;
extern char DAT_142d09e28;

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

uint32_t FUN_140871990();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085b810(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871990();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09de8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09e28;
    return object;
}
}   // namespace f4m_14085b810

// @f4 0x14085b8d0
namespace f4m_14085b8d0 {
extern char DAT_142d09950;
extern char DAT_142d09990;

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

uint32_t FUN_140871a20();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085b8d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871a20();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09950;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09990;
    return object;
}
}   // namespace f4m_14085b8d0

// @f4 0x14085b990
namespace f4m_14085b990 {
extern char DAT_142d09d68;
extern char DAT_142d09da8;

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

uint32_t FUN_140871ab0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085b990(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871ab0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09d68;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09da8;
    return object;
}
}   // namespace f4m_14085b990

// @f4 0x14085ba50
namespace f4m_14085ba50 {
extern char DAT_142d098d0;
extern char DAT_142d09910;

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

uint32_t FUN_140871b40();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085ba50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871b40();
    owner = object;
    key = id;
    object->vtable = &DAT_142d098d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09910;
    return object;
}
}   // namespace f4m_14085ba50

// @f4 0x14085bb10
namespace f4m_14085bb10 {
extern char DAT_142d09ce8;
extern char DAT_142d09d28;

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

uint32_t FUN_140871bf0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085bb10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871bf0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09ce8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09d28;
    return object;
}
}   // namespace f4m_14085bb10

// @f4 0x14085bbd0
namespace f4m_14085bbd0 {
extern char DAT_142d09850;
extern char DAT_142d09890;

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

uint32_t FUN_140871ca0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085bbd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871ca0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09850;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09890;
    return object;
}
}   // namespace f4m_14085bbd0

// @f4 0x14085bc90
namespace f4m_14085bc90 {
extern char DAT_142d09c68;
extern char DAT_142d09ca8;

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

uint32_t FUN_140871d50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14085bc90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_140871d50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d09c68;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09ca8;
    return object;
}
}   // namespace f4m_14085bc90

// @f4 0x14085bd50
namespace f4m_14085bd50 {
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

extern char DAT_142d096f8;
extern char DAT_142d09738;
extern unsigned int DAT_145a59534;
extern unsigned int DAT_145a59538;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_14085bd50(Registrant* object)
{
    if ((DAT_145a59538 & 1) == 0) {
        DAT_145a59538 |= 1;
        DAT_145a59534 = FUN_14108a550("CombatChargingSearch");
    }
    unsigned int handle;
    unsigned int id = DAT_145a59534;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d096f8;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d09738;
    return object;
}
}   // namespace f4m_14085bd50

// @f4 0x14085be40
namespace f4m_14085be40 {
extern int FUN_140871e00();
extern void FUN_14085c8c0(void* subobject, int value);
extern void FUN_14085c740(void* subobject, int value);
extern void FUN_14085bf60(void* subobject);

extern char DAT_142d09ab0;
extern char DAT_142d09ad0;
extern char DAT_142d09ae8;
extern char DAT_142d09b08;
extern char DAT_142d09b28;
extern char DAT_142d09b48;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_14085be40(MultiBaseObject* object)
{
    FUN_14085c8c0(&object->vtable0, FUN_140871e00());
    FUN_14085c740(&object->vtable1, FUN_140871e00());
    FUN_14085bf60(&object->vtable2);
    object->vtable0 = &DAT_142d09ab0;
    object->vtable1 = &DAT_142d09ad0;
    object->vtable2 = &DAT_142d09ae8;
    object->vtable3 = &DAT_142d09b08;
    object->vtable4 = &DAT_142d09b28;
    object->vtable5 = &DAT_142d09b48;
    return object;
}
}   // namespace f4m_14085be40

// @f4 0x14085bed0
namespace f4m_14085bed0 {
extern int FUN_140871f10();
extern void FUN_14085c980(void* subobject, int value);
extern void FUN_14085c800(void* subobject, int value);
extern void FUN_14085bfe0(void* subobject);

extern char DAT_142d09ec8;
extern char DAT_142d09ee8;
extern char DAT_142d09f00;
extern char DAT_142d09f20;
extern char DAT_142d09f40;
extern char DAT_142d09f60;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_14085bed0(MultiBaseObject* object)
{
    FUN_14085c980(&object->vtable0, FUN_140871f10());
    FUN_14085c800(&object->vtable1, FUN_140871f10());
    FUN_14085bfe0(&object->vtable2);
    object->vtable0 = &DAT_142d09ec8;
    object->vtable1 = &DAT_142d09ee8;
    object->vtable2 = &DAT_142d09f00;
    object->vtable3 = &DAT_142d09f20;
    object->vtable4 = &DAT_142d09f40;
    object->vtable5 = &DAT_142d09f60;
    return object;
}
}   // namespace f4m_14085bed0

// @f4 0x14085bf60
namespace f4m_14085bf60 {
struct PathFactory
{
    const void* vtable;
};

struct ChargePathFactories
{
    PathFactory path;
    PathFactory coveredPath;
    PathFactory sharedPath;
    PathFactory sharedCoveredPath;
};

extern const void* DAT_142d09a30[];
extern const void* DAT_142d09a50[];
extern const void* DAT_142d09a70[];
extern const void* DAT_142d09a90[];

void FUN_14085bbd0(PathFactory* factory);
void FUN_14085ba50(PathFactory* factory);
void FUN_14085b8d0(PathFactory* factory);
void FUN_14085b750(PathFactory* factory);

ChargePathFactories* FUN_14085bf60(ChargePathFactories* factories)
{
    FUN_14085bbd0(&factories->path);
    FUN_14085ba50(&factories->coveredPath);
    FUN_14085b8d0(&factories->sharedPath);
    FUN_14085b750(&factories->sharedCoveredPath);

    factories->path.vtable = DAT_142d09a30;
    factories->coveredPath.vtable = DAT_142d09a50;
    factories->sharedPath.vtable = DAT_142d09a70;
    factories->sharedCoveredPath.vtable = DAT_142d09a90;
    return factories;
}
}   // namespace f4m_14085bf60

// @f4 0x14085bfe0
namespace f4m_14085bfe0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d09e48;
extern char DAT_142d09e68;
extern char DAT_142d09e88;
extern char DAT_142d09ea8;

void FUN_14085bc90(Part* part);
void FUN_14085bb10(Part* part);
void FUN_14085b990(Part* part);
void FUN_14085b810(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_14085bfe0(Request* object)
{
    FUN_14085bc90(&object->part_00);
    FUN_14085bb10(&object->part_08);
    FUN_14085b990(&object->part_10);
    FUN_14085b810(&object->part_18);
    object->part_00.vtable = &DAT_142d09e48;
    object->part_08.vtable = &DAT_142d09e68;
    object->part_10.vtable = &DAT_142d09e88;
    object->part_18.vtable = &DAT_142d09ea8;
    return object;
}
}   // namespace f4m_14085bfe0
