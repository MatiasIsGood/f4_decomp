// src/f4staging/f4blk_141c30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c32190
namespace f4m_141c32190 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c31c50();

void FUN_141c32190(void)
{
    FUN_141c31c50();
    return;
}
}   // namespace f4m_141c32190

// @f4 0x141c32230
namespace f4m_141c32230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c32230(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c32230

// @f4 0x141c32290
namespace f4m_141c32290 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b8e0;

class NiBlendColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendColorInterpolator::GetRTTI() const
{
    return &DAT_145c0b8e0;
}
}   // namespace f4m_141c32290

// @f4 0x141c322a0
namespace f4m_141c322a0 {
void FUN_141c2bd50();

void FUN_141c322a0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c322a0

// @f4 0x141c322b0
namespace f4m_141c322b0 {
void FUN_141c2bd70();

void FUN_141c322b0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c322b0

// @f4 0x141c322c0
namespace f4m_141c322c0 {
void FUN_141c2bd90();

void FUN_141c322c0(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c322c0

// @f4 0x141c322d0
namespace f4m_141c322d0 {
void FUN_141c2bd60();

void FUN_141c322d0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c322d0

// @f4 0x141c322e0
namespace f4m_141c322e0 {
void FUN_141c2bd40();

void FUN_141c322e0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c322e0

// @f4 0x141c32400
namespace f4m_141c32400 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

void FUN_141c298c0();

void FUN_141c32400(Object* apThis, Arg1* apArg1)
{
	FUN_141c298c0();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned char v0 = apThis->u54;
	apArg1->u54 = (unsigned char)v0;
}
}   // namespace f4m_141c32400

// @f4 0x141c324b0
namespace f4m_141c324b0 {
void FUN_141c29d10();

void FUN_141c324b0(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c324b0

// @f4 0x141c324c0
namespace f4m_141c324c0 {
void FUN_141c29d20();

void FUN_141c324c0(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c324c0

// @f4 0x141c324d0
namespace f4m_141c324d0 {
extern "C" {
    void FUN_141c29da0(void* param1, void* param2);
    void FUN_141b8f9f0(void* param1, void* param2);
}

void FUN_141c324d0(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    FUN_141c29da0(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    FUN_141b8f9f0(arg_rcx, arg_rdx);
}
}   // namespace f4m_141c324d0

// @f4 0x141c32640
namespace f4m_141c32640 {
class NiBlendInterpolator_FUN_141c2a960
{
public:
    NiBlendInterpolator_FUN_141c2a960() throw();
    virtual ~NiBlendInterpolator_FUN_141c2a960() throw();

    char pad08[0x48 - 8];
};

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern NiPoint3 DAT_14384aa60;  // NiPoint3::INVALID_POINT

class NiBlendPoint3Interpolator : public NiBlendInterpolator_FUN_141c2a960
{
public:
    NiBlendPoint3Interpolator() throw();
    virtual ~NiBlendPoint3Interpolator() throw();

    NiPoint3 m_kPoint3Value;    // 0x48
    bool m_bValidValue;         // 0x54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() throw()
    : m_kPoint3Value(DAT_14384aa60), m_bValidValue(false)
{
}
}   // namespace f4m_141c32640

// @f4 0x141c326a0
namespace f4m_141c326a0 {
class NiObjectNET;
struct NiPoint3;

// src: RTTI (.?AVNiBlendPoint3Interpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3InterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c327b0(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // StoreSingleValue
void FUN_141c2a4c0(NiBlendPoint3InterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c32860(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 42, overridden by NiBlendPoint3Interpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c327b0(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c32860(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c326a0

// @f4 0x141c32720
namespace f4m_141c32720 {
class NiBlendPoint3Interpolator;

bool FUN_141c32720(const NiBlendPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c32720

// @f4 0x141c32730
namespace f4m_141c32730 {
// src: PC_PDB_2019 0x141c32730 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiBlendInterpolator
{
protected:
    NiBlendInterpolator();
    virtual ~NiBlendInterpolator();
    uint8_t pad08[0x40];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 DAT_14384aa60;

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
protected:
    NiBlendPoint3Interpolator();

public:
    NiPoint3 m_kPoint3Value;   // 48 NiPoint3
    bool m_bValidValue;   // 54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator()
    : NiBlendInterpolator(), m_kPoint3Value(DAT_14384aa60), m_bValidValue(false)
{
}
}   // namespace f4m_141c32730

// @f4 0x141c32790
namespace f4m_141c32790 {
// FUN_141c32790: calls virtual function 49 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c32790 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();  // 188
};

struct Object_141c32790 {
    uint64_t unk00;  // 00

    void FUN_141c32790(Inner_141c32790* a_object);
};

void Object_141c32790::FUN_141c32790(Inner_141c32790* a_object)
{
    a_object->Unk31();
}
}   // namespace f4m_141c32790

// @f4 0x141c32a80
namespace f4m_141c32a80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c32570();

void FUN_141c32a80(void)
{
    FUN_141c32570();
    return;
}
}   // namespace f4m_141c32a80

// @f4 0x141c32aa0
namespace f4m_141c32aa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c32aa0(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c32aa0

// @f4 0x141c32b00
namespace f4m_141c32b00 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b8f0;

class NiBlendPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendPoint3Interpolator::GetRTTI() const
{
    return &DAT_145c0b8f0;
}
}   // namespace f4m_141c32b00

// @f4 0x141c32b10
namespace f4m_141c32b10 {
void FUN_141c2bd50();

void FUN_141c32b10(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c32b10

// @f4 0x141c32b20
namespace f4m_141c32b20 {
void FUN_141c2bd80();

void FUN_141c32b20(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c32b20

// @f4 0x141c32b30
namespace f4m_141c32b30 {
void FUN_141c2bd90();

void FUN_141c32b30(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c32b30

// @f4 0x141c32b40
namespace f4m_141c32b40 {
void FUN_141c2bd60();

void FUN_141c32b40(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c32b40

// @f4 0x141c32b50
namespace f4m_141c32b50 {
void FUN_141c2bd40();

void FUN_141c32b50(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c32b50

// @f4 0x141c32b60
namespace f4m_141c32b60 {
struct ColorA_141c32b60 {
    float r, g, b, a;
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e1ffb8[];
extern ColorA_141c32b60 DAT_145c0aa48;
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c2aaa0(void* mem);
void FUN_141c298c0(void* self, void* dst, void* arg);
}

struct TlsGuard_141c32b60 {
    uint32_t prev;
    TlsGuard_141c32b60(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~TlsGuard_141c32b60() { DAT_146a8c9c0 = prev; }
};

struct Obj_141c32b60 {
    void* vtbl;
    uint8_t pad08[0x40];
    ColorA_141c32b60 color;
    Obj_141c32b60() {
        FUN_141c2aaa0(this);
        vtbl = DAT_142e1ffb8;
        color = DAT_145c0aa48;
    }
};

// Clones the NiObject instance under TLS category 0x74 and copies its color field.
// src: PC_PDB_2019 0x141c32b60
Obj_141c32b60* CreateClone_141c32b60(Obj_141c32b60* self, void* arg) {
    TlsGuard_141c32b60 guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x58, 0, false);
    Obj_141c32b60* obj = mem ? new (mem) Obj_141c32b60() : 0;
    FUN_141c298c0(self, obj, arg);
    obj->color = self->color;
    return obj;
}
}   // namespace f4m_141c32b60

// @f4 0x141c32c70
namespace f4m_141c32c70 {
struct CopyableState {
    unsigned char baseState[0x48];
    float first;
    float second;
    float third;
    float fourth;
};

extern "C" void FUN_141c298c0(const CopyableState*, CopyableState*);

void FUN_141c32c70(const CopyableState* source, CopyableState* destination)
{
    FUN_141c298c0(source, destination);
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->fourth = source->fourth;
}
}   // namespace f4m_141c32c70

// @f4 0x141c32cb0
namespace f4m_141c32cb0 {
struct Stream_141c32cb0;

struct Member_141c32cb0
{
    void FUN_141ba96e0(Stream_141c32cb0* stream) throw();
};

class NiBlendQuaternionInterpolator
{
public:
    void FUN_141c32cb0(Stream_141c32cb0* stream) throw();
    void FUN_141c29a90(Stream_141c32cb0* stream) throw();

    char pad[0x48];
    Member_141c32cb0 member;    // 0x48
};

void NiBlendQuaternionInterpolator::FUN_141c32cb0(Stream_141c32cb0* stream) throw()
{
    FUN_141c29a90(stream);
    member.FUN_141ba96e0(stream);
}
}   // namespace f4m_141c32cb0

// @f4 0x141c32cf0
namespace f4m_141c32cf0 {
void FUN_141c29d10();

void FUN_141c32cf0(void)
{
    FUN_141c29d10();
    return;
}
}   // namespace f4m_141c32cf0

// @f4 0x141c32d00
namespace f4m_141c32d00 {
void FUN_141c29d20();

void FUN_141c32d00(void)
{
    FUN_141c29d20();
    return;
}
}   // namespace f4m_141c32d00

// @f4 0x141c32d10
namespace f4m_141c32d10 {
extern "C" {
    void FUN_141c29da0(void* param1, void* param2);
    void FUN_141ba9790(void* param1, void* param2);
}

void FUN_141c32d10(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    FUN_141c29da0(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    FUN_141ba9790(arg_rcx, arg_rdx);
}
}   // namespace f4m_141c32d10

// @f4 0x141c32e90
namespace f4m_141c32e90 {
extern "C" void FUN_141c2a960(void* self);
extern "C" void* DAT_142e1ffb8;
extern "C" uint32_t DAT_145c0aa48;
extern "C" uint32_t DAT_145c0aa4c;
extern "C" uint32_t DAT_145c0aa50;
extern "C" uint32_t DAT_145c0aa54;

struct NiBlendQuaternionInterpolator_141c32e90 {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator_141c32e90* FUN_141c32e90(NiBlendQuaternionInterpolator_141c32e90* self)
{
    FUN_141c2a960(self);
    self->vtable = &DAT_142e1ffb8;
    self->unk48 = DAT_145c0aa48;
    self->unk4c = DAT_145c0aa4c;
    self->unk50 = DAT_145c0aa50;
    self->unk54 = DAT_145c0aa54;
    return self;
}
}   // namespace f4m_141c32e90

// @f4 0x141c32ee0
namespace f4m_141c32ee0 {
class NiObjectNET;
struct NiQuaternion;

// src: RTTI (.?AVNiBlendQuaternionInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendQuaternionInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool FUN_141c32fe0(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // StoreSingleValue
void FUN_141c2a4c0(NiBlendQuaternionInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool FUN_141c330e0(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 43, overridden by NiBlendQuaternionInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = FUN_141c32fe0(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        FUN_141c2a4c0(interpolator);
        result = FUN_141c330e0(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace f4m_141c32ee0

// @f4 0x141c32f60
namespace f4m_141c32f60 {
class NiBlendQuaternionInterpolator;

bool FUN_141c32f60(const NiBlendQuaternionInterpolator*)
{
    return true;
}
}   // namespace f4m_141c32f60

// @f4 0x141c32f70
namespace f4m_141c32f70 {
extern "C" void FUN_141c2aaa0(void* self);
extern "C" void* DAT_142e1ffb8;
extern "C" uint32_t DAT_145c0aa48;
extern "C" uint32_t DAT_145c0aa4c;
extern "C" uint32_t DAT_145c0aa50;
extern "C" uint32_t DAT_145c0aa54;

struct NiBlendQuaternionInterpolator_141c32e90 {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator_141c32e90* FUN_141c32f70(NiBlendQuaternionInterpolator_141c32e90* self)
{
    FUN_141c2aaa0(self);
    self->vtable = &DAT_142e1ffb8;
    self->unk48 = DAT_145c0aa48;
    self->unk4c = DAT_145c0aa4c;
    self->unk50 = DAT_145c0aa50;
    self->unk54 = DAT_145c0aa54;
    return self;
}
}   // namespace f4m_141c32f70

// @f4 0x141c32fc0
namespace f4m_141c32fc0 {
// FUN_141c32fc0: calls virtual function 48 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c32fc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();  // 180
};

struct Object_141c32fc0 {
    uint64_t unk00;  // 00

    void FUN_141c32fc0(Inner_141c32fc0* a_object);
};

void Object_141c32fc0::FUN_141c32fc0(Inner_141c32fc0* a_object)
{
    a_object->Unk30();
}
}   // namespace f4m_141c32fc0
