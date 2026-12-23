// src/f4staging/f4blk_140bc0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bca740
namespace f4m_140bca740 {
// src: PC_PDB_2019 0x140bca740

class BSFixedString
{
public:
    const char* text;
};

class ButtonEvent;

class IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

class TerminalMenu : public IMenu
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    uint8_t pad08[0x249];
    uint8_t cancelFlag;
};

struct StringHolder_140bca740
{
    const char* text;
};

struct Info_140bca740
{
    virtual void unk00();
    virtual void unk08();
    virtual StringHolder_140bca740* unk10();
    uint8_t pad08[0x20];
    void* unk28;
    uint8_t unk30[8];
    float unk38;
    float unk3c;
};

extern uint32_t DAT_145a66d78;
extern BSFixedString DAT_145a66d70;
extern uint8_t DAT_142bcb9e0;
extern float DAT_143731be8;
extern void* DAT_1458d0ac8;

extern "C" void FUN_141b41d40(BSFixedString* str, const char* text);
extern "C" void FUN_142936bcc(void* obj);
extern "C" StringHolder_140bca740* FUN_140b3b970();
extern "C" void* FUN_14204c570();
extern "C" void FUN_14204cb90(void* target, void* handle, int mode);

static inline void InitCancel_140bca740()
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 |= 1;
        FUN_141b41d40(&DAT_145a66d70, "Cancel");
        FUN_142936bcc(&DAT_142bcb9e0);
    }
}

void TerminalMenu::HandleEvent(const ButtonEvent* apEvent)
{
    IMenu::HandleEvent(apEvent);

    InitCancel_140bca740();

    Info_140bca740* info = (Info_140bca740*)apEvent;
    StringHolder_140bca740* holder = info->unk10();
    if (holder->text == DAT_145a66d70.text &&
        0.0f != info->unk38 &&
        0.0f == info->unk3c)
    {
        cancelFlag = 1;
    }

    if (cancelFlag == 0)
        return;

    if (0.0f == info->unk38)
    {
        if (0.0f > info->unk3c)
            goto retry;
        if (info->unk28 == FUN_140b3b970()->text)
            goto finish;
    }
    else
    {
        goto retry;
    }

retry:
    InitCancel_140bca740();
    if (info->unk28 != DAT_145a66d70.text)
        return;
    if (0.0f == info->unk38)
        return;
    if (DAT_143731be8 > info->unk3c)
        return;

finish:
    void* target = DAT_1458d0ac8;
    void* handle = FUN_14204c570();
    FUN_14204cb90(target, handle, 3);
}
}   // namespace f4m_140bca740
