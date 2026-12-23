// src/f4staging/f4blk_141d80000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d805c0
namespace f4m_141d805c0 {
// The entry selected by the owner's current cursor carries the index of a record.
struct RecordEntry {
    uint32_t unused0;
    uint32_t unused1;
    uint32_t unused2;
    uint32_t recordIndex;
    uint8_t remainder[0x50];
};

// Records hold a value used as the divisor.
struct Record {
    float unused;
    float value;
    uint8_t remainder[0x68];
};

// Opaque table owner; only the table pointer and the cursor are read here.
struct RecordTable {
    uint8_t opaque[0x100];
};

struct RecordOwner {
    uint8_t padding[0x20];
    RecordTable* table;
    uint32_t cursor;
};

extern "C" {
RecordEntry* FUN_141d83fb0(RecordTable* table, uint32_t index);
Record* FUN_141d83fd0(RecordTable* table, uint32_t index);

// Returns the reciprocal of the selected record's value, or zero when the
// cursor, the record or the value is not usable.
float FUN_141d805c0(RecordOwner* owner)
{
    float result = 0.0f;
    uint32_t cursor = owner->cursor;
    RecordEntry* entry = FUN_141d83fb0(owner->table, cursor);
    uint32_t recordIndex = entry->recordIndex;
    if (recordIndex != 0x7fffffffu) {
        Record* record = FUN_141d83fd0(owner->table, recordIndex);
        if (record->value > 0.0f) {
            record = FUN_141d83fd0(owner->table, entry->recordIndex);
            result = 1.0f / record->value;
        }
    }
    return result;
}
}
}   // namespace f4m_141d805c0
