// src/f4staging/f4blk_142200000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142209000
namespace f4m_142209000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct InteractiveObject
{
    struct FillTabableParams
    {
        uint8_t unknown000[1];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual InteractiveObject* unknown028();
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
    virtual void unknown0b0(FillTabableParams* params);
};

struct DisplayObjContainer
{
    uint32_t slots[1];
    uint8_t unknown004[0x69];
    uint8_t tabIndex;
};

}}

void FUN_142209000(Scaleform::GFx::DisplayObjContainer* object,
                   Scaleform::GFx::InteractiveObject::FillTabableParams* params)
{
    uint8_t count = object->tabIndex;
    if (count == 0)
        return;
    Scaleform::GFx::InteractiveObject* parent =
        ((Scaleform::GFx::InteractiveObject*)&object->slots[count])->unknown028();
    parent->unknown0b0(params);
}
}   // namespace f4m_142209000

// @f4 0x142209040
namespace f4m_142209040 {
// src: PC_PDB_2019 0x142209040

namespace Scaleform {
namespace GFx {

class MovieDefRootNode;

class DisplayObject
{
public:
    unsigned char mObject[0x38];   // 0x00
    DisplayObject* pParent;        // 0x38
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned char mInteractive[0x2a];   // 0x40
    unsigned short Flags;               // 0x6a
};

class DisplayList
{
public:
    unsigned char mList[0x30];
};

class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* FindRootNode() const;

    unsigned char mContainer[0x68];   // 0x70
    DisplayList mDisplayList;         // 0xd8
    MovieDefRootNode* pRootNode;      // 0x108
};

MovieDefRootNode* DisplayObjContainer::FindRootNode() const
{
    const DisplayObjContainer* p = this;

    while (p)
    {
        bool bRoot = (p->Flags >> 9) & 1;
        const DisplayObjContainer* pRoot = bRoot ? p : 0;
        if (pRoot && pRoot->pRootNode)
            return pRoot->pRootNode;
        p = (const DisplayObjContainer*)p->pParent;
    }
    return 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142209040

// @f4 0x142209080
namespace f4m_142209080 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1422054c0(void*, void*);

void FUN_142209080(Object* apArg1)
{
    FUN_1422054c0(&apArg1->md8, apArg1);
}
}   // namespace f4m_142209080

// @f4 0x142209090
namespace f4m_142209090 {
// src: PC_PDB_2019 0x142209090

namespace Scaleform
{
namespace GFx
{
class AvmDisplayObjContainerBase;

class DisplayObjContainer
{
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();

    virtual AvmDisplayObjContainerBase* GetAvmDispContainer();

private:
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

Scaleform::GFx::AvmDisplayObjContainerBase* Scaleform::GFx::DisplayObjContainer::GetAvmDispContainer()
{
    DisplayObjContainer* target = (DisplayObjContainer*)((char*)this + 4 * (size_t)m_dispatchSlot);
    return target->GetAvmDispContainer();
}
}   // namespace f4m_142209090

// @f4 0x1422090a0
namespace f4m_1422090a0 {
// FUN_1422090a0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422090a0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422090a0

// @f4 0x1422090b0
namespace f4m_1422090b0 {
extern uint64_t FUN_142205de0(uint64_t);

uint64_t FUN_1422090b0(int64_t argument1)
{
  int64_t value1;

  value1 = FUN_142205de0((uint64_t)((int64_t *)(argument1 + 0xd8)));
  if (value1 == -1) {
    return 0;
  }
  return *(uint64_t *)(*(int64_t *)(argument1 + 0xd8) + value1 * 0x10);
}
}   // namespace f4m_1422090b0

// @f4 0x1422090f0
namespace f4m_1422090f0 {
struct Table_1422090f0
{
    uint8_t unk00[0xd8];
    void** items;      
    uint64_t count;    
};

void* FUN_1422090f0(const Table_1422090f0* table, uint32_t index)
{
    uint64_t i = index;
    if (i >= table->count)
        return 0;
    return table->items[i * 2];
}
}   // namespace f4m_1422090f0

// @f4 0x1422092b0
namespace f4m_1422092b0 {
struct Object_1422092b0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Intermediate_1422092b0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
};

struct Result_1422092b0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Dispatch_1422092b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual void unk1D8();
    virtual void unk1E0();
    virtual void unk1E8();
    virtual void unk1F0();
    virtual void unk1F8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    void* result;
};

struct Holder_1422092b0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* primary;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* unk6E0;
    void* unk6E8;
    void* unk6F0;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7A0;
    void* unk7A8;
    void* unk7B0;
    void* unk7B8;
    void* unk7C0;
    void* unk7C8;
    void* unk7D0;
    void* unk7D8;
    void* unk7E0;
    void* unk7E8;
    void* unk7F0;
    void* unk7F8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8A0;
    void* unk8A8;
    void* unk8B0;
    void* unk8B8;
    void* unk8C0;
    void* unk8C8;
    void* unk8D0;
    void* unk8D8;
    void* unk8E0;
    void* unk8E8;
    void* unk8F0;
    void* unk8F8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9A0;
    void* unk9A8;
    void* unk9B0;
    void* unk9B8;
    void* unk9C0;
    void* unk9C8;
    void* unk9D0;
    void* unk9D8;
    void* unk9E0;
    void* unk9E8;
    void* unk9F0;
    void* unk9F8;
    void* unkA00;
    void* unkA08;
    void* unkA10;
    void* unkA18;
    void* unkA20;
    void* unkA28;
    void* unkA30;
    void* unkA38;
    void* unkA40;
    void* unkA48;
    void* unkA50;
    void* unkA58;
    void* unkA60;
    void* unkA68;
    void* unkA70;
    void* unkA78;
    void* unkA80;
    void* unkA88;
    void* unkA90;
    void* unkA98;
    void* unkAA0;
    void* unkAA8;
    void* unkAB0;
    void* unkAB8;
    void* unkAC0;
    void* unkAC8;
    void* unkAD0;
    void* unkAD8;
    void* unkAE0;
    void* unkAE8;
    void* unkAF0;
    void* unkAF8;
    void* unkB00;
    void* unkB08;
    void* unkB10;
    void* unkB18;
    void* unkB20;
    void* unkB28;
    void* unkB30;
    void* unkB38;
    void* unkB40;
    void* unkB48;
    void* unkB50;
    void* unkB58;
    void* unkB60;
    void* unkB68;
    void* unkB70;
    void* unkB78;
    void* unkB80;
    void* unkB88;
    void* unkB90;
    void* unkB98;
    void* unkBA0;
    void* unkBA8;
    void* unkBB0;
    void* unkBB8;
    void* unkBC0;
    void* unkBC8;
    void* unkBD0;
    void* unkBD8;
    void* unkBE0;
    void* unkBE8;
    void* unkBF0;
    void* unkBF8;
    void* unkC00;
    void* unkC08;
    void* unkC10;
    void* unkC18;
    void* unkC20;
    void* unkC28;
    void* unkC30;
    void* unkC38;
    void* unkC40;
    void* unkC48;
    void* unkC50;
    void* unkC58;
    void* unkC60;
    void* unkC68;
    void* unkC70;
    void* unkC78;
    void* unkC80;
    void* unkC88;
    void* unkC90;
    void* unkC98;
    void* unkCA0;
    void* unkCA8;
    void* unkCB0;
    void* unkCB8;
    void* unkCC0;
    void* unkCC8;
    void* unkCD0;
    void* unkCD8;
    void* unkCE0;
    void* unkCE8;
    void* unkCF0;
    void* unkCF8;
    void* unkD00;
    void* unkD08;
    void* unkD10;
    void* unkD18;
    void* unkD20;
    void* unkD28;
    void* unkD30;
    void* unkD38;
    void* unkD40;
    void* unkD48;
    void* unkD50;
    void* unkD58;
    void* unkD60;
    void* unkD68;
    void* unkD70;
    void* unkD78;
    void* unkD80;
    void* unkD88;
    void* unkD90;
    void* unkD98;
    void* unkDA0;
    void* unkDA8;
    void* unkDB0;
    void* unkDB8;
    void* unkDC0;
    void* unkDC8;
    void* unkDD0;
    void* unkDD8;
    void* unkDE0;
    void* unkDE8;
    void* unkDF0;
    void* unkDF8;
    void* unkE00;
    void* unkE08;
    void* unkE10;
    void* unkE18;
    void* unkE20;
    void* unkE28;
    void* unkE30;
    void* unkE38;
    void* unkE40;
    void* unkE48;
    void* unkE50;
    void* unkE58;
    void* unkE60;
    void* unkE68;
    void* unkE70;
    void* unkE78;
    void* unkE80;
    void* unkE88;
    void* unkE90;
    void* unkE98;
    void* unkEA0;
    void* unkEA8;
    void* unkEB0;
    void* unkEB8;
    void* unkEC0;
    void* unkEC8;
    void* unkED0;
    void* unkED8;
    void* unkEE0;
    void* unkEE8;
    void* unkEF0;
    void* unkEF8;
    void* unkF00;
    void* unkF08;
    void* unkF10;
    void* unkF18;
    void* unkF20;
    void* unkF28;
    void* unkF30;
    void* unkF38;
    void* unkF40;
    void* unkF48;
    void* unkF50;
    void* unkF58;
    void* unkF60;
    void* unkF68;
    void* unkF70;
    void* unkF78;
    void* unkF80;
    void* unkF88;
    void* unkF90;
    void* unkF98;
    void* unkFA0;
    void* unkFA8;
    void* unkFB0;
    void* unkFB8;
    void* unkFC0;
    void* unkFC8;
    void* unkFD0;
    void* unkFD8;
    void* unkFE0;
    void* unkFE8;
    void* unkFF0;
    void* unkFF8;
};

void* FUN_1422092b0(Holder_1422092b0* holder)
{
    Object_1422092b0* primary = (Object_1422092b0*)holder->primary;
    if (primary != 0)
        return ((Result_1422092b0*)primary)->unk38;

    void* dispatch = holder->unk38;
    if (dispatch == 0)
    {
        Intermediate_1422092b0* intermediate = (Intermediate_1422092b0*)holder->unk20;
        Holder_1422092b0* next = (Holder_1422092b0*)intermediate->unk10;
        Intermediate_1422092b0* target = (Intermediate_1422092b0*)next->unk78;
        return target->unk38;
    }

    Dispatch_1422092b0* object = (Dispatch_1422092b0*)dispatch;
    void (**vtable)(Dispatch_1422092b0*);
    vtable = *(void (***)(Dispatch_1422092b0*))object;
    return ((void* (*)(Dispatch_1422092b0*))vtable[0x43])(object);
}
}   // namespace f4m_1422092b0

// @f4 0x1422092f0
namespace f4m_1422092f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp, DisplayObjContainer::GetIdAtDepth
// src: PC_PDB_2019 0x1422092f0

namespace Scaleform {
namespace GFx {

typedef size_t UPInt;
const UPInt SF_MAX_UPINT = ~(UPInt)0;

class DisplayObjectBase;

class ResourceId {
public:
    unsigned long Id;
    ResourceId() : Id(0x40000) {}
    ResourceId(const ResourceId& src) : Id(src.Id) {}
};

class DisplayEntry {
public:
    DisplayObjectBase* pObject;
    uint64_t unk08;
    DisplayObjectBase* GetDisplayObject() const { return pObject; }
};

class DisplayList {
public:
    DisplayEntry* DisplayObjectArray;
    UPInt GetDisplayIndex(int depth) const;   // FUN_142205de0
    DisplayObjectBase* GetDisplayObject(UPInt index) const { return DisplayObjectArray[index].GetDisplayObject(); }
};

class DisplayObjectBase {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    ResourceId Id;
    ResourceId GetId() const { return Id; }
};

class DisplayObjContainer {
public:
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
    DisplayObjectBase* GetCharacterAtDepth(int depth)
    {
        DisplayList* plist = &mDisplayList;
        UPInt index = plist->GetDisplayIndex(depth);
        if (index == SF_MAX_UPINT)
            return 0;
        return plist->GetDisplayObject(index);
    }
    ResourceId GetIdAtDepth(int depth);
    DisplayList mDisplayList;
};

}  // namespace GFx
}  // namespace Scaleform

Scaleform::GFx::ResourceId Scaleform::GFx::DisplayObjContainer::GetIdAtDepth(int depth)
{
    DisplayObjectBase* pch = GetCharacterAtDepth(depth);
    return pch ? pch->GetId() : ResourceId();
}
}   // namespace f4m_1422092f0

// @f4 0x142209cc0
namespace f4m_142209cc0 {
namespace Scaleform { namespace GFx {

struct NodeData
{
    char pad[0xa];
    unsigned short Flags;       // 0x0a
    bool Is3D() const { return (Flags >> 9) & 1; }
};

struct NodeEntry
{
    char data[56];
};

struct NodePage
{
    char pad00[0x20];
    NodeData** pTable;          // 0x20
    char pad28[0x38 - 0x28];
    NodeEntry Entries[1];       // 0x38
};

class DisplayObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual bool Has3D();       // 0x70
};

struct DisplayEntry
{
    DisplayObject* pObject;
    void* pad;
};

class DisplayObjContainer : public DisplayObject
{
public:
    virtual bool Has3D();

    char pad[0x48 - 8];
    NodeEntry* pNode;           // 0x48
    char pad50[0xd8 - 0x50];
    DisplayEntry* pEntries;     // 0xd8
    unsigned __int64 Count;     // 0xe0
};

// src: PC_PDB_2019 0x142209cc0
bool DisplayObjContainer::Has3D()
{
    if (pNode)
    {
        NodePage* page = (NodePage*)((unsigned __int64)pNode & ~0xfffULL);
        unsigned index = (unsigned)(pNode - page->Entries);
        if (page->pTable[(unsigned __int64)index + 5]->Is3D())
            return true;
    }
    unsigned __int64 count = Count;
    for (unsigned __int64 i = 0; i < count; ++i)
    {
        DisplayObject* child = pEntries[i].pObject;
        if (child && child->Has3D())
            return true;
    }
    return false;
}

} }
}   // namespace f4m_142209cc0

// @f4 0x142209dc0
namespace f4m_142209dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1421e84a0(void*);
void FUN_142206b80(void*, void*, void*);

void FUN_142209dc0(Object* apArg1, void* apArg2)
{
    FUN_142206b80(&apArg1->md8, apArg1, apArg2);
    FUN_1421e84a0(apArg1);
}
}   // namespace f4m_142209dc0

// @f4 0x142209df0
namespace f4m_142209df0 {
namespace Scaleform { namespace GFx {

class MovieNode_142209df0 {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual bool CheckFlag();                   // 0x2c0
};

struct MovieLink_142209df0 {
    char pad00[0x50];
    MovieNode_142209df0* pMovie;                // 0x50
};

struct MovieOwner_142209df0 {
    char pad00[0x10];
    MovieLink_142209df0* pLink;                 // 0x10
};

class InteractiveObject {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual int GetPlayListMode(bool flag);     // 0x338
    void AddToOptimizedPlayList();

    char pad08[0x18];
    MovieOwner_142209df0* pOwner;               // 0x20
    char pad28[0xb8 - 0x28];
    uint32_t Flags;                             // 0xb8
    char padbc[2];
    uint16_t LastIndex;                         // 0xbe

    bool GetFlagA() const { return (Flags >> 21) & 1; }
    bool GetFlagB() const { return (Flags >> 22) & 1; }
};

namespace AS3 { void FUN_1422040a0(InteractiveObject* object); }

class DisplayObjContainer : public InteractiveObject {
public:
    virtual void OnInsertionAsLevel(int level);
};

// src: PC_PDB_2019 0x142209df0
void DisplayObjContainer::OnInsertionAsLevel(int level)
{
    if (level == 0)
    {
        Flags |= 0x180;
    }
    else if (level > 0)
    {
        MovieNode_142209df0* movie = pOwner->pLink->pMovie;
        if (movie)
        {
            if (movie->CheckFlag())
            {
                Flags |= 0x180;
            }
            else
            {
                Flags &= ~0x80;
                Flags |= 0x100;
            }
        }
    }
    AS3::FUN_1422040a0(this);
    int mode = GetPlayListMode((GetFlagA() && !GetFlagB()));
    switch (mode)
    {
    case -1:
        Flags |= 0x400000;
        break;
    case 1:
        AddToOptimizedPlayList();
        break;
    }
    LastIndex = 0xffff;
}

}}
}   // namespace f4m_142209df0
