// src/f4staging/f4blk_140210000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140218210
namespace f4m_140218210 {
extern int DAT_1438cce04;
extern int DAT_1458dfe5c;
extern unsigned int DAT_1458df62c;
extern int DAT_1458df628;
extern bool DAT_1458df614;
extern bool DAT_1458df5de;
extern float DAT_1436dbea0;
extern float DAT_1436dba8c;
extern float DAT_1458df604;
extern float DAT_1458df608;
extern float DAT_1458e09a8;

float FUN_142936d50(float value, float divisor);

// Steps the selection index when a list is active, otherwise rotates the angle by the
// scaled input amount and wraps it into [0, DAT_1458e09a8).
void FUN_140218210(bool positive, float amount, bool stepped)
{
    if (DAT_1458dfe5c != DAT_1438cce04) {
        unsigned int count = DAT_1458df62c;
        if (count > 1) {
            if (stepped) {
                int index = DAT_1458df628 + (positive ? 1 : -1);
                if (index < 0) {
                    DAT_1458df614 = false;
                    DAT_1458df628 = count - 1;
                    return;
                }
                DAT_1458df628 = index < (int)count ? index : 0;
            }
            DAT_1458df614 = false;
            return;
        }
    }

    if (amount > 1.0f) {
        amount = 1.0f;
    } else if (!(amount >= 0.0f)) {
        amount = 0.0f;
    }
    if (DAT_1458df5de) {
        amount = 1.0f;
    }

    float speed = DAT_1436dba8c * DAT_1436dbea0;
    if (!positive) {
        speed = -speed;
    }
    float delta = speed * amount;
    DAT_1458df608 = delta;

    float angle = FUN_142936d50(DAT_1458df604 + delta, DAT_1458e09a8);
    if (!(angle >= 0.0f)) {
        angle += DAT_1458e09a8;
    }
    DAT_1458df604 = angle;
    DAT_1458df614 = true;
}
}   // namespace f4m_140218210

// @f4 0x1402186d0
namespace f4m_1402186d0 {
extern "C" {
    void FUN_140242220(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t FUN_1402186d0(TargetObject* self, void* value) {
    if (value != nullptr) {
        FUN_140242220(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_1402186d0

// @f4 0x140218710
namespace f4m_140218710 {
extern "C" {
    void FUN_140242160(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t FUN_140218710(TargetObject* self, void* value) {
    if (value != nullptr) {
        FUN_140242160(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace f4m_140218710

// @f4 0x140218fd0
namespace f4m_140218fd0 {
struct CommandContext;
struct Form
{
    typedef const char* (*GetNameMethod)(Form* form);

    const char* GetName()
    {
        return reinterpret_cast<GetNameMethod>(methods[58])(this);
    }

    const void* const* methods;
};

struct FormCommand
{
    Form* form;
    uint32_t value;
};

extern bool DAT_1436dc1e8;
extern const char* DAT_1436dc0e0;

int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_140ae1e90(const char* command, void* target, bool silent, bool immediate);
void FUN_140206fa0(Form* form, uint32_t value);

int FUN_140218fd0(CommandContext* context, FormCommand* request)
{
    if (DAT_1436dc1e8)
    {
        const char* commandName = DAT_1436dc0e0;
        if (commandName && commandName[0])
        {
            char command[260];
            FUN_1400431d0(command, sizeof(command), "%s %s %u",
                          commandName, request->form->GetName(), request->value);
            FUN_140ae1e90(command, 0, true, true);
        }
    }
    FUN_140206fa0(request->form, request->value);
    return 1;
}
}   // namespace f4m_140218fd0
