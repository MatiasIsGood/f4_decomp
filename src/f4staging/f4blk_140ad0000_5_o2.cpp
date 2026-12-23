// src/f4staging/f4blk_140ad0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ad5aa0
namespace f4m_140ad5aa0 {
extern "C" void FUN_1420f1d90(void* self, int a, float b);
extern "C" void FUN_1420f1e70(void* self, bool a);
extern "C" void FUN_1420f1e00(void* self, int a, int b, int c, float d);
extern "C" float DAT_142c48d60;
extern "C" int DAT_14377bb60;
extern "C" int DAT_14377bb48;
extern "C" int DAT_14377bb30;

struct Cls_140ad5aa0 {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0xb0];
    uint8_t unk_1a8[0x8];
};

extern "C" void FUN_140ad5aa0(Cls_140ad5aa0* self)
{
    float f = DAT_142c48d60;
    FUN_1420f1d90(&self->unk_f8, 2, f);
    FUN_1420f1e70(&self->unk_f8, true);
    FUN_1420f1e00(&self->unk_1a8, DAT_14377bb30, DAT_14377bb48, DAT_14377bb60, f);
    FUN_1420f1e70(&self->unk_1a8, true);
}
}   // namespace f4m_140ad5aa0

// @f4 0x140ad5b30
namespace f4m_140ad5b30 {
struct Value_140ad5b30
{
    void* value;                      
    uint32_t flags;                   
    uint32_t unk0C;                   
    void* object;                     
    uint64_t unk18;                   
};

struct Host_140ad5b30
{
    uint64_t unk00;                   
    Value_140ad5b30 element;          
};

struct Locals_140ad5b30
{
    Value_140ad5b30 format;           
    Value_140ad5b30 copy;             
    Value_140ad5b30 scratch;          
};

extern char DAT_142d19c10[];
extern char DAT_142d19c24[];

extern "C" Value_140ad5b30* FUN_1420f0dc0(Value_140ad5b30* parent, Value_140ad5b30& out, const char* name);
extern "C" void FUN_1420f0780(Value_140ad5b30* dest, Value_140ad5b30* src);
extern "C" void FUN_1420b9c80(void* first, Value_140ad5b30* value, void* third);
extern "C" int FUN_1420f0f90(Value_140ad5b30* value, const char* name);
extern "C" void FUN_140a41b80(void* out);

int FUN_140ad5b30(Host_140ad5b30* host)
{
    Locals_140ad5b30 locals;

    FUN_1420f0780(&locals.copy, FUN_1420f0dc0(&host->element, locals.format, DAT_142d19c10));

    bool formatEnabled = (locals.format.flags >> 6) & 1;
    if (formatEnabled)
        FUN_1420b9c80(locals.format.value, &locals.format, locals.format.object);

    int result = FUN_1420f0f90(&locals.copy, DAT_142d19c24);

    FUN_140a41b80(&locals.scratch);

    bool copyEnabled = (locals.copy.flags >> 6) & 1;
    if (copyEnabled)
        FUN_1420b9c80(locals.copy.value, &locals.copy, locals.copy.object);

    return result;
}
}   // namespace f4m_140ad5b30

// @f4 0x140ad5be0
namespace f4m_140ad5be0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ad5be0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ad5be0

// @f4 0x140ad5c60
namespace f4m_140ad5c60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ad5c60(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ad5c60

// @f4 0x140ad5cf0
namespace f4m_140ad5cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ad5cf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ad5cf0

// @f4 0x140ad5d40
namespace f4m_140ad5d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ad5d40(ManagedObject* const& object)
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
}   // namespace f4m_140ad5d40

// @f4 0x140ad5dc0
namespace f4m_140ad5dc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ad5dc0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ad5dc0

// @f4 0x140ad5de0
namespace f4m_140ad5de0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140ad5de0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ad5de0

// @f4 0x140ad5e90
namespace f4m_140ad5e90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ad5e90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5e90

// @f4 0x140ad5ee0
namespace f4m_140ad5ee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ad5ee0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5ee0

// @f4 0x140ad5f30
namespace f4m_140ad5f30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140ad5f30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5f30

// @f4 0x140ad5f80
namespace f4m_140ad5f80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140ad5f80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140ad5f80

// @f4 0x140ad5fd0
namespace f4m_140ad5fd0 {
extern unsigned char DAT_145a66970[];
extern void* DAT_145a66960;
void* FUN_140ad6a70(void*, void*);

void FUN_140ad5fd0(void* apArg1)
{
    if (DAT_145a66960 == 0)
    {
        DAT_145a66960 = FUN_140ad6a70(DAT_145a66970, apArg1);
    }
}
}   // namespace f4m_140ad5fd0
