// src/f4staging/f4blk_140df0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140df00d0
namespace f4m_140df00d0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot210() {
    return FUN_14006b1f0()[66];
}
}   // namespace f4m_140df00d0

// @f4 0x140df0180
namespace f4m_140df0180 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot228() {
    return FUN_14006b1f0()[69];
}
}   // namespace f4m_140df0180

// @f4 0x140df01a0
namespace f4m_140df01a0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot240() {
    return FUN_14006b1f0()[72];
}
}   // namespace f4m_140df01a0

// @f4 0x140df01c0
namespace f4m_140df01c0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot250() {
    return FUN_14006b1f0()[74];
}
}   // namespace f4m_140df01c0

// @f4 0x140df0260
namespace f4m_140df0260 {
// Whether the actor is done speaking: bit 0x20 of its flags is clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (Actor), niFlags after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool QSpeakingDone() const;   // src: CommonLibF4 Actor.h (Actor slot 111; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x2C8];
    NiTFlags<uint32_t, Actor> niFlags;   // 2D0
};

bool Actor::QSpeakingDone() const
{
    return !static_cast<bool>((niFlags.flags >> 5) & 1);
}
}   // namespace f4m_140df0260

// @f4 0x140df0270
namespace f4m_140df0270 {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0xE01; its real name is not known yet).
uint8_t FUN_140df0270(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xE01) & 0x10) != 0;
}
}   // namespace f4m_140df0270

// @f4 0x140df0280
namespace f4m_140df0280 {
extern char DAT_1458d5180;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0280() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0280() const
{
    return &DAT_1458d5180;
}
}   // namespace f4m_140df0280

// @f4 0x140df0290
namespace f4m_140df0290 {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x440; its real name is not known yet).
uint8_t FUN_140df0290(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x440) & 0x40) != 0;
}
}   // namespace f4m_140df0290

// @f4 0x140df02a0
namespace f4m_140df02a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_140df02a0(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140df02a0

// @f4 0x140df02b0
namespace f4m_140df02b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_140df02b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140df02b0

// @f4 0x140df02c0
namespace f4m_140df02c0 {
float FUN_140df02c0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140df02c0

// @f4 0x140df02d0
namespace f4m_140df02d0 {
extern float DAT_146542c1c;

float FUN_140df02d0()
{
    return DAT_146542c1c;
}
}   // namespace f4m_140df02d0

// @f4 0x140df02e0
namespace f4m_140df02e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_140df02e0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140df02e0

// @f4 0x140df02f0
namespace f4m_140df02f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
};

unsigned int FUN_140df02f0(UnkObject* self) {
    return self->unk42;
}
}   // namespace f4m_140df02f0

// @f4 0x140df0300
namespace f4m_140df0300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
};

unsigned int FUN_140df0300(UnkObject* self) {
    return self->unk3E;
}
}   // namespace f4m_140df0300

// @f4 0x140df0310
namespace f4m_140df0310 {
float FUN_140df0310(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x344);
}
}   // namespace f4m_140df0310

// @f4 0x140df0320
namespace f4m_140df0320 {
extern char DAT_1458d5220;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0320() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0320() const
{
    return &DAT_1458d5220;
}
}   // namespace f4m_140df0320

// @f4 0x140df0330
namespace f4m_140df0330 {
extern char DAT_1458d5430;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0330() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0330() const
{
    return &DAT_1458d5430;
}
}   // namespace f4m_140df0330

// @f4 0x140df0340
namespace f4m_140df0340 {
extern char DAT_1458d5078;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0340() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0340() const
{
    return &DAT_1458d5078;
}
}   // namespace f4m_140df0340

// @f4 0x140df0350
namespace f4m_140df0350 {
extern char DAT_1458d5228;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0350() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0350() const
{
    return &DAT_1458d5228;
}
}   // namespace f4m_140df0350

// @f4 0x140df0360
namespace f4m_140df0360 {
extern char DAT_1458d5230;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0360() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0360() const
{
    return &DAT_1458d5230;
}
}   // namespace f4m_140df0360

// @f4 0x140df0370
namespace f4m_140df0370 {
extern char DAT_1458d5080;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0370() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0370() const
{
    return &DAT_1458d5080;
}
}   // namespace f4m_140df0370

// @f4 0x140df0380
namespace f4m_140df0380 {
extern char DAT_14609a098;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0380() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0380() const
{
    return &DAT_14609a098;
}
}   // namespace f4m_140df0380

// @f4 0x140df0390
namespace f4m_140df0390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int FUN_140df0390(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140df0390

// @f4 0x140df03a0
namespace f4m_140df03a0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned char pad190;
    unsigned char pad191;
    unsigned char pad192;
    unsigned char pad193;
    unsigned int unk194;
};

unsigned int FUN_140df03a0(C* self)
{
    return self->unk194;
}
}   // namespace f4m_140df03a0

// @f4 0x140df03b0
namespace f4m_140df03b0 {
// FUN_140df03b0: returns the 32-bit handle at +0x14 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140df03b0 {
    Handle_140df03b0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140df03b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t handle;  // 14

    Handle_140df03b0 FUN_140df03b0();
};

Handle_140df03b0 Object_140df03b0::FUN_140df03b0()
{
    return Handle_140df03b0(handle);
}
}   // namespace f4m_140df03b0

// @f4 0x140df03c0
namespace f4m_140df03c0 {
extern char DAT_143792c74;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df03c0() const;
};

const void* BGSProcedureRangeExecState::FUN_140df03c0() const
{
    return &DAT_143792c74;
}
}   // namespace f4m_140df03c0

// @f4 0x140df03d0
namespace f4m_140df03d0 {
float FUN_140df03d0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe0);
}
}   // namespace f4m_140df03d0

// @f4 0x140df03e0
namespace f4m_140df03e0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
};
int FUN_140df03e0(const UnknownRecord* record)
{
    return record->unk04;
}
}   // namespace f4m_140df03e0

// @f4 0x140df03f0
namespace f4m_140df03f0 {
// src: reasoned name - the owner of the float this accessor returns.
class FirstFieldHolder
{
public:
    uint64_t unk00;
    float unk08;
};

float FUN_140df03f0(FirstFieldHolder* object)
{
    return object->unk08;
}
}   // namespace f4m_140df03f0

// @f4 0x140df0400
namespace f4m_140df0400 {
struct UnkObject {
    float unk00;
};

float FUN_140df0400(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_140df0400

// @f4 0x140df0410
namespace f4m_140df0410 {
struct Self140df0410 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    void* f78; void* f80; void* f88; void* f90; void* f98;
    float value;
};

// src: reasoned — float getter at offset 0xa0
float FUN_140df0410(Self140df0410* self)
{
    return self->value;
}
}   // namespace f4m_140df0410

// @f4 0x140df0420
namespace f4m_140df0420 {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0xDFC; its real name is not known yet).
uint8_t FUN_140df0420(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xDFC) & 0x4) != 0;
}
}   // namespace f4m_140df0420

// @f4 0x140df0430
namespace f4m_140df0430 {
// FUN_140df0430: returns the 16-bit value at +0x96.
// src: reasoned (name unknown)
struct Object_140df0430 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint32_t unk90;  // 90
    uint16_t unk94;  // 94
    uint16_t value;  // 96

    uint16_t FUN_140df0430();
};

uint16_t Object_140df0430::FUN_140df0430()
{
    return value;
}
}   // namespace f4m_140df0430

// @f4 0x140df0440
namespace f4m_140df0440 {
extern char DAT_1458d5160;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0440() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0440() const
{
    return &DAT_1458d5160;
}
}   // namespace f4m_140df0440

// @f4 0x140df0450
namespace f4m_140df0450 {
extern char DAT_1458d5168;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0450() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0450() const
{
    return &DAT_1458d5168;
}
}   // namespace f4m_140df0450

// @f4 0x140df0460
namespace f4m_140df0460 {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned FUN_140df0460(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace f4m_140df0460

// @f4 0x140df0470
namespace f4m_140df0470 {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned FUN_140df0470(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace f4m_140df0470

// @f4 0x140df0480
namespace f4m_140df0480 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1D8By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[118]) & 0x1;
}
}   // namespace f4m_140df0480

// @f4 0x140df0490
namespace f4m_140df0490 {
// An object with a 32-bit flag word at +0x10 (its earlier fields are not known here).
struct FlagMaskObject_140df0490
{
	void* unk00;
	void* unk08;
	unsigned int m_flags;  // 10

	bool FUN_140df0490() const;
};

// Tests flag bit 11.
bool FlagMaskObject_140df0490::FUN_140df0490() const
{
	return (m_flags & 0x800) > 0;
}
}   // namespace f4m_140df0490

// @f4 0x140df04a0
namespace f4m_140df04a0 {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned FUN_140df04a0(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace f4m_140df04a0

// @f4 0x140df04b0
namespace f4m_140df04b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df04b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04b0

// @f4 0x140df04c0
namespace f4m_140df04c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df04c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04c0

// @f4 0x140df04d0
namespace f4m_140df04d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df04d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04d0

// @f4 0x140df04e0
namespace f4m_140df04e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df04e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04e0

// @f4 0x140df04f0
namespace f4m_140df04f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df04f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df04f0

// @f4 0x140df0500
namespace f4m_140df0500 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df0500(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df0500

// @f4 0x140df0510
namespace f4m_140df0510 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df0510(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df0510

// @f4 0x140df0520
namespace f4m_140df0520 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140df0520(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140df0520

// @f4 0x140df0530
namespace f4m_140df0530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_140df0530(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140df0530

// @f4 0x140df0540
namespace f4m_140df0540 {
struct Self140df0540 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300;
    float value;
};

// src: reasoned - field accessor at offset 0x308
float FUN_140df0540(Self140df0540* self)
{
    return self->value;
}
}   // namespace f4m_140df0540

// @f4 0x140df0550
namespace f4m_140df0550 {
extern char DAT_1458d51c8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140df0550() const;
};

const void* BGSProcedureRangeExecState::FUN_140df0550() const
{
    return &DAT_1458d51c8;
}
}   // namespace f4m_140df0550

// @f4 0x140df0560
namespace f4m_140df0560 {
// movzx eax, byte ptr [rcx + 0xb2]. // src: reasoned name

unsigned char FUN_140df0560(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb2);
}
}   // namespace f4m_140df0560

// @f4 0x140df0570
namespace f4m_140df0570 {
// movzx eax, byte ptr [rcx + 0xb0]. // src: reasoned name

unsigned char FUN_140df0570(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb0);
}
}   // namespace f4m_140df0570

// @f4 0x140df0580
namespace f4m_140df0580 {
// movzx eax, byte ptr [rcx + 0xb1]. // src: reasoned name

unsigned char FUN_140df0580(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb1);
}
}   // namespace f4m_140df0580

// @f4 0x140df0590
namespace f4m_140df0590 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot288() {
    return FUN_14006b1f0()[81];
}
}   // namespace f4m_140df0590

// @f4 0x140df05b0
namespace f4m_140df05b0 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot298() {
    return FUN_14006b1f0()[83];
}
}   // namespace f4m_140df05b0

// @f4 0x140df0630
namespace f4m_140df0630 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);

void FUN_140df0630(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    FUN_1400244d0(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140df0630

// @f4 0x140df07e0
namespace f4m_140df07e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140df07e0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140df07e0

// @f4 0x140df0990
namespace f4m_140df0990 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140df0990(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140df0990

// @f4 0x140df0b40
namespace f4m_140df0b40 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140df0b40(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140df0b40

// @f4 0x140df0cf0
namespace f4m_140df0cf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140df0cf0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140df0cf0

// @f4 0x140df0ea0
namespace f4m_140df0ea0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140df0ea0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140df0ea0
