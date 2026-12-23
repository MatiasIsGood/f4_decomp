// src/f4staging/f4blk_140d30000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>

// @f4 0x140d360a0
namespace f4m_140d360a0 {
// Game start-up: sets up COM, the ini files, the managers and the main window.

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void* reserved);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(void* wnd);
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void* filter);

extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_140d52290();
void FUN_140d50f40(void* p, int* a);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* mm, int* state);

static inline void* HeapAlloc_FUN(size_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct ContextSave {
    int old;
    ContextSave(int value)
    {
        old = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    void Restore()
    {
        DAT_146a8c9c0 = old;
    }
};

struct IniSettingFile {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool Open(int mode);
    virtual void Close();
    virtual void v07();
    virtual void v08();
    virtual void Load();
    void LoadFrom(const char* path)
    {
        ContextSave ctx(0x63);
        if (path != fileName) {
            strcpy_s(fileName, 0x104, path);
        }
        if (Open(0)) {
            Load();
            Close();
        }
        ctx.Restore();
    }
    char fileName[0x104];
};

static inline void SendState(int value)
{
    int state = value;
    FUN_140d50f40(FUN_140d52290(), &state);
}



static inline bool HasText(const char* s)
{
    return s && *s;
}

extern int DAT_1436d48a0;
extern const char* DAT_14378e400;
extern const char* DAT_14378e410;
extern const char* DAT_14378e418;
extern const char* DAT_14378e420;
extern IniSettingFile* DAT_145edb528;
extern IniSettingFile* DAT_145b5be58;
extern char DAT_145edb640[];

extern void* DAT_145a01710;
extern char DAT_145aa5280;
extern void* DAT_145a057e0;
extern char DAT_145aa5340;
extern char DAT_145aa5348;
extern char DAT_145aa5358;
extern void* DAT_1458ceb20;
extern void* DAT_14609bdc0;

extern bool DAT_14378e4b0;
extern bool DAT_14378ee58;
extern int DAT_14378e588;
extern void* DAT_1458d0880;
extern char DAT_145aa5360;
extern void* DAT_146721940;
extern void* DAT_1458d0ad0;
extern char DAT_145aa8930;
extern void* DAT_1459d75c8;
extern char DAT_145ab38d0;
extern void* DAT_1458cee98;
extern char DAT_145ab3bf0;

struct Callback_FUN {
    void* unk00;
    void* unk08;
    void* callback;
};
extern Callback_FUN* DAT_145aa4710;
extern char DAT_145ab3930;
extern char DAT_140d7f520;
extern void* DAT_1459d75c0;
extern char DAT_145ab3950;
extern void* DAT_1458d0788;
extern char DAT_145abc280;
extern void* DAT_1458ceb30;
extern char DAT_145abc020;
extern void* DAT_1458e2a30;
extern char DAT_145ab3b10;
extern void* DAT_1458d4980;
extern char DAT_145aa8860;
extern void* DAT_1458d32f0;
extern char DAT_145ab3170;
extern void* DAT_145a6ad70;
extern void* DAT_145a6bd90;
extern char DAT_145ab3af0;
extern char DAT_145ab3af8;
extern char DAT_145ab3b08;
extern void* DAT_145a6ab60;
extern char DAT_145abd8d0;
extern void* DAT_145b0d198;
extern void* DAT_145b673c0;
extern char DAT_140d40170;
extern bool DAT_14378e8a0;
extern int DAT_14378ee70;
extern void* DAT_14378f158;
extern void* DAT_145be8060;
extern bool DAT_14378e660;
extern void* DAT_14378e678;
extern void* DAT_14378e690;
extern bool DAT_14379a660;
extern bool DAT_143846340;
extern void* DAT_1458d0780;
extern bool DAT_14378f140;
extern char DAT_145ac61f0;
extern void* DAT_1459da210;
extern char DAT_145aa4780;

struct GameMain_FUN {
    char unk00[0x28];
    bool running;
    char unk29[0x40 - 0x29];
    int unk40;
    char unk44[0x1c8 - 0x44];
    void* unk1c8;
};
extern GameMain_FUN* DAT_145aa4278;
extern void* DAT_145aa4290;
extern int DAT_14378e9c0;
extern char DAT_1461e0900;
extern float DAT_14371a0b8;
extern float DAT_146721a04;
extern void* DAT_146721ac0;
extern void* DAT_146721a60;
extern bool DAT_146721af0;
extern bool DAT_146721af1;
extern bool DAT_14378ebb8;
extern bool DAT_14378ec00;
extern void* DAT_146721a68;
extern char DAT_140d40c00;
extern void* DAT_145a6bda0;
extern char DAT_145ac61d0;
extern bool DAT_14378ef48;
extern bool DAT_14378ef60;
extern void* DAT_145aa4288;
extern const char* DAT_14378e8b8;
extern const char* DAT_14378e8d0;
extern const char* DAT_14378e8e8;
extern const char* DAT_14378e900;
extern void* DAT_145fff088;

struct Flags940_FUN {
    char unk000[0x940];
    bool unk940;
};
extern Flags940_FUN* DAT_145aa4388;
extern bool DAT_14378e510;
extern void* DAT_145aa46f0;
extern void* DAT_145a5fe10;
extern bool DAT_14378e4c8;

struct Renderer_FUN {
    char unk00[0x51];
    bool unk51;
};
extern Renderer_FUN* DAT_146593be8;
extern bool DAT_145aa425d;
extern float DAT_142c4b1f0;
extern const char* DAT_14378e918;
extern char DAT_140d42520;

struct Window_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Setup(bool flag, void* a, void* b, int c, int d, bool e, bool f);
    virtual void v03();
    virtual void v04();
    virtual bool IsReady();
};

struct Input_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Enable(bool flag);
};

struct Settings_FUN {
    char unk00[0x98];
    void* unk98;
    char unkA0[0xb0 - 0xa0];
    int unkB0;
};

struct Hook8_FUN {
    void* unk00;
    void* unk08;
};

struct Hook10_FUN {
    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_140d3ec60(char* path);
void FUN_1401cea50(const char* name);
void FUN_141b1afc0();
void FUN_141b41a60();
void FUN_140d246c0();
void FUN_141b7cf20(int a);
void FUN_141b7d230(const char* s);
void FUN_14082f140();
void FUN_1414a69f0();
void FUN_141c95d60();
void FUN_1401713f0();
void* FUN_1406a2d10(void* p);
void FUN_1401b3ba0();
void FUN_141b10fd0(void* p);
void FUN_141b10d00(void* p);
void* FUN_140d4bfb0();
void FUN_1409c2e90();
void FUN_141b12b10(__int64 t);
void FUN_141b3fa00(int a);
void FUN_140633270();
Settings_FUN* FUN_1414813f0();
void FUN_14292c4d0(Settings_FUN* s, void* a, void* b, void* c, bool d, bool e, void* f, void* g);
void FUN_140d4d290();
void FUN_140550400(void* p, const char* key);
void FUN_140024120();
void FUN_14010a0a0();
bool FUN_140046d60();
void FUN_140046d80(int a);
void FUN_140046d90(int a);
void FUN_140d41cb0();
Input_FUN* FUN_14292ca40();
void FUN_141b7d100(bool a);
void FUN_1401375a0();
void FUN_141c81790();
void FUN_14066c5b0();
void* FUN_140678580(void* p);
void FUN_140d56250();
void FUN_140d4d320();
void* FUN_140630bd0(void* p);
void* FUN_140d45140(void* p);
void FUN_1400fdfd0();
void FUN_14061ad70();
void FUN_1401d6af0();
void FUN_1407cbd30();
void* FUN_140f02e70(void* p);
Callback_FUN* FUN_140e20f40(void* p);
void* FUN_140f8cc10(void* p);
void FUN_140d0cbc0();
void* FUN_140d139b0(void* p);
void FUN_1406b2eb0();
void FUN_140570580();
void* FUN_140ca2560(void* p);
void* FUN_140fdfb40(void* p);
void FUN_1401e8040();
void* FUN_140d45280(void* p);
void* FUN_140fc8fa0(void* p);
void* FUN_140d4c240();
void* FUN_140c776f0(void* p);
void FUN_1406371f0();
void FUN_1427d1f40();
void RegisterBethesdaSceneObjectFactories();
void FUN_141b672a0();
void FUN_140d3fd60();
Hook8_FUN* FUN_14292c110();
void FUN_140d400c0();
Hook10_FUN* FUN_14292d190();
void FUN_141b48000(bool a);
void FUN_141b4ec90(void* p, void* a, int b, int c);
void FUN_141b4f7d0(void* p, const char* s);
void FUN_140d42310(void** out);
void FUN_141caedf0();
void FUN_140d699b0();
void FUN_140d69990();
void FUN_140d0cc00(bool a);
void FUN_140d0cc80(void* a);
void FUN_141b7db30(const char* a, const char* b, int c);
void FUN_140d3ef60();
void FUN_140633440();
void FUN_141b25e40();
void FUN_141b26490(bool a);
void* FUN_141b20510(void* p, bool a);
void* FUN_141b27830(void* p);
GameMain_FUN* FUN_140d35c10(void* p, void* a, void* b);
void FUN_140633590();
void FUN_141b50720(void (*f)());
void FUN_140d424d0();
void FUN_141b50730(void (*f)());
void FUN_141b50690(int a, int b, int c);
void FUN_141ce6000();
void FUN_14289c2b0();
void FUN_141ccda60();
void FUN_140d42580();
void FUN_141cf6190(void* a, void (*f)());
void* FUN_14012d650(void* p, int a);
void FUN_141d0b390(void* p);
void FUN_140d40840();
void FUN_140d40910();
void FUN_140d37db0(GameMain_FUN* m);
void FUN_140d3ce10();
void* FUN_141b62e60(void* p, int a);
void FUN_140cbc250();
void FUN_14286e580();
void FUN_14286e550(bool a);
void FUN_142860640();
void FUN_142860570(bool a);
void FUN_140d3c5a0(GameMain_FUN* m, bool a);
void FUN_1400fb180(void* p, void* a, void* b, bool c);
void FUN_140b04c70();
void FUN_141d0b3b0(void* p);
void FUN_140d1d310();
void FUN_140cec960();
void FUN_140d3eff0();
void FUN_141ca3a10(void* p, int a);
bool FUN_140d3f5c0(void** out);
void FUN_140d3f900(void* p);
void FUN_142571ec0();
void FUN_141b670b0();
void FUN_141b09dd0();
void FUN_1409fd0c0();
Window_FUN* FUN_14292d0e0();
void FUN_140d53350();
void FUN_1412a1cb0(bool a);
void FUN_140bc5fb0();
void FUN_1400fb360(void* p, void* a, void* b, float c, bool d);
void FUN_142485670(Renderer_FUN* r);
void FUN_140267d70();
void FUN_14125b4a0();

bool FUN_140d360a0()
{
    DAT_146a8c9c0 = 2;
    CoInitialize(0);
    char path[0x104];
    FUN_140d3ec60(path);
    int threads = DAT_1436d48a0;
    if (threads < 4) {
        threads = 4;
    }
    DAT_1436d48a0 = threads;
    void* wnd = FindWindowA(DAT_14378e400, 0);
    if (wnd) {
        SetForegroundWindow(wnd);
        return false;
    }
    FUN_1401cea50(DAT_14378e400);
    FUN_141b1afc0();
    FUN_141b41a60();
    FUN_140d246c0();
    FUN_141b7cf20(0);
    FUN_141b7d230("DATA");
    FUN_14082f140();
    FUN_1414a69f0();
    FUN_141c95d60();
    FUN_1401713f0();
    if (!DAT_145a01710) {
        DAT_145a01710 = FUN_1406a2d10(&DAT_145aa5280);
    }
    FUN_1401b3ba0();
    if (!DAT_145a057e0) {
        DAT_145a057e0 = &DAT_145aa5340;
        FUN_141b10fd0(&DAT_145aa5348);
        FUN_141b10d00(&DAT_145aa5358);
        DAT_145a057e0 = &DAT_145aa5340;
    }
    if (!DAT_1458ceb20) {
        DAT_1458ceb20 = FUN_140d4bfb0();
    }
    FUN_1409c2e90();
    __time64_t now;
    FUN_141b12b10(_time64(&now));
    FUN_141b3fa00(0);
    FUN_140633270();

    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x3b;
    FUN_14292c4d0(FUN_1414813f0(), 0, 0, 0, false, false, 0, 0);
    DAT_146a8c9c0 = saved;

    FUN_140d4d290();
    FUN_140550400(DAT_14609bdc0, "Software\\Bethesda Softworks\\Fallout4");

    FUN_140024120();
    DAT_145edb528->LoadFrom(path);
    strcpy_s(path, 0x104, DAT_145edb640);
    strcat_s(path, 0x104, DAT_14378e418);
    FUN_140024120();
    DAT_145edb528->LoadFrom(path);
    strcpy_s(path, 0x104, DAT_145edb640);
    strcat_s(path, 0x104, DAT_14378e410);
    FUN_14010a0a0();
    DAT_145b5be58->LoadFrom(path);
    strcpy_s(path, 0x104, DAT_145edb640);
    strcat_s(path, 0x104, DAT_14378e420);
    FUN_14010a0a0();
    DAT_145b5be58->LoadFrom(path);

    if (FUN_140046d60()) {
        FUN_140046d80(1);
        FUN_140046d90(1);
    }
    FUN_140d41cb0();
    FUN_1414813f0();
    FUN_14292ca40()->Enable(DAT_14378e4b0);
    FUN_141b7d100(DAT_14378ee58);
    int jobs = DAT_14378e588;
    FUN_1401375a0();
    FUN_141c81790();
    FUN_14066c5b0();
    if (!DAT_1458d0880) {
        DAT_1458d0880 = FUN_140678580(&DAT_145aa5360);
    }
    DAT_146721940 = (void*)FUN_140d56250;
    FUN_140d4d320();

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x32;
    if (!DAT_1458d0ad0) {
        DAT_1458d0ad0 = FUN_140630bd0(&DAT_145aa8930);
    }
    DAT_146a8c9c0 = saved;
    if (!DAT_1459d75c8) {
        DAT_1459d75c8 = FUN_140d45140(&DAT_145ab38d0);
    }
    FUN_1400fdfd0();
    FUN_14061ad70();
    FUN_1401d6af0();
    FUN_1407cbd30();
    if (!DAT_1458cee98) {
        DAT_1458cee98 = FUN_140f02e70(&DAT_145ab3bf0);
    }
    Callback_FUN* cb = DAT_145aa4710;
    if (!cb) {
        cb = FUN_140e20f40(&DAT_145ab3930);
        DAT_145aa4710 = cb;
    }
    cb->callback = &DAT_140d7f520;
    if (!DAT_1459d75c0) {
        DAT_1459d75c0 = FUN_140f8cc10(&DAT_145ab3950);
    }
    FUN_140d0cbc0();
    if (!DAT_1458d0788) {
        DAT_1458d0788 = FUN_140d139b0(&DAT_145abc280);
    }
    FUN_1406b2eb0();
    FUN_140570580();
    if (!DAT_1458ceb30) {
        DAT_1458ceb30 = FUN_140ca2560(&DAT_145abc020);
    }
    if (!DAT_1458e2a30) {
        DAT_1458e2a30 = FUN_140fdfb40(&DAT_145ab3b10);
    }
    FUN_1401e8040();

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5f;
    if (!DAT_1458d4980) {
        DAT_1458d4980 = FUN_140d45280(&DAT_145aa8860);
    }
    DAT_146a8c9c0 = 0x6a;
    if (!DAT_1458d32f0) {
        DAT_1458d32f0 = FUN_140fc8fa0(&DAT_145ab3170);
    }
    DAT_146a8c9c0 = saved;
    if (!DAT_145a6ad70) {
        DAT_145a6ad70 = FUN_140d4c240();
    }
    if (!DAT_145a6bd90) {
        DAT_145a6bd90 = &DAT_145ab3af0;
        FUN_141b10fd0(&DAT_145ab3af8);
        FUN_141b10d00(&DAT_145ab3b08);
        DAT_145a6bd90 = &DAT_145ab3af0;
    }
    if (!DAT_145a6ab60) {
        DAT_145a6ab60 = FUN_140c776f0(&DAT_145abd8d0);
    }
    FUN_1406371f0();
    DAT_145b0d198 = (void*)FUN_1427d1f40;
    RegisterBethesdaSceneObjectFactories();
    DAT_145b673c0 = (void*)FUN_141b672a0;
    FUN_1414813f0()->unk98 = (void*)FUN_140d3fd60;
    FUN_1414813f0();
    FUN_14292c110()->unk08 = (void*)FUN_140d400c0;
    FUN_1414813f0();
    FUN_14292d190()->unk10 = &DAT_140d40170;

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;
    FUN_141b48000(DAT_14378e8a0);
    void* mem = HeapAlloc_FUN(0x18);
    if (mem) {
        FUN_141b4ec90(mem, DAT_14378f158, DAT_14378ee70, 0);
    }
    DAT_146a8c9c0 = saved;
    if (DAT_145be8060) {
        FUN_141b4f7d0(DAT_145be8060, "DATA");
    }
    void* startup;
    FUN_140d42310(&startup);
    FUN_141caedf0();

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;
    FUN_140d699b0();
    if (!DAT_14378e660) {
        FUN_140d69990();
    }
    FUN_140d0cc00(DAT_14378e660);
    FUN_140d0cc80(DAT_14378e678);
    FUN_140d0cc80(DAT_14378e690);
    DAT_146a8c9c0 = saved;
    FUN_141b7db30("MESHES\\DEBRIS\\", "data\\", 0);

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 9;
    FUN_140d3ef60();
    DAT_146a8c9c0 = saved;
    FUN_140633440();
    FUN_141b25e40();
    FUN_141b26490(DAT_14379a660 && DAT_143846340);

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    if (!DAT_1458d0780) {
        DAT_1458d0780 = FUN_141b20510(&DAT_145ac61f0, DAT_14378f140);
    }
    if (!DAT_1459da210) {
        DAT_1459da210 = FUN_141b27830(&DAT_145aa4780);
    }
    DAT_146a8c9c0 = 0x55;
    mem = HeapAlloc_FUN(0x268);
    if (mem) {
        DAT_145aa4278 = FUN_140d35c10(mem, startup, DAT_145aa4290);
    } else {
        DAT_145aa4278 = 0;
    }
    DAT_146a8c9c0 = saved;
    FUN_141b50720(FUN_140633590);
    FUN_141b50730(FUN_140d424d0);
    FUN_141b50690(0, 0, jobs);
    FUN_141ce6000();
    FUN_14289c2b0();
    FUN_141ccda60();
    FUN_141cf6190(&DAT_140d42520, FUN_140d42580);
    SendState(0);

    int value = DAT_145aa4278->unk40;
    FUN_1414813f0()->unkB0 = value;
    FUN_1414813f0();
    if (DAT_14378e9c0) {
        mem = HeapAlloc_FUN(8);
        void* obj;
        if (mem) {
            obj = FUN_14012d650(mem, DAT_14378e9c0);
        } else {
            obj = 0;
        }
        DAT_145aa4278->unk1c8 = obj;
    }
    FUN_141d0b390(&DAT_1461e0900);
    DAT_146721a04 = DAT_14371a0b8;
    DAT_146721ac0 = (void*)FUN_140d40840;
    DAT_146721a60 = 0;
    DAT_146721af0 = DAT_14378ebb8;
    DAT_146721af1 = DAT_14378ec00;
    DAT_146721a68 = (void*)FUN_140d40910;
    SetUnhandledExceptionFilter(&DAT_140d40c00);
    FUN_140d37db0(DAT_145aa4278);
    FUN_140d3ce10();

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x56;
    if (!DAT_145a6bda0) {
        DAT_145a6bda0 = FUN_141b62e60(&DAT_145ac61d0, 2);
    }
    DAT_146a8c9c0 = saved;
    FUN_140cbc250();
    FUN_14286e580();
    FUN_14286e550(DAT_14378ef48);
    FUN_142860640();
    FUN_142860570(DAT_14378ef60);
    FUN_140d3c5a0(DAT_145aa4278, true);
    FUN_1400fb180(DAT_145aa4288, 0, 0, true);
    FUN_140b04c70();
    FUN_141d0b3b0(&DAT_1461e0900);

    saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x46;
    FUN_140d1d310();
    DAT_146a8c9c0 = saved;
    FUN_140cec960();

    bool startGame = true;
    if (HasText(DAT_14378e8b8) || (HasText(DAT_14378e8d0) && HasText(DAT_14378e8e8) && HasText(DAT_14378e900))) {
        FUN_140d3eff0();
        FUN_141ca3a10(DAT_145fff088, 5);
        SendState(2);

        if (HasText(DAT_14378e8b8) || (HasText(DAT_14378e8d0) && HasText(DAT_14378e8e8) && HasText(DAT_14378e900))) {
            if (!DAT_145aa4388->unk940) {
                void* save = 0;
                startGame = FUN_140d3f5c0(&save);
                if (!startGame) {
                    FUN_140d3f900(save);
                }
            }
        }
    }
    FUN_142571ec0();
    if (DAT_14378e510) {
        FUN_141b670b0();
        if (DAT_14378e510) {
            if (!DAT_145aa46f0) {
                FUN_141b09dd0();
            }
            if (!DAT_145a5fe10) {
                FUN_1409fd0c0();
            }
        }
    }
    DAT_145aa4278->running = true;
    bool windowed = DAT_14378e4c8;
    FUN_14292d0e0()->Setup(windowed, 0, 0, 0, 0, false, false);
    bool ready = FUN_14292d0e0()->IsReady();
    DAT_146593be8->unk51 = ready;
    if (!DAT_145aa425d && ready) {
        FUN_140d53350();
    }
    if (startGame) {
        if (ready) {
            FUN_1412a1cb0(true);
        } else {
            FUN_140bc5fb0();
        }
        FUN_1400fb360(DAT_145aa4288, 0, 0, DAT_142c4b1f0, false);
    }
    FUN_142485670(DAT_146593be8);
    FUN_140267d70();
    if (strlen(DAT_14378e918)) {
        FUN_14125b4a0();
    }
    return true;
}
}   // namespace f4m_140d360a0

// @f4 0x140d36d50
namespace f4m_140d36d50 {
class BSSystemMonitor { public: enum TIMER { T0 = 0 }; static void StartTimer(TIMER t); static void StopTimer(TIMER t); };
class BSShaderAccumulator { public: void ClearSunQueries(); };
class BSGeometryListCullingProcess : public BSShaderAccumulator { };
namespace DrawWorld { BSGeometryListCullingProcess* QGeometryListCullingProcess(); }
namespace TESAudio { void PauseUnpauseAllAudio(bool b, unsigned int n); }
class BSIdleInputWatcher { public: void ResetInputTime(); };
class TES { public: char unk00[0xc5]; bool bFlagA; bool bFlagB; };
class Main
{
public:
    char unk00[0x24];
    bool bQuit;
    bool bGameReset;
    char unk26[0x30 - 0x26];
    HWND hwnd;
    void Run_WindowsMessageLoop();
    void OnIdle();
    void PerformGameReset();
    static void FUN_140d36d50();
};
extern Main* DAT_145aa4278;
extern TES* DAT_145aa4288;
extern void* DAT_145aa4398;
extern bool DAT_14378e618;
extern bool DAT_145aa425d;
extern BSIdleInputWatcher* DAT_145a59238;
// src: PC_PDB_2019 0x140d36d50
void Main::FUN_140d36d50()
{
    bool paused = false;
    do
    {
        BSSystemMonitor::StartTimer(BSSystemMonitor::T0);
        DAT_145aa4278->Run_WindowsMessageLoop();
        HWND hActive = DAT_145aa4278->hwnd;
        if (GetActiveWindow() != hActive
            && !(DAT_145aa4288 && (DAT_145aa4288->bFlagA || DAT_145aa4288->bFlagB))
            && !DAT_145aa4398 && !DAT_14378e618)
        {
            if (!paused)
            {
                paused = true;
                TESAudio::PauseUnpauseAllAudio(paused, 0);
                DrawWorld::QGeometryListCullingProcess()->ClearSunQueries();
            }
            Sleep(50);
        }
        else
        {
            if (paused)
            {
                paused = false;
                TESAudio::PauseUnpauseAllAudio(false, 0);
                DAT_145a59238->ResetInputTime();
            }
            DAT_145aa4278->OnIdle();
        }
        if (DAT_145aa4278->bQuit)
            break;
        if (DAT_145aa4278->bGameReset && DAT_145aa425d)
            DAT_145aa4278->PerformGameReset();
        BSSystemMonitor::StopTimer(BSSystemMonitor::T0);
    } while (true);
}
}   // namespace f4m_140d36d50
