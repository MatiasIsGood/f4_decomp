// src/f4staging/f4blk_140b20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140b28050
namespace f4m_140b28050 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b28050(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b28050

// @f4 0x140b28070
namespace f4m_140b28070 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b28070(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b28070

// @f4 0x140b280a0
namespace f4m_140b280a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b280a0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b280a0

// @f4 0x140b280c0
namespace f4m_140b280c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b280c0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b280c0

// @f4 0x140b28110
namespace f4m_140b28110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b28110(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b28110

// @f4 0x140b28130
namespace f4m_140b28130 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b28130(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b28130

// @f4 0x140b28210
namespace f4m_140b28210 {
// addr: 0x140b28210
// src: PC_PDB_2019 0x140b28210
// src: public symbol name, PC_PDB_2019 0x140b28210

// object returned by the typed form lookup
struct ExamineObject_140b28210;

// captured result slot and target
struct ExamineModRef_140b28210
{
    ExamineObject_140b28210** ppObject;
    void* pTarget;
};

// lambda capture block
struct ExamineModLambda_140b28210
{
    bool* pbSkipFlagged;
    ExamineModRef_140b28210* pRef;
};

// BGSMod::Attachment::Mod
struct ExamineModForm_140b28210
{
    char pad00[0x10];
    unsigned int uiFlags;
};

struct ExamineModData_140b28210
{
    char pad00[6];
    bool bDisabled;
};

ExamineObject_140b28210* FUN_140154b60(ExamineModForm_140b28210* apForm, unsigned int auiType);
void FUN_140b2c3f0(void* apList, void* apTarget);

// <lambda_6d6d9cbf46f7d86caf9d7066ab247924>::operator()
int FUN_140b28210(ExamineModLambda_140b28210* apThis, ExamineModForm_140b28210* arMod, ExamineModData_140b28210* arData)
{
    if (!arData->bDisabled && (!*apThis->pbSkipFlagged || !((unsigned char)(arMod->uiFlags >> 7) & 1)))
    {
        ExamineModRef_140b28210* pRef = apThis->pRef;
        *pRef->ppObject = FUN_140154b60(arMod, 0x41505041);
        ExamineObject_140b28210* pObject = *pRef->ppObject;
        if (pObject)
        {
            FUN_140b2c3f0((char*)pObject + 8, pRef->pTarget);
        }
    }
    return 1;
}
}   // namespace f4m_140b28210

// @f4 0x140b28780
namespace f4m_140b28780 {
uint64_t FUN_140569070(uint32_t kind, uint16_t index);

struct Form {
    // Whether bit 7 of the flags is set.
    bool HasFlag7() const { return (flags >> 7) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint16_t index;
};

struct Extra {
    uint32_t unk00;
    uint16_t unk04;
    bool skip;
};

struct TableEntry {
    uint64_t first;
    uint64_t second;
};

struct Owner {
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
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    TableEntry* table;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint32_t current;
};

// Stops at the first form whose handle is the owner's current table entry and whose flag 7 is clear.
struct MatchCurrent {
    uint32_t operator()(Form* form) const
    {
        uint64_t handle = FUN_140569070(2, form->index);
        if (handle == owner->table[owner->current].second && !form->HasFlag7()) {
            *result = form;
            return 0;
        }
        return 1;
    }

    Owner* owner;
    Form** result;
};

// Passes the forms that are not skipped on to the inner visitor.
struct FilterSkipped {
    uint32_t FUN_140b28780(Form* form, Extra* extra) const;

    bool* skipFlagged;
    MatchCurrent* inner;
};

// Visits one form: skipped entries, and flagged forms when those are excluded, continue the walk (1); otherwise the
// inner visitor decides, returning 0 to stop once it has found its form.
uint32_t FilterSkipped::FUN_140b28780(Form* form, Extra* extra) const
{
    uint32_t result = 1;
    if (!extra->skip && (!*skipFlagged || !form->HasFlag7())) {
        result = (*inner)(form);
    }
    return result;
}
}   // namespace f4m_140b28780

// @f4 0x140b289a0
namespace f4m_140b289a0 {
extern "C" void FUN_140b2dfb0(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t FUN_140b289a0(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    FUN_140b2dfb0(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_140b289a0

// @f4 0x140b28b70
namespace f4m_140b28b70 {
struct Form_140b28b70
{
    char pad00[0x10];
    uint32_t flags;             // 0x10

    bool IsFlag7Set() const { return (flags >> 7) & 1; }
};

struct Info_140b28b70
{
    char pad00[0x6];
    bool skip;                  // 0x06
};

struct Found_140b28b70
{
    char pad00[0x50];
    void* value;                // 0x50
};

struct Visitor_140b28b70
{
    bool* filterFlagged;        // 0x00
    void** target;              // 0x08
};

Found_140b28b70* FUN_1402e8480(Form_140b28b70* form);
void FUN_140b2ddf0(void** target, void* value);

// Visitor: for entries not marked skip (and, when filtering, forms without flag bit 7), passes the found
// value to FUN_140b2ddf0 with a copy of the target. Always continues.
int FUN_140b28b70(Visitor_140b28b70* visitor, Form_140b28b70* form, Info_140b28b70* info)
{
    if (!info->skip)
    {
        if (!*visitor->filterFlagged || !form->IsFlag7Set())
        {
            void** target = visitor->target;
            Found_140b28b70* found = FUN_1402e8480(form);
            if (found)
            {
                void* copy = *target;
                FUN_140b2ddf0(&copy, found->value);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b28b70

// @f4 0x140b28be0
namespace f4m_140b28be0 {
uint64_t FUN_14003ca20(uint32_t);
uint64_t FUN_140154b60(uint64_t, uint32_t, uint64_t);
uint64_t FUN_140b2c3f0(uint64_t, uint64_t);

uint32_t FUN_140b28be0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_14003ca20(value1);
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x6);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value3 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value5);
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
                if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
                    const uint64_t callResult2 = FUN_140154b60(callResult1, 0x41505041, value4);
                    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value8);
                    *reinterpret_cast<uint64_t*>(value10) = callResult2;
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value8);
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
                    if (!(value13 == 0)) {
                        const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value8 + 0x8);
                        const uint64_t callResult3 = FUN_140b2c3f0((value13 + 8), value14);
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t callResult2 = FUN_140154b60(callResult1, 0x41505041, value4);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
            *reinterpret_cast<uint64_t*>(value9) = callResult2;
            const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value7);
            const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
            if (!(value12 == 0)) {
                const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value7 + 0x8);
                const uint64_t callResult3 = FUN_140b2c3f0((value12 + 8), value13);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140b28be0

// @f4 0x140b28c70
namespace f4m_140b28c70 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* FUN_14003ca20(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int FUN_140b23510(TESForm_140333c40* form, uint8_t value, uint8_t);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->FUN_140b23510(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int FUN_140b28c70(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::FUN_140b28c70(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28c70

// @f4 0x140b28d00
namespace f4m_140b28d00 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_140b24ca0(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_140b24ca0(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_140b28d00(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_140b28d00(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28d00

// @f4 0x140b28d90
namespace f4m_140b28d90 {
uint64_t FUN_14003ca20(uint32_t);

struct ObservedLayout2 {
    uint32_t field0;
    uint8_t field4;
    uint8_t field5;
    uint8_t field6;
};

uint32_t FUN_140b28d90(uint64_t arg1, const ObservedLayout2* typed2)
{
    const uint32_t value131 = typed2->field0;
    const uint64_t callResult181 = FUN_14003ca20(value131);
    if (!(callResult181 == 0)) {
        const uint8_t value311 = typed2->field6;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value311 != 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value351);
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value401);
            if (!(value431 == 0)) {
                const uint32_t value481 = *reinterpret_cast<const uint32_t*>(callResult181 + 0x10);
                if (!((static_cast<uint8_t>((value481 >> 7)) & 1) != 0)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                    if (!(callResult181 != value661)) {
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                        const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                        const uint8_t value781 = typed2->field5;
                        if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                            const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                            const uint8_t value911 = typed2->field4;
                            if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                                if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                    const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                    *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                    *reinterpret_cast<uint8_t*>(value1131) = 1;
                                }
                            } else {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        }
                    }
                }
            } else {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                if (!(callResult181 != value661)) {
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                    const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                    const uint8_t value781 = typed2->field5;
                    if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                        const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                        const uint8_t value911 = typed2->field4;
                        if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        } else {
                            const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                            const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                            *reinterpret_cast<uint32_t*>(value1051) = value1091;
                            const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                            *reinterpret_cast<uint8_t*>(value1131) = 1;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b28d90

// @f4 0x140b28e30
namespace f4m_140b28e30 {
// Looks up the object for an id.  src: traced callee
extern "C" void* FUN_14003ca20(uint32_t id);

// The parameter block: an id and two single-byte flags.  src: reasoned name
struct LookupParam {
    uint32_t id;       // 0x00
    uint8_t pad04;     // 0x04
    uint8_t field5;    // 0x05
    uint8_t field6;    // 0x06
};

// A byte flag reached through a chain of pointers.  src: reasoned name
struct FlagByte {
    uint8_t value;  // 0x00
};

// The first link of the chain.  src: reasoned name
struct ChainHead {
    FlagByte* flag;    // 0x00
    void* tail;        // 0x08
};

// The object whose fields are updated once the checks pass.  src: reasoned name
struct ChainTail {
    void** object;       // 0x00
    uint8_t* tag;        // 0x08
    uint32_t* out;       // 0x10
    uint32_t* value;     // 0x18
    uint8_t* result;     // 0x20
};

// The owner holding the chain head.  src: reasoned name
struct ChainOwner {
    ChainHead* head;  // 0x00
};

// The looked-up object: the state word at 0x10 carries the checked bit.
// src: reasoned name
struct LookupObject {
    uint8_t pad00[0x10];
    uint32_t state;  // 0x10
};

// Performs the lookup and copies the result out when the checks pass.
// src: reasoned name
int32_t FUN_140b28e30(ChainOwner* self, LookupParam* param)
{
    LookupObject* object = (LookupObject*)FUN_14003ca20(param->id);
    if (object != NULL) {
        ChainHead* head = self->head;
        if (param->field6 == 0) {
            bool bit = ((object->state >> 7) & 1) != 0;
            if (head->flag->value != 0) {
                if (bit)
                    return 1;
            }

            ChainTail* tail = (ChainTail*)head->tail;
            if (object != (LookupObject*)*tail->object)
                return 1;
            if (param->field5 != *tail->tag)
                return 1;

            *tail->out = *tail->value;
            *tail->result = 1;
        }
    }
    return 1;
}
}   // namespace f4m_140b28e30

// @f4 0x140b28ec0
namespace f4m_140b28ec0 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* FUN_14003ca20(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int FUN_140b256e0(TESForm_140333c40* form, uint8_t value, uint8_t);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->FUN_140b256e0(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int FUN_140b28ec0(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::FUN_140b28ec0(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28ec0

// @f4 0x140b28f50
namespace f4m_140b28f50 {
__int64 FUN_14003ca20(int);

// src: PC_PDB_2019 0x140b28f50 (a lambda's operator(); its type has no name to write here)
int FUN_140b28f50(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1012;
    __int64 v1022;
    __int64 v1021;
    
    unsigned int v1023;
    
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (unsigned int)((int)1);
    v1012 = (__int64)FUN_14003ca20((int)((int)(v1005)));
    
        if (v1012 != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(v1012) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (v1012 == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1006) + 5));
                    if ((unsigned char)*(unsigned char*)((char*)(v1026)) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140b28f50

// @f4 0x140b28fe0
namespace f4m_140b28fe0 {
void* FUN_14003ca20(uint32_t value);
int FUN_140b28780(void* object, void* found, uint32_t* source);

int FUN_140b28fe0(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_140b28780(*object, found, source);
    return 1;
}
}   // namespace f4m_140b28fe0
