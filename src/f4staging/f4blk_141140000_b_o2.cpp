// src/f4staging/f4blk_141140000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14114b4d0
namespace f4m_14114b4d0 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_14114d0e0();

extern "C" uint32_t FUN_14114b4d0()
{
    UnkStruct_1410d8d10* ptr = FUN_14114d0e0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_14114b4d0

// @f4 0x14114b4f0
namespace f4m_14114b4f0 {
// Returns the fixed value 0x10; what the value means is not known yet.
int FUN_14114b4f0()
{
    return 0x10;
}
}   // namespace f4m_14114b4f0

// @f4 0x14114b500
namespace f4m_14114b500 {
void FUN_14114a320();

void FUN_14114b500(void)
{
    FUN_14114a320();
    return;
}
}   // namespace f4m_14114b500

// @f4 0x14114b510
namespace f4m_14114b510 {
void FUN_14114a3b0();

void FUN_14114b510(void)
{
    FUN_14114a3b0();
    return;
}
}   // namespace f4m_14114b510

// @f4 0x14114b520
namespace f4m_14114b520 {
void FUN_14114a440();

void FUN_14114b520(void)
{
    FUN_14114a440();
    return;
}
}   // namespace f4m_14114b520

// @f4 0x14114b530
namespace f4m_14114b530 {
void FUN_14114a4f0();

void FUN_14114b530(void)
{
    FUN_14114a4f0();
    return;
}
}   // namespace f4m_14114b530

// @f4 0x14114b540
namespace f4m_14114b540 {
extern uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct CombatPathDestinationNone {
    uint32_t unk00;
};

struct CombatPathWithNoDestination {
    void* vtable;
    uint8_t pathData[0x100];
    CombatPathDestinationNone destination;
};

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// src: STRING "CombatPathDestinationNone" (returns the destination part when the requested type id matches)
CombatPathDestinationNone* CombatPathDestinationNone_QueryDestination(CombatPathWithNoDestination* path, uint32_t typeId)
{
    if (GetCombatPathDestinationNoneNameID() == typeId && path)
        return &path->destination;
    return 0;
}
}   // namespace f4m_14114b540

// @f4 0x14114b5b0
namespace f4m_14114b5b0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int FUN_14108a550(const char*);

void* FUN_14114b5b0(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_14114b5b0

// @f4 0x14114b620
namespace f4m_14114b620 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_14114b620(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_14114b620

// @f4 0x14114b690
namespace f4m_14114b690 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int FUN_14108a550(const char*);

void* FUN_14114b690(void* a1, int a2)
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 = DAT_145a5ce34 | 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }

    if (DAT_145a5ce30 != a2 || a1 == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(a1) + 0x78;
}
}   // namespace f4m_14114b690

// @f4 0x14114b700
namespace f4m_14114b700 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t FUN_14114a240(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_14114b700(SomeObject* object, uint32_t kind)
{
    if (FUN_14114a240(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_14114b700

// @f4 0x14114b740
namespace f4m_14114b740 {
int FUN_14114a240(void* a1);

void* FUN_14114b740(void* a1, int a2)
{
    int result = FUN_14114a240(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_14114b740

// @f4 0x14114b780
namespace f4m_14114b780 {
int FUN_14114a240(void* a1);

void* FUN_14114b780(void* a1, int a2)
{
    int result = FUN_14114a240(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_14114b780

// @f4 0x14114b7c0
namespace f4m_14114b7c0 {
int FUN_14114a240(void* a1);

void* FUN_14114b7c0(void* a1, int a2)
{
    int result = FUN_14114a240(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_14114b7c0

// @f4 0x14114b800
namespace f4m_14114b800 {
void FUN_140872020();

void FUN_14114b800(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_14114b800

// @f4 0x14114b810
namespace f4m_14114b810 {
void FUN_1408720a0();

void FUN_14114b810(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_14114b810

// @f4 0x14114b820
namespace f4m_14114b820 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_14114b820() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_14114b820

// @f4 0x14114b860
namespace f4m_14114b860 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_14114b860() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_14114b860

// @f4 0x14114b8b0
namespace f4m_14114b8b0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14114b8b0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14114b8b0

// @f4 0x14114b8c0
namespace f4m_14114b8c0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14114b8c0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14114b8c0

// @f4 0x14114b8d0
namespace f4m_14114b8d0 {
struct UnkObject {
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
    void* unk78;
};

void* FUN_14114b8d0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14114b8d0

// @f4 0x14114b8e0
namespace f4m_14114b8e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14114b8e0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14114b8e0

// @f4 0x14114b8f0
namespace f4m_14114b8f0 {
__int64 FUN_14114b8f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14114b8f0

// @f4 0x14114b900
namespace f4m_14114b900 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14114b900(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14114b900

// @f4 0x14114b910
namespace f4m_14114b910 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14114b910(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14114b910

// @f4 0x14114b920
namespace f4m_14114b920 {
struct UnkObject {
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
    void* unk78;
};

void* FUN_14114b920(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14114b920

// @f4 0x14114b930
namespace f4m_14114b930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14114b930(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14114b930

// @f4 0x14114b940
namespace f4m_14114b940 {
void FUN_14114a240();

void FUN_14114b940(void)
{
    FUN_14114a240();
    return;
}
}   // namespace f4m_14114b940

// @f4 0x14114b950
namespace f4m_14114b950 {
void FUN_14114a240();

void FUN_14114b950(void)
{
    FUN_14114a240();
    return;
}
}   // namespace f4m_14114b950

// @f4 0x14114b960
namespace f4m_14114b960 {
void FUN_14114a240();

void FUN_14114b960(void)
{
    FUN_14114a240();
    return;
}
}   // namespace f4m_14114b960

// @f4 0x14114b970
namespace f4m_14114b970 {
void FUN_14114a240();

void FUN_14114b970(void)
{
    FUN_14114a240();
    return;
}
}   // namespace f4m_14114b970

// @f4 0x14114b980
namespace f4m_14114b980 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_14114b980(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_14114b980

// @f4 0x14114ba00
namespace f4m_14114ba00 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_14114ba00(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}
}   // namespace f4m_14114ba00

// @f4 0x14114ba80
namespace f4m_14114ba80 {
extern int DAT_145ad96e0;
extern unsigned char DAT_145ad96d8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec550();

void* FUN_14114ba80()
{
    if ((DAT_145ad96e0 & 1) == 0)
    {
        DAT_145ad96e0 = DAT_145ad96e0 | 1;
        FUN_141b41d40(DAT_145ad96d8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec550);
    }
    return DAT_145ad96d8;
}
}   // namespace f4m_14114ba80

// @f4 0x14114bae0
namespace f4m_14114bae0 {
extern int DAT_145ad9700;
extern unsigned char DAT_145ad96f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec560();

void* FUN_14114bae0()
{
    if ((DAT_145ad9700 & 1) == 0)
    {
        DAT_145ad9700 = DAT_145ad9700 | 1;
        FUN_141b41d40(DAT_145ad96f8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec560);
    }
    return DAT_145ad96f8;
}
}   // namespace f4m_14114bae0

// @f4 0x14114bb40
namespace f4m_14114bb40 {
extern int DAT_145ad96f0;
extern unsigned char DAT_145ad96e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec570();

void* FUN_14114bb40()
{
    if ((DAT_145ad96f0 & 1) == 0)
    {
        DAT_145ad96f0 = DAT_145ad96f0 | 1;
        FUN_141b41d40(DAT_145ad96e8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bec570);
    }
    return DAT_145ad96e8;
}
}   // namespace f4m_14114bb40

// @f4 0x14114bba0
namespace f4m_14114bba0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145ad9610;
extern FixedString DAT_145ad9608;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bec580();

// The node type name, built on first use and released at exit.
const FixedString* FUN_14114bba0()
{
    if (!(DAT_145ad9610 & 1))
    {
        DAT_145ad9610 |= 1;
        FUN_141b41d40(&DAT_145ad9608, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(DAT_142bec580);
    }
    return &DAT_145ad9608;
}
}   // namespace f4m_14114bba0

// @f4 0x14114bc00
namespace f4m_14114bc00 {
extern unsigned char DAT_145ad9698;   // the registered node's storage
extern int DAT_145ad96a0;             // registration-state flags (bit 0 = registered)
extern unsigned char DAT_142bec590;   // argument block passed to the registrar
// The game's existing string literal "CombatBehaviorTreeNodeEvaluateFunction"
// (its .rdata copy; referenced instead of emitting a duplicate).  src: the string content
extern unsigned char DAT_142d0cbf8;

// Placeholder callees (Q9 debt): bound by address, signatures inferred from the call sites.
extern void FUN_141b41d40(unsigned char* out, const char* name);
extern int FUN_142936bcc(void* arg);

void* FUN_14114bc00()
{
    int flags = DAT_145ad96a0;
    unsigned char* result;
    if ((flags & 1) != 0) {
        result = &DAT_145ad9698;
    } else {
        flags |= 1;
        result = &DAT_145ad9698;
        DAT_145ad96a0 = flags;
        FUN_141b41d40(result, (const char*)&DAT_142d0cbf8);
        FUN_142936bcc(&DAT_142bec590);
    }
    return result;
}
}   // namespace f4m_14114bc00

// @f4 0x14114bc60
namespace f4m_14114bc60 {
extern int DAT_145ad9660;
extern unsigned char DAT_145ad9658[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5a0();

void* FUN_14114bc60()
{
    if ((DAT_145ad9660 & 1) == 0)
    {
        DAT_145ad9660 = DAT_145ad9660 | 1;
        FUN_141b41d40(DAT_145ad9658, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bec5a0);
    }
    return DAT_145ad9658;
}
}   // namespace f4m_14114bc60

// @f4 0x14114bcc0
namespace f4m_14114bcc0 {
extern int DAT_145ad96b0;
extern unsigned char DAT_145ad96a8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5b0();

void* FUN_14114bcc0()
{
    if ((DAT_145ad96b0 & 1) == 0)
    {
        DAT_145ad96b0 = DAT_145ad96b0 | 1;
        FUN_141b41d40(DAT_145ad96a8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5b0);
    }
    return DAT_145ad96a8;
}
}   // namespace f4m_14114bcc0

// @f4 0x14114bd20
namespace f4m_14114bd20 {
extern int DAT_145ad9680;
extern unsigned char DAT_145ad9678[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5c0();

void* FUN_14114bd20()
{
    if ((DAT_145ad9680 & 1) == 0)
    {
        DAT_145ad9680 = DAT_145ad9680 | 1;
        FUN_141b41d40(DAT_145ad9678, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5c0);
    }
    return DAT_145ad9678;
}
}   // namespace f4m_14114bd20

// @f4 0x14114bd80
namespace f4m_14114bd80 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145ad9648;
extern uint32_t DAT_145ad9650; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bec5d0();

NodeName* FUN_14114bd80()
{
    if (!(DAT_145ad9650 & 1))
    {
        DAT_145ad9650 |= 1;
        FUN_141b41d40(&DAT_145ad9648, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bec5d0);
    }
    return &DAT_145ad9648;
}
}   // namespace f4m_14114bd80

// @f4 0x14114bde0
namespace f4m_14114bde0 {
extern int DAT_145ad9630;
extern unsigned char DAT_145ad9628[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5e0();

void* FUN_14114bde0()
{
    if ((DAT_145ad9630 & 1) == 0)
    {
        DAT_145ad9630 = DAT_145ad9630 | 1;
        FUN_141b41d40(DAT_145ad9628, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5e0);
    }
    return DAT_145ad9628;
}
}   // namespace f4m_14114bde0

// @f4 0x14114be40
namespace f4m_14114be40 {
extern int DAT_145ad9620;
extern unsigned char DAT_145ad9618[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec5f0();

void* FUN_14114be40()
{
    if ((DAT_145ad9620 & 1) == 0)
    {
        DAT_145ad9620 = DAT_145ad9620 | 1;
        FUN_141b41d40(DAT_145ad9618, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec5f0);
    }
    return DAT_145ad9618;
}
}   // namespace f4m_14114be40

// @f4 0x14114bea0
namespace f4m_14114bea0 {
extern int DAT_145ad9640;
extern unsigned char DAT_145ad9638[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec600();

void* FUN_14114bea0()
{
    if ((DAT_145ad9640 & 1) == 0)
    {
        DAT_145ad9640 = DAT_145ad9640 | 1;
        FUN_141b41d40(DAT_145ad9638, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec600);
    }
    return DAT_145ad9638;
}
}   // namespace f4m_14114bea0

// @f4 0x14114bf00
namespace f4m_14114bf00 {
extern int DAT_145ad96d0;
extern unsigned char DAT_145ad96c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec610();

void* FUN_14114bf00()
{
    if ((DAT_145ad96d0 & 1) == 0)
    {
        DAT_145ad96d0 = DAT_145ad96d0 | 1;
        FUN_141b41d40(DAT_145ad96c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec610);
    }
    return DAT_145ad96c8;
}
}   // namespace f4m_14114bf00

// @f4 0x14114bf60
namespace f4m_14114bf60 {
extern int DAT_145ad9690;
extern unsigned char DAT_145ad9688[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec620();

void* FUN_14114bf60()
{
    if ((DAT_145ad9690 & 1) == 0)
    {
        DAT_145ad9690 = DAT_145ad9690 | 1;
        FUN_141b41d40(DAT_145ad9688, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec620);
    }
    return DAT_145ad9688;
}
}   // namespace f4m_14114bf60

// @f4 0x14114bfc0
namespace f4m_14114bfc0 {
extern int DAT_145ad96c0;
extern unsigned char DAT_145ad96b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec630();

void* FUN_14114bfc0()
{
    if ((DAT_145ad96c0 & 1) == 0)
    {
        DAT_145ad96c0 = DAT_145ad96c0 | 1;
        FUN_141b41d40(DAT_145ad96b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec630);
    }
    return DAT_145ad96b8;
}
}   // namespace f4m_14114bfc0
