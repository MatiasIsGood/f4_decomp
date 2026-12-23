// src/f4staging/f4blk_1410e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1410ee620
namespace f4m_1410ee620 {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* FUN_1410effb0();

unsigned int FUN_1410ee620()
{
	Result0* r0 = FUN_1410effb0();
	return (r0->u18 + 3) & 0xfffffffc;
}
}   // namespace f4m_1410ee620

// @f4 0x1410ee640
namespace f4m_1410ee640 {
void FUN_1410ed4a0();

void FUN_1410ee640(void)
{
    FUN_1410ed4a0();
    return;
}
}   // namespace f4m_1410ee640

// @f4 0x1410ee650
namespace f4m_1410ee650 {
void FUN_1410ed530();

void FUN_1410ee650(void)
{
    FUN_1410ed530();
    return;
}
}   // namespace f4m_1410ee650

// @f4 0x1410ee660
namespace f4m_1410ee660 {
void FUN_1410ed5c0();

void FUN_1410ee660(void)
{
    FUN_1410ed5c0();
    return;
}
}   // namespace f4m_1410ee660

// @f4 0x1410ee670
namespace f4m_1410ee670 {
void FUN_1410ed670();

void FUN_1410ee670(void)
{
    FUN_1410ed670();
    return;
}
}   // namespace f4m_1410ee670

// @f4 0x1410ee680
namespace f4m_1410ee680 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1410ee680(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = DAT_145a5ce34;
    if ((cachedTypeID & 1) == 0)
    {
        DAT_145a5ce34 = cachedTypeID | 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown100;
    return NULL;
}
}   // namespace f4m_1410ee680

// @f4 0x1410ee6f0
namespace f4m_1410ee6f0 {
extern "C" {
    extern uint32_t DAT_145a5ce34;
    extern uint32_t DAT_145a5ce30;
    uint32_t FUN_14108a550(const char* name);
}

struct _Base_1410ee6f0 {
    uint8_t unk00[0xc8];
};

struct _Derived_1410ee6f0 : _Base_1410ee6f0 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_1410ee6f0* Cast_1410ee6f0(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a5ce34;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a5ce34 = guard | 1;
        id = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = id;
    } else {
        id = DAT_145a5ce30;
    }
    return (id == typeId && obj) ? (_Derived_1410ee6f0*)((uint8_t*)obj + 0xc8) : 0;
}
}   // namespace f4m_1410ee6f0

// @f4 0x1410ee760
namespace f4m_1410ee760 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

struct Actor
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1410ee760(Actor* object, uint32_t typeId)
{
    uint32_t cachedTypeId;
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a5ce30;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0a8;
    return NULL;
}
}   // namespace f4m_1410ee760

// @f4 0x1410ee7d0
namespace f4m_1410ee7d0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0x70];
    uint8_t unknown070;
};

extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1410ee7d0(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID = DAT_145a5ce34;
    if ((cachedTypeID & 1) == 0)
    {
        DAT_145a5ce34 = cachedTypeID | 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a5ce30;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown070;
    return NULL;
}
}   // namespace f4m_1410ee7d0

// @f4 0x1410ee840
namespace f4m_1410ee840 {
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

uint32_t FUN_1410ed3c0(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_1410ee840(SomeObject* object, uint32_t kind)
{
    if (FUN_1410ed3c0(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_1410ee840

// @f4 0x1410ee880
namespace f4m_1410ee880 {
int FUN_1410ed3c0(void* a1);

void* FUN_1410ee880(void* a1, int a2)
{
    int result = FUN_1410ed3c0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1410ee880

// @f4 0x1410ee8c0
namespace f4m_1410ee8c0 {
int FUN_1410ed3c0(void* a1);

void* FUN_1410ee8c0(void* a1, int a2)
{
    int result = FUN_1410ed3c0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1410ee8c0

// @f4 0x1410ee900
namespace f4m_1410ee900 {
int FUN_1410ed3c0(void* a1);

void* FUN_1410ee900(void* a1, int a2)
{
    int result = FUN_1410ed3c0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1410ee900

// @f4 0x1410ee940
namespace f4m_1410ee940 {
void FUN_140872020();

void FUN_1410ee940(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1410ee940

// @f4 0x1410ee950
namespace f4m_1410ee950 {
void FUN_1408720a0();

void FUN_1410ee950(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1410ee950

// @f4 0x1410ee960
namespace f4m_1410ee960 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_1410ee960() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1410ee960

// @f4 0x1410ee9a0
namespace f4m_1410ee9a0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1410ee9a0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1410ee9a0

// @f4 0x1410ee9f0
namespace f4m_1410ee9f0 {
// FUN_1410ee9f0: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_1410ee9f0(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_1410ee9f0

// @f4 0x1410eea00
namespace f4m_1410eea00 {
// FUN_1410eea00: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_1410eea00(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_1410eea00

// @f4 0x1410eea10
namespace f4m_1410eea10 {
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

void* FUN_1410eea10(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1410eea10

// @f4 0x1410eea20
namespace f4m_1410eea20 {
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

void* FUN_1410eea20(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1410eea20

// @f4 0x1410eea30
namespace f4m_1410eea30 {
__int64 FUN_1410eea30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1410eea30

// @f4 0x1410eea40
namespace f4m_1410eea40 {
// FUN_1410eea40: qword getter at far offset 0xd0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_1410eea40(void* self) { return *(long long*)((char*)self + 0xd0); }
}   // namespace f4m_1410eea40

// @f4 0x1410eea50
namespace f4m_1410eea50 {
// FUN_1410eea50: qword getter at far offset 0x98.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_1410eea50(void* self) { return *(long long*)((char*)self + 0x98); }
}   // namespace f4m_1410eea50

// @f4 0x1410eea60
namespace f4m_1410eea60 {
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

void* FUN_1410eea60(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1410eea60

// @f4 0x1410eea70
namespace f4m_1410eea70 {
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

void* FUN_1410eea70(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1410eea70

// @f4 0x1410eea80
namespace f4m_1410eea80 {
void FUN_1410ed3c0();

void FUN_1410eea80(void)
{
    FUN_1410ed3c0();
    return;
}
}   // namespace f4m_1410eea80

// @f4 0x1410eea90
namespace f4m_1410eea90 {
void FUN_1410ed3c0();

void FUN_1410eea90(void)
{
    FUN_1410ed3c0();
    return;
}
}   // namespace f4m_1410eea90

// @f4 0x1410eeaa0
namespace f4m_1410eeaa0 {
void FUN_1410ed3c0();

void FUN_1410eeaa0(void)
{
    FUN_1410ed3c0();
    return;
}
}   // namespace f4m_1410eeaa0

// @f4 0x1410eeab0
namespace f4m_1410eeab0 {
void FUN_1410ed3c0();

void FUN_1410eeab0(void)
{
    FUN_1410ed3c0();
    return;
}
}   // namespace f4m_1410eeab0

// @f4 0x1410eeac0
namespace f4m_1410eeac0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData_1410eeac0 {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy_1410eeac0 {
    uint32_t unk00;
};

struct CombatPathRequest_1410eeac0 : CombatPathRequestData_1410eeac0, CombatPathingSearchPolicy_1410eeac0 {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy_1410eeac0* GetSearchPolicy_1410eeac0(CombatPathRequest_1410eeac0* request, uint32_t typeID)
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    CombatPathingSearchPolicy_1410eeac0* policy = 0;
    if (DAT_145a5ce58 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1410eeac0

// @f4 0x1410eeb40
namespace f4m_1410eeb40 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// the path request's data ahead of its search policy base.  src: reasoned
struct CombatPathRequestData_1410eeb40 {
    char data[0x1e0];
};

// the search policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingSearchPolicy_1410eeb40 {
    uint32_t unk00;
};

struct CombatPathRequest_1410eeb40 : CombatPathRequestData_1410eeb40, CombatPathingSearchPolicy_1410eeb40 {
};

// src: reasoned name (returns the "CombatPathingSearchPolicyStandard" base when asked for that type id)
CombatPathingSearchPolicy_1410eeb40* GetSearchPolicy_1410eeb40(CombatPathRequest_1410eeb40* request, uint32_t typeID)
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = hash;
    }
    CombatPathingSearchPolicy_1410eeb40* policy = 0;
    if (DAT_145a5ce58 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1410eeb40

// @f4 0x1410eebd0
namespace f4m_1410eebd0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad8ec0;
extern uint32_t DAT_145ad8ec8;
void FUN_142bebc40();

void FUN_141b41d40(FixedString* name, const char* text);
int FUN_142936bcc(void (*cleanup)());

FixedString* FUN_1410eebd0()
{
    if (!(DAT_145ad8ec8 & 1))
    {
        DAT_145ad8ec8 |= 1;
        FUN_141b41d40(&DAT_145ad8ec0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebc40);
    }
    return &DAT_145ad8ec0;
}
}   // namespace f4m_1410eebd0

// @f4 0x1410eec30
namespace f4m_1410eec30 {
extern int DAT_145ad8e40;
extern unsigned char DAT_145ad8e38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc50();

void* FUN_1410eec30()
{
    if ((DAT_145ad8e40 & 1) == 0)
    {
        DAT_145ad8e40 = DAT_145ad8e40 | 1;
        FUN_141b41d40(DAT_145ad8e38, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bebc50);
    }
    return DAT_145ad8e38;
}
}   // namespace f4m_1410eec30

// @f4 0x1410eec90
namespace f4m_1410eec90 {
extern int DAT_145ad8e30;
extern unsigned char DAT_145ad8e28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc60();

void* FUN_1410eec90()
{
    if ((DAT_145ad8e30 & 1) == 0)
    {
        DAT_145ad8e30 = DAT_145ad8e30 | 1;
        FUN_141b41d40(DAT_145ad8e28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc60);
    }
    return DAT_145ad8e28;
}
}   // namespace f4m_1410eec90

// @f4 0x1410eecf0
namespace f4m_1410eecf0 {
extern int DAT_145ad8e20;
extern unsigned char DAT_145ad8e18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc70();

void* FUN_1410eecf0()
{
    if ((DAT_145ad8e20 & 1) == 0)
    {
        DAT_145ad8e20 = DAT_145ad8e20 | 1;
        FUN_141b41d40(DAT_145ad8e18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc70);
    }
    return DAT_145ad8e18;
}
}   // namespace f4m_1410eecf0

// @f4 0x1410eed50
namespace f4m_1410eed50 {
extern int DAT_145ad8e80;
extern unsigned char DAT_145ad8e78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc80();

void* FUN_1410eed50()
{
    if ((DAT_145ad8e80 & 1) == 0)
    {
        DAT_145ad8e80 = DAT_145ad8e80 | 1;
        FUN_141b41d40(DAT_145ad8e78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc80);
    }
    return DAT_145ad8e78;
}
}   // namespace f4m_1410eed50

// @f4 0x1410eedb0
namespace f4m_1410eedb0 {
extern int DAT_145ad8e70;
extern unsigned char DAT_145ad8e68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc90();

void* FUN_1410eedb0()
{
    if ((DAT_145ad8e70 & 1) == 0)
    {
        DAT_145ad8e70 = DAT_145ad8e70 | 1;
        FUN_141b41d40(DAT_145ad8e68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc90);
    }
    return DAT_145ad8e68;
}
}   // namespace f4m_1410eedb0

// @f4 0x1410eee10
namespace f4m_1410eee10 {
extern uint32_t DAT_145ad8e60; // initialization guard bits
extern BSFixedString DAT_145ad8e58;

void FUN_141b41d40(BSFixedString* str, const char* text);
void DAT_142bebca0();
int FUN_142936bcc(void (*function)());

// Returns the shared type name string of combat behavior tree object nodes.  src: STRING "CombatBehaviorTreeNodeObject"
BSFixedString* FUN_1410eee10()
{
    if (!(DAT_145ad8e60 & 1)) {
        DAT_145ad8e60 |= 1;
        FUN_141b41d40(&DAT_145ad8e58, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bebca0);
    }
    return &DAT_145ad8e58;
}
}   // namespace f4m_1410eee10

// @f4 0x1410eee70
namespace f4m_1410eee70 {
extern int DAT_145ad8e50;
extern unsigned char DAT_145ad8e48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebcb0();

void* FUN_1410eee70()
{
    if ((DAT_145ad8e50 & 1) == 0)
    {
        DAT_145ad8e50 = DAT_145ad8e50 | 1;
        FUN_141b41d40(DAT_145ad8e48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebcb0);
    }
    return DAT_145ad8e48;
}
}   // namespace f4m_1410eee70

// @f4 0x1410eeed0
namespace f4m_1410eeed0 {
extern int DAT_145ad8e90;
extern unsigned char DAT_145ad8e88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebcc0();

void* FUN_1410eeed0()
{
    if ((DAT_145ad8e90 & 1) == 0)
    {
        DAT_145ad8e90 = DAT_145ad8e90 | 1;
        FUN_141b41d40(DAT_145ad8e88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebcc0);
    }
    return DAT_145ad8e88;
}
}   // namespace f4m_1410eeed0

// @f4 0x1410eef30
namespace f4m_1410eef30 {
void FUN_1410ed720();

void FUN_1410eef30(void)
{
    FUN_1410ed720();
    return;
}
}   // namespace f4m_1410eef30

// @f4 0x1410eef40
namespace f4m_1410eef40 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextAvoidThreat {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410eef40
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Function)();
}
}   // namespace f4m_1410eef40

// @f4 0x1410eefa0
namespace f4m_1410eefa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* __restrict m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x170];
    Object3* m170; // +0x170
};

struct Object3
{
    uint8_t pad0[0xc0];
    float mc0; // +0xc0
    char padc4[0x7c];
    int m140; // +0x140
};

struct Object4
{
    int8_t pad0[0x10u];
    uint8_t m10; // +0x10
};

extern float DAT_143722ec8;
extern float DAT_143722f40;
extern void* __restrict DAT_1458d3478;
float FUN_1410a8f90(void*, void*, void*, float, float, float, float) throw();
bool FUN_1410eefa0(Object* __restrict apArg1, Object4* __restrict apArg2)
{
    uint32_t tmp;
    float value2;
    value2 = (&apArg1->m0->m170->mc0)[0];
    tmp = (&apArg1->m0->m170->m140)[0];
    float score = FUN_1410a8f90(DAT_1458d3478, &tmp, &apArg2->m10, value2, (&apArg1->mc)[0], 0.0f, DAT_143722f40);
    float threshold = DAT_143722ec8 * (&apArg1->m8)[0];
    return threshold > score;
}
}   // namespace f4m_1410eefa0
