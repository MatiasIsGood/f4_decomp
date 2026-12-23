// src/f4staging/f4blk_142a70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a75000
namespace f4m_142a75000 {
extern float DAT_145a5f6e8;
extern float DAT_145a5f6f0;

void FUN_142a75000()
{
    DAT_145a5f6f0 = DAT_145a5f6e8;
}
}   // namespace f4m_142a75000

// @f4 0x142a75020
namespace f4m_142a75020 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145edb528;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_143758d0c;
extern float DAT_143758e68;
extern unsigned char DAT_143758e60[];
void FUN_140024120();
void FUN_142936bcc(void (*)());
float FUN_142936c80(float);
void FUN_142bc6af0();

void FUN_142a75020()
{
    DAT_143758e68 = FUN_142936c80(DAT_143758d0c * 3e+01f);
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->vf1(DAT_143758e60);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142bc6af0);
}
}   // namespace f4m_142a75020

// @f4 0x142a750b0
namespace f4m_142a750b0 {
extern float DAT_145a5f6d4;
extern float DAT_145a5f6e0;

void FUN_142a750b0()
{
    DAT_145a5f6e0 = DAT_145a5f6d4;
}
}   // namespace f4m_142a750b0

// @f4 0x142a750d0
namespace f4m_142a750d0 {
extern float DAT_145a5f6d4;
extern float DAT_145a5f6e4;

void FUN_142a750d0()
{
    DAT_145a5f6e4 = DAT_145a5f6d4;
}
}   // namespace f4m_142a750d0

// @f4 0x142a75280
namespace f4m_142a75280 {
extern float DAT_145a5f6d0;
extern float DAT_145a5f710;
extern float DAT_145a5f714;
extern float DAT_145a5f718;

void FUN_142a75280()
{
	DAT_145a5f710 = DAT_145a5f6d0;
	DAT_145a5f714 = DAT_145a5f6d0;
	DAT_145a5f718 = DAT_145a5f6d0;
}
}   // namespace f4m_142a75280

// @f4 0x142a752b0
namespace f4m_142a752b0 {
extern float DAT_143758d14;
extern float DAT_145a5f700;
extern float DAT_145a5f704;
extern float DAT_145a5f708;

void FUN_142a752b0()
{
	DAT_145a5f700 = DAT_143758d14;
	DAT_145a5f704 = DAT_143758d14;
	DAT_145a5f708 = DAT_143758d14;
}
}   // namespace f4m_142a752b0

// @f4 0x142a752e0
namespace f4m_142a752e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc6c30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a752e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc6c30);
}
}   // namespace f4m_142a752e0

// @f4 0x142a75310
namespace f4m_142a75310 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a75310()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a75310

// @f4 0x142a75320
namespace f4m_142a75320 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6c90;

void FUN_142a75320()
{
    FUN_142936bcc(&DAT_142bc6c90);
}
}   // namespace f4m_142a75320

// @f4 0x142a75330
namespace f4m_142a75330 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6ca0;

void FUN_142a75330()
{
    FUN_142936bcc(&DAT_142bc6ca0);
}
}   // namespace f4m_142a75330

// @f4 0x142a75340
namespace f4m_142a75340 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6cb0;

void FUN_142a75340()
{
    FUN_142936bcc(&DAT_142bc6cb0);
}
}   // namespace f4m_142a75340

// @f4 0x142a75350
namespace f4m_142a75350 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6cc0;

void FUN_142a75350()
{
    FUN_142936bcc(&DAT_142bc6cc0);
}
}   // namespace f4m_142a75350

// @f4 0x142a75360
namespace f4m_142a75360 {
extern float DAT_145a5f844;
extern float DAT_142c494e8;
extern float DAT_145a5f840;

void FUN_142a75360()
{
	DAT_145a5f840 = DAT_142c494e8 * DAT_145a5f844;
}
}   // namespace f4m_142a75360

// @f4 0x142a75380
namespace f4m_142a75380 {
extern float DAT_143759670;
extern float DAT_145a5f844;

void FUN_142a75380()
{
    DAT_145a5f844 = DAT_143759670;
}
}   // namespace f4m_142a75380

// @f4 0x142a753a0
namespace f4m_142a753a0 {
extern unsigned char DAT_145a5f850[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a753a0()
{
	FUN_1414a5bf0(DAT_145a5f850, 0);
}
}   // namespace f4m_142a753a0

// @f4 0x142a753b0
namespace f4m_142a753b0 {
extern float DAT_1437596a4;
extern float DAT_145a5f860;

float FUN_142a753b0()
{
    DAT_145a5f860 = 1.0f / DAT_1437596a4;
    return 1.0f / DAT_1437596a4;
}
}   // namespace f4m_142a753b0

// @f4 0x142a753d0
namespace f4m_142a753d0 {
extern float DAT_145a5f840;
extern float DAT_145a5f85c;

void FUN_142a753d0()
{
    DAT_145a5f85c = DAT_145a5f840;
}
}   // namespace f4m_142a753d0

// @f4 0x142a753f0
namespace f4m_142a753f0 {
extern float DAT_145a5f840;
extern float DAT_145a5f848;

void FUN_142a753f0()
{
    DAT_145a5f848 = DAT_145a5f840;
}
}   // namespace f4m_142a753f0

// @f4 0x142a75410
namespace f4m_142a75410 {
extern float DAT_145a5f844;
extern float DAT_145a5f84c;

void FUN_142a75410()
{
    DAT_145a5f84c = DAT_145a5f844;
}
}   // namespace f4m_142a75410

// @f4 0x142a75430
namespace f4m_142a75430 {
extern float DAT_145a5f844;
extern float DAT_145a5f858;

void FUN_142a75430()
{
    DAT_145a5f858 = DAT_145a5f844;
}
}   // namespace f4m_142a75430

// @f4 0x142a75450
namespace f4m_142a75450 {
extern float DAT_145a5f860;
extern float DAT_145a5f880;
extern float DAT_145a5f884;
extern float DAT_145a5f888;

void FUN_142a75450()
{
	DAT_145a5f880 = DAT_145a5f860;
	DAT_145a5f884 = DAT_145a5f860;
	DAT_145a5f888 = DAT_145a5f860;
}
}   // namespace f4m_142a75450

// @f4 0x142a75480
namespace f4m_142a75480 {
extern float DAT_1437596a4;
extern float DAT_145a5f870;
extern float DAT_145a5f874;
extern float DAT_145a5f878;

void FUN_142a75480()
{
	DAT_145a5f870 = DAT_1437596a4;
	DAT_145a5f874 = DAT_1437596a4;
	DAT_145a5f878 = DAT_1437596a4;
}
}   // namespace f4m_142a75480

// @f4 0x142a754b0
namespace f4m_142a754b0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a754b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a754b0

// @f4 0x142a75500
namespace f4m_142a75500 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a75500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a75500

// @f4 0x142a75830
namespace f4m_142a75830 {
extern unsigned char DAT_142c56c68[];
extern unsigned char DAT_145a5f9a8[];
extern void* DAT_145a5f980;
void FUN_140d06340(void*);
void FUN_140d069a0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc6e70();

void FUN_142a75830()
{
    FUN_140d069a0(&DAT_145a5f980);
    FUN_140d06340(DAT_145a5f9a8);
    DAT_145a5f980 = DAT_142c56c68;
    FUN_142936bcc(FUN_142bc6e70);
}
}   // namespace f4m_142a75830

// @f4 0x142a75870
namespace f4m_142a75870 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6e80;

void FUN_142a75870()
{
    FUN_142936bcc(&DAT_142bc6e80);
}
}   // namespace f4m_142a75870

// @f4 0x142a75880
namespace f4m_142a75880 {
extern unsigned char DAT_145a5f910[];
extern unsigned char DAT_145a5f920[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc6e90();

void FUN_142a75880()
{
    FUN_141b10fd0(DAT_145a5f910);
    FUN_141b10d00(DAT_145a5f920);
    FUN_142936bcc(FUN_142bc6e90);
}
}   // namespace f4m_142a75880

// @f4 0x142a758b0
namespace f4m_142a758b0 {
extern unsigned char DAT_145a5f928[];
extern unsigned char DAT_145a5f938[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc6ef0();

void FUN_142a758b0()
{
    FUN_141b10fd0(DAT_145a5f928);
    FUN_141b10d00(DAT_145a5f938);
    FUN_142936bcc(FUN_142bc6ef0);
}
}   // namespace f4m_142a758b0

// @f4 0x142a758e0
namespace f4m_142a758e0 {
extern float DAT_145a5f8dc;
extern float DAT_142c494e8;
extern float DAT_145a5f8f0;

void FUN_142a758e0()
{
	DAT_145a5f8f0 = DAT_142c494e8 * DAT_145a5f8dc;
}
}   // namespace f4m_142a758e0

// @f4 0x142a75900
namespace f4m_142a75900 {
extern float DAT_1437599d0;
extern float DAT_145a5f8dc;

void FUN_142a75900()
{
    DAT_145a5f8dc = DAT_1437599d0;
}
}   // namespace f4m_142a75900

// @f4 0x142a75920
namespace f4m_142a75920 {
extern unsigned char DAT_145a5f958[];
extern unsigned char DAT_145a5f968[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc6f50();

void FUN_142a75920()
{
    FUN_141b10fd0(DAT_145a5f958);
    FUN_141b10d00(DAT_145a5f968);
    FUN_142936bcc(FUN_142bc6f50);
}
}   // namespace f4m_142a75920

// @f4 0x142a75950
namespace f4m_142a75950 {
extern unsigned char DAT_145a5f8e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a75950()
{
	FUN_1414a5bf0(DAT_145a5f8e0, 0);
}
}   // namespace f4m_142a75950

// @f4 0x142a75960
namespace f4m_142a75960 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6fb0;

void FUN_142a75960()
{
    FUN_142936bcc(&DAT_142bc6fb0);
}
}   // namespace f4m_142a75960

// @f4 0x142a75970
namespace f4m_142a75970 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6fc0;

void FUN_142a75970()
{
    FUN_142936bcc(&DAT_142bc6fc0);
}
}   // namespace f4m_142a75970

// @f4 0x142a75980
namespace f4m_142a75980 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145a5f9d0[];
extern unsigned char DAT_145a5f9e0[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc6ff0();

void FUN_142a75980()
{
    FUN_141b10fd0(DAT_145a5f9d0);
    FUN_141b10d00(DAT_145a5f9e0);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145a5f9d0;
        FUN_141b10d50(DAT_145a5f9e0, &tmp, 0x10 + 4, 0x10);
    }
    FUN_142936bcc(FUN_142bc6ff0);
}
}   // namespace f4m_142a75980

// @f4 0x142a759e0
namespace f4m_142a759e0 {
extern unsigned char DAT_145a5f940[];
extern unsigned char DAT_145a5f950[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc7050();

void FUN_142a759e0()
{
    FUN_141b10fd0(DAT_145a5f940);
    FUN_141b10d00(DAT_145a5f950);
    FUN_142936bcc(FUN_142bc7050);
}
}   // namespace f4m_142a759e0

// @f4 0x142a75a10
namespace f4m_142a75a10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc70b0;

void FUN_142a75a10()
{
    FUN_142936bcc(&DAT_142bc70b0);
}
}   // namespace f4m_142a75a10

// @f4 0x142a75a20
namespace f4m_142a75a20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc70f0;

void FUN_142a75a20()
{
    FUN_142936bcc(&DAT_142bc70f0);
}
}   // namespace f4m_142a75a20

// @f4 0x142a75a30
namespace f4m_142a75a30 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7100;

void FUN_142a75a30()
{
    FUN_142936bcc(&DAT_142bc7100);
}
}   // namespace f4m_142a75a30

// @f4 0x142a75a40
namespace f4m_142a75a40 {
extern float DAT_143759a04;
extern float DAT_145a5f8f8;

float FUN_142a75a40()
{
    DAT_145a5f8f8 = 1.0f / DAT_143759a04;
    return 1.0f / DAT_143759a04;
}
}   // namespace f4m_142a75a40

// @f4 0x142a75ad0
namespace f4m_142a75ad0 {
extern float DAT_145a5f8f0;
extern float DAT_145a5f8f4;

void FUN_142a75ad0()
{
    DAT_145a5f8f4 = DAT_145a5f8f0;
}
}   // namespace f4m_142a75ad0

// @f4 0x142a75af0
namespace f4m_142a75af0 {
extern float DAT_145a5f8f0;
extern float DAT_145a5f8fc;

void FUN_142a75af0()
{
    DAT_145a5f8fc = DAT_145a5f8f0;
}
}   // namespace f4m_142a75af0

// @f4 0x142a75b10
namespace f4m_142a75b10 {
extern float DAT_145a5f8dc;
extern float DAT_145a5f8e8;

void FUN_142a75b10()
{
    DAT_145a5f8e8 = DAT_145a5f8dc;
}
}   // namespace f4m_142a75b10

// @f4 0x142a75b30
namespace f4m_142a75b30 {
extern float DAT_145a5f8dc;
extern float DAT_145a5f8ec;

void FUN_142a75b30()
{
    DAT_145a5f8ec = DAT_145a5f8dc;
}
}   // namespace f4m_142a75b30

// @f4 0x142a75b50
namespace f4m_142a75b50 {
extern int DAT_1438cce04;
extern int DAT_145a5f970;

void FUN_142a75b50()
{
	DAT_145a5f970 = DAT_1438cce04;
}
}   // namespace f4m_142a75b50

// @f4 0x142a75b60
namespace f4m_142a75b60 {
void DAT_142bc7150();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143759a08 is statically initialised with the BuildABot::InputHandler vtable)
// Registers the exit-time destructor of that BuildABot::InputHandler object.
int RegisterExitDestructor_BuildABot_InputHandler()
{
    return FUN_142936bcc(DAT_142bc7150);
}
}   // namespace f4m_142a75b60

// @f4 0x142a75b70
namespace f4m_142a75b70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7170;

void FUN_142a75b70()
{
    FUN_142936bcc(&DAT_142bc7170);
}
}   // namespace f4m_142a75b70

// @f4 0x142a75b80
namespace f4m_142a75b80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc71d0;

void FUN_142a75b80()
{
    FUN_142936bcc(&DAT_142bc71d0);
}
}   // namespace f4m_142a75b80

// @f4 0x142a75b90
namespace f4m_142a75b90 {
extern float DAT_145a5f8f8;
extern float DAT_145a5fa00;
extern float DAT_145a5fa04;
extern float DAT_145a5fa08;

void FUN_142a75b90()
{
	DAT_145a5fa00 = DAT_145a5f8f8;
	DAT_145a5fa04 = DAT_145a5f8f8;
	DAT_145a5fa08 = DAT_145a5f8f8;
}
}   // namespace f4m_142a75b90

// @f4 0x142a75bc0
namespace f4m_142a75bc0 {
extern float DAT_143759a04;
extern float DAT_145a5f9f0;
extern float DAT_145a5f9f4;
extern float DAT_145a5f9f8;

void FUN_142a75bc0()
{
	DAT_145a5f9f0 = DAT_143759a04;
	DAT_145a5f9f4 = DAT_143759a04;
	DAT_145a5f9f8 = DAT_143759a04;
}
}   // namespace f4m_142a75bc0

// @f4 0x142a75bf0
namespace f4m_142a75bf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc71f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a75bf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc71f0);
}
}   // namespace f4m_142a75bf0

// @f4 0x142a75c20
namespace f4m_142a75c20 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a75c20()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a75c20

// @f4 0x142a75c30
namespace f4m_142a75c30 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7250;

void FUN_142a75c30()
{
    FUN_142936bcc(&DAT_142bc7250);
}
}   // namespace f4m_142a75c30

// @f4 0x142a75c40
namespace f4m_142a75c40 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7260;

void FUN_142a75c40()
{
    FUN_142936bcc(&DAT_142bc7260);
}
}   // namespace f4m_142a75c40

// @f4 0x142a75c50
namespace f4m_142a75c50 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7270;

void FUN_142a75c50()
{
    FUN_142936bcc(&DAT_142bc7270);
}
}   // namespace f4m_142a75c50

// @f4 0x142a75c60
namespace f4m_142a75c60 {
extern float DAT_145a5fa78;
extern float DAT_142c494e8;
extern float DAT_145a5fa84;

void FUN_142a75c60()
{
	DAT_145a5fa84 = DAT_142c494e8 * DAT_145a5fa78;
}
}   // namespace f4m_142a75c60

// @f4 0x142a75c80
namespace f4m_142a75c80 {
extern float DAT_143759bd8;
extern float DAT_145a5fa78;

void FUN_142a75c80()
{
    DAT_145a5fa78 = DAT_143759bd8;
}
}   // namespace f4m_142a75c80

// @f4 0x142a75ca0
namespace f4m_142a75ca0 {
extern unsigned char DAT_145a5fa70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a75ca0()
{
	FUN_1414a5bf0(DAT_145a5fa70, 0);
}
}   // namespace f4m_142a75ca0

// @f4 0x142a75cb0
namespace f4m_142a75cb0 {
extern float DAT_143759c0c;
extern float DAT_145a5fa8c;

float FUN_142a75cb0()
{
    DAT_145a5fa8c = 1.0f / DAT_143759c0c;
    return 1.0f / DAT_143759c0c;
}
}   // namespace f4m_142a75cb0

// @f4 0x142a75cd0
namespace f4m_142a75cd0 {
extern float DAT_145a5fa84;
extern float DAT_145a5fa88;

void FUN_142a75cd0()
{
    DAT_145a5fa88 = DAT_145a5fa84;
}
}   // namespace f4m_142a75cd0

// @f4 0x142a75cf0
namespace f4m_142a75cf0 {
extern float DAT_145a5fa78;
extern float DAT_145a5fa7c;

void FUN_142a75cf0()
{
    DAT_145a5fa7c = DAT_145a5fa78;
}
}   // namespace f4m_142a75cf0

// @f4 0x142a75d10
namespace f4m_142a75d10 {
extern float DAT_145a5fa78;
extern float DAT_145a5fa80;

void FUN_142a75d10()
{
    DAT_145a5fa80 = DAT_145a5fa78;
}
}   // namespace f4m_142a75d10

// @f4 0x142a75d30
namespace f4m_142a75d30 {
extern float DAT_145a5fa8c;
extern float DAT_145a5faa0;
extern float DAT_145a5faa4;
extern float DAT_145a5faa8;

void FUN_142a75d30()
{
	DAT_145a5faa0 = DAT_145a5fa8c;
	DAT_145a5faa4 = DAT_145a5fa8c;
	DAT_145a5faa8 = DAT_145a5fa8c;
}
}   // namespace f4m_142a75d30

// @f4 0x142a75d60
namespace f4m_142a75d60 {
extern float DAT_143759c0c;
extern float DAT_145a5fa90;
extern float DAT_145a5fa94;
extern float DAT_145a5fa98;

void FUN_142a75d60()
{
	DAT_145a5fa90 = DAT_143759c0c;
	DAT_145a5fa94 = DAT_143759c0c;
	DAT_145a5fa98 = DAT_143759c0c;
}
}   // namespace f4m_142a75d60

// @f4 0x142a75d90
namespace f4m_142a75d90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7280();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a75d90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7280);
}
}   // namespace f4m_142a75d90

// @f4 0x142a75dc0
namespace f4m_142a75dc0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a75dc0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a75dc0

// @f4 0x142a75dd0
namespace f4m_142a75dd0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a75dd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a75dd0

// @f4 0x142a75e20
namespace f4m_142a75e20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc72e0;

void FUN_142a75e20()
{
    FUN_142936bcc(&DAT_142bc72e0);
}
}   // namespace f4m_142a75e20

// @f4 0x142a75e30
namespace f4m_142a75e30 {
void FUN_142936bcc(void* object);
extern char DAT_142bc72f0;

void FUN_142a75e30()
{
    FUN_142936bcc(&DAT_142bc72f0);
}
}   // namespace f4m_142a75e30

// @f4 0x142a75e40
namespace f4m_142a75e40 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7300;

void FUN_142a75e40()
{
    FUN_142936bcc(&DAT_142bc7300);
}
}   // namespace f4m_142a75e40

// @f4 0x142a75e50
namespace f4m_142a75e50 {
extern float DAT_145a5fab8;
extern float DAT_142c494e8;
extern float DAT_145a5fac4;

void FUN_142a75e50()
{
	DAT_145a5fac4 = DAT_142c494e8 * DAT_145a5fab8;
}
}   // namespace f4m_142a75e50

// @f4 0x142a75e70
namespace f4m_142a75e70 {
extern float DAT_143759ca8;
extern float DAT_145a5fab8;

void FUN_142a75e70()
{
    DAT_145a5fab8 = DAT_143759ca8;
}
}   // namespace f4m_142a75e70

// @f4 0x142a75e90
namespace f4m_142a75e90 {
extern unsigned char DAT_145a5fab0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a75e90()
{
	FUN_1414a5bf0(DAT_145a5fab0, 0);
}
}   // namespace f4m_142a75e90

// @f4 0x142a75ea0
namespace f4m_142a75ea0 {
extern float DAT_143759cdc;
extern float DAT_145a5facc;

float FUN_142a75ea0()
{
    DAT_145a5facc = 1.0f / DAT_143759cdc;
    return 1.0f / DAT_143759cdc;
}
}   // namespace f4m_142a75ea0

// @f4 0x142a75ec0
namespace f4m_142a75ec0 {
extern float DAT_145a5fac4;
extern float DAT_145a5fac8;

void FUN_142a75ec0()
{
    DAT_145a5fac8 = DAT_145a5fac4;
}
}   // namespace f4m_142a75ec0

// @f4 0x142a75ee0
namespace f4m_142a75ee0 {
extern float DAT_145a5fab8;
extern float DAT_145a5fabc;

void FUN_142a75ee0()
{
    DAT_145a5fabc = DAT_145a5fab8;
}
}   // namespace f4m_142a75ee0

// @f4 0x142a75f00
namespace f4m_142a75f00 {
extern float DAT_145a5fab8;
extern float DAT_145a5fac0;

void FUN_142a75f00()
{
    DAT_145a5fac0 = DAT_145a5fab8;
}
}   // namespace f4m_142a75f00

// @f4 0x142a75f20
namespace f4m_142a75f20 {
extern float DAT_145a5facc;
extern float DAT_145a5fae0;
extern float DAT_145a5fae4;
extern float DAT_145a5fae8;

void FUN_142a75f20()
{
	DAT_145a5fae0 = DAT_145a5facc;
	DAT_145a5fae4 = DAT_145a5facc;
	DAT_145a5fae8 = DAT_145a5facc;
}
}   // namespace f4m_142a75f20

// @f4 0x142a75f50
namespace f4m_142a75f50 {
extern float DAT_143759cdc;
extern float DAT_145a5fad0;
extern float DAT_145a5fad4;
extern float DAT_145a5fad8;

void FUN_142a75f50()
{
	DAT_145a5fad0 = DAT_143759cdc;
	DAT_145a5fad4 = DAT_143759cdc;
	DAT_145a5fad8 = DAT_143759cdc;
}
}   // namespace f4m_142a75f50

// @f4 0x142a75f80
namespace f4m_142a75f80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7310();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a75f80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7310);
}
}   // namespace f4m_142a75f80

// @f4 0x142a75fb0
namespace f4m_142a75fb0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a75fb0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a75fb0

// @f4 0x142a75fc0
namespace f4m_142a75fc0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7370;

void FUN_142a75fc0()
{
    FUN_142936bcc(&DAT_142bc7370);
}
}   // namespace f4m_142a75fc0

// @f4 0x142a75fd0
namespace f4m_142a75fd0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7380;

void FUN_142a75fd0()
{
    FUN_142936bcc(&DAT_142bc7380);
}
}   // namespace f4m_142a75fd0

// @f4 0x142a75fe0
namespace f4m_142a75fe0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7390;

void FUN_142a75fe0()
{
    FUN_142936bcc(&DAT_142bc7390);
}
}   // namespace f4m_142a75fe0

// @f4 0x142a75ff0
namespace f4m_142a75ff0 {
extern float DAT_145a5faf8;
extern float DAT_142c494e8;
extern float DAT_145a5fb04;

void FUN_142a75ff0()
{
	DAT_145a5fb04 = DAT_142c494e8 * DAT_145a5faf8;
}
}   // namespace f4m_142a75ff0
