// src/f4staging/f4blk_1408a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x1408a9010
namespace f4m_1408a9010 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64 {
    uint64_t key;            // 00
    void* value;             // 08
    ScatterEntryU64* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and pointer values).
struct ScatterTableU64 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool FUN_1408a9010(ScatterTableU64* table, const uint64_t* key, void** value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    ScatterEntryU64* found = 0;
    if (table->entries) {
        ScatterEntryU64* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_1408a9010

// @f4 0x1408a90b0
namespace f4m_1408a90b0 {
extern uint32_t DAT_145a5cce4;
extern const char DAT_142d0e510[];
extern uint32_t DAT_145a5cce0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408a90b0()
{
    if ((DAT_145a5cce4 & 1) == 0) {
        DAT_145a5cce4 |= 1;
        DAT_145a5cce0 = FUN_14108a550(DAT_142d0e510);
    }
    return DAT_145a5cce0;
}
}   // namespace f4m_1408a90b0

// @f4 0x1408a9130
namespace f4m_1408a9130 {
// BSTScatterTableEntry<BSFixedString, CombatBehaviorTree*>: one slot of the hash table.
struct BSFixedStringCombatBehaviorTreeEntry {
    void* key;
    void* value;
    BSFixedStringCombatBehaviorTreeEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values CombatBehaviorTree*: the counts of a hash table.
struct BSFixedStringCombatBehaviorTreeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCombatBehaviorTreeEntry* GetNewEntry(BSFixedStringCombatBehaviorTreeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCombatBehaviorTreeEntry* BSFixedStringCombatBehaviorTreeEntryKernel::GetNewEntry(BSFixedStringCombatBehaviorTreeEntry* entries)
{
    BSFixedStringCombatBehaviorTreeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1408a9130

// @f4 0x1408a9290
namespace f4m_1408a9290 {
struct Record_1408a9290 { unsigned char unknown[0x98]; unsigned count; };

bool FUN_1408a9290(const Record_1408a9290* self)
{
    return self->count > 0;
}
}   // namespace f4m_1408a9290

// @f4 0x1408a92a0
namespace f4m_1408a92a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1408a92a0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a92a0

// @f4 0x1408a92d0
namespace f4m_1408a92d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1408a92d0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a92d0

// @f4 0x1408a9300
namespace f4m_1408a9300 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1408a9300(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a9300

// @f4 0x1408a9330
namespace f4m_1408a9330 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1408a9330(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a9330

// @f4 0x1408a9360
namespace f4m_1408a9360 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1408a9360(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a9360

// @f4 0x1408a9390
namespace f4m_1408a9390 {
// Does nothing (an empty override or callback).
void FUN_1408a9390()
{
}
}   // namespace f4m_1408a9390

// @f4 0x1408a93a0
namespace f4m_1408a93a0 {
// Does nothing (an empty override or callback).
void FUN_1408a93a0()
{
}
}   // namespace f4m_1408a93a0

// @f4 0x1408a93b0
namespace f4m_1408a93b0 {
// Does nothing (an empty override or callback).
void FUN_1408a93b0()
{
}
}   // namespace f4m_1408a93b0

// @f4 0x1408a93c0
namespace f4m_1408a93c0 {
// A holder of package-style state. Only the state at +0x34 is read here, and it is read two ways:
// as the single flag bit that gates the answer, and as a whole word, so the byte and the word are
// the same storage.
struct StateHolder {
    unsigned char pad_00[0x34];  // +0x00: nothing outside the state is read here
    union {
        unsigned char byte;      // +0x34, seen a byte at a time
        unsigned int word;       // +0x34, seen as a whole
    };
};

// True while the gate bit (bit 0) is set and the bit above it (bit 14) is clear.
bool FUN_1408a93c0(const StateHolder* holder)
{
    if ((holder->byte & 1) != 0) {
        bool vetoed = ((holder->word >> 14) & 1) != 0;

        if (!vetoed) {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1408a93c0

// @f4 0x1408a93e0
namespace f4m_1408a93e0 {
// src: reasoned name. An object with a uint8_t field at +0x2d.
struct FieldHolder_u8_2d {
    char unk00[0x2d];
    uint8_t field;  // 2d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1408a93e0(const FieldHolder_u8_2d* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a93e0

// @f4 0x1408a93f0
namespace f4m_1408a93f0 {
unsigned FUN_1408a93f0(unsigned* values) {
    return values[8] & 1u;
}
}   // namespace f4m_1408a93f0

// @f4 0x1408a9400
namespace f4m_1408a9400 {
unsigned FUN_1408a9400(unsigned* values) {
    return values[11] & 1u;
}
}   // namespace f4m_1408a9400

// @f4 0x1408a9410
namespace f4m_1408a9410 {
// src: reasoned name. An object with a void* field at +0xb0.
struct FieldHolder_ptr_b0 {
    char unk00[0xb0];
    void* field;  // b0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408a9410(const FieldHolder_ptr_b0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a9410

// @f4 0x1408a9420
namespace f4m_1408a9420 {
// src: reasoned name. An object with a float field at +0x1c8.
struct FieldHolder_f32_1c8 {
    char unk00[0x1c8];
    float field;  // 1c8
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_1408a9420(const FieldHolder_f32_1c8* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a9420

// @f4 0x1408a9430
namespace f4m_1408a9430 {
// src: reasoned name. A request's flags word at +0x34.
struct RequestFlags34 {
    char unk00[0x34];
    uint32_t flags;  // 34
};

// Whether flag bit 1 is clear.
inline bool IsNotFinished(RequestFlags34* request)
{
    return !((request->flags >> 1) & 1);
}

// Whether flag bit 14 (paused) is set.
inline bool IsPaused(uint32_t flags)
{
    return (flags >> 14) & 1;
}

// Whether flag bit 4 (failed) is set.
inline bool HasFailed(uint32_t flags)
{
    return (flags >> 4) & 1;
}

// src: reasoned name. Whether the request is started (bit 0) and neither finished (bit 1), paused (bit 14) nor
// failed (bit 4).
bool FUN_1408a9430(RequestFlags34* request)
{
    uint32_t flags = request->flags;
    if (IsNotFinished(request) && (flags & 1) && !IsPaused(flags) && !HasFailed(flags)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408a9430

// @f4 0x1408a9460
namespace f4m_1408a9460 {
// src: reasoned name. An owner with an embedded member at +0x18.
struct MemberOwner18 {
    char unk00[0x18];
    char member[1];  // 18
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408a9460(MemberOwner18* owner)
{
    return owner->member;
}
}   // namespace f4m_1408a9460

// @f4 0x1408a9470
namespace f4m_1408a9470 {
unsigned FUN_1408a9470(unsigned* value)
{
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_1408a9470

// @f4 0x1408a9480
namespace f4m_1408a9480 {
unsigned FUN_1408a9480(unsigned* value)
{
    return *value & 0x7FFFFFFFu;
}
}   // namespace f4m_1408a9480

// @f4 0x1408a9490
namespace f4m_1408a9490 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1408a9490(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a9490

// @f4 0x1408a94a0
namespace f4m_1408a94a0 {
// FUN_1408a94a0: returns the 32-bit handle at +0x68 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1408a94a0 {
    Handle_1408a94a0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1408a94a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint32_t handle;  // 68

    Handle_1408a94a0 FUN_1408a94a0();
};

Handle_1408a94a0 Object_1408a94a0::FUN_1408a94a0()
{
    return Handle_1408a94a0(handle);
}
}   // namespace f4m_1408a94a0

// @f4 0x1408a94b0
namespace f4m_1408a94b0 {
// src: reasoned name. An owner with an embedded member at +0x30.
struct MemberOwner30 {
    char unk00[0x30];
    char member[1];  // 30
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408a94b0(MemberOwner30* owner)
{
    return owner->member;
}
}   // namespace f4m_1408a94b0

// @f4 0x1408a94c0
namespace f4m_1408a94c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1408a94c0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1408a94c0();
};

void* Cls1408a94c0::FUN_1408a94c0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1408a94c0

// @f4 0x1408a94e0
namespace f4m_1408a94e0 {
// src: reasoned name. An object with a uint32_t field at +0x1d0.
struct FieldHolder_u32_1d0 {
    char unk00[0x1d0];
    uint32_t field;  // 1d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1408a94e0(const FieldHolder_u32_1d0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a94e0

// @f4 0x1408a94f0
namespace f4m_1408a94f0 {
// src: reasoned name. An owner with an embedded member at +0x70.
struct MemberOwner70 {
    char unk00[0x70];
    char member[1];  // 70
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408a94f0(MemberOwner70* owner)
{
    return owner->member;
}
}   // namespace f4m_1408a94f0

// @f4 0x1408a9500
namespace f4m_1408a9500 {
// src: reasoned name. An object with a uint8_t field at +0x2c.
struct FieldHolder_u8_2c {
    char unk00[0x2c];
    uint8_t field;  // 2c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1408a9500(const FieldHolder_u8_2c* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a9500

// @f4 0x1408a9510
namespace f4m_1408a9510 {
// src: reasoned name. An object with a flags word at +0x2c.
struct FlagsAt2c {
    char unk00[0x2c];
    uint32_t flags;  // 2c
};

// src: reasoned name (one instance of a flag-test template). 1 when bit 1 of the flags is clear.
uint32_t FUN_1408a9510(const FlagsAt2c* object)
{
    return (uint8_t)~(object->flags >> 1) & 1;
}
}   // namespace f4m_1408a9510

// @f4 0x1408a9520
namespace f4m_1408a9520 {
// src: reasoned name. The fields this function touches.
struct Record_1408a9520 {
    float first;  // 0
    float second;  // 4
};

// src: reasoned name. Returns the sum of the two floats.
float FUN_1408a9520(const Record_1408a9520* record)
{
    return record->second + record->first;
}
}   // namespace f4m_1408a9520

// @f4 0x1408a9530
namespace f4m_1408a9530 {
// FUN_1408a9530: returns the 32-bit handle at +0x250 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1408a9530 {
    Handle_1408a9530(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1408a9530 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint32_t handle;  // 250

    Handle_1408a9530 FUN_1408a9530();
};

Handle_1408a9530 Object_1408a9530::FUN_1408a9530()
{
    return Handle_1408a9530(handle);
}
}   // namespace f4m_1408a9530

// @f4 0x1408a9540
namespace f4m_1408a9540 {
extern uint32_t DAT_145a5ccf4;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1408a9540()
{
    return DAT_145a5ccf4;
}
}   // namespace f4m_1408a9540

// @f4 0x1408a9550
namespace f4m_1408a9550 {
extern uint32_t DAT_145a5ccf0;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1408a9550()
{
    return DAT_145a5ccf0;
}
}   // namespace f4m_1408a9550

// @f4 0x1408a9560
namespace f4m_1408a9560 {
extern uint32_t DAT_145a5ccec;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1408a9560()
{
    return DAT_145a5ccec;
}
}   // namespace f4m_1408a9560

// @f4 0x1408a9570
namespace f4m_1408a9570 {
extern uint32_t DAT_145a5cce8;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1408a9570()
{
    return DAT_145a5cce8;
}
}   // namespace f4m_1408a9570

// @f4 0x1408a9580
namespace f4m_1408a9580 {
bool FUN_1408a9580(unsigned* flags, uint32_t mask)
{
    return (flags[11] & mask) != 0;
}
}   // namespace f4m_1408a9580

// @f4 0x1408a9590
namespace f4m_1408a9590 {
// src: reasoned name. An object with a uint8_t field at +0x6d.
struct FieldHolder_u8_6d {
    char unk00[0x6d];
    uint8_t field;  // 6d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1408a9590(const FieldHolder_u8_6d* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a9590

// @f4 0x1408a95a0
namespace f4m_1408a95a0 {
// src: reasoned name. An owner with an embedded member at +0x4c.
struct MemberOwner4c {
    char unk00[0x4c];
    char member[1];  // 4c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408a95a0(MemberOwner4c* owner)
{
    return owner->member;
}
}   // namespace f4m_1408a95a0

// @f4 0x1408a95b0
namespace f4m_1408a95b0 {
// src: reasoned name. An object with a uint8_t field at +0x18c.
struct FieldHolder_u8_18c {
    char unk00[0x18c];
    uint8_t field;  // 18c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1408a95b0(const FieldHolder_u8_18c* holder)
{
    return holder->field;
}
}   // namespace f4m_1408a95b0

// @f4 0x1408a95c0
namespace f4m_1408a95c0 {
// src: PC_PDB_2019 0x1408a95c0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAIWorldLocation>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IAIWorldLocation;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143755ad0;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
class CombatBehaviorTreeManager {
public:
 CombatBehaviorTreeManager():uiCapacity(0),uiFree(0),uiGood(0),pSentinel(&DAT_143755ad0),pEntries(0){}
 ~CombatBehaviorTreeManager();
 uint64_t field00; uint32_t field08,uiCapacity,uiFree,uiGood;
 void* pSentinel; uint64_t field20; void* pEntries;
};
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef CombatBehaviorTreeManager CombatManager;

extern unsigned int DAT_145a5cd18;
extern uint32_t DAT_145a5cd50;
extern CombatManager DAT_145a5cd20;
void FUN_142bc5930();

template <>
CombatManager& BSTSingletonImplicit<CombatManager>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a5cd18;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a5cd18, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a5cd18;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a5cd50 & 1))
    {
        DAT_145a5cd50 |= 1;
        new (&DAT_145a5cd20) CombatManager;
        atexit(FUN_142bc5930);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a5cd18 = 2;
    }
    return DAT_145a5cd20;
}
}   // namespace f4m_1408a95c0

// @f4 0x1408a9920
namespace f4m_1408a9920 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x180-byte elements.
void FUN_1408a9920(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(owner->store, first, second, third, fourth, fifth, 0x180);
}
}   // namespace f4m_1408a9920

// @f4 0x1408a9950
namespace f4m_1408a9950 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void FUN_141b11a60(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x180-byte elements.
void FUN_1408a9950(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11a60(store, first, second, third, fourth, fifth, 0x180);
}
}   // namespace f4m_1408a9950

// @f4 0x1408a9980
namespace f4m_1408a9980 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1408a9f20(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1408a9980();
};

void BSTScatterTable::FUN_1408a9980() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1408a9f20(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1408a9980

// @f4 0x1408a9af0
namespace f4m_1408a9af0 {
void FUN_1408a9af0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1408a9af0

// @f4 0x1408a9b50
namespace f4m_1408a9b50 {
void FUN_1408a9b50(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1408a9b50

// @f4 0x1408a9bb0
namespace f4m_1408a9bb0 {
void FUN_1408a9bb0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1408a9bb0

// @f4 0x1408a9c10
namespace f4m_1408a9c10 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatArea : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>
struct NiPointerCombatAreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9c10
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatAreaArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatArea>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatArea>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatArea>));
        size -= count;
    }
}
}   // namespace f4m_1408a9c10

// @f4 0x1408a9cf0
namespace f4m_1408a9cf0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>
struct NiPointerCombatObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9cf0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatObjectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatObject>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatObject>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatObject>));
        size -= count;
    }
}
}   // namespace f4m_1408a9cf0

// @f4 0x1408a9dd0
namespace f4m_1408a9dd0 {
// FUN_1408a9dd0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1408a9dd0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1408a3fb0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1408a9dd0
{
	void*           vtbl;   // 00
	Table_1408a9dd0 table;  // 08

	void FUN_1408a9dd0(void* const& a_key, void* a_value);
};
void Owner_1408a9dd0::FUN_1408a9dd0(void* const& a_key, void* a_value)
{
	Table_1408a9dd0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1408a3fb0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1408a9dd0

// @f4 0x1408a9e30
namespace f4m_1408a9e30 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1408a3fb0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1408a9e30(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1408a3fb0(a, b, c, d, &value);
}
}   // namespace f4m_1408a9e30

// @f4 0x1408a9e60
namespace f4m_1408a9e60 {
// FUN_1408a9e60: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1408a9e60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1408a3fb0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1408a9e60(void* const& a_key, void* a_value);
};

void Table_1408a9e60::FUN_1408a9e60(void* const& a_key, void* a_value)
{
	Table_1408a9e60* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1408a3fb0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1408a9e60

// @f4 0x1408a9ed0
namespace f4m_1408a9ed0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // grows the block to hold the count

// src: reasoned name (one instance of a template). Makes room for count items of 0x18 bytes, passing the current
// capacity with the allocator functor.
void FUN_1408a9ed0(SmallArray180* array, uint32_t count)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180> > allocator(array);
    FUN_141b10f40(array, allocator, capacity, count, 0x18);
}
}   // namespace f4m_1408a9ed0

// @f4 0x1408a9f20
namespace f4m_1408a9f20 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_1408a9f20(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1408a9130(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1408a9f20(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1408a9130(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1408a9f20
