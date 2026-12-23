// src/f4staging/f4blk_140ac0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ac0000
namespace f4m_140ac0000 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64338;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64780;
Owner* FUN_140a57640(Pool* pool, Part* part);
void FUN_140acf570(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ac0000(Item* item)
{
    if (!DAT_145a64338)
        DAT_145a64338 = FUN_140a57640(&DAT_145a64780, &DAT_1458cec18->part);
    FUN_140acf570(&DAT_145a64338->part, item);
}
}   // namespace f4m_140ac0000

// @f4 0x140ac0050
namespace f4m_140ac0050 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a60580;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a607d0;
Owner* FUN_140a12b30(Pool* pool, Part* part);
void FUN_140acf870(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ac0050(Item* item)
{
    if (!DAT_145a60580)
        DAT_145a60580 = FUN_140a12b30(&DAT_145a607d0, &DAT_1458cec18->part);
    FUN_140acf870(&DAT_145a60580->part, item);
}
}   // namespace f4m_140ac0050

// @f4 0x140ac0140
namespace f4m_140ac0140 {
struct Manager140ac0140 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ac0140 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ac0140* DAT_1458d42c0;
extern Source140ac0140* DAT_1458cec18;
extern char DAT_1458d42d0[];
Manager140ac0140* FUN_1401636d0(void* storage, void* source);
void FUN_140ad1740(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ac0140(void* item)
{
    Manager140ac0140* manager = DAT_1458d42c0;
    if (manager == NULL)
    {
        manager = FUN_1401636d0(DAT_1458d42d0, DAT_1458cec18->data);
        DAT_1458d42c0 = manager;
    }
    FUN_140ad1740(manager->items, item);
}
}   // namespace f4m_140ac0140

// @f4 0x140ac0370
namespace f4m_140ac0370 {
struct Manager140ac0370 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ac0370 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ac0370* DAT_145a66380;
extern Source140ac0370* DAT_1458cec18;
extern char DAT_145a66730[];
Manager140ac0370* FUN_140ac3380(void* storage, void* source);
void FUN_140ad2310(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ac0370(void* item)
{
    Manager140ac0370* manager = DAT_145a66380;
    if (manager == NULL)
    {
        manager = FUN_140ac3380(DAT_145a66730, DAT_1458cec18->data);
        DAT_145a66380 = manager;
    }
    FUN_140ad2310(manager->items, item);
}
}   // namespace f4m_140ac0370

// @f4 0x140ac0750
namespace f4m_140ac0750 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayLength
{
    uint32_t size;
};

struct Array
{
    ArrayStorage storage;
    ArrayLength length;

    Array* FUN_140ac0750();
};

void FUN_141b10fd0(ArrayStorage* storage);
void FUN_141b10d00(ArrayLength* length);

Array* Array::FUN_140ac0750()
{
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&length);
    return this;
}
}   // namespace f4m_140ac0750

// @f4 0x140ac0770
namespace f4m_140ac0770 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0770(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0770

// @f4 0x140ac0790
namespace f4m_140ac0790 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0790(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0790

// @f4 0x140ac07b0
namespace f4m_140ac07b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac07b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac07b0

// @f4 0x140ac07d0
namespace f4m_140ac07d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac07d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac07d0

// @f4 0x140ac07f0
namespace f4m_140ac07f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac07f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac07f0

// @f4 0x140ac0810
namespace f4m_140ac0810 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0810(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0810

// @f4 0x140ac0830
namespace f4m_140ac0830 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0830(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0830

// @f4 0x140ac0850
namespace f4m_140ac0850 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0850(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0850

// @f4 0x140ac0870
namespace f4m_140ac0870 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0870(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0870

// @f4 0x140ac0890
namespace f4m_140ac0890 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac0890(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac0890

// @f4 0x140ac08b0
namespace f4m_140ac08b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac08b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac08b0

// @f4 0x140ac08d0
namespace f4m_140ac08d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ac08d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ac08d0
