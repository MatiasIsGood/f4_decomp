// src/f4staging/f4blk_140300000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14030d040
namespace f4m_14030d040 {
class NiAVObject;

class NiNodeController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void Detach(NiAVObject* object);
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);

    uint8_t unk08[0x20];
    NiNodeController* controller;
};

struct ActorBase {
    uint8_t unk00[0x100];
    void* race;
};

extern BSFixedString DAT_1458d5018;
extern BSFixedString DAT_1458d5020;
int16_t FUN_14008b350(void* race);
void FUN_14030dc10(NiAVObject** root);
void FUN_141d8e900(NiAVObject* root, void* unused);

struct ModelLoader {
    void FUN_140325560(ActorBase* base, NiAVObject** root);
    void FUN_14030d040(ActorBase* base, NiAVObject** root);

    uint8_t unk00[0x16c];
    uint8_t flags;
};

// Finishes the loaded model and detaches the named sub-node.
void ModelLoader::FUN_14030d040(ActorBase* base, NiAVObject** root) {
    FUN_140325560(base, root);
    if ((flags & 4) && *root) {
        NiAVObject* found = (*root)->GetObjectByName(base && FUN_14008b350(base->race) != 1 ? DAT_1458d5018 : DAT_1458d5020);
        if (found && found != *root) {
            found->controller->Detach(found);
            NiAVObject* object = *root;
            FUN_14030dc10(&object);
        }
        FUN_141d8e900(*root, 0);
    }
}
}   // namespace f4m_14030d040

// @f4 0x14030d0f0
namespace f4m_14030d0f0 {
// FUN_14030d0f0: the pointer at +0x750 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_14030d0f0 {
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
    void*    value;  // 750
};

Inner_14030d0f0* FUN_14006b2a0();

void* FUN_14030d0f0()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_14030d0f0

// @f4 0x14030d110
namespace f4m_14030d110 {
class TESForm {
public:
    char formHeader[0x1a];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectREFR;
class TESAmmo : public TESBoundObject {
public:
    char components[0x160 - sizeof(TESBoundObject)];
    struct AMMO_DATA {
        void* projectile;
        unsigned int health;
    } data;
    static unsigned int GetInventoryAmmoTotal(TESObjectREFR& arRef, TESAmmo* apAmmo);
};
struct AmmoStackVisitor {
    unsigned int& total;
    TESAmmo*& ammo;
    float& healthMult;
};
class BGSInventoryItem;
extern const float DAT_142c48d60;
bool FUN_14030db60(const BGSInventoryItem*, const AmmoStackVisitor&);
class TESObjectREFR : public TESForm {
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject*) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    void ReleaseInstanceData() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};
class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModAmmoHealthMult = 125 };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x14030d110
unsigned int TESAmmo::GetInventoryAmmoTotal(TESObjectREFR& arRef, TESAmmo* apAmmo)
{
    unsigned int uitotalAmmo = 0;
    if (apAmmo) {
        if (apAmmo->data.health > 0) {
            const BGSInventoryItem* item = arRef.GetInventoryItem(apAmmo);
            if (item) {
                Actor* actor = arRef.formType == 0x41 ? static_cast<Actor*>(&arRef) : nullptr;
                BGSObjectInstance ammoInstance(apAmmo, nullptr);
                float fammoHealthMult = DAT_142c48d60;
                if (actor)
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModAmmoHealthMult, actor, &ammoInstance, &fammoHealthMult);
                AmmoStackVisitor visitor = { uitotalAmmo, apAmmo, fammoHealthMult };
                FUN_14030db60(item, visitor);
                ammoInstance.ReleaseInstanceData();
            }
        } else {
            uitotalAmmo = arRef.GetInventoryObjectCount(apAmmo);
        }
    }
    return uitotalAmmo;
}
}   // namespace f4m_14030d110

// @f4 0x14030d220
namespace f4m_14030d220 {
extern "C" {
    extern void* DAT_1458e3258;
    extern void* DAT_1458e32c8;
}

extern "C" bool FUN_14030d220(void* self)
{
    if (self != nullptr)
    {
        if (self == DAT_1458e3258 || self == DAT_1458e32c8)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_14030d220

// @f4 0x14030d250
namespace f4m_14030d250 {
// Saves an ammunition form for a save game: the form's own state, then its value component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the bases and their offsets after CommonLibF4
// TESBoundObjects.h and FormComponents.h.
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    void FUN_140152a00(BGSSaveFormBuffer* buffer);   // TESForm::SaveGame (src: CommonLibF4 TESForms.h, slot 11)

    unsigned char unknown008[0x18];
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();

    unsigned char unknown008[0x38];
};

class TESIcon
{
public:
    virtual ~TESIcon();

    unsigned char unknown008[0x8];
};

class BGSMessageIcon
{
public:
    virtual ~BGSMessageIcon();

    unsigned char unknown008[0x10];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();
    void FUN_140169cc0(BGSSaveFormBuffer* buffer);

    unsigned char unknown008[0x8];
};

// src: RTTI (TESAmmo)
class TESAmmo :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESValueForm
{
public:
    void FUN_14030d250(BGSSaveFormBuffer* buffer);
};

void TESAmmo::FUN_14030d250(BGSSaveFormBuffer* buffer)
{
    TESForm::FUN_140152a00(buffer);
    TESValueForm::FUN_140169cc0(buffer);
}
}   // namespace f4m_14030d250

// @f4 0x14030d290
namespace f4m_14030d290 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xe0.  src: reasoned name
struct Owner {
    char unknown000[0xe0];
    Member member;

    void FUN_14030d290(Arg* arg);
};

void FUN_140152a90(Owner* owner, Arg* arg);
void FUN_140169d20(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_14030d290(Arg* arg)
{
    FUN_140152a90(this, arg);
    FUN_140169d20(&member, arg);
}
}   // namespace f4m_14030d290

// @f4 0x14030d2d0
namespace f4m_14030d2d0 {
extern "C" void FUN_140043ea0(void* self, uint8_t value);

struct Obj_14030d2d0 {
    uint8_t unk000[0x160];
    void* unk160;
};

struct Sub_14030d2d0 {
    uint8_t unk000[0xc0];
    uint32_t unk0c0;
};

struct Arg_14030d2d0 {
    uint8_t unk000[0x100];
    void* unk100;
};

extern "C" void FUN_14030d2d0(Obj_14030d2d0* self, Arg_14030d2d0* arg)
{
    void* p = self->unk160;
    if (p != nullptr) {
        uint32_t ecx = reinterpret_cast<Sub_14030d2d0*>(p)->unk0c0;
        uint32_t eax = ecx & 0x7f0000;
        if (eax == 0x400000) {
            ecx >>= 6;
            uint8_t cl = static_cast<uint8_t>(ecx);
            if ((cl & 1) != 0) {
                FUN_140043ea0(arg->unk100, 0x98);
            }
        }
    }
}
}   // namespace f4m_14030d2d0

// @f4 0x14030d320
namespace f4m_14030d320 {
class TESAmmo;

unsigned int FUN_14030d320(const TESAmmo*)
{
    return 0x28u;
}
}   // namespace f4m_14030d320

// @f4 0x14030d330
namespace f4m_14030d330 {
float FUN_140663e00(uint16_t value); // a 16-bit value as a float

// Reasoned: the float at 0x170 rounded through a 16-bit integer.
struct FUN_14030d330_Object
{
    float FUN_14030d330() const;

    uint8_t unk000[0x170];
    float   value; // 0x170
};

float FUN_14030d330_Object::FUN_14030d330() const
{
    return FUN_140663e00((uint16_t)value);
}
}   // namespace f4m_14030d330

// @f4 0x14030d350
namespace f4m_14030d350 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x180];
    Base m_base;
};

void FUN_14030d350(Obj* self) { self->m_base.target(); }
}   // namespace f4m_14030d350

// @f4 0x14030d370
namespace f4m_14030d370 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_14030d370(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_14030d370

// @f4 0x14030d390
namespace f4m_14030d390 {
extern const float DAT_142c48d60;  // 1.0f

class ExtraDataList {
public:
    float GetHealthPerc() const;
};

// Reasoned layout: only the member this lambda reads (the object's base value).
class TESBoundObject {
public:
    char pad000[0x168];
    unsigned int uiValue;  // 168
};

// src: PC_PDB_2019 (class name).  Reasoned layout: one stack of an inventory item.
struct InventoryStack {
    char pad00[0x18];
    ExtraDataList* pExtra;  // 18
    unsigned int uiCount;   // 20
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The closure: adds each stack's value, scaled by its health and a multiplier, to a running total.
struct lambda_6d0ff64618133919ea31a0498591426b {
    unsigned int& uiTotal;
    TESBoundObject*& pObject;
    float& fMult;

    BSContainer::ForEachResult operator()(const InventoryStack& arStack) const;
};

// src: PC_PDB_2019 0x14030d390
BSContainer::ForEachResult lambda_6d0ff64618133919ea31a0498591426b::operator()(const InventoryStack& arStack) const
{
    ExtraDataList* pExtra = arStack.pExtra;
    float fHealth = pExtra->GetHealthPerc();
    if (!(fHealth >= 0.0f))
        fHealth = DAT_142c48d60;
    unsigned int uiValue = pObject->uiValue;
    uiTotal += (unsigned int)(((float)uiValue) * (arStack.uiCount * fHealth) * fMult);
    return BSContainer::kContinue;
}
}   // namespace f4m_14030d390

// @f4 0x14030d420
namespace f4m_14030d420 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030d420(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030d420

// @f4 0x14030d4a0
namespace f4m_14030d4a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14030d4a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14030d4a0

// @f4 0x14030d530
namespace f4m_14030d530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030d530(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14030d530

// @f4 0x14030d580
namespace f4m_14030d580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14030d580(ManagedObject* const& object)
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
}   // namespace f4m_14030d580

// @f4 0x14030d600
namespace f4m_14030d600 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14030d600(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14030d600

// @f4 0x14030d620
namespace f4m_14030d620 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14030d620(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14030d620

// @f4 0x14030d680
namespace f4m_14030d680 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14030d680Allocator {
    void FUN_141b114b0() throw();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14030d680Functor {
    const void* const* vtable;
    Unknown14030d680Allocator* allocator;
};

void FUN_141b10fc0(BSTArrayBase* base) throw();

// A position in an array.
template <class T>
class Unknown14030d680Iterator {
public:
    explicit Unknown14030d680Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14030d680Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14030d680Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray.
template <class T>
class Unknown14030d680Array {
public:
    ~Unknown14030d680Array()
    {
        if (allocator.data) {
            allocator.FUN_141b114b0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.data); }

    Unknown14030d680Iterator<T> begin() const
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14030d680Iterator<T>(first);
    }
    Unknown14030d680Iterator<T> end() const
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14030d680Iterator<T>(last);
    }

    uint32_t AddUninitialized()
    {
        Unknown14030d680Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        return index;
    }

    void Push(const T& item)
    {
        T value = item;
        uint32_t index = AddUninitialized();
        new (&Data()[index]) T(value);
    }

    Unknown14030d680Allocator allocator;
    BSTArrayBase base;
};

typedef Unknown14030d680Array<uint32_t> Unknown14030d680ValueArray;

void FUN_14029f6b0(Unknown14030d680ValueArray* array, const Unknown14030d680ValueArray* other) throw();

// A key and the values gathered for it.
struct Unknown14030d680Entry {
    Unknown14030d680Entry(const Unknown14030d680Entry& other) : key(other.key)
    {
        FUN_14029f6b0(&values, &other.values);
    }

    void* key;
    Unknown14030d680ValueArray values;
};

class Unknown14030d680EntryArray;

void FUN_14030e620(Unknown14030d680EntryArray* array, uint32_t index, uint32_t count);

// The entries, one per key.
class Unknown14030d680EntryArray : public Unknown14030d680Array<Unknown14030d680Entry> {
};

// The event: a key and a value.
struct Unknown14030d680Event {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* key;
    uint32_t value;
};

// Gathers the values of the events by key.
class Unknown14030d680 {
public:
    uint32_t FUN_14030d680(const Unknown14030d680Event* event);

    Unknown14030d680EntryArray* entries;
};

// Adds the event's value to the values of its key, adding an entry for a new key.
uint32_t Unknown14030d680::FUN_14030d680(const Unknown14030d680Event* event)
{
    void* key = event->key;
    if (key) {
        uint32_t index = 0xffffffff;
        uint32_t i = 0;
        for (Unknown14030d680Entry entry : *entries) {
            if (entry.key == key) {
                index = i;
                break;
            }
            ++i;
        }
        if (index == 0xffffffff) {
            Unknown14030d680EntryArray* array = entries;
            index = array->AddUninitialized();
            if (index != 0xffffffff) {
                FUN_14030e620(array, index, 1);
            }
            entries->Data()[index].key = key;
        }
        Unknown14030d680Entry& entry = entries->Data()[index];
        entry.values.Push(event->value);
    }
    return 0;
}
}   // namespace f4m_14030d680

// @f4 0x14030d870
namespace f4m_14030d870 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual __int64 s40(__int64);
    ~vc0() throw() {}
};

int FUN_14030da10(__int64, __int64);
int FUN_14030de30(__int64, __int64);

static __forceinline void Help_1(__int64& v1009, __int64& a0, __int64& v1010, __int64& a1)
{
    v1009 = ((__int64)(a0));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
}

int FUN_14030d870(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1011;
    __int64 v1010;
    unsigned int v1113;
    struct { __int64 q[3]; } lframe;
    __int64 v1009;
    
    
    __int64 v1012;
    __int64 v1013;
    __int64 v1018;
    __declspec(align(8)) __int64 v_lh2;
    
    __int64 v1028;
    __declspec(align(8)) int v_lh1;
    __int64 v1029;
    __int64 v1030;
    
    unsigned int v1032;
    
    __int64 v1034;
    __int64 v1035;
    
    __int64 v1041;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1056;
    __int64 v1065;
    __int64 v1066;
    
    __int64 v1080;
    unsigned int v1081;
    unsigned int v1082;
    __int64 v1083;
    __int64 v1084;
    
    
    int v1091;
    int v1106;
    unsigned int v1109;
    
    {
        __int64& v1009_in1 = v1009;
        __int64& a0_in1 = a0;
        __int64& v1010_in1 = v1010;
        __int64& a1_in1 = a1;
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a1_in1))));
        v1009_in1 = ((__int64)(a0_in1));
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a1_in1))));
    }
    v1011 = (__int64)((__int64)(a1));
    v1012 = (__int64)(*(__int64*)((char*)(v1010)));
    v1013 = (__int64)((__int64)(a1) + (__int64)8);
    v1018 = (__int64)((vc0*)(v1010))->s40((__int64)(v1013));
    v_lh2 = (__int64)(v1018);
    __int64 v1071;
    __int64 v1036;
    
    __int64 v1027;
    __int64 v1033;
    if (v1018 != (__int64)0) {
        __int64 v1086;
        __int64 v1031;
        __int64 v1085;
        v1027 = (__int64)(*(__int64*)((char*)(v1009)));
        *(unsigned char*)((char*)(v1027)) = (bool)((unsigned char)1);
        v1028 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v_lh1 = (unsigned int)((int)0);
        v1029 = (__int64)(v1028 + (__int64)8);
        if (v1028 != v1029) {
            do {
                v1030 = (__int64)(*(__int64*)((char*)(v1028)));
                v1031 = (__int64)((__int64)&v_lh1);
                v1032 = (unsigned int)((unsigned int)0);
                *(__int64*)((char*)((__int64)&lframe) + 8u) = (__int64)(v1031);
                v1033 = (__int64)((__int64)&v_lh2);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1033);
                if (v1030 != (__int64)0) {
                    v1034 = (__int64)(*(__int64*)((char*)(v1030) + 256));
                    if (v1034 != (__int64)0) {
                        v1035 = (__int64)(*(__int64*)((char*)(v1034)));
                        v1036 = (__int64)(v1034);
                        v1041 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1035) + 200)))((__int64)(v1036));
                        if (v1041 != (__int64)0) {
                            v1051 = (__int64)(v1034);
                            v1050 = (__int64)((__int64)&lframe);
                            v1056 = (int)FUN_14030da10((__int64)(v1050), (__int64)(v1051));
                            v1032 = (unsigned int)(v1056);
                            if (v1056 == (unsigned int)2) goto L14030d989;
                        }
                    }
                    v1065 = (__int64)(*(__int64*)((char*)(v1030)));
                    v1066 = (__int64)(v1030);
                    v1071 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1065) + 32)))((__int64)(v1066));
                    v1080 = (__int64)(v1071);
                    if (v1071 != (__int64)0) {
                        v1081 = (int)(*(unsigned short*)((char*)(v1071) + 306));
                        v1082 = (unsigned int)((unsigned int)0);
                        if (v1081 != (unsigned int)0) {
                            v1083 = (unsigned int)((unsigned int)0);
                            L14030d962:;
                            if (v1032 != (unsigned int)1) {
                                v1084 = (*(__int64*)((char*)(v1080) + 296));
                                v1086 = (__int64)(*(__int64*)((char*)(v1083) + v1084));
                                v1085 = (__int64)((__int64)&lframe);
                                v1086 = (__int64)(*(__int64*)((char*)(v1083) + v1084));
                                v1091 = (int)FUN_14030de30((__int64)(v1086), (__int64)(v1085));
                                v1032 = (unsigned int)(v1091);
                                v1082 = (unsigned int)(v1082 + (int)1);
                                v1083 = (__int64)(v1083 + (__int64)8);
                                
                                if (v1082 < v1081) goto L14030d962;
                            }
                        }
                    }
                }
                L14030d989:;
                v1028 = (__int64)(v1028 + (__int64)8);
            } while (v1028 != v1029);
            v1106 = (unsigned int)((int)1);
            { ret_p2 = (int)((int)(v1106)); goto exit_p2; }
        }
        v1109 = (unsigned int)((int)1);
        ret_p2 = (int)((int)(v1109)); goto exit_p2;
    }
    v1113 = (int)((int)1);
    ret_p2 = (int)((int)(v1113));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_14030d870

// @f4 0x14030da10
namespace f4m_14030da10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x100];
    Object8* m100;
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(void*);
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_141d7eff0(void*, int, void*);

int FUN_14030da10(Object* apArg1, Object3* apArg2)
{
    if ((void*)apArg2->m20 == (void*)apArg1->m0->m0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
        if (result2 != 0)
        {
            result2 = FUN_141d7eff0(result2, apArg1->m8->m0, apArg1->m10->m0);
        }
        Object6* value10 = apArg2->m10;
        if ((void*)apArg2->m10->m100 != (void*)result2)
        {
            Object6* value7 = apArg2->m10;
            Object8* value8 = apArg2->m10->m100;
            if (result2 != 0)
            {
                void* value5 = apArg2->m10;
                void* value6 = apArg2->m10->m100;
                _InterlockedIncrement((long*)((uint8_t*)result2 + 8));
                value7 = (Object6*)value5;
                value8 = (Object8*)value6;
            }
            value7->m100 = (Object8*)result2;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)((uint8_t*)value8 + 8));
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
            value10 = value7;
        }
        if (value10->m100 != 0 && (void*)value10->m100->m10 != (void*)value10)
        {
            value10->m100->vf40(value10);
        }
        ++apArg1->m8->m0;
    }
    return 0;
}
}   // namespace f4m_14030da10

// @f4 0x14030dae0
namespace f4m_14030dae0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_14030d870(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_14030dae0(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_14030dae0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_14030d870(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14030dae0

// @f4 0x14030db60
namespace f4m_14030db60 {
// BGSInventoryItem::ForEachStack<<lambda_6d0ff64618133919ea31a0498591426b> >
// addr: 0x14030db60
// src: public symbol name, PC_PDB_2019 0x14030db60
namespace BSContainer { enum ForEachResult_14030db60 { kStop = 0, kContinue = 1 }; }



class ExtraBase_14030db60
{
public:
    char pad[1];
};

class ExtraDataList : public ExtraBase_14030db60
{
public:
    float GetHealthPerc() const;
};

class TESBoundObject_14030db60
{
public:
    char pad[0x168];
    unsigned int uiValue; // +0x168
};


class BGSInventoryItem_14030db60
{
public:
    class Stack_14030db60
    {
    public:
        char pad[0x10];
        Stack_14030db60* pNextStack;       // +0x10
        ExtraDataList* pExtra;   // +0x18
        unsigned int uiCount;    // +0x20
    };

    // lambda: [&uiTotal, &pObject, &fMult](const Stack_14030db60& arStack)
    struct Lambda_14030db60
    {
        unsigned int& uiTotal;
        TESBoundObject_14030db60*& pObject;
        float& fMult;
        BSContainer::ForEachResult_14030db60 operator()(const Stack_14030db60& arStack) const
        {
            float fHealth = arStack.pExtra->GetHealthPerc();
            if (!(fHealth >= 0.0f))
                fHealth = 1.0f;
            uiTotal += (unsigned int)((float)arStack.uiCount * fHealth * (float)pObject->uiValue * fMult);
            return BSContainer::kContinue;
        }
    };

    void* pObject;
    Stack_14030db60* pStackData;           // +0x08

    BSContainer::ForEachResult_14030db60 FUN_14030db60(const Lambda_14030db60& arFunctor) const;
};

BSContainer::ForEachResult_14030db60 BGSInventoryItem_14030db60::FUN_14030db60(const Lambda_14030db60& arFunctor) const
{
    BSContainer::ForEachResult_14030db60 result = BSContainer::kContinue;
    const Stack_14030db60* s = pStackData;
    do
    {
        if (!s)
            break;
        BSContainer::ForEachResult_14030db60 res = arFunctor(*s);
        result = res;
        s = s->pNextStack;
    } while (result == BSContainer::kContinue);
    return result;
}
}   // namespace f4m_14030db60

// @f4 0x14030dd50
namespace f4m_14030dd50 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14030d680(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14030dd50(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14030d680(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14030dd50(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14030dd50

// @f4 0x14030de30
namespace f4m_14030de30 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14030da10(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14030de30(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14030da10(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14030de30(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14030de30

// @f4 0x14030df10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030df10 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14030df10(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace f4m_14030df10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030df80
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14030df80 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14030df80(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace f4m_14030df80
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
