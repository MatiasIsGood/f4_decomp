// src/f4staging/f4blk_140ca0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x140cad360
namespace f4m_140cad360 {
// FUN_140cad360: passes the call on to the object held at +0x60.
// src: reasoned (name unknown)
struct Inner_140cad360 {
    uint64_t unk00;  // 00

    void FUN_1405bfe90();
};

struct Object_140cad360 {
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
    Inner_140cad360* inner;  // 60

    void FUN_140cad360();
};

void Object_140cad360::FUN_140cad360()
{
    inner->FUN_1405bfe90();
}
}   // namespace f4m_140cad360

// @f4 0x140cad370
namespace f4m_140cad370 {
struct ControlledObject
{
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
	virtual void SetFlags(uint32_t a_flags);  // 68

	void FUN_1405bfec0();
};

// src: reasoned - prepares the controlled object, sets its 0x4000 flag and marks the owner.
struct ControlOwner
{
	void FUN_140cad370();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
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
	ControlledObject* object;  // 060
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
	uint32_t unk510;  // 510
	uint16_t unk514;  // 514
	bool     marked;  // 516
};

void ControlOwner::FUN_140cad370()
{
	object->FUN_1405bfec0();
	object->SetFlags(0x4000);
	marked = true;
}
}   // namespace f4m_140cad370

// @f4 0x140cad3b0
namespace f4m_140cad3b0 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
	char pad68[0x4ae];
	unsigned char u516;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
};

void FUN_1405bfec0(Type1_60*, unsigned int, float);

void FUN_140cad3b0(Object* apThis)
{
	unsigned int v0;
	v0 = 0;
	do
	{
	FUN_1405bfec0(apThis->p60, v0, 0.0f);
	apThis->p60->V13(0x4000);
	apThis->u516 = 1;
	v0 = v0 + 1;
	} while ((v0) < 5);
}
}   // namespace f4m_140cad3b0

// @f4 0x140cad400
namespace f4m_140cad400 {
extern "C" float FUN_141b12f30();
extern "C" void FUN_1405bfec0(void* self, uint32_t index, float value);

struct Cls_140cad400 {
    uint8_t unk00[0x60];
    void* ptr60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t flag516;
};

extern "C" void FUN_140cad400(Cls_140cad400* self)
{
    uint32_t i = 0;
    do {
        float value = FUN_141b12f30();
        void* p = self->ptr60;
        FUN_1405bfec0(p, i, value);
        void* p2 = self->ptr60;
        void** vtbl = *reinterpret_cast<void***>(p2);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x68 / 8]);
        fn(p2, 0x4000);
        ++i;
        self->flag516 = 1;
    } while (i < 5);
    void* p3 = self->ptr60;
    void** vtbl2 = *reinterpret_cast<void***>(p3);
    typedef void (*Fn2)(void*, uint32_t);
    Fn2 fn2 = reinterpret_cast<Fn2>(vtbl2[0x68 / 8]);
    fn2(p3, 0x4000);
}
}   // namespace f4m_140cad400

// @f4 0x140cad460
namespace f4m_140cad460 {
extern "C" int FUN_1405a2560(void* self);

struct Cls_140cad460 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x10];
    void** unk78;
    uint8_t unk80[8];
    uint32_t unk88;
};

extern "C" uint32_t FUN_140cad460(Cls_140cad460* self)
{
    void* npc = self->unk60;
    void* rbx = *reinterpret_cast<void**>(static_cast<uint8_t*>(npc) + 0x1b8);
    int sex = FUN_1405a2560(npc);
    void* r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + static_cast<int64_t>(sex) * 8 + 0x698);
    if (r9 != nullptr) {
        r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(r9) + 0x28);
    } else {
        r9 = nullptr;
    }
    uint32_t r10d = self->unk88;
    uint32_t eax = 0xFFFFFFFF;
    if (r10d != 0) {
        uint32_t edx = 0;
        uint64_t r8 = 0;
        do {
            if (eax != 0xFFFFFFFF) {
                break;
            }
            void** rcx = self->unk78;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + r8) == r9) {
                eax = edx;
            }
            ++edx;
            r8 += 8;
        } while (edx < r10d);
    }
    return eax;
}
}   // namespace f4m_140cad460

// @f4 0x140cad4e0
namespace f4m_140cad4e0 {
class BGSColorForm;
class TESNPC
{
public:
    const BGSColorForm* GetHairColor() const;   // src: PC_PDB_2019 0x1405b5040
};

class BGSChargenUtils
{
public:
    unsigned int GetHairColorIndex() const;

    char pad00[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad68[0x10];
    BGSColorForm** hairColorsData;      // 0x78
    uint32_t hairColorsCapacity;        // 0x80
    uint32_t pad84;
    uint32_t hairColorsSize;            // 0x88
};

// src: PC_PDB_2019 0x140cad4e0
unsigned int BGSChargenUtils::GetHairColorIndex() const
{
    const BGSColorForm* color = pTargetNPC->GetHairColor();
    if (color)
    {
        unsigned int result = 0xffffffff;
        for (unsigned int i = 0; i < hairColorsSize && result == 0xffffffff; ++i)
        {
            if (hairColorsData[i] == color)
                result = i;
        }
        return result;
    }
    return 0xffffffff;
}
}   // namespace f4m_140cad4e0

// @f4 0x140cad540
namespace f4m_140cad540 {
struct BGSColorForm; // src: PDB 1.10.155

// TESNPC virtual order // src: PDB 1.10.155
class TESNPC
{
public:
    virtual void dtr_BaseFormComponent() = 0;
    virtual unsigned int GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESNPC*) = 0;
    virtual void CopyComponent(void*, TESNPC*) = 0;
    virtual void CopyComponent_2(void*) = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual bool Load(void*) = 0;
    virtual bool LoadPartial(void*) = 0;
    virtual bool LoadEdit(void*) = 0;
    virtual TESNPC* CreateDuplicateForm(bool, void*) = 0;
    virtual void AddChange(unsigned int flags) = 0; // slot 13, vtable +0x68 // src: PDB 1.10.155
};

// Callee // src: PDB 1.10.155 TESNPC::SetHairColor
extern void __fastcall FUN_1405b50b0(TESNPC* npc, BGSColorForm* color);

// BGSChargenUtils // src: PDB 1.10.155
class BGSChargenUtils
{
    char pad0_[0x60];

public:
    TESNPC* pTargetNPC; // +0x60 // src: PDB 1.10.155

private:
    char pad1_[0x10]; // +0x68

public:
    BSTArrayHeapAllocator HairColorsAAlloc; // +0x78 // src: PDB 1.10.155
    uint32_t HairColorsASize;               // +0x88 // src: PDB 1.10.155

private:
    char pad2_[0x518 - 0x8c]; // +0x8c

public:
    bool bNeedsFullUpdate; // +0x518 // src: PDB 1.10.155
};

// FUN_140cad540 // src: PDB 1.10.155 BGSChargenUtils::SetHairColor
void __fastcall FUN_140cad540(BGSChargenUtils* this_, unsigned int auiIndex)
{
    if (auiIndex < this_->HairColorsASize)
    {
        BGSColorForm* color = static_cast<BGSColorForm**>(this_->HairColorsAAlloc.data)[auiIndex];
        if (color != nullptr)
        {
            FUN_1405b50b0(this_->pTargetNPC, color);
            this_->pTargetNPC->AddChange(2048);
            this_->bNeedsFullUpdate = true;
        }
    }
}
}   // namespace f4m_140cad540

// @f4 0x140cad590
namespace f4m_140cad590 {
// addr: 0x140cad590
// src: public symbol name, PC_PDB_2019 0x140cad590

// SEX
enum SEX_140cad590 { SEX_MALE_140cad590, SEX_FEMALE_140cad590 };

// TESNPC
class TESNPC_140cad590 {
public:
    // TESNPC::GetSex
    SEX_140cad590 FUN_1405a2560();
};

struct ChargenRaceData_140cad590 {
    uint8_t pad000[0x698];
    void* defaultComplexion[2];
};

struct ChargenNPCView_140cad590 {
    uint8_t pad000[0x1b8];
    ChargenRaceData_140cad590* race;
};

struct ChargenFormRef_140cad590 {
    uint8_t pad00[0x10];
    void* form;
};

struct ChargenFormArray_140cad590 {
    void** data;
    uint8_t pad08[8];
    uint32_t size;
};

// BGSChargenUtils
struct BGSChargenUtils_140cad590 {
    uint8_t pad00[0x60];
    TESNPC_140cad590* npc;
    uint8_t pad68[0x28];
    ChargenFormArray_140cad590* complexions;
};

// BGSChargenUtils::GetComplexionDefaultIndex
int FUN_140cad590(BGSChargenUtils_140cad590* self)
{
    if (self->complexions) {
        TESNPC_140cad590* npc = self->npc;
        ChargenRaceData_140cad590* race = ((ChargenNPCView_140cad590*)npc)->race;
        ChargenFormRef_140cad590* ref = (ChargenFormRef_140cad590*)race->defaultComplexion[npc->FUN_1405a2560()];
        void* def = ref ? ref->form : 0;
        int result = -1;
        ChargenFormArray_140cad590* arr = self->complexions;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (result != -1)
                break;
            if (arr->data[i] == def)
                result = i;
        }
        return result;
    }
    return -1;
}
}   // namespace f4m_140cad590

// @f4 0x140cad680
namespace f4m_140cad680 {
// Only the slot this file needs is named; the earlier ones keep the layout.
class TESForm {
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
    virtual void AddChange(uint32_t changeFlags);  // 13
};

// src: symbol map (TESNPC::SetFaceDetails is bound)
class TESNPC : public TESForm {
public:
    void SetFaceDetails(void* faceDetails);
};

// A BSTArray of face detail presets.
struct FaceDetailsArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The face-editing owner of this setter; only the fields it touches are known.
struct FaceDetailsEditor {
    void ApplyFaceDetails(uint32_t index);

    char unknown[0x60];
    TESNPC* npc;                       // 60
    char unknown2[0x90 - 0x68];
    FaceDetailsArray* faceDetails;     // 90
    char unknown3[0x515 - 0x98];
    bool changed;                      // 515
};

// src: reasoned name. Gives the NPC the face details preset at index (if there is one), marks the NPC's face as
// changed (change flag 0x800) and remembers that something was edited.
void FaceDetailsEditor::ApplyFaceDetails(uint32_t index)
{
    FaceDetailsArray* presets = faceDetails;
    if (index < presets->base.size) {
        void* preset = ((void**)presets->heap.data)[index];
        if (preset) {
            npc->SetFaceDetails(preset);
            npc->AddChange(0x800);
            changed = true;
        }
    }
}
}   // namespace f4m_140cad680

// @f4 0x140cad6d0
namespace f4m_140cad6d0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
};

class BGSHeadPart
{
public:
    enum HeadPartType
    {
        kTypeMisc = 0,
    };
};

class TESRace
{
public:
    BGSHeadPart* GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t unk00[0x1b8];
    TESRace* pRace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& aItem) const
    {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i)
        {
            if (idx != 0xffffffff)
                break;
            if (static_cast<T*>(data)[i] == aItem)
                idx = i;
        }
        return idx;
    }
};

class BGSChargenUtils
{
public:
    unsigned int GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const;

    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint8_t unk68[0x30];
    BSTArray<BGSHeadPart*> HeadPartsA[10];
};

// src: PC_PDB_2019 0x140cad6d0
unsigned int BGSChargenUtils::GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const
{
    TESNPC* npc = pTargetNPC;
    TESRace* race = npc->pRace;
    BGSHeadPart* defaultPart = race->GetDefaultHeadPart(npc->GetSex(), aeType);
    return HeadPartsA[aeType].Find(defaultPart);
}
}   // namespace f4m_140cad6d0

// @f4 0x140cad760
namespace f4m_140cad760 {
struct ContainerEntry_140cad760 {
    uint8_t unk00[0x98];
    void* items;               
    uint8_t unk98[0x8];        
    uint32_t count;            
};

struct ContainerOwner_140cad760 {
    uint8_t unk00[0x60];
    void* unk60;               
};

void* FUN_1405b5730(void* owner, int index);

uint32_t FUN_140cad760(ContainerOwner_140cad760* owner, int index)
{
    void* target = FUN_1405b5730(owner->unk60, index);
    ContainerEntry_140cad760* entry = (ContainerEntry_140cad760*)((char*)owner + (int64_t)index * 24);
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < entry->count && found == UINT32_MAX; ++i) {
        if (((void**)entry->items)[i] == target)
            found = i;
    }
    return found;
}
}   // namespace f4m_140cad760

// @f4 0x140cad7d0
namespace f4m_140cad7d0 {
struct Item140cad7d0;
struct Race140cad7d0;

// src: symbol map
enum SEX { SEX_MALE, SEX_FEMALE };

// src: symbol map - TESNPC (slot 13 is TESForm::AddChange).
class TESNPC {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void AddChange(uint32_t changeFlags);

    SEX GetSex();

    uint8_t pad008[0x1b0];
    Race140cad7d0* race;   // 1b8
};

// Item currently in a slot, remove it, add one.
Item140cad7d0* FUN_1405b5730(TESNPC* npc, int slot);
void FUN_1405b5560(TESNPC* npc, Item140cad7d0* item, bool update);
void FUN_1405b52e0(TESNPC* npc, Item140cad7d0* item, bool update, void* reserved, bool notify);
// The race's default item for a sex and slot.
Item140cad7d0* FUN_140602bf0(Race140cad7d0* race, SEX sex, int slot);

struct Handle140cad7d0 {
    uint32_t value;
};
// Resolve the owner reference.
void* FUN_140d89690(void* owner, Handle140cad7d0* handle);
// Notify the manager that a slot's item changed.
void FUN_140d5f040(void* manager, void* reference, Item140cad7d0* oldItem, Item140cad7d0* newItem);
extern void* DAT_145ac64f0;

struct ItemList140cad7d0 {
    Item140cad7d0** data;   // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10
};

struct Editor140cad7d0 {
    uint8_t pad000[0x58];
    void* owner;                     // 058
    TESNPC* npc;                     // 060
    uint8_t pad068[0x30];
    ItemList140cad7d0 choices[3];    // 098
    uint8_t pad0e0[0x438];
    bool dirty;                      // 518

    void FUN_140cad7d0(int slot, uint32_t index);
};

// Put choice `index` of the slot's list on the NPC (or the race default), and record the change.
void Editor140cad7d0::FUN_140cad7d0(int slot, uint32_t index)
{
    Item140cad7d0* oldItem = FUN_1405b5730(npc, slot);
    if (oldItem != NULL)
    {
        FUN_1405b5560(npc, oldItem, true);
    }
    Item140cad7d0* newItem = NULL;
    if (index < choices[slot].size)
    {
        newItem = choices[slot].data[index];
    }
    if (newItem == NULL)
    {
        Race140cad7d0* race = npc->race;
        newItem = FUN_140602bf0(race, npc->GetSex(), slot);
    }
    if (newItem != NULL)
    {
        FUN_1405b52e0(npc, newItem, true, NULL, true);
    }
    if (oldItem != newItem)
    {
        npc->AddChange(0x800);
        if (slot == 2)
        {
            void* manager = DAT_145ac64f0;
            Handle140cad7d0 handle;
            FUN_140d5f040(manager, FUN_140d89690(owner, &handle), oldItem, newItem);
        }
        else
        {
            dirty = true;
        }
    }
}
}   // namespace f4m_140cad7d0

// @f4 0x140cad8d0
namespace f4m_140cad8d0 {
char* FUN_140604930(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cad8d0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    char* result3 = FUN_140604930(value2);
    if (result3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x3C));
        return value4;
    }
    return 0xA;
}
}   // namespace f4m_140cad8d0

// @f4 0x140cad910
namespace f4m_140cad910 {
// addr: 0x140cad910
// src: public symbol PC_PDB_2019 0x140cad910
// BGSChargenUtils::GetFacialRegionFromHeadPartType

void FUN_141b107a0(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct RegionPair_140cad910 { int32_t key; int32_t value; };
struct RegionEntry_140cad910 : RegionPair_140cad910 { RegionEntry_140cad910* next; };
struct RegionMap_140cad910
{
    char pad[4];
    uint32_t capacity;
    char pad08[8];
    RegionEntry_140cad910* sentinel;
    char pad18[8];
    RegionEntry_140cad910* entries;
    __forceinline RegionEntry_140cad910* FindEntry(int32_t key) const
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        if (!entries) return 0;
        RegionEntry_140cad910* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
    __forceinline RegionPair_140cad910* Find(int32_t key) const
    {
        RegionEntry_140cad910* e = FindEntry(key);
        return e ? static_cast<RegionPair_140cad910*>(e) : 0;
    }
};

class BGSChargenUtils_140cad910
{
public:
    char pad0[0x280];
    RegionMap_140cad910 map;

    int32_t FUN_140cad910(int32_t aeType) const;
};

int32_t BGSChargenUtils_140cad910::FUN_140cad910(int32_t aeType) const
{
    int32_t result = -1;
    RegionPair_140cad910* found = map.Find(aeType);
    if (found)
        result = found->value;
    return result;
}
}   // namespace f4m_140cad910

// @f4 0x140cad9a0
namespace f4m_140cad9a0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiStart);
}

struct LooksMenuEvent {
    enum EventType {
        EVENT_NONE = 0
    };
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// A hash map keyed by a CRC of the key.
template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetValue(const Key& aKey, Value& arValue) const
    {
        const Entry* entry = GetAt(pTable, Hash(aKey), aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    static unsigned int Hash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};

class BGSChargenUtils {
public:
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned int auiRegionID) const;

    char pad000[0x2a8];
    BSTHashMap<unsigned int, LooksMenuEvent::EventType> RegionIDToEventTypeMap;
};

// src: PC_PDB_2019 0x140cad9a0
LooksMenuEvent::EventType BGSChargenUtils::GetBanterEventFromFacialRegion(unsigned int auiRegionID) const
{
    LooksMenuEvent::EventType eType = LooksMenuEvent::EVENT_NONE;
    RegionIDToEventTypeMap.GetValue(auiRegionID, eType);
    return eType;
}
}   // namespace f4m_140cad9a0

// @f4 0x140cada30
namespace f4m_140cada30 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct TextureRegionEntry {
    unsigned int key;
    unsigned int value;
    TextureRegionEntry* next;
};

struct TextureRegionMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    TextureRegionEntry* sentinel;
    uint64_t unk20;
    TextureRegionEntry* entries;

    __forceinline TextureRegionEntry* find(unsigned int key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        TextureRegionEntry* table = entries;
        if (!table) {
            return 0;
        }
        TextureRegionEntry* found = 0;
        TextureRegionEntry* entry = &table[crc & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return found;
    }
};

class BGSChargenUtils {
public:
    unsigned int GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const;

private:
    uint64_t unk00[55];
    TextureRegionMap TextureValueToFacialBoneRegionMap;
};

// src: PC_PDB_2019 0x140cada30
unsigned int BGSChargenUtils::GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const
{
    unsigned int result = 0xFFFFFFFFu;
    TextureRegionEntry* entry = TextureValueToFacialBoneRegionMap.find(auiTextureVal);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140cada30

// @f4 0x140cadc00
namespace f4m_140cadc00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x4];
    Object3* m90; // +0x90
    uint8_t pad98[0x10];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x46c];
    unsigned char m515; // +0x515
    uint8_t pad516[0x2];
    unsigned char m518; // +0x518
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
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
    virtual void* vf13(int);
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

unsigned char FUN_140566c20(int);
void* FUN_1405b50b0(void*, void*);
void* FUN_1405b5250(void*, void*);
void* FUN_140cad7d0(Object*, int, int);
int FUN_141b12d20(int, int);

void FUN_140cadc00(Object* apArg1)
{
    int value2;
    if (apArg1->m88 != 0)
    {
        int result = FUN_141b12d20(0, apArg1->m88);
        value2 = result;
    }
    else
    {
        value2 = -1;
    }
    if ((unsigned int)value2 < apArg1->m88 && (((void**)apArg1->m78)[(unsigned int)value2]) != 0)
    {
        FUN_1405b50b0(apArg1->m60, ((void**)apArg1->m78)[(unsigned int)value2]);
        apArg1->m60->vf13(0x800);
        apArg1->m518 = 1;
    }
    int value6;
    if (apArg1->m90->m10 != 0)
    {
        int result4 = FUN_141b12d20(0, apArg1->m90->m10);
        value6 = result4;
    }
    else
    {
        value6 = -1;
    }
    if ((unsigned int)value6 < apArg1->m90->m10 && (((void**)apArg1->m90->m0)[(unsigned int)value6]) != 0)
    {
        FUN_1405b5250(apArg1->m60, ((void**)apArg1->m90->m0)[(unsigned int)value6]);
        apArg1->m60->vf13(0x800);
        apArg1->m515 = 1;
    }
    int cur = 0;
    Object4* cur2 = (Object4*)&apArg1->ma8;
    do
    {
        unsigned char result7 = FUN_140566c20(cur);
        if (result7 != 0)
        {
            int value13;
            if (cur2->m0 != 0)
            {
                int result8 = FUN_141b12d20(0, cur2->m0);
                value13 = result8;
            }
            else
            {
                value13 = -1;
            }
            FUN_140cad7d0(apArg1, cur, value13);
        }
        cur = cur + 1;
        cur2 = (Object4*)((uint8_t*)cur2 + 0x18);
    } while (((unsigned int)(cur)) < 0xa);
    apArg1->m60->vf13(0x800);
}
}   // namespace f4m_140cadc00

// @f4 0x140cadd20
namespace f4m_140cadd20 {
uint64_t FUN_1405a2560(uint64_t);

uint32_t FUN_140cadd20(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
    const uint64_t callResult1 = FUN_1405a2560(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)))) * 8) + 0x698);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x40);
        if (!(value5 == 0)) {
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x10);
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140cadd20

// @f4 0x140cadd70
namespace f4m_140cadd70 {
extern "C" uint32_t FUN_1405a2560(void* self);
extern "C" void* FUN_140604a50(void* self, uint32_t a, uint32_t b);

extern "C" int FUN_140cadd70(void* self, uint32_t arg)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1b8);
    uint32_t v = FUN_1405a2560(p);
    void* r = FUN_140604a50(q, v, arg);
    if (r != nullptr) {
        return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(r) + 0x88);
    }
    return -1;
}
}   // namespace f4m_140cadd70

// @f4 0x140caddd0
namespace f4m_140caddd0 {
char* FUN_140604930(char*);
void FUN_1401b2e10(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140caddd0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    char* result3 = FUN_140604930(value2);
    if (result3 != 0) {
        FUN_1401b2e10((result3 + 0x28));
    }
}
}   // namespace f4m_140caddd0

// @f4 0x140cade10
namespace f4m_140cade10 {
struct ChannelOverrides
{
    int32_t channel[6];
};

struct ChannelEntry
{
    uint32_t key;
    ChannelOverrides mapping;
    ChannelEntry* next;
};

struct ChannelTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ChannelEntry* chainEnd;
    void* allocator;
    ChannelEntry* entries;

    __forceinline void Find(const ChannelEntry*& found, ChannelEntry* buckets, uint32_t hash, uint32_t key) const
    {
        found = 0;
        if (buckets)
        {
            const ChannelEntry* slot = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (slot && slot->next)
            {
                do
                {
                    if (slot->key == key)
                    {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != chainEnd);
            }
        }
    }

    __forceinline bool Lookup(uint32_t key, uint32_t hash, ChannelOverrides& mapping) const
    {
        const ChannelEntry* entry;
        Find(entry, entries, hash, key);
        bool found = entry != 0;
        if (found)
        {
            mapping.channel[0] = entry->mapping.channel[0];
            mapping.channel[1] = entry->mapping.channel[1];
            mapping.channel[2] = entry->mapping.channel[2];
            mapping.channel[3] = entry->mapping.channel[3];
            mapping.channel[4] = entry->mapping.channel[4];
            mapping.channel[5] = entry->mapping.channel[5];
        }
        return found;
    }

};

struct Components
{
    float x;
    float y;
    float z;
};

struct ChannelValues
{
    Components translation;
    Components rotation;
    Components scale;
};

struct ChannelCatalog;
struct AnimationGraph
{
    ChannelCatalog* Catalog() const
    {
        return *reinterpret_cast<ChannelCatalog* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }
};

struct AnimationState
{
    float FUN_140cade10(uint32_t key, int32_t channel);

    AnimationGraph* Graph() const
    {
        return *reinterpret_cast<AnimationGraph* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

    const ChannelTable& Overrides() const
    {
        return *reinterpret_cast<const ChannelTable*>(reinterpret_cast<const char*>(this) + 0x190);
    }
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void* FUN_140604930(ChannelCatalog* catalog, uint32_t key);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_1405b4790(AnimationGraph* graph, uint32_t key, ChannelValues* values);

float AnimationState::FUN_140cade10(uint32_t key, int32_t channel)
{
    float result = 0.0f;
    if (FUN_140604930(this->Graph()->Catalog(), key))
    {
        bool negate = false;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ChannelOverrides mapping;
        if (this->Overrides().Lookup(key, hash, mapping))
        {
            if (channel <= 5)
            {
                const int32_t selection = mapping.channel[channel];
                channel = abs(selection) - 1;
                if (selection < 0)
                    negate = true;
            }
        }

        ChannelValues values =
        {
            { DAT_145c08da0, DAT_145c08da4, DAT_145c08da8 },
            { DAT_145c08da0, DAT_145c08da4, DAT_145c08da8 },
            { DAT_145c08da0, DAT_145c08da4, DAT_145c08da8 }
        };
        FUN_1405b4790(this->Graph(), key, &values);
        switch (channel)
        {
        case 0: result = values.translation.x; break;
        case 1: result = values.translation.y; break;
        case 2: result = values.translation.z; break;
        case 3: result = values.rotation.x; break;
        case 4: result = values.rotation.y; break;
        case 5: result = values.rotation.z; break;
        case 6: result = values.scale.x; break;
        case 7: result = values.scale.y; break;
        case 8: result = values.scale.z; break;
        }
        if (negate)
            result *= -1.0f;
    }
    return result;
}
}   // namespace f4m_140cade10
