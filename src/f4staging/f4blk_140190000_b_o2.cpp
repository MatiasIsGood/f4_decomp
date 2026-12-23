// src/f4staging/f4blk_140190000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x14019b1c0
namespace f4m_14019b1c0 {
struct StopEntry32
{
    char bytes[0x20];
};

struct StopFormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    StopEntry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct StopOwnerObj
{
    char pad00[0xe0];
    StopFormPart* form;
};

struct StopResultInfo
{
    char pad00[0x18];
    int found;
};

struct StopVisitContext
{
    void* first;
    StopOwnerObj* owner;
    void* second;
    int value;
    StopResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool FUN_14047c9a0(StopOwnerObj* owner);
bool FUN_1403152e0(StopOwnerObj* owner);
bool FUN_140315170(StopFormPart* form, unsigned int index);
int FUN_14019cf10(StopVisitContext* ctx, unsigned int index, StopEntry32* entry);

static inline StopFormPart* GetForm(StopOwnerObj* owner)
{
    return FUN_14047c9a0(owner) ? owner->form : 0;
}

static inline bool HasType(StopFormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool FUN_14019b1c0(void* first, void* second, int value, bool check, bool option, StopOwnerObj* owner, StopResultInfo* result)
{
    StopVisitContext ctx;
    ctx.first = first;
    ctx.owner = owner;
    ctx.second = second;
    ctx.value = value;
    ctx.result = result;
    ctx.option = option;
    ctx.stop = true;
    StopFormPart* current = GetForm(owner);
    ctx.active = check && current && FUN_1403152e0(owner);

    StopFormPart* form = owner->form;
    if (!HasType(owner->form, 0x2a) && !HasType(owner->form, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (FUN_140315170(form, i))
            status = FUN_14019cf10(&ctx, i, &form->entries[i]);
        ++i;
    }
    return result->found ? true : false;
}
}   // namespace f4m_14019b1c0

// @f4 0x14019b2d0
namespace f4m_14019b2d0 {
struct Entry32
{
    char bytes[0x20];
};

struct FormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    Entry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct OwnerObj
{
    char pad00[0xe0];
    FormPart* form;
};

struct ResultInfo
{
    char pad00[0x18];
    int found;
};

struct VisitContext
{
    void* first;
    OwnerObj* owner;
    void* second;
    int value;
    ResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool FUN_14047c9a0(OwnerObj* owner);
bool FUN_1403152e0(OwnerObj* owner);
bool FUN_140315170(FormPart* form, unsigned int index);
int FUN_14019cf10(VisitContext* ctx, unsigned int index, Entry32* entry);

static inline FormPart* GetForm(OwnerObj* owner)
{
    return FUN_14047c9a0(owner) ? owner->form : 0;
}

static inline bool HasType(FormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool FUN_14019b2d0(void* first, void* second, int value, bool check, bool option, OwnerObj* owner, ResultInfo* result)
{
    VisitContext ctx;
    ctx.first = first;
    ctx.owner = owner;
    ctx.second = second;
    ctx.value = value;
    ctx.result = result;
    ctx.option = option;
    ctx.stop = false;
    FormPart* current = GetForm(owner);
    ctx.active = check && current && FUN_1403152e0(owner);

    FormPart* form = owner->form;
    if (!HasType(owner->form, 0x2a) && !HasType(owner->form, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (FUN_140315170(form, i))
            status = FUN_14019cf10(&ctx, i, &form->entries[i]);
        ++i;
    }
    return result->found ? true : false;
}
}   // namespace f4m_14019b2d0

// @f4 0x14019b3e0
namespace f4m_14019b3e0 {
struct Record_14019b3e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int unk10;
    unsigned int value;
};

extern unsigned char FUN_14019c030(unsigned int, unsigned int, unsigned char,
                                  const void*, const void*, const void*);

unsigned char FUN_14019b3e0(const Record_14019b3e0* record, unsigned int argument,
                          unsigned char option, const void* data,
                          const void* context, const void* extra)
{
    return FUN_14019c030(record->value, argument, option, data, context, extra);
}
}   // namespace f4m_14019b3e0

// @f4 0x14019bee0
namespace f4m_14019bee0 {
extern void* DAT_1458d4788;

void* FUN_14019bee0()
{
    return DAT_1458d4788;
}
}   // namespace f4m_14019bee0

// @f4 0x14019bef0
namespace f4m_14019bef0 {
extern void* DAT_1458d47c0;

void* FUN_14019bef0()
{
    return DAT_1458d47c0;
}
}   // namespace f4m_14019bef0

// @f4 0x14019bf00
namespace f4m_14019bf00 {
extern void* DAT_1458d47f8;

void* FUN_14019bf00()
{
    return DAT_1458d47f8;
}
}   // namespace f4m_14019bf00

// @f4 0x14019bf10
namespace f4m_14019bf10 {
// A global singleton pointer.
extern void* DAT_1458d4830;

// Returns the singleton stored at DAT_1458d4830.
void* FUN_14019bf10()
{
    return DAT_1458d4830;
}
}   // namespace f4m_14019bf10

// @f4 0x14019bf20
namespace f4m_14019bf20 {
extern void* DAT_1458d4868;

void* FUN_14019bf20()
{
    return DAT_1458d4868;
}
}   // namespace f4m_14019bf20

// @f4 0x14019bf30
namespace f4m_14019bf30 {
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* DAT_1458d48a0;

UnknownData* FUN_14019bf30()
{
    UnknownData* object = DAT_1458d48a0;
    if (object != NULL && object->unknown01a == 4)
        return object;
    return NULL;
}
}   // namespace f4m_14019bf30

// @f4 0x14019bf50
namespace f4m_14019bf50 {
extern void* DAT_1458d48d8;

void* FUN_14019bf50()
{
    return DAT_1458d48d8;
}
}   // namespace f4m_14019bf50

// @f4 0x14019bf60
namespace f4m_14019bf60 {
extern char* DAT_1458d4910;

char* FUN_14019bf60()
{
	char* pObject = DAT_1458d4910;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_14019bf60

// @f4 0x14019bf80
namespace f4m_14019bf80 {
extern float DAT_1458d4740;

float FUN_14019bf80()
{
    return DAT_1458d4740;
}
}   // namespace f4m_14019bf80

// @f4 0x14019bf90
namespace f4m_14019bf90 {
extern float DAT_1436d8d90;
extern float DAT_1458d4740;
void FUN_141cc6620();

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void InitializeFurnitureAngleAndNames()
{
    const float degreesToRadians = 0.01745329252f;
    DAT_1458d4740 = cosf((DAT_1436d8d90 + 0.001f) * degreesToRadians);
    FUN_141cc6620();
}
}   // namespace f4m_14019bf90

// @f4 0x14019bfd0
namespace f4m_14019bfd0 {
// Does nothing (an empty override or callback).
void FUN_14019bfd0()
{
}
}   // namespace f4m_14019bfd0

// @f4 0x14019bfe0
namespace f4m_14019bfe0 {
extern float DAT_1436d8d90;
extern float DAT_1458d4740;

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void UpdateFurnitureUprightCosine()
{
    const float degreesToRadians = 0.01745329252f;
    DAT_1458d4740 = cosf((DAT_1436d8d90 + 0.001f) * degreesToRadians);
}
}   // namespace f4m_14019bfe0
