// src/f4staging/f4blk_140720000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14072c080
namespace f4m_14072c080 {
extern "C" void FUN_14072d830(const void* source, void* dest);

// A copyable record with a small payload and a sub-object in the middle.
// src: reasoned name
struct CopiedRecord
{
    uint8_t m_auGap00[8];        // 0x00
    void* m_pField08;            // 0x08
    uint32_t m_uiField10;        // 0x10
    uint32_t m_uiField14;        // 0x14
    uint8_t m_auField18[0x18];   // 0x18
    uint8_t m_ucField30;         // 0x30
    uint8_t m_ucField31;         // 0x31
};

// src: reasoned name — copies the payload and then the sub-object at 0x18.
void CopyRecord(CopiedRecord* self, const CopiedRecord* other)
{
    self->m_pField08 = other->m_pField08;
    self->m_uiField10 = other->m_uiField10;
    self->m_uiField14 = other->m_uiField14;
    FUN_14072d830(other->m_auField18, self->m_auField18);
    self->m_ucField30 = other->m_ucField30;
    self->m_ucField31 = other->m_ucField31;
}
}   // namespace f4m_14072c080

// @f4 0x14072c0d0
namespace f4m_14072c0d0 {
struct Arg1;
struct Object;

struct Member18_Arg1
{
	char data[0x18];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Arg1 k18;
	unsigned char u30;
	unsigned char u31;
};

struct Member18_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	Member18_Object k18;
	unsigned char u30;
	unsigned char u31;
};

unsigned char FUN_14072da30(void*, void*, Arg1*);

unsigned char FUN_14072c0d0(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	if (apThis->u30 == (unsigned char)apArg1->u30)
	{
	if (apThis->u8 == apArg1->u8)
	{
	if (apThis->u31 == (unsigned char)apArg1->u31)
	{
	if (apThis->u10 == apArg1->u10)
	{
	if (apThis->u14 == apArg1->u14)
	{
	unsigned char r0 = FUN_14072da30(&apArg1->k18, &apThis->k18, apArg1);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_14072c0d0

// @f4 0x14072c140
namespace f4m_14072c140 {
enum ScriptFunction {
    FunctionBase = 0x1000,
    LastFunction = 0x1331,
    FUNCTION_GET_DISTANCE = 0x1001,
    FUNCTION_GET_STAGE = 0x103a,
    FUNCTION_GET_STAGE_DONE = 0x103b,
    FUNCTION_IS_RAINING = 0x103e,
    FUNCTION_GET_IS_CREATURE = 0x1040,
    FUNCTION_GET_IN_CELL = 0x1043,
    FUNCTION_GET_IS_CLASS = 0x1044,
    FUNCTION_GET_IS_RACE = 0x1045,
    FUNCTION_GET_IS_SEX = 0x1046,
    FUNCTION_GET_IN_FACTION = 0x1047,
    FUNCTION_GET_IS_ID = 0x1048,
    FUNCTION_GET_ALERT = 0x105b,
    FUNCTION_IS_TORCH_OUT = 0x1066,
    FUNCTION_IS_SHIELD_OUT = 0x1067,
    FUNCTION_IS_FACING_UP = 0x106a,
    FUNCTION_GET_KNOCKED_STATE = 0x106b,
    FUNCTION_IS_WAITING = 0x106f,
    FUNCTION_IS_IDLE_PLAYING = 0x1070,
    FUNCTION_GET_IS_USED_ITEM_TYPE = 0x10f7,
    FUNCTION_GET_SCENE_ACTIVE = 0x10f8,
    FUNCTION_IS_WEAPON_OUT = 0x1107,
    FUNCTION_GET_IN_WORLDSPACE = 0x1136,
    FUNCTION_IS_FURN_ENTRYTYPE = 0x11b7,
    FUNCTION_IS_SCENE_ACTION_COMPLETE = 0x1226,
    FUNCTION_IS_FURN_EXITTYPE = 0x127d,
};

struct FunctionData {
    unsigned short function;
    void* parameters[2];
};
struct ConditionItemData {
    union { void* global; float value; };
    unsigned runOnRef, dataID;
    FunctionData functionData;
    signed char flags;
    unsigned char object;

    bool UsesGlobal() const { return ((unsigned(flags) >> 2) & 1) != 0; }
    void SetComparison(unsigned mode, float number) {
        flags = static_cast<signed char>((flags & 31) | (mode << 5));
        if (!UsesGlobal()) value = number;
    }
};
class TESConditionItem {
public:
    TESConditionItem* next;
    ConditionItemData data;
    void SetFunction(int command);
};

// src: reasoned from the script command range and condition-item layout
void TESConditionItem::SetFunction(int command) {
    int index = command;
    if (command >= FunctionBase && command <= LastFunction)
        index = command - FunctionBase;
    else if (command >= 0 && command <= LastFunction - FunctionBase)
        command += FunctionBase;
    if (index < 0 || index > LastFunction - FunctionBase) return;
    memset(&data.functionData, 0, sizeof(data.functionData));
    data.functionData.function = static_cast<unsigned short>(index);
    switch (command) {
    case FUNCTION_GET_DISTANCE:
        data.SetComparison(4, 100.0f);
        break;
    case FUNCTION_GET_KNOCKED_STATE:
        data.SetComparison(1, 0.0f);
        break;
    case FUNCTION_GET_IS_USED_ITEM_TYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(43);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_IS_FURN_ENTRYTYPE:
    case FUNCTION_IS_FURN_EXITTYPE:
        data.functionData.parameters[0] = reinterpret_cast<void*>(1);
        data.SetComparison(0, 1.0f);
        break;
    case FUNCTION_GET_STAGE:
    case FUNCTION_GET_STAGE_DONE:
    case FUNCTION_IS_RAINING:
    case FUNCTION_GET_IS_CREATURE:
    case FUNCTION_GET_IN_CELL:
    case FUNCTION_GET_IS_CLASS:
    case FUNCTION_GET_IS_RACE:
    case FUNCTION_GET_IS_SEX:
    case FUNCTION_GET_IN_FACTION:
    case FUNCTION_GET_IS_ID:
    case FUNCTION_GET_ALERT:
    case FUNCTION_IS_TORCH_OUT:
    case FUNCTION_IS_SHIELD_OUT:
    case FUNCTION_IS_FACING_UP:
    case FUNCTION_IS_WAITING:
    case FUNCTION_IS_IDLE_PLAYING:
    case FUNCTION_GET_SCENE_ACTIVE:
    case FUNCTION_IS_WEAPON_OUT:
    case FUNCTION_GET_IN_WORLDSPACE:
    case FUNCTION_IS_SCENE_ACTION_COMPLETE:
        data.SetComparison(0, 1.0f);
        break;
    }
}
}   // namespace f4m_14072c140

// @f4 0x14072c360
namespace f4m_14072c360 {
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;            // 0x30
};

void FUN_14072c360(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 1) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 2;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~2;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace f4m_14072c360

// @f4 0x14072c3b0
namespace f4m_14072c3b0 {
// The owner.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* volatile m_p20;  // 0x20
    void* volatile m_p28;  // 0x28
    char m_b30;   // 0x30
};

// Sets or clears the third state bit and resets the two pointers.
// src: reasoned name
void FUN_14072c3b0(Self* self, unsigned char a2)
{
    int flags = self->m_b30;
    unsigned char bit = (unsigned char)(((unsigned int)flags >> 3) & 1);
    if (a2 == bit)
        return;

    if (a2)
    {
        flags |= 8;
        self->m_b30 = (char)flags;
        self->m_p20 = NULL;
        self->m_p28 = NULL;
        return;
    }

    flags &= ~8;
    self->m_b30 = (char)flags;
    self->m_p20 = NULL;
    self->m_p28 = NULL;
}
}   // namespace f4m_14072c3b0

// @f4 0x14072c400
namespace f4m_14072c400 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x20];
    uint8_t flags;
};

void FUN_14072c400(Object* object, uint8_t value)
{
    int8_t flags = object->flags;
    uint8_t bit = (static_cast<uint32_t>(flags) >> 2) & 1;
    if (value != bit)
    {
        if (value != 0)
        {
            flags |= 4;
        }
        else
        {
            flags &= ~4;
        }
        object->unknown008 = nullptr;
        object->flags = flags;
    }
}
}   // namespace f4m_14072c400

// @f4 0x14072c440
namespace f4m_14072c440 {
// src: PC_PDB_2019 0x14072c440
struct CONDITION_ITEM_DATA { float comparisonValue; uint8_t pad04[0x2C]; };
class TESConditionItem { public: TESConditionItem* pNext; CONDITION_ITEM_DATA Data; float GetComparisonValue() const; };

float TESConditionItem::GetComparisonValue() const {
    int f = *(signed char*)((char*)this + 0x30);
    unsigned int x = (unsigned int)f >> 2;
    if ((unsigned char)x & 1) {
        const float* value = *(const float**)&Data;
        if (value) return value[12];
        return 0.0f;
    }
    return Data.comparisonValue;
}
}   // namespace f4m_14072c440

// @f4 0x14072c470
namespace f4m_14072c470 {
uint64_t FUN_14072c470(uint64_t arg1)
{
    const int8_t value1 = *reinterpret_cast<const int8_t*>(arg1 + 0x30);
    if (!((static_cast<uint8_t>((static_cast<uint32_t>(static_cast<int32_t>(value1)) >> 2)) & 1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        return value2;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_14072c470

// @f4 0x14072c490
namespace f4m_14072c490 {
// Reasoned: stores the value at 0x08 unless bit 2 of the signed flag byte at 0x30 is set.
struct FUN_14072c490_Object
{
    void FUN_14072c490(float value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    float    value; // 0x08
    uint8_t  unk0C[0x24];
    char     flags; // 0x30
};

void FUN_14072c490_Object::FUN_14072c490(float v)
{
    if (!IsBit2())
        value = v;
}
}   // namespace f4m_14072c490

// @f4 0x14072c4b0
namespace f4m_14072c4b0 {
// Reasoned: stores the object at 0x08 only while bit 2 of the signed flag byte at 0x30 is set.
struct FUN_14072c4b0_Object
{
    void FUN_14072c4b0(void* value);
    bool IsBit2() const { return (((uint32_t)flags >> 2) & 1) ? true : false; }

    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x20];
    char     flags;  // 0x30
};

void FUN_14072c4b0_Object::FUN_14072c4b0(void* value)
{
    if (IsBit2())
        object = value;
}
}   // namespace f4m_14072c4b0

// @f4 0x14072c4d0
namespace f4m_14072c4d0 {
extern "C" void FUN_14072c4d0(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0x30;

    uint32_t val = 0;
    uint32_t check = edx;
    if (check > 5)
    {
        check = val;
    }

    uint8_t mask = static_cast<uint8_t>(check & 0x1F);
    uint8_t shifted = static_cast<uint8_t>(mask << 5);

    *target = (*target & 0x1F) | shifted;
}
}   // namespace f4m_14072c4d0

// @f4 0x14072c4f0
namespace f4m_14072c4f0 {
struct Localm78;

struct Localm78
{
	char pad00[0x70];
};

void FUN_14072a770(void*, unsigned __int64, unsigned __int64, unsigned int);
void FUN_14072c530(unsigned __int64, void*);

void FUN_14072c4f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm78 kLocalm78;
	FUN_14072a770(&kLocalm78, auiArg1, auiArg2, 0);
	FUN_14072c530(auiArg0, &kLocalm78);
}
}   // namespace f4m_14072c4f0

// @f4 0x14072ce00
namespace f4m_14072ce00 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14072ce00(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072ce00

// @f4 0x14072ce30
namespace f4m_14072ce30 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14072ce30(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072ce30

// @f4 0x14072ce70
namespace f4m_14072ce70 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14072ce70(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14072ce70

// @f4 0x14072cea0
namespace f4m_14072cea0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14072cea0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14072cea0

// @f4 0x14072ced0
namespace f4m_14072ced0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072ced0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072ced0

// @f4 0x14072cf50
namespace f4m_14072cf50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072cf50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072cf50
