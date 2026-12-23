// src/f4staging/f4blk_142a90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a90e60
namespace f4m_142a90e60 {
extern float DAT_145a6956c;
extern float DAT_145a69574;

void FUN_142a90e60()
{
    DAT_145a69574 = DAT_145a6956c;
}
}   // namespace f4m_142a90e60

// @f4 0x142a90e80
namespace f4m_142a90e80 {
extern float DAT_145a6956c;
extern float DAT_145a69578;

void FUN_142a90e80()
{
    DAT_145a69578 = DAT_145a6956c;
}
}   // namespace f4m_142a90e80

// @f4 0x142a90ea0
namespace f4m_142a90ea0 {
class BSFixedString;

extern BSFixedString DAT_145a69598;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3520();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a90ea0()
{
    FUN_141b41d40(&DAT_145a69598, "ScreenDust:0");
    FUN_142936bcc(FUN_142bd3520);
}
}   // namespace f4m_142a90ea0

// @f4 0x142a90ed0
namespace f4m_142a90ed0 {
class BSFixedString;

extern BSFixedString DAT_145a69588;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3530();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a90ed0()
{
    FUN_141b41d40(&DAT_145a69588, "Screen:0");
    FUN_142936bcc(FUN_142bd3530);
}
}   // namespace f4m_142a90ed0

// @f4 0x142a90f00
namespace f4m_142a90f00 {
class BSFixedString;

extern BSFixedString DAT_145a69590;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3540();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a90f00()
{
    FUN_141b41d40(&DAT_145a69590, "ScreenStealthBoy:0");
    FUN_142936bcc(FUN_142bd3540);
}
}   // namespace f4m_142a90f00

// @f4 0x142a90f30
namespace f4m_142a90f30 {
class BSFixedString;

extern BSFixedString DAT_145a695e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3550();

// src: The initializer's string literal supplies the name.
void InitializeForceCloseFixedString()
{
    FUN_141b41d40(&DAT_145a695e0, "ForceClose");
    FUN_142936bcc(FUN_142bd3550);
}
}   // namespace f4m_142a90f30

// @f4 0x142a90f60
namespace f4m_142a90f60 {
class BSFixedString;

extern BSFixedString DAT_145a695a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3570();

// src: The initializer's string literal supplies the name.
void InitializePipboyArmFixedString()
{
    FUN_141b41d40(&DAT_145a695a0, "PipboyArm");
    FUN_142936bcc(FUN_142bd3570);
}
}   // namespace f4m_142a90f60

// @f4 0x142a90f90
namespace f4m_142a90f90 {
class BSFixedString;

extern BSFixedString DAT_145a695d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3580();

// src: The initializer's string literal supplies the name.
void InitializePipboyMenuImodFixedString()
{
    FUN_141b41d40(&DAT_145a695d8, "PipboyMenuImod");
    FUN_142936bcc(FUN_142bd3580);
}
}   // namespace f4m_142a90f90

// @f4 0x142a90fc0
namespace f4m_142a90fc0 {
class BSFixedString;

extern BSFixedString DAT_145a695a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3590();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputMagnitudeFixedString()
{
    FUN_141b41d40(&DAT_145a695a8, "fPipboyInputMagnitude");
    FUN_142936bcc(FUN_142bd3590);
}
}   // namespace f4m_142a90fc0

// @f4 0x142a90ff0
namespace f4m_142a90ff0 {
class BSFixedString;

extern BSFixedString DAT_145a695b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd35a0();

// src: The initializer's string literal supplies the name.
void InitializeFPipboyInputXFixedString()
{
    FUN_141b41d40(&DAT_145a695b0, "fPipboyInputX");
    FUN_142936bcc(FUN_142bd35a0);
}
}   // namespace f4m_142a90ff0
