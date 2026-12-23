// src/f4staging/f4blk_1406f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406f3030
namespace f4m_1406f3030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406f3030(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406f3030

// @f4 0x1406f3040
namespace f4m_1406f3040 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406f3040(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406f3040

// @f4 0x1406f3090
namespace f4m_1406f3090 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406f3090(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406f3090

// @f4 0x1406f30f0
namespace f4m_1406f30f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406f30f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406f30f0

// @f4 0x1406f3120
namespace f4m_1406f3120 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406f3120(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406f3120

// @f4 0x1406f32f0
namespace f4m_1406f32f0 {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_140009f10(unsigned __int64, Object*);

void FUN_1406f32f0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k4, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->kc, 4, 4);
	FUN_140009f10(auiArg1, apThis);
}
}   // namespace f4m_1406f32f0

// @f4 0x1406f3370
namespace f4m_1406f3370 {
struct Obj_1406f3370 {
    int32_t a;        // 0x00
    int64_t b;        // 0x08
    char pad[0x28 - 0x10];
    char sub[0x40 - 0x28];   // 0x28
    int32_t index;    // 0x40
    char pad2[4];
    uint8_t flag;     // 0x48
};

void FUN_1414a5bd0(void* p);

Obj_1406f3370* FUN_1406f3370(Obj_1406f3370* self)
{
    self->a = 0;
    self->b = 0;
    FUN_1414a5bd0(self->sub);
    self->index = -1;
    self->flag = 0;
    return self;
}
}   // namespace f4m_1406f3370

// @f4 0x1406f33f0
namespace f4m_1406f33f0 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1406f33f0(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1406f33f0

// @f4 0x1406f3460
namespace f4m_1406f3460 {
// src: RTTI .?AVBGSProcedureSandbox@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSandbox {
public:
    virtual uint32_t FUN_1406f3460();  // vtable slot 17
    virtual bool FUN_1406fd1c0();  // vtable slot 24
};

// Returns the constant 16 for this class.
uint32_t BGSProcedureSandbox::FUN_1406f3460()
{
    return 16;
}
}   // namespace f4m_1406f3460
