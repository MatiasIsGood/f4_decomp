// src/f4staging/f4blk_140dc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140dc1280
namespace f4m_140dc1280 {
extern "C" void FUN_1405b91a0(void* self, void* a, void* b);

struct FUN_140dc1280_Struct {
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
};

extern "C" void FUN_140dc1280(FUN_140dc1280_Struct* self, void** param)
{
    if (*param != nullptr) {
        void* vtable = *reinterpret_cast<void**>(self);
        typedef void* (*VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x510))(self);
        if (*reinterpret_cast<void**>(result) != nullptr) {
            FUN_1405b91a0(reinterpret_cast<void*>(self->unkE0), result, param);
        }
    }
}
}   // namespace f4m_140dc1280

// @f4 0x140dc12d0
namespace f4m_140dc12d0 {
uint64_t FUN_1403fb990(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint16_t);
uint64_t FUN_14089ef90(uint64_t, uint8_t);

uint64_t FUN_140dc12d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    const uint64_t callResult1 = FUN_1403fb990(arg1, arg2, arg3, arg4, static_cast<uint32_t>(arg5), static_cast<uint32_t>(arg6), static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg7))));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x328);
    if (value2 == 0) {
        return callResult1;
    }
    return FUN_14089ef90(value2, 1);
}
}   // namespace f4m_140dc12d0

// @f4 0x140dc1320
namespace f4m_140dc1320 {
enum CALENDAR_MONTH {};

class Calendar {
public:
    CALENDAR_MONTH GetMonth() const;
    unsigned int GetYear() const;
    float GetTimeScale() const;
};

// Calendar singleton and the calendar/process accessors without a bound name yet
extern Calendar* DAT_1458d0ac0;
float FUN_140d1dae0(const Calendar* calendar);   // hour of day
char FUN_140d1dac0(const Calendar* calendar);    // day of month

class AIProcess {
public:
    int GetProcessedDay() const;
    int GetProcessedMonth() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float fHourLastProcessed;  // +0x48
};

int FUN_140e29220(const AIProcess* process);  // processed year

class Actor {
public:
    float GetUpdateTimeSinceLastUpdate();

    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    AIProcess* pCurrentProcess;  // +0x300
};

// src: PC_PDB_2019 0x140dc1320
float Actor::GetUpdateTimeSinceLastUpdate()
{
    float lastHour = pCurrentProcess ? pCurrentProcess->fHourLastProcessed : -1.0f;
    float hour = FUN_140d1dae0(DAT_1458d0ac0);
    int processedDay = pCurrentProcess ? pCurrentProcess->GetProcessedDay() : -1;
    int processedMonth = pCurrentProcess ? pCurrentProcess->GetProcessedMonth() : -1;
    int processedYear = pCurrentProcess ? FUN_140e29220(pCurrentProcess) : -1;
    int day = FUN_140d1dac0(DAT_1458d0ac0);
    int month = DAT_1458d0ac0->GetMonth();
    float elapsed = 0.0f;
    if (DAT_1458d0ac0->GetYear() == (unsigned int)processedYear && month == processedMonth) {
        elapsed = hour;
        if (processedDay != day)
            elapsed += 24.0f;
        elapsed -= lastHour;
    }
    return elapsed * 100.0f * 60.0f / DAT_1458d0ac0->GetTimeScale();
}
}   // namespace f4m_140dc1320
