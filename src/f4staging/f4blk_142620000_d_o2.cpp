// src/f4staging/f4blk_142620000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14262d000
namespace f4m_14262d000 {
// An object with a byte flag at +0x128.  src: reasoned name
struct Object {
    char unknown000[0x128];
    uint8_t flag;

    void FUN_14262d000();
};

void FUN_14262c960(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::FUN_14262d000()
{
    FUN_14262c960(this);
    flag = 0;
}
}   // namespace f4m_14262d000

// @f4 0x14262d020
namespace f4m_14262d020 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14262d020();
};

void* DataContainer::FUN_14262d020()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14262d020

// @f4 0x14262d040
namespace f4m_14262d040 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14262d040(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14262d040

// @f4 0x14262d060
namespace f4m_14262d060 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14262d060(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262d060

// @f4 0x14262d070
namespace f4m_14262d070 {
struct Object_14262d070
{
    uint8_t value; // 0x00
};

// Returns the 8-bit field at offset 0x0.
uint32_t FUN_14262d070(const Object_14262d070* object)
{
    return object->value;
}
}   // namespace f4m_14262d070

// @f4 0x14262d080
namespace f4m_14262d080 {
extern char DAT_143054290;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14262d080() const;
};

const void* BGSProcedureRangeExecState::FUN_14262d080() const
{
    return &DAT_143054290;
}
}   // namespace f4m_14262d080

// @f4 0x14262d090
namespace f4m_14262d090 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14262d090(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262d090

// @f4 0x14262d0a0
namespace f4m_14262d0a0 {
void* FUN_14262d0a0(void* value)
{
    return value;
}
}   // namespace f4m_14262d0a0

// @f4 0x14262d0b0
namespace f4m_14262d0b0 {
void* FUN_14262d0b0(void* value)
{
    return value;
}
}   // namespace f4m_14262d0b0

// @f4 0x14262d0c0
namespace f4m_14262d0c0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14262d0c0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262d0c0

// @f4 0x14262d0d0
namespace f4m_14262d0d0 {
uint32_t FUN_14262d0d0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x128);
}
}   // namespace f4m_14262d0d0

// @f4 0x14262d0e0
namespace f4m_14262d0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14262d0e0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14262d0e0

// @f4 0x14262d0f0
namespace f4m_14262d0f0 {
void FUN_14260caf0(void* apArg1);

void FUN_14262d0f0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14262d0f0

// @f4 0x14262d120
namespace f4m_14262d120 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14262d120(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262d120

// @f4 0x14262d130
namespace f4m_14262d130 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14262b9b0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14262d130(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14262b9b0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262d130

// @f4 0x14262d170
namespace f4m_14262d170 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262d170(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262d170

// @f4 0x14262d2d0
namespace f4m_14262d2d0 {
void FUN_14262d2d0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262d2d0

// @f4 0x14262d2e0
namespace f4m_14262d2e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14262d2e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14262d2e0

// @f4 0x14262d2f0
namespace f4m_14262d2f0 {
struct FUN_14262d2f0_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at an index of the inline array at 0x20.
struct FUN_14262d2f0_Table
{
    FUN_14262d2f0_Entry* FUN_14262d2f0(uint64_t index);

    uint8_t      unk00[0x20];
    FUN_14262d2f0_Entry entries[1]; // 0x20
};

FUN_14262d2f0_Entry* FUN_14262d2f0_Table::FUN_14262d2f0(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_14262d2f0

// @f4 0x14262d300
namespace f4m_14262d300 {
void FUN_142596fb0();

void FUN_14262d300(void)
{
    FUN_142596fb0();
    return;
}
}   // namespace f4m_14262d300

// @f4 0x14262d310
namespace f4m_14262d310 {
void FUN_142594330(void* apThis);

void* FUN_14262d310(void* apThis)
{
	FUN_142594330(apThis);
	return apThis;
}
}   // namespace f4m_14262d310

// @f4 0x14262ddc0
namespace f4m_14262ddc0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262ddc0 {
    ~Member_14262ddc0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262ddc0 {
    void* vftable;
    ~Base_14262ddc0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262ddc0 : public Base_14262ddc0 {
    char unk08[0x215d0];
    Member_14262ddc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262ddc0();
};

// src: PDB 1.10.155
HttpRequest_14262ddc0::~HttpRequest_14262ddc0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262ddc0

// @f4 0x14262de20
namespace f4m_14262de20 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262de20 {
    ~Member_14262de20() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262de20 {
    void* vftable;
    ~Base_14262de20() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262de20 : public Base_14262de20 {
    char unk08[0x215d0];
    Member_14262de20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262de20() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262de20(HttpRequest_14262de20* p, unsigned int flags) {
    p->~HttpRequest_14262de20();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262de20

// @f4 0x14262dea0
namespace f4m_14262dea0 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_14262dea0(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14262dea0
