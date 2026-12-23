// src/f4staging/f4blk_142b40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b49020
namespace f4m_142b49020 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671ea88[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07b20();

void FUN_142b49020()
{
    FUN_141b41d40(DAT_14671ea88, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07b20);
}
}   // namespace f4m_142b49020

// @f4 0x142b49050
namespace f4m_142b49050 {
class BSFixedString;

extern BSFixedString DAT_14671eaa0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07b30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49050()
{
    FUN_141b41d40(&DAT_14671eaa0, "self");
    FUN_142936bcc(FUN_142c07b30);
}
}   // namespace f4m_142b49050

// @f4 0x142b49080
namespace f4m_142b49080 {
class BSFixedString;

extern BSFixedString DAT_14671ea98;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07b40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49080()
{
    FUN_141b41d40(&DAT_14671ea98, "::State");
    FUN_142936bcc(FUN_142c07b40);
}
}   // namespace f4m_142b49080

// @f4 0x142b490b0
namespace f4m_142b490b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671ea90[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07b50();

void FUN_142b490b0()
{
    FUN_141b41d40(DAT_14671ea90, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07b50);
}
}   // namespace f4m_142b490b0

// @f4 0x142b490e0
namespace f4m_142b490e0 {
struct GlobalState_142b490e0 {
    union {
        uint64_t qwordValue;  
        uint32_t dwordValue;  
    };
};

extern GlobalState_142b490e0 DAT_14671eae4;
extern uint8_t DAT_142c07b60;

void FUN_142936bcc(void* state);

void FUN_142b490e0() {
    DAT_14671eae4.qwordValue = 0;
    DAT_14671eae4.dwordValue = 0;
    FUN_142936bcc(&DAT_142c07b60);
}
}   // namespace f4m_142b490e0

// @f4 0x142b49100
namespace f4m_142b49100 {
class BSFixedString;

extern BSFixedString DAT_14671ead8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07b90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49100()
{
    FUN_141b41d40(&DAT_14671ead8, "ScriptObject");
    FUN_142936bcc(FUN_142c07b90);
}
}   // namespace f4m_142b49100

// @f4 0x142b49130
namespace f4m_142b49130 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eab8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07ba0();

void FUN_142b49130()
{
    FUN_141b41d40(DAT_14671eab8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07ba0);
}
}   // namespace f4m_142b49130

// @f4 0x142b49160
namespace f4m_142b49160 {
class BSFixedString;

extern BSFixedString DAT_14671ead0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07bb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49160()
{
    FUN_141b41d40(&DAT_14671ead0, "self");
    FUN_142936bcc(FUN_142c07bb0);
}
}   // namespace f4m_142b49160

// @f4 0x142b49190
namespace f4m_142b49190 {
class BSFixedString;

extern BSFixedString DAT_14671eac8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07bc0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49190()
{
    FUN_141b41d40(&DAT_14671eac8, "::State");
    FUN_142936bcc(FUN_142c07bc0);
}
}   // namespace f4m_142b49190

// @f4 0x142b491c0
namespace f4m_142b491c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eac0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07bd0();

void FUN_142b491c0()
{
    FUN_141b41d40(DAT_14671eac0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07bd0);
}
}   // namespace f4m_142b491c0

// @f4 0x142b491f0
namespace f4m_142b491f0 {
class BSFixedString;

extern BSFixedString DAT_14671eb10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07be0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b491f0()
{
    FUN_141b41d40(&DAT_14671eb10, "ScriptObject");
    FUN_142936bcc(FUN_142c07be0);
}
}   // namespace f4m_142b491f0

// @f4 0x142b49220
namespace f4m_142b49220 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eaf0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07bf0();

void FUN_142b49220()
{
    FUN_141b41d40(DAT_14671eaf0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07bf0);
}
}   // namespace f4m_142b49220

// @f4 0x142b49250
namespace f4m_142b49250 {
class BSFixedString;

extern BSFixedString DAT_14671eb08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49250()
{
    FUN_141b41d40(&DAT_14671eb08, "self");
    FUN_142936bcc(FUN_142c07c00);
}
}   // namespace f4m_142b49250

// @f4 0x142b49280
namespace f4m_142b49280 {
class BSFixedString;

extern BSFixedString DAT_14671eb00;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49280()
{
    FUN_141b41d40(&DAT_14671eb00, "::State");
    FUN_142936bcc(FUN_142c07c10);
}
}   // namespace f4m_142b49280

// @f4 0x142b492b0
namespace f4m_142b492b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eaf8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07c20();

void FUN_142b492b0()
{
    FUN_141b41d40(DAT_14671eaf8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07c20);
}
}   // namespace f4m_142b492b0

// @f4 0x142b492e0
namespace f4m_142b492e0 {
class BSFixedString;

extern BSFixedString DAT_14671eb38;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b492e0()
{
    FUN_141b41d40(&DAT_14671eb38, "ScriptObject");
    FUN_142936bcc(FUN_142c07c30);
}
}   // namespace f4m_142b492e0

// @f4 0x142b49310
namespace f4m_142b49310 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb18[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07c40();

void FUN_142b49310()
{
    FUN_141b41d40(DAT_14671eb18, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07c40);
}
}   // namespace f4m_142b49310

// @f4 0x142b49340
namespace f4m_142b49340 {
class BSFixedString;

extern BSFixedString DAT_14671eb30;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49340()
{
    FUN_141b41d40(&DAT_14671eb30, "self");
    FUN_142936bcc(FUN_142c07c50);
}
}   // namespace f4m_142b49340

// @f4 0x142b49370
namespace f4m_142b49370 {
class BSFixedString;

extern BSFixedString DAT_14671eb28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49370()
{
    FUN_141b41d40(&DAT_14671eb28, "::State");
    FUN_142936bcc(FUN_142c07c60);
}
}   // namespace f4m_142b49370

// @f4 0x142b493a0
namespace f4m_142b493a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb20[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07c70();

void FUN_142b493a0()
{
    FUN_141b41d40(DAT_14671eb20, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07c70);
}
}   // namespace f4m_142b493a0

// @f4 0x142b493d0
namespace f4m_142b493d0 {
class BSFixedString;

extern BSFixedString DAT_14671eb60;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07c80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b493d0()
{
    FUN_141b41d40(&DAT_14671eb60, "ScriptObject");
    FUN_142936bcc(FUN_142c07c80);
}
}   // namespace f4m_142b493d0

// @f4 0x142b49400
namespace f4m_142b49400 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb40[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07c90();

void FUN_142b49400()
{
    FUN_141b41d40(DAT_14671eb40, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07c90);
}
}   // namespace f4m_142b49400

// @f4 0x142b49430
namespace f4m_142b49430 {
class BSFixedString;

extern BSFixedString DAT_14671eb58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07ca0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49430()
{
    FUN_141b41d40(&DAT_14671eb58, "self");
    FUN_142936bcc(FUN_142c07ca0);
}
}   // namespace f4m_142b49430

// @f4 0x142b49460
namespace f4m_142b49460 {
class BSFixedString;

extern BSFixedString DAT_14671eb50;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07cb0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49460()
{
    FUN_141b41d40(&DAT_14671eb50, "::State");
    FUN_142936bcc(FUN_142c07cb0);
}
}   // namespace f4m_142b49460

// @f4 0x142b49490
namespace f4m_142b49490 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb48[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07cc0();

void FUN_142b49490()
{
    FUN_141b41d40(DAT_14671eb48, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07cc0);
}
}   // namespace f4m_142b49490

// @f4 0x142b494c0
namespace f4m_142b494c0 {
class BSFixedString;

extern BSFixedString DAT_14671eb88;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07cd0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b494c0()
{
    FUN_141b41d40(&DAT_14671eb88, "ScriptObject");
    FUN_142936bcc(FUN_142c07cd0);
}
}   // namespace f4m_142b494c0

// @f4 0x142b494f0
namespace f4m_142b494f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb68[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07ce0();

void FUN_142b494f0()
{
    FUN_141b41d40(DAT_14671eb68, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07ce0);
}
}   // namespace f4m_142b494f0

// @f4 0x142b49520
namespace f4m_142b49520 {
class BSFixedString;

extern BSFixedString DAT_14671eb80;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07cf0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49520()
{
    FUN_141b41d40(&DAT_14671eb80, "self");
    FUN_142936bcc(FUN_142c07cf0);
}
}   // namespace f4m_142b49520

// @f4 0x142b49550
namespace f4m_142b49550 {
class BSFixedString;

extern BSFixedString DAT_14671eb78;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49550()
{
    FUN_141b41d40(&DAT_14671eb78, "::State");
    FUN_142936bcc(FUN_142c07d00);
}
}   // namespace f4m_142b49550

// @f4 0x142b49580
namespace f4m_142b49580 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb70[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07d10();

void FUN_142b49580()
{
    FUN_141b41d40(DAT_14671eb70, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07d10);
}
}   // namespace f4m_142b49580

// @f4 0x142b495b0
namespace f4m_142b495b0 {
class BSFixedString;

extern BSFixedString DAT_14671ebb8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b495b0()
{
    FUN_141b41d40(&DAT_14671ebb8, "ScriptObject");
    FUN_142936bcc(FUN_142c07d20);
}
}   // namespace f4m_142b495b0

// @f4 0x142b495e0
namespace f4m_142b495e0 {
class BSFixedString;

extern BSFixedString DAT_14671ebe0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b495e0()
{
    FUN_141b41d40(&DAT_14671ebe0, "BOOL");
    FUN_142936bcc(FUN_142c07d30);
}
}   // namespace f4m_142b495e0

// @f4 0x142b49610
namespace f4m_142b49610 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eb98[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07d40();

void FUN_142b49610()
{
    FUN_141b41d40(DAT_14671eb98, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07d40);
}
}   // namespace f4m_142b49610

// @f4 0x142b49640
namespace f4m_142b49640 {
class BSFixedString;

extern BSFixedString DAT_14671ebd8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49640()
{
    FUN_141b41d40(&DAT_14671ebd8, "FLOAT");
    FUN_142936bcc(FUN_142c07d50);
}
}   // namespace f4m_142b49640

// @f4 0x142b49670
namespace f4m_142b49670 {
extern unsigned char DAT_14671ebd0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c07d60();

void FUN_142b49670()
{
    FUN_141b41d40(DAT_14671ebd0, "INT");
    FUN_142936bcc(FUN_142c07d60);
}
}   // namespace f4m_142b49670

// @f4 0x142b496a0
namespace f4m_142b496a0 {
class BSFixedString;

extern BSFixedString DAT_14671ebc0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b496a0()
{
    FUN_141b41d40(&DAT_14671ebc0, "NONE");
    FUN_142936bcc(FUN_142c07d70);
}
}   // namespace f4m_142b496a0

// @f4 0x142b496d0
namespace f4m_142b496d0 {
class BSFixedString;

extern BSFixedString DAT_14671ebf0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c07d80();

// src: The initializer's string literal supplies the name.
void InitializeArg1FixedString()
{
    FUN_141b41d40(&DAT_14671ebf0, "arg1");
    FUN_142936bcc(FUN_142c07d80);
}
}   // namespace f4m_142b496d0

// @f4 0x142b49700
namespace f4m_142b49700 {
class BSFixedString;

extern BSFixedString DAT_14671ebb0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07d90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49700()
{
    FUN_141b41d40(&DAT_14671ebb0, "self");
    FUN_142936bcc(FUN_142c07d90);
}
}   // namespace f4m_142b49700

// @f4 0x142b49730
namespace f4m_142b49730 {
class BSFixedString;

extern BSFixedString DAT_14671eba8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07da0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49730()
{
    FUN_141b41d40(&DAT_14671eba8, "::State");
    FUN_142936bcc(FUN_142c07da0);
}
}   // namespace f4m_142b49730

// @f4 0x142b49760
namespace f4m_142b49760 {
class BSFixedString;

extern BSFixedString DAT_14671ebc8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07db0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49760()
{
    FUN_141b41d40(&DAT_14671ebc8, "STRING");
    FUN_142936bcc(FUN_142c07db0);
}
}   // namespace f4m_142b49760

// @f4 0x142b49790
namespace f4m_142b49790 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671eba0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07dc0();

void FUN_142b49790()
{
    FUN_141b41d40(DAT_14671eba0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07dc0);
}
}   // namespace f4m_142b49790

// @f4 0x142b497c0
namespace f4m_142b497c0 {
extern unsigned char DAT_14671ebe8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c07dd0();

void FUN_142b497c0()
{
    FUN_141b41d40(DAT_14671ebe8, "VAR");
    FUN_142936bcc(FUN_142c07dd0);
}
}   // namespace f4m_142b497c0

// @f4 0x142b497f0
namespace f4m_142b497f0 {
class BSFixedString;

extern BSFixedString DAT_14671ec20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07de0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b497f0()
{
    FUN_141b41d40(&DAT_14671ec20, "ScriptObject");
    FUN_142936bcc(FUN_142c07de0);
}
}   // namespace f4m_142b497f0

// @f4 0x142b49820
namespace f4m_142b49820 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671ec00[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07df0();

void FUN_142b49820()
{
    FUN_141b41d40(DAT_14671ec00, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07df0);
}
}   // namespace f4m_142b49820

// @f4 0x142b49850
namespace f4m_142b49850 {
class BSFixedString;

extern BSFixedString DAT_14671ec18;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07e00();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49850()
{
    FUN_141b41d40(&DAT_14671ec18, "self");
    FUN_142936bcc(FUN_142c07e00);
}
}   // namespace f4m_142b49850

// @f4 0x142b49880
namespace f4m_142b49880 {
class BSFixedString;

extern BSFixedString DAT_14671ec10;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07e10();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b49880()
{
    FUN_141b41d40(&DAT_14671ec10, "::State");
    FUN_142936bcc(FUN_142c07e10);
}
}   // namespace f4m_142b49880

// @f4 0x142b498b0
namespace f4m_142b498b0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_14671ec08[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142c07e20();

void FUN_142b498b0()
{
    FUN_141b41d40(DAT_14671ec08, DAT_142c4bb83);
    FUN_142936bcc(FUN_142c07e20);
}
}   // namespace f4m_142b498b0

// @f4 0x142b498e0
namespace f4m_142b498e0 {
class BSFixedString;

extern BSFixedString DAT_14671ec28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c07e30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b498e0()
{
    FUN_141b41d40(&DAT_14671ec28, "<unknown>");
    FUN_142936bcc(FUN_142c07e30);
}
}   // namespace f4m_142b498e0

// @f4 0x142b49920
namespace f4m_142b49920 {
void FUN_142936bcc(void (*)());
void FUN_142c07e50();

void FUN_142b49920()
{
    FUN_142936bcc(FUN_142c07e50);
}
}   // namespace f4m_142b49920

// @f4 0x142b49930
namespace f4m_142b49930 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c41c8;   // INISetting "bDoMultithreadedVisQuery:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c07e60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoMultithreadedVisQuery:General": registers it with the INISettingCollection.
// src: STRING "bDoMultithreadedVisQuery:General" (the key of the setting at DAT_1438c41c8)
void InitINISetting_bDoMultithreadedVisQuery_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c41c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c07e60);
}
}   // namespace f4m_142b49930

// @f4 0x142b49990
namespace f4m_142b49990 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438c4180;   // INISetting "bPreCulledObjectsEnabled:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c07ea0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreCulledObjectsEnabled:General": registers it with the INISettingCollection.
// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at DAT_1438c4180)
void InitINISetting_bPreCulledObjectsEnabled_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438c4180);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c07ea0);
}
}   // namespace f4m_142b49990

// @f4 0x142b49b50
namespace f4m_142b49b50 {
// Tail-call stub: the shared symbol map has no name at 0x142b49b50.
// src: disassembled entry (no RTTI/string/mapping provenance available).
extern "C" char DAT_14671ed70[];
extern "C" void FUN_141b6f0e0(void* object, const char* kind);

void FUN_142b49b50()
{
    FUN_141b6f0e0(&DAT_14671ed70, ".uvd");
}
}   // namespace f4m_142b49b50

// @f4 0x142b49b70
namespace f4m_142b49b70 {
void FUN_142936bcc(void (*)());
void FUN_142c07fb0();

void FUN_142b49b70()
{
    FUN_142936bcc(FUN_142c07fb0);
}
}   // namespace f4m_142b49b70

// @f4 0x142b49b80
namespace f4m_142b49b80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146721890;
extern TypeInfo DAT_145c0a440;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderProperty type by name.  src: STRING "BSShaderProperty"
void FUN_142b49b80()
{
    FUN_141ba6400(&DAT_146721890, "BSShaderProperty", &DAT_145c0a440);
}
}   // namespace f4m_142b49b80

// @f4 0x142b49ba0
namespace f4m_142b49ba0 {
void FUN_142936bcc(void (*)());
void FUN_142c07fd0();

void FUN_142b49ba0()
{
    FUN_142936bcc(FUN_142c07fd0);
}
}   // namespace f4m_142b49ba0

// @f4 0x142b49bb0
namespace f4m_142b49bb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467218c0;
extern TypeInfo DAT_1467218b0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderTextureSet type by name.  src: STRING "BSShaderTextureSet"
void FUN_142b49bb0()
{
    FUN_141ba6400(&DAT_1467218c0, "BSShaderTextureSet", &DAT_1467218b0);
}
}   // namespace f4m_142b49bb0

// @f4 0x142b49bd0
namespace f4m_142b49bd0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467218b0;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTextureSet type by name.  src: STRING "BSTextureSet"
void FUN_142b49bd0()
{
    FUN_141ba6400(&DAT_1467218b0, "BSTextureSet", &DAT_145c08e80);
}
}   // namespace f4m_142b49bd0

// @f4 0x142b49bf0
namespace f4m_142b49bf0 {
void FUN_142936bcc(void (*)());
void FUN_142c07fe0();

void FUN_142b49bf0()
{
    FUN_142936bcc(FUN_142c07fe0);
}
}   // namespace f4m_142b49bf0

// @f4 0x142b49c00
namespace f4m_142b49c00 {
void FUN_142936bcc(void (*)());
void FUN_142c07ff0();

void FUN_142b49c00()
{
    FUN_142936bcc(FUN_142c07ff0);
}
}   // namespace f4m_142b49c00

// @f4 0x142b49c10
namespace f4m_142b49c10 {
extern void* DAT_1438c4b28;
extern void* DAT_1438c4b30;
extern void* DAT_1438c4b38;
extern void* DAT_1438c4b40;
extern void* DAT_1467218d0;
extern void* DAT_1467218d8;
extern void* DAT_1467218e0;
extern void* DAT_1467218e8;

void* FUN_142b49c10()
{
    DAT_1467218d0 = DAT_1438c4b28;
    DAT_1467218d8 = DAT_1438c4b30;
    DAT_1467218e0 = DAT_1438c4b38;
    DAT_1467218e8 = DAT_1438c4b40;
    return DAT_1438c4b40;
}
}   // namespace f4m_142b49c10

// @f4 0x142b49c50
namespace f4m_142b49c50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467218f8;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderProperty type by name.  src: STRING "BSEffectShaderProperty"
void FUN_142b49c50()
{
    FUN_141ba6400(&DAT_1467218f8, "BSEffectShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b49c50

// @f4 0x142b49c70
namespace f4m_142b49c70 {
extern unsigned char DAT_146721918[];
extern unsigned char DAT_146721928[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c08000();

void FUN_142b49c70()
{
    FUN_141b10fd0(DAT_146721918);
    FUN_141b10d00(DAT_146721928);
    FUN_142936bcc(FUN_142c08000);
}
}   // namespace f4m_142b49c70

// @f4 0x142b49cb0
namespace f4m_142b49cb0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146721908;
extern TypeInfo DAT_146721890;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderProperty type by name.  src: STRING "BSLightingShaderProperty"
void FUN_142b49cb0()
{
    FUN_141ba6400(&DAT_146721908, "BSLightingShaderProperty", &DAT_146721890);
}
}   // namespace f4m_142b49cb0
