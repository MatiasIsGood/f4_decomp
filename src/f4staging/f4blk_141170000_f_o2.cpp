// src/f4staging/f4blk_141170000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14117f020
namespace f4m_14117f020 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_14117f020(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((DAT_145a594fc & 1) == 0)
    {
        DAT_145a594fc |= 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a594f8;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace f4m_14117f020

// @f4 0x14117f090
namespace f4m_14117f090 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int FUN_14108a550(const char*);

void* FUN_14117f090(void* a1, int a2)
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
}   // namespace f4m_14117f090

// @f4 0x14117f100
namespace f4m_14117f100 {
extern "C" {
    extern uint32_t DAT_145a594fc;
    extern uint32_t DAT_145a594f8;
    uint32_t FUN_14108a550(const char* name);
}

struct _Base_14117f100 {
    uint8_t unk00[0xa0];
};

struct _Derived_14117f100 : _Base_14117f100 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_14117f100* Cast_14117f100(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a594fc;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a594fc = guard | 1;
        id = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = id;
    } else {
        id = DAT_145a594f8;
    }
    return (id == typeId && obj) ? (_Derived_14117f100*)((uint8_t*)obj + 0xa0) : 0;
}
}   // namespace f4m_14117f100

// @f4 0x14117f170
namespace f4m_14117f170 {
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

uint32_t FUN_14117c960(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_14117f170(SomeObject* object, uint32_t kind)
{
    if (FUN_14117c960(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_14117f170

// @f4 0x14117f1b0
namespace f4m_14117f1b0 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t FUN_14117ca40(Actor* object, uint32_t typeId);

uint8_t* FUN_14117f1b0(Actor* object, uint32_t typeId)
{
    if (FUN_14117ca40(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace f4m_14117f1b0

// @f4 0x14117f1f0
namespace f4m_14117f1f0 {
int FUN_14117c960(void* a1);

void* FUN_14117f1f0(void* a1, int a2)
{
    int result = FUN_14117c960(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_14117f1f0

// @f4 0x14117f230
namespace f4m_14117f230 {
int FUN_14117ca40(void* a1);

void* FUN_14117f230(void* a1, int a2)
{
    int result = FUN_14117ca40(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_14117f230

// @f4 0x14117f270
namespace f4m_14117f270 {
int FUN_14117c960(void* a1);

void* FUN_14117f270(void* a1, int a2)
{
    int result = FUN_14117c960(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_14117f270

// @f4 0x14117f2b0
namespace f4m_14117f2b0 {
int FUN_14117ca40(void* a1);

void* FUN_14117f2b0(void* a1, int a2)
{
    int result = FUN_14117ca40(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_14117f2b0

// @f4 0x14117f2f0
namespace f4m_14117f2f0 {
struct CombatPathBase
{
    const void* const* vtable;  // 00
    uint8_t unk08[0x38];        // 08
};

struct CombatPathInterface
{
    const void* const* vtable;  // 00
};

struct CombatPathFindValidLocation : CombatPathBase, CombatPathInterface
{
    void* FUN_14117f2f0(uint32_t typeID);
};

uint32_t FUN_14117c960();

// Returns the path interface when the requested type id is this path's own type id, otherwise null.
void* CombatPathFindValidLocation::FUN_14117f2f0(uint32_t typeID)
{
    if (FUN_14117c960() == typeID)
        return static_cast<CombatPathInterface*>(this);
    return 0;
}
}   // namespace f4m_14117f2f0

// @f4 0x14117f330
namespace f4m_14117f330 {
int FUN_14117ca40(void* a1);

void* FUN_14117f330(void* a1, int a2)
{
    int result = FUN_14117ca40(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_14117f330

// @f4 0x14117f370
namespace f4m_14117f370 {
void FUN_140872020();

void FUN_14117f370(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_14117f370

// @f4 0x14117f380
namespace f4m_14117f380 {
void FUN_140872020();

void FUN_14117f380(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_14117f380

// @f4 0x14117f390
namespace f4m_14117f390 {
void FUN_1408720a0();

void FUN_14117f390(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_14117f390

// @f4 0x14117f3a0
namespace f4m_14117f3a0 {
void FUN_1408720a0();

void FUN_14117f3a0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_14117f3a0

// @f4 0x14117f3b0
namespace f4m_14117f3b0 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_14117f3b0() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_14117f3b0

// @f4 0x14117f3f0
namespace f4m_14117f3f0 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_14117f3f0() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_14117f3f0

// @f4 0x14117f430
namespace f4m_14117f430 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_14117f430() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_14117f430

// @f4 0x14117f470
namespace f4m_14117f470 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_14117f470() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_14117f470

// @f4 0x14117f4d0
namespace f4m_14117f4d0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14117f4d0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14117f4d0

// @f4 0x14117f4e0
namespace f4m_14117f4e0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14117f4e0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14117f4e0

// @f4 0x14117f4f0
namespace f4m_14117f4f0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14117f4f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14117f4f0

// @f4 0x14117f500
namespace f4m_14117f500 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14117f500(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14117f500

// @f4 0x14117f510
namespace f4m_14117f510 {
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

void* FUN_14117f510(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14117f510

// @f4 0x14117f520
namespace f4m_14117f520 {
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

void* FUN_14117f520(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14117f520

// @f4 0x14117f530
namespace f4m_14117f530 {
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

void* FUN_14117f530(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14117f530

// @f4 0x14117f540
namespace f4m_14117f540 {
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

void* FUN_14117f540(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14117f540

// @f4 0x14117f550
namespace f4m_14117f550 {
__int64 FUN_14117f550(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14117f550

// @f4 0x14117f560
namespace f4m_14117f560 {
__int64 FUN_14117f560(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14117f560

// @f4 0x14117f570
namespace f4m_14117f570 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14117f570(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14117f570

// @f4 0x14117f580
namespace f4m_14117f580 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_14117f580(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_14117f580

// @f4 0x14117f590
namespace f4m_14117f590 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14117f590(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14117f590

// @f4 0x14117f5a0
namespace f4m_14117f5a0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_14117f5a0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14117f5a0

// @f4 0x14117f5b0
namespace f4m_14117f5b0 {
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

void* FUN_14117f5b0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14117f5b0

// @f4 0x14117f5c0
namespace f4m_14117f5c0 {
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

void* FUN_14117f5c0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_14117f5c0

// @f4 0x14117f5d0
namespace f4m_14117f5d0 {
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

void* FUN_14117f5d0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14117f5d0

// @f4 0x14117f5e0
namespace f4m_14117f5e0 {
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

void* FUN_14117f5e0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14117f5e0

// @f4 0x14117f5f0
namespace f4m_14117f5f0 {
void FUN_14117c960();

void FUN_14117f5f0(void)
{
    FUN_14117c960();
    return;
}
}   // namespace f4m_14117f5f0

// @f4 0x14117f600
namespace f4m_14117f600 {
void FUN_14117ca40();

void FUN_14117f600(void)
{
    FUN_14117ca40();
    return;
}
}   // namespace f4m_14117f600

// @f4 0x14117f610
namespace f4m_14117f610 {
void FUN_14117c960();

void FUN_14117f610(void)
{
    FUN_14117c960();
    return;
}
}   // namespace f4m_14117f610

// @f4 0x14117f620
namespace f4m_14117f620 {
void FUN_14117ca40();

void FUN_14117f620(void)
{
    FUN_14117ca40();
    return;
}
}   // namespace f4m_14117f620

// @f4 0x14117f630
namespace f4m_14117f630 {
void FUN_14117c960();

void FUN_14117f630(void)
{
    FUN_14117c960();
    return;
}
}   // namespace f4m_14117f630

// @f4 0x14117f640
namespace f4m_14117f640 {
void FUN_14117ca40();

void FUN_14117f640(void)
{
    FUN_14117ca40();
    return;
}
}   // namespace f4m_14117f640

// @f4 0x14117f650
namespace f4m_14117f650 {
void FUN_14117c960();

void FUN_14117f650(void)
{
    FUN_14117c960();
    return;
}
}   // namespace f4m_14117f650

// @f4 0x14117f660
namespace f4m_14117f660 {
void FUN_14117ca40();

void FUN_14117f660(void)
{
    FUN_14117ca40();
    return;
}
}   // namespace f4m_14117f660

// @f4 0x14117f670
namespace f4m_14117f670 {
// The cached id and its one-time-init state.  src: reasoned name
extern "C" int DAT_145a5ce58;
extern "C" unsigned int DAT_145a5ce5c;

// Resolves a named policy id.  src: reasoned name
void FUN_141b10470(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Returns the policy record at +0x1E8 when the id matches.
// src: reasoned name
void* FUN_14117f670(void* aObject, int aId)
{
    int id;
    if ((DAT_145a5ce5c & 1) == 0)
    {
        DAT_145a5ce5c |= 1;
        int value = 0;
        FUN_141b10470(&value, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = value;
        id = value;
    }
    else
    {
        id = DAT_145a5ce58;
    }

    if (id == aId && aObject != NULL)
        return (char*)aObject + 0x1E8;
    return NULL;
}
}   // namespace f4m_14117f670

// @f4 0x14117f6f0
namespace f4m_14117f6f0 {
// Cached policy type IDs for the combat pathing templates. Bit 0 of the flags
// word marks that the search-policy ID has been resolved.  src: RTTI owner
extern uint32_t DAT_145a5ce5c;   // flags: bit 1 -> search policy ID resolved
extern int DAT_145a5ce58;        // cached CombatPathingSearchPolicyStandard ID

// Resolves a named pathing policy type into its runtime ID.  src: callee list
void FUN_141b10470(int* outId, const char* policyName, int unused1, int unused2);

// Virtual slot 9 of CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard> (src: RTTI in the pack).  Returns the
// embedded search-policy object when its type ID matches the requested ID.
void* FUN_14117f6f0(void* thisPtr, int requestedId)
{
    int policyId;
    if (!(DAT_145a5ce5c & 1u)) {
        DAT_145a5ce5c |= 1u;
        int resolved = 0;
        FUN_141b10470(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = resolved;
        policyId = resolved;
    } else {
        policyId = DAT_145a5ce58;
    }

    if (policyId != requestedId || !thisPtr)
        return nullptr;

    return (char*)thisPtr + 0x1e8;
}
}   // namespace f4m_14117f6f0

// @f4 0x14117f770
namespace f4m_14117f770 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_14117f770(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a5ce5c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce5c |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce58;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace f4m_14117f770

// @f4 0x14117f7f0
namespace f4m_14117f7f0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* FUN_14117f7f0(SearchPolicyObject* object, int searchPolicy)
{
    int flags = DAT_145a5ce5c;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a5ce5c |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5ce58;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace f4m_14117f7f0

// @f4 0x14117f870
namespace f4m_14117f870 {
extern int DAT_145ad9c70;
extern unsigned char DAT_145ad9c68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beccc0();

void* FUN_14117f870()
{
    if ((DAT_145ad9c70 & 1) == 0)
    {
        DAT_145ad9c70 = DAT_145ad9c70 | 1;
        FUN_141b41d40(DAT_145ad9c68, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142beccc0);
    }
    return DAT_145ad9c68;
}
}   // namespace f4m_14117f870

// @f4 0x14117f8d0
namespace f4m_14117f8d0 {
extern int DAT_145ad9c20;
extern unsigned char DAT_145ad9c18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beccd0();

void* FUN_14117f8d0()
{
    if ((DAT_145ad9c20 & 1) == 0)
    {
        DAT_145ad9c20 = DAT_145ad9c20 | 1;
        FUN_141b41d40(DAT_145ad9c18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beccd0);
    }
    return DAT_145ad9c18;
}
}   // namespace f4m_14117f8d0

// @f4 0x14117f930
namespace f4m_14117f930 {
extern int DAT_145ad9c10;
extern unsigned char DAT_145ad9c08[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becce0();

void* FUN_14117f930()
{
    if ((DAT_145ad9c10 & 1) == 0)
    {
        DAT_145ad9c10 = DAT_145ad9c10 | 1;
        FUN_141b41d40(DAT_145ad9c08, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becce0);
    }
    return DAT_145ad9c08;
}
}   // namespace f4m_14117f930

// @f4 0x14117f990
namespace f4m_14117f990 {
extern int DAT_145ad9c40;
extern unsigned char DAT_145ad9c38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142beccf0();

void* FUN_14117f990()
{
    if ((DAT_145ad9c40 & 1) == 0)
    {
        DAT_145ad9c40 = DAT_145ad9c40 | 1;
        FUN_141b41d40(DAT_145ad9c38, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142beccf0);
    }
    return DAT_145ad9c38;
}
}   // namespace f4m_14117f990

// @f4 0x14117f9f0
namespace f4m_14117f9f0 {
extern int DAT_145ad9c50;
extern unsigned char DAT_145ad9c48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becd00();

void* FUN_14117f9f0()
{
    if ((DAT_145ad9c50 & 1) == 0)
    {
        DAT_145ad9c50 = DAT_145ad9c50 | 1;
        FUN_141b41d40(DAT_145ad9c48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becd00);
    }
    return DAT_145ad9c48;
}
}   // namespace f4m_14117f9f0

// @f4 0x14117fa50
namespace f4m_14117fa50 {
extern int DAT_145ad9c60;
extern unsigned char DAT_145ad9c58[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becd10();

void* FUN_14117fa50()
{
    if ((DAT_145ad9c60 & 1) == 0)
    {
        DAT_145ad9c60 = DAT_145ad9c60 | 1;
        FUN_141b41d40(DAT_145ad9c58, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becd10);
    }
    return DAT_145ad9c58;
}
}   // namespace f4m_14117fa50

// @f4 0x14117fab0
namespace f4m_14117fab0 {
extern int DAT_145ad9c30;
extern unsigned char DAT_145ad9c28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becd20();

void* FUN_14117fab0()
{
    if ((DAT_145ad9c30 & 1) == 0)
    {
        DAT_145ad9c30 = DAT_145ad9c30 | 1;
        FUN_141b41d40(DAT_145ad9c28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becd20);
    }
    return DAT_145ad9c28;
}
}   // namespace f4m_14117fab0

// @f4 0x14117fb10
namespace f4m_14117fb10 {
void FUN_14117d020();

void FUN_14117fb10(void)
{
    FUN_14117d020();
    return;
}
}   // namespace f4m_14117fb10

// @f4 0x14117fb20
namespace f4m_14117fb20 {
void FUN_14117d130();

void FUN_14117fb20(void)
{
    FUN_14117d130();
    return;
}
}   // namespace f4m_14117fb20

// @f4 0x14117fb30
namespace f4m_14117fb30 {
extern "C" uint64_t FUN_14117fb30(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14117fb30

// @f4 0x14117fb50
namespace f4m_14117fb50 {
extern "C" uint64_t FUN_14117fb50(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14117fb50

// @f4 0x14117fb70
namespace f4m_14117fb70 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14117fb70(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14117fb70

// @f4 0x14117ff00
namespace f4m_14117ff00 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void FUN_141b11250(BSTArrayHeapAllocator*);
void FUN_141b10fc0(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);
void FUN_1410cb900(TreeNode*);
TreeBranch* FUN_1410c95a0(TreeBranch*, const char*, TreeNode*);
TreeBranch* FUN_1410c9430(TreeBranch*, TreeBranch*);
TreeBranch* FUN_1410c94c0(TreeBranch*, TreeBranch*);
TreeNode* FUN_1410c94f0(TreeBranch*);
void FUN_1410cb9e0(TreeNode*, TreeNode*);
void FUN_1410c96b0(BehaviorTree*, TreeNode*);
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41fc0(FixedString*, const FixedString*);
void FUN_141b41e60(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(T), 0, false));
}


struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState {
    bool FUN_140daf9c0() const;
    bool FUN_140daf8c0() const;
};
typedef bool (Actor::*ActorTest)() const;
struct ActorExpression { ActorTest test; };
struct ConstantNode : TreeNode { TreeNode* child; int value; };
struct ActorNode : TreeNode { TreeNode* child; ActorExpression expression; };
extern const char DAT_142d73418;
extern const char DAT_142d0bf28;
extern const char DAT_142d73358;
extern const char DAT_142d70568;
extern const char DAT_142d73298;
extern const char DAT_142d69c78;

void FUN_14117ff00(BehaviorTree* tree)
{
    ActorExpression largeActor = { &Actor::FUN_140daf9c0 };
    ActorExpression generalActor = { &Actor::FUN_140daf8c0 };
    TreeNode* navmesh;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d73418;
        navmesh = storage;
    } else {
        navmesh = 0;
    }
    ConstantNode* navmeshValue;
    if (ConstantNode* storage = AllocateNode<ConstantNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d0bf28;
        storage->child = navmesh;
        storage->value = 1;
        navmeshValue = storage;
    } else {
        navmeshValue = 0;
    }
    FixedString navmeshText;
    FUN_141b41fc0(&navmesh->name, FUN_141b41d40(&navmeshText, "Find Valid Navmesh Location"));
    FUN_141b41e60(&navmeshText);
    char navmeshLabel[260];
    FormatTextBuffer(navmeshLabel, sizeof(navmeshLabel), "ValueNode - %s", "Find Valid Navmesh Location");
    TreeBranch navmeshBranch;
    FUN_1410c95a0(&navmeshBranch, navmeshLabel, navmeshValue);
    TreeNode* large;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d73358;
        large = storage;
    } else {
        large = 0;
    }
    ActorNode* largeValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        FUN_1410cb900(storage);
        storage->child = large;
        storage->dispatch = &DAT_142d70568;
        storage->expression = largeActor;
        largeValue = storage;
    } else {
        largeValue = 0;
    }
    FixedString largeText;
    FUN_141b41fc0(&large->name, FUN_141b41d40(&largeText, "Find Valid Large Actor Location"));
    FUN_141b41e60(&largeText);
    char largeLabel[260];
    FormatTextBuffer(largeLabel, sizeof(largeLabel), "ValueNode - %s", "Find Valid Large Actor Location");
    TreeBranch largeBranch;
    FUN_1410c95a0(&largeBranch, largeLabel, largeValue);
    TreeNode* general;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d73298;
        general = storage;
    } else {
        general = 0;
    }
    ActorNode* generalValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        FUN_1410cb900(storage);
        storage->child = general;
        storage->dispatch = &DAT_142d70568;
        storage->expression = generalActor;
        generalValue = storage;
    } else {
        generalValue = 0;
    }
    FixedString generalText;
    FUN_141b41fc0(&general->name, FUN_141b41d40(&generalText, "Find Valid Location"));
    FUN_141b41e60(&generalText);
    char generalLabel[260];
    FormatTextBuffer(generalLabel, sizeof(generalLabel), "ValueNode - %s", "Find Valid Location");
    TreeBranch generalBranch;
    FUN_1410c95a0(&generalBranch, generalLabel, generalValue);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        FUN_1410cb900(storage);
        storage->dispatch = &DAT_142d69c78;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeBranch* branches = FUN_1410c9430(&generalBranch, &largeBranch);
    branches = FUN_1410c9430(branches, &navmeshBranch);
    TreeBranch selectorBranch;
    TreeBranch* root = FUN_1410c94c0(FUN_1410c95a0(&selectorBranch, "Find Valid Location Selector", selector), branches);
    FUN_1410c96b0(tree, FUN_1410c94f0(root));
    selectorBranch.Release();
    generalBranch.Release();
    largeBranch.Release();
    navmeshBranch.Release();
}
}   // namespace f4m_14117ff00
