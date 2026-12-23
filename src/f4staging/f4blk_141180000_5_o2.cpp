// src/f4staging/f4blk_141180000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141185ca0
namespace f4m_141185ca0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141185ca0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141185ca0

// @f4 0x141185d20
namespace f4m_141185d20 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141185d20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141185d20

// @f4 0x141185db0
namespace f4m_141185db0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141185db0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141185db0

// @f4 0x141185dd0
namespace f4m_141185dd0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141185dd0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141185dd0

// @f4 0x141185e20
namespace f4m_141185e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141185e20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141185e20

// @f4 0x141185e70
namespace f4m_141185e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141185e70(ManagedObject* const& object)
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
}   // namespace f4m_141185e70

// @f4 0x141185f10
namespace f4m_141185f10 {
// src: modding community (TESForm_141185f10, formType at 0x1A)
struct TESForm_141185f10
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141185f10* const& form);

struct FormTypeFilter_141185f10
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141185f10(const FormTypeFilter_141185f10* filter, TESForm_141185f10* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141185f10

// @f4 0x141185f50
namespace f4m_141185f50 {
void FUN_1400115b0(void* apArg1);

int FUN_141185f50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141185f50

// @f4 0x141185f90
namespace f4m_141185f90 {
struct Form_141185f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141185f90
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141185f90** form);

struct Functor_141185f90
{
    const uint8_t* formType;
    Collector_141185f90** collector;

    uint32_t operator()(Form_141185f90** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141185f90(Functor_141185f90* self, Form_141185f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_141185f90

// @f4 0x141185fc0
namespace f4m_141185fc0 {
uint64_t FUN_1410c5060(uint64_t, float);
uint64_t FUN_14116cdc0(uint64_t, float, uint8_t);

extern float DAT_142c48d68;

uint64_t FUN_141185fc0(uint64_t arg1, uint64_t arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg2);
    FUN_1410c5060(arg1, value1);
    const float value3 = DAT_142c48d68;
    FUN_14116cdc0(arg1 + 0x8, value3, 1);
    return arg1;
}
}   // namespace f4m_141185fc0

// @f4 0x141185ff0
namespace f4m_141185ff0 {
enum FLY_STATE {
    kFlyStateNone = 0
};

struct MemberFuncExpr {
    void* pFunc;
};

struct BinaryExpr {
    MemberFuncExpr kLeft;
    FLY_STATE eRight;

    BinaryExpr(const MemberFuncExpr& arLeft, const FLY_STATE& arRight)
        : kLeft(arLeft), eRight(arRight) {}
};

struct BinaryExprWrapper {
    BinaryExpr kExpr;

    explicit BinaryExprWrapper(const BinaryExpr& arExpr) : kExpr(arExpr) {}
};

struct MemberExprWrapper {
    MemberFuncExpr kExpr;

    BinaryExprWrapper FUN_141185ff0(const FLY_STATE& arValue) const;
};

BinaryExprWrapper MemberExprWrapper::FUN_141185ff0(const FLY_STATE& arValue) const {
    return BinaryExprWrapper(BinaryExpr(kExpr, arValue));
}
}   // namespace f4m_141185ff0
