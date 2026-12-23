// src/f4staging/f4blk_141050000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14105d010
namespace f4m_14105d010 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141083130(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14105d010(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14105d010(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141083130(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14105d010

// @f4 0x14105d180
namespace f4m_14105d180 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141083740(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14105d010(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14105d180(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14105d010(table, table->entries, keyHash, key, value, extra)) {
        FUN_141083740(table);
    }
}
}   // namespace f4m_14105d180

// @f4 0x14105d210
namespace f4m_14105d210 {
struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5fea8;
extern char DAT_142d5fec8;
extern char DAT_142d5fee8;
extern char DAT_142d5ff08;
extern char DAT_142d5ff28;
extern void FUN_141060c10(Object* object);
extern void FUN_14105dc10(void* part);
extern void FUN_141060010(void* part);
extern void FUN_14105e810(void* part);
extern void FUN_14105f410(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d210(Object* object) {
    FUN_141060c10(object);
    FUN_14105dc10(&object->field_08);
    FUN_141060010(&object->field_10);
    FUN_14105e810(&object->field_18);
    FUN_14105f410(&object->field_20);
    object->vtable = &DAT_142d5fea8;
    object->field_08 = &DAT_142d5fec8;
    object->field_10 = &DAT_142d5fee8;
    object->field_18 = &DAT_142d5ff08;
    object->field_20 = &DAT_142d5ff28;
    return object;
}
}   // namespace f4m_14105d210

// @f4 0x14105d2b0
namespace f4m_14105d2b0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5fb88;
extern char DAT_142d5fba8;
extern char DAT_142d5fbc8;
extern char DAT_142d5fbe8;
extern char DAT_142d5fc08;
extern void FUN_141060d00(Object* object);
extern void FUN_14105dcd0(void* part);
extern void FUN_1410600d0(void* part);
extern void FUN_14105e8d0(void* part);
extern void FUN_14105f4d0(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d2b0(Object* object) {
    FUN_141060d00(object);
    FUN_14105dcd0(&object->field_08);
    FUN_1410600d0(&object->field_10);
    FUN_14105e8d0(&object->field_18);
    FUN_14105f4d0(&object->field_20);
    object->vtable = &DAT_142d5fb88;
    object->field_08 = &DAT_142d5fba8;
    object->field_10 = &DAT_142d5fbc8;
    object->field_18 = &DAT_142d5fbe8;
    object->field_20 = &DAT_142d5fc08;
    return object;
}
}   // namespace f4m_14105d2b0

// @f4 0x14105d350
namespace f4m_14105d350 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f868;
extern char DAT_142d5f888;
extern char DAT_142d5f8a8;
extern char DAT_142d5f8c8;
extern char DAT_142d5f8e8;
extern void FUN_141060df0(Object* object);
extern void FUN_14105dd90(void* part);
extern void FUN_141060190(void* part);
extern void FUN_14105e990(void* part);
extern void FUN_14105f590(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d350(Object* object) {
    FUN_141060df0(object);
    FUN_14105dd90(&object->field_08);
    FUN_141060190(&object->field_10);
    FUN_14105e990(&object->field_18);
    FUN_14105f590(&object->field_20);
    object->vtable = &DAT_142d5f868;
    object->field_08 = &DAT_142d5f888;
    object->field_10 = &DAT_142d5f8a8;
    object->field_18 = &DAT_142d5f8c8;
    object->field_20 = &DAT_142d5f8e8;
    return object;
}
}   // namespace f4m_14105d350

// @f4 0x14105d3f0
namespace f4m_14105d3f0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5ef08;
extern char DAT_142d5ef28;
extern char DAT_142d5ef48;
extern char DAT_142d5ef68;
extern char DAT_142d5ef88;
extern void FUN_141060ee0(Object* object);
extern void FUN_14105de50(void* part);
extern void FUN_141060250(void* part);
extern void FUN_14105ea50(void* part);
extern void FUN_14105f650(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d3f0(Object* object) {
    FUN_141060ee0(object);
    FUN_14105de50(&object->field_08);
    FUN_141060250(&object->field_10);
    FUN_14105ea50(&object->field_18);
    FUN_14105f650(&object->field_20);
    object->vtable = &DAT_142d5ef08;
    object->field_08 = &DAT_142d5ef28;
    object->field_10 = &DAT_142d5ef48;
    object->field_18 = &DAT_142d5ef68;
    object->field_20 = &DAT_142d5ef88;
    return object;
}
}   // namespace f4m_14105d3f0

// @f4 0x14105d490
namespace f4m_14105d490 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5ebe8;
extern char DAT_142d5ec08;
extern char DAT_142d5ec28;
extern char DAT_142d5ec48;
extern char DAT_142d5ec68;
extern void FUN_141060fd0(Object* object);
extern void FUN_14105df10(void* part);
extern void FUN_141060310(void* part);
extern void FUN_14105eb10(void* part);
extern void FUN_14105f710(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d490(Object* object) {
    FUN_141060fd0(object);
    FUN_14105df10(&object->field_08);
    FUN_141060310(&object->field_10);
    FUN_14105eb10(&object->field_18);
    FUN_14105f710(&object->field_20);
    object->vtable = &DAT_142d5ebe8;
    object->field_08 = &DAT_142d5ec08;
    object->field_10 = &DAT_142d5ec28;
    object->field_18 = &DAT_142d5ec48;
    object->field_20 = &DAT_142d5ec68;
    return object;
}
}   // namespace f4m_14105d490

// @f4 0x14105d530
namespace f4m_14105d530 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f548;
extern char DAT_142d5f568;
extern char DAT_142d5f588;
extern char DAT_142d5f5a8;
extern char DAT_142d5f5c8;
extern void FUN_1410610c0(Object* object);
extern void FUN_14105dfd0(void* part);
extern void FUN_1410603d0(void* part);
extern void FUN_14105ebd0(void* part);
extern void FUN_14105f7d0(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d530(Object* object) {
    FUN_1410610c0(object);
    FUN_14105dfd0(&object->field_08);
    FUN_1410603d0(&object->field_10);
    FUN_14105ebd0(&object->field_18);
    FUN_14105f7d0(&object->field_20);
    object->vtable = &DAT_142d5f548;
    object->field_08 = &DAT_142d5f568;
    object->field_10 = &DAT_142d5f588;
    object->field_18 = &DAT_142d5f5a8;
    object->field_20 = &DAT_142d5f5c8;
    return object;
}
}   // namespace f4m_14105d530

// @f4 0x14105d5d0
namespace f4m_14105d5d0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f228;
extern char DAT_142d5f248;
extern char DAT_142d5f268;
extern char DAT_142d5f288;
extern char DAT_142d5f2a8;
extern void FUN_1410611b0(Object* object);
extern void FUN_14105e090(void* part);
extern void FUN_141060490(void* part);
extern void FUN_14105ec90(void* part);
extern void FUN_14105f890(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d5d0(Object* object) {
    FUN_1410611b0(object);
    FUN_14105e090(&object->field_08);
    FUN_141060490(&object->field_10);
    FUN_14105ec90(&object->field_18);
    FUN_14105f890(&object->field_20);
    object->vtable = &DAT_142d5f228;
    object->field_08 = &DAT_142d5f248;
    object->field_10 = &DAT_142d5f268;
    object->field_18 = &DAT_142d5f288;
    object->field_20 = &DAT_142d5f2a8;
    return object;
}
}   // namespace f4m_14105d5d0

// @f4 0x14105d670
namespace f4m_14105d670 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5dc48;
extern char DAT_142d5dc68;
extern char DAT_142d5dc88;
extern char DAT_142d5dca8;
extern char DAT_142d5dcc8;
extern void FUN_1410612a0(Object* object);
extern void FUN_14105e150(void* part);
extern void FUN_141060550(void* part);
extern void FUN_14105ed50(void* part);
extern void FUN_14105f950(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d670(Object* object) {
    FUN_1410612a0(object);
    FUN_14105e150(&object->field_08);
    FUN_141060550(&object->field_10);
    FUN_14105ed50(&object->field_18);
    FUN_14105f950(&object->field_20);
    object->vtable = &DAT_142d5dc48;
    object->field_08 = &DAT_142d5dc68;
    object->field_10 = &DAT_142d5dc88;
    object->field_18 = &DAT_142d5dca8;
    object->field_20 = &DAT_142d5dcc8;
    return object;
}
}   // namespace f4m_14105d670

// @f4 0x14105d710
namespace f4m_14105d710 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d60808;
extern char DAT_142d60828;
extern char DAT_142d60848;
extern char DAT_142d60868;
extern char DAT_142d60888;
extern void FUN_141061390(Object* object);
extern void FUN_14105e210(void* part);
extern void FUN_141060610(void* part);
extern void FUN_14105ee10(void* part);
extern void FUN_14105fa10(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d710(Object* object) {
    FUN_141061390(object);
    FUN_14105e210(&object->field_08);
    FUN_141060610(&object->field_10);
    FUN_14105ee10(&object->field_18);
    FUN_14105fa10(&object->field_20);
    object->vtable = &DAT_142d60808;
    object->field_08 = &DAT_142d60828;
    object->field_10 = &DAT_142d60848;
    object->field_18 = &DAT_142d60868;
    object->field_20 = &DAT_142d60888;
    return object;
}
}   // namespace f4m_14105d710

// @f4 0x14105d7b0
namespace f4m_14105d7b0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d604e8;
extern char DAT_142d60508;
extern char DAT_142d60528;
extern char DAT_142d60548;
extern char DAT_142d60568;
extern void FUN_141061480(Object* object);
extern void FUN_14105e2d0(void* part);
extern void FUN_1410606d0(void* part);
extern void FUN_14105eed0(void* part);
extern void FUN_14105fad0(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d7b0(Object* object) {
    FUN_141061480(object);
    FUN_14105e2d0(&object->field_08);
    FUN_1410606d0(&object->field_10);
    FUN_14105eed0(&object->field_18);
    FUN_14105fad0(&object->field_20);
    object->vtable = &DAT_142d604e8;
    object->field_08 = &DAT_142d60508;
    object->field_10 = &DAT_142d60528;
    object->field_18 = &DAT_142d60548;
    object->field_20 = &DAT_142d60568;
    return object;
}
}   // namespace f4m_14105d7b0

// @f4 0x14105d850
namespace f4m_14105d850 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e288;
extern char DAT_142d5e2a8;
extern char DAT_142d5e2c8;
extern char DAT_142d5e2e8;
extern char DAT_142d5e308;
extern void FUN_141061570(Object* object);
extern void FUN_14105e390(void* part);
extern void FUN_141060790(void* part);
extern void FUN_14105ef90(void* part);
extern void FUN_14105fb90(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d850(Object* object) {
    FUN_141061570(object);
    FUN_14105e390(&object->field_08);
    FUN_141060790(&object->field_10);
    FUN_14105ef90(&object->field_18);
    FUN_14105fb90(&object->field_20);
    object->vtable = &DAT_142d5e288;
    object->field_08 = &DAT_142d5e2a8;
    object->field_10 = &DAT_142d5e2c8;
    object->field_18 = &DAT_142d5e2e8;
    object->field_20 = &DAT_142d5e308;
    return object;
}
}   // namespace f4m_14105d850

// @f4 0x14105d8f0
namespace f4m_14105d8f0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d60b28;
extern char DAT_142d60b48;
extern char DAT_142d60b68;
extern char DAT_142d60b88;
extern char DAT_142d60ba8;
extern void FUN_141061660(Object* object);
extern void FUN_14105e450(void* part);
extern void FUN_141060850(void* part);
extern void FUN_14105f050(void* part);
extern void FUN_14105fc50(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d8f0(Object* object) {
    FUN_141061660(object);
    FUN_14105e450(&object->field_08);
    FUN_141060850(&object->field_10);
    FUN_14105f050(&object->field_18);
    FUN_14105fc50(&object->field_20);
    object->vtable = &DAT_142d60b28;
    object->field_08 = &DAT_142d60b48;
    object->field_10 = &DAT_142d60b68;
    object->field_18 = &DAT_142d60b88;
    object->field_20 = &DAT_142d60ba8;
    return object;
}
}   // namespace f4m_14105d8f0

// @f4 0x14105d990
namespace f4m_14105d990 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e8c8;
extern char DAT_142d5e8e8;
extern char DAT_142d5e908;
extern char DAT_142d5e928;
extern char DAT_142d5e948;
extern void FUN_141061750(Object* object);
extern void FUN_14105e510(void* part);
extern void FUN_141060910(void* part);
extern void FUN_14105f110(void* part);
extern void FUN_14105fd10(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105d990(Object* object) {
    FUN_141061750(object);
    FUN_14105e510(&object->field_08);
    FUN_141060910(&object->field_10);
    FUN_14105f110(&object->field_18);
    FUN_14105fd10(&object->field_20);
    object->vtable = &DAT_142d5e8c8;
    object->field_08 = &DAT_142d5e8e8;
    object->field_10 = &DAT_142d5e908;
    object->field_18 = &DAT_142d5e928;
    object->field_20 = &DAT_142d5e948;
    return object;
}
}   // namespace f4m_14105d990

// @f4 0x14105da30
namespace f4m_14105da30 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e5a8;
extern char DAT_142d5e5c8;
extern char DAT_142d5e5e8;
extern char DAT_142d5e608;
extern char DAT_142d5e628;
extern void FUN_141061840(Object* object);
extern void FUN_14105e5d0(void* part);
extern void FUN_1410609d0(void* part);
extern void FUN_14105f1d0(void* part);
extern void FUN_14105fdd0(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105da30(Object* object) {
    FUN_141061840(object);
    FUN_14105e5d0(&object->field_08);
    FUN_1410609d0(&object->field_10);
    FUN_14105f1d0(&object->field_18);
    FUN_14105fdd0(&object->field_20);
    object->vtable = &DAT_142d5e5a8;
    object->field_08 = &DAT_142d5e5c8;
    object->field_10 = &DAT_142d5e5e8;
    object->field_18 = &DAT_142d5e608;
    object->field_20 = &DAT_142d5e628;
    return object;
}
}   // namespace f4m_14105da30

// @f4 0x14105dad0
namespace f4m_14105dad0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d601c8;
extern char DAT_142d601e8;
extern char DAT_142d60208;
extern char DAT_142d60228;
extern char DAT_142d60248;
extern void FUN_141061930(Object* object);
extern void FUN_14105e690(void* part);
extern void FUN_141060a90(void* part);
extern void FUN_14105f290(void* part);
extern void FUN_14105fe90(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105dad0(Object* object) {
    FUN_141061930(object);
    FUN_14105e690(&object->field_08);
    FUN_141060a90(&object->field_10);
    FUN_14105f290(&object->field_18);
    FUN_14105fe90(&object->field_20);
    object->vtable = &DAT_142d601c8;
    object->field_08 = &DAT_142d601e8;
    object->field_10 = &DAT_142d60208;
    object->field_18 = &DAT_142d60228;
    object->field_20 = &DAT_142d60248;
    return object;
}
}   // namespace f4m_14105dad0

// @f4 0x14105db70
namespace f4m_14105db70 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5df68;
extern char DAT_142d5df88;
extern char DAT_142d5dfa8;
extern char DAT_142d5dfc8;
extern char DAT_142d5dfe8;
extern void FUN_141061a20(Object* object);
extern void FUN_14105e750(void* part);
extern void FUN_141060b50(void* part);
extern void FUN_14105f350(void* part);
extern void FUN_14105ff50(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* FUN_14105db70(Object* object) {
    FUN_141061a20(object);
    FUN_14105e750(&object->field_08);
    FUN_141060b50(&object->field_10);
    FUN_14105f350(&object->field_18);
    FUN_14105ff50(&object->field_20);
    object->vtable = &DAT_142d5df68;
    object->field_08 = &DAT_142d5df88;
    object->field_10 = &DAT_142d5dfa8;
    object->field_18 = &DAT_142d5dfc8;
    object->field_20 = &DAT_142d5dfe8;
    return object;
}
}   // namespace f4m_14105db70

// @f4 0x14105dc10
namespace f4m_14105dc10 {
extern char DAT_142d5fcc8;
extern char DAT_142d5fd08;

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

uint32_t FUN_14107fc10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105dc10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14107fc10();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5fcc8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5fd08;
    return object;
}
}   // namespace f4m_14105dc10

// @f4 0x14105dcd0
namespace f4m_14105dcd0 {
extern char DAT_142d5f9a8;
extern char DAT_142d5f9e8;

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

uint32_t FUN_14107fcd0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105dcd0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14107fcd0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f9a8;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f9e8;
    return object;
}
}   // namespace f4m_14105dcd0

// @f4 0x14105dd90
namespace f4m_14105dd90 {
extern char DAT_142d5f688;
extern char DAT_142d5f6c8;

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

uint32_t FUN_14107fd90();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105dd90(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14107fd90();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5f688;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5f6c8;
    return object;
}
}   // namespace f4m_14105dd90

// @f4 0x14105de50
namespace f4m_14105de50 {
extern char DAT_142d5ed28;
extern char DAT_142d5ed68;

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

uint32_t FUN_14107fe50();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105de50(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14107fe50();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5ed28;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ed68;
    return object;
}
}   // namespace f4m_14105de50

// @f4 0x14105df10
namespace f4m_14105df10 {
extern char DAT_142d5ea08;
extern char DAT_142d5ea48;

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

uint32_t FUN_14107ff10();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_14105df10(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_14107ff10();
    owner = object;
    key = id;
    object->vtable = &DAT_142d5ea08;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d5ea48;
    return object;
}
}   // namespace f4m_14105df10

// @f4 0x14105dfd0
namespace f4m_14105dfd0 {
struct CombatFactoryEntry;
struct CombatFactoryInsertContext {};
struct CombatFactoryTable
{
    CombatFactoryEntry* GetEntries() const
    {
        const size_t entriesOffset = 0x3018;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<CombatFactoryEntry* const*>(fields + entriesOffset);
    }
};

struct CombatFactoryManager
{
    void* vtable;
    CombatFactoryTable factories;
};

struct InvisibilityFactory
{
    const void* vtable;

    InvisibilityFactory* FUN_14105dfd0();
};

extern const void* const DAT_142d5f368[];
extern const void* const DAT_142d5f3a8[];

uint32_t FUN_14107ffd0();
CombatFactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(CombatFactoryTable* table, CombatFactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, InvisibilityFactory* const* factory, CombatFactoryInsertContext* context);
void FUN_14087a680(CombatFactoryTable* table);

inline uint32_t HashFactoryKey(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

InvisibilityFactory* InvisibilityFactory::FUN_14105dfd0()
{
    const uint32_t factoryKey = FUN_14107ffd0();
    const uint32_t key = factoryKey;
    InvisibilityFactory* factory = this;
    vtable = DAT_142d5f368;
    CombatFactoryTable* table = &FUN_140879650()->factories;
    const uint32_t hash = HashFactoryKey(factoryKey);
    CombatFactoryInsertContext context;
    while (!FUN_14085b100(table, table->GetEntries(), hash, &key, &factory, &context))
    {
        FUN_14087a680(table);
    }
    vtable = DAT_142d5f3a8;
    return this;
}
}   // namespace f4m_14105dfd0
