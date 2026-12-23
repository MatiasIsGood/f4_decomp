// src/f4staging/f4blk_141070000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141079040
namespace f4m_141079040 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d623e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079040(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d623e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079040

// @f4 0x1410790f0
namespace f4m_1410790f0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d60ee8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410790f0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d60ee8;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410790f0

// @f4 0x1410791a0
namespace f4m_1410791a0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d638e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410791a0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d638e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410791a0

// @f4 0x141079250
namespace f4m_141079250 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d635e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079250(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d635e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079250

// @f4 0x141079300
namespace f4m_141079300 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d614e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079300(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d614e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079300

// @f4 0x1410793b0
namespace f4m_1410793b0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63be8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410793b0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63be8;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410793b0

// @f4 0x141079460
namespace f4m_141079460 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61ae8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079460(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61ae8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079460

// @f4 0x141079510
namespace f4m_141079510 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d617e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079510(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d617e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079510

// @f4 0x1410795c0
namespace f4m_1410795c0 {
// CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>
// virtual slot 10: duplicates the item into thread scrap storage.
// src: RTTI owner from pack.json; allocator state and vtables from the shared symbol map.

extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;   // ??_7CombatInventoryItemMagic@@6B@
extern char DAT_142d632e8;   // ??_7?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterTargetEffect@@@@6B@
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
void FUN_14104da80(void* dst, const void* src);
}

struct FourBytePair {
    uint32_t lo;
    uint32_t hi;
};

struct CombatMagicItem {
    void* vtable;               // +0x00
    uint64_t unk08;             // +0x08
    uint64_t unk10;             // +0x10
    uint64_t unk18;             // +0x18
    uint64_t unk20;             // +0x20
    uint64_t unk28;             // +0x28
    uint64_t unk30;             // +0x30
    void*    field38;           // +0x38
    uint32_t field40;           // +0x40
    uint32_t field44;           // +0x44
    uint32_t field48;           // +0x48
    FourBytePair field4c;       // +0x4c
};

void* FUN_1410795c0(CombatMagicItem* item)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CombatMagicItem* copy = (CombatMagicItem*)FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatMagicItem), 0, false);
    if (copy) {
        FUN_14104da80(copy, item);
        copy->vtable = &DAT_142d5c768;
        copy->field38 = item->field38;
        copy->field40 = item->field40;
        copy->field44 = item->field44;
        copy->field48 = item->field48;
        copy->field4c = item->field4c;
        copy->vtable = &DAT_142d632e8;
        return copy;
    }
    return 0;
}
}   // namespace f4m_1410795c0

// @f4 0x141079670
namespace f4m_141079670 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d611e8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079670(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d611e8;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079670

// @f4 0x141079720
namespace f4m_141079720 {
struct InventoryRecord;
struct InventoryExtraData;
struct MagicItem;
struct MemoryManager;

struct CombatInventoryItem {
    const void* dispatch;
    int32_t references;
    InventoryRecord* item;
    InventoryExtraData* extraData;
    uint32_t count;
    float score;
    void* selectedTarget;
    uint32_t state;
};

struct MagicUseState {
    uint32_t flags;
    uint32_t useCount;
};

struct ArmorStaffItem {
    CombatInventoryItem base;
    MagicItem* effect;
    uint32_t category;
    uint32_t castingState;
    uint32_t effectState;
    MagicUseState use;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142d5c768[];
extern const void* DAT_142d62e68[];

void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
CombatInventoryItem* FUN_14104da80(CombatInventoryItem*, const CombatInventoryItem*);

ArmorStaffItem* FUN_141079720(const ArmorStaffItem* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    ArmorStaffItem* item = static_cast<ArmorStaffItem*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ArmorStaffItem), 0, false));
    if (item) {
        FUN_14104da80(&item->base, &source->base);
        item->base.dispatch = DAT_142d5c768;
        item->effect = source->effect;
        item->category = source->category;
        item->castingState = source->castingState;
        item->effectState = source->effectState;
        item->use = source->use;
        item->base.dispatch = DAT_142d62e68;
        return item;
    }
    return nullptr;
}
}   // namespace f4m_141079720

// @f4 0x1410797d0
namespace f4m_1410797d0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62b68;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410797d0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62b68;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410797d0

// @f4 0x141079880
namespace f4m_141079880 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62868;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079880(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62868;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079880

// @f4 0x141079930
namespace f4m_141079930 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61f68;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079930(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61f68;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079930

// @f4 0x1410799e0
namespace f4m_1410799e0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61c68;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_1410799e0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61c68;
        return object;
    }
    return 0;
}


}   // namespace f4m_1410799e0

// @f4 0x141079a90
namespace f4m_141079a90 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d62568;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079a90(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d62568;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079a90

// @f4 0x141079b40
namespace f4m_141079b40 {
// A combat inventory magic item specialized to a staff and a light caster; only the
// fields the copy constructor touches.  src: RTTI (class key, virtual slot 10)
struct CombatInventoryItemMagicT_StaffLight
{
    void* vtable;                     // 0x00
    unsigned char subobject08[0x30];  // 0x08
    void* field38;                    // 0x38
    uint32_t field40;                 // 0x40
    uint32_t field44;                 // 0x44
    uint32_t field48;                 // 0x48
    uint32_t tail[2];                 // 0x4c

    CombatInventoryItemMagicT_StaffLight* Clone() const;
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" unsigned char DAT_142d5c768[];  // src: RTTI - CombatInventoryItemMagic vtable
extern "C" unsigned char DAT_142d62268[];  // src: RTTI - the derived vtable
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);
extern "C" void FUN_14104da80(void* object, const void* source);

// Allocates a block from the engine heap (the debug check reports an unexpected
// heap state first).  src: reasoned name
inline void* AllocBlock(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
}

// Copy-constructs a new item in a heap block and returns it.
// src: RTTI (class key, virtual slot 10)
CombatInventoryItemMagicT_StaffLight* CombatInventoryItemMagicT_StaffLight::Clone() const
{
    CombatInventoryItemMagicT_StaffLight* copy =
        (CombatInventoryItemMagicT_StaffLight*)AllocBlock(sizeof(*this));
    if (copy)
    {
        FUN_14104da80(copy, this);
        copy->vtable = DAT_142d5c768;
        copy->field38 = this->field38;
        copy->field40 = this->field40;
        copy->field44 = this->field44;
        copy->field48 = this->field48;
        memcpy(copy->tail, this->tail, sizeof(copy->tail));
        copy->vtable = DAT_142d62268;
        return copy;
    }
    return 0;
}
}   // namespace f4m_141079b40

// @f4 0x141079bf0
namespace f4m_141079bf0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d60d68;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079bf0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d60d68;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079bf0

// @f4 0x141079ca0
namespace f4m_141079ca0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63768;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079ca0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63768;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079ca0

// @f4 0x141079d50
namespace f4m_141079d50 {
extern char DAT_142d5c768[];
extern char DAT_142d63468[];
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(void* state, uint32_t* flag);
extern void* FUN_141b0efd0(void* state, uint32_t size, uint32_t align, uint32_t flags);
extern void FUN_14104da80(void* self, const void* source);

struct DwordPair {
    uint32_t low;
    uint32_t high;
};

struct CombatInventoryItemMagic {
    void* vtable;
    uint8_t reserved08[0x30];
    uint64_t field38;
    uint32_t field40;
    uint32_t field44;
    uint32_t field48;
    DwordPair field4C;
};

// Returns a copy of this object in a freshly allocated block of the same size.
CombatInventoryItemMagic* FUN_141079d50(CombatInventoryItemMagic* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    CombatInventoryItemMagic* copy =
        static_cast<CombatInventoryItemMagic*>(FUN_141b0efd0(DAT_1438cc980, 0x58, 0, 0));
    if (copy != nullptr) {
        FUN_14104da80(copy, self);
        copy->vtable = DAT_142d5c768;
        copy->field38 = self->field38;
        copy->field40 = self->field40;
        copy->field44 = self->field44;
        copy->field48 = self->field48;
        copy->field4C = self->field4C;
        copy->vtable = DAT_142d63468;
        return copy;
    }
    return copy;
}
}   // namespace f4m_141079d50

// @f4 0x141079e00
namespace f4m_141079e00 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61368;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079e00(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61368;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079e00

// @f4 0x141079eb0
namespace f4m_141079eb0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63a68;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079eb0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63a68;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079eb0

// @f4 0x141079f60
namespace f4m_141079f60 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61968;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_141079f60(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61968;
        return object;
    }
    return 0;
}


}   // namespace f4m_141079f60
