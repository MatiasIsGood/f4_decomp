// src/f4staging/f4blk_140580000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140587000
namespace f4m_140587000 {
struct Item_140587000 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587000 {
    uint64_t key;
    uint64_t val;
    Entry_140587000* next;
};

extern "C" {
    Entry_140587000* FUN_140584e70(void* table, Entry_140587000* entries);
}

struct Table_140587000 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587000* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587000(Entry_140587000* entries, uint32_t hash, const Item_140587000& item);
};

bool Table_140587000::Insert_140587000(Entry_140587000* entries, uint32_t hash, const Item_140587000& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587000* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587000* spare = FUN_140584e70(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587000* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587000* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587000), slot, sizeof(Entry_140587000));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587000), &item, sizeof(Item_140587000));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587000

// @f4 0x140587150
namespace f4m_140587150 {
struct Item_140587150 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587150 {
    uint64_t key;
    uint64_t val;
    Entry_140587150* next;
};

extern "C" {
    Entry_140587150* FUN_140584ed0(void* table, Entry_140587150* entries);
}

struct Table_140587150 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587150* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587150(Entry_140587150* entries, uint32_t hash, const Item_140587150& item);
};

bool Table_140587150::Insert_140587150(Entry_140587150* entries, uint32_t hash, const Item_140587150& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587150* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587150* spare = FUN_140584ed0(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587150* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587150* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587150), slot, sizeof(Entry_140587150));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587150), &item, sizeof(Item_140587150));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587150

// @f4 0x1405872a0
namespace f4m_1405872a0 {
struct Item_1405872a0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405872a0 {
    uint64_t key;
    uint64_t val;
    Entry_1405872a0* next;
};

extern "C" {
    Entry_1405872a0* FUN_140584f30(void* table, Entry_1405872a0* entries);
}

struct Table_1405872a0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405872a0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405872a0(Entry_1405872a0* entries, uint32_t hash, const Item_1405872a0& item);
};

bool Table_1405872a0::Insert_1405872a0(Entry_1405872a0* entries, uint32_t hash, const Item_1405872a0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405872a0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405872a0* spare = FUN_140584f30(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405872a0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405872a0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405872a0), slot, sizeof(Entry_1405872a0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405872a0), &item, sizeof(Item_1405872a0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405872a0

// @f4 0x1405873f0
namespace f4m_1405873f0 {
struct Item_1405873f0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405873f0 {
    uint64_t key;
    uint64_t val;
    Entry_1405873f0* next;
};

extern "C" {
    Entry_1405873f0* FUN_140584f90(void* table, Entry_1405873f0* entries);
}

struct Table_1405873f0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405873f0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405873f0(Entry_1405873f0* entries, uint32_t hash, const Item_1405873f0& item);
};

bool Table_1405873f0::Insert_1405873f0(Entry_1405873f0* entries, uint32_t hash, const Item_1405873f0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405873f0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405873f0* spare = FUN_140584f90(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405873f0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405873f0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405873f0), slot, sizeof(Entry_1405873f0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405873f0), &item, sizeof(Item_1405873f0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405873f0

// @f4 0x140587540
namespace f4m_140587540 {
struct Item_140587540 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587540 {
    uint64_t key;
    uint64_t val;
    Entry_140587540* next;
};

extern "C" {
    Entry_140587540* FUN_140584ff0(void* table, Entry_140587540* entries);
}

struct Table_140587540 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587540* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587540(Entry_140587540* entries, uint32_t hash, const Item_140587540& item);
};

bool Table_140587540::Insert_140587540(Entry_140587540* entries, uint32_t hash, const Item_140587540& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587540* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587540* spare = FUN_140584ff0(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587540* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587540* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587540), slot, sizeof(Entry_140587540));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587540), &item, sizeof(Item_140587540));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587540

// @f4 0x140587690
namespace f4m_140587690 {
struct Item_140587690 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140587690 {
    uint64_t key;
    uint64_t val;
    Entry_140587690* next;
};

extern "C" {
    Entry_140587690* FUN_140585050(void* table, Entry_140587690* entries);
}

struct Table_140587690 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140587690* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140587690(Entry_140587690* entries, uint32_t hash, const Item_140587690& item);
};

bool Table_140587690::Insert_140587690(Entry_140587690* entries, uint32_t hash, const Item_140587690& item) {
    bool inserted = false;
    if (entries) {
        Entry_140587690* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140587690* spare = FUN_140585050(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140587690* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140587690* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140587690), slot, sizeof(Entry_140587690));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140587690), &item, sizeof(Item_140587690));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140587690

// @f4 0x1405877e0
namespace f4m_1405877e0 {
struct Item_1405877e0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_1405877e0 {
    uint64_t key;
    uint64_t val;
    Entry_1405877e0* next;
};

extern "C" {
    Entry_1405877e0* FUN_1405850b0(void* table, Entry_1405877e0* entries);
}

struct Table_1405877e0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_1405877e0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_1405877e0(Entry_1405877e0* entries, uint32_t hash, const Item_1405877e0& item);
};

bool Table_1405877e0::Insert_1405877e0(Entry_1405877e0* entries, uint32_t hash, const Item_1405877e0& item) {
    bool inserted = false;
    if (entries) {
        Entry_1405877e0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_1405877e0* spare = FUN_1405850b0(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_1405877e0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_1405877e0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_1405877e0), slot, sizeof(Entry_1405877e0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_1405877e0), &item, sizeof(Item_1405877e0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1405877e0

// @f4 0x140587930
namespace f4m_140587930 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_1405801c0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585a40(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587930(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_1405801c0(table, table->entries, hash, key, value, &slot)) {
        FUN_140585a40(table);
    }
}
}   // namespace f4m_140587930

// @f4 0x1405879c0
namespace f4m_1405879c0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580340(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585b50(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_1405879c0(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580340(table, table->entries, hash, key, value, &slot)) {
        FUN_140585b50(table);
    }
}
}   // namespace f4m_1405879c0

// @f4 0x140587a50
namespace f4m_140587a50 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_1405804c0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585c60(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587a50(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_1405804c0(table, table->entries, hash, key, value, &slot)) {
        FUN_140585c60(table);
    }
}
}   // namespace f4m_140587a50

// @f4 0x140587ae0
namespace f4m_140587ae0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580640(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585d70(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587ae0(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580640(table, table->entries, hash, key, value, &slot)) {
        FUN_140585d70(table);
    }
}
}   // namespace f4m_140587ae0

// @f4 0x140587b70
namespace f4m_140587b70 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_1405807c0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585e80(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587b70(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_1405807c0(table, table->entries, hash, key, value, &slot)) {
        FUN_140585e80(table);
    }
}
}   // namespace f4m_140587b70

// @f4 0x140587c00
namespace f4m_140587c00 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580940(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_140585f90(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587c00(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580940(table, table->entries, hash, key, value, &slot)) {
        FUN_140585f90(table);
    }
}
}   // namespace f4m_140587c00

// @f4 0x140587c90
namespace f4m_140587c90 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580ac0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1405860a0(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587c90(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580ac0(table, table->entries, hash, key, value, &slot)) {
        FUN_1405860a0(table);
    }
}
}   // namespace f4m_140587c90

// @f4 0x140587d20
namespace f4m_140587d20 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580c40(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1405861b0(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587d20(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580c40(table, table->entries, hash, key, value, &slot)) {
        FUN_1405861b0(table);
    }
}
}   // namespace f4m_140587d20

// @f4 0x140587db0
namespace f4m_140587db0 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580dc0(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1405862c0(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587db0(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580dc0(table, table->entries, hash, key, value, &slot)) {
        FUN_1405862c0(table);
    }
}
}   // namespace f4m_140587db0

// @f4 0x140587e40
namespace f4m_140587e40 {
struct Table {
    char header[0x20];
    void* entries;
};

bool FUN_140580f40(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void FUN_1405863d0(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void FUN_140587e40(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!FUN_140580f40(table, table->entries, hash, key, value, &slot)) {
        FUN_1405863d0(table);
    }
}
}   // namespace f4m_140587e40
