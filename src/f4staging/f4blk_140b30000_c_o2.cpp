// src/f4staging/f4blk_140b30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b3c1d0
namespace f4m_140b3c1d0 {
extern "C" void* FUN_1409f5c00();
extern "C" void* FUN_1409f5c70();
extern "C" void* FUN_140158810();

struct Cls_140b3c1d0 {
    uint8_t unk00[0x28];
    void* ptr28;
    void* ptr30;
    void* ptr38;
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t flag43;
};

extern "C" void FUN_140b3c1d0(Cls_140b3c1d0* self, uint8_t value)
{
    if (self->flag43 == value) {
        return;
    }
    self->flag43 = value;
    if (value != 0) {
        return;
    }
    if (self->ptr28 == FUN_1409f5c00() || self->ptr28 == FUN_1409f5c70()) {
        self->ptr28 = FUN_140158810();
    }
    void* p = FUN_140158810();
    self->flag41 = 0;
    self->flag42 = 0;
    self->ptr38 = p;
    self->ptr30 = p;
}
}   // namespace f4m_140b3c1d0

// @f4 0x140b3c230
namespace f4m_140b3c230 {
extern "C" uint64_t FUN_1409f5c00();
extern "C" uint64_t FUN_1409f5c70();
extern "C" uint64_t FUN_140158810();

extern "C" void FUN_140b3c230(uint8_t* self, uint8_t value)
{
    if (self[0x44] == value) {
        return;
    }
    self[0x44] = value;
    if (value != 0) {
        return;
    }
    uint64_t a = FUN_1409f5c00();
    if (*(uint64_t*)(self + 0x28) != a) {
        uint64_t b = FUN_1409f5c70();
        if (*(uint64_t*)(self + 0x28) != b) {
            goto skip;
        }
    }
    *(uint64_t*)(self + 0x28) = FUN_140158810();
skip:
    uint64_t c = FUN_140158810();
    self[0x41] = 0;
    *(uint64_t*)(self + 0x30) = c;
}
}   // namespace f4m_140b3c230

// @f4 0x140b3c280
namespace f4m_140b3c280 {
class BSFixedString;

extern "C" void FUN_141b41d40(BSFixedString* str, const char* text);
extern "C" void FUN_142936bcc(void (*function)());
extern "C" const BSFixedString& FUN_140b03f50();

extern uint32_t DAT_145a5fa18;
extern BSFixedString DAT_145a5fa10;
extern void DAT_142bc6fd0();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern void DAT_142b57d10();

class BSInputEventUser
{
public:
    void* vtable;
};

class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    void SetBumpersRepeat(bool abVal);

    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString* pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;
};

// src: PC_PDB_2019 0x140b3c280
void LooksInputRepeatHandler::SetBumpersRepeat(bool abVal)
{
    *((uint8_t*)this + 0x45) = abVal;
    if (!abVal) {
        uint32_t guard = DAT_145a5fa18;
        BSFixedString* name = &DAT_145a5fa10;
        if (!(guard & 1)) {
            DAT_145a5fa18 = guard | 1;
            FUN_141b41d40(name, "LShoulder");
            FUN_142936bcc(DAT_142bc6fd0);
        }
        if (pLastEventA[1] != name && pLastEventA[1] != &FUN_140b03f50())
            return;
        guard = DAT_1458d4178;
        name = &DAT_1458d4170;
        if (!(guard & 1)) {
            DAT_1458d4178 = guard | 1;
            FUN_141b41d40(name, DAT_142c4bb83);
            FUN_142936bcc(DAT_142b57d10);
        }
        pLastEventA[1] = name;
        *((uint8_t*)this + 0x40) = 0;
    }
}
}   // namespace f4m_140b3c280
