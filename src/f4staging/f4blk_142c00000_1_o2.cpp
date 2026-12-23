// src/f4staging/f4blk_142c00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142c01000
namespace f4m_142c01000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c10;
void FUN_141b41e60(void *object);

void FUN_142c01000() { FUN_141b41e60(&DAT_146577c10); }
}   // namespace f4m_142c01000

// @f4 0x142c01010
namespace f4m_142c01010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c20;
void FUN_141b41e60(void *object);

void FUN_142c01010() { FUN_141b41e60(&DAT_146577c20); }
}   // namespace f4m_142c01010

// @f4 0x142c01020
namespace f4m_142c01020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c30;
void FUN_141b41e60(void *object);

void FUN_142c01020() { FUN_141b41e60(&DAT_146577c30); }
}   // namespace f4m_142c01020

// @f4 0x142c01030
namespace f4m_142c01030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c40;
void FUN_141b41e60(void *object);

void FUN_142c01030() { FUN_141b41e60(&DAT_146577c40); }
}   // namespace f4m_142c01030

// @f4 0x142c01040
namespace f4m_142c01040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c50;
void FUN_141b41e60(void *object);

void FUN_142c01040() { FUN_141b41e60(&DAT_146577c50); }
}   // namespace f4m_142c01040

// @f4 0x142c01050
namespace f4m_142c01050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c60;
void FUN_141b41e60(void *object);

void FUN_142c01050() { FUN_141b41e60(&DAT_146577c60); }
}   // namespace f4m_142c01050

// @f4 0x142c01060
namespace f4m_142c01060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c70;
void FUN_141b41e60(void *object);

void FUN_142c01060() { FUN_141b41e60(&DAT_146577c70); }
}   // namespace f4m_142c01060

// @f4 0x142c01070
namespace f4m_142c01070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c80;
void FUN_141b41e60(void *object);

void FUN_142c01070() { FUN_141b41e60(&DAT_146577c80); }
}   // namespace f4m_142c01070

// @f4 0x142c01080
namespace f4m_142c01080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ca0;
void FUN_141b41e60(void *object);

void FUN_142c01080() { FUN_141b41e60(&DAT_146577ca0); }
}   // namespace f4m_142c01080

// @f4 0x142c01090
namespace f4m_142c01090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c90;
void FUN_141b41e60(void *object);

void FUN_142c01090() { FUN_141b41e60(&DAT_146577c90); }
}   // namespace f4m_142c01090

// @f4 0x142c010a0
namespace f4m_142c010a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char DAT_146577d30[];
extern unsigned char DAT_146577d38[];
extern unsigned char DAT_146577d40[];
extern unsigned char DAT_146577d48[];
extern unsigned char DAT_146577eb0[];
int FUN_1420c6890(__int64);
static inline void Help_1(__int64& v1007, __int64 v1006, __int64 v1005)
{
    v1007 = (__int64)(*(__int64*)((char*)(v1006)));
    ((vc0*)(v1006))->s12((__int64)(v1005));
}

int FUN_142c010a0(void)
{
    unsigned int v1001;
    unsigned int v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1021;
    __int64 v1007;
    
    __int64 v1022;
    unsigned char t2;
    int t8;
    v1001 = (unsigned int)((int)(*(int*)DAT_146577d30));
    v1002 = (unsigned int)(v1001);
    v1003 = (unsigned int)(v1002 & (unsigned int)31);
    if ((signed char)((unsigned char)(v1003)) > (signed char)9) {
        v1004 = (unsigned int)(v1001 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1005 = (__int64)((__int64)(*(__int64*)DAT_146577d38));
            *(int*)((char*)(v1005)) -= (int)1;
            if ((int)*(int*)((char*)(v1005)) == (int)0) {
                v1006 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                v1007 = (__int64)(*(__int64*)((char*)(v1006)));
                ((vc0*)(v1006))->s12((__int64)(v1005));
            }
            v1021 = (unsigned int)((unsigned int)0);
            *(__int64*)DAT_146577d38 = (__int64)(v1021);
            *(int*)DAT_146577d30 = (int)((int)(*(int*)DAT_146577d30) & (int)(-544));
            
            *(__int64*)DAT_146577d40 = (__int64)(v1021);
            *(__int64*)DAT_146577d48 = (__int64)(v1021);
            return (int)((int)(v1021));
        }
        v1022 = (__int64)((__int64)DAT_146577d30);
        t8 = (int)FUN_1420c6890((__int64)(v1022));
        return (int)(t8);
    }
    return (int)((int)(v1003));
}
}   // namespace f4m_142c010a0

// @f4 0x142c01110
namespace f4m_142c01110 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char DAT_146577d08[];
extern unsigned char DAT_146577d10[];
extern unsigned char DAT_146577d18[];
extern unsigned char DAT_146577d20[];
extern unsigned char DAT_146577eb0[];
int FUN_1420c6890(__int64);

int FUN_142c01110(void)
{
    unsigned int v1001;
    unsigned int v1002;
    unsigned int v1003;
    __int64 v1005;
    unsigned int v1004;
    
    __int64 v1006;
    __int64 v1007;
    __int64 v1021;
    __int64 v1022;
    unsigned char t2;
    int t8;
    v1001 = (unsigned int)((int)(*(int*)DAT_146577d08));
    v1002 = (unsigned int)(v1001);
    v1003 = (unsigned int)(v1002 & (unsigned int)31);
    if ((signed char)((unsigned char)(v1003)) > (signed char)9) {
        v1004 = (unsigned int)(v1001 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1005 = (__int64)((__int64)(*(__int64*)DAT_146577d10));
            *(int*)((char*)(v1005)) -= (int)1;
            if ((int)*(int*)((char*)(v1005)) == (int)0) {
                v1006 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                v1007 = (__int64)(*(__int64*)((char*)(v1006)));
                ((vc0*)(v1006))->s12((__int64)(v1005));
            }
            v1021 = (unsigned int)((unsigned int)0);
            *(__int64*)DAT_146577d10 = (__int64)(v1021);
            *(int*)DAT_146577d08 = (int)((int)(*(int*)DAT_146577d08) & (int)(-544));
            
            *(__int64*)DAT_146577d18 = (__int64)(v1021);
            *(__int64*)DAT_146577d20 = (__int64)(v1021);
            return (int)((int)(v1021));
        }
        v1022 = (__int64)((__int64)DAT_146577d08);
        t8 = (int)FUN_1420c6890((__int64)(v1022));
        return (int)(t8);
    }
    return (int)((int)(v1003));
}
}   // namespace f4m_142c01110

// @f4 0x142c01180
namespace f4m_142c01180 {
extern void* DAT_146577ee8;
extern uint32_t DAT_146577ef0;
extern void* DAT_146577ef8;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142c01180()
{
    const bool isSet = (DAT_146577ef0 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_146577ee8, &DAT_146577ee8, DAT_146577ef8);
        DAT_146577ee8 = 0;
    }
    DAT_146577ef0 = 0;
}
}   // namespace f4m_142c01180

// @f4 0x142c011d0
namespace f4m_142c011d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_146577ee0;

void FUN_142107210(void* instance);

void FUN_142c011d0()
{
    if (DAT_146577ee0) {
        FUN_142107210(DAT_146577ee0);
    }
}
}   // namespace f4m_142c011d0

// @f4 0x142c011f0
namespace f4m_142c011f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ed8;
void FUN_141b41e60(void *object);

void FUN_142c011f0() { FUN_141b41e60(&DAT_146577ed8); }
}   // namespace f4m_142c011f0

// @f4 0x142c01200
namespace f4m_142c01200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ec8;
void FUN_141b41e60(void *object);

void FUN_142c01200() { FUN_141b41e60(&DAT_146577ec8); }
}   // namespace f4m_142c01200

// @f4 0x142c01210
namespace f4m_142c01210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ed0;
void FUN_141b41e60(void *object);

void FUN_142c01210() { FUN_141b41e60(&DAT_146577ed0); }
}   // namespace f4m_142c01210

// @f4 0x142c012a0
namespace f4m_142c012a0 {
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
extern void* DAT_143866bd8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneX:Interface" (the key of the setting at DAT_143866bd8)
void DestroyINISetting_fSafeZoneX_Interface()
{
	DAT_143866bd8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866bd8));
	FUN_141c91ef0(&DAT_143866bd8);
}
}   // namespace f4m_142c012a0

// @f4 0x142c012e0
namespace f4m_142c012e0 {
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
extern void* DAT_143866c38;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneXWide16x10:Interface" (the key of the setting at DAT_143866c38)
void DestroyINISetting_fSafeZoneXWide16x10_Interface()
{
	DAT_143866c38 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866c38));
	FUN_141c91ef0(&DAT_143866c38);
}
}   // namespace f4m_142c012e0

// @f4 0x142c01320
namespace f4m_142c01320 {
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
extern void* DAT_143866c08;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneXWide:Interface" (the key of the setting at DAT_143866c08)
void DestroyINISetting_fSafeZoneXWide_Interface()
{
	DAT_143866c08 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866c08));
	FUN_141c91ef0(&DAT_143866c08);
}
}   // namespace f4m_142c01320

// @f4 0x142c01360
namespace f4m_142c01360 {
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
extern void* DAT_143866bf0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneY:Interface" (the key of the setting at DAT_143866bf0)
void DestroyINISetting_fSafeZoneY_Interface()
{
	DAT_143866bf0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866bf0));
	FUN_141c91ef0(&DAT_143866bf0);
}
}   // namespace f4m_142c01360

// @f4 0x142c013a0
namespace f4m_142c013a0 {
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
extern void* DAT_143866c50;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneYWide16x10:Interface" (the key of the setting at DAT_143866c50)
void DestroyINISetting_fSafeZoneYWide16x10_Interface()
{
	DAT_143866c50 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866c50));
	FUN_141c91ef0(&DAT_143866c50);
}
}   // namespace f4m_142c013a0

// @f4 0x142c013e0
namespace f4m_142c013e0 {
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
extern void* DAT_143866c20;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSafeZoneYWide:Interface" (the key of the setting at DAT_143866c20)
void DestroyINISetting_fSafeZoneYWide_Interface()
{
	DAT_143866c20 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143866c20));
	FUN_141c91ef0(&DAT_143866c20);
}
}   // namespace f4m_142c013e0

// @f4 0x142c01560
namespace f4m_142c01560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c01560()
{
}
}   // namespace f4m_142c01560

// @f4 0x142c01570
namespace f4m_142c01570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577f48;
void FUN_141b41e60(void *object);

void FUN_142c01570() { FUN_141b41e60(&DAT_146577f48); }
}   // namespace f4m_142c01570

// @f4 0x142c01600
namespace f4m_142c01600 {
struct Element_142c01600 {
    char data[0x48];
};
extern Element_142c01600 DAT_146578a30[200];
void FUN_14211c590(Element_142c01600* element);  // destroys one element

// Destroys the 200 elements of the global array at 0x146578a30 at exit, last first.
void FUN_142c01600()
{
    Element_142c01600* element = DAT_146578a30 + 200;
    int count = 199;
    do {
        --element;
        FUN_14211c590(element);
    } while (--count >= 0);
}
}   // namespace f4m_142c01600

// @f4 0x142c016b0
namespace f4m_142c016b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ebb2c8;
extern void* DAT_14657d400;

void FUN_142c016b0()
{
    DAT_14657d400 = &DAT_142ebb2c8;
}
}   // namespace f4m_142c016b0

// @f4 0x142c016c0
namespace f4m_142c016c0 {
namespace Scaleform {

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
};
class Log : public RefCountImplCore
{
public:
    virtual ~Log();
};

}
extern Scaleform::Log* volatile DAT_14657e448;      // the global log
extern Scaleform::Log DAT_14657e450;

inline Scaleform::Log::~Log()
{
    // The global log must not point to a destroyed object.
    if (this == DAT_14657e448)
        DAT_14657e448 = 0;
}

// Exit-time destructor of the default log.
void FUN_142c016c0()
{
    DAT_14657e450.Log::~Log();
}
}   // namespace f4m_142c016c0

// @f4 0x142c01700
namespace f4m_142c01700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* DAT_14386d190;

void FUN_142c01700()
{
    DAT_14386d190 = &DAT_142eca020;
}
}   // namespace f4m_142c01700

// @f4 0x142c01710
namespace f4m_142c01710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* DAT_14386d198;

void FUN_142c01710()
{
    DAT_14386d198 = &DAT_142eca020;
}
}   // namespace f4m_142c01710

// @f4 0x142c01720
namespace f4m_142c01720 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca9d8;
extern void* DAT_14657eb40;

void FUN_142c01720()
{
    DAT_14657eb40 = &DAT_142eca9d8;
}
}   // namespace f4m_142c01720

// @f4 0x142c01730
namespace f4m_142c01730 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca9d8;
extern void* DAT_14657eb50;

void FUN_142c01730()
{
    DAT_14657eb50 = &DAT_142eca9d8;
}
}   // namespace f4m_142c01730

// @f4 0x142c01740
namespace f4m_142c01740 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca9d8;
extern void* DAT_14657eb60;

void FUN_142c01740()
{
    DAT_14657eb60 = &DAT_142eca9d8;
}
}   // namespace f4m_142c01740

// @f4 0x142c01750
namespace f4m_142c01750 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca9d8;
extern void* DAT_14386d1b8;

void FUN_142c01750()
{
    DAT_14386d1b8 = &DAT_142eca9d8;
}
}   // namespace f4m_142c01750

// @f4 0x142c01760
namespace f4m_142c01760 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev
struct Object_142c01760;
struct Object2_142c01760;

struct Object_142c01760
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2_142c01760
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object_142c01760*);
};


extern Object2_142c01760* DAT_146577eb0;
extern void* DAT_146580ba0;

void FUN_142c01760()
{
    Object_142c01760* sub = (Object_142c01760*)(((unsigned __int64)DAT_146580ba0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
        return;
    }
}
}   // namespace f4m_142c01760

// @f4 0x142c01810
namespace f4m_142c01810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* DAT_1438725d8;

void FUN_142c01810()
{
    DAT_1438725d8 = &DAT_142eca020;
}
}   // namespace f4m_142c01810

// @f4 0x142c01820
namespace f4m_142c01820 {
class Object_142c01820 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release();  // slot 2
};
extern Object_142c01820* DAT_146591a20;
extern char DAT_146591a10[];
void FUN_14210ead0(void* object);

// Releases the global object at 0x146591a20 (if any), then runs FUN_14210ead0 on 0x146591a10.
void FUN_142c01820()
{
    if (DAT_146591a20) {
        DAT_146591a20->Release();
    }
    FUN_14210ead0(DAT_146591a10);
}
}   // namespace f4m_142c01820

// @f4 0x142c01850
namespace f4m_142c01850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591ad0;

void FUN_142c01850()
{
    DAT_146591ad0 = &DAT_142ec9510;
}
}   // namespace f4m_142c01850

// @f4 0x142c01860
namespace f4m_142c01860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591a70;

void FUN_142c01860()
{
    DAT_146591a70 = &DAT_142ec9510;
}
}   // namespace f4m_142c01860

// @f4 0x142c01870
namespace f4m_142c01870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591b00;

void FUN_142c01870()
{
    DAT_146591b00 = &DAT_142ec9510;
}
}   // namespace f4m_142c01870

// @f4 0x142c01880
namespace f4m_142c01880 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591af0;

void FUN_142c01880()
{
    DAT_146591af0 = &DAT_142ec9510;
}
}   // namespace f4m_142c01880

// @f4 0x142c01890
namespace f4m_142c01890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591ac0;

void FUN_142c01890()
{
    DAT_146591ac0 = &DAT_142ec9510;
}
}   // namespace f4m_142c01890

// @f4 0x142c018a0
namespace f4m_142c018a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591aa0;

void FUN_142c018a0()
{
    DAT_146591aa0 = &DAT_142ec9510;
}
}   // namespace f4m_142c018a0

// @f4 0x142c018b0
namespace f4m_142c018b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591ab0;

void FUN_142c018b0()
{
    DAT_146591ab0 = &DAT_142ec9510;
}
}   // namespace f4m_142c018b0

// @f4 0x142c018c0
namespace f4m_142c018c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591a80;

void FUN_142c018c0()
{
    DAT_146591a80 = &DAT_142ec9510;
}
}   // namespace f4m_142c018c0

// @f4 0x142c018d0
namespace f4m_142c018d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591a90;

void FUN_142c018d0()
{
    DAT_146591a90 = &DAT_142ec9510;
}
}   // namespace f4m_142c018d0

// @f4 0x142c018e0
namespace f4m_142c018e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591ae0;

void FUN_142c018e0()
{
    DAT_146591ae0 = &DAT_142ec9510;
}
}   // namespace f4m_142c018e0

// @f4 0x142c018f0
namespace f4m_142c018f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ec9510;
extern void* DAT_146591b10;

void FUN_142c018f0()
{
    DAT_146591b10 = &DAT_142ec9510;
}
}   // namespace f4m_142c018f0

// @f4 0x142c01900
namespace f4m_142c01900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb0a8;
extern void* DAT_143872cb8;

void FUN_142c01900()
{
    DAT_143872cb8 = &DAT_142eeb0a8;
}
}   // namespace f4m_142c01900

// @f4 0x142c01910
namespace f4m_142c01910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb0a8;
extern void* DAT_143872cc0;

void FUN_142c01910()
{
    DAT_143872cc0 = &DAT_142eeb0a8;
}
}   // namespace f4m_142c01910

// @f4 0x142c01920
namespace f4m_142c01920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb158;
extern void* DAT_146591b38;

void FUN_142c01920()
{
    DAT_146591b38 = &DAT_142eeb158;
}
}   // namespace f4m_142c01920

// @f4 0x142c01930
namespace f4m_142c01930 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f30;

void FUN_14210ec90(void* instance);

void FUN_142c01930()
{
    if (DAT_143872f30) {
        FUN_14210ec90(DAT_143872f30);
    }
}
}   // namespace f4m_142c01930

// @f4 0x142c01950
namespace f4m_142c01950 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f48;

void FUN_14210ec90(void* instance);

void FUN_142c01950()
{
    if (DAT_143872f48) {
        FUN_14210ec90(DAT_143872f48);
    }
}
}   // namespace f4m_142c01950

// @f4 0x142c01970
namespace f4m_142c01970 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f18;

void FUN_14210ec90(void* instance);

void FUN_142c01970()
{
    if (DAT_143872f18) {
        FUN_14210ec90(DAT_143872f18);
    }
}
}   // namespace f4m_142c01970

// @f4 0x142c01990
namespace f4m_142c01990 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f78;

void FUN_14210ec90(void* instance);

void FUN_142c01990()
{
    if (DAT_143872f78) {
        FUN_14210ec90(DAT_143872f78);
    }
}
}   // namespace f4m_142c01990

// @f4 0x142c019b0
namespace f4m_142c019b0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f60;

void FUN_14210ec90(void* instance);

void FUN_142c019b0()
{
    if (DAT_143872f60) {
        FUN_14210ec90(DAT_143872f60);
    }
}
}   // namespace f4m_142c019b0

// @f4 0x142c019d0
namespace f4m_142c019d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872f90;

void FUN_14210ec90(void* instance);

void FUN_142c019d0()
{
    if (DAT_143872f90) {
        FUN_14210ec90(DAT_143872f90);
    }
}
}   // namespace f4m_142c019d0

// @f4 0x142c019f0
namespace f4m_142c019f0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872fa8;

void FUN_14210ec90(void* instance);

void FUN_142c019f0()
{
    if (DAT_143872fa8) {
        FUN_14210ec90(DAT_143872fa8);
    }
}
}   // namespace f4m_142c019f0

// @f4 0x142c01a10
namespace f4m_142c01a10 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_143872fc0;

void FUN_14210ec90(void* instance);

void FUN_142c01a10()
{
    if (DAT_143872fc0) {
        FUN_14210ec90(DAT_143872fc0);
    }
}
}   // namespace f4m_142c01a10

// @f4 0x142c01a30
namespace f4m_142c01a30 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a0528;

void FUN_14210ec90(void* instance);

void FUN_142c01a30()
{
    if (DAT_1438a0528) {
        FUN_14210ec90(DAT_1438a0528);
    }
}
}   // namespace f4m_142c01a30

// @f4 0x142c01a50
namespace f4m_142c01a50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05e0;

void FUN_142c01a50()
{
    DAT_1438a05e0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01a50

// @f4 0x142c01a60
namespace f4m_142c01a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0628;

void FUN_142c01a60()
{
    DAT_1438a0628 = &DAT_142f008a0;
}
}   // namespace f4m_142c01a60

// @f4 0x142c01a70
namespace f4m_142c01a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0648;

void FUN_142c01a70()
{
    DAT_1438a0648 = &DAT_142f008a0;
}
}   // namespace f4m_142c01a70

// @f4 0x142c01a80
namespace f4m_142c01a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0688;

void FUN_142c01a80()
{
    DAT_1438a0688 = &DAT_142f008a0;
}
}   // namespace f4m_142c01a80

// @f4 0x142c01a90
namespace f4m_142c01a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a06a8;

void FUN_142c01a90()
{
    DAT_1438a06a8 = &DAT_142f008a0;
}
}   // namespace f4m_142c01a90

// @f4 0x142c01aa0
namespace f4m_142c01aa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0668;

void FUN_142c01aa0()
{
    DAT_1438a0668 = &DAT_142f008a0;
}
}   // namespace f4m_142c01aa0

// @f4 0x142c01ab0
namespace f4m_142c01ab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05d0;

void FUN_142c01ab0()
{
    DAT_1438a05d0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01ab0

// @f4 0x142c01ac0
namespace f4m_142c01ac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05b0;

void FUN_142c01ac0()
{
    DAT_1438a05b0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01ac0

// @f4 0x142c01ad0
namespace f4m_142c01ad0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05c0;

void FUN_142c01ad0()
{
    DAT_1438a05c0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01ad0

// @f4 0x142c01ae0
namespace f4m_142c01ae0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05f8;

void FUN_142c01ae0()
{
    DAT_1438a05f8 = &DAT_142f008a0;
}
}   // namespace f4m_142c01ae0

// @f4 0x142c01af0
namespace f4m_142c01af0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a05a0;

void FUN_142c01af0()
{
    DAT_1438a05a0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01af0

// @f4 0x142c01b00
namespace f4m_142c01b00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eeb0a8;
extern void* DAT_1438a05f0;

void FUN_142c01b00()
{
    DAT_1438a05f0 = &DAT_142eeb0a8;
}
}   // namespace f4m_142c01b00

// @f4 0x142c01b10
namespace f4m_142c01b10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0618;

void FUN_142c01b10()
{
    DAT_1438a0618 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b10

// @f4 0x142c01b20
namespace f4m_142c01b20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0608;

void FUN_142c01b20()
{
    DAT_1438a0608 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b20

// @f4 0x142c01b30
namespace f4m_142c01b30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0638;

void FUN_142c01b30()
{
    DAT_1438a0638 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b30

// @f4 0x142c01b40
namespace f4m_142c01b40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0678;

void FUN_142c01b40()
{
    DAT_1438a0678 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b40

// @f4 0x142c01b50
namespace f4m_142c01b50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0698;

void FUN_142c01b50()
{
    DAT_1438a0698 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b50

// @f4 0x142c01b60
namespace f4m_142c01b60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a0658;

void FUN_142c01b60()
{
    DAT_1438a0658 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b60

// @f4 0x142c01b70
namespace f4m_142c01b70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a06d0;

void FUN_142c01b70()
{
    DAT_1438a06d0 = &DAT_142f008a0;
}
}   // namespace f4m_142c01b70

// @f4 0x142c01b80
namespace f4m_142c01b80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142eca020;
extern void* DAT_1438a0710;

void FUN_142c01b80()
{
    DAT_1438a0710 = &DAT_142eca020;
}
}   // namespace f4m_142c01b80

// @f4 0x142c01b90
namespace f4m_142c01b90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DAT_1438a2dd8;

void FUN_142c01b90()
{
    DAT_1438a2dd8 = &DAT_142f1a740;
}
}   // namespace f4m_142c01b90

// @f4 0x142c01ba0
namespace f4m_142c01ba0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DAT_1438a2de0;

void FUN_142c01ba0()
{
    DAT_1438a2de0 = &DAT_142f1a740;
}
}   // namespace f4m_142c01ba0

// @f4 0x142c01bb0
namespace f4m_142c01bb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DAT_1438a2de8;

void FUN_142c01bb0()
{
    DAT_1438a2de8 = &DAT_142f1a740;
}
}   // namespace f4m_142c01bb0

// @f4 0x142c01bc0
namespace f4m_142c01bc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DAT_1438a2df0;

void FUN_142c01bc0()
{
    DAT_1438a2df0 = &DAT_142f1a740;
}
}   // namespace f4m_142c01bc0

// @f4 0x142c01bd0
namespace f4m_142c01bd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* DAT_1438a2df8;

void FUN_142c01bd0()
{
    DAT_1438a2df8 = &DAT_142f1a740;
}
}   // namespace f4m_142c01bd0

// @f4 0x142c01be0
namespace f4m_142c01be0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a2ef0;

void FUN_14210ec90(void* instance);

void FUN_142c01be0()
{
    if (DAT_1438a2ef0) {
        FUN_14210ec90(DAT_1438a2ef0);
    }
}
}   // namespace f4m_142c01be0

// @f4 0x142c01c00
namespace f4m_142c01c00 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* DAT_1438a3030;

void FUN_14210ec90(void* instance);

void FUN_142c01c00()
{
    if (DAT_1438a3030) {
        FUN_14210ec90(DAT_1438a3030);
    }
}
}   // namespace f4m_142c01c00

// @f4 0x142c01c20
namespace f4m_142c01c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a3060;

void FUN_142c01c20()
{
    DAT_1438a3060 = &DAT_142f008a0;
}
}   // namespace f4m_142c01c20

// @f4 0x142c01c30
namespace f4m_142c01c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f008a0;
extern void* DAT_1438a3050;

void FUN_142c01c30()
{
    DAT_1438a3050 = &DAT_142f008a0;
}
}   // namespace f4m_142c01c30

// @f4 0x142c01d40
namespace f4m_142c01d40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c01d40()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c01d40

// @f4 0x142c01d50
namespace f4m_142c01d50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c01d50()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c01d50

// @f4 0x142c01d60
namespace f4m_142c01d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c01d60()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c01d60

// @f4 0x142c01d70
namespace f4m_142c01d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302dcf0;
extern void* DAT_1438a31d0;

void FUN_142c01d70()
{
    DAT_1438a31d0 = &DAT_14302dcf0;
}
}   // namespace f4m_142c01d70

// @f4 0x142c01d80
namespace f4m_142c01d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146593ca0;
void FUN_142487cd0(void *object);

void FUN_142c01d80() { FUN_142487cd0(&DAT_146593ca0); }
}   // namespace f4m_142c01d80

// @f4 0x142c01d90
namespace f4m_142c01d90 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_146593c88;
void FUN_142488180(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142c01d90()
{
    if (DAT_146593c88.heap.data) {
        FUN_142488180(&DAT_146593c88, 0, DAT_146593c88.base.size);
        DAT_146593c88.heap.Deallocate();
        DAT_146593c88.base.size = 0;
    }
    FUN_141b10fc0(&DAT_146593c88.base);
    FUN_141b11250(&DAT_146593c88.heap);
}
}   // namespace f4m_142c01d90

// @f4 0x142c01df0
namespace f4m_142c01df0 {
extern int DAT_1438a31a8;
extern int DAT_1438a31c0;
extern unsigned char DAT_142c91538[];
extern void* DAT_1438a3180;
extern void* DAT_1438a3198;
extern void* DAT_1438a31b0;
void* FUN_140035cb0(void*, int, int);
void* FUN_1404b8000(void*, int, int);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void FUN_142c01df0()
{
    DAT_1438a3180 = DAT_142c91538;
    if (DAT_1438a31b0 != 0)
    {
        FUN_1404b8000(&DAT_1438a31b0, 0, DAT_1438a31c0);
        FUN_141b111f0(&DAT_1438a31b0);
        DAT_1438a31c0 = 0;
    }
    FUN_141b10fc0(&DAT_1438a31c0);
    FUN_141b11250(&DAT_1438a31b0);
    if (DAT_1438a3198 != 0)
    {
        FUN_140035cb0(&DAT_1438a3198, 0, DAT_1438a31a8);
        FUN_141b111f0(&DAT_1438a3198);
        DAT_1438a31a8 = 0;
    }
    FUN_141b10fc0(&DAT_1438a31a8);
    FUN_141b11250(&DAT_1438a3198);
}
}   // namespace f4m_142c01df0

// @f4 0x142c01ed0
namespace f4m_142c01ed0 {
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
extern void* DAT_1438a3310;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at DAT_1438a3310)
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing()
{
	DAT_1438a3310 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a3310));
	FUN_141c91ef0(&DAT_1438a3310);
}
}   // namespace f4m_142c01ed0

// @f4 0x142c01f10
namespace f4m_142c01f10 {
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
extern void* DAT_1438a3358;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fLedgeJumpHeightBuffer:Pathfinding" (the key of the setting at DAT_1438a3358)
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding()
{
	DAT_1438a3358 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a3358));
	FUN_141c91ef0(&DAT_1438a3358);
}
}   // namespace f4m_142c01f10

// @f4 0x142c01f50
namespace f4m_142c01f50 {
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
extern void* DAT_1438a3328;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPseudoSweptSegmentMinObstacleWidth:BSPathing" (the key of the setting at DAT_1438a3328)
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing()
{
	DAT_1438a3328 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a3328));
	FUN_141c91ef0(&DAT_1438a3328);
}
}   // namespace f4m_142c01f50

// @f4 0x142c01f90
namespace f4m_142c01f90 {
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
extern void* DAT_1438a3340;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fStaticPathTangentSmoothingFactor:Pathfinding" (the key of the setting at DAT_1438a3340)
void DestroyINISetting_fStaticPathTangentSmoothingFactor_Pathfinding()
{
	DAT_1438a3340 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a3340));
	FUN_141c91ef0(&DAT_1438a3340);
}
}   // namespace f4m_142c01f90
