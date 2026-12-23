// src/f4staging/f4blk_140b50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b56b50
namespace f4m_140b56b50 {
// src: reasoned (a script/console context with a callback at 0xA8)
struct Context_140b56b50
{
    uint8_t unk00[0xA8];
    void (*callback)(); // 0xA8
};

Context_140b56b50* FUN_1414813f0(); // the context
void               FUN_140b4ba30(); // the callback
void               FUN_14292c700(Context_140b56b50* context);

// Installs the callback on the context and starts it.
void FUN_140b56b50()
{
    FUN_1414813f0()->callback = FUN_140b4ba30;
    FUN_14292c700(FUN_1414813f0());
}
}   // namespace f4m_140b56b50

// @f4 0x140b56cc0
namespace f4m_140b56cc0 {
extern unsigned int DAT_145a675d4;
extern char DAT_145a676e0[];
unsigned __int64 FUN_140044040(void*, unsigned __int64, unsigned int);

void FUN_140b56cc0(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140044040(DAT_145a676e0, auiArg1, 0);
	unsigned __int64 v0 = r0;
	DAT_145a675d4 = DAT_145a675d4 | 8;
}
}   // namespace f4m_140b56cc0

// @f4 0x140b56ec0
namespace f4m_140b56ec0 {
extern void* DAT_145a67600;
extern uint32_t DAT_145a67608;
extern void* DAT_145a67610;

void FUN_140b553f0();
void FUN_140b55610();
void FUN_140b55740();
void FUN_1420b1d20(void*, void*, int, const char*, int64_t, int64_t, bool);

void FUN_140b56ec0()
{
    FUN_1420b1d20(DAT_145a67600, DAT_145a67610, 0, "onConfirmCloseManager", 0, 0, (DAT_145a67608 & 143) == 10);
    FUN_140b553f0();
    FUN_140b55610();
    FUN_140b55740();
}
}   // namespace f4m_140b56ec0
