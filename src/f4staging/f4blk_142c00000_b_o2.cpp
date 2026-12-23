// src/f4staging/f4blk_142c00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142c0b3a0
namespace f4m_142c0b3a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438ca480;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPAEffectColorR:Pipboy" (the key of the setting at DAT_1438ca480)
void DestroyINISetting_fPAEffectColorR_Pipboy()
{
	DAT_1438ca480 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ca480));
	FUN_141c91ef0(&DAT_1438ca480);
}
}   // namespace f4m_142c0b3a0

// @f4 0x142c0b530
namespace f4m_142c0b530 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_1438ca500;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at DAT_1438ca500)
void DestroyINIPrefSetting_uPipboyTargetWidth_Display()
{
	DAT_1438ca500 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438ca500));
	FUN_141c91ef0(&DAT_1438ca500);
}
}   // namespace f4m_142c0b530

// @f4 0x142c0b5f0
namespace f4m_142c0b5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b5f0()
{
}
}   // namespace f4m_142c0b5f0

// @f4 0x142c0b600
namespace f4m_142c0b600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b600()
{
}
}   // namespace f4m_142c0b600

// @f4 0x142c0b670
namespace f4m_142c0b670 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438cad88;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iMaxNumberOfCubemapsPerFrame:Display" (the key of the setting at DAT_1438cad88)
void DestroyINISetting_iMaxNumberOfCubemapsPerFrame_Display()
{
	DAT_1438cad88 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438cad88));
	FUN_141c91ef0(&DAT_1438cad88);
}
}   // namespace f4m_142c0b670

// @f4 0x142c0b6d0
namespace f4m_142c0b6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733138;
void FUN_141b41e60(void *object);

void FUN_142c0b6d0() { FUN_141b41e60(&DAT_146733138); }
}   // namespace f4m_142c0b6d0

// @f4 0x142c0b6e0
namespace f4m_142c0b6e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0b6e0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0b6e0

// @f4 0x142c0b6f0
namespace f4m_142c0b6f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0b6f0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0b6f0

// @f4 0x142c0b700
namespace f4m_142c0b700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0b700()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0b700

// @f4 0x142c0b710
namespace f4m_142c0b710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b710()
{
}
}   // namespace f4m_142c0b710

// @f4 0x142c0b720
namespace f4m_142c0b720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b720()
{
}
}   // namespace f4m_142c0b720

// @f4 0x142c0b7c0
namespace f4m_142c0b7c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b7c0()
{
}
}   // namespace f4m_142c0b7c0

// @f4 0x142c0b860
namespace f4m_142c0b860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b860()
{
}
}   // namespace f4m_142c0b860

// @f4 0x142c0b870
namespace f4m_142c0b870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0b870()
{
}
}   // namespace f4m_142c0b870

// @f4 0x142c0b880
namespace f4m_142c0b880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733340;
void FUN_14282c290(void *object);

void FUN_142c0b880() { FUN_14282c290(&DAT_146733340); }
}   // namespace f4m_142c0b880

// @f4 0x142c0b930
namespace f4m_142c0b930 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* DAT_145b5be58;
extern void* DAT_1438cb420;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fShadowDistance:Display" (the key of the setting at DAT_1438cb420)
void DestroyINIPrefSetting_fShadowDistance_Display()
{
	DAT_1438cb420 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_1438cb420));
	FUN_141c91ef0(&DAT_1438cb420);
}
}   // namespace f4m_142c0b930

// @f4 0x142c0b9b0
namespace f4m_142c0b9b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438cb450;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSunUpdateThreshold:Display" (the key of the setting at DAT_1438cb450)
void DestroyINISetting_fSunUpdateThreshold_Display()
{
	DAT_1438cb450 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438cb450));
	FUN_141c91ef0(&DAT_1438cb450);
}
}   // namespace f4m_142c0b9b0

// @f4 0x142c0ba70
namespace f4m_142c0ba70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cb8f8;
void FUN_1428cd910(void *object);

void FUN_142c0ba70() { FUN_1428cd910(&DAT_1438cb8f8); }
}   // namespace f4m_142c0ba70

// @f4 0x142c0ba80
namespace f4m_142c0ba80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0ba80()
{
}
}   // namespace f4m_142c0ba80

// @f4 0x142c0ba90
namespace f4m_142c0ba90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cbab0;
void FUN_1428cd910(void *object);

void FUN_142c0ba90() { FUN_1428cd910(&DAT_1438cbab0); }
}   // namespace f4m_142c0ba90

// @f4 0x142c0baa0
namespace f4m_142c0baa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cbad8;
void FUN_1428cd910(void *object);

void FUN_142c0baa0() { FUN_1428cd910(&DAT_1438cbad8); }
}   // namespace f4m_142c0baa0

// @f4 0x142c0bab0
namespace f4m_142c0bab0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438cbb00;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDoHUDQuads:Display" (the key of the setting at DAT_1438cbb00)
void DestroyINISetting_bDoHUDQuads_Display()
{
	DAT_1438cbb00 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb00));
	FUN_141c91ef0(&DAT_1438cbb00);
}
}   // namespace f4m_142c0bab0

// @f4 0x142c0baf0
namespace f4m_142c0baf0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438cbb18;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at DAT_1438cbb18)
void DestroyINISetting_bDoHUDQuadsMerge_Display()
{
	DAT_1438cbb18 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb18));
	FUN_141c91ef0(&DAT_1438cbb18);
}
}   // namespace f4m_142c0baf0

// @f4 0x142c0bb30
namespace f4m_142c0bb30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* DAT_145edb528;
extern void* DAT_1438cbb30;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fHUDQuadsOffset:Display" (the key of the setting at DAT_1438cbb30)
void DestroyINISetting_fHUDQuadsOffset_Display()
{
	DAT_1438cbb30 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438cbb30));
	FUN_141c91ef0(&DAT_1438cbb30);
}
}   // namespace f4m_142c0bb30

// @f4 0x142c0bc10
namespace f4m_142c0bc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1467334b0;
void FUN_142977250(void *object);

void FUN_142c0bc10() { FUN_142977250(&DAT_1467334b0); }
}   // namespace f4m_142c0bc10

// @f4 0x142c0bc20
namespace f4m_142c0bc20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0bc20()
{
}
}   // namespace f4m_142c0bc20

// @f4 0x142c0bc30
namespace f4m_142c0bc30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0bc30()
{
}
}   // namespace f4m_142c0bc30

// @f4 0x142c0bc40
namespace f4m_142c0bc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cbdc0;
void FUN_141ba0750(void *object);

void FUN_142c0bc40() { FUN_141ba0750(&DAT_1438cbdc0); }
}   // namespace f4m_142c0bc40

// @f4 0x142c0bc50
namespace f4m_142c0bc50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0bc50()
{
}
}   // namespace f4m_142c0bc50

// @f4 0x142c0bc60
namespace f4m_142c0bc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c0bc60()
{
}
}   // namespace f4m_142c0bc60

// @f4 0x142c0bc70
namespace f4m_142c0bc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733850;
void FUN_141b41e60(void *object);

void FUN_142c0bc70() { FUN_141b41e60(&DAT_146733850); }
}   // namespace f4m_142c0bc70

// @f4 0x142c0bc80
namespace f4m_142c0bc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1467338b0;
void FUN_142928c90(void *object);

void FUN_142c0bc80() { FUN_142928c90(&DAT_1467338b0); }
}   // namespace f4m_142c0bc80

// @f4 0x142c0bc90
namespace f4m_142c0bc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733848;
void FUN_141b41e60(void *object);

void FUN_142c0bc90() { FUN_141b41e60(&DAT_146733848); }
}   // namespace f4m_142c0bc90

// @f4 0x142c0bca0
namespace f4m_142c0bca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733840;
void FUN_141b41e60(void *object);

void FUN_142c0bca0() { FUN_141b41e60(&DAT_146733840); }
}   // namespace f4m_142c0bca0

// @f4 0x142c0bcb0
namespace f4m_142c0bcb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0bcb0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bcb0

// @f4 0x142c0bcc0
namespace f4m_142c0bcc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0bcc0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bcc0

// @f4 0x142c0bcd0
namespace f4m_142c0bcd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0bcd0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0bcd0

// @f4 0x142c0bce0
namespace f4m_142c0bce0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);

extern "C" void* DAT_146733978;
extern "C" uint32_t DAT_146733988;

extern "C" void FUN_142c0bce0()
{
    void* data = DAT_146733978;
    if (data != nullptr) {
        uint32_t size = DAT_146733988;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&DAT_146733978)->Deallocate();
        DAT_146733988 = 0;
    }
    FUN_141b10fc0(&DAT_146733988);
    FUN_141b11250(&DAT_146733978);
}
}   // namespace f4m_142c0bce0

// @f4 0x142c0bd50
namespace f4m_142c0bd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146733990;
void FUN_14292c160(void *object);

void FUN_142c0bd50() { FUN_14292c160(&DAT_146733990); }
}   // namespace f4m_142c0bd50

// @f4 0x142c0bda0
namespace f4m_142c0bda0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_1430a1fb8[];
extern void* DAT_146733c20;
void FUN_14292b870(void*);

void FUN_142c0bda0()
{
    DAT_146733c20 = DAT_1430a1fb8;
    FUN_14292b870(&DAT_146733c20);
}
}   // namespace f4m_142c0bda0

// @f4 0x142c0bdc0
namespace f4m_142c0bdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146734310;
void FUN_14292cf70(void *object);

void FUN_142c0bdc0() { FUN_14292cf70(&DAT_146734310); }
}   // namespace f4m_142c0bdc0

// @f4 0x142c0bdd0
namespace f4m_142c0bdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146734368;
void FUN_14292d730(void *object);

void FUN_142c0bdd0() { FUN_14292d730(&DAT_146734368); }
}   // namespace f4m_142c0bdd0

// @f4 0x142c0bde0
namespace f4m_142c0bde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146734388;
void FUN_14292d7e0(void *object);

void FUN_142c0bde0() { FUN_14292d7e0(&DAT_146734388); }
}   // namespace f4m_142c0bde0

// @f4 0x142c0be20
namespace f4m_142c0be20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146734408;
void FUN_14292d320(void *object);

void FUN_142c0be20() { FUN_14292d320(&DAT_146734408); }
}   // namespace f4m_142c0be20

// @f4 0x142c0be30
namespace f4m_142c0be30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146734430;
void FUN_14292d8c0(void *object);

void FUN_142c0be30() { FUN_14292d8c0(&DAT_146734430); }
}   // namespace f4m_142c0be30

// @f4 0x142c0be40
namespace f4m_142c0be40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_1430a21e0;
extern void* DAT_1467344e0;

void FUN_142c0be40()
{
    DAT_1467344e0 = &DAT_1430a21e0;
}
}   // namespace f4m_142c0be40

// @f4 0x142c0be50
namespace f4m_142c0be50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0be50()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0be50

// @f4 0x142c0be60
namespace f4m_142c0be60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0be60()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0be60

// @f4 0x142c0be70
namespace f4m_142c0be70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0be70()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0be70

// @f4 0x142c0be80
namespace f4m_142c0be80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0be80()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0be80

// @f4 0x142c0be90
namespace f4m_142c0be90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0be90()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0be90

// @f4 0x142c0bea0
namespace f4m_142c0bea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0bea0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0bea0

// @f4 0x142c0beb0
namespace f4m_142c0beb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0beb0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0beb0

// @f4 0x142c0bec0
namespace f4m_142c0bec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0bec0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bec0

// @f4 0x142c0bed0
namespace f4m_142c0bed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0bed0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0bed0

// @f4 0x142c0bee0
namespace f4m_142c0bee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0bee0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bee0

// @f4 0x142c0bef0
namespace f4m_142c0bef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0bef0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bef0

// @f4 0x142c0bf00
namespace f4m_142c0bf00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0bf00()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0bf00

// @f4 0x142c0bf60
namespace f4m_142c0bf60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c0bf60()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bf60

// @f4 0x142c0bf70
namespace f4m_142c0bf70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c0bf70()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c0bf70

// @f4 0x142c0bf80
namespace f4m_142c0bf80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c0bf80()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c0bf80
