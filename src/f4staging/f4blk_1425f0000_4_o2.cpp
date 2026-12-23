// src/f4staging/f4blk_1425f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <windows.h>

// @f4 0x1425f4010
namespace f4m_1425f4010 {
extern void FUN_1425ddfd0(void* apMutex);
extern void FUN_1425ddfe0(void* apMutex);
extern void FUN_1425f6a90(void* apVector, size_t auiCount);

struct SharedPtr1425f40b0
{
    SharedPtr1425f40b0(SharedPtr1425f40b0&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector1425f40b0
{
    bool Inside(const SharedPtr1425f40b0* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            FUN_1425f6a90(this, auiCount);
        }
    }

    static void Construct(SharedPtr1425f40b0* apDst, SharedPtr1425f40b0&& arVal)
    {
        ::new (static_cast<void*>(apDst)) SharedPtr1425f40b0(std::move(arVal));
    }

    void PushBack(SharedPtr1425f40b0&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr1425f40b0* pFirst;
    SharedPtr1425f40b0* pLast;
    SharedPtr1425f40b0* pEnd;
};

struct Queue1425f40b0
{
    void FUN_1425f4010(SharedPtr1425f40b0&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector1425f40b0 kItems;
};

void Queue1425f40b0::FUN_1425f4010(SharedPtr1425f40b0&& arVal)
{
    FUN_1425ddfd0(this);
    kItems.PushBack(std::move(arVal));
    FUN_1425ddfe0(this);
}
}   // namespace f4m_1425f4010

// @f4 0x1425f40b0
namespace f4m_1425f40b0 {
extern void FUN_1425ddfd0(void* apMutex);
extern void FUN_1425ddfe0(void* apMutex);
extern void FUN_1425ecf50(void* apVector, size_t auiCount);

struct SharedPtr1425f40b0
{
    SharedPtr1425f40b0(SharedPtr1425f40b0&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector1425f40b0
{
    bool Inside(const SharedPtr1425f40b0* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            FUN_1425ecf50(this, auiCount);
        }
    }

    static void Construct(SharedPtr1425f40b0* apDst, SharedPtr1425f40b0&& arVal)
    {
        ::new (static_cast<void*>(apDst)) SharedPtr1425f40b0(std::move(arVal));
    }

    void PushBack(SharedPtr1425f40b0&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr1425f40b0* pFirst;
    SharedPtr1425f40b0* pLast;
    SharedPtr1425f40b0* pEnd;
};

struct Queue1425f40b0
{
    void FUN_1425f40b0(SharedPtr1425f40b0&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector1425f40b0 kItems;
};

void Queue1425f40b0::FUN_1425f40b0(SharedPtr1425f40b0&& arVal)
{
    FUN_1425ddfd0(this);
    kItems.PushBack(std::move(arVal));
    FUN_1425ddfe0(this);
}
}   // namespace f4m_1425f40b0

// @f4 0x1425f4150
namespace f4m_1425f4150 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void FUN_1425ddfd0(void*);
void FUN_1425ddfe0(void*);
void FUN_1425f4010(void*, void*);

void FUN_1425f4150(Object* apArg1, void* apArg2, Tag)
{
    FUN_1425ddfd0(&apArg1->m10);
    FUN_1425ddfd0(&apArg1->m50);
    FUN_1425f4010((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    FUN_1425ddfe0(&apArg1->m50);
    FUN_1425ddfe0(&apArg1->m10);
}
}   // namespace f4m_1425f4150

// @f4 0x1425f41c0
namespace f4m_1425f41c0 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void FUN_1425ddfd0(void*);
void FUN_1425ddfe0(void*);
void FUN_1425f40b0(void*, void*);

void FUN_1425f41c0(Object* apArg1, void* apArg2, Tag)
{
    FUN_1425ddfd0(&apArg1->m10);
    FUN_1425ddfd0(&apArg1->m50);
    FUN_1425f40b0((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    FUN_1425ddfe0(&apArg1->m50);
    FUN_1425ddfe0(&apArg1->m10);
}
}   // namespace f4m_1425f41c0

// @f4 0x1425f4230
namespace f4m_1425f4230 {
extern "C" void* FUN_1425f4290(void* self);

extern "C" void FUN_1425f4230(void* self, uint32_t a, uint32_t b)
{
    void* obj = FUN_1425f4290(reinterpret_cast<uint8_t*>(self) - 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, uint32_t, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj, a, b);
}
}   // namespace f4m_1425f4230

// @f4 0x1425f4390
namespace f4m_1425f4390 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4390(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f4390

// @f4 0x1425f43b0
namespace f4m_1425f43b0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43b0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43b0

// @f4 0x1425f43d0
namespace f4m_1425f43d0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43d0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43d0

// @f4 0x1425f43f0
namespace f4m_1425f43f0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43f0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43f0

// @f4 0x1425f4410
namespace f4m_1425f4410 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4410(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4410

// @f4 0x1425f4430
namespace f4m_1425f4430 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4430(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4430

// @f4 0x1425f4450
namespace f4m_1425f4450 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4450(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4450

// @f4 0x1425f4470
namespace f4m_1425f4470 {
struct BufferSlot
{
    uint8_t bytes[64];
};

struct DoubleBuffer
{
    uint64_t sequence;
    int32_t activeSlot;
    int32_t reserved;
    BufferSlot slots[2];

    BufferSlot* FUN_1425f4470();
};

BufferSlot* DoubleBuffer::FUN_1425f4470()
{
    const ptrdiff_t inactiveSlot = static_cast<ptrdiff_t>(activeSlot) ^ 1;
    return &slots[inactiveSlot];
}
}   // namespace f4m_1425f4470

// @f4 0x1425f4490
namespace f4m_1425f4490 {
struct Object_1425f4490
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1425f4490(const Object_1425f4490* object)
{
    return object->value;
}
}   // namespace f4m_1425f4490

// @f4 0x1425f44a0
namespace f4m_1425f44a0 {
// bnet::Optional<std::chrono::milliseconds, 1>  // src: PDB 1.10.155
struct HttpRequestTimeout
{
    __int64 value;
    bool present;
};

// bnet::BNetOption  // src: PDB 1.10.155
struct BNetOption
{
    char pad[0x1f8];
    HttpRequestTimeout m_timeout;
};

// Scratch storage for the value copy.  // src: reasoned
struct LocalState
{
    volatile int state;
    char unused[12];
};

// bnet::BNetOption::GetHttpRequestTimeout  // src: PDB 1.10.155
HttpRequestTimeout* FUN_1425f44a0(BNetOption* option, HttpRequestTimeout* out)
{
    LocalState local;
    local.state = 0;
    out->present = option->m_timeout.present;
    if (option->m_timeout.present)
        out->value = option->m_timeout.value;
    return out;
}
}   // namespace f4m_1425f44a0

// @f4 0x1425f4570
namespace f4m_1425f4570 {
class FUN_1425f4570_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4570_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Run(); // 0x18
};

class FUN_1425f4570_Impl : public FUN_1425f4570_Main, public FUN_1425f4570_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4570_Owner
{
    void FUN_1425f4570();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4570_Impl* impl; // 0x1a5a0
};

void FUN_1425f4570_Owner::FUN_1425f4570()
{
    FUN_1425f4570_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4570

// @f4 0x1425f45a0
namespace f4m_1425f45a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425f45a0(Obj* self) { return (Obj*)((char*)self + 0x1cc); }
}   // namespace f4m_1425f45a0

// @f4 0x1425f45b0
namespace f4m_1425f45b0 {
struct FUN_1425f45b0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f45b0(FUN_1425f45b0_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f45b0

// @f4 0x1425f45c0
namespace f4m_1425f45c0 {
struct FUN_1425f45b0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f45c0(FUN_1425f45b0_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f45c0

// @f4 0x1425f45d0
namespace f4m_1425f45d0 {
void* FUN_1425f45d0(void* value)
{
    return value;
}
}   // namespace f4m_1425f45d0

// @f4 0x1425f45e0
namespace f4m_1425f45e0 {
void* FUN_1425f45e0(void* value)
{
    return value;
}
}   // namespace f4m_1425f45e0

// @f4 0x1425f45f0
namespace f4m_1425f45f0 {
// Returns its argument unchanged.
void* FUN_1425f45f0(void* object)
{
    return object;
}
}   // namespace f4m_1425f45f0

// @f4 0x1425f4600
namespace f4m_1425f4600 {
// Returns the value it is given unchanged.
void* FUN_1425f4600(void* value)
{
    return value;
}
}   // namespace f4m_1425f4600

// @f4 0x1425f4610
namespace f4m_1425f4610 {
void* FUN_1425f4610(void* value)
{
    return value;
}
}   // namespace f4m_1425f4610

// @f4 0x1425f4620
namespace f4m_1425f4620 {
void* FUN_1425f4620(void* value)
{
    return value;
}
}   // namespace f4m_1425f4620

// @f4 0x1425f4630
namespace f4m_1425f4630 {
// Returns its argument unchanged.
void* FUN_1425f4630(void* object)
{
    return object;
}
}   // namespace f4m_1425f4630

// @f4 0x1425f4640
namespace f4m_1425f4640 {
void* FUN_1425f4640(void* value)
{
    return value;
}
}   // namespace f4m_1425f4640

// @f4 0x1425f4650
namespace f4m_1425f4650 {
struct Record_1425f4650
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    double value;
};
double FUN_1425f4650(const Record_1425f4650* record)
{
    return record->value;
}
}   // namespace f4m_1425f4650

// @f4 0x1425f4660
namespace f4m_1425f4660 {
struct Record_1425f4660
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    double value;
};
double FUN_1425f4660(const Record_1425f4660* record)
{
    return record->value;
}
}   // namespace f4m_1425f4660

// @f4 0x1425f4670
namespace f4m_1425f4670 {
void FUN_1425ddfd0(CRITICAL_SECTION* apCriticalSection);
void FUN_1425ddfe0(CRITICAL_SECTION* apCriticalSection);

namespace bnet
{
namespace _impl
{
// src: RTTI (V?$StdAllocator@X@_impl@bnet@@ in FUN_1425ef4c0 / FUN_1425ef5a0).
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
};

// src: RTTI (U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@ in FUN_1425ef4c0).
template <class T>
struct MemoryDeleter
{
    void operator()(T*) const {}
};
}  // namespace _impl

class Network;

typedef std::aligned_storage<0xf0, 8>::type SecurityFunctionTableStorage;

// Stand-in for std::shared_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling FUN_1425ef5a0 (_Resetp).
class SecurityModulePtr
{
public:
    SecurityModulePtr() : m_pModule(0), m_pRep(0) {}
    SecurityModulePtr(std::nullptr_t, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator)
        : m_pModule(0), m_pRep(0)
    {
        FUN_1425ef5a0(0, akDeleter, akAllocator);
    }
    SecurityModulePtr(SecurityModulePtr&& arOther) throw() : m_pModule(0), m_pRep(0)
    {
        if (this != &arOther)
            Swap(arOther);
    }
    SecurityModulePtr& operator=(SecurityModulePtr&& arOther) throw()
    {
        SecurityModulePtr(static_cast<SecurityModulePtr&&>(arOther)).Swap(*this);
        return *this;
    }
    ~SecurityModulePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }
    void Swap(SecurityModulePtr& arOther)
    {
        std::swap(m_pRep, arOther.m_pRep);
        std::swap(m_pModule, arOther.m_pModule);
    }
    HMODULE* get() const { return m_pModule; }

    void FUN_1425ef5a0(HMODULE* apModule, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator);

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::weak_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling FUN_1425f7d50 (lock).
class SecurityModuleWeakPtr
{
public:
    SecurityModulePtr FUN_1425f7d50() const;
    bool expired() const { return !m_pRep || m_pRep->_Expired(); }
    SecurityModuleWeakPtr& operator=(const SecurityModulePtr& arModule)
    {
        if (arModule.m_pRep)
            arModule.m_pRep->_Incwref();
        if (m_pRep)
            m_pRep->_Decwref();
        m_pRep = arModule.m_pRep;
        m_pModule = arModule.m_pModule;
        return *this;
    }

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::shared_ptr<const SecurityFunctionTableA> calling FUN_1425ef4c0 (_Resetp) and FUN_1425f6c50 (_Reset0).
class SecurityTablePtr
{
public:
    SecurityTablePtr(std::nullptr_t, _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                     _impl::StdAllocator<void> akAllocator)
        : m_pTable(0), m_pRep(0)
    {
        FUN_1425ef4c0(0, akDeleter, akAllocator);
    }
    SecurityTablePtr(const SecurityModulePtr& arOwner, const SecurityFunctionTableStorage* apTable)
        : m_pTable(0), m_pRep(0)
    {
        if (arOwner.m_pRep)
            arOwner.m_pRep->_Incref();
        FUN_1425f6c50(apTable, arOwner.m_pRep);
    }
    ~SecurityTablePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }

private:
    void FUN_1425ef4c0(const SecurityFunctionTableStorage* apTable,
                       _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                       _impl::StdAllocator<void> akAllocator);
    void FUN_1425f6c50(const SecurityFunctionTableStorage* apTable, std::_Ref_count_base* apRep);

    const SecurityFunctionTableStorage* m_pTable;
    std::_Ref_count_base* m_pRep;
};

// Closure for the lambda FUN_1425f2d40 that loads or locks the cached Security.dll module.
struct SecurityModuleLoader
{
    SecurityModulePtr FUN_1425f2d40() const;

    Network* m_pSelf;
};

// RAII lock over a CRITICAL_SECTION, calling FUN_1425ddfd0 (EnterCriticalSection) and FUN_1425ddfe0 (LeaveCriticalSection).
class CriticalSectionLock
{
public:
    explicit CriticalSectionLock(CRITICAL_SECTION* apSection) : m_pSection(apSection)
    {
        if (m_pSection)
            FUN_1425ddfd0(m_pSection);
    }
    ~CriticalSectionLock() throw()
    {
        if (m_pSection)
            FUN_1425ddfe0(m_pSection);
    }

private:
    CRITICAL_SECTION* m_pSection;
};

// src: RTTI (??_7Network@bnet@@6B... and ??1Network@bnet@@QEAA@XZ, which destroys the mutex at +0x1a920 and weak_ptr at +0x1a820).
class Network
{
public:
    SecurityTablePtr GetSecurityFunctionTable();
    SecurityModulePtr FUN_1425f4cd0();

    std::aligned_storage<0x1a820, 8>::type unk000;
    SecurityModuleWeakPtr m_kSecurityModule;
    SecurityFunctionTableStorage m_kSecurityTable;
    CRITICAL_SECTION m_kSecurityModuleMutex;
};

// Returns the cached Security.dll module handle, loading it under m_kSecurityModuleMutex if expired.
// Q14: defined in this file as FUN_1425f2d40 and moving through kModule on every return path so the compiler sees the
// hidden return slot does not escape, keeping kModule.m_pRep in rbx across FUN_1425f6c50 as the original lambda does.
SecurityModulePtr SecurityModuleLoader::FUN_1425f2d40() const
{
    SecurityModulePtr kModule = m_pSelf->m_kSecurityModule.FUN_1425f7d50();
    if (kModule.get())
        return static_cast<SecurityModulePtr&&>(kModule);
    CriticalSectionLock kLock(&m_pSelf->m_kSecurityModuleMutex);
    if (!m_pSelf->m_kSecurityModule.expired())
    {
        kModule = m_pSelf->m_kSecurityModule.FUN_1425f7d50();
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    kModule = m_pSelf->FUN_1425f4cd0();
    if (!kModule.get())
    {
        kModule = SecurityModulePtr(nullptr, _impl::MemoryDeleter<HMODULE>(), _impl::StdAllocator<void>());
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    m_pSelf->m_kSecurityModule = kModule;
    return static_cast<SecurityModulePtr&&>(kModule);
}

// src: reasoned name (bnet::Network from RTTI; returns aliasing shared_ptr<const SecurityFunctionTableA> kept alive by
// the Security.dll HMODULE loaded via InitSecurityInterfaceA in FUN_1425f4cd0).
SecurityTablePtr Network::GetSecurityFunctionTable()
{
    const SecurityModuleLoader kLoader = { this };
    SecurityModulePtr kModule = kLoader.FUN_1425f2d40();
    if (!kModule.get())
        return SecurityTablePtr(nullptr, _impl::MemoryDeleter<const SecurityFunctionTableStorage>(),
                                _impl::StdAllocator<void>());
    return SecurityTablePtr(kModule, &m_kSecurityTable);
}
}  // namespace bnet
}   // namespace f4m_1425f4670

// @f4 0x1425f4740
namespace f4m_1425f4740 {
class FUN_1425f4740_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4740_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Run(); // 0x10
};

class FUN_1425f4740_Impl : public FUN_1425f4740_Main, public FUN_1425f4740_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4740_Owner
{
    void FUN_1425f4740();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4740_Impl* impl; // 0x1a5a0
};

void FUN_1425f4740_Owner::FUN_1425f4740()
{
    FUN_1425f4740_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4740

// @f4 0x1425f4770
namespace f4m_1425f4770 {
struct Obj {
    char m_pad_0x0[0xd448];
    int m_value;
};

int FUN_1425f4770(Obj* self) { return self->m_value; }
}   // namespace f4m_1425f4770

// @f4 0x1425f4780
namespace f4m_1425f4780 {
// The node whose 32-bit field at offset 0x14 this accessor addresses.
struct LinkedNode {
    void* unk00;
    void* unk08;
    int unk10;
    int unk14;
};

// Returns the address of the node's field at offset 0x14.
int* FUN_1425f4780(LinkedNode* self)
{
    return &self->unk14;
}
}   // namespace f4m_1425f4780

// @f4 0x1425f4790
namespace f4m_1425f4790 {
// src: PDB 1.10.155 0x1425f4790
struct Src { char pad[0xd588]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* FUN_1425f4790(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1425f4790

// @f4 0x1425f4860
namespace f4m_1425f4860 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

struct FUN_1425f4860_Struct
{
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
};

extern "C" bool FUN_1425f4860(FUN_1425f4860_Struct* self)
{
    FUN_1425ddfd0(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    FUN_1425ddfe0(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425f4860

// @f4 0x1425f48e0
namespace f4m_1425f48e0 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

struct FUN_1425f4860_Struct
{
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
};

extern "C" bool FUN_1425f48e0(FUN_1425f4860_Struct* self)
{
    FUN_1425ddfd0(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    FUN_1425ddfe0(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425f48e0

// @f4 0x1425f4960
namespace f4m_1425f4960 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

extern "C" bool FUN_1425f4960(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1425ddfd0(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    FUN_1425ddfe0(self);
    return result;
}
}   // namespace f4m_1425f4960

// @f4 0x1425f49a0
namespace f4m_1425f49a0 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

extern "C" bool FUN_1425f49a0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1425ddfd0(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    FUN_1425ddfe0(self);
    return result;
}
}   // namespace f4m_1425f49a0

// @f4 0x1425f4a80
namespace f4m_1425f4a80 {
class FUN_1425f4a80_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4a80_Interface
{
public:
    virtual void Run(); // 0x00
};

class FUN_1425f4a80_Impl : public FUN_1425f4a80_Main, public FUN_1425f4a80_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4a80_Owner
{
    void FUN_1425f4a80();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4a80_Impl* impl; // 0x1a5a0
};

void FUN_1425f4a80_Owner::FUN_1425f4a80()
{
    FUN_1425f4a80_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4a80

// @f4 0x1425f4aa0
namespace f4m_1425f4aa0 {
// Always false (a trivial override).
bool FUN_1425f4aa0()
{
    return false;
}
}   // namespace f4m_1425f4aa0

// @f4 0x1425f4ab0
namespace f4m_1425f4ab0 {
class TESForm {
public:
    bool FUN_1425f4ab0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ab0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ab0

// @f4 0x1425f4ac0
namespace f4m_1425f4ac0 {
class TESForm {
public:
    bool FUN_1425f4ac0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ac0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ac0

// @f4 0x1425f4ad0
namespace f4m_1425f4ad0 {
class TESForm {
public:
    bool FUN_1425f4ad0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ad0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ad0

// @f4 0x1425f4c10
namespace f4m_1425f4c10 {
extern "C" void FUN_1425ed9c0(void* self);
extern "C" void FUN_1425ed7e0(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_1425f4c10 {
    uint8_t unk00[0x88];
    uint64_t count;
    uint8_t* data;
};

extern "C" void FUN_1425f4c10(Cls_1425f4c10* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint64_t off = 0;
        do {
            FUN_1425ed9c0(self->data + off);
            ++i;
            off += 0x20;
        } while (i < self->count);
    }
    uint8_t* data = self->data;
    if (data != nullptr) {
        uint64_t n = self->count;
        if (n != 0) {
            uint8_t* p = data;
            do {
                if (p != nullptr) {
                    FUN_1425ed7e0(p);
                }
                p += 0x20;
                --n;
            } while (n != 0);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(data);
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace f4m_1425f4c10
