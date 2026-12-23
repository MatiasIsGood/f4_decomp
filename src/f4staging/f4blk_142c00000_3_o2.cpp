// src/f4staging/f4blk_142c00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142c03030
namespace f4m_142c03030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594998;
void FUN_141b41e60(void *object);

void FUN_142c03030() { FUN_141b41e60(&DAT_146594998); }
}   // namespace f4m_142c03030

// @f4 0x142c03040
namespace f4m_142c03040 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1465949d8;

void FUN_142c03040()
{
    DAT_1465949d8 = &DAT_142c69048;
}
}   // namespace f4m_142c03040

// @f4 0x142c03050
namespace f4m_142c03050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1465949e8;

void FUN_142c03050()
{
    DAT_1465949e8 = &DAT_142c69048;
}
}   // namespace f4m_142c03050

// @f4 0x142c03060
namespace f4m_142c03060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_1465949f0;

void FUN_142c03060()
{
    DAT_1465949f0 = &DAT_142c69048;
}
}   // namespace f4m_142c03060

// @f4 0x142c03070
namespace f4m_142c03070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949a8;
void FUN_141b41e60(void *object);

void FUN_142c03070() { FUN_141b41e60(&DAT_1465949a8); }
}   // namespace f4m_142c03070

// @f4 0x142c03080
namespace f4m_142c03080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949b8;
void FUN_141b41e60(void *object);

void FUN_142c03080() { FUN_141b41e60(&DAT_1465949b8); }
}   // namespace f4m_142c03080

// @f4 0x142c03090
namespace f4m_142c03090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465949c8;
void FUN_141b41e60(void *object);

void FUN_142c03090() { FUN_141b41e60(&DAT_1465949c8); }
}   // namespace f4m_142c03090

// @f4 0x142c030a0
namespace f4m_142c030a0 {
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
extern void* DAT_1438a7b08;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iMaxAvoidBoxCheckPerFrame:Pathfinding" (the key of the setting at DAT_1438a7b08)
void DestroyINISetting_iMaxAvoidBoxCheckPerFrame_Pathfinding()
{
	DAT_1438a7b08 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a7b08));
	FUN_141c91ef0(&DAT_1438a7b08);
}
}   // namespace f4m_142c030a0

// @f4 0x142c030e0
namespace f4m_142c030e0 {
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
extern void* DAT_1438a7b20;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iMaxObstacleBuildPerFrame:Pathfinding" (the key of the setting at DAT_1438a7b20)
void DestroyINISetting_iMaxObstacleBuildPerFrame_Pathfinding()
{
	DAT_1438a7b20 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a7b20));
	FUN_141c91ef0(&DAT_1438a7b20);
}
}   // namespace f4m_142c030e0

// @f4 0x142c03160
namespace f4m_142c03160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a60;

void FUN_142c03160()
{
    DAT_146594a60 = &DAT_142d484d8;
}
}   // namespace f4m_142c03160

// @f4 0x142c03170
namespace f4m_142c03170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a70;

void FUN_142c03170()
{
    DAT_146594a70 = &DAT_142d484d8;
}
}   // namespace f4m_142c03170

// @f4 0x142c03180
namespace f4m_142c03180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a80;

void FUN_142c03180()
{
    DAT_146594a80 = &DAT_142d484d8;
}
}   // namespace f4m_142c03180

// @f4 0x142c03190
namespace f4m_142c03190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a90;

void FUN_142c03190()
{
    DAT_146594a90 = &DAT_142d484d8;
}
}   // namespace f4m_142c03190

// @f4 0x142c031e0
namespace f4m_142c031e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ab0;

void FUN_142c031e0()
{
    DAT_146594ab0 = &DAT_142d484d8;
}
}   // namespace f4m_142c031e0

// @f4 0x142c031f0
namespace f4m_142c031f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ac0;

void FUN_142c031f0()
{
    DAT_146594ac0 = &DAT_142d484d8;
}
}   // namespace f4m_142c031f0

// @f4 0x142c03200
namespace f4m_142c03200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ae8;

void FUN_142c03200()
{
    DAT_146594ae8 = &DAT_142d484d8;
}
}   // namespace f4m_142c03200

// @f4 0x142c03210
namespace f4m_142c03210 {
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
extern void* DAT_1438a8d98;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDropDownLedgeMaxXYJumpDistance:Pathfinding" (the key of the setting at DAT_1438a8d98)
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding()
{
	DAT_1438a8d98 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438a8d98));
	FUN_141c91ef0(&DAT_1438a8d98);
}
}   // namespace f4m_142c03210

// @f4 0x142c03250
namespace f4m_142c03250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b20;
void FUN_141b41e60(void *object);

void FUN_142c03250() { FUN_141b41e60(&DAT_146594b20); }
}   // namespace f4m_142c03250

// @f4 0x142c03260
namespace f4m_142c03260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b18;
void FUN_141b41e60(void *object);

void FUN_142c03260() { FUN_141b41e60(&DAT_146594b18); }
}   // namespace f4m_142c03260

// @f4 0x142c03270
namespace f4m_142c03270 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594b10;

void FUN_142c03270()
{
    DAT_146594b10 = &DAT_14302ed88;
}
}   // namespace f4m_142c03270

// @f4 0x142c03280
namespace f4m_142c03280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b28;
void FUN_141b41e60(void *object);

void FUN_142c03280() { FUN_141b41e60(&DAT_146594b28); }
}   // namespace f4m_142c03280

// @f4 0x142c03290
namespace f4m_142c03290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c03290()
{
}
}   // namespace f4m_142c03290

// @f4 0x142c032a0
namespace f4m_142c032a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c032a0()
{
}
}   // namespace f4m_142c032a0

// @f4 0x142c032b0
namespace f4m_142c032b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c032b0()
{
}
}   // namespace f4m_142c032b0

// @f4 0x142c032c0
namespace f4m_142c032c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594b48;
void FUN_14253a950(void *object);

void FUN_142c032c0() { FUN_14253a950(&DAT_146594b48); }
}   // namespace f4m_142c032c0

// @f4 0x142c032d0
namespace f4m_142c032d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594c50;
void FUN_141b41e60(void *object);

void FUN_142c032d0() { FUN_141b41e60(&DAT_146594c50); }
}   // namespace f4m_142c032d0

// @f4 0x142c032e0
namespace f4m_142c032e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594c48;
void FUN_141b41e60(void *object);

void FUN_142c032e0() { FUN_141b41e60(&DAT_146594c48); }
}   // namespace f4m_142c032e0

// @f4 0x142c032f0
namespace f4m_142c032f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594c58;

void FUN_142c032f0()
{
    DAT_146594c58 = &DAT_14302ed88;
}
}   // namespace f4m_142c032f0

// @f4 0x142c03400
namespace f4m_142c03400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_1430338f8;
extern void* DAT_146594c78;

void FUN_142c03400()
{
    DAT_146594c78 = &DAT_1430338f8;
}
}   // namespace f4m_142c03400

// @f4 0x142c03410
namespace f4m_142c03410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594c68;
void FUN_141b41e60(void *object);

void FUN_142c03410() { FUN_141b41e60(&DAT_146594c68); }
}   // namespace f4m_142c03410

// @f4 0x142c03420
namespace f4m_142c03420 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ca0;

void FUN_142c03420()
{
    DAT_146594ca0 = &DAT_142c69048;
}
}   // namespace f4m_142c03420

// @f4 0x142c03430
namespace f4m_142c03430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594ca8;
void FUN_141b41e60(void *object);

void FUN_142c03430() { FUN_141b41e60(&DAT_146594ca8); }
}   // namespace f4m_142c03430

// @f4 0x142c03440
namespace f4m_142c03440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594cd0;
void FUN_141b41e60(void *object);

void FUN_142c03440() { FUN_141b41e60(&DAT_146594cd0); }
}   // namespace f4m_142c03440

// @f4 0x142c03450
namespace f4m_142c03450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594cd8;

void FUN_142c03450()
{
    DAT_146594cd8 = &DAT_142c69048;
}
}   // namespace f4m_142c03450

// @f4 0x142c03620
namespace f4m_142c03620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594ce8;
void FUN_141b41e60(void *object);

void FUN_142c03620() { FUN_141b41e60(&DAT_146594ce8); }
}   // namespace f4m_142c03620

// @f4 0x142c03630
namespace f4m_142c03630 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d10;

void FUN_142c03630()
{
    DAT_146594d10 = &DAT_142c69048;
}
}   // namespace f4m_142c03630

// @f4 0x142c03640
namespace f4m_142c03640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594d18;
void FUN_141b41e60(void *object);

void FUN_142c03640() { FUN_141b41e60(&DAT_146594d18); }
}   // namespace f4m_142c03640

// @f4 0x142c03650
namespace f4m_142c03650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594d48;
void FUN_141b41e60(void *object);

void FUN_142c03650() { FUN_141b41e60(&DAT_146594d48); }
}   // namespace f4m_142c03650

// @f4 0x142c03660
namespace f4m_142c03660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594d50;
void FUN_141b41e60(void *object);

void FUN_142c03660() { FUN_141b41e60(&DAT_146594d50); }
}   // namespace f4m_142c03660

// @f4 0x142c03670
namespace f4m_142c03670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d40;

void FUN_142c03670()
{
    DAT_146594d40 = &DAT_142c69048;
}
}   // namespace f4m_142c03670

// @f4 0x142c03680
namespace f4m_142c03680 {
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
extern void* DAT_1438aa328;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseActorAvoidance:Pathfinding" (the key of the setting at DAT_1438aa328)
void DestroyINISetting_bUseActorAvoidance_Pathfinding()
{
	DAT_1438aa328 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa328));
	FUN_141c91ef0(&DAT_1438aa328);
}
}   // namespace f4m_142c03680

// @f4 0x142c03700
namespace f4m_142c03700 {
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
extern void* DAT_1438aa400;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAvoidNodeRadiusAdd:Pathfinding" (the key of the setting at DAT_1438aa400)
void DestroyINISetting_fAvoidNodeRadiusAdd_Pathfinding()
{
	DAT_1438aa400 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa400));
	FUN_141c91ef0(&DAT_1438aa400);
}
}   // namespace f4m_142c03700

// @f4 0x142c03740
namespace f4m_142c03740 {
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
extern void* DAT_1438aa3b8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAvoidanceTimeDelta:Pathfinding" (the key of the setting at DAT_1438aa3b8)
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding()
{
	DAT_1438aa3b8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3b8));
	FUN_141c91ef0(&DAT_1438aa3b8);
}
}   // namespace f4m_142c03740

// @f4 0x142c03780
namespace f4m_142c03780 {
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
extern void* DAT_1438aa3a0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxAvoidanceRadius:Pathfinding" (the key of the setting at DAT_1438aa3a0)
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding()
{
	DAT_1438aa3a0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3a0));
	FUN_141c91ef0(&DAT_1438aa3a0);
}
}   // namespace f4m_142c03780

// @f4 0x142c037c0
namespace f4m_142c037c0 {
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
extern void* DAT_1438aa358;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

void FUN_142c037c0()
{
	DAT_1438aa358 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa358));
	FUN_141c91ef0(&DAT_1438aa358);
}
}   // namespace f4m_142c037c0

// @f4 0x142c03800
namespace f4m_142c03800 {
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
extern void* DAT_1438aa3e8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at DAT_1438aa3e8)
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	DAT_1438aa3e8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3e8));
	FUN_141c91ef0(&DAT_1438aa3e8);
}
}   // namespace f4m_142c03800

// @f4 0x142c03840
namespace f4m_142c03840 {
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
extern void* DAT_1438aa370;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxTimeSizeAvoidNode:Pathfinding" (the key of the setting at DAT_1438aa370)
void DestroyINISetting_fMaxTimeSizeAvoidNode_Pathfinding()
{
	DAT_1438aa370 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa370));
	FUN_141c91ef0(&DAT_1438aa370);
}
}   // namespace f4m_142c03840

// @f4 0x142c03880
namespace f4m_142c03880 {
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
extern void* DAT_1438aa388;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMinAvoidanceRadius:Pathfinding" (the key of the setting at DAT_1438aa388)
void DestroyINISetting_fMinAvoidanceRadius_Pathfinding()
{
	DAT_1438aa388 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa388));
	FUN_141c91ef0(&DAT_1438aa388);
}
}   // namespace f4m_142c03880

// @f4 0x142c038c0
namespace f4m_142c038c0 {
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
extern void* DAT_1438aa340;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

void FUN_142c038c0()
{
	DAT_1438aa340 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa340));
	FUN_141c91ef0(&DAT_1438aa340);
}
}   // namespace f4m_142c038c0

// @f4 0x142c03900
namespace f4m_142c03900 {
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
extern void* DAT_1438aa3d0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at DAT_1438aa3d0)
void DestroyINISetting_iMaxActorsToAvoid_Pathfinding()
{
	DAT_1438aa3d0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438aa3d0));
	FUN_141c91ef0(&DAT_1438aa3d0);
}
}   // namespace f4m_142c03900

// @f4 0x142c03940
namespace f4m_142c03940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594d78;

void FUN_142c03940()
{
    DAT_146594d78 = &DAT_142c69048;
}
}   // namespace f4m_142c03940

// @f4 0x142c039d0
namespace f4m_142c039d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594d88;
void FUN_141b41e60(void *object);

void FUN_142c039d0() { FUN_141b41e60(&DAT_146594d88); }
}   // namespace f4m_142c039d0

// @f4 0x142c039e0
namespace f4m_142c039e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594db0;

void FUN_142c039e0()
{
    DAT_146594db0 = &DAT_142c69048;
}
}   // namespace f4m_142c039e0

// @f4 0x142c039f0
namespace f4m_142c039f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594db8;
void FUN_141b41e60(void *object);

void FUN_142c039f0() { FUN_141b41e60(&DAT_146594db8); }
}   // namespace f4m_142c039f0

// @f4 0x142c03a00
namespace f4m_142c03a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594de0;

void FUN_142c03a00()
{
    DAT_146594de0 = &DAT_142c69048;
}
}   // namespace f4m_142c03a00

// @f4 0x142c03a10
namespace f4m_142c03a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594de8;
void FUN_141b41e60(void *object);

void FUN_142c03a10() { FUN_141b41e60(&DAT_146594de8); }
}   // namespace f4m_142c03a10

// @f4 0x142c03a20
namespace f4m_142c03a20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e10;

void FUN_142c03a20()
{
    DAT_146594e10 = &DAT_142c69048;
}
}   // namespace f4m_142c03a20

// @f4 0x142c03a30
namespace f4m_142c03a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594e18;
void FUN_141b41e60(void *object);

void FUN_142c03a30() { FUN_141b41e60(&DAT_146594e18); }
}   // namespace f4m_142c03a30

// @f4 0x142c03a40
namespace f4m_142c03a40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e28;

void FUN_142c03a40()
{
    DAT_146594e28 = &DAT_142c69048;
}
}   // namespace f4m_142c03a40

// @f4 0x142c03a50
namespace f4m_142c03a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594e30;
void FUN_141b41e60(void *object);

void FUN_142c03a50() { FUN_141b41e60(&DAT_146594e30); }
}   // namespace f4m_142c03a50

// @f4 0x142c03a60
namespace f4m_142c03a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e58;

void FUN_142c03a60()
{
    DAT_146594e58 = &DAT_142c69048;
}
}   // namespace f4m_142c03a60

// @f4 0x142c03a70
namespace f4m_142c03a70 {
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
extern void* DAT_1438ab420;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fNavmeshBoundsActorRadiusMultiplier:Pathfinding" (the key of the setting at DAT_1438ab420)
void DestroyINISetting_fNavmeshBoundsActorRadiusMultiplier_Pathfinding()
{
	DAT_1438ab420 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ab420));
	FUN_141c91ef0(&DAT_1438ab420);
}
}   // namespace f4m_142c03a70

// @f4 0x142c03af0
namespace f4m_142c03af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594e60;
void FUN_141b41e60(void *object);

void FUN_142c03af0() { FUN_141b41e60(&DAT_146594e60); }
}   // namespace f4m_142c03af0

// @f4 0x142c03b00
namespace f4m_142c03b00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594e98;

void FUN_142c03b00()
{
    DAT_146594e98 = &DAT_142c69048;
}
}   // namespace f4m_142c03b00

// @f4 0x142c03c10
namespace f4m_142c03c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594ea0;
void FUN_141b41e60(void *object);

void FUN_142c03c10() { FUN_141b41e60(&DAT_146594ea0); }
}   // namespace f4m_142c03c10

// @f4 0x142c03c20
namespace f4m_142c03c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ec8;

void FUN_142c03c20()
{
    DAT_146594ec8 = &DAT_142c69048;
}
}   // namespace f4m_142c03c20

// @f4 0x142c03c30
namespace f4m_142c03c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594ed0;
void FUN_141b41e60(void *object);

void FUN_142c03c30() { FUN_141b41e60(&DAT_146594ed0); }
}   // namespace f4m_142c03c30

// @f4 0x142c03c40
namespace f4m_142c03c40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594ef8;

void FUN_142c03c40()
{
    DAT_146594ef8 = &DAT_142c69048;
}
}   // namespace f4m_142c03c40

// @f4 0x142c03c50
namespace f4m_142c03c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594f00;
void FUN_141b41e60(void *object);

void FUN_142c03c50() { FUN_141b41e60(&DAT_146594f00); }
}   // namespace f4m_142c03c50

// @f4 0x142c03c60
namespace f4m_142c03c60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f28;

void FUN_142c03c60()
{
    DAT_146594f28 = &DAT_142c69048;
}
}   // namespace f4m_142c03c60

// @f4 0x142c03c70
namespace f4m_142c03c70 {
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
extern void* DAT_1438ac070;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at DAT_1438ac070)
void DestroyINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
	DAT_1438ac070 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac070));
	FUN_141c91ef0(&DAT_1438ac070);
}
}   // namespace f4m_142c03c70

// @f4 0x142c03cb0
namespace f4m_142c03cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594f30;
void FUN_141b41e60(void *object);

void FUN_142c03cb0() { FUN_141b41e60(&DAT_146594f30); }
}   // namespace f4m_142c03cb0

// @f4 0x142c03cc0
namespace f4m_142c03cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f58;

void FUN_142c03cc0()
{
    DAT_146594f58 = &DAT_142c69048;
}
}   // namespace f4m_142c03cc0

// @f4 0x142c03cd0
namespace f4m_142c03cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594f60;
void FUN_141b41e60(void *object);

void FUN_142c03cd0() { FUN_141b41e60(&DAT_146594f60); }
}   // namespace f4m_142c03cd0

// @f4 0x142c03ce0
namespace f4m_142c03ce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f88;

void FUN_142c03ce0()
{
    DAT_146594f88 = &DAT_142c69048;
}
}   // namespace f4m_142c03ce0

// @f4 0x142c03cf0
namespace f4m_142c03cf0 {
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
extern void* DAT_1438ac658;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAttemptMovementTransitionAnimations:Pathfinding" (the key of the setting at DAT_1438ac658)
void DestroyINISetting_bAttemptMovementTransitionAnimations_Pathfinding()
{
	DAT_1438ac658 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac658));
	FUN_141c91ef0(&DAT_1438ac658);
}
}   // namespace f4m_142c03cf0

// @f4 0x142c03d30
namespace f4m_142c03d30 {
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
extern void* DAT_1438ac640;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at DAT_1438ac640)
void DestroyINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
	DAT_1438ac640 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac640));
	FUN_141c91ef0(&DAT_1438ac640);
}
}   // namespace f4m_142c03d30

// @f4 0x142c03d70
namespace f4m_142c03d70 {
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
extern void* DAT_1438ac628;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bTweenToFullRotationSpeed:Pathfinding" (the key of the setting at DAT_1438ac628)
void DestroyINISetting_bTweenToFullRotationSpeed_Pathfinding()
{
	DAT_1438ac628 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac628));
	FUN_141c91ef0(&DAT_1438ac628);
}
}   // namespace f4m_142c03d70

// @f4 0x142c03db0
namespace f4m_142c03db0 {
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
extern void* DAT_1438ac5e0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxAngleDeltaToTurnInPlace:Pathfinding" (the key of the setting at DAT_1438ac5e0)
void DestroyINISetting_fMaxAngleDeltaToTurnInPlace_Pathfinding()
{
	DAT_1438ac5e0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac5e0));
	FUN_141c91ef0(&DAT_1438ac5e0);
}
}   // namespace f4m_142c03db0

// @f4 0x142c03df0
namespace f4m_142c03df0 {
// Dynamic atexit destructor for the INISettingCollection setting
// fMaxAngleToConsiderFacingAndDirectionAlignedS. // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[]; // SettingT vftable
extern unsigned __int64 DAT_1438ac5f8;      // setting object (vftable slot)
extern unsigned __int64 DAT_145edb528;      // pointer to the settings collection

extern void FUN_140024120();                       // InitCollection
extern void FUN_141c91ef0(unsigned __int64* setting); // Setting::~Setting

struct SettingsCollectionVtable {
    void* reserved0;
    void* reserved8;
    void (*Remove)(void* collection, unsigned __int64* setting);
};

struct SettingsCollection {
    SettingsCollectionVtable* vftable;
};

void FUN_142c03df0()
{
    DAT_1438ac5f8 = reinterpret_cast<unsigned __int64>(&DAT_142c4a930);
    FUN_140024120();
    SettingsCollection* collection = reinterpret_cast<SettingsCollection*>(DAT_145edb528);
    collection->vftable->Remove(collection, &DAT_1438ac5f8);
    FUN_141c91ef0(&DAT_1438ac5f8);
}
}   // namespace f4m_142c03df0

// @f4 0x142c03e30
namespace f4m_142c03e30 {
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
extern void* DAT_1438ac610;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxAngleToCrossBlend:Pathfinding" (the key of the setting at DAT_1438ac610)
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding()
{
	DAT_1438ac610 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ac610));
	FUN_141c91ef0(&DAT_1438ac610);
}
}   // namespace f4m_142c03e30

// @f4 0x142c03e70
namespace f4m_142c03e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146594f98;
void FUN_141b41e60(void *object);

void FUN_142c03e70() { FUN_141b41e60(&DAT_146594f98); }
}   // namespace f4m_142c03e70

// @f4 0x142c03e80
namespace f4m_142c03e80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fc0;

void FUN_142c03e80()
{
    DAT_146594fc0 = &DAT_142d484d8;
}
}   // namespace f4m_142c03e80

// @f4 0x142c03e90
namespace f4m_142c03e90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fc8;

void FUN_142c03e90()
{
    DAT_146594fc8 = &DAT_142d484d8;
}
}   // namespace f4m_142c03e90

// @f4 0x142c03ea0
namespace f4m_142c03ea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fd0;

void FUN_142c03ea0()
{
    DAT_146594fd0 = &DAT_142d484d8;
}
}   // namespace f4m_142c03ea0

// @f4 0x142c03eb0
namespace f4m_142c03eb0 {
struct RefObject_142c03eb0
{
    virtual ~RefObject_142c03eb0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142c03eb0* DAT_146594ff8;

void FUN_142c03eb0()
{
    RefObject_142c03eb0* object = DAT_146594ff8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142c03eb0

// @f4 0x142c03ed0
namespace f4m_142c03ed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c03ed0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c03ed0

// @f4 0x142c03ee0
namespace f4m_142c03ee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c03ee0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c03ee0

// @f4 0x142c03ef0
namespace f4m_142c03ef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c03ef0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c03ef0

// @f4 0x142c03f00
namespace f4m_142c03f00 {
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
extern void* DAT_1438ad190;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxDistanceFromNavmeshMult:Pathfinding" (the key of the setting at DAT_1438ad190)
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding()
{
	DAT_1438ad190 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad190));
	FUN_141c91ef0(&DAT_1438ad190);
}
}   // namespace f4m_142c03f00

// @f4 0x142c03f40
namespace f4m_142c03f40 {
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
extern void* DAT_1438ad1a8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSmoothingStepHeight:Pathfinding" (the key of the setting at DAT_1438ad1a8)
void DestroyINISetting_fSmoothingStepHeight_Pathfinding()
{
	DAT_1438ad1a8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad1a8));
	FUN_141c91ef0(&DAT_1438ad1a8);
}
}   // namespace f4m_142c03f40
