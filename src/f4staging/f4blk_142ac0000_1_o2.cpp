// src/f4staging/f4blk_142ac0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac1040
namespace f4m_142ac1040 {
struct CombatPathRegistration
{
    const void* const* dispatch;
};

extern CombatPathRegistration DAT_145ada870;
extern CombatPathRegistration DAT_145ada878;
extern CombatPathRegistration DAT_145ada880;
extern CombatPathRegistration DAT_145ada888;
extern const void* const DAT_142d7d530[];
extern const void* const DAT_142d7d550[];
extern const void* const DAT_142d7d570[];
extern const void* const DAT_142d7d590[];

void FUN_141203ad0(CombatPathRegistration* registration);
void FUN_141202d50(CombatPathRegistration* registration);
void FUN_141201fd0(CombatPathRegistration* registration);
void FUN_141201250(CombatPathRegistration* registration);
void DAT_142bedcb0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142ac1040()
{
    FUN_141203ad0(&DAT_145ada870);
    FUN_141202d50(&DAT_145ada878);
    FUN_141201fd0(&DAT_145ada880);
    FUN_141201250(&DAT_145ada888);

    DAT_145ada870.dispatch = DAT_142d7d530;
    DAT_145ada878.dispatch = DAT_142d7d550;
    DAT_145ada880.dispatch = DAT_142d7d570;
    DAT_145ada888.dispatch = DAT_142d7d590;
    return FUN_142936bcc(DAT_142bedcb0);
}
}   // namespace f4m_142ac1040

// @f4 0x142ac10c0
namespace f4m_142ac10c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada850;
extern StaticObject DAT_145ada858;
extern StaticObject DAT_145ada860;
extern StaticObject DAT_145ada868;
extern char DAT_142d7d2b0;
extern char DAT_142d7d2d0;
extern char DAT_142d7d2f0;
extern char DAT_142d7d310;

void DAT_142bedce0();

void FUN_141203b90(StaticObject* object);
void FUN_141202e10(StaticObject* object);
void FUN_141202090(StaticObject* object);
void FUN_141201310(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac10c0()
{
    FUN_141203b90(&DAT_145ada850);
    FUN_141202e10(&DAT_145ada858);
    FUN_141202090(&DAT_145ada860);
    FUN_141201310(&DAT_145ada868);
    DAT_145ada850.vtable = &DAT_142d7d2b0;
    DAT_145ada858.vtable = &DAT_142d7d2d0;
    DAT_145ada860.vtable = &DAT_142d7d2f0;
    DAT_145ada868.vtable = &DAT_142d7d310;
    return FUN_142936bcc(DAT_142bedce0);
}
}   // namespace f4m_142ac10c0

// @f4 0x142ac1140
namespace f4m_142ac1140 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada830;
extern StaticObject DAT_145ada838;
extern StaticObject DAT_145ada840;
extern StaticObject DAT_145ada848;
extern char DAT_142d7d030;
extern char DAT_142d7d050;
extern char DAT_142d7d070;
extern char DAT_142d7d090;

void DAT_142bedd10();

void FUN_141203c50(StaticObject* object);
void FUN_141202ed0(StaticObject* object);
void FUN_141202150(StaticObject* object);
void FUN_1412013d0(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1140()
{
    FUN_141203c50(&DAT_145ada830);
    FUN_141202ed0(&DAT_145ada838);
    FUN_141202150(&DAT_145ada840);
    FUN_1412013d0(&DAT_145ada848);
    DAT_145ada830.vtable = &DAT_142d7d030;
    DAT_145ada838.vtable = &DAT_142d7d050;
    DAT_145ada840.vtable = &DAT_142d7d070;
    DAT_145ada848.vtable = &DAT_142d7d090;
    return FUN_142936bcc(DAT_142bedd10);
}
}   // namespace f4m_142ac1140

// @f4 0x142ac11c0
namespace f4m_142ac11c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6f0;
extern StaticObject DAT_145ada6f8;
extern StaticObject DAT_145ada700;
extern StaticObject DAT_145ada708;
extern char DAT_142d7b730;
extern char DAT_142d7b750;
extern char DAT_142d7b770;
extern char DAT_142d7b790;

void DAT_142bedd40();

void FUN_141203d10(StaticObject* object);
void FUN_141202f90(StaticObject* object);
void FUN_141202210(StaticObject* object);
void FUN_141201490(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac11c0()
{
    FUN_141203d10(&DAT_145ada6f0);
    FUN_141202f90(&DAT_145ada6f8);
    FUN_141202210(&DAT_145ada700);
    FUN_141201490(&DAT_145ada708);
    DAT_145ada6f0.vtable = &DAT_142d7b730;
    DAT_145ada6f8.vtable = &DAT_142d7b750;
    DAT_145ada700.vtable = &DAT_142d7b770;
    DAT_145ada708.vtable = &DAT_142d7b790;
    return FUN_142936bcc(DAT_142bedd40);
}
}   // namespace f4m_142ac11c0

// @f4 0x142ac1240
namespace f4m_142ac1240 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada710;
extern StaticObject DAT_145ada718;
extern StaticObject DAT_145ada720;
extern StaticObject DAT_145ada728;
extern char DAT_142d7b9b0;
extern char DAT_142d7b9d0;
extern char DAT_142d7b9f0;
extern char DAT_142d7ba10;

void DAT_142bedd70();

void FUN_141203dd0(StaticObject* object);
void FUN_141203050(StaticObject* object);
void FUN_1412022d0(StaticObject* object);
void FUN_141201550(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1240()
{
    FUN_141203dd0(&DAT_145ada710);
    FUN_141203050(&DAT_145ada718);
    FUN_1412022d0(&DAT_145ada720);
    FUN_141201550(&DAT_145ada728);
    DAT_145ada710.vtable = &DAT_142d7b9b0;
    DAT_145ada718.vtable = &DAT_142d7b9d0;
    DAT_145ada720.vtable = &DAT_142d7b9f0;
    DAT_145ada728.vtable = &DAT_142d7ba10;
    return FUN_142936bcc(DAT_142bedd70);
}
}   // namespace f4m_142ac1240

// @f4 0x142ac12c0
namespace f4m_142ac12c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada810;
extern StaticObject DAT_145ada818;
extern StaticObject DAT_145ada820;
extern StaticObject DAT_145ada828;
extern char DAT_142d7cdb0;
extern char DAT_142d7cdd0;
extern char DAT_142d7cdf0;
extern char DAT_142d7ce10;

void DAT_142bedda0();

void FUN_141203e90(StaticObject* object);
void FUN_141203110(StaticObject* object);
void FUN_141202390(StaticObject* object);
void FUN_141201610(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac12c0()
{
    FUN_141203e90(&DAT_145ada810);
    FUN_141203110(&DAT_145ada818);
    FUN_141202390(&DAT_145ada820);
    FUN_141201610(&DAT_145ada828);
    DAT_145ada810.vtable = &DAT_142d7cdb0;
    DAT_145ada818.vtable = &DAT_142d7cdd0;
    DAT_145ada820.vtable = &DAT_142d7cdf0;
    DAT_145ada828.vtable = &DAT_142d7ce10;
    return FUN_142936bcc(DAT_142bedda0);
}
}   // namespace f4m_142ac12c0

// @f4 0x142ac1340
namespace f4m_142ac1340 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada790;
extern StaticObject DAT_145ada798;
extern StaticObject DAT_145ada7a0;
extern StaticObject DAT_145ada7a8;
extern char DAT_142d7c3b0;
extern char DAT_142d7c3d0;
extern char DAT_142d7c3f0;
extern char DAT_142d7c410;

void DAT_142beddd0();

void FUN_141203f50(StaticObject* object);
void FUN_1412031d0(StaticObject* object);
void FUN_141202450(StaticObject* object);
void FUN_1412016d0(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1340()
{
    FUN_141203f50(&DAT_145ada790);
    FUN_1412031d0(&DAT_145ada798);
    FUN_141202450(&DAT_145ada7a0);
    FUN_1412016d0(&DAT_145ada7a8);
    DAT_145ada790.vtable = &DAT_142d7c3b0;
    DAT_145ada798.vtable = &DAT_142d7c3d0;
    DAT_145ada7a0.vtable = &DAT_142d7c3f0;
    DAT_145ada7a8.vtable = &DAT_142d7c410;
    return FUN_142936bcc(DAT_142beddd0);
}
}   // namespace f4m_142ac1340

// @f4 0x142ac13c0
namespace f4m_142ac13c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6d0;
extern StaticObject DAT_145ada6d8;
extern StaticObject DAT_145ada6e0;
extern StaticObject DAT_145ada6e8;
extern char DAT_142d7b4b0;
extern char DAT_142d7b4d0;
extern char DAT_142d7b4f0;
extern char DAT_142d7b510;

void DAT_142bede00();

void FUN_141204010(StaticObject* object);
void FUN_141203290(StaticObject* object);
void FUN_141202510(StaticObject* object);
void FUN_141201790(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac13c0()
{
    FUN_141204010(&DAT_145ada6d0);
    FUN_141203290(&DAT_145ada6d8);
    FUN_141202510(&DAT_145ada6e0);
    FUN_141201790(&DAT_145ada6e8);
    DAT_145ada6d0.vtable = &DAT_142d7b4b0;
    DAT_145ada6d8.vtable = &DAT_142d7b4d0;
    DAT_145ada6e0.vtable = &DAT_142d7b4f0;
    DAT_145ada6e8.vtable = &DAT_142d7b510;
    return FUN_142936bcc(DAT_142bede00);
}
}   // namespace f4m_142ac13c0

// @f4 0x142ac1440
namespace f4m_142ac1440 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada690;
extern StaticObject DAT_145ada698;
extern StaticObject DAT_145ada6a0;
extern StaticObject DAT_145ada6a8;
extern char DAT_142d7afb0;
extern char DAT_142d7afd0;
extern char DAT_142d7aff0;
extern char DAT_142d7b010;

void DAT_142bede30();

void FUN_1412040d0(StaticObject* object);
void FUN_141203350(StaticObject* object);
void FUN_1412025d0(StaticObject* object);
void FUN_141201850(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1440()
{
    FUN_1412040d0(&DAT_145ada690);
    FUN_141203350(&DAT_145ada698);
    FUN_1412025d0(&DAT_145ada6a0);
    FUN_141201850(&DAT_145ada6a8);
    DAT_145ada690.vtable = &DAT_142d7afb0;
    DAT_145ada698.vtable = &DAT_142d7afd0;
    DAT_145ada6a0.vtable = &DAT_142d7aff0;
    DAT_145ada6a8.vtable = &DAT_142d7b010;
    return FUN_142936bcc(DAT_142bede30);
}
}   // namespace f4m_142ac1440

// @f4 0x142ac14c0
namespace f4m_142ac14c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada6b0;
extern StaticObject DAT_145ada6b8;
extern StaticObject DAT_145ada6c0;
extern StaticObject DAT_145ada6c8;
extern char DAT_142d7b230;
extern char DAT_142d7b250;
extern char DAT_142d7b270;
extern char DAT_142d7b290;

void DAT_142bede60();

void FUN_141204190(StaticObject* object);
void FUN_141203410(StaticObject* object);
void FUN_141202690(StaticObject* object);
void FUN_141201910(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac14c0()
{
    FUN_141204190(&DAT_145ada6b0);
    FUN_141203410(&DAT_145ada6b8);
    FUN_141202690(&DAT_145ada6c0);
    FUN_141201910(&DAT_145ada6c8);
    DAT_145ada6b0.vtable = &DAT_142d7b230;
    DAT_145ada6b8.vtable = &DAT_142d7b250;
    DAT_145ada6c0.vtable = &DAT_142d7b270;
    DAT_145ada6c8.vtable = &DAT_142d7b290;
    return FUN_142936bcc(DAT_142bede60);
}
}   // namespace f4m_142ac14c0

// @f4 0x142ac1540
namespace f4m_142ac1540 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada770;
extern StaticObject DAT_145ada778;
extern StaticObject DAT_145ada780;
extern StaticObject DAT_145ada788;
extern char DAT_142d7c130;
extern char DAT_142d7c150;
extern char DAT_142d7c170;
extern char DAT_142d7c190;

void DAT_142bede90();

void FUN_141204250(StaticObject* object);
void FUN_1412034d0(StaticObject* object);
void FUN_141202750(StaticObject* object);
void FUN_1412019d0(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1540()
{
    FUN_141204250(&DAT_145ada770);
    FUN_1412034d0(&DAT_145ada778);
    FUN_141202750(&DAT_145ada780);
    FUN_1412019d0(&DAT_145ada788);
    DAT_145ada770.vtable = &DAT_142d7c130;
    DAT_145ada778.vtable = &DAT_142d7c150;
    DAT_145ada780.vtable = &DAT_142d7c170;
    DAT_145ada788.vtable = &DAT_142d7c190;
    return FUN_142936bcc(DAT_142bede90);
}
}   // namespace f4m_142ac1540

// @f4 0x142ac15c0
namespace f4m_142ac15c0 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada730;
extern StaticObject DAT_145ada738;
extern StaticObject DAT_145ada740;
extern StaticObject DAT_145ada748;
extern char DAT_142d7bc30;
extern char DAT_142d7bc50;
extern char DAT_142d7bc70;
extern char DAT_142d7bc90;

void DAT_142bedec0();

void FUN_141204310(StaticObject* object);
void FUN_141203590(StaticObject* object);
void FUN_141202810(StaticObject* object);
void FUN_141201a90(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac15c0()
{
    FUN_141204310(&DAT_145ada730);
    FUN_141203590(&DAT_145ada738);
    FUN_141202810(&DAT_145ada740);
    FUN_141201a90(&DAT_145ada748);
    DAT_145ada730.vtable = &DAT_142d7bc30;
    DAT_145ada738.vtable = &DAT_142d7bc50;
    DAT_145ada740.vtable = &DAT_142d7bc70;
    DAT_145ada748.vtable = &DAT_142d7bc90;
    return FUN_142936bcc(DAT_142bedec0);
}
}   // namespace f4m_142ac15c0

// @f4 0x142ac1640
namespace f4m_142ac1640 {

struct StaticObject {
    void* vtable;
};

extern StaticObject DAT_145ada750;
extern StaticObject DAT_145ada758;
extern StaticObject DAT_145ada760;
extern StaticObject DAT_145ada768;
extern char DAT_142d7beb0;
extern char DAT_142d7bed0;
extern char DAT_142d7bef0;
extern char DAT_142d7bf10;

void DAT_142bedef0();

void FUN_1412043d0(StaticObject* object);
void FUN_141203650(StaticObject* object);
void FUN_1412028d0(StaticObject* object);
void FUN_141201b50(StaticObject* object);
int FUN_142936bcc(void (*callback)());

// Static initialiser: constructs four registered objects, sets their vtables, registers the cleanup.
int FUN_142ac1640()
{
    FUN_1412043d0(&DAT_145ada750);
    FUN_141203650(&DAT_145ada758);
    FUN_1412028d0(&DAT_145ada760);
    FUN_141201b50(&DAT_145ada768);
    DAT_145ada750.vtable = &DAT_142d7beb0;
    DAT_145ada758.vtable = &DAT_142d7bed0;
    DAT_145ada760.vtable = &DAT_142d7bef0;
    DAT_145ada768.vtable = &DAT_142d7bf10;
    return FUN_142936bcc(DAT_142bedef0);
}
}   // namespace f4m_142ac1640

// @f4 0x142ac16c0
namespace f4m_142ac16c0 {
extern unsigned char DAT_145ada8a0[];
void FUN_141204670(void*);
void FUN_142936bcc(void (*)());
void FUN_142bedf20();

void FUN_142ac16c0()
{
    FUN_141204670(DAT_145ada8a0);
    FUN_142936bcc(FUN_142bedf20);
}
}   // namespace f4m_142ac16c0

// @f4 0x142ac16e0
namespace f4m_142ac16e0 {
extern float DAT_145ada684;
extern float DAT_145ada930;
extern float DAT_145ada934;
extern float DAT_145ada938;

void FUN_142ac16e0()
{
	DAT_145ada930 = DAT_145ada684;
	DAT_145ada934 = DAT_145ada684;
	DAT_145ada938 = DAT_145ada684;
}
}   // namespace f4m_142ac16e0

// @f4 0x142ac1710
namespace f4m_142ac1710 {
extern float DAT_1437f1038;
extern float DAT_145ada920;
extern float DAT_145ada924;
extern float DAT_145ada928;

void FUN_142ac1710()
{
	DAT_145ada920 = DAT_1437f1038;
	DAT_145ada924 = DAT_1437f1038;
	DAT_145ada928 = DAT_1437f1038;
}
}   // namespace f4m_142ac1710

// @f4 0x142ac1740
namespace f4m_142ac1740 {
extern unsigned char DAT_1438cd038[];
void FUN_142bedf30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac1740() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bedf30);
}
}   // namespace f4m_142ac1740

// @f4 0x142ac1770
namespace f4m_142ac1770 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1770()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1770

// @f4 0x142ac1780
namespace f4m_142ac1780 {
void FUN_142936bcc(void (*)());
void FUN_142bedf90();

void FUN_142ac1780()
{
    FUN_142936bcc(FUN_142bedf90);
}
}   // namespace f4m_142ac1780

// @f4 0x142ac1790
namespace f4m_142ac1790 {
void FUN_142936bcc(void (*)());
void FUN_142bedfa0();

void FUN_142ac1790()
{
    FUN_142936bcc(FUN_142bedfa0);
}
}   // namespace f4m_142ac1790

// @f4 0x142ac17a0
namespace f4m_142ac17a0 {
void FUN_142936bcc(void (*)());
void FUN_142bedfb0();

void FUN_142ac17a0()
{
    FUN_142936bcc(FUN_142bedfb0);
}
}   // namespace f4m_142ac17a0

// @f4 0x142ac17b0
namespace f4m_142ac17b0 {
extern float DAT_145adabf0;
extern float DAT_142c494e8;
extern float DAT_145adabfc;

void FUN_142ac17b0()
{
	DAT_145adabfc = DAT_142c494e8 * DAT_145adabf0;
}
}   // namespace f4m_142ac17b0

// @f4 0x142ac17d0
namespace f4m_142ac17d0 {
extern float DAT_1438043cc;
extern float DAT_145adabf0;

void FUN_142ac17d0()
{
    DAT_145adabf0 = DAT_1438043cc;
}
}   // namespace f4m_142ac17d0

// @f4 0x142ac17f0
namespace f4m_142ac17f0 {
extern float DAT_145adabf0;
extern float DAT_142c66a6c;
extern float DAT_145adac04;

void FUN_142ac17f0()
{
	DAT_145adac04 = DAT_142c66a6c * DAT_145adabf0;
}
}   // namespace f4m_142ac17f0

// @f4 0x142ac1810
namespace f4m_142ac1810 {
extern unsigned char DAT_145adac08[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac1810()
{
	FUN_1414a5bf0(DAT_145adac08, 0);
}
}   // namespace f4m_142ac1810

// @f4 0x142ac1820
namespace f4m_142ac1820 {
extern float DAT_143804408;
extern float DAT_145adac10;

float FUN_142ac1820()
{
    DAT_145adac10 = 1.0f / DAT_143804408;
    return 1.0f / DAT_143804408;
}
}   // namespace f4m_142ac1820

// @f4 0x142ac1840
namespace f4m_142ac1840 {
extern float DAT_145adabfc;
extern float DAT_145adac00;

void FUN_142ac1840()
{
    DAT_145adac00 = DAT_145adabfc;
}
}   // namespace f4m_142ac1840

// @f4 0x142ac1860
namespace f4m_142ac1860 {
extern float DAT_145adabf0;
extern float DAT_145adabf4;

void FUN_142ac1860()
{
    DAT_145adabf4 = DAT_145adabf0;
}
}   // namespace f4m_142ac1860

// @f4 0x142ac1880
namespace f4m_142ac1880 {
extern float DAT_145adabf0;
extern float DAT_145adabf8;

void FUN_142ac1880()
{
    DAT_145adabf8 = DAT_145adabf0;
}
}   // namespace f4m_142ac1880

// @f4 0x142ac18a0
namespace f4m_142ac18a0 {
extern float DAT_145adac10;
extern float DAT_145adac30;
extern float DAT_145adac34;
extern float DAT_145adac38;

void FUN_142ac18a0()
{
	DAT_145adac30 = DAT_145adac10;
	DAT_145adac34 = DAT_145adac10;
	DAT_145adac38 = DAT_145adac10;
}
}   // namespace f4m_142ac18a0

// @f4 0x142ac18d0
namespace f4m_142ac18d0 {
extern float DAT_143804408;
extern float DAT_145adac20;
extern float DAT_145adac24;
extern float DAT_145adac28;

void FUN_142ac18d0()
{
	DAT_145adac20 = DAT_143804408;
	DAT_145adac24 = DAT_143804408;
	DAT_145adac28 = DAT_143804408;
}
}   // namespace f4m_142ac18d0

// @f4 0x142ac1900
namespace f4m_142ac1900 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142bedfc0();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ac1900()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142bedfc0);
}
}   // namespace f4m_142ac1900

// @f4 0x142ac1930
namespace f4m_142ac1930 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1930()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1930

// @f4 0x142ac1940
namespace f4m_142ac1940 {
void FUN_142936bcc(void (*)());
void FUN_142bee020();

void FUN_142ac1940()
{
    FUN_142936bcc(FUN_142bee020);
}
}   // namespace f4m_142ac1940

// @f4 0x142ac1950
namespace f4m_142ac1950 {
void FUN_142936bcc(void (*)());
void FUN_142bee030();

void FUN_142ac1950()
{
    FUN_142936bcc(FUN_142bee030);
}
}   // namespace f4m_142ac1950

// @f4 0x142ac1960
namespace f4m_142ac1960 {
void FUN_142936bcc(void (*)());
void FUN_142bee040();

void FUN_142ac1960()
{
    FUN_142936bcc(FUN_142bee040);
}
}   // namespace f4m_142ac1960

// @f4 0x142ac1970
namespace f4m_142ac1970 {
extern float DAT_145adac48;
extern float DAT_142c494e8;
extern float DAT_145adac54;

void FUN_142ac1970()
{
	DAT_145adac54 = DAT_142c494e8 * DAT_145adac48;
}
}   // namespace f4m_142ac1970

// @f4 0x142ac1990
namespace f4m_142ac1990 {
extern float DAT_143804414;
extern float DAT_145adac48;

void FUN_142ac1990()
{
    DAT_145adac48 = DAT_143804414;
}
}   // namespace f4m_142ac1990

// @f4 0x142ac19b0
namespace f4m_142ac19b0 {
extern unsigned char DAT_145adac40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac19b0()
{
	FUN_1414a5bf0(DAT_145adac40, 0);
}
}   // namespace f4m_142ac19b0

// @f4 0x142ac19c0
namespace f4m_142ac19c0 {
extern float DAT_143804448;
extern float DAT_145adac5c;

float FUN_142ac19c0()
{
    DAT_145adac5c = 1.0f / DAT_143804448;
    return 1.0f / DAT_143804448;
}
}   // namespace f4m_142ac19c0

// @f4 0x142ac19e0
namespace f4m_142ac19e0 {
extern float DAT_145adac54;
extern float DAT_145adac58;

void FUN_142ac19e0()
{
    DAT_145adac58 = DAT_145adac54;
}
}   // namespace f4m_142ac19e0

// @f4 0x142ac1a00
namespace f4m_142ac1a00 {
extern float DAT_145adac48;
extern float DAT_145adac4c;

void FUN_142ac1a00()
{
    DAT_145adac4c = DAT_145adac48;
}
}   // namespace f4m_142ac1a00

// @f4 0x142ac1a20
namespace f4m_142ac1a20 {
extern float DAT_145adac48;
extern float DAT_145adac50;

void FUN_142ac1a20()
{
    DAT_145adac50 = DAT_145adac48;
}
}   // namespace f4m_142ac1a20

// @f4 0x142ac1a40
namespace f4m_142ac1a40 {
extern float DAT_145adac5c;
extern float DAT_145adac70;
extern float DAT_145adac74;
extern float DAT_145adac78;

void FUN_142ac1a40()
{
	DAT_145adac70 = DAT_145adac5c;
	DAT_145adac74 = DAT_145adac5c;
	DAT_145adac78 = DAT_145adac5c;
}
}   // namespace f4m_142ac1a40

// @f4 0x142ac1a70
namespace f4m_142ac1a70 {
extern float DAT_143804448;
extern float DAT_145adac60;
extern float DAT_145adac64;
extern float DAT_145adac68;

void FUN_142ac1a70()
{
	DAT_145adac60 = DAT_143804448;
	DAT_145adac64 = DAT_143804448;
	DAT_145adac68 = DAT_143804448;
}
}   // namespace f4m_142ac1a70

// @f4 0x142ac1aa0
namespace f4m_142ac1aa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142bee050();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ac1aa0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142bee050);
}
}   // namespace f4m_142ac1aa0

// @f4 0x142ac1ad0
namespace f4m_142ac1ad0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1ad0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1ad0

// @f4 0x142ac1ae0
namespace f4m_142ac1ae0 {
void FUN_142936bcc(void (*)());
void FUN_142bee0b0();

void FUN_142ac1ae0()
{
    FUN_142936bcc(FUN_142bee0b0);
}
}   // namespace f4m_142ac1ae0

// @f4 0x142ac1af0
namespace f4m_142ac1af0 {
void FUN_142bee0c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1af0()
{
    FUN_142936bcc(FUN_142bee0c0);
}
}   // namespace f4m_142ac1af0

// @f4 0x142ac1b00
namespace f4m_142ac1b00 {
void FUN_142bee0d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1b00()
{
    FUN_142936bcc(FUN_142bee0d0);
}
}   // namespace f4m_142ac1b00

// @f4 0x142ac1b10
namespace f4m_142ac1b10 {
extern float DAT_145adac88;
extern float DAT_142c494e8;
extern float DAT_145adac94;

void FUN_142ac1b10()
{
	DAT_145adac94 = DAT_142c494e8 * DAT_145adac88;
}
}   // namespace f4m_142ac1b10

// @f4 0x142ac1b30
namespace f4m_142ac1b30 {
extern float DAT_143804450;
extern float DAT_145adac88;

void FUN_142ac1b30()
{
    DAT_145adac88 = DAT_143804450;
}
}   // namespace f4m_142ac1b30

// @f4 0x142ac1b50
namespace f4m_142ac1b50 {
extern unsigned char DAT_145adac80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac1b50()
{
	FUN_1414a5bf0(DAT_145adac80, 0);
}
}   // namespace f4m_142ac1b50

// @f4 0x142ac1b60
namespace f4m_142ac1b60 {
extern float DAT_143804484;
extern float DAT_145adac9c;

float FUN_142ac1b60()
{
    DAT_145adac9c = 1.0f / DAT_143804484;
    return 1.0f / DAT_143804484;
}
}   // namespace f4m_142ac1b60

// @f4 0x142ac1b80
namespace f4m_142ac1b80 {
extern float DAT_145adac94;
extern float DAT_145adac98;

void FUN_142ac1b80()
{
    DAT_145adac98 = DAT_145adac94;
}
}   // namespace f4m_142ac1b80

// @f4 0x142ac1ba0
namespace f4m_142ac1ba0 {
extern float DAT_145adac88;
extern float DAT_145adac8c;

void FUN_142ac1ba0()
{
    DAT_145adac8c = DAT_145adac88;
}
}   // namespace f4m_142ac1ba0

// @f4 0x142ac1bc0
namespace f4m_142ac1bc0 {
extern float DAT_145adac88;
extern float DAT_145adac90;

void FUN_142ac1bc0()
{
    DAT_145adac90 = DAT_145adac88;
}
}   // namespace f4m_142ac1bc0

// @f4 0x142ac1be0
namespace f4m_142ac1be0 {
extern float DAT_145adac9c;
extern float DAT_145adacb0;
extern float DAT_145adacb4;
extern float DAT_145adacb8;

void FUN_142ac1be0()
{
	DAT_145adacb0 = DAT_145adac9c;
	DAT_145adacb4 = DAT_145adac9c;
	DAT_145adacb8 = DAT_145adac9c;
}
}   // namespace f4m_142ac1be0

// @f4 0x142ac1c10
namespace f4m_142ac1c10 {
extern float DAT_143804484;
extern float DAT_145adaca0;
extern float DAT_145adaca4;
extern float DAT_145adaca8;

void FUN_142ac1c10()
{
	DAT_145adaca0 = DAT_143804484;
	DAT_145adaca4 = DAT_143804484;
	DAT_145adaca8 = DAT_143804484;
}
}   // namespace f4m_142ac1c10

// @f4 0x142ac1c40
namespace f4m_142ac1c40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee0e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac1c40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee0e0);
}
}   // namespace f4m_142ac1c40

// @f4 0x142ac1c70
namespace f4m_142ac1c70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1c70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1c70

// @f4 0x142ac1c80
namespace f4m_142ac1c80 {
void FUN_142bee140();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1c80()
{
    FUN_142936bcc(FUN_142bee140);
}
}   // namespace f4m_142ac1c80

// @f4 0x142ac1c90
namespace f4m_142ac1c90 {
void FUN_142bee150();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1c90()
{
    FUN_142936bcc(FUN_142bee150);
}
}   // namespace f4m_142ac1c90

// @f4 0x142ac1ca0
namespace f4m_142ac1ca0 {
void FUN_142bee160();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1ca0()
{
    FUN_142936bcc(FUN_142bee160);
}
}   // namespace f4m_142ac1ca0

// @f4 0x142ac1cb0
namespace f4m_142ac1cb0 {
extern float DAT_145adacc8;
extern float DAT_142c494e8;
extern float DAT_145adacd4;

void FUN_142ac1cb0()
{
	DAT_145adacd4 = DAT_142c494e8 * DAT_145adacc8;
}
}   // namespace f4m_142ac1cb0

// @f4 0x142ac1cd0
namespace f4m_142ac1cd0 {
extern float DAT_143804488;
extern float DAT_145adacc8;

void FUN_142ac1cd0()
{
    DAT_145adacc8 = DAT_143804488;
}
}   // namespace f4m_142ac1cd0

// @f4 0x142ac1cf0
namespace f4m_142ac1cf0 {
extern unsigned char DAT_145adacc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac1cf0()
{
	FUN_1414a5bf0(DAT_145adacc0, 0);
}
}   // namespace f4m_142ac1cf0

// @f4 0x142ac1d00
namespace f4m_142ac1d00 {
extern float DAT_1438044bc;
extern float DAT_145adacdc;

float FUN_142ac1d00()
{
    DAT_145adacdc = 1.0f / DAT_1438044bc;
    return 1.0f / DAT_1438044bc;
}
}   // namespace f4m_142ac1d00

// @f4 0x142ac1d20
namespace f4m_142ac1d20 {
extern float DAT_145adacd4;
extern float DAT_145adacd8;

void FUN_142ac1d20()
{
    DAT_145adacd8 = DAT_145adacd4;
}
}   // namespace f4m_142ac1d20

// @f4 0x142ac1d40
namespace f4m_142ac1d40 {
extern float DAT_145adacc8;
extern float DAT_145adaccc;

void FUN_142ac1d40()
{
    DAT_145adaccc = DAT_145adacc8;
}
}   // namespace f4m_142ac1d40

// @f4 0x142ac1d60
namespace f4m_142ac1d60 {
extern float DAT_145adacc8;
extern float DAT_145adacd0;

void FUN_142ac1d60()
{
    DAT_145adacd0 = DAT_145adacc8;
}
}   // namespace f4m_142ac1d60

// @f4 0x142ac1d80
namespace f4m_142ac1d80 {
extern float DAT_145adacdc;
extern float DAT_145adacf0;
extern float DAT_145adacf4;
extern float DAT_145adacf8;

void FUN_142ac1d80()
{
	DAT_145adacf0 = DAT_145adacdc;
	DAT_145adacf4 = DAT_145adacdc;
	DAT_145adacf8 = DAT_145adacdc;
}
}   // namespace f4m_142ac1d80

// @f4 0x142ac1db0
namespace f4m_142ac1db0 {
extern float DAT_1438044bc;
extern float DAT_145adace0;
extern float DAT_145adace4;
extern float DAT_145adace8;

void FUN_142ac1db0()
{
	DAT_145adace0 = DAT_1438044bc;
	DAT_145adace4 = DAT_1438044bc;
	DAT_145adace8 = DAT_1438044bc;
}
}   // namespace f4m_142ac1db0

// @f4 0x142ac1de0
namespace f4m_142ac1de0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee170();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac1de0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee170);
}
}   // namespace f4m_142ac1de0

// @f4 0x142ac1e10
namespace f4m_142ac1e10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1e10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1e10

// @f4 0x142ac1e20
namespace f4m_142ac1e20 {
void FUN_142bee1d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1e20()
{
    FUN_142936bcc(FUN_142bee1d0);
}
}   // namespace f4m_142ac1e20

// @f4 0x142ac1e30
namespace f4m_142ac1e30 {
void FUN_142bee1e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1e30()
{
    FUN_142936bcc(FUN_142bee1e0);
}
}   // namespace f4m_142ac1e30

// @f4 0x142ac1e40
namespace f4m_142ac1e40 {
void FUN_142bee1f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1e40()
{
    FUN_142936bcc(FUN_142bee1f0);
}
}   // namespace f4m_142ac1e40

// @f4 0x142ac1e50
namespace f4m_142ac1e50 {
extern float DAT_145adad08;
extern float DAT_142c494e8;
extern float DAT_145adad14;

void FUN_142ac1e50()
{
	DAT_145adad14 = DAT_142c494e8 * DAT_145adad08;
}
}   // namespace f4m_142ac1e50

// @f4 0x142ac1e70
namespace f4m_142ac1e70 {
extern float DAT_1438044c0;
extern float DAT_145adad08;

void FUN_142ac1e70()
{
    DAT_145adad08 = DAT_1438044c0;
}
}   // namespace f4m_142ac1e70

// @f4 0x142ac1e90
namespace f4m_142ac1e90 {
extern unsigned char DAT_145adad00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac1e90()
{
	FUN_1414a5bf0(DAT_145adad00, 0);
}
}   // namespace f4m_142ac1e90

// @f4 0x142ac1ea0
namespace f4m_142ac1ea0 {
extern float DAT_1438044f4;
extern float DAT_145adad1c;

float FUN_142ac1ea0()
{
    DAT_145adad1c = 1.0f / DAT_1438044f4;
    return 1.0f / DAT_1438044f4;
}
}   // namespace f4m_142ac1ea0

// @f4 0x142ac1ec0
namespace f4m_142ac1ec0 {
extern float DAT_145adad14;
extern float DAT_145adad18;

void FUN_142ac1ec0()
{
    DAT_145adad18 = DAT_145adad14;
}
}   // namespace f4m_142ac1ec0

// @f4 0x142ac1ee0
namespace f4m_142ac1ee0 {
extern float DAT_145adad08;
extern float DAT_145adad0c;

void FUN_142ac1ee0()
{
    DAT_145adad0c = DAT_145adad08;
}
}   // namespace f4m_142ac1ee0

// @f4 0x142ac1f00
namespace f4m_142ac1f00 {
extern float DAT_145adad08;
extern float DAT_145adad10;

void FUN_142ac1f00()
{
    DAT_145adad10 = DAT_145adad08;
}
}   // namespace f4m_142ac1f00

// @f4 0x142ac1f20
namespace f4m_142ac1f20 {
extern float DAT_145adad1c;
extern float DAT_145adad30;
extern float DAT_145adad34;
extern float DAT_145adad38;

void FUN_142ac1f20()
{
	DAT_145adad30 = DAT_145adad1c;
	DAT_145adad34 = DAT_145adad1c;
	DAT_145adad38 = DAT_145adad1c;
}
}   // namespace f4m_142ac1f20

// @f4 0x142ac1f50
namespace f4m_142ac1f50 {
extern float DAT_1438044f4;
extern float DAT_145adad20;
extern float DAT_145adad24;
extern float DAT_145adad28;

void FUN_142ac1f50()
{
	DAT_145adad20 = DAT_1438044f4;
	DAT_145adad24 = DAT_1438044f4;
	DAT_145adad28 = DAT_1438044f4;
}
}   // namespace f4m_142ac1f50

// @f4 0x142ac1f80
namespace f4m_142ac1f80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee200();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac1f80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee200);
}
}   // namespace f4m_142ac1f80

// @f4 0x142ac1fb0
namespace f4m_142ac1fb0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac1fb0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac1fb0

// @f4 0x142ac1fc0
namespace f4m_142ac1fc0 {
void FUN_142bee260();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1fc0()
{
    FUN_142936bcc(FUN_142bee260);
}
}   // namespace f4m_142ac1fc0

// @f4 0x142ac1fd0
namespace f4m_142ac1fd0 {
void FUN_142bee270();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1fd0()
{
    FUN_142936bcc(FUN_142bee270);
}
}   // namespace f4m_142ac1fd0

// @f4 0x142ac1fe0
namespace f4m_142ac1fe0 {
void FUN_142bee280();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac1fe0()
{
    FUN_142936bcc(FUN_142bee280);
}
}   // namespace f4m_142ac1fe0

// @f4 0x142ac1ff0
namespace f4m_142ac1ff0 {
extern float DAT_145adad48;
extern float DAT_142c494e8;
extern float DAT_145adad54;

void FUN_142ac1ff0()
{
	DAT_145adad54 = DAT_142c494e8 * DAT_145adad48;
}
}   // namespace f4m_142ac1ff0
