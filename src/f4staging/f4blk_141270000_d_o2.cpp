// src/f4staging/f4blk_141270000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14127d040
namespace f4m_14127d040 {
extern int DAT_145adb888;
extern unsigned char DAT_145adb880[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e40();

void* FUN_14127d040()
{
    if ((DAT_145adb888 & 1) == 0)
    {
        DAT_145adb888 = DAT_145adb888 | 1;
        FUN_141b41d40(DAT_145adb880, "fHUD_CompassDial");
        FUN_142936bcc(FUN_142bf1e40);
    }
    return DAT_145adb880;
}
}   // namespace f4m_14127d040

// @f4 0x14127d0a0
namespace f4m_14127d0a0 {
extern int DAT_145adb898;
extern unsigned char DAT_145adb890[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e70();

void* FUN_14127d0a0()
{
    if ((DAT_145adb898 & 1) == 0)
    {
        DAT_145adb898 = DAT_145adb898 | 1;
        FUN_141b41d40(DAT_145adb890, "fHUD_MaxPowerDial");
        FUN_142936bcc(FUN_142bf1e70);
    }
    return DAT_145adb890;
}
}   // namespace f4m_14127d0a0

// @f4 0x14127d100
namespace f4m_14127d100 {
extern int DAT_145adb8a8;
extern unsigned char DAT_145adb8a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e50();

void* FUN_14127d100()
{
    if ((DAT_145adb8a8 & 1) == 0)
    {
        DAT_145adb8a8 = DAT_145adb8a8 | 1;
        FUN_141b41d40(DAT_145adb8a0, "fHUD_FatigueDial");
        FUN_142936bcc(FUN_142bf1e50);
    }
    return DAT_145adb8a0;
}
}   // namespace f4m_14127d100

// @f4 0x14127d160
namespace f4m_14127d160 {
extern int DAT_145adb8b8;
extern unsigned char DAT_145adb8b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e10();

void* FUN_14127d160()
{
    if ((DAT_145adb8b8 & 1) == 0)
    {
        DAT_145adb8b8 = DAT_145adb8b8 | 1;
        FUN_141b41d40(DAT_145adb8b0, "fHUD_ClipCounterHunds");
        FUN_142936bcc(FUN_142bf1e10);
    }
    return DAT_145adb8b0;
}
}   // namespace f4m_14127d160

// @f4 0x14127d1c0
namespace f4m_14127d1c0 {
extern const char* DAT_145adb8c0;
extern uint32_t DAT_145adb8c8;
void FUN_141b41d40(const char** string, const char* value);
void FUN_142bf1e30();
int FUN_142936bcc(void (*callback)());

// src: string fHUD_ClipCounterTens; REASONED returns the cached HUD number variable name.
const char** GetHudClipCounterTensName() {
    const uint32_t initialized = DAT_145adb8c8;
    if ((initialized & 1) == 0) {
        DAT_145adb8c8 = initialized | 1;
        FUN_141b41d40(&DAT_145adb8c0, "fHUD_ClipCounterTens");
        FUN_142936bcc(FUN_142bf1e30);
    }
    return &DAT_145adb8c0;
}
}   // namespace f4m_14127d1c0

// @f4 0x14127d220
namespace f4m_14127d220 {
extern int DAT_145adb8d8;
extern unsigned char DAT_145adb8d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e20();

void* FUN_14127d220()
{
    if ((DAT_145adb8d8 & 1) == 0)
    {
        DAT_145adb8d8 = DAT_145adb8d8 | 1;
        FUN_141b41d40(DAT_145adb8d0, "fHUD_ClipCounterOnes");
        FUN_142936bcc(FUN_142bf1e20);
    }
    return DAT_145adb8d0;
}
}   // namespace f4m_14127d220

// @f4 0x14127d280
namespace f4m_14127d280 {
extern int DAT_145adb8e8;
extern unsigned char DAT_145adb8e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1de0();

void* FUN_14127d280()
{
    if ((DAT_145adb8e8 & 1) == 0)
    {
        DAT_145adb8e8 = DAT_145adb8e8 | 1;
        FUN_141b41d40(DAT_145adb8e0, "fHUD_AmmoCounterHunds");
        FUN_142936bcc(FUN_142bf1de0);
    }
    return DAT_145adb8e0;
}
}   // namespace f4m_14127d280

// @f4 0x14127d2e0
namespace f4m_14127d2e0 {
extern int DAT_145adb8f8;
extern unsigned char DAT_145adb8f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e00();

void* FUN_14127d2e0()
{
    if ((DAT_145adb8f8 & 1) == 0)
    {
        DAT_145adb8f8 = DAT_145adb8f8 | 1;
        FUN_141b41d40(DAT_145adb8f0, "fHUD_AmmoCounterTens");
        FUN_142936bcc(FUN_142bf1e00);
    }
    return DAT_145adb8f0;
}
}   // namespace f4m_14127d2e0

// @f4 0x14127d340
namespace f4m_14127d340 {
extern int DAT_145adb908;
extern unsigned char DAT_145adb900[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1df0();

void* FUN_14127d340()
{
    if ((DAT_145adb908 & 1) == 0)
    {
        DAT_145adb908 = DAT_145adb908 | 1;
        FUN_141b41d40(DAT_145adb900, "fHUD_AmmoCounterOnes");
        FUN_142936bcc(FUN_142bf1df0);
    }
    return DAT_145adb900;
}
}   // namespace f4m_14127d340

// @f4 0x14127d3a0
namespace f4m_14127d3a0 {
extern int DAT_145adb918;
extern unsigned char DAT_145adb910[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1eb0();

void* FUN_14127d3a0()
{
    if ((DAT_145adb918 & 1) == 0)
    {
        DAT_145adb918 = DAT_145adb918 | 1;
        FUN_141b41d40(DAT_145adb910, "fHUD_RadsCounterTens");
        FUN_142936bcc(FUN_142bf1eb0);
    }
    return DAT_145adb910;
}
}   // namespace f4m_14127d3a0

// @f4 0x14127d400
namespace f4m_14127d400 {
extern int DAT_145adb928;
extern unsigned char DAT_145adb920[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1ea0();

void* FUN_14127d400()
{
    if ((DAT_145adb928 & 1) == 0)
    {
        DAT_145adb928 = DAT_145adb928 | 1;
        FUN_141b41d40(DAT_145adb920, "fHUD_RadsCounterOnes");
        FUN_142936bcc(FUN_142bf1ea0);
    }
    return DAT_145adb920;
}
}   // namespace f4m_14127d400

// @f4 0x14127d460
namespace f4m_14127d460 {
extern int DAT_145adb938;
extern unsigned char DAT_145adb930[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1ed0();

void* FUN_14127d460()
{
    if ((DAT_145adb938 & 1) == 0)
    {
        DAT_145adb938 = DAT_145adb938 | 1;
        FUN_141b41d40(DAT_145adb930, "fHUD_cArmLColor");
        FUN_142936bcc(FUN_142bf1ed0);
    }
    return DAT_145adb930;
}
}   // namespace f4m_14127d460

// @f4 0x14127d4c0
namespace f4m_14127d4c0 {
extern int DAT_145adb948;
extern unsigned char DAT_145adb940[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1ee0();

void* FUN_14127d4c0()
{
    if ((DAT_145adb948 & 1) == 0)
    {
        DAT_145adb948 = DAT_145adb948 | 1;
        FUN_141b41d40(DAT_145adb940, "fHUD_cArmLLamp");
        FUN_142936bcc(FUN_142bf1ee0);
    }
    return DAT_145adb940;
}
}   // namespace f4m_14127d4c0

// @f4 0x14127d520
namespace f4m_14127d520 {
extern int DAT_145adb958;
extern unsigned char DAT_145adb950[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1ef0();

void* FUN_14127d520()
{
    if ((DAT_145adb958 & 1) == 0)
    {
        DAT_145adb958 = DAT_145adb958 | 1;
        FUN_141b41d40(DAT_145adb950, "fHUD_cArmRColor");
        FUN_142936bcc(FUN_142bf1ef0);
    }
    return DAT_145adb950;
}
}   // namespace f4m_14127d520

// @f4 0x14127d580
namespace f4m_14127d580 {
extern int DAT_145adb968;
extern unsigned char DAT_145adb960[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f00();

void* FUN_14127d580()
{
    if ((DAT_145adb968 & 1) == 0)
    {
        DAT_145adb968 = DAT_145adb968 | 1;
        FUN_141b41d40(DAT_145adb960, "fHUD_cArmRLamp");
        FUN_142936bcc(FUN_142bf1f00);
    }
    return DAT_145adb960;
}
}   // namespace f4m_14127d580

// @f4 0x14127d5e0
namespace f4m_14127d5e0 {
extern int DAT_145adb978;
extern unsigned char DAT_145adb970[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f10();

void* FUN_14127d5e0()
{
    if ((DAT_145adb978 & 1) == 0)
    {
        DAT_145adb978 = DAT_145adb978 | 1;
        FUN_141b41d40(DAT_145adb970, "fHUD_cHeadColor");
        FUN_142936bcc(FUN_142bf1f10);
    }
    return DAT_145adb970;
}
}   // namespace f4m_14127d5e0

// @f4 0x14127d640
namespace f4m_14127d640 {
extern int DAT_145adb988;
extern unsigned char DAT_145adb980[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f20();

void* FUN_14127d640()
{
    if ((DAT_145adb988 & 1) == 0)
    {
        DAT_145adb988 = DAT_145adb988 | 1;
        FUN_141b41d40(DAT_145adb980, "fHUD_cHeadLamp");
        FUN_142936bcc(FUN_142bf1f20);
    }
    return DAT_145adb980;
}
}   // namespace f4m_14127d640

// @f4 0x14127d6a0
namespace f4m_14127d6a0 {
extern int DAT_145adb998;
extern unsigned char DAT_145adb990[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f30();

void* FUN_14127d6a0()
{
    if ((DAT_145adb998 & 1) == 0)
    {
        DAT_145adb998 = DAT_145adb998 | 1;
        FUN_141b41d40(DAT_145adb990, "fHUD_cLegLColor");
        FUN_142936bcc(FUN_142bf1f30);
    }
    return DAT_145adb990;
}
}   // namespace f4m_14127d6a0

// @f4 0x14127d700
namespace f4m_14127d700 {
extern int DAT_145adb9a8;
extern unsigned char DAT_145adb9a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f40();

void* FUN_14127d700()
{
    if ((DAT_145adb9a8 & 1) == 0)
    {
        DAT_145adb9a8 = DAT_145adb9a8 | 1;
        FUN_141b41d40(DAT_145adb9a0, "fHUD_cLegLLamp");
        FUN_142936bcc(FUN_142bf1f40);
    }
    return DAT_145adb9a0;
}
}   // namespace f4m_14127d700

// @f4 0x14127d760
namespace f4m_14127d760 {
extern int DAT_145adb9b8;
extern unsigned char DAT_145adb9b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f50();

void* FUN_14127d760()
{
    if ((DAT_145adb9b8 & 1) == 0)
    {
        DAT_145adb9b8 = DAT_145adb9b8 | 1;
        FUN_141b41d40(DAT_145adb9b0, "fHUD_cLegRColor");
        FUN_142936bcc(FUN_142bf1f50);
    }
    return DAT_145adb9b0;
}
}   // namespace f4m_14127d760

// @f4 0x14127d7c0
namespace f4m_14127d7c0 {
// FUN_14127d7c0: returns the type name string "fHUD_cLegRLamp", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t DAT_145adb9c8;
extern BSFixedString DAT_145adb9c0;

BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_text);
void DAT_142bf1f60();
int FUN_142936bcc(void (*a_function)());

const BSFixedString* FUN_14127d7c0()
{
    if (!(DAT_145adb9c8 & 1)) {
        DAT_145adb9c8 |= 1;
        FUN_141b41d40(&DAT_145adb9c0, "fHUD_cLegRLamp");
        FUN_142936bcc(DAT_142bf1f60);
    }
    return &DAT_145adb9c0;
}
}   // namespace f4m_14127d7c0

// @f4 0x14127d820
namespace f4m_14127d820 {
extern int DAT_145adb9d8;
extern unsigned char DAT_145adb9d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1f70();

void* FUN_14127d820()
{
    if ((DAT_145adb9d8 & 1) == 0)
    {
        DAT_145adb9d8 = DAT_145adb9d8 | 1;
        FUN_141b41d40(DAT_145adb9d0, "fHUD_cTorsoColor");
        FUN_142936bcc(FUN_142bf1f70);
    }
    return DAT_145adb9d0;
}
}   // namespace f4m_14127d820

// @f4 0x14127d880
namespace f4m_14127d880 {
struct StringHandle
{
    void* entry;
};

extern StringHandle DAT_145adb9e0;
extern uint32_t DAT_145adb9e8;

void FUN_141b41d40(StringHandle* string, const char* text);
void FUN_142bf1f80();
int FUN_142936bcc(void (*cleanup)());

const StringHandle* FUN_14127d880()
{
    if (!(DAT_145adb9e8 & 1))
    {
        DAT_145adb9e8 |= 1;
        FUN_141b41d40(&DAT_145adb9e0, "fHUD_cTorsoLamp");
        FUN_142936bcc(FUN_142bf1f80);
    }
    return &DAT_145adb9e0;
}
}   // namespace f4m_14127d880

// @f4 0x14127d8e0
namespace f4m_14127d8e0 {
extern int DAT_145adb9f8;
extern unsigned char DAT_145adb9f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1b40();

void* FUN_14127d8e0()
{
    if ((DAT_145adb9f8 & 1) == 0)
    {
        DAT_145adb9f8 = DAT_145adb9f8 | 1;
        FUN_141b41d40(DAT_145adb9f0, "PowerArmorRenderer");
        FUN_142936bcc(FUN_142bf1b40);
    }
    return DAT_145adb9f0;
}
}   // namespace f4m_14127d8e0

// @f4 0x14127d940
namespace f4m_14127d940 {
extern int DAT_145adba08;
extern unsigned char DAT_145adba00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1b00();

void* FUN_14127d940()
{
    if ((DAT_145adba08 & 1) == 0)
    {
        DAT_145adba08 = DAT_145adba08 | 1;
        FUN_141b41d40(DAT_145adba00, "HUDRainRenderer");
        FUN_142936bcc(FUN_142bf1b00);
    }
    return DAT_145adba00;
}
}   // namespace f4m_14127d940

// @f4 0x14127d9a0
namespace f4m_14127d9a0 {
extern "C" void* FUN_14006b1f0();
extern "C" uint64_t DAT_1438068e8;
extern "C" uint64_t DAT_143806908;
extern "C" uint64_t DAT_143806928;
extern "C" uint64_t DAT_143806948;
extern "C" uint64_t DAT_143806968;
extern "C" uint64_t DAT_143806988;

extern "C" void FUN_14127d9a0()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_1438068e8 = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_143806908 = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_143806928 = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_143806948 = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_143806968 = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(FUN_14006b1f0());
    DAT_143806988 = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace f4m_14127d9a0

// @f4 0x14127da30
namespace f4m_14127da30 {
// src: PC_PDB_2019 0x14127da30

namespace PowerArmorHUDUtils { void UpdateModStatusIndicator(); }

struct LampSub {
    virtual void vt00();
    virtual float GetVariable(const BSFixedString& arName);
};

struct LampHolder {
    char pad00[0x58];
    LampSub sub;
};

struct IAnimationGraphManagerHolder {
    virtual void vt00();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt0A();
    virtual void vt0B();
    virtual void vt0C();
    virtual void vt0D();
    virtual void vt0E();
    virtual void vt0F();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual bool GetGraphVariable(const BSFixedString& arName, float& arValue);
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

struct ModIndicatorEntry {
    BSFixedString* pNameLamp;
    BSFixedString* pNameOld;
    BSFixedString* pNameNew;
    void* unk18;
};

extern ModIndicatorEntry DAT_1438068e8[6];

extern LampHolder* DAT_145aa4388;

extern IAnimationGraphManagerHolder* DAT_145a601b0;

extern float DAT_1438068d0;

void PowerArmorHUDUtils::UpdateModStatusIndicator()
{
    for (uint32_t i = 0; i < 6; i++) {
        float percent = DAT_145aa4388->sub.GetVariable(*DAT_1438068e8[i].pNameLamp);
        bool bValid = percent >= 0.0f && !(percent > 100.0f);

        float flamp = 0.0f;
        float fcolor = 0.0f;
        float flampOld = 0.0f;
        float fcolorOld = 0.0f;

        if (bValid) {
            if (percent > 0.0f) {
                flamp = 1.0f;
                if (!(percent >= DAT_1438068d0))
                    flampOld = 1.0f;
            }
        }

        DAT_145a601b0->GetGraphVariable(*DAT_1438068e8[i].pNameNew, fcolor);
        DAT_145a601b0->GetGraphVariable(*DAT_1438068e8[i].pNameOld, fcolorOld);

        DAT_145a601b0->SetGraphVariable(*DAT_1438068e8[i].pNameNew, flamp);
        DAT_145a601b0->SetGraphVariable(*DAT_1438068e8[i].pNameOld, flampOld);
    }
}
}   // namespace f4m_14127da30

// @f4 0x14127dc50
namespace f4m_14127dc50 {
extern "C" void FUN_141b10fd0(void* object);
extern "C" void FUN_141b10d00(void* object);
extern "C" int FUN_142936bcc(void (*callback)());
extern "C" void FUN_142bf1cf0();

extern "C" uint32_t DAT_145adba10;
extern "C" uint32_t DAT_145adba14;
extern "C" uint8_t DAT_145adba18[];
extern "C" uint8_t DAT_145adba28[];
extern "C" uint8_t DAT_145adba30[];
extern "C" uint8_t DAT_145adba40[];
extern "C" uint8_t DAT_145adba48[];
extern "C" uint8_t DAT_145adba58[];
extern "C" bool DAT_145adba60;
extern "C" uint32_t DAT_145adba68;

// The first word of the collection, viewed as a whole.  src: reasoned name
struct VolatileQword
{
    volatile uint64_t m_uiValue;
};

// The process-wide collection object returned to callers.  src: reasoned name
struct GlobalCollection
{
    uint64_t m_uiField00;      // 0x00
    uint8_t m_auArray1[0x18];  // 0x08
    uint8_t m_auArray2[0x18];  // 0x20
    uint8_t m_auArray3[0x18];  // 0x38
    bool m_bFlag;              // 0x50
};

// src: reasoned name — returns the collection, constructing it on first use.
GlobalCollection* GlobalCollection_Get()
{
    if ((DAT_145adba68 & 1) == 0)
    {
        DAT_145adba68 |= 1;

        DAT_145adba10 = 0;
        DAT_145adba14 = 0;
        (void)((VolatileQword*)&DAT_145adba10)->m_uiValue;

        FUN_141b10fd0(DAT_145adba18);
        FUN_141b10d00(DAT_145adba28);
        FUN_141b10fd0(DAT_145adba30);
        FUN_141b10d00(DAT_145adba40);
        FUN_141b10fd0(DAT_145adba48);
        FUN_141b10d00(DAT_145adba58);

        DAT_145adba60 = false;
        FUN_142936bcc(FUN_142bf1cf0);
    }

    return (GlobalCollection*)&DAT_145adba10;
}
}   // namespace f4m_14127dc50

// @f4 0x14127dcf0
namespace f4m_14127dcf0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adbac8;
extern EventSource DAT_145adba70;
void FUN_142bf1c00();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_14127dcf0()
{
	if (!(DAT_145adbac8 & 1))
	{
		DAT_145adbac8 |= 1;
		DAT_145adba70.kLock.owningThread = 0;
		DAT_145adba70.kLock.lockCount = 0;
		(void)DAT_145adba70.kLock;
		InitArray(&DAT_145adba70.kSinks);
		InitArray(&DAT_145adba70.kPendingRegister);
		InitArray(&DAT_145adba70.kPendingUnregister);
		DAT_145adba70.ucNotifying = 0;
		FUN_142936bcc(FUN_142bf1c00);
	}
	return &DAT_145adba70;
}
}   // namespace f4m_14127dcf0

// @f4 0x14127dda0
namespace f4m_14127dda0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14127dda0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14127dda0

// @f4 0x14127de20
namespace f4m_14127de20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14127de20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14127de20

// @f4 0x14127deb0
namespace f4m_14127deb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14127deb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14127deb0

// @f4 0x14127df00
namespace f4m_14127df00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14127df00(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14127df00

// @f4 0x14127df80
namespace f4m_14127df80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14127df80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14127df80

// @f4 0x14127dfa0
namespace f4m_14127dfa0 {
struct Manager {
    void FUN_140004050(void* item);
};

extern Manager* DAT_1438ccfd8;

// Hands the item to the manager; always returns true.
bool FUN_14127dfa0(void* item)
{
    DAT_1438ccfd8->FUN_140004050(item);
    return true;
}
}   // namespace f4m_14127dfa0
