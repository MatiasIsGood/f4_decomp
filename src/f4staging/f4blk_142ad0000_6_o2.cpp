// src/f4staging/f4blk_142ad0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ad6000
namespace f4m_142ad6000 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addbe0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf84e0();

void FUN_142ad6000()
{
    FUN_141b41d40(DAT_145addbe0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf84e0);
}
}   // namespace f4m_142ad6000

// @f4 0x142ad6030
namespace f4m_142ad6030 {
extern unsigned char DAT_1438163e8[];
void FUN_1412d4920(int, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf84f0();

void FUN_142ad6030()
{
    FUN_1412d4920(0xa, DAT_1438163e8);
    FUN_142936bcc(FUN_142bf84f0);
}
}   // namespace f4m_142ad6030

// @f4 0x142ad6060
namespace f4m_142ad6060 {
extern unsigned char DAT_1438163e0[];
void FUN_1412d4920(int, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8520();

void FUN_142ad6060()
{
    FUN_1412d4920(0x14, DAT_1438163e0);
    FUN_142936bcc(FUN_142bf8520);
}
}   // namespace f4m_142ad6060

// @f4 0x142ad6090
namespace f4m_142ad6090 {
class BSFixedString;
extern BSFixedString DAT_145addbf8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8550();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6090()
{
    FUN_141b41d40(&DAT_145addbf8, "self");
    FUN_142936bcc(FUN_142bf8550);
}
}   // namespace f4m_142ad6090

// @f4 0x142ad60c0
namespace f4m_142ad60c0 {
class BSFixedString;
extern BSFixedString DAT_145addbf0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8560();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad60c0()
{
    FUN_141b41d40(&DAT_145addbf0, "::State");
    FUN_142936bcc(FUN_142bf8560);
}
}   // namespace f4m_142ad60c0

// @f4 0x142ad60f0
namespace f4m_142ad60f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addbe8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8570();

void FUN_142ad60f0()
{
    FUN_141b41d40(DAT_145addbe8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8570);
}
}   // namespace f4m_142ad60f0

// @f4 0x142ad6120
namespace f4m_142ad6120 {
class BSFixedString;
extern BSFixedString DAT_145addc20;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8580();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6120()
{
    FUN_141b41d40(&DAT_145addc20, "conditional");
    FUN_142936bcc(FUN_142bf8580);
}
}   // namespace f4m_142ad6120

// @f4 0x142ad6150
namespace f4m_142ad6150 {
extern float DAT_145addbd8;
extern float DAT_145addc40;
extern float DAT_145addc44;
extern float DAT_145addc48;

void FUN_142ad6150()
{
	DAT_145addc40 = DAT_145addbd8;
	DAT_145addc44 = DAT_145addbd8;
	DAT_145addc48 = DAT_145addbd8;
}
}   // namespace f4m_142ad6150

// @f4 0x142ad6180
namespace f4m_142ad6180 {
extern float DAT_143816394;
extern float DAT_145addc30;
extern float DAT_145addc34;
extern float DAT_145addc38;

void FUN_142ad6180()
{
	DAT_145addc30 = DAT_143816394;
	DAT_145addc34 = DAT_143816394;
	DAT_145addc38 = DAT_143816394;
}
}   // namespace f4m_142ad6180

// @f4 0x142ad61b0
namespace f4m_142ad61b0 {
void FUN_142936bcc(void (*)());
void FUN_142bf8590();

void FUN_142ad61b0()
{
    FUN_142936bcc(FUN_142bf8590);
}
}   // namespace f4m_142ad61b0

// @f4 0x142ad61c0
namespace f4m_142ad61c0 {
struct FixedString
{
    const char* data;
};

extern FixedString DAT_145addee8;
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_142bf85a0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142ad61c0()
{
    FUN_141b41d40(&DAT_145addee8, "ScriptObject");
    return FUN_142936bcc(FUN_142bf85a0);
}
}   // namespace f4m_142ad61c0

// @f4 0x142ad61f0
namespace f4m_142ad61f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addec8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf85b0();

void FUN_142ad61f0()
{
    FUN_141b41d40(DAT_145addec8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf85b0);
}
}   // namespace f4m_142ad61f0

// @f4 0x142ad6220
namespace f4m_142ad6220 {
struct FixedString;

extern FixedString DAT_145addee0;
void FUN_141b41d40(FixedString* destination, const char* text);
void FUN_142bf85c0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142ad6220()
{
    FUN_141b41d40(&DAT_145addee0, "self");
    return FUN_142936bcc(FUN_142bf85c0);
}
}   // namespace f4m_142ad6220

// @f4 0x142ad6250
namespace f4m_142ad6250 {
class BSFixedString;
extern BSFixedString DAT_145added8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf85d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6250()
{
    FUN_141b41d40(&DAT_145added8, "::State");
    FUN_142936bcc(FUN_142bf85d0);
}
}   // namespace f4m_142ad6250

// @f4 0x142ad6280
namespace f4m_142ad6280 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145added0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf85e0();

void FUN_142ad6280()
{
    FUN_141b41d40(DAT_145added0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf85e0);
}
}   // namespace f4m_142ad6280

// @f4 0x142ad62d0
namespace f4m_142ad62d0 {
class BSFixedString;
extern BSFixedString DAT_145addf10;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8610();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad62d0()
{
    FUN_141b41d40(&DAT_145addf10, "ScriptObject");
    FUN_142936bcc(FUN_142bf8610);
}
}   // namespace f4m_142ad62d0

// @f4 0x142ad6300
namespace f4m_142ad6300 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addef0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8620();

void FUN_142ad6300()
{
    FUN_141b41d40(DAT_145addef0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8620);
}
}   // namespace f4m_142ad6300

// @f4 0x142ad6330
namespace f4m_142ad6330 {
class BSFixedString;
extern BSFixedString DAT_145addf08;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8630();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6330()
{
    FUN_141b41d40(&DAT_145addf08, "self");
    FUN_142936bcc(FUN_142bf8630);
}
}   // namespace f4m_142ad6330

// @f4 0x142ad6360
namespace f4m_142ad6360 {
class BSFixedString;
extern BSFixedString DAT_145addf00;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8640();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6360()
{
    FUN_141b41d40(&DAT_145addf00, "::State");
    FUN_142936bcc(FUN_142bf8640);
}
}   // namespace f4m_142ad6360

// @f4 0x142ad6390
namespace f4m_142ad6390 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addef8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8650();

void FUN_142ad6390()
{
    FUN_141b41d40(DAT_145addef8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8650);
}
}   // namespace f4m_142ad6390

// @f4 0x142ad63c0
namespace f4m_142ad63c0 {
class BSFixedString;
extern BSFixedString DAT_145addf38;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8660();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad63c0()
{
    FUN_141b41d40(&DAT_145addf38, "ScriptObject");
    FUN_142936bcc(FUN_142bf8660);
}
}   // namespace f4m_142ad63c0

// @f4 0x142ad63f0
namespace f4m_142ad63f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf18[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8670();

void FUN_142ad63f0()
{
    FUN_141b41d40(DAT_145addf18, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8670);
}
}   // namespace f4m_142ad63f0

// @f4 0x142ad6420
namespace f4m_142ad6420 {
class BSFixedString;
extern BSFixedString DAT_145addf30;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8680();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6420()
{
    FUN_141b41d40(&DAT_145addf30, "self");
    FUN_142936bcc(FUN_142bf8680);
}
}   // namespace f4m_142ad6420

// @f4 0x142ad6450
namespace f4m_142ad6450 {
class BSFixedString;
extern BSFixedString DAT_145addf28;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8690();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6450()
{
    FUN_141b41d40(&DAT_145addf28, "::State");
    FUN_142936bcc(FUN_142bf8690);
}
}   // namespace f4m_142ad6450

// @f4 0x142ad6480
namespace f4m_142ad6480 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf20[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf86a0();

void FUN_142ad6480()
{
    FUN_141b41d40(DAT_145addf20, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf86a0);
}
}   // namespace f4m_142ad6480

// @f4 0x142ad64b0
namespace f4m_142ad64b0 {
class BSFixedString;
extern BSFixedString DAT_145addf60;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf86b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad64b0()
{
    FUN_141b41d40(&DAT_145addf60, "ScriptObject");
    FUN_142936bcc(FUN_142bf86b0);
}
}   // namespace f4m_142ad64b0

// @f4 0x142ad64e0
namespace f4m_142ad64e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf40[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf86c0();

void FUN_142ad64e0()
{
    FUN_141b41d40(DAT_145addf40, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf86c0);
}
}   // namespace f4m_142ad64e0

// @f4 0x142ad6510
namespace f4m_142ad6510 {
class BSFixedString;
extern BSFixedString DAT_145addf58;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf86d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6510()
{
    FUN_141b41d40(&DAT_145addf58, "self");
    FUN_142936bcc(FUN_142bf86d0);
}
}   // namespace f4m_142ad6510

// @f4 0x142ad6540
namespace f4m_142ad6540 {
class BSFixedString;
extern BSFixedString DAT_145addf50;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf86e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6540()
{
    FUN_141b41d40(&DAT_145addf50, "::State");
    FUN_142936bcc(FUN_142bf86e0);
}
}   // namespace f4m_142ad6540

// @f4 0x142ad6570
namespace f4m_142ad6570 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf48[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf86f0();

void FUN_142ad6570()
{
    FUN_141b41d40(DAT_145addf48, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf86f0);
}
}   // namespace f4m_142ad6570

// @f4 0x142ad65a0
namespace f4m_142ad65a0 {
class BSFixedString;
extern BSFixedString DAT_145addf88;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8700();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad65a0()
{
    FUN_141b41d40(&DAT_145addf88, "ScriptObject");
    FUN_142936bcc(FUN_142bf8700);
}
}   // namespace f4m_142ad65a0

// @f4 0x142ad65d0
namespace f4m_142ad65d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf68[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8710();

void FUN_142ad65d0()
{
    FUN_141b41d40(DAT_145addf68, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8710);
}
}   // namespace f4m_142ad65d0

// @f4 0x142ad6600
namespace f4m_142ad6600 {
class BSFixedString;
extern BSFixedString DAT_145addf80;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8720();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6600()
{
    FUN_141b41d40(&DAT_145addf80, "self");
    FUN_142936bcc(FUN_142bf8720);
}
}   // namespace f4m_142ad6600

// @f4 0x142ad6630
namespace f4m_142ad6630 {
class BSFixedString;
extern BSFixedString DAT_145addf78;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8730();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6630()
{
    FUN_141b41d40(&DAT_145addf78, "::State");
    FUN_142936bcc(FUN_142bf8730);
}
}   // namespace f4m_142ad6630

// @f4 0x142ad6660
namespace f4m_142ad6660 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf70[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8740();

void FUN_142ad6660()
{
    FUN_141b41d40(DAT_145addf70, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8740);
}
}   // namespace f4m_142ad6660

// @f4 0x142ad6690
namespace f4m_142ad6690 {
class BSFixedString;
extern BSFixedString DAT_145addfb0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8750();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6690()
{
    FUN_141b41d40(&DAT_145addfb0, "ScriptObject");
    FUN_142936bcc(FUN_142bf8750);
}
}   // namespace f4m_142ad6690

// @f4 0x142ad66c0
namespace f4m_142ad66c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf90[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8760();

void FUN_142ad66c0()
{
    FUN_141b41d40(DAT_145addf90, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8760);
}
}   // namespace f4m_142ad66c0

// @f4 0x142ad66f0
namespace f4m_142ad66f0 {
class BSFixedString;
extern BSFixedString DAT_145addfa8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8770();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad66f0()
{
    FUN_141b41d40(&DAT_145addfa8, "self");
    FUN_142936bcc(FUN_142bf8770);
}
}   // namespace f4m_142ad66f0

// @f4 0x142ad6720
namespace f4m_142ad6720 {
class BSFixedString;
extern BSFixedString DAT_145addfa0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8780();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6720()
{
    FUN_141b41d40(&DAT_145addfa0, "::State");
    FUN_142936bcc(FUN_142bf8780);
}
}   // namespace f4m_142ad6720

// @f4 0x142ad6750
namespace f4m_142ad6750 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addf98[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8790();

void FUN_142ad6750()
{
    FUN_141b41d40(DAT_145addf98, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8790);
}
}   // namespace f4m_142ad6750

// @f4 0x142ad67f0
namespace f4m_142ad67f0 {
extern float DAT_145addff0;
extern float DAT_145addffc;

// Derives one global setting from another at startup.
void FUN_142ad67f0()
{
    DAT_145addffc = DAT_145addff0 * 15.0f;
}
}   // namespace f4m_142ad67f0

// @f4 0x142ad6810
namespace f4m_142ad6810 {
extern float DAT_143817c08;
extern float DAT_145addff0;

void FUN_142ad6810()
{
    DAT_145addff0 = DAT_143817c08;
}
}   // namespace f4m_142ad6810

// @f4 0x142ad6830
namespace f4m_142ad6830 {
extern unsigned char DAT_145addfe8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad6830()
{
	FUN_1414a5bf0(DAT_145addfe8, 0);
}
}   // namespace f4m_142ad6830

// @f4 0x142ad6840
namespace f4m_142ad6840 {
extern float DAT_143817c3c;
extern float DAT_145ade004;

// Derives one global setting from another at startup.
void FUN_142ad6840()
{
    DAT_145ade004 = 1.0f / DAT_143817c3c;
}
}   // namespace f4m_142ad6840

// @f4 0x142ad6860
namespace f4m_142ad6860 {
extern float DAT_145addffc;
extern float DAT_145ade000;

void FUN_142ad6860()
{
    DAT_145ade000 = DAT_145addffc;
}
}   // namespace f4m_142ad6860

// @f4 0x142ad6880
namespace f4m_142ad6880 {
extern float DAT_145addff0;
extern float DAT_145addff4;

void FUN_142ad6880()
{
    DAT_145addff4 = DAT_145addff0;
}
}   // namespace f4m_142ad6880

// @f4 0x142ad68a0
namespace f4m_142ad68a0 {
extern float DAT_145addff0;
extern float DAT_145addff8;

void FUN_142ad68a0()
{
    DAT_145addff8 = DAT_145addff0;
}
}   // namespace f4m_142ad68a0

// @f4 0x142ad68c0
namespace f4m_142ad68c0 {
class BSFixedString;
extern BSFixedString DAT_145addfe0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8830();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad68c0()
{
    FUN_141b41d40(&DAT_145addfe0, "ScriptObject");
    FUN_142936bcc(FUN_142bf8830);
}
}   // namespace f4m_142ad68c0

// @f4 0x142ad68f0
namespace f4m_142ad68f0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addfc0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8840();

void FUN_142ad68f0()
{
    FUN_141b41d40(DAT_145addfc0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8840);
}
}   // namespace f4m_142ad68f0

// @f4 0x142ad6920
namespace f4m_142ad6920 {
class BSFixedString;
extern BSFixedString DAT_145addfd8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8850();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6920()
{
    FUN_141b41d40(&DAT_145addfd8, "self");
    FUN_142936bcc(FUN_142bf8850);
}
}   // namespace f4m_142ad6920

// @f4 0x142ad6950
namespace f4m_142ad6950 {
class BSFixedString;
extern BSFixedString DAT_145addfd0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8860();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6950()
{
    FUN_141b41d40(&DAT_145addfd0, "::State");
    FUN_142936bcc(FUN_142bf8860);
}
}   // namespace f4m_142ad6950

// @f4 0x142ad6980
namespace f4m_142ad6980 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145addfc8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8870();

void FUN_142ad6980()
{
    FUN_141b41d40(DAT_145addfc8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8870);
}
}   // namespace f4m_142ad6980

// @f4 0x142ad69b0
namespace f4m_142ad69b0 {
extern float DAT_145ade004;
extern float DAT_145ade020;
extern float DAT_145ade024;
extern float DAT_145ade028;

void FUN_142ad69b0()
{
	DAT_145ade020 = DAT_145ade004;
	DAT_145ade024 = DAT_145ade004;
	DAT_145ade028 = DAT_145ade004;
}
}   // namespace f4m_142ad69b0

// @f4 0x142ad69e0
namespace f4m_142ad69e0 {
extern float DAT_143817c3c;
extern float DAT_145ade010;
extern float DAT_145ade014;
extern float DAT_145ade018;

void FUN_142ad69e0()
{
	DAT_145ade010 = DAT_143817c3c;
	DAT_145ade014 = DAT_143817c3c;
	DAT_145ade018 = DAT_143817c3c;
}
}   // namespace f4m_142ad69e0

// @f4 0x142ad6a10
namespace f4m_142ad6a10 {
class BSFixedString;
extern BSFixedString DAT_145ade050;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8880();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6a10()
{
    FUN_141b41d40(&DAT_145ade050, "ScriptObject");
    FUN_142936bcc(FUN_142bf8880);
}
}   // namespace f4m_142ad6a10

// @f4 0x142ad6a40
namespace f4m_142ad6a40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade030[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8890();

void FUN_142ad6a40()
{
    FUN_141b41d40(DAT_145ade030, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8890);
}
}   // namespace f4m_142ad6a40

// @f4 0x142ad6a70
namespace f4m_142ad6a70 {
class BSFixedString;
extern BSFixedString DAT_145ade048;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf88a0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6a70()
{
    FUN_141b41d40(&DAT_145ade048, "self");
    FUN_142936bcc(FUN_142bf88a0);
}
}   // namespace f4m_142ad6a70

// @f4 0x142ad6aa0
namespace f4m_142ad6aa0 {
class BSFixedString;
extern BSFixedString DAT_145ade040;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf88b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6aa0()
{
    FUN_141b41d40(&DAT_145ade040, "::State");
    FUN_142936bcc(FUN_142bf88b0);
}
}   // namespace f4m_142ad6aa0

// @f4 0x142ad6ad0
namespace f4m_142ad6ad0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade038[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf88c0();

void FUN_142ad6ad0()
{
    FUN_141b41d40(DAT_145ade038, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf88c0);
}
}   // namespace f4m_142ad6ad0

// @f4 0x142ad6b00
namespace f4m_142ad6b00 {
class BSFixedString;
extern BSFixedString DAT_145ade078;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf88d0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6b00()
{
    FUN_141b41d40(&DAT_145ade078, "ScriptObject");
    FUN_142936bcc(FUN_142bf88d0);
}
}   // namespace f4m_142ad6b00

// @f4 0x142ad6b30
namespace f4m_142ad6b30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade058[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf88e0();

void FUN_142ad6b30()
{
    FUN_141b41d40(DAT_145ade058, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf88e0);
}
}   // namespace f4m_142ad6b30

// @f4 0x142ad6b60
namespace f4m_142ad6b60 {
class BSFixedString;
extern BSFixedString DAT_145ade070;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf88f0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6b60()
{
    FUN_141b41d40(&DAT_145ade070, "self");
    FUN_142936bcc(FUN_142bf88f0);
}
}   // namespace f4m_142ad6b60

// @f4 0x142ad6b90
namespace f4m_142ad6b90 {
class BSFixedString;
extern BSFixedString DAT_145ade068;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8900();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6b90()
{
    FUN_141b41d40(&DAT_145ade068, "::State");
    FUN_142936bcc(FUN_142bf8900);
}
}   // namespace f4m_142ad6b90

// @f4 0x142ad6bc0
namespace f4m_142ad6bc0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade060[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8910();

void FUN_142ad6bc0()
{
    FUN_141b41d40(DAT_145ade060, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8910);
}
}   // namespace f4m_142ad6bc0

// @f4 0x142ad6bf0
namespace f4m_142ad6bf0 {
class BSFixedString;
extern BSFixedString DAT_145ade0a0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8920();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6bf0()
{
    FUN_141b41d40(&DAT_145ade0a0, "ScriptObject");
    FUN_142936bcc(FUN_142bf8920);
}
}   // namespace f4m_142ad6bf0

// @f4 0x142ad6c20
namespace f4m_142ad6c20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade080[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8930();

void FUN_142ad6c20()
{
    FUN_141b41d40(DAT_145ade080, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8930);
}
}   // namespace f4m_142ad6c20

// @f4 0x142ad6c50
namespace f4m_142ad6c50 {
class BSFixedString;
extern BSFixedString DAT_145ade098;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8940();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6c50()
{
    FUN_141b41d40(&DAT_145ade098, "self");
    FUN_142936bcc(FUN_142bf8940);
}
}   // namespace f4m_142ad6c50

// @f4 0x142ad6c80
namespace f4m_142ad6c80 {
class BSFixedString;
extern BSFixedString DAT_145ade090;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8950();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6c80()
{
    FUN_141b41d40(&DAT_145ade090, "::State");
    FUN_142936bcc(FUN_142bf8950);
}
}   // namespace f4m_142ad6c80

// @f4 0x142ad6cb0
namespace f4m_142ad6cb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade088[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8960();

void FUN_142ad6cb0()
{
    FUN_141b41d40(DAT_145ade088, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8960);
}
}   // namespace f4m_142ad6cb0

// @f4 0x142ad6d00
namespace f4m_142ad6d00 {
extern unsigned char DAT_145ade0d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ad6d00()
{
	FUN_1414a5bf0(DAT_145ade0d0, 0);
}
}   // namespace f4m_142ad6d00

// @f4 0x142ad6d10
namespace f4m_142ad6d10 {
class BSFixedString;
extern BSFixedString DAT_145ade0c8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8990();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6d10()
{
    FUN_141b41d40(&DAT_145ade0c8, "ScriptObject");
    FUN_142936bcc(FUN_142bf8990);
}
}   // namespace f4m_142ad6d10

// @f4 0x142ad6d40
namespace f4m_142ad6d40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade0a8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf89a0();

void FUN_142ad6d40()
{
    FUN_141b41d40(DAT_145ade0a8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf89a0);
}
}   // namespace f4m_142ad6d40

// @f4 0x142ad6d70
namespace f4m_142ad6d70 {
class BSFixedString;
extern BSFixedString DAT_145ade0c0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf89b0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6d70()
{
    FUN_141b41d40(&DAT_145ade0c0, "self");
    FUN_142936bcc(FUN_142bf89b0);
}
}   // namespace f4m_142ad6d70

// @f4 0x142ad6da0
namespace f4m_142ad6da0 {
class BSFixedString;
extern BSFixedString DAT_145ade0b8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf89c0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6da0()
{
    FUN_141b41d40(&DAT_145ade0b8, "::State");
    FUN_142936bcc(FUN_142bf89c0);
}
}   // namespace f4m_142ad6da0

// @f4 0x142ad6dd0
namespace f4m_142ad6dd0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade0b0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf89d0();

void FUN_142ad6dd0()
{
    FUN_141b41d40(DAT_145ade0b0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf89d0);
}
}   // namespace f4m_142ad6dd0

// @f4 0x142ad6e00
namespace f4m_142ad6e00 {
class BSFixedString;
extern BSFixedString DAT_145ade0f8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf89e0();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6e00()
{
    FUN_141b41d40(&DAT_145ade0f8, "ScriptObject");
    FUN_142936bcc(FUN_142bf89e0);
}
}   // namespace f4m_142ad6e00

// @f4 0x142ad6e30
namespace f4m_142ad6e30 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade0d8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf89f0();

void FUN_142ad6e30()
{
    FUN_141b41d40(DAT_145ade0d8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf89f0);
}
}   // namespace f4m_142ad6e30

// @f4 0x142ad6e60
namespace f4m_142ad6e60 {
class BSFixedString;
extern BSFixedString DAT_145ade0f0;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a00();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6e60()
{
    FUN_141b41d40(&DAT_145ade0f0, "self");
    FUN_142936bcc(FUN_142bf8a00);
}
}   // namespace f4m_142ad6e60

// @f4 0x142ad6e90
namespace f4m_142ad6e90 {
class BSFixedString;
extern BSFixedString DAT_145ade0e8;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a10();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6e90()
{
    FUN_141b41d40(&DAT_145ade0e8, "::State");
    FUN_142936bcc(FUN_142bf8a10);
}
}   // namespace f4m_142ad6e90

// @f4 0x142ad6ec0
namespace f4m_142ad6ec0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade0e0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8a20();

void FUN_142ad6ec0()
{
    FUN_141b41d40(DAT_145ade0e0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8a20);
}
}   // namespace f4m_142ad6ec0

// @f4 0x142ad6ef0
namespace f4m_142ad6ef0 {
class BSFixedString;
extern BSFixedString DAT_145ade100;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a30();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6ef0()
{
    FUN_141b41d40(&DAT_145ade100, "conditional");
    FUN_142936bcc(FUN_142bf8a30);
}
}   // namespace f4m_142ad6ef0

// @f4 0x142ad6f20
namespace f4m_142ad6f20 {
class BSFixedString;
extern BSFixedString DAT_145ade128;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a40();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6f20()
{
    FUN_141b41d40(&DAT_145ade128, "ScriptObject");
    FUN_142936bcc(FUN_142bf8a40);
}
}   // namespace f4m_142ad6f20

// @f4 0x142ad6f50
namespace f4m_142ad6f50 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade108[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8a50();

void FUN_142ad6f50()
{
    FUN_141b41d40(DAT_145ade108, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8a50);
}
}   // namespace f4m_142ad6f50

// @f4 0x142ad6f80
namespace f4m_142ad6f80 {
class BSFixedString;
extern BSFixedString DAT_145ade120;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a60();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6f80()
{
    FUN_141b41d40(&DAT_145ade120, "self");
    FUN_142936bcc(FUN_142bf8a60);
}
}   // namespace f4m_142ad6f80

// @f4 0x142ad6fb0
namespace f4m_142ad6fb0 {
class BSFixedString;
extern BSFixedString DAT_145ade118;

void FUN_141b41d40(BSFixedString* string, const char* value);
void FUN_142bf8a70();
int FUN_142936bcc(void (*cleanup)());

void FUN_142ad6fb0()
{
    FUN_141b41d40(&DAT_145ade118, "::State");
    FUN_142936bcc(FUN_142bf8a70);
}
}   // namespace f4m_142ad6fb0

// @f4 0x142ad6fe0
namespace f4m_142ad6fe0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145ade110[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bf8a80();

void FUN_142ad6fe0()
{
    FUN_141b41d40(DAT_145ade110, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bf8a80);
}
}   // namespace f4m_142ad6fe0
