// src/f4staging/f4blk_140a50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a54020
namespace f4m_140a54020 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54020(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54020

// @f4 0x140a54080
namespace f4m_140a54080 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54080(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54080

// @f4 0x140a540e0
namespace f4m_140a540e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a540e0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a540e0

// @f4 0x140a54140
namespace f4m_140a54140 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54140(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54140

// @f4 0x140a541a0
namespace f4m_140a541a0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a541a0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a541a0

// @f4 0x140a54200
namespace f4m_140a54200 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54200(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54200

// @f4 0x140a54260
namespace f4m_140a54260 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54260(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54260

// @f4 0x140a542c0
namespace f4m_140a542c0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a542c0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a542c0

// @f4 0x140a54320
namespace f4m_140a54320 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54320(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54320

// @f4 0x140a54380
namespace f4m_140a54380 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54380(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54380

// @f4 0x140a543e0
namespace f4m_140a543e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a543e0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a543e0

// @f4 0x140a54440
namespace f4m_140a54440 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54440(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54440

// @f4 0x140a544a0
namespace f4m_140a544a0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a544a0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a544a0

// @f4 0x140a54500
namespace f4m_140a54500 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54500(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54500

// @f4 0x140a54560
namespace f4m_140a54560 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54560(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54560

// @f4 0x140a545c0
namespace f4m_140a545c0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a545c0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a545c0

// @f4 0x140a54620
namespace f4m_140a54620 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54620(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54620

// @f4 0x140a54680
namespace f4m_140a54680 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a54680(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a54680

// @f4 0x140a546e0
namespace f4m_140a546e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a546e0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a546e0

// @f4 0x140a54740
namespace f4m_140a54740 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a64358;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a64940[];

Singleton* FUN_140a570c0(void* source, void* descriptor);
void* FUN_140a5da60(void* object, void* context);

void* FUN_140a54740(void* context)
{
    Singleton* singleton = DAT_145a64358;
    if (singleton == NULL)
    {
        singleton = FUN_140a570c0(DAT_145a64940, &DAT_1458cec18->unknown010);
        DAT_145a64358 = singleton;
    }
    return FUN_140a5da60(&singleton->unknown010, context);
}
}   // namespace f4m_140a54740

// @f4 0x140a54790
namespace f4m_140a54790 {
struct Manager140a54790 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54790 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54790* DAT_145a64340;
extern Source140a54790* DAT_1458cec18;
extern char DAT_145a647f0[];
Manager140a54790* FUN_140a57170(void* storage, void* source);
void FUN_140a5dd60(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54790(void* item)
{
    Manager140a54790* manager = DAT_145a64340;
    if (manager == NULL)
    {
        manager = FUN_140a57170(DAT_145a647f0, DAT_1458cec18->data);
        DAT_145a64340 = manager;
    }
    FUN_140a5dd60(manager->items, item);
}
}   // namespace f4m_140a54790

// @f4 0x140a547e0
namespace f4m_140a547e0 {
struct Manager140a547e0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a547e0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a547e0* DAT_145a64318;
extern Source140a547e0* DAT_1458cec18;
extern char DAT_145a645c0[];
Manager140a547e0* FUN_140a57220(void* storage, void* source);
void FUN_140a5e060(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a547e0(void* item)
{
    Manager140a547e0* manager = DAT_145a64318;
    if (manager == NULL)
    {
        manager = FUN_140a57220(DAT_145a645c0, DAT_1458cec18->data);
        DAT_145a64318 = manager;
    }
    FUN_140a5e060(manager->items, item);
}
}   // namespace f4m_140a547e0

// @f4 0x140a54830
namespace f4m_140a54830 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a64328;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a646a0[];

Singleton* FUN_140a57380(void* source, void* descriptor);
void* FUN_140a5e360(void* object, void* context);

void* FUN_140a54830(void* context)
{
    Singleton* singleton = DAT_145a64328;
    if (singleton == NULL)
    {
        singleton = FUN_140a57380(DAT_145a646a0, &DAT_1458cec18->unknown010);
        DAT_145a64328 = singleton;
    }
    return FUN_140a5e360(&singleton->unknown010, context);
}
}   // namespace f4m_140a54830

// @f4 0x140a54880
namespace f4m_140a54880 {
struct Manager140a54880 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54880 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54880* DAT_145a64350;
extern Source140a54880* DAT_1458cec18;
extern char DAT_145a648d0[];
Manager140a54880* FUN_140a57430(void* storage, void* source);
void FUN_140a5e660(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54880(void* item)
{
    Manager140a54880* manager = DAT_145a64350;
    if (manager == NULL)
    {
        manager = FUN_140a57430(DAT_145a648d0, DAT_1458cec18->data);
        DAT_145a64350 = manager;
    }
    FUN_140a5e660(manager->items, item);
}
}   // namespace f4m_140a54880

// @f4 0x140a548d0
namespace f4m_140a548d0 {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    const void* dispatch;
    void* shutdownListener;
    EventSource source;
};

extern EventRegistry* DAT_145a64378;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a64b00;

EventRegistry* FUN_140a574e0(EventRegistry* storage, EventSource* shutdownEvents);
void FUN_140a5e960(EventSource* source, EventSink* sink);

void FUN_140a548d0(EventSink* sink)
{
    EventRegistry* registry = DAT_145a64378;
    if (!registry)
        DAT_145a64378 = registry = FUN_140a574e0(&DAT_145a64b00, &DAT_1458cec18->source);

    FUN_140a5e960(&registry->source, sink);
}
}   // namespace f4m_140a548d0

// @f4 0x140a54920
namespace f4m_140a54920 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a60fe0;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a60ff0[];

Singleton* FUN_140a2c6c0(void* source, void* descriptor);
void* FUN_140a5ec60(void* object, void* context);

void* FUN_140a54920(void* context)
{
    Singleton* singleton = DAT_145a60fe0;
    if (singleton == NULL)
    {
        singleton = FUN_140a2c6c0(DAT_145a60ff0, &DAT_1458cec18->unknown010);
        DAT_145a60fe0 = singleton;
    }
    return FUN_140a5ec60(&singleton->unknown010, context);
}
}   // namespace f4m_140a54920

// @f4 0x140a54970
namespace f4m_140a54970 {
struct Manager140a54970 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54970 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54970* DAT_145a64380;
extern Source140a54970* DAT_1458cec18;
extern char DAT_145a64b70[];
Manager140a54970* FUN_140a577a0(void* storage, void* source);
void FUN_140a5ef60(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54970(void* item)
{
    Manager140a54970* manager = DAT_145a64380;
    if (manager == NULL)
    {
        manager = FUN_140a577a0(DAT_145a64b70, DAT_1458cec18->data);
        DAT_145a64380 = manager;
    }
    FUN_140a5ef60(manager->items, item);
}
}   // namespace f4m_140a54970

// @f4 0x140a54ab0
namespace f4m_140a54ab0 {
struct Manager140a54ab0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54ab0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54ab0* DAT_145a64300;
extern Source140a54ab0* DAT_1458cec18;
extern char DAT_145a64470[];
Manager140a54ab0* FUN_140a56f60(void* storage, void* source);
void FUN_140a60cb0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54ab0(void* item)
{
    Manager140a54ab0* manager = DAT_145a64300;
    if (manager == NULL)
    {
        manager = FUN_140a56f60(DAT_145a64470, DAT_1458cec18->data);
        DAT_145a64300 = manager;
    }
    FUN_140a60cb0(manager->items, item);
}
}   // namespace f4m_140a54ab0

// @f4 0x140a54b00
namespace f4m_140a54b00 {
struct Manager140a54b00 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54b00 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54b00* DAT_145a64370;
extern Source140a54b00* DAT_1458cec18;
extern char DAT_145a64a90[];
Manager140a54b00* FUN_140a57010(void* storage, void* source);
void FUN_140a60e60(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54b00(void* item)
{
    Manager140a54b00* manager = DAT_145a64370;
    if (manager == NULL)
    {
        manager = FUN_140a57010(DAT_145a64a90, DAT_1458cec18->data);
        DAT_145a64370 = manager;
    }
    FUN_140a60e60(manager->items, item);
}
}   // namespace f4m_140a54b00

// @f4 0x140a54c90
namespace f4m_140a54c90 {
struct Manager140a54c90 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54c90 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54c90* DAT_145a64338;
extern Source140a54c90* DAT_1458cec18;
extern char DAT_145a64780[];
Manager140a54c90* FUN_140a57640(void* storage, void* source);
void FUN_140a616d0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54c90(void* item)
{
    Manager140a54c90* manager = DAT_145a64338;
    if (manager == NULL)
    {
        manager = FUN_140a57640(DAT_145a64780, DAT_1458cec18->data);
        DAT_145a64338 = manager;
    }
    FUN_140a616d0(manager->items, item);
}
}   // namespace f4m_140a54c90

// @f4 0x140a54d30
namespace f4m_140a54d30 {
struct Manager140a54d30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a54d30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a54d30* DAT_145a642f0;
extern Source140a54d30* DAT_1458cec18;
extern char DAT_145a64390[];
Manager140a54d30* FUN_140a57850(void* storage, void* source);
void FUN_140a61a30(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a54d30(void* item)
{
    Manager140a54d30* manager = DAT_145a642f0;
    if (manager == NULL)
    {
        manager = FUN_140a57850(DAT_145a64390, DAT_1458cec18->data);
        DAT_145a642f0 = manager;
    }
    FUN_140a61a30(manager->items, item);
}
}   // namespace f4m_140a54d30

// @f4 0x140a54dd0
namespace f4m_140a54dd0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a64348;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a64860[];

Singleton* FUN_140a579b0(void* source, void* descriptor);
void* FUN_140a61d90(void* object, void* context);

void* FUN_140a54dd0(void* context)
{
    Singleton* singleton = DAT_145a64348;
    if (singleton == NULL)
    {
        singleton = FUN_140a579b0(DAT_145a64860, &DAT_1458cec18->unknown010);
        DAT_145a64348 = singleton;
    }
    return FUN_140a61d90(&singleton->unknown010, context);
}
}   // namespace f4m_140a54dd0

// @f4 0x140a54fe0
namespace f4m_140a54fe0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a54fe0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a54fe0
