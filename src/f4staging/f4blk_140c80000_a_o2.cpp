// src/f4staging/f4blk_140c80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x140c8a220
namespace f4m_140c8a220 {
void FUN_140c8a370();

void FUN_140c8a220(void)
{
    FUN_140c8a370();
    return;
}
}   // namespace f4m_140c8a220

// @f4 0x140c8a240
namespace f4m_140c8a240 {
extern float DAT_146543df0;

float FUN_140c8a240()
{
    return DAT_146543df0;
}
}   // namespace f4m_140c8a240

// @f4 0x140c8a250
namespace f4m_140c8a250 {
extern void* DAT_14372da78;

void* FUN_140c8a250()
{
    return DAT_14372da78;
}
}   // namespace f4m_140c8a250

// @f4 0x140c8a260
namespace f4m_140c8a260 {
// FUN_140c8a260: whether the 32-bit value at +0xB48 is not zero.
// src: reasoned (name unknown)
struct Object_140c8a260 {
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
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint32_t value;  // B48

    bool FUN_140c8a260();
};

bool Object_140c8a260::FUN_140c8a260()
{
    return value != 0;
}
}   // namespace f4m_140c8a260

// @f4 0x140c8a370
namespace f4m_140c8a370 {
extern void* __restrict DAT_145aa4388;
uint64_t FUN_140c897b0(int64_t * a1, int64_t * __restrict a2) throw();
void FUN_140eaff80(void*) throw();
struct Spring;

struct SpringArray
{
    Spring** __restrict data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size; // +0x10
    bool empty() const { return !size; }
    Spring** begin() const { return empty() ? 0 : data; }
    Spring** end() const { return empty() ? 0 : data + size; }
};

struct Manager
{
    uint8_t pad0[2872];
    SpringArray springs; // +0xb38
    __forceinline Manager(const Manager& rhs_) { springs = (&rhs_.springs)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Manager() {}
};

static __forceinline void Help_1(Spring**& end, Manager*& manager)
{
    end = (&manager->springs)[0].end();
}

inline char Cond_1(int64_t& self, Spring** current)
{
    return (uint32_t)FUN_140c897b0((int64_t*)&self, (((int64_t*)current))) != 1;
}
__forceinline bool Cond_2(Spring** current, Spring** end)
{
    return current != end;
}

void FUN_140c8a370(uint64_t a1)
{
    {
        
        Spring** end;
        int64_t self = a1;
        union { Manager* manager; unsigned char pad_1[4]; }; manager = (Manager*)DAT_145aa4388;
        
        
        
        
        Spring** current = (&manager->springs)[0].begin();
        
        
        Help_1(end, manager);
        
        if (current != end)
        {
            do
            {
                if (Cond_1(self, current))
                    break;
                ++current;
            } while (current != end);
        }
    }
    return FUN_140eaff80(DAT_145aa4388);
}
}   // namespace f4m_140c8a370

// @f4 0x140c8a400
namespace f4m_140c8a400 {
class TelekinesisSource;
class PlayerCharacter;
extern TelekinesisSource* DAT_1458e2b30;     // the source the handle comes from
extern PlayerCharacter* DAT_145aa4388;       // the player character (modding community: PlayerCharacter singleton)

// src: reasoned layout from this function: the object FUN_14006b2a0 gives (a pointer at +0x728)
struct TelekinesisState {
    uint8_t unk000[0x728];
    void* unk728;   // 728
};

// src: RTTI (.?AVTelekinesisEffect@@, an ActiveEffect); fields from this function
struct TelekinesisEffectView {
    uint8_t unk00[0xa0];
    uint32_t handle;   // A0
    uint8_t unkA4[5];
    bool unkA9;        // A9
};

uint32_t* FUN_1409ddeb0(TelekinesisSource* source, uint32_t* handle);                          // gives a handle
bool FUN_140c89ba0(TelekinesisEffectView* effect);                                            // a state test
TelekinesisState* FUN_14006b2a0();                                                           // the state object
void FUN_140da9650(PlayerCharacter* player, uint32_t* handle, void* value, bool flag);       // hands it to the player
void FUN_140c4ede0(TelekinesisEffectView* effect, uint32_t value);                           // an effect update

// src: RTTI (slot 22 of TelekinesisEffect's vtable); the function's name is not known. Takes a handle from
// DAT_1458e2b30 into +0xA0; when the test passes, hands the state's +0x728 value to the player and clears +0xA9,
// otherwise updates the effect.
void FUN_140c8a400(TelekinesisEffectView* effect)
{
    {
        uint32_t handle;
        effect->handle = *FUN_1409ddeb0(DAT_1458e2b30, &handle);
        if (FUN_140c89ba0(effect)) {
            TelekinesisState* state = FUN_14006b2a0();
            if (state->unk728) {
                FUN_140da9650(DAT_145aa4388, &handle, state->unk728, true);
            }
            effect->unkA9 = false;
            return;
        }
    }
    FUN_140c4ede0(effect, 0);
}
}   // namespace f4m_140c8a400

// @f4 0x140c8a780
namespace f4m_140c8a780 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c8a780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c8a780

// @f4 0x140c8a7d0
namespace f4m_140c8a7d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c8a7d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c8a7d0

// @f4 0x140c8a820
namespace f4m_140c8a820 {
uint64_t FUN_140c4e360(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d33ba8[];

uint64_t FUN_140c8a820(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_140c4e360(arg1, arg2, arg3, arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d33ba8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xd8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(value7 + 0x70);
    if ((static_cast<uint8_t>((value8 >> 10)) & 1) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_140c8a820

// @f4 0x140c8a890
namespace f4m_140c8a890 {
uint64_t FUN_140c4e360();

extern unsigned char DAT_142d33ba8[];

uint64_t FUN_140c8a890(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_140c4e360();
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d33ba8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = arg5;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg4 + 0x10);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x70);
    if ((static_cast<uint8_t>((value6 >> 10)) & 1) == 0) {
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_140c8a890

// @f4 0x140c8a900
namespace f4m_140c8a900 {
// Stand-in for ActiveEffect (src: RTTI); its slot-21 implementation is FUN_140c50070.
class ActiveEffect_140c8a900
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Unk17();                  // 0xB8
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual bool Unk1F();                  // 0xF8

    void FUN_140c50070();

    bool IsFlag16() const { return (flags >> 16) & 1; }
    bool IsFlag17() const { return (flags >> 17) & 1; }

    char pad08[0x84 - 0x8];
    uint32_t flags;             // 0x84
};

// src: RTTI (class name)
class AbsorbEffect : public ActiveEffect_140c8a900
{
public:
    void FUN_140c8a900();
};

// Virtual slot 21: once (flag 0x20000), runs slot 23 when slot 31 allows it and flag 0x10000 is set; then the base version.
void AbsorbEffect::FUN_140c8a900()
{
    if (Unk1F() && IsFlag16() && !IsFlag17())
    {
        Unk17();
        flags |= 0x20000;
    }
    FUN_140c50070();
}
}   // namespace f4m_140c8a900

// @f4 0x140c8aa70
namespace f4m_140c8aa70 {
struct Holder
{
    void* unknown000;
};

struct Target
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool unknown600(bool value);
};

extern void* FUN_140c6cc60(void* pointer);

bool FUN_140c8aa70(Holder* holder)
{
    void* pointer = holder->unknown000;
    if (pointer != 0)
    {
        Target* target = (Target*)FUN_140c6cc60(pointer);
        if (target != 0 && !target->unknown600(true))
            return true;
    }
    return false;
}
}   // namespace f4m_140c8aa70

// @f4 0x140c8aab0
namespace f4m_140c8aab0 {
class ActorValueInfo;

// src: reasoned (field offset only)
class ActorValue {
public:
    char pad[0xd8];
    ActorValueInfo* Health;
};

// src: PC_PDB_2019 0x140c8aab0
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 0x140c8aab0
class ActiveEffect {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual bool FUN_vslot29();  // src: reasoned

    float GetMagnitude() const;

    char pad[0x90];
};

// src: PC_PDB_2019 0x140c8aab0
class ValueModifierEffect : public ActiveEffect {
public:
    virtual bool IsCausingHealthDamage();

    const ActorValueInfo* pWhichActorValue;
};

bool ValueModifierEffect::IsCausingHealthDamage()
{
    if (!(GetMagnitude() >= 0.0f)) {
        const ActorValueInfo* health = BSTSingletonImplicit<ActorValue>::QInstance().Health;
        if (health == pWhichActorValue && FUN_vslot29())
            return true;
    }
    return false;
}
}   // namespace f4m_140c8aab0

// @f4 0x140c8ab10
namespace f4m_140c8ab10 {
// ValueModifierEffect::IsCausingRadDamage (0x140c8ab10)  // src: PDB 1.10.155

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue
{
public:
    uint8_t unk_000[0x1D0];   // +0x000
    void* activeValue;        // +0x1D0
};

class ActiveEffect
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual bool Unk_29();

    float GetMagnitude() const;

    uint8_t unk_000[0x90];    // +0x008
    ActorValue* actorValue;   // +0x098
};

class ValueModifierEffect : public ActiveEffect
{
};

bool FUN_140c8ab10(ValueModifierEffect* self)
{
    if (self->GetMagnitude() > 0.0f) {
        void* value = BSTSingletonImplicit<ActorValue>::QInstance().activeValue;
        if (value == self->actorValue) {
            if (self->Unk_29()) {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_140c8ab10

// @f4 0x140c8ab70
namespace f4m_140c8ab70 {
struct Object;

struct Object
{
	char pad00[0x80];
	float f80;
	char pad84[0x14];
	unsigned __int64 u98;
};

unsigned __int64 FUN_140c4eb80();
unsigned char FUN_14006f8c0(unsigned __int64, unsigned __int64);
float FUN_140c4eb90(Object*);
void FUN_140c4ea50(Object*, unsigned __int64);

void FUN_140c8ab70(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u98;
	unsigned __int64 r0 = FUN_140c4eb80();
	unsigned char r1 = FUN_14006f8c0(r0, v0);
	if ((unsigned char)r1)
	{
	float r2 = FUN_140c4eb90(apThis);
	apThis->f80 = -r2;
	}
	FUN_140c4ea50(apThis, auiArg1);
}
}   // namespace f4m_140c8ab70

// @f4 0x140c8abe0
namespace f4m_140c8abe0 {
struct Target_140c8abe0;

// src: reasoned (vtable slots 103 and 105 of the target)
struct TargetVtbl_140c8abe0 {
    void* slots0[103];                         // src: reasoned
    int (*GetSlot103)(const Target_140c8abe0*);  // src: reasoned
    void* slot104;                             // src: reasoned
    int (*GetSlot105)(const Target_140c8abe0*);  // src: reasoned
};

struct Target_140c8abe0 {
    TargetVtbl_140c8abe0* vtbl;  // src: reasoned
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect, fields read only)
struct Effect_140c8abe0 {
    uint8_t pad00[0x48];        // src: reasoned
    Target_140c8abe0* pTarget;  // src: reasoned
    uint8_t pad50[0x34];        // src: reasoned
    uint32_t uiFlags;           // src: reasoned
    bool GetFlag8() const { return (uiFlags >> 8) & 1; }  // src: reasoned
    bool FUN_140c8abe0() const;
};

// src: PC_PDB_2019 0x140c8abe0 (ValueModifierEffect::IsZeroDurationException)
bool Effect_140c8abe0::FUN_140c8abe0() const {
    bool result = false;
    if (GetFlag8()) {
        result = true;
    } else if (pTarget->vtbl->GetSlot105(pTarget) == 2) {
        result = true;
    } else {
        switch (pTarget->vtbl->GetSlot103(pTarget)) {
        case 1:
        case 4:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140c8abe0

// @f4 0x140c8ac40
namespace f4m_140c8ac40 {
class AbsorbEffect;

bool FUN_140c8ac40(const AbsorbEffect*)
{
    return true;
}
}   // namespace f4m_140c8ac40

// @f4 0x140c8ac50
namespace f4m_140c8ac50 {
struct FUN_140c8ac50_Object;
uint32_t FUN_140c6cc60(FUN_140c8ac50_Object* object);

// Reasoned: FUN_140c6cc60 of the object at 0x58, or 0.
struct FUN_140c8ac50_Owner
{
    uint32_t FUN_140c8ac50() const;

    uint8_t               unk00[0x58];
    FUN_140c8ac50_Object* object; // 0x58
};

uint32_t FUN_140c8ac50_Owner::FUN_140c8ac50() const
{
    return object ? FUN_140c6cc60(object) : 0;
}
}   // namespace f4m_140c8ac50

// @f4 0x140c8acd0
namespace f4m_140c8acd0 {
class ActorValueInfo
{
public:
    unsigned int GetFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x170); }
};

class ActorValueOwner
{
public:
    virtual void VirtualSlot00();
    virtual float GetActorValue(ActorValueInfo* actorValue);
};

class Actor
{
public:
    ActorValueOwner* GetActorValueOwner() { return reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(this) + 0x58); }
};

class MagicTarget;

Actor* FUN_140c6cc60(MagicTarget* target);
void FUN_140c6d380(MagicTarget* target, ActorValueInfo* actorValue);
struct ActorValueList
{
    ActorValueInfo* GetHealth() const { return *reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0xd8); }
};
ActorValueList* FUN_14006b1f0();

// Only the slot this function calls is named; the earlier slots keep the layout.
class AccumulatingValueModifierEffect
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* actorValue);

    float FUN_140c4eb90();
    void ApplyAccumulatedValue();
    bool IsAccumulationDisabled() const { return (flags >> 7) & 1; }

    void* unk08[10];
    MagicTarget* target;            // 58
    void* unk60[4];
    float accumulatedValue;         // 80
    unsigned int flags;             // 84
    void* unk88[2];
    ActorValueInfo* actorValue;     // 98
};

// src: reasoned name (vtable slot 28 of AccumulatingValueModifierEffect, RTTI): clamps the magnitude so the
// actor value does not drop below zero, stores it, then applies it to the target actor.
void AccumulatingValueModifierEffect::ApplyAccumulatedValue()
{
    float magnitude = FUN_140c4eb90();
    if (!IsAccumulationDisabled() && target) {
        Actor* actor = FUN_140c6cc60(target);
        if (actor && !(actorValue->GetFlags() & ~2u) &&
            actorValue != FUN_14006b1f0()->GetHealth()) {
            if (!(magnitude > 0.0f)) {
                float result = actor->GetActorValueOwner()->GetActorValue(actorValue) + magnitude;
                if (!(result >= 0.0f)) {
                    magnitude -= result;
                }
            }
        }
    }
    accumulatedValue = magnitude;
    Actor* actor = target ? FUN_140c6cc60(target) : 0;
    ModifyActorValue(actor, FUN_140c4eb90(), 0);
    if (target) {
        FUN_140c6d380(target, actorValue);
    }
}
}   // namespace f4m_140c8acd0

// @f4 0x140c8ade0
namespace f4m_140c8ade0 {
// Starts the effect: runs the virtual at +0xE0 when the virtual at +0xD8 says so.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); virtual slots by their vtable offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual bool unknown0D8();
    virtual void unknown0E0();
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void FUN_140c8ade0();
};

void ValueModifierEffect::FUN_140c8ade0()
{
    if (unknown0D8())
        unknown0E0();
}
}   // namespace f4m_140c8ade0

// @f4 0x140c8ae70
namespace f4m_140c8ae70 {
extern "C" void* FUN_140c6cc60(void* self);
extern "C" float FUN_140c4eb90(void* self);

struct Cls_140c8ae70 {
    void* vtable;
    uint8_t unk08[0x50];
    void* unk58;
};

extern "C" void FUN_140c8ae70(Cls_140c8ae70* self, float scale)
{
    void* rsi;
    if (self->unk58 != nullptr) {
        rsi = FUN_140c6cc60(self->unk58);
    } else {
        rsi = nullptr;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = FUN_140c4eb90(self) * scale;
    void (*fn)(void*, void*, float, int) = reinterpret_cast<void (*)(void*, void*, float, int)>(vtbl[0x108 / 8]);
    fn(self, rsi, v, 0);
}
}   // namespace f4m_140c8ae70

// @f4 0x140c8aee0
namespace f4m_140c8aee0 {
// Updates the effect: when it modifies on update, it does so for the elapsed seconds; then the effect's skill
// use is counted for them.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; virtual slots no allowed source names by their offset.
// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual bool unknown0E8();                // whether the effect modifies its value on update
    virtual void unknown0F0(float seconds);   // modifies the value on update

    void FUN_140c50a00(float seconds);   // counts the effect's skill use
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void FUN_140c8aee0(float seconds);
};

void ValueModifierEffect::FUN_140c8aee0(float seconds)
{
    if (unknown0E8())
        unknown0F0(seconds);
    FUN_140c50a00(seconds);
}
}   // namespace f4m_140c8aee0

// @f4 0x140c8af30
namespace f4m_140c8af30 {
// Whether the effect modifies its value when it finishes: bit 1 of its base effect's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// The effect data after CommonLibF4 TESForms.h, with a bit test of our own.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 000
};

// src: RTTI (EffectSetting); data after CommonLibF4 TESForms.h
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;   // 070
};


// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8); the effect item and target fields are named in our own words
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* FUN_140c4eb80() const;   // the effect's base object

};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool FUN_140c8af30() const;
};

bool ValueModifierEffect::FUN_140c8af30() const
{
    return FUN_140c4eb80()->data.IsFlagSet(1);
}
}   // namespace f4m_140c8af30
