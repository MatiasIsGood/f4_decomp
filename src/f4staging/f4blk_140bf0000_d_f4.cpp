// src/f4staging/f4blk_140bf0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140bfd0b0
namespace f4m_140bfd0b0 {
// FUN_140bfd0b0: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// FUN_140bf88f0 with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void FUN_141b10930(BSReadWriteLock* lock);   // takes the lock for reading
void FUN_141b10bf0(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(this->lock); }
    ~ReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle DAT_1438cce04;   // the null handle
Item* FUN_140080680(ItemList* items, uint8_t kind);
TESForm* FUN_140152c90(uint32_t formID);               // the form with an id
Handle* FUN_140411410(TESForm* form, Handle* handle);  // the form's handle
uint32_t FUN_140bf88f0(Visitor* visitor, Handle* handle, uint32_t value);

void FUN_140bfd0b0(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = FUN_140080680(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = FUN_140152c90(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*FUN_140411410(form, &temporary)) : Handle(DAT_1438cce04);
            if (FUN_140bf88f0(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_140bfd0b0

// @f4 0x140bfd180
namespace f4m_140bfd180 {
// FUN_140bfd180: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// FUN_140bf85b0 with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void FUN_141b10930(BSReadWriteLock* lock);   // takes the lock for reading
void FUN_141b10bf0(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(this->lock); }
    ~ReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle DAT_1438cce04;   // the null handle
Item* FUN_140080680(ItemList* items, uint8_t kind);
TESForm* FUN_140152c90(uint32_t formID);               // the form with an id
Handle* FUN_140411410(TESForm* form, Handle* handle);  // the form's handle
uint32_t FUN_140bf85b0(Visitor* visitor, Handle* handle, uint32_t value);

void FUN_140bfd180(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = FUN_140080680(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = FUN_140152c90(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*FUN_140411410(form, &temporary)) : Handle(DAT_1438cce04);
            if (FUN_140bf85b0(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_140bfd180
