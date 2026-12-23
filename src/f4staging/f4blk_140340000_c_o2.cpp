// src/f4staging/f4blk_140340000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x14034c0b0
namespace f4m_14034c0b0 {
// src: target RTTI descriptors identify TESForm, TESObjectWEAP and BGSMod::Attachment::Mod.
class TESForm {public:virtual ~TESForm();unsigned f8,fc,flags,f14;void* FUN_140153690(int);void FUN_140152bc0();void FUN_140153d70(bool);bool IsDeleted()const{return (flags>>3)&1;}};
namespace BGSMod{namespace Attachment{class Mod:public TESForm{};}}
void FUN_1401549f0(unsigned&,void*);TESForm* FUN_140152c90(unsigned);extern bool DAT_1436e5750;
struct Part {void* p;void FUN_1401558d0(TESForm*);void FUN_14034a410(TESForm*);void FUN_140052d30();void FUN_140052d00();};
struct Extra {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void Resolve(TESForm*);};
class TESObjectWEAP:public TESForm {public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;Part p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;Part p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;void* p1d0;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;void* p238;void* p240;Part p248;Part p250;void* p258;void* p260;void* p268;void* p270;void* p278;void* p280;void* p288;void* p290;void* p298;void* p2a0;unsigned flags2a8,f2ac;void* p2b0;void* p2b8;void* p2c0;void* p2c8;Extra* extra;TESObjectWEAP* parent;BGSMod::Attachment::Mod* mod;bool HasFlag19()const{return (flags2a8>>19)&1;}void FUN_14034c3d0();void FUN_14034c0b0();};
void TESObjectWEAP::FUN_14034c0b0(){if(IsDeleted())return;
 p248.FUN_1401558d0(this);p250.FUN_1401558d0(this);
 unsigned id=0;
 if(mod){id=(unsigned)(size_t)mod;if(id){FUN_1401549f0(id,FUN_140153690(-1));mod=dynamic_cast<BGSMod::Attachment::Mod*>(FUN_140152c90(id));}}
 if(parent){id=(unsigned)(size_t)parent;if(id){FUN_1401549f0(id,FUN_140153690(-1));parent=dynamic_cast<TESObjectWEAP*>(FUN_140152c90(id));}}
 if(parent){if(!parent->IsDeleted())parent->FUN_140152bc0();FUN_14034c3d0();}
 else{if(extra)extra->Resolve(this);p198.FUN_14034a410(this);if(DAT_1436e5750)flags2a8|=2;}
 p208=pf8;
 if(HasFlag19()){p78.FUN_140052d30();p78.FUN_140052d00();}
 FUN_140153d70(true);
}
}   // namespace f4m_14034c0b0

// @f4 0x14034c250
namespace f4m_14034c250 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// The member at 0x08 of the extra data; the class is not identified yet.
class Unknown141b42170 {
public:
    int FUN_141b42170();

    void* unk00;
};

// Extra data the object owns at 0x2d0 (0x40 bytes); the class is not identified yet.
class Unknown14034c250Extra {
public:
    virtual ~Unknown14034c250Extra();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(Unknown14034c250Extra* source);

    Unknown141b42170 unk08;
};

Unknown14034c250Extra* FUN_140052c50(void* memory);

// The member at 0x198; the class is not identified yet.
class Unknown140348550 {
public:
    void FUN_140348550(Unknown140348550* source);

    void* unk00;
};

// The object being copied; the class is not identified yet.
class Unknown14034c250 {
public:
    bool IsFlag3Set() const { return (unk10 >> 3) & 1; }
    bool IsFlag14Set() const { return (unk10 >> 14) & 1; }

    int FUN_14034d280();
    void FUN_14034d310(int value);
    void FUN_14034c250(Unknown14034c250* source);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    Unknown140348550 unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    void* unk220;
    void* unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    Unknown14034c250Extra* unk2d0;
    void* unk2d8;
    void* unk2e0;
};

// Copies the value at 0x2e0, keeps the extra data at 0x2d0 in step with the source's (creating it when bit 14 is
// set or the source has entries, deleting it otherwise), clears 0x220/0x228 unless bit 3 is set, then copies the
// member at 0x198.
void Unknown14034c250::FUN_14034c250(Unknown14034c250* source)
{
    unk2e0 = source->unk2e0;
    if (IsFlag14Set() || (source->unk2d0 && source->unk2d0->unk08.FUN_141b42170() != 0)) {
        if (!unk2d0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = DAT_1438cc980.Allocate(0x40, 0, false);
            unk2d0 = memory ? FUN_140052c50(memory) : nullptr;
        }
    } else if (!IsFlag14Set() && unk2d0 && !(source->unk2d0 && source->unk2d0->unk08.FUN_141b42170() != 0)) {
        delete unk2d0;
        unk2d0 = nullptr;
    }
    if (unk2d0 && (source->unk2d0 && source->unk2d0->unk08.FUN_141b42170() != 0)) {
        unk2d0->Unk30(source->unk2d0);
    }
    if (!IsFlag3Set()) {
        unk220 = nullptr;
        unk228 = nullptr;
    }
    unk198.FUN_140348550(&source->unk198);
    FUN_14034d310(source->FUN_14034d280());
}
}   // namespace f4m_14034c250

// @f4 0x14034c3d0
#pragma push_macro("OFS")
#pragma push_macro("SUB")
namespace f4m_14034c3d0 {
// src: PC_PDB_2019 0x14034c3d0
class BaseFormComponent;
class BGSModelMaterialSwap { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESTexture { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSDestructibleObjectForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSMessageIcon { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSPickupPutdownSounds { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSBlockBashData { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSKeywordForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESDescription { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSInstanceNamingRulesForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESObjectWEAP {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void* vGetDesc();
    void CopyFromTemplate();
    void CopyHelper(TESObjectWEAP* apTemplate);
    char pad[0x2d8 - 8];
    TESObjectWEAP* pTemplate;
};

typedef void (*SlotFn)(void*, void*, void*);

#define OFS(p, o) ((BaseFormComponent*)((p) ? (char*)(p) + (o) : 0))
#define SUB(T, o) ((T*)((char*)this + (o)))

void TESObjectWEAP::CopyFromTemplate()
{
    if (!pTemplate)
        return;
    SUB(BGSModelMaterialSwap, 0x78)->BGSModelMaterialSwap::CopyComponent(OFS(pTemplate, 0x78));
    SUB(TESTexture, 0xb8)->TESTexture::CopyComponent(OFS(pTemplate, 0xb8));
    SUB(BGSDestructibleObjectForm, 0xe0)->BGSDestructibleObjectForm::CopyComponent(OFS(pTemplate, 0xe0));
    SUB(BGSMessageIcon, 0x108)->BGSMessageIcon::CopyComponent(OFS(pTemplate, 0x108));
    SUB(BGSPickupPutdownSounds, 0x120)->BGSPickupPutdownSounds::CopyComponent(OFS(pTemplate, 0x120));
    SUB(BGSBlockBashData, 0x138)->BGSBlockBashData::CopyComponent(OFS(pTemplate, 0x138));
    SUB(BGSKeywordForm, 0x150)->BGSKeywordForm::CopyComponent(OFS(pTemplate, 0x150));
    SUB(TESDescription, 0x170)->TESDescription::CopyComponent(OFS(pTemplate, 0x170));
    SUB(BGSInstanceNamingRulesForm, 0x188)->BGSInstanceNamingRulesForm::CopyComponent(OFS(pTemplate, 0x188));
    void* sub = (char*)this + 0x30;
    (*(SlotFn**)sub)[5](sub, pTemplate->vGetDesc(), this);
    CopyHelper(pTemplate);
}
}   // namespace f4m_14034c3d0
#pragma pop_macro("OFS")
#pragma pop_macro("SUB")

// @f4 0x14034c570
namespace f4m_14034c570 {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    uint8_t unk08[8];
};

class TESObjectWEAP {
public:
    virtual TBO_InstanceData* CreateInstanceData(TBO_InstanceData const* apCopyFrom) const;
    uint8_t unk08[0x190];
    uint8_t weaponData[0x138];
};

struct TESObjectWEAP_InstanceData {
    uint8_t base[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" {
    void FUN_141b0f450(void* manager, int* state);
    void* FUN_141b0efd0(void* manager, uint64_t size, unsigned int alignment, bool inPlace);
    TESObjectWEAP_InstanceData* FUN_1403483f0(TESObjectWEAP_InstanceData* instance);
    TESObjectWEAP_InstanceData& FUN_140348550(TESObjectWEAP_InstanceData* instance, const TESObjectWEAP_InstanceData* source);
}

// src: PC_PDB_2019 0x14034c570
TBO_InstanceData* TESObjectWEAP::CreateInstanceData(TBO_InstanceData const* apCopyFrom) const
{
    TESObjectWEAP_InstanceData* instance;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x138, 0, false);
    if (memory)
        instance = FUN_1403483f0((TESObjectWEAP_InstanceData*)memory);
    else
        instance = 0;

    if (apCopyFrom)
        FUN_140348550(instance, (const TESObjectWEAP_InstanceData*)apCopyFrom);
    else
        FUN_140348550(instance, (const TESObjectWEAP_InstanceData*)((uint8_t*)this + 0x198));
    return (TBO_InstanceData*)instance;
}
}   // namespace f4m_14034c570

// @f4 0x14034c600
namespace f4m_14034c600 {
// FUN_14034c600: the pointer at +0x788 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_14034c600 {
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
    void*    value;  // 788
};

Inner_14034c600* FUN_14006b2a0();

void* FUN_14034c600()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_14034c600

// @f4 0x14034c620
namespace f4m_14034c620 {
namespace BGSMod { namespace Attachment { class Mod; } }
class BGSEquipSlot;
template <class T> class BSScrapArray;

class TESObjectWEAP {
public:
    static TESObjectWEAP* FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA);
};

enum ForEachResult { FOREACH_STOP = 0, FOREACH_CONTINUE = 1 };

struct WeaponArray {
    TESObjectWEAP** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    struct iterator { TESObjectWEAP** p; iterator(TESObjectWEAP** a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } TESObjectWEAP*& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

struct TESDataHandler {
    uint8_t pad000[0x470];
    WeaponArray Weapons;

    template <class F>
    void ForEachWeapon(F& func) {
        for (TESObjectWEAP* w : Weapons) {
            if (w && func.FUN_1403537c0(w) == FOREACH_STOP)
                break;
        }
    }
};

extern TESDataHandler* DAT_1458cf080;

struct FindEmbeddedWeaponLambda {
    BGSMod::Attachment::Mod** apMod;
    BGSEquipSlot** apSlot;
    TESObjectWEAP** pretweap;
    BSScrapArray<TESObjectWEAP*>** apAllMatchingA;
    TESObjectWEAP** pbackup;
    ForEachResult FUN_1403537c0(TESObjectWEAP* apWeap) const;
};

// src: PC_PDB_2019 0x14034c620
TESObjectWEAP* TESObjectWEAP::FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA)
{
    TESObjectWEAP* pretweap = 0;
    TESObjectWEAP* pbackup = 0;
    FindEmbeddedWeaponLambda func = { &apMod, &apSlot, &pretweap, &apAllMatchingA, &pbackup };
    DAT_1458cf080->ForEachWeapon(func);
    return pretweap ? pretweap : pbackup;
}
}   // namespace f4m_14034c620

// @f4 0x14034c6e0
namespace f4m_14034c6e0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
    };

    void SetFireSeconds(float afVal);

    char m_pad[0x230];
    RangedData* pRangedData;  // +0x230 (WeaponData +0x98)
};

// src: PC_PDB_2019 0x14034c6e0
void TESObjectWEAP::SetFireSeconds(float afVal)
{
    if (!pRangedData)
    {
        MemoryContextScope scope(0x62);
        pRangedData = new RangedData;
    }
    if (pRangedData)
        pRangedData->fFireSeconds = afVal;
}
}   // namespace f4m_14034c6e0

// @f4 0x14034c870
namespace f4m_14034c870 {
inline void *ResolvePreferredOverrideValue(const void *primary,
                                           const void *overrideSource) {
  void *value = 0;
  const void *const *overrideValue =
      overrideSource ? *reinterpret_cast<const void *const *const *>(
                           static_cast<const uint8_t *>(overrideSource) + 0x98)
                     : 0;
  if (overrideValue)
    value = const_cast<void *>(*overrideValue);
  else {
    const void *const *primaryValue =
        *reinterpret_cast<const void *const *const *>(
            static_cast<const uint8_t *>(primary) + 0x230);
    if (primaryValue)
      value = const_cast<void *>(*primaryValue);
  }
  return value;
}
// src: reasoned selection of an override value and two fallback sources.
void *ResolveOverrideWithFallbacks(const void *primary, const void *secondary,
                                   const void *overrideSource) {
  void *value = ResolvePreferredOverrideValue(primary, overrideSource);
  if (!value && secondary)
    value = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(secondary) + 0x160);
  return value;
}
}   // namespace f4m_14034c870

// @f4 0x14034c8b0
namespace f4m_14034c8b0 {
void FUN_140357790(__int64, __int64, int, __int64);

void FUN_14034c8b0(__int64 a0, __int64 a1)
{
    __int64 v1001;
    {
      __int64 v1002;
      __int64 v1003;
      {
        int v1004;
        {
          __int64 v_lh0;
          v1001 = (__int64)((__int64)(a1));
          v1002 = (__int64)((__int64)(a0) + (__int64)408);
          v1003 = (__int64)((__int64)&v_lh0);
        }
        v1004 = (unsigned int)((unsigned int)0);
        FUN_140357790((__int64)(v1003), (__int64)(v1002), (int)((int)(v1004)), (__int64)(v1001));
      }
    }
    return;
}
}   // namespace f4m_14034c8b0

// @f4 0x14034c8d0
namespace f4m_14034c8d0 {
extern const float DAT_142c745e4;
// src: reasoned — resolves a scalar from instance data, base data or the shared
// default.
float GetInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x90);
    if (data)
      return *reinterpret_cast<const float *>(
          static_cast<const uint8_t *>(data) + 0x20);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x228);
  if (data)
    return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(data) +
                                            0x20);
  return DAT_142c745e4;
}
}   // namespace f4m_14034c8d0

// @f4 0x14034caa0
namespace f4m_14034caa0 {
extern float DAT_142c745e4;

float FUN_14034caa0()
{
    return DAT_142c745e4;
}
}   // namespace f4m_14034caa0

// @f4 0x14034cab0
namespace f4m_14034cab0 {
struct FoundPointerArgument {
  void *value;
};
extern void *FUN_1401412e0(void *collection, const void *key);
extern void FUN_140355b10(void *object, const FoundPointerArgument *argument);
// src: reasoned — finds a collection entry and forwards a captured pointer.
void UpdateFoundCollectionEntry(void *owner, void *value, const void *key) {
  void *entry = FUN_1401412e0(static_cast<uint8_t *>(owner) + 0x150, key);
  if (entry) {
    FoundPointerArgument argument = {value};
    FUN_140355b10(entry, &argument);
  }
}
}   // namespace f4m_14034cab0

// @f4 0x14034cbc0
namespace f4m_14034cbc0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);
int FUN_141b42170(void* arg);
void* FUN_140052c50(void* memory);

struct Handler_14034cbc0
{
    virtual void unk00(int flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* arg);
};

struct Owner_14034cbc0
{
    uint8_t unk00[0x2d0];
    Handler_14034cbc0* handler;   
};

void FUN_14034cbc0(Owner_14034cbc0* owner, void* arg)
{
    if (arg != 0 && FUN_141b42170((uint8_t*)arg + 8) != 0)
    {
        if (owner->handler == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
            owner->handler = memory ? (Handler_14034cbc0*)FUN_140052c50(memory) : 0;
        }
        owner->handler->unk30(arg);
    }
    else
    {
        Handler_14034cbc0* handler = owner->handler;
        if (handler != 0)
        {
            handler->unk00(1);
            owner->handler = 0;
        }
    }
}
}   // namespace f4m_14034cbc0

// @f4 0x14034cc80
namespace f4m_14034cc80 {
extern "C" void* FUN_1404ace70(void* self);

extern "C" void* FUN_14034cc80(void* self, void* unused_rdx, void* r8)
{
    void* obj;
    if (r8 != nullptr) {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x58);
    } else {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1F0);
    }
    if (obj != nullptr) {
        void* result = FUN_1404ace70(obj);
        if (result != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x68);
        }
    }
    return nullptr;
}
}   // namespace f4m_14034cc80

// @f4 0x14034ccc0
namespace f4m_14034ccc0 {
extern void *FUN_1404ace70(void *state);
// src: reasoned — resolves state from an override object or the owner's
// default.
void *ResolveOverrideOrOwnerState(void *owner, void *context,
                                  const void *overrideObject) {
  (void)context;
  void *state =
      overrideObject
          ? *reinterpret_cast<void *const *>(
                static_cast<const uint8_t *>(overrideObject) + 0x58)
          : *reinterpret_cast<void **>(static_cast<uint8_t *>(owner) + 0x1F0);
  return state ? FUN_1404ace70(state) : 0;
}
}   // namespace f4m_14034ccc0

// @f4 0x14034ccf0
namespace f4m_14034ccf0 {
// A reference-counted engine object: vtable at +0, intrusive count at +8.
// src: RTTI and the shared lock-inc/lock-dec idiom in the executable.
struct RefCounted {
    virtual ~RefCounted() {}
    volatile long refCount;
};

// Stand-in for the argument object; the referenced object lives at +0x68.
struct StandInArg {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    RefCounted* obj;
};

// Stand-in for the owner; the fallback object lives at +0x200.
struct StandInOwner {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    uint64_t f068;
    uint64_t f070;
    uint64_t f078;
    uint64_t f080;
    uint64_t f088;
    uint64_t f090;
    uint64_t f098;
    uint64_t f0a0;
    uint64_t f0a8;
    uint64_t f0b0;
    uint64_t f0b8;
    uint64_t f0c0;
    uint64_t f0c8;
    uint64_t f0d0;
    uint64_t f0d8;
    uint64_t f0e0;
    uint64_t f0e8;
    uint64_t f0f0;
    uint64_t f0f8;
    uint64_t f100;
    uint64_t f108;
    uint64_t f110;
    uint64_t f118;
    uint64_t f120;
    uint64_t f128;
    uint64_t f130;
    uint64_t f138;
    uint64_t f140;
    uint64_t f148;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint64_t f168;
    uint64_t f170;
    uint64_t f178;
    uint64_t f180;
    uint64_t f188;
    uint64_t f190;
    uint64_t f198;
    uint64_t f1a0;
    uint64_t f1a8;
    uint64_t f1b0;
    uint64_t f1b8;
    uint64_t f1c0;
    uint64_t f1c8;
    uint64_t f1d0;
    uint64_t f1d8;
    uint64_t f1e0;
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    RefCounted* fallback;
};

// Context filled in by the resolver; the counted pointer lives at +8.
struct ResolveContext {
    void* first;
    RefCounted* second;
};

void FUN_1402f7b50(ResolveContext* out, void* owner, void* arg);
float FUN_14065f2f0(int a, int b, ResolveContext* ctx, void* object);

int FUN_14034ccf0(StandInOwner* owner, StandInArg* arg) {
    RefCounted* object = arg ? arg->obj : owner->fallback;
    ResolveContext ctx;
    FUN_1402f7b50(&ctx, owner, arg);
    int result = (int)FUN_14065f2f0(0, 0, &ctx, object);
    RefCounted* held = ctx.second;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace f4m_14034ccf0

// @f4 0x14034cdd0
namespace f4m_14034cdd0 {
extern float FUN_14065cb60(uint32_t mode, float value);
// src: reasoned — evaluates mode and scalar parameters from instance or base
// data.
float EvaluateInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const uint8_t *data = static_cast<const uint8_t *>(instance);
    return FUN_14065cb60(*reinterpret_cast<const uint32_t *>(data + 0x114),
                         *reinterpret_cast<const float *>(data + 0xF0));
  }
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  return FUN_14065cb60(*reinterpret_cast<const uint32_t *>(data + 0x2AC),
                       *reinterpret_cast<const float *>(data + 0x288));
}
}   // namespace f4m_14034cdd0

// @f4 0x14034ce10
namespace f4m_14034ce10 {
// src: PDB 1.10.155 (enumeration COMBAT_WEAPON_TYPE)
enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_MELEE = 0,
    COMBAT_WEAPON_BOW = 1,
    COMBAT_WEAPON_GUN = 2,
    COMBAT_WEAPON_GRENADE = 3,
    COMBAT_WEAPON_THROWN = 4,
    COMBAT_WEAPON_STAFF = 5,
    COMBAT_WEAPON_MINE = 6,
    COMBAT_WEAPON_TYPE_COUNT = 7,
    COMBAT_WEAPON_NONE = 7,
    COMBAT_WEAPON_TYPE_FULL_COUNT = 8
};

// src: PDB 1.10.155 (enumeration WEAPON_TYPE)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

class BGSAimModel;
class BGSBlockBashData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSModelMaterialSwap;
class BGSMaterialSwap;
class BGSZoomData;
class BGSSoundDescriptorForm;
class EnchantmentItem;
class SpellItem;
class TESLevItem;
class TESAmmo;
template <class T0, class T1> class BSTArray;
template <class T0, class T1> struct BSTTuple;

namespace BGSMod { namespace Attachment
{
    class Mod;
}}

// The typed value of a damage type or actor value entry of an instance data.
class BGSTypedFormValuePair
{
public:
    union SharedVal;
};

// src: PDB 1.10.155 (BGSProjectileData: iFlags at 0, fExplosionTimer at 0x24, the size 0x90; members not named yet
// are unkNNN at their offsets)
struct BGSProjectileData
{
    unsigned int iFlags;              // 0x00
    float unk004;                     // 0x04  1.0 by InitializeData
    float unk008;                     // 0x08  1000.0 by InitializeData
    float unk00C;                     // 0x0C  1000.0 by InitializeData
    unsigned int unk010;              // 0x10
    unsigned int unk014;              // 0x14
    unsigned int unk018;              // 0x18
    unsigned int unk01C;              // 0x1C
    unsigned int unk020;              // 0x20
    float fExplosionTimer;            // 0x24
    unsigned long long unk028;        // 0x28
    unsigned long long unk030;        // 0x30
    unsigned long long unk038;        // 0x38
    unsigned long long unk040;        // 0x40
    unsigned long long unk048;        // 0x48
    unsigned long long unk050;        // 0x50
    unsigned long long unk058;        // 0x58
    unsigned long long unk060;        // 0x60
    unsigned long long unk068;        // 0x68
    unsigned long long unk070;        // 0x70
    unsigned long long unk078;        // 0x78
    unsigned long long unk080;        // 0x80
    unsigned long long unk088;        // 0x88
};

// src: PDB 1.10.155 (class BGSProjectile: TESForm at 0, its other bases up to 0xC0 are not in the shared headers
// yet and stay unnamed, Data at 0xC0)
class BGSProjectile : public TESForm
{
public:
    unsigned long long unk020;        // 0x020
    unsigned long long unk028;        // 0x028
    unsigned long long unk030;        // 0x030
    unsigned long long unk038;        // 0x038
    unsigned long long unk040;        // 0x040
    unsigned long long unk048;        // 0x048
    unsigned long long unk050;        // 0x050
    unsigned long long unk058;        // 0x058
    unsigned long long unk060;        // 0x060
    unsigned long long unk068;        // 0x068
    unsigned long long unk070;        // 0x070
    unsigned long long unk078;        // 0x078
    unsigned long long unk080;        // 0x080
    unsigned long long unk088;        // 0x088
    unsigned long long unk090;        // 0x090
    unsigned long long unk098;        // 0x098
    unsigned long long unk0A0;        // 0x0A0
    unsigned long long unk0A8;        // 0x0A8
    unsigned long long unk0B0;        // 0x0B0
    unsigned long long unk0B8;        // 0x0B8
    BGSProjectileData Data;           // 0x0C0

    // bit 2 of the flags: the projectile explodes
    bool GetHasExplosion() const { return ((Data.iFlags >> 2) & 1) != 0; }
};

// src: PC_PDB_2019 (class layout): the base of every instance data: its vtable and the reference count (0x10 bytes)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

private:
    unsigned int uiRefCount;          // 0x08
};

// src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP, the size 0x300): TESForm at 0, then TESBoundObject and the
// thirteen form components up to 0x198 (not in the shared headers yet: each keeps its size under its own name), then
// the weapon's own data
class TESObjectWEAP : public TESForm
{
public:
    struct RangedData;

    // src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP::InstanceData, the size 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* pAttackSound;                                 // 0x010
        BGSSoundDescriptorForm* pAttackSound2D;                               // 0x018
        BGSSoundDescriptorForm* pAttackLoop;                                  // 0x020
        BGSSoundDescriptorForm* pAttackFailSound;                             // 0x028
        BGSSoundDescriptorForm* pIdleSound;                                   // 0x030
        BGSSoundDescriptorForm* pEquipSound;                                  // 0x038
        BGSSoundDescriptorForm* pUnEquipSound;                                // 0x040
        BGSSoundDescriptorForm* pFastEquipSound;                              // 0x048
        BGSBlockBashData* pBlockBashData;                                     // 0x050
        BGSImpactDataSet* pImpactDataSet;                                     // 0x058
        TESLevItem* pNPCAddAmmoList;                                          // 0x060
        TESAmmo* pAmmo;                                                       // 0x068
        BGSEquipSlot* pEquipSlot;                                             // 0x070
        SpellItem* pEffect;                                                   // 0x078
        BGSKeywordForm* pKeywords;                                            // 0x080
        BGSAimModel* pAimModel;                                               // 0x088
        BGSZoomData* pZoomData;                                               // 0x090
        RangedData* pRangedData;                                              // 0x098
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;     // 0x0A0
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;    // 0x0A8
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // 0x0B0
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pActorValuesA;  // 0x0B8
        float fAttackSeconds;                                                 // 0x0C0
        float fReloadSpeed;                                                   // 0x0C4
        float fSpeed;                                                         // 0x0C8
        float fReach;                                                         // 0x0CC
        float fMinRange;                                                      // 0x0D0
        float fMaxRange;                                                      // 0x0D4
        float fAttackDelaySec;                                                // 0x0D8
        float fDamageToWeaponMult;                                            // 0x0DC
        float fOutOfRangeDamageMult;                                          // 0x0E0
        float fSecondaryDamage;                                               // 0x0E4
        float fCriticalChargeBonus;                                           // 0x0E8
        float fWeight;                                                        // 0x0EC
        float fSoundLevelMult;                                                // 0x0F0
        float fAttackActionPointCost;                                         // 0x0F4
        float fFullPowerSeconds;                                              // 0x0F8
        float fMinPowerPerShot;                                               // 0x0FC
        float fColorRemappingIndex;                                           // 0x100
        float fCriticalDamageMult;                                            // 0x104
        unsigned int eStaggerValue;                                           // 0x108  STAGGER_MAGNITUDE
        unsigned int uiValue;                                                 // 0x10C
        unsigned int uiFlags;                                                 // 0x110
        unsigned int eSoundLevel;                                             // 0x114  SOUND_LEVEL
        unsigned int eHitBehavior;                                            // 0x118  WEAPONHITBEHAVIOR
        class ActorValueInfo* pSkill;                                         // 0x120
        class ActorValueInfo* pResistance;                                    // 0x128
        unsigned short usAmmoCapacity;                                        // 0x130
        unsigned short usAttackDamage;                                        // 0x132
        unsigned short usRank;                                                // 0x134
        unsigned char cAccuracyBonus;                                         // 0x136
        char eType;                                                           // 0x137
    };

    // the weapon form's own instance data
    struct Data : public InstanceData
    {
    };

    // src: PC_PDB_2019 0x14034c870
    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const;
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* apData) const;

private:
    unsigned char tesBoundObject[0x48];                                   // 0x020  TESBoundObject (base)
    unsigned char tesFullName[0x10];                                      // 0x068  TESFullName (base)
    unsigned char bgsModelMaterialSwap[0x40];                             // 0x078  BGSModelMaterialSwap (base)
    unsigned char tesIcon[0x10];                                          // 0x0B8  TESIcon (base)
    unsigned char tesEnchantableForm[0x18];                               // 0x0C8  TESEnchantableForm (base)
    unsigned char bgsDestructibleObjectForm[0x10];                        // 0x0E0  BGSDestructibleObjectForm (base)
    unsigned char bgsEquipType[0x10];                                     // 0x0F0  BGSEquipType (base)
    unsigned char bgsPreloadable[0x08];                                   // 0x100  BGSPreloadable (base)
    unsigned char bgsMessageIcon[0x18];                                   // 0x108  BGSMessageIcon (base)
    unsigned char bgsPickupPutdownSounds[0x18];                           // 0x120  BGSPickupPutdownSounds (base)
    unsigned char bgsBlockBashData[0x18];                                 // 0x138  BGSBlockBashData (base)
    unsigned char bgsKeywordForm[0x20];                                   // 0x150  BGSKeywordForm (base)
    unsigned char tesDescription[0x18];                                   // 0x170  TESDescription (base)
    unsigned char bgsInstanceNamingRulesForm[0x10];                       // 0x188  BGSInstanceNamingRulesForm (base)
    Data WeaponData;                                                      // 0x198
    BGSModelMaterialSwap* p1stPersonModel;                                // 0x2D0
    TESObjectWEAP* pTemplate;                                             // 0x2D8
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;                          // 0x2E0
    unsigned char AttachParents[0x18];                                    // 0x2E8  BGSAttachParentArray
};

// src: PC_PDB_2019 0x14034ce10
COMBAT_WEAPON_TYPE TESObjectWEAP::GetCombatWeaponType(const InstanceData* apData) const
{
    COMBAT_WEAPON_TYPE result = COMBAT_WEAPON_NONE;
    const int eWeaponType = WeaponData.eType;
    if (eWeaponType >= WEAPON_NONE && eWeaponType <= WEAPON_TWO_HAND_AXE)
    {
        result = COMBAT_WEAPON_MELEE;
    }
    else
    {
        switch (eWeaponType)
        {
        case WEAPON_BOW:
            result = COMBAT_WEAPON_BOW;
            break;
        case WEAPON_STAFF:
            result = COMBAT_WEAPON_STAFF;
            break;
        case WEAPON_GUN:
            result = COMBAT_WEAPON_GUN;
            break;
        case WEAPON_GRENADE:
        {
            TESAmmo* pAmmo = apData ? apData->pAmmo : WeaponData.pAmmo;
            BGSProjectile* pProjectile = GetProjectile(pAmmo, apData);
            // Q14: the timer test is spelled with <= (thrown unless the timer is positive): the compiler then compares
            // a zeroed register with the member, as the original does; `> 0.0f` loads the member into a register first
            if (!pProjectile || !pProjectile->GetHasExplosion() || pProjectile->Data.fExplosionTimer <= 0.0f)
                result = COMBAT_WEAPON_THROWN;
            else
                result = COMBAT_WEAPON_GRENADE;
            break;
        }
        case WEAPON_MINE:
            result = COMBAT_WEAPON_MINE;
            break;
        }
    }
    return result;
}
}   // namespace f4m_14034ce10

// @f4 0x14034cee0
namespace f4m_14034cee0 {
// addr: 0x14034cee0
// src: reasoned name

struct Source_14034cee0 {
    char pad0[0x2a8];
    volatile unsigned int flags;
    char pad1[0x2cf - 0x2ac];
    uint8_t state;
};

struct Other_14034cee0 {
    char pad0[0x110];
    volatile unsigned int flags;
};

int FUN_14034cee0(Source_14034cee0* self, Other_14034cee0* other)
{
    uint8_t state = self->state;
    if (state < 10 || state > 11)
    {
        bool b;
        if (other)
            b = (other->flags >> 15) & 1;
        else
            b = (self->flags >> 15) & 1;
        return b != 0;
    }
    return 2;
}
}   // namespace f4m_14034cee0

// @f4 0x14034cf30
namespace f4m_14034cf30 {
// src: reasoned name

extern unsigned char DAT_1458e3e08[];

void* FUN_14034cf30()
{
    return DAT_1458e3e08;
}
}   // namespace f4m_14034cf30

// @f4 0x14034cf40
namespace f4m_14034cf40 {
// A scene-graph object.  src: reasoned name
struct Object;

// The "ProjectileNode" name.  src: traced string
extern "C" char DAT_1458e3e08[];
// The "##ProjectileNode" name.  src: traced string
extern "C" char DAT_1458e3e10[];

// The object that owns the projectile type byte at +0x2cf.  src: reasoned name
struct ProjectileOwner {
    uint8_t m_pad000[0x2cf];  // +0x000
    uint8_t m_uc2cf;          // +0x2cf
};

// The name of an object, hashed by the node lookups.  src: reasoned name
struct ObjectName {
    const void* m_pData;  // +0x00
};

// The found node.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    ObjectName m_kName;  // +0x10
};

// The recursive node search context.  src: reasoned name
struct NodeSearch {
    int32_t* m_pIndex;       // +0x00
    Object* m_pNode;         // +0x08
    const void* m_pName;     // +0x10
};

// Finds or creates the named child.  src: reasoned name
extern "C" Object* FUN_141c93980(Object* pOwner, const void* pName, bool bLookup, bool bCreate);

// Walks up the parent chain.  src: reasoned name
extern "C" Object* FUN_141ba1f70(Object* pObject, int32_t iDepth);

// Looks the name up in the node's table and returns its index.  src: reasoned name
extern "C" int32_t FUN_141ba1860(Object* pNode, const void* pName);

// Searches the child at the index.  src: reasoned name
extern "C" bool FUN_140355610(Object* pNode, int32_t iIndex, NodeSearch* pSearch);

// Builds the child at the index.  src: reasoned name
extern "C" Object* FUN_141ba1910(Object* pNode, int32_t iIndex, bool* pbFlag);

// Returns the projectile node for the object.
// src: reasoned name
Object* FUN_14034cf40(ProjectileOwner* self, Object* pObject, Object* pNode, bool bFlag)
{
    Object* pChosen = pNode != NULL ? pNode : pObject;
    if ((self->m_uc2cf == 0x0a || self->m_uc2cf == 0x0b) && bFlag)
        return pChosen;

    bool bCreate = true;
    Object* pFound = FUN_141c93980(pChosen, DAT_1458e3e08, bCreate, bCreate);
    if (pFound == NULL)
    {
        if (pObject != pChosen)
        {
            Object* pParent = FUN_141ba1f70(pObject, 1);
            if (pParent != NULL)
            {
                int32_t iIndex = FUN_141ba1860(pParent, &pChosen->m_kName);
                int32_t iFound = -1;
                if (iIndex >= 0)
                {
                    int32_t iChild = -1;
                    NodeSearch kSearch = { &iChild, pParent, DAT_1458e3e08 };
                    FUN_140355610(pParent, iIndex, &kSearch);
                    iFound = iChild;
                }

                bool bSearch = true;
                if (iFound >= 0)
                {
                    pFound = FUN_141ba1910(pParent, iFound, &bSearch);
                    if (pFound != NULL)
                        return pFound;
                }
            }
        }

        pFound = FUN_141c93980(pChosen, DAT_1458e3e10, bCreate, bCreate);
    }

    return pFound;
}
}   // namespace f4m_14034cf40
