// src/f4staging/f4blk_140c00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c06150
namespace f4m_140c06150 {
struct PipboyDataManager;
struct Object2;

struct PipboyDataManager
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x97];
    unsigned char ma0;
    uint8_t pada1[0x137];
    void* m1d8;
    unsigned char m1e0;
    uint8_t pad1e1[0x57];
    unsigned char m238;
    uint8_t pad239[0x37];
    void* m270;
    uint8_t pad278[0x8];
    unsigned char m280;
    uint8_t pad281[0xd7];
    unsigned char m358;
    uint8_t pad359[0x197];
    void* m4f0;
    unsigned char m4f8;
    uint8_t pad4f9[0x57];
    unsigned char m550;
    uint8_t pad551[0x37];
    void* m588;
    void* m590;
    uint8_t pad598[0x18];
    unsigned char m5b0;
    uint8_t pad5b1[0x27];
    unsigned char m5d8;
    uint8_t pad5d9[0x13f];
    void* m718;
    unsigned char m720;
    uint8_t pad721[0x57];
    unsigned char m778;
    uint8_t pad779[0x37];
    void* m7b0;
    uint8_t pad7b8[0x10];
    unsigned char m7c8;
    uint8_t pad7c9[0x27];
    unsigned char m7f0;
    uint8_t pad7f1[0x237];
    void* ma28;
    unsigned char ma30;
    uint8_t pada31[0x57];
    unsigned char ma88;
    uint8_t pada89[0x37];
    void* mac0;
    void* mac8;
    uint8_t padad0[0x8];
    unsigned char mad8;
    uint8_t padad9[0x107];
    unsigned char mbe0;
    uint8_t padbe1[0x12f];
    unsigned char md10;
    uint8_t padd11[0x7];
    unsigned char md18;
};

struct Object2
{
    void* m0;
};

extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a1a0[];
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_142d2a2c0[];
extern unsigned char DAT_142d2a2d8[];
extern unsigned char DAT_142d2a3b0[];
extern unsigned char DAT_142d2a3c8[];
extern void* DAT_1458d0af0;
extern void* DAT_142c17318;
void FUN_140c050c0(void*);
void FUN_140c05420(void*);
void FUN_140c07dc0(void*);
void FUN_140c08030(void*);
void FUN_140c086f0(void*);
void FUN_140c08860(void*);
void FUN_140c089c0(void*);
void FUN_140c08a80(void*);
void FUN_140c08c40(void*);
void FUN_140c08ce0(void*);
void FUN_140c08d60(void*);
void FUN_140c31350(void*);
void FUN_140c46ab0(void*);

void FUN_140c06150(PipboyDataManager* apThis)
{
    Object2* cur;
    __int64 cur2 = 0xa;
    cur = (Object2*)&apThis->md10;
    do
    {
        FUN_140c050c0(cur->m0);
        cur = (Object2*)((uint8_t*)cur - 8);
        --cur2;
    } while (cur2 >= 0);
    FUN_140c46ab0(&apThis->md18);
    FUN_140c08ce0(&apThis->mbe0);
    FUN_140c08a80(&apThis->mad8);
    (&apThis->mac8)[0] = DAT_142d2a3c8;
    void* vftable = DAT_142d2a038;
    (&apThis->mac0)[0] = DAT_142d2a3b0;
    (&apThis->ma28)[0] = vftable;
    ((void (__stdcall *)(void*))DAT_142c17318)(&apThis->ma88);
    FUN_140c05420(&apThis->ma30);
    FUN_140c08860(&apThis->m7f0);
    FUN_140c08030(&apThis->m7c8);
    (&apThis->m7b0)[0] = DAT_142d2a260;
    (&apThis->m718)[0] = vftable;
    ((void (__stdcall *)(void*))DAT_142c17318)(&apThis->m778);
    FUN_140c05420(&apThis->m720);
    FUN_140c08d60(&apThis->m5d8);
    FUN_140c07dc0(&apThis->m5b0);
    (&apThis->m590)[0] = DAT_142d2a2c0;
    (&apThis->m588)[0] = DAT_142d2a2d8;
    (&apThis->m4f0)[0] = vftable;
    ((void (__stdcall *)(void*))DAT_142c17318)(&apThis->m550);
    FUN_140c05420(&apThis->m4f8);
    FUN_140c086f0(&apThis->m358);
    FUN_140c089c0(&apThis->m280);
    (&apThis->m270)[0] = DAT_142d2a1a0;
    (&apThis->m1d8)[0] = vftable;
    ((void (__stdcall *)(void*))DAT_142c17318)(&apThis->m238);
    FUN_140c05420(&apThis->m1e0);
    FUN_140c08c40(&apThis->ma0);
    FUN_140c31350(&apThis->m8);
    DAT_1458d0af0 = 0;
}
}   // namespace f4m_140c06150

// @f4 0x140c06300
namespace f4m_140c06300 {
struct Sub8;

// The virtual table of the sub-object at +8.  src: reasoned name
struct Sub8Vtbl
{
    void* m_pad0;               // +0x00
    void (*m_pfn8)(Sub8* self); // +0x08
};

// The sub-object at +8: a pod with a virtual table.  src: reasoned name
struct Sub8
{
    void** m_pVtbl;             // +0x00
};

// The object that owns the eleven per-slot things.  src: reasoned name
struct BigObject
{
    uint8_t m_unknown000[8];
    Sub8 m_sub8;                                // +0x008
    uint8_t m_unknown010[0xbe0 - 0x10];         // +0x010
    uint8_t m_subBe0[0xcc0 - 0xbe0];            // +0xbe0
    void* m_apSlots[11];                        // +0xcc0
    uint8_t m_subD18[8];                        // +0xd18
};

extern "C" void* DAT_1458d0898;

extern "C" void FUN_140c05110(void* slot);
extern "C" void FUN_140c05150(void* slot);
extern "C" void FUN_140c05130(void* slot);
extern "C" void FUN_142043b70(void* manager);
extern "C" void FUN_142043cc0(void* manager);
extern "C" void FUN_140c452b0(void* object);
extern "C" void FUN_140c46c30(void* object);

// Tears down the eleven slots and the owned subsystems.  src: reasoned name
void FUN_140c06300(BigObject* self)
{
    for (int i = 0; i < 11; ++i)
        FUN_140c05110(self->m_apSlots[i]);

    FUN_142043b70(DAT_1458d0898);
    FUN_140c452b0(self->m_subBe0);
    FUN_140c46c30(self->m_subD18);

    for (int i = 0; i < 11; ++i)
        FUN_140c05150(self->m_apSlots[i]);

    ((Sub8Vtbl*)self->m_sub8.m_pVtbl)->m_pfn8(&self->m_sub8);

    FUN_142043cc0(DAT_1458d0898);

    for (int i = 0; i < 11; ++i)
        FUN_140c05130(self->m_apSlots[i]);
}
}   // namespace f4m_140c06300

// @f4 0x140c063e0
namespace f4m_140c063e0 {
extern "C" void FUN_140c050c0(void* self);

extern "C" void FUN_140c063e0(void* self)
{
    int64_t count = 0xA;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xD10;
    do {
        FUN_140c050c0(*reinterpret_cast<void**>(p));
        p -= 8;
    } while (--count >= 0);
}
}   // namespace f4m_140c063e0

// @f4 0x140c06420
namespace f4m_140c06420 {
struct Vtbl_140c06420 {
    void* unk00;
    void (*func08)(void* self, uint8_t flag);
};

struct Obj_140c06420 {
    Vtbl_140c06420* vtable;
};

extern "C" void FUN_140c06420(void* self, uint8_t flag)
{
    Obj_140c06420** arr = reinterpret_cast<Obj_140c06420**>(reinterpret_cast<uint8_t*>(self) + 0xCC0);
    for (uint32_t i = 0; i < 0xB; ++i) {
        Obj_140c06420* obj = arr[i];
        obj->vtable->func08(obj, flag);
    }
}
}   // namespace f4m_140c06420

// @f4 0x140c06470
namespace f4m_140c06470 {
struct Object;

struct Object
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
};

void FUN_140c45490(void*);

void FUN_140c06470(Object* apArg1)
{
    FUN_140c45490(&apArg1->mbe0);
}
}   // namespace f4m_140c06470

// @f4 0x140c06490
namespace f4m_140c06490 {
struct Object;

struct Object
{
    uint8_t pad0[0xbe0];
    unsigned char mbe0; // +0xbe0
};

void FUN_140c45530(void*);

void FUN_140c06490(Object* apArg1)
{
    FUN_140c45530(&apArg1->mbe0);
}
}   // namespace f4m_140c06490

// @f4 0x140c064b0
namespace f4m_140c064b0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Object
{
    uint8_t unknown000[0xcc0];
    Entry* unknowncc0[0xb];
};

void FUN_140c0a2b0(uint8_t* field);

void FUN_140c064b0(Object* object, uint64_t context, int index)
{
    if (index < 0xb)
        FUN_140c0a2b0(&object->unknowncc0[index]->unknown008);
}
}   // namespace f4m_140c064b0

// @f4 0x140c064e0
namespace f4m_140c064e0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

struct Object
{
    uint8_t unknown000[0xcc0];
    Entry* unknowncc0[0xb];
};

void FUN_140c0a460(uint8_t* field);

void FUN_140c064e0(Object* object, uint64_t context, int index)
{
    if (index < 0xb)
        FUN_140c0a460(&object->unknowncc0[index]->unknown008);
}
}   // namespace f4m_140c064e0

// @f4 0x140c06510
namespace f4m_140c06510 {
// Holds all eleven locks of the object while the second interface processes the request, then releases them.

struct Lock140c06510
{
	void FUN_140c05110();
	void FUN_140c05130();

	uint64_t unk00;  // 00
};

class PrimaryBase140c06510
{
public:
	virtual void Unk00();
};

class SecondaryBase140c06510
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Process(void* a_request, bool a_flag);
};

class LockedProcessor140c06510 : public PrimaryBase140c06510, public SecondaryBase140c06510
{
public:
	void FUN_140c06510(void* a_request, bool a_flag);

	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	uint64_t unkC78;  // C78
	uint64_t unkC80;  // C80
	uint64_t unkC88;  // C88
	uint64_t unkC90;  // C90
	uint64_t unkC98;  // C98
	uint64_t unkCA0;  // CA0
	uint64_t unkCA8;  // CA8
	uint64_t unkCB0;  // CB0
	uint64_t unkCB8;  // CB8
	Lock140c06510* locks[11];  // CC0
};

void LockedProcessor140c06510::FUN_140c06510(void* a_request, bool a_flag)
{
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->FUN_140c05110();
	Process(a_request, a_flag);
	for (int32_t i = 0; i < 11; ++i)
		locks[i]->FUN_140c05130();
}
}   // namespace f4m_140c06510

// @f4 0x140c065b0
namespace f4m_140c065b0 {
extern "C" void FUN_140c05110(void* ptr);

extern "C" void FUN_140c065b0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        FUN_140c05110(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c065b0

// @f4 0x140c065f0
namespace f4m_140c065f0 {
extern "C" void FUN_140c05130(void* ptr);

extern "C" void FUN_140c065f0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        FUN_140c05130(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c065f0

// @f4 0x140c06730
namespace f4m_140c06730 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c06730(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c06730

// @f4 0x140c067b0
namespace f4m_140c067b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c067b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c067b0

// @f4 0x140c06840
namespace f4m_140c06840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c06840(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c06840

// @f4 0x140c06860
namespace f4m_140c06860 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c06860(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c06860

// @f4 0x140c068b0
namespace f4m_140c068b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c068b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c068b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c068b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c068b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c068b0(void* context, Entry140c068b0** item)
{
    EntryManager140c068b0* manager = DAT_1438ccfd0;
    Entry140c068b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c068b0

// @f4 0x140c06900
namespace f4m_140c06900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c06900(ManagedObject* const& object)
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
}   // namespace f4m_140c06900

// @f4 0x140c06960
namespace f4m_140c06960 {
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint8_t a3, uint8_t a4);
extern "C" void FUN_141b0f450(void* a1, void* a2);
extern "C" void* FUN_140c04160(void* self, void* a2);
extern "C" void FUN_140c31a60(void* self, void* a2, void* a3);
extern "C" void* DAT_1438cc980;
extern "C" int DAT_1438cce00;

extern "C" void* FUN_140c06960(void* self, void* a2)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, 0);
    void* obj;
    if (mem != nullptr) {
        obj = FUN_140c04160(mem, self);
    } else {
        obj = nullptr;
    }
    FUN_140c31a60(self, a2, obj);
    return obj;
}
}   // namespace f4m_140c06960

// @f4 0x140c069e0
namespace f4m_140c069e0 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140c312d0(unsigned __int64, unsigned __int64);
void FUN_140c31a60(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_140c069e0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x98, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = FUN_140c312d0(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c31a60(auiArg0, auiArg1, v0);
	return v0;
}
}   // namespace f4m_140c069e0

// @f4 0x140c06a60
namespace f4m_140c06a60 {
extern "C" void FUN_140c05150(void* ptr);

extern "C" void FUN_140c06a60(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0xCC0;
    uint64_t count = 0xB;
    do {
        FUN_140c05150(*reinterpret_cast<void**>(p));
        p += 8;
    } while (--count);
}
}   // namespace f4m_140c06a60

// @f4 0x140c06aa0
namespace f4m_140c06aa0 {
void FUN_140c05110(void* entry);

// src: reasoned
struct Owner_140c06aa0
{
    void FUN_140c06aa0();

    uint8_t unk000[0xCC0];
    void*   entries[11]; // 0xCC0
};

// Runs the entry update on each of the eleven entries.
void Owner_140c06aa0::FUN_140c06aa0()
{
    void** entry = entries;
    size_t count = 11;
    do
    {
        FUN_140c05110(*entry);
        ++entry;
    } while (--count);
}
}   // namespace f4m_140c06aa0

// @f4 0x140c06ae0
namespace f4m_140c06ae0 {
extern "C" void FUN_140c05130(void* object);

// The owner keeps eleven object slots starting at +0xcc0.
// src: reasoned name
struct SlotOwner {
    char pad0[0xcc0];
    void* slots[0xb];  // +0xcc0
};

// Destroys every object slot.
// src: reasoned name
void DestroySlots(SlotOwner* self)
{
    void** slot = self->slots;
    uint64_t remaining = 0xb;
    do {
        FUN_140c05130(*slot);
        ++slot;
    } while (--remaining);
}
}   // namespace f4m_140c06ae0

// @f4 0x140c06b20
namespace f4m_140c06b20 {
struct Sub_140c06b20 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_140c06b20(void* self, void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    Sub_140c06b20** arr = reinterpret_cast<Sub_140c06b20**>(p + 0xCC0);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    uint64_t count = 0xB;
    do {
        Sub_140c06b20* obj = *arr;
        uint8_t* sp = *reinterpret_cast<uint8_t**>(s);
        void** vt = *reinterpret_cast<void***>(obj);
        uint8_t value = *sp;
        typedef void (*Fn)(Sub_140c06b20*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vt[1]);
        fn(obj, value);
        ++arr;
    } while (--count);
}
}   // namespace f4m_140c06b20

// @f4 0x140c06b70
namespace f4m_140c06b70 {
// src: PDB 1.10.155
struct PipboyDataGroup;

// src: PDB 1.10.155 - PipboyDataGroup::Clear
void FUN_140c050c0(PipboyDataGroup* apGroup);

// src: PDB 1.10.155 - PipboyDataManager (DataGroups follows the data blocks)
struct PipboyDataManager
{
	unsigned char pad_0000[0xcc0];
	PipboyDataGroup* DataGroups[11];
};

// PipboyDataManager::ForEachDataGroupReverse<lambda>  // src: PDB 1.10.155
void FUN_140c06b70(PipboyDataManager* apManager)
{
	for (int i = 10; i >= 0; --i)
	{
		FUN_140c050c0(apManager->DataGroups[i]);
	}
}
}   // namespace f4m_140c06b70

// @f4 0x140c06bb0
namespace f4m_140c06bb0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c06bb0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c06bb0

// @f4 0x140c06c70
namespace f4m_140c06c70 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c06c70(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c06c70

// @f4 0x140c06d30
namespace f4m_140c06d30 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c06d30(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c06d30

// @f4 0x140c06df0
namespace f4m_140c06df0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c06df0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c06df0

// @f4 0x140c06eb0
namespace f4m_140c06eb0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c06eb0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c06eb0

// @f4 0x140c06f70
namespace f4m_140c06f70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140c06f70(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 16);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140c06f70
