// src/f4staging/f4blk_140400000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14040b440
namespace f4m_14040b440 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

unsigned __int64 FUN_14008f820(unsigned __int64);
unsigned __int64 FUN_14008f850(unsigned __int64, unsigned int);

unsigned char FUN_14040b440(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_14008f820(apThis->u100);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_14008f850(apThis->u100, 0);
	unsigned __int64 v1 = r1;
	if (apThis->ue0 != auiArg1)
	{
	if (v0 != auiArg1)
	{
	if (v1 != auiArg1)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_14040b440

// @f4 0x14040b4b0
namespace f4m_14040b4b0 {
struct Child_14040b4b0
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
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148(uint8_t value);
};

struct Self_14040b4b0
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
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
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
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual Child_14040b4b0* unk5f0();

    uint64_t unk08_pad; 
    uint32_t flags; 
};

void FUN_140153d90(Self_14040b4b0* self, uint8_t flag);

void FUN_14040b4b0(Self_14040b4b0* self, uint8_t flag)
{
    uint8_t bit = static_cast<uint8_t>(self->flags >> 14);
    if ((bit & 1) == 0 && flag != 0) {
        Child_14040b4b0* child = self->unk5f0();
        if (child != 0) {
            child->unk148(1);
        }
    }
    FUN_140153d90(self, flag);
}
}   // namespace f4m_14040b4b0

// @f4 0x14040b510
namespace f4m_14040b510 {
extern const char DAT_142c4bb83[]; // ""

struct FUN_14040b510_Manager
{
    uint8_t unk0000[0x100d];
    bool    disabled; // 0x100d
};

extern FUN_14040b510_Manager* DAT_1458cf080;

// A form with a name (GetFullName is virtual 0x1d0).
class FUN_14040b510_Named
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void        Unk039();
    virtual const char* GetFullName(); // 0x1d0
};

FUN_14040b510_Named* FUN_14008f820(void* baseForm); // the base form as a named form

// Reasoned: a reference; virtual 0x1c8 reports whether it is deleted/disabled.
class FUN_14040b510_Ref
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual int32_t     IsUnavailable(); // 0x1c8

    const char* FUN_14040b510();

    uint8_t              unk08[0xd8];
    FUN_14040b510_Named* extraName; // 0xe0
    uint8_t              unkE8[0x18];
    void*                baseForm;  // 0x100
};

// The display name: the reference's own name, or its base form's, or "".
const char* FUN_14040b510_Ref::FUN_14040b510()
{
    if (IsUnavailable() == 0 && extraName && DAT_1458cf080 && !DAT_1458cf080->disabled)
    {
        const char* name = extraName->GetFullName();
        if (!name || !*name)
        {
            FUN_14040b510_Named* base = FUN_14008f820(baseForm);
            if (base)
                name = base->GetFullName();
        }
        return name;
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_14040b510

// @f4 0x14040b5b0
namespace f4m_14040b5b0 {
// src: PC_PDB_2019 0x14040b5b0
// TESObjectREFR::GetFormDetailedString: "<type> Form '<editor id>' (<form id>) to <base> in Cell <cell>".

// src: modding community (form type table: one entry per ENUM_FORM_ID, the type name at +8)
struct FORM_ENUM_STRING
{
    unsigned int uiFormType;    // 00
    const char* pFormString;    // 08
    unsigned int uiChunkID;     // 10
};
extern FORM_ENUM_STRING DAT_1436d67d0[];
extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (TESForm vtable slot 26 is GetFormDetailedString, slot 58 GetFormEditorID)
class TESForm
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
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;

    void* pSourceFiles;             // 08
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;        // 1a
};

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char cellBases[0x40 - 0x20];    // 20 TESFullName
    unsigned char cCellFlags;       // 40
    char cellData[0xc8 - 0x41];     // 41
    TESForm* pWorldSpace;           // c8
};

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct OBJ_REFR
{
    float fAngle[4];                // 00
    float fLocation[4];             // 10
    TESForm* pObjectReference;      // 20
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, then BSHandleRefObject, event sinks and interfaces)
class TESObjectREFR : public TESForm
{
public:
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    // slot 190: the cell this reference is saved in (reasoned name)
    virtual TESObjectCELL* GetSaveParentCell() const;

    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;

    char refBases[0xb8 - 0x20];     // 20 BSHandleRefObject, event sinks, interfaces
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
};

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* apDest, size_t auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x14040b5b0
void TESObjectREFR::GetFormDetailedString(char* apDest, unsigned int auiSize) const
{
    char pbasestring[260];
    pbasestring[0] = 0;
    TESForm* pBase = data.pObjectReference;
    if (pBase)
    {
        unsigned int uiFormID = pBase->iFormID;
        const char* pTypeName = DAT_1436d67d0[pBase->cFormType].pFormString;
        FormatTextBuffer(pbasestring, 260, " to %s form '%s' (%08X)", pTypeName, pBase->GetFormEditorID(), uiFormID);
    }

    char pworldstring[260];
    pworldstring[0] = 0;
    TESObjectCELL* pCell = pParentCell ? pParentCell : GetSaveParentCell();
    if (pCell && !pCell->IsInterior() && pCell->pWorldSpace)
    {
        TESForm* pWorld = pCell->pWorldSpace;
        unsigned int uiWorldID = pWorld->iFormID;
        FormatTextBuffer(pworldstring, 260, " in WorldSpace '%s' (%08X)", pWorld->GetFormEditorID(), uiWorldID);
    }

    char cellString[512];
    cellString[0] = 0;
    if (pParentCell)
    {
        pParentCell->GetFormDetailedString(cellString, 512);
    }

    FormatTextBuffer(apDest, auiSize, "%s Form '%s' (%08X)%s in Cell %s", DAT_1436d67d0[cFormType].pFormString,
                     DAT_142c4bb83, iFormID, pbasestring, cellString);
}
}   // namespace f4m_14040b5b0

// @f4 0x14040b730
namespace f4m_14040b730 {
extern "C" {
    void FUN_140089300(void* param1);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint16_t unk_field_31; 
    void* unk_field_0x100;
};

void FUN_14040b730(TargetObject* self) {
    void* arg_rcx = self->unk_field_0x100;
    FUN_140089300(arg_rcx);

    void* vtable = self->vtable;
    int32_t arg_edx = 0x80000000;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace f4m_14040b730

// @f4 0x14040baa0
namespace f4m_14040baa0 {
// A lock taken and released through the two routines.
struct DataLock {
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();
};

// Holds a lock for the length of a scope.
struct DataLockGuard {
    DataLockGuard(DataLock& target) throw() : lock(&target) { lock->FUN_141b10930(); }
    ~DataLockGuard() throw()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    DataLock* lock;
};

struct ExtraDataTable {
    bool FUN_140080710(uint8_t type) const throw();
};

// The extra data attached to a reference, guarded by its lock.
struct ExtraDataList {
    // Whether the list has data of the given type.
    bool HasType(uint8_t type) throw()
    {
        DataLockGuard guard(lock);
        return table.FUN_140080710(type);
    }

    uint64_t unk00;
    ExtraDataTable table;
    uint8_t unk09;
    uint16_t unk0A;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    DataLock lock;
};

struct BaseForm;
const char* FUN_1401599b0(BaseForm* form) throw();

struct Reference {
    bool FUN_14040baa0();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    BaseForm* baseForm;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

// Whether the reference has extra data of type 0x99 or, failing that, its base form has a non-empty text.
bool Reference::FUN_14040baa0()
{
    if (!extraList->HasType(0x99)) {
        const char* text = FUN_1401599b0(baseForm);
        if (!text || *text == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14040baa0

// @f4 0x14040bbf0
namespace f4m_14040bbf0 {
class BGSKeyword;
extern BGSKeyword* DAT_1459d7468;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm;

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESForm
{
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
    virtual bool IsBoundObject() const;
    virtual void v47(); virtual void v48(); virtual void v49();
    virtual void* AsReference() const;
};

class TESObjectREFR : public TESForm
{
public:
    static bool IsAshPile(const TESForm* arForm);

    char pad8[0xe0 - 8];
    TESForm* pBaseObject;
};

// src: PC_PDB_2019 0x14040bbf0
bool TESObjectREFR::IsAshPile(const TESForm* arForm)
{
    const BGSKeywordForm* pKeywords;
    if (arForm->AsReference())
        pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(static_cast<const TESObjectREFR*>(arForm)->pBaseObject);
    else if (arForm->IsBoundObject())
        pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(arForm);
    else
        return false;
    if (!pKeywords)
        return false;
    return static_cast<const IKeywordFormBase*>(pKeywords)->HasKeyword(DAT_1459d7468, 0);
}
}   // namespace f4m_14040bbf0

// @f4 0x14040bc60
namespace f4m_14040bc60 {
// FUN_14040bc60: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_14040bc60 {
    uint64_t unk00;  // 00

    void FUN_1401599b0();
};

struct Object_14040bc60 {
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
    Inner_14040bc60* inner;  // E0

    void FUN_14040bc60();
};

void Object_14040bc60::FUN_14040bc60()
{
    inner->FUN_1401599b0();
}
}   // namespace f4m_14040bc60

// @f4 0x14040bc80
namespace f4m_14040bc80 {
extern void *FUN_14008f820(void *extraData);
// src: reasoned — resolves extra data first and falls back to the base
// reference field.
void *ResolveExtraOrBaseReferenceData(const void *reference) {
  const uint8_t *data = static_cast<const uint8_t *>(reference);
  void *result = FUN_14008f820(*reinterpret_cast<void *const *>(data + 0x100));
  if (!result)
    result = *reinterpret_cast<void *const *>(data + 0xE0);
  return result;
}
}   // namespace f4m_14040bc80

// @f4 0x14040bcb0
namespace f4m_14040bcb0 {
// src: reasoned (stand-in layout)
class TESForm { public: char pad[0x40]; };
class TESObjectCELL : public TESForm { public: char pad2[0x88]; TESForm* pWorld;
    TESForm* GetWorldSpace() { if (*(uint8_t*)((char*)this + 0x40) & 1) return 0; return pWorld; } };
class ExtraDataList { public: TESObjectCELL* GetPersistentCell() const; };
class BGSWorldLocation { public: float x, y, z; TESForm* pSpace; };
class TESObjectREFR {
public:
    char pad[0xb8];
    TESObjectCELL* pParentCell;
    char pad2[0x10];
    float px, py, pz;
    char pad3[0x24];
    ExtraDataList* spExtraList;
    BGSWorldLocation GetWorldLocation() const;
};
static_assert(sizeof(TESForm) == 0x40, "");

// src: PC_PDB_2019 0x14040bcb0
BGSWorldLocation TESObjectREFR::GetWorldLocation() const {
    TESForm* space;
    TESObjectCELL* cell = pParentCell;
    if (cell) {
        space = cell->GetWorldSpace();
        if (!space) space = cell;
    } else {
        TESObjectCELL* pc = spExtraList->GetPersistentCell();
        space = pc ? pc->GetWorldSpace() : 0;
    }
    BGSWorldLocation r;
    r.x = px; r.y = py; r.z = pz; r.pSpace = space;
    return r;
}
}   // namespace f4m_14040bcb0

// @f4 0x14040bd40
namespace f4m_14040bd40 {
// Sets the reference's base object, then marks the reference destructible or not as the object is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESBoundObject)
class TESBoundObject;

bool FUN_14013a2f0(TESBoundObject* object);   // whether an object is destructible

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void FUN_14040bd40(TESBoundObject* object);
    void FUN_140154160(bool destructible);   // marks the reference destructible or not

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

void TESObjectREFR::FUN_14040bd40(TESBoundObject* object)
{
    objectReference = object;
    FUN_140154160(FUN_14013a2f0(object));
}
}   // namespace f4m_14040bd40
