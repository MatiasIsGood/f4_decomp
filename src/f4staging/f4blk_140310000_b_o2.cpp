// src/f4staging/f4blk_140310000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14031b000
namespace f4m_14031b000 {
// Reasoned: bit 2 of the signed flag byte at 0xb4.
struct FUN_14031b000_Object
{
    bool FUN_14031b000() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool FUN_14031b000_Object::FUN_14031b000() const
{
    return (((uint32_t)flags >> 2) & 1) ? true : false;
}
}   // namespace f4m_14031b000

// @f4 0x14031b010
namespace f4m_14031b010 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESGrassFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x27);
}
}   // namespace f4m_14031b010

// @f4 0x14031b020
namespace f4m_14031b020 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031b020(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b020

// @f4 0x14031b030
namespace f4m_14031b030 {
struct Obj {
    char m_pad_0x0[0xa8];
    float m_value;
};

float FUN_14031b030(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b030

// @f4 0x14031b040
namespace f4m_14031b040 {
// The maximum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMaxSlope (src: CommonLibF4 TESBoundObjects.h, slot 6E).
class TESGrass
{
public:
    float FUN_14031b040() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::FUN_14031b040() const
{
    return static_cast<float>(data.maxSlopeDegrees) * 0.0174532924f;
}
}   // namespace f4m_14031b040

// @f4 0x14031b060
namespace f4m_14031b060 {
// movzx eax, byte ptr [rcx + 0x9a]. // src: reasoned name

unsigned char FUN_14031b060(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x9a);
}
}   // namespace f4m_14031b060

// @f4 0x14031b070
namespace f4m_14031b070 {
// The minimum slope in radians.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; GRASS_DATA after CommonLibF4 TESBoundObjects.h (the code reads
// the density and slope bytes as unsigned).
struct GRASS_DATA
{
    uint8_t density;
    uint8_t minSlopeDegrees;
    uint8_t maxSlopeDegrees;
    unsigned char unknown03[0x1];
    uint16_t distanceFromWaterLevel;
    unsigned char unknown06[0x2];
    int32_t underwater;
    float positionRange;
    float heightRange;
    float colorRange;
    float wavePeriod;
    int8_t flags;
};

// src: RTTI (TESGrass); the target is its GetMinSlope (src: CommonLibF4 TESBoundObjects.h, slot 6D).
class TESGrass
{
public:
    float FUN_14031b070() const;

    unsigned char unknown000[0x98];
    GRASS_DATA data;
};

float TESGrass::FUN_14031b070() const
{
    return static_cast<float>(data.minSlopeDegrees) * 0.0174532924f;
}
}   // namespace f4m_14031b070

// @f4 0x14031b090
namespace f4m_14031b090 {
// movzx eax, byte ptr [rcx + 0x99]. // src: reasoned name

unsigned char FUN_14031b090(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x99);
}
}   // namespace f4m_14031b090

// @f4 0x14031b0a0
namespace f4m_14031b0a0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESGrassFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_14031b0a0

// @f4 0x14031b0b0
namespace f4m_14031b0b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031b0b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b0b0

// @f4 0x14031b0c0
namespace f4m_14031b0c0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESGrass factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESGrassFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x9);
}
}   // namespace f4m_14031b0c0

// @f4 0x14031b0d0
namespace f4m_14031b0d0 {
struct Obj {
    char m_pad_0x0[0xa4];
    float m_value;
};

float FUN_14031b0d0(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b0d0

// @f4 0x14031b0e0
namespace f4m_14031b0e0 {
struct ObjectWithValueA0 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  void *unk60;
  void *unk68;
  void *unk70;
  void *unk78;
  void *unk80;
  void *unk88;
  void *unk90;
  void *unk98;
  uint32_t valueA0;
};

uint32_t FUN_14031b0e0(const ObjectWithValueA0 *object) {
  return object->valueA0;
}
}   // namespace f4m_14031b0e0

// @f4 0x14031b0f0
namespace f4m_14031b0f0 {
// Reasoned: bit 1 of the signed flag byte at 0xb4.
struct FUN_14031b0f0_Object
{
    bool FUN_14031b0f0() const;

    uint8_t unk000[0xb4];
    char    flags; // 0xb4
};

bool FUN_14031b0f0_Object::FUN_14031b0f0() const
{
    return (((uint32_t)flags >> 1) & 1) ? true : false;
}
}   // namespace f4m_14031b0f0

// @f4 0x14031b100
namespace f4m_14031b100 {
struct Object_14031b100
{
    bool FUN_14031b100() const;

    uint8_t unk00[0xB4];
    bool flag : 1; // 0xB4, bit 0
};

// Whether flag bit 0 is set.
bool Object_14031b100::FUN_14031b100() const
{
    return flag;
}
}   // namespace f4m_14031b100

// @f4 0x14031b110
namespace f4m_14031b110 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float FUN_14031b110(Obj* self) { return self->m_value; }
}   // namespace f4m_14031b110

// @f4 0x14031b120
namespace f4m_14031b120 {
void FUN_14031b120(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace f4m_14031b120

// @f4 0x14031b130
namespace f4m_14031b130 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x4;
    } else {
        fields[180] &= ~0x4;
    }
}
}   // namespace f4m_14031b130

// @f4 0x14031b150
namespace f4m_14031b150 {
struct Obj {
    char m_pad[0xa0];
    int m_value;
};

void FUN_14031b150(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_14031b150

// @f4 0x14031b160
namespace f4m_14031b160 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtB4Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x2;
    } else {
        fields[180] &= ~0x2;
    }
}
}   // namespace f4m_14031b160

// @f4 0x14031b180
namespace f4m_14031b180 {
void FUN_14031b180(void *object, bool value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xb4);
  if (value) {
    *flag |= 1;
  } else {
    *flag &= 0xfe;
  }
}
}   // namespace f4m_14031b180

// @f4 0x14031b1a0
namespace f4m_14031b1a0 {
uint64_t FUN_140344340();
uint64_t FUN_140153d70(uint64_t, uint8_t);

extern unsigned char DAT_142c779a8[];
extern unsigned char DAT_142c77cf8[];
extern unsigned char DAT_142c77d48[];
extern unsigned char DAT_142c77da8[];
extern unsigned char DAT_142c77e08[];
extern unsigned char DAT_142c77e48[];
extern unsigned char DAT_142c77e88[];
extern unsigned char DAT_142c77ec8[];
extern unsigned char DAT_142c77f08[];
extern unsigned char DAT_142c77f48[];
extern unsigned char DAT_142c77f90[];
extern unsigned char DAT_142c77fb8[];

uint64_t FUN_14031b1a0(uint64_t arg1)
{
    FUN_140344340();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c779a8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c77cf8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c77d48);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x2f;
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c77da8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c77e08);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c77e48);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe8) = reinterpret_cast<uintptr_t>(DAT_142c77e88);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = reinterpret_cast<uintptr_t>(DAT_142c77ec8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = reinterpret_cast<uintptr_t>(DAT_142c77f08);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c77f48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = reinterpret_cast<uintptr_t>(DAT_142c77f90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = reinterpret_cast<uintptr_t>(DAT_142c77fb8);
    FUN_140153d70(arg1, 1);
    return arg1;
}
}   // namespace f4m_14031b1a0

// @f4 0x14031b270
namespace f4m_14031b270 {
// src: RTTI and vtables from the target identify TESKey.
// Reference: FNV teskey.cpp lifecycle ordering. Explicit ABI storage view; complete polymorphic headers remain pending.
extern const unsigned char DAT_142c779a8[];
extern const unsigned char DAT_142c77cf8[];
extern const unsigned char DAT_142c77d48[];
extern const unsigned char DAT_142c77da8[];
extern const unsigned char DAT_142c77e08[];
extern const unsigned char DAT_142c77e48[];
extern const unsigned char DAT_142c77e88[];
extern const unsigned char DAT_142c77ec8[];
extern const unsigned char DAT_142c77f08[];
extern const unsigned char DAT_142c77f48[];
extern const unsigned char DAT_142c77f90[];
extern const unsigned char DAT_142c77fb8[];
struct TESKey;void FUN_1403444d0(TESKey*);
struct TESKey {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
unsigned __int64 fieldd0;
const void* vtabled8;
unsigned __int64 fielde0;
const void* vtablee8;
unsigned __int64 fieldf0;
const void* vtablef8;
unsigned __int64 field100;
unsigned __int64 field108;
const void* vtable110;
unsigned __int64 field118;
unsigned __int64 field120;
const void* vtable128;
const void* vtable130;
unsigned __int64 field138;
unsigned __int64 field140;
const void* vtable148;
void FUN_140344640();~TESKey();};
TESKey::~TESKey(){
vtable0=DAT_142c779a8;
vtable68=DAT_142c77cf8;
vtable78=DAT_142c77d48;
vtableb8=DAT_142c77da8;
vtablec8=DAT_142c77e08;
vtabled8=DAT_142c77e48;
vtablee8=DAT_142c77e88;
vtablef8=DAT_142c77ec8;
vtable110=DAT_142c77f08;
vtable128=DAT_142c77f48;
vtable130=DAT_142c77f90;
vtable148=DAT_142c77fb8;
FUN_140344640();FUN_1403444d0(this);}
}   // namespace f4m_14031b270

// @f4 0x14031b330
namespace f4m_14031b330 {
// FUN_14031b330: the pointer at +0x770 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_14031b330 {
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
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    void*    value;  // 770
};

Inner_14031b330* FUN_14006b2a0();

void* FUN_14031b330()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_14031b330

// @f4 0x14031b350
namespace f4m_14031b350 {
class TESForm;
class TESKey;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESKey, 47>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(47, this);
}
}   // namespace f4m_14031b350

// @f4 0x14031b3c0
namespace f4m_14031b3c0 {
class TESForm;
class TESKey;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory()
{
    FUN_140151c30(47);
    FUN_140151af0(this);
}
}   // namespace f4m_14031b3c0

// @f4 0x14031b4a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031b4a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESKey;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESKey, 47>* FUN_14031b4a0(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031b4a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b510
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031b510 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESKey;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESKey, 47>* FUN_14031b510(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031b510
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b580
namespace f4m_14031b580 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14031b270(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14031b580(void* object, uint32_t flags)
{
    FUN_14031b270(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031b580

// @f4 0x14031b5e0
namespace f4m_14031b5e0 {
class MemoryManager;
class TESKey;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESKey* FUN_14031b1a0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESKey* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESKey* ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x168;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14031b1a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031b5e0

// @f4 0x14031b630
namespace f4m_14031b630 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESKeyFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2f);
}
}   // namespace f4m_14031b630

// @f4 0x14031b640
namespace f4m_14031b640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031b640(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b640

// @f4 0x14031b650
namespace f4m_14031b650 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESKeyFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_14031b650

// @f4 0x14031b660
namespace f4m_14031b660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031b660(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b660

// @f4 0x14031b670
namespace f4m_14031b670 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESKeyFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x13);
}
}   // namespace f4m_14031b670

// @f4 0x14031b680
namespace f4m_14031b680 {
// Does nothing (an empty override or callback).
void FUN_14031b680()
{
}
}   // namespace f4m_14031b680

// @f4 0x14031b690
namespace f4m_14031b690 {
class TESObjectMISC;

// src: RTTI and CommonLibF4, TESObjectMISC::SaveImpl, slot 0x67.
extern "C" void FUN_14031b690(TESObjectMISC*)
{
}
}   // namespace f4m_14031b690

// @f4 0x14031b6a0
namespace f4m_14031b6a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14031b6a0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14031b6a0

// @f4 0x14031b6c0
namespace f4m_14031b6c0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14031b6c0(void **item);
};

bool HolderStub::FUN_14031b6c0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14031b6c0

// @f4 0x14031b700
namespace f4m_14031b700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14031b700(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14031b700

// @f4 0x14031b710
namespace f4m_14031b710 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031b710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031b710

// @f4 0x14031b760
namespace f4m_14031b760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031b760(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14031b760

// @f4 0x14031b7d0
namespace f4m_14031b7d0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14031b7d0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14031b7d0

// @f4 0x14031b830
namespace f4m_14031b830 {
// FUN_14031b830: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031b830;

class Checker_14031b830 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031b830* a_item);  // 20
};

struct Callback_14031b830 {
    bool*              result;   // 00
    Checker_14031b830* checker;  // 08

    uint32_t FUN_14031b830(void* a_key, Item_14031b830* a_item);
};

uint32_t Callback_14031b830::FUN_14031b830(void* a_key, Item_14031b830* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031b830

// @f4 0x14031b8a0
namespace f4m_14031b8a0 {
// The three vtables the object installs.  src: RTTI
extern "C" char DAT_142c780a8[];  // ??_7TESLevCharacter@@6B@
extern "C" char DAT_142c783e8[];  // ??_7TESLevCharacter@@6BTESLeveledList@@@
extern "C" char DAT_142c78458[];  // ??_7TESLevCharacter@@6BBGSModelMaterialSwap@@@

// The three base initialisers.  src: reasoned name
void FUN_140326c70(void* aSelf);
void FUN_14015b610(void* aBase);
void FUN_140052c50(void* aBase);
void FUN_140152130(void* aSelf);
void FUN_140153d70(void* aSelf, bool aFlag);

// Builds a leveled-character form.  src: RTTI
void* FUN_14031b8a0(void* self)
{
    FUN_140326c70(self);
    FUN_14015b610((char*)self + 0x68);
    FUN_140052c50((char*)self + 0x98);
    *(void**)self = DAT_142c780a8;
    *(unsigned char*)((char*)self + 0x1A) = 0x2E;
    *(void**)((char*)self + 0x68) = DAT_142c783e8;
    *(void**)((char*)self + 0x98) = DAT_142c78458;
    FUN_140152130(self);
    FUN_140153d70(self, true);
    return self;
}
}   // namespace f4m_14031b8a0

// @f4 0x14031b920
namespace f4m_14031b920 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x28];
	void** pVtable98;
};
extern void* DAT_142c780a8[];
extern void* DAT_142c783e8[];
extern void* DAT_142c78458[];
void FUN_140052c90(void* apThis);
void FUN_14015b640(void* apThis);
void FUN_140326ca0(Object* apThis);

void FUN_14031b920(Object* apThis)
{
	apThis->pVtable = DAT_142c780a8;
	apThis->pVtable68 = DAT_142c783e8;
	apThis->pVtable98 = DAT_142c78458;
	FUN_140052c90(&apThis->pVtable98);
	FUN_14015b640(&apThis->pVtable68);
	FUN_140326ca0(apThis);
}
}   // namespace f4m_14031b920

// @f4 0x14031b980
namespace f4m_14031b980 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};


struct EntryData { unsigned short level, reserved; unsigned form; unsigned short count; unsigned char chance,flags; };
struct ListEntry { void* form; void* ownership; };
struct ListData {
    void* entries; uint64_t global; void* conditionState; char conditions[0x13]; unsigned char flags,maxCount;
};
struct LeveledItem : ObjectForm {
    char boundState[0x48]; ListData list;
};
struct LoadableObject : LeveledItem, ModelComponent {
    bool FUN_14031b980(PluginFile*);
};
extern ListEntry* DAT_1458e36d8;
extern __declspec(thread) int32_t DAT_146a8c9c0;
unsigned char FUN_1401312a0(PluginFile*);
void FUN_14031c4a0(ListData*,unsigned char);
void FUN_14015b790(ListData*,unsigned char);
void FUN_14015b8b0(ListData*,unsigned);
void FUN_1401556a0(void*,PluginFile*);
ListEntry* FUN_14015bb10(ListData*,unsigned short,unsigned short,unsigned char,uint64_t,void*);
void FUN_141b0f450(void*,int*);
void* FUN_141b0efd0(void*,size_t,unsigned,bool);
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void* FUN_14007e920(void*);
void FUN_14007e950(void*,PluginFile*);
void FUN_140154520(LoadableObject*, PluginFile*);
void FUN_140153d70(LoadableObject*, bool);
int32_t FUN_1401316e0(PluginFile*);
bool FUN_140131730(PluginFile*);
bool FUN_1401317f0(PluginFile*, void*, uint32_t);
void FUN_140154230(LoadableObject*, PluginFile*);
void FUN_1401600f0(ModelComponent*, PluginFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140051400(void*, PluginFile*);
void FUN_1401544d0(LoadableObject*, PluginFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kLLKC = 0x434b4c4c,
    kLVLD = 0x444c564c,
    kLVLF = 0x464c564c,
    kLVLM = 0x4d4c564c,
    kLVLG = 0x474c564c,
    kLVSG = 0x4753564c,
    kLLCT = 0x54434c4c,
    kLVLO = 0x4f4c564c,
    kCOED = 0x44454f43,
    kCTDA = 0x41445443,
    kLLOF = 0x464f4c4c
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool LoadableObject::FUN_14031b980(PluginFile* file) {
    if(FUN_1401312a0(file)!=46) return false;
    FUN_140154520(this,file);
    typedef void (*ReadComponent)(LoadableObject*, PluginFile*);
    typedef void (*SetEditorID)(LoadableObject*, const char*);
    typedef void* (*GetObjectTemplate)(LoadableObject*);
    do {
        switch(FUN_1401316e0(file)) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
                case kMODC: {
            float colorRemap = 0.0f;
            FUN_1401317f0(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
                case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            FUN_1401600f0(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
                case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            FUN_1401317f0(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kLLKC: FUN_1401556a0(&list.conditionState,file); break;
        case kLVLD: { unsigned char chance=0; FUN_1401317f0(file,&chance,1); FUN_14015b790(&list,chance); break; }
        case kLVLF: FUN_1401317f0(file,&list.flags,1); break;
        case kLVLM: FUN_1401317f0(file,&list.maxCount,1); break;
        case kLVLG: { unsigned id=0; FUN_1401317f0(file,&id,4); list.global=id; break; }
        case kLVSG: { unsigned id=0; FUN_1401317f0(file,&id,4); FUN_14015b8b0(&list,id); break; }
        case kLLCT: case kLVLO: case kCOED: case kCTDA: case kLLOF:
            switch(FUN_1401316e0(file)) {
            case kLLCT: { unsigned char count=0; FUN_1401317f0(file,&count,1); FUN_14031c4a0(&list,count); break; }
            case kLVLO: {
                EntryData record={};
                FUN_1401317f0(file,&record,sizeof(record));
                if(file->formVersion<69) record.chance=0;
                DAT_1458e36d8=FUN_14015bb10(&list,record.level,record.count,record.chance,record.form,0);
                break;
            }
            case kCOED:
                if(DAT_1458e36d8) {
                    AllocationContext allocation;
                    allocation.Enter(98);
                    if(DAT_1438cce00!=2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
                    void* memory=FUN_141b0efd0(&DAT_1438cc980,24,0,false);
                    void* ownership=memory ? FUN_14007e920(memory) : 0;
                    FUN_14007e950(ownership,file);
                    DAT_1458e36d8->ownership=ownership;
                    allocation.Leave();
                }
                break;
            }
            break;
        }
    } while(FUN_140131730(file));
    FUN_140153d70(this,false);
    return true;
}
}   // namespace f4m_14031b980

// @f4 0x14031be90
namespace f4m_14031be90 {
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk01();

    long refCount;
};

void FUN_14031be90(void* unusedRdx, void* unusedRcx, RefCountedObject** handle)
{
    RefCountedObject* object = *handle;
    if (object != 0)
    {
        *handle = 0;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk01();
    }
}
}   // namespace f4m_14031be90

// @f4 0x14031bec0
namespace f4m_14031bec0 {
// Does nothing (an empty override or callback).
void FUN_14031bec0()
{
}
}   // namespace f4m_14031bec0

// @f4 0x14031bed0
namespace f4m_14031bed0 {
// mov eax, dword ptr [rip -> DAT_1436e3770]. // src: reasoned name

extern "C" { extern int DAT_1436e3770; }

int FUN_14031bed0(void)
{
    return DAT_1436e3770;
}
}   // namespace f4m_14031bed0

// @f4 0x14031bee0
namespace f4m_14031bee0 {
// TESLevCharacter virtual slot 11: checks a value close to 0x2d. // src: RTTI (owner in pack.json)

struct TESLevCharacter {
    bool GetLevel(unsigned int value);
};

bool TESLevCharacter::GetLevel(unsigned int value)
{
    bool result = false;
    if ((value - 0x2d) <= 1)
        result = true;
    return result;
}
}   // namespace f4m_14031bee0

// @f4 0x14031bf00
namespace f4m_14031bf00 {
void FUN_140152a00(void*, void*);
void FUN_14015d490(void*, void*);

void FUN_14031bf00(void* apArg1, void* apArg2)
{
    FUN_140152a00(apArg1, apArg2);
    FUN_14015d490((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf00

// @f4 0x14031bf40
namespace f4m_14031bf40 {
void FUN_140152a90(void*, void*);
void FUN_14015d5a0(void*, void*);

void FUN_14031bf40(void* apArg1, void* apArg2)
{
    FUN_140152a90(apArg1, apArg2);
    FUN_14015d5a0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf40

// @f4 0x14031bf80
namespace f4m_14031bf80 {
void FUN_140152bb0(void*, void*);
void FUN_14015d6b0(void*, void*);

void FUN_14031bf80(void* apArg1, void* apArg2)
{
    FUN_140152bb0(apArg1, apArg2);
    FUN_14015d6b0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031bf80

// @f4 0x14031bfd0
namespace f4m_14031bfd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031bfd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031bfd0
