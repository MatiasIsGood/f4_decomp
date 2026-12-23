// src/f4staging/f4blk_1408c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x1408ce2e0
namespace f4m_1408ce2e0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408ce2e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ce2e0

// @f4 0x1408ce360
namespace f4m_1408ce360 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408ce360(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ce360

// @f4 0x1408ce3f0
namespace f4m_1408ce3f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408ce3f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408ce3f0

// @f4 0x1408ce410
namespace f4m_1408ce410 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1408ce410(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408ce410

// @f4 0x1408ce460
namespace f4m_1408ce460 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408ce460 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408ce460 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408ce460* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1408ce460* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408ce460(void* context, Entry1408ce460** item)
{
    EntryManager1408ce460* manager = DAT_1438ccfd0;
    Entry1408ce460* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408ce460

// @f4 0x1408ce4b0
namespace f4m_1408ce4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408ce4b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408ce4b0

// @f4 0x1408ce510
namespace f4m_1408ce510 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_2C {
    char bytes[0xa0];

    BlockA0_2C* FUN_1408ce510(const void* source);
};

// Copies 0x2c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_2C* BlockA0_2C::FUN_1408ce510(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x2c);
    return this;
}
}   // namespace f4m_1408ce510

// @f4 0x1408ce540
namespace f4m_1408ce540 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_80 {
    char bytes[0xa0];

    BlockA0_80* FUN_1408ce540(const void* source);
};

// Copies 0x80 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_80* BlockA0_80::FUN_1408ce540(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x80);
    return this;
}
}   // namespace f4m_1408ce540

// @f4 0x1408ce570
namespace f4m_1408ce570 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_34 {
    char bytes[0xa0];

    BlockA0_34* FUN_1408ce570(const void* source);
};

// Copies 0x34 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_34* BlockA0_34::FUN_1408ce570(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x34);
    return this;
}
}   // namespace f4m_1408ce570

// @f4 0x1408ce5a0
namespace f4m_1408ce5a0 {
// src: reasoned name. A 0xa0-byte record whose first 0x38 bytes are copied from a smaller source.
struct BlockA0 {
    char bytes[0xa0];

    BlockA0* FUN_1408ce5a0(const void* source);
};

// Copies 0x38 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0* BlockA0::FUN_1408ce5a0(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x38);
    return this;
}
}   // namespace f4m_1408ce5a0

// @f4 0x1408ce5d0
namespace f4m_1408ce5d0 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_30 {
    char bytes[0xa0];

    BlockA0_30* FUN_1408ce5d0(const void* source);
};

// Copies 0x30 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_30* BlockA0_30::FUN_1408ce5d0(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x30);
    return this;
}
}   // namespace f4m_1408ce5d0

// @f4 0x1408ce600
namespace f4m_1408ce600 {
void* FUN_1408ce600(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x20);
    return destination;
}
}   // namespace f4m_1408ce600

// @f4 0x1408ce630
namespace f4m_1408ce630 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* FUN_1408ce630(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::FUN_1408ce630(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace f4m_1408ce630

// @f4 0x1408ce660
namespace f4m_1408ce660 {
// src: reasoned name. A 0xa0-byte record whose first 0x1c bytes are copied from a smaller source.
struct BlockA0_1C {
    char bytes[0xa0];

    BlockA0_1C* FUN_1408ce660(const void* source);
};

// Copies 0x1c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_1C* BlockA0_1C::FUN_1408ce660(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x1c);
    return this;
}
}   // namespace f4m_1408ce660

// @f4 0x1408ce690
namespace f4m_1408ce690 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_24 {
    char bytes[0xa0];

    BlockA0_24* FUN_1408ce690(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_24* BlockA0_24::FUN_1408ce690(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x24);
    return this;
}
}   // namespace f4m_1408ce690

// @f4 0x1408ce6c0
namespace f4m_1408ce6c0 {
// src: reasoned name. A 0xa0-byte record whose first 0x20 bytes are copied from a smaller source.
struct BlockA0_20 {
    char bytes[0xa0];

    BlockA0_20* FUN_1408ce6c0(const void* source);
};

// Copies 0x20 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_20* BlockA0_20::FUN_1408ce6c0(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x20);
    return this;
}
}   // namespace f4m_1408ce6c0

// @f4 0x1408ce6f0
namespace f4m_1408ce6f0 {
// src: reasoned name. A 0xa0-byte record whose first 0x10 bytes are copied from a smaller source.
struct BlockA0_10 {
    char bytes[0xa0];

    BlockA0_10* FUN_1408ce6f0(const void* source);
};

// Copies 0x10 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_10* BlockA0_10::FUN_1408ce6f0(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x10);
    return this;
}
}   // namespace f4m_1408ce6f0
