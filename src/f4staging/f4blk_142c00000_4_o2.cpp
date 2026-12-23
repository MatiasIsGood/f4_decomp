// src/f4staging/f4blk_142c00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c04000
namespace f4m_142c04000 {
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
extern void* DAT_1438ad440;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDefaultPreferredFactor:Pathfinding" (the key of the setting at DAT_1438ad440)
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding()
{
	DAT_1438ad440 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad440));
	FUN_141c91ef0(&DAT_1438ad440);
}
}   // namespace f4m_142c04000

// @f4 0x142c04080
namespace f4m_142c04080 {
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
extern void* DAT_1438ad428;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at DAT_1438ad428)
void DestroyINISetting_iDefaultRetryCount_Pathfinding()
{
	DAT_1438ad428 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad428));
	FUN_141c91ef0(&DAT_1438ad428);
}
}   // namespace f4m_142c04080

// @f4 0x142c040c0
namespace f4m_142c040c0 {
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
extern void* DAT_1438ad678;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at DAT_1438ad678)
void DestroyINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
	DAT_1438ad678 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad678));
	FUN_141c91ef0(&DAT_1438ad678);
}
}   // namespace f4m_142c040c0

// @f4 0x142c04100
namespace f4m_142c04100 {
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
extern void* DAT_1438ad660;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDistFromPathForFollowingRadiusMult:Pathfinding" (the key of the setting at DAT_1438ad660)
void DestroyINISetting_fDistFromPathForFollowingRadiusMult_Pathfinding()
{
	DAT_1438ad660 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438ad660));
	FUN_141c91ef0(&DAT_1438ad660);
}
}   // namespace f4m_142c04100

// @f4 0x142c04140
namespace f4m_142c04140 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04140()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04140

// @f4 0x142c04150
namespace f4m_142c04150 {
// src: placeholder name FUN_142c04150 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04150)

extern SettingT<INISettingCollection> DAT_1438ad928;

void FUN_142c04150()
{
    DAT_1438ad928.~SettingT();
}
}   // namespace f4m_142c04150

// @f4 0x142c041a0
namespace f4m_142c041a0 {
extern SettingT<INISettingCollection> DAT_1438ad940;

// Atexit destructor of the INI setting sBNetEnvironment (BSBethesdaPlatform.cpp).
// src: PC_PDB_2019 0x142c041a0
void FUN_142c041a0()
{
    DAT_1438ad940.~SettingT();
}
}   // namespace f4m_142c041a0

// @f4 0x142c04200
namespace f4m_142c04200 {
// src: placeholder name FUN_142c04200 (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04200)

extern SettingT<INISettingCollection> DAT_1438add88;

void FUN_142c04200()
{
    DAT_1438add88.~SettingT();
}
}   // namespace f4m_142c04200

// @f4 0x142c04250
namespace f4m_142c04250 {
extern SettingT<INISettingCollection> DAT_1438add70;

// Atexit destructor of the INI setting uiDownloadBufferSize (BSModsManager.cpp).
// src: PC_PDB_2019 0x142c04250
void FUN_142c04250()
{
    DAT_1438add70.~SettingT();
}
}   // namespace f4m_142c04250

// @f4 0x142c042a0
namespace f4m_142c042a0 {
// `dynamic atexit destructor for 'uiUploadBufferSize'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c042a0
// The object (key "uiUploadBufferSize:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438add58;

void FUN_142c042a0()
{
    DAT_1438add58.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c042a0

// @f4 0x142c043c0
namespace f4m_142c043c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465969a8;
void FUN_1425a6310(void *object);

void FUN_142c043c0() { FUN_1425a6310(&DAT_1465969a8); }
}   // namespace f4m_142c043c0

// @f4 0x142c043d0
namespace f4m_142c043d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14659ae28;
void FUN_1425a63a0(void *object);

void FUN_142c043d0() { FUN_1425a63a0(&DAT_14659ae28); }
}   // namespace f4m_142c043d0

// @f4 0x142c043e0
namespace f4m_142c043e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14659f2a8;
void FUN_1425a63a0(void *object);

void FUN_142c043e0() { FUN_1425a63a0(&DAT_14659f2a8); }
}   // namespace f4m_142c043e0

// @f4 0x142c043f0
namespace f4m_142c043f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c043f0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c043f0

// @f4 0x142c04400
namespace f4m_142c04400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04400()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04400

// @f4 0x142c04410
namespace f4m_142c04410 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04410()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04410

// @f4 0x142c04420
namespace f4m_142c04420 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04420()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04420

// @f4 0x142c04430
namespace f4m_142c04430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04430()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04430

// @f4 0x142c04440
namespace f4m_142c04440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04440()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04440

// @f4 0x142c04450
namespace f4m_142c04450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04450()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04450

// @f4 0x142c04460
namespace f4m_142c04460 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04460()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04460

// @f4 0x142c04470
namespace f4m_142c04470 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04470()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04470

// @f4 0x142c04480
namespace f4m_142c04480 {
struct StaticHandle
{
    void* object;
};

void FUN_1425aba80(StaticHandle* handle);

extern StaticHandle DAT_1465a22f0;

// Releases the static handle at exit and clears its pointer.
void FUN_142c04480()
{
    FUN_1425aba80(&DAT_1465a22f0);
    DAT_1465a22f0.object = NULL;
}
}   // namespace f4m_142c04480

// @f4 0x142c04560
namespace f4m_142c04560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04560()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04560

// @f4 0x142c04570
namespace f4m_142c04570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04570()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04570

// @f4 0x142c04580
namespace f4m_142c04580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04580()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04580

// @f4 0x142c04590
namespace f4m_142c04590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04590()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04590

// @f4 0x142c045a0
namespace f4m_142c045a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c045a0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c045a0

// @f4 0x142c045b0
namespace f4m_142c045b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c045b0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c045b0

// @f4 0x142c045c0
namespace f4m_142c045c0 {
extern void* DAT_1465a31f0;
extern void* DAT_1465a31f8;

void FUN_142c045c0()
{
    if (DAT_1465a31f8 != 0)
    {
        ((void* (*)(void*))DAT_1465a31f8)(DAT_1465a31f0);
    }
    DAT_1465a31f0 = 0;
}
}   // namespace f4m_142c045c0

// @f4 0x142c045f0
namespace f4m_142c045f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c045f0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c045f0

// @f4 0x142c04600
namespace f4m_142c04600 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_1438b0b88;

void FUN_142c04600()
{
    DAT_1438b0b88.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c04600

// @f4 0x142c04650
namespace f4m_142c04650 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_1438b0ba0;

void FUN_142c04650()
{
    DAT_1438b0ba0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c04650

// @f4 0x142c046a0
namespace f4m_142c046a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bb8;

void FUN_142c046a0()
{
    DAT_1438b0bb8.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c046a0

// @f4 0x142c046f0
namespace f4m_142c046f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> DAT_1438b0bd0;

void FUN_142c046f0()
{
    DAT_1438b0bd0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c046f0

// @f4 0x142c04750
namespace f4m_142c04750 {
// `dynamic atexit destructor for 'iBethesdaEntitlementsProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04750
// The object (key "iBethesdaEntitlementsProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0d70;

void FUN_142c04750()
{
    DAT_1438b0d70.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04750

// @f4 0x142c047a0
namespace f4m_142c047a0 {
// `dynamic atexit destructor for 'iBethesdaLoggingProductId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c047a0
// The object (key "iBethesdaLoggingProductId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0db8;

void FUN_142c047a0()
{
    DAT_1438b0db8.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c047a0

// @f4 0x142c047f0
namespace f4m_142c047f0 {
extern SettingT<INISettingCollection> DAT_1438b0d88;

void FUN_142c047f0()
{
    DAT_1438b0d88.~SettingT();
}
}   // namespace f4m_142c047f0

// @f4 0x142c04840
namespace f4m_142c04840 {
extern SettingT<INISettingCollection> DAT_1438b0e00;

// src: PC_PDB_2019 0x142c04840
void FUN_142c04840() {
    DAT_1438b0e00.SettingT<INISettingCollection>::~SettingT();
}
}   // namespace f4m_142c04840

// @f4 0x142c04890
namespace f4m_142c04890 {
// `dynamic atexit destructor for 'iEnableLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04890
// The object (key "iEnableLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0dd0;

void FUN_142c04890()
{
    DAT_1438b0dd0.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04890

// @f4 0x142c048e0
namespace f4m_142c048e0 {
// `dynamic atexit destructor for 'iIsLiveEventLogging'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c048e0
// The object (key "iIsLiveEventLogging:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0e18;

void FUN_142c048e0()
{
    DAT_1438b0e18.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c048e0

// @f4 0x142c04930
namespace f4m_142c04930 {
extern SettingT<INISettingCollection> DAT_1438b0de8;

// Atexit destructor of the INI setting iMinHttpResonseStatusToLog (BSBNetEnvironment.cpp).
// src: PC_PDB_2019 0x142c04930
void FUN_142c04930()
{
    DAT_1438b0de8.~SettingT();
}
}   // namespace f4m_142c04930

// @f4 0x142c04980
namespace f4m_142c04980 {
// `dynamic atexit destructor for 'sAccountsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04980
// The object (key "sAccountsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0e30;

void FUN_142c04980()
{
    DAT_1438b0e30.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04980

// @f4 0x142c049d0
namespace f4m_142c049d0 {
// `dynamic atexit destructor for 'sBethesdaBeamKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c049d0
// The object (key "sBethesdaBeamKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0d40;

void FUN_142c049d0()
{
    DAT_1438b0d40.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c049d0

// @f4 0x142c04a20
namespace f4m_142c04a20 {
// `dynamic atexit destructor for 'sBethesdaLoggingKey'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a20
// The object (key "sBethesdaLoggingKey:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0da0;

void FUN_142c04a20()
{
    DAT_1438b0da0.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04a20

// @f4 0x142c04a70
namespace f4m_142c04a70 {
// `dynamic atexit destructor for 'sBethesdaOAuthId'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04a70
// The object (key "sBethesdaOAuthId:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0d58;

void FUN_142c04a70()
{
    DAT_1438b0d58.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04a70

// @f4 0x142c04ac0
namespace f4m_142c04ac0 {
// `dynamic atexit destructor for 'sModsURL'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ac0
// The object (key "sModsURL:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b0e48;

void FUN_142c04ac0()
{
    DAT_1438b0e48.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04ac0

// @f4 0x142c04b20
namespace f4m_142c04b20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04b20()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04b20

// @f4 0x142c04b30
namespace f4m_142c04b30 {
extern SettingT<INISettingCollection> DAT_1438b28b0;

// Atexit destructor of the INI setting bEnableLocalLogging (BSBNetLogger.cpp).
// src: PC_PDB_2019 0x142c04b30
void FUN_142c04b30()
{
    DAT_1438b28b0.~SettingT();
}
}   // namespace f4m_142c04b30

// @f4 0x142c04b80
namespace f4m_142c04b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465a3390;
void FUN_141cf38f0(void *object);

void FUN_142c04b80() { FUN_141cf38f0(&DAT_1465a3390); }
}   // namespace f4m_142c04b80

// @f4 0x142c04ba0
namespace f4m_142c04ba0 {
// `dynamic atexit destructor for 'uiEditorNumSearchResults'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ba0
// The object (key "uiEditorNumSearchResults:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> DAT_1438b28e0;

void FUN_142c04ba0()
{
    DAT_1438b28e0.~SettingT<INISettingCollection>();
}
}   // namespace f4m_142c04ba0

// @f4 0x142c04c00
namespace f4m_142c04c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04c00()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c00

// @f4 0x142c04c10
namespace f4m_142c04c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04c10()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c10

// @f4 0x142c04c20
namespace f4m_142c04c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04c20()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04c20

// @f4 0x142c04c30
namespace f4m_142c04c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04c30()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c30

// @f4 0x142c04c40
namespace f4m_142c04c40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04c40()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c40

// @f4 0x142c04c50
namespace f4m_142c04c50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04c50()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04c50

// @f4 0x142c04c60
namespace f4m_142c04c60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04c60()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c60

// @f4 0x142c04c70
namespace f4m_142c04c70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04c70()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c70

// @f4 0x142c04c80
namespace f4m_142c04c80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04c80()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04c80

// @f4 0x142c04c90
namespace f4m_142c04c90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04c90()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04c90

// @f4 0x142c04ca0
namespace f4m_142c04ca0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04ca0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04ca0

// @f4 0x142c04cb0
namespace f4m_142c04cb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04cb0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04cb0

// @f4 0x142c04cc0
namespace f4m_142c04cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04cc0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04cc0

// @f4 0x142c04cd0
namespace f4m_142c04cd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04cd0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04cd0

// @f4 0x142c04ce0
namespace f4m_142c04ce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04ce0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04ce0

// @f4 0x142c04cf0
namespace f4m_142c04cf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04cf0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04cf0

// @f4 0x142c04d00
namespace f4m_142c04d00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04d00()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d00

// @f4 0x142c04d10
namespace f4m_142c04d10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04d10()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04d10

// @f4 0x142c04d20
namespace f4m_142c04d20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04d20()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d20

// @f4 0x142c04d30
namespace f4m_142c04d30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04d30()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d30

// @f4 0x142c04d40
namespace f4m_142c04d40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04d40()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04d40

// @f4 0x142c04d50
namespace f4m_142c04d50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04d50()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d50

// @f4 0x142c04d60
namespace f4m_142c04d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04d60()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d60

// @f4 0x142c04d70
namespace f4m_142c04d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04d70()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d70

// @f4 0x142c04d80
namespace f4m_142c04d80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04d80()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04d80

// @f4 0x142c04d90
namespace f4m_142c04d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04d90()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04d90

// @f4 0x142c04da0
namespace f4m_142c04da0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04da0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04da0

// @f4 0x142c04db0
namespace f4m_142c04db0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04db0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04db0

// @f4 0x142c04dc0
namespace f4m_142c04dc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04dc0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04dc0

// @f4 0x142c04dd0
namespace f4m_142c04dd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04dd0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04dd0

// @f4 0x142c04de0
namespace f4m_142c04de0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04de0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04de0

// @f4 0x142c04df0
namespace f4m_142c04df0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04df0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04df0

// @f4 0x142c04e00
namespace f4m_142c04e00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04e00()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e00

// @f4 0x142c04e10
namespace f4m_142c04e10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04e10()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04e10

// @f4 0x142c04e20
namespace f4m_142c04e20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04e20()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e20

// @f4 0x142c04e30
namespace f4m_142c04e30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04e30()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e30

// @f4 0x142c04e40
namespace f4m_142c04e40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04e40()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04e40

// @f4 0x142c04e50
namespace f4m_142c04e50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04e50()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e50

// @f4 0x142c04e60
namespace f4m_142c04e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04e60()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e60

// @f4 0x142c04e70
namespace f4m_142c04e70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04e70()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04e70

// @f4 0x142c04e80
namespace f4m_142c04e80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04e80()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e80

// @f4 0x142c04e90
namespace f4m_142c04e90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04e90()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04e90

// @f4 0x142c04ea0
namespace f4m_142c04ea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04ea0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04ea0

// @f4 0x142c04eb0
namespace f4m_142c04eb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04eb0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04eb0

// @f4 0x142c04ec0
namespace f4m_142c04ec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04ec0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04ec0

// @f4 0x142c04ed0
namespace f4m_142c04ed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04ed0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04ed0

// @f4 0x142c04ee0
namespace f4m_142c04ee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04ee0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04ee0

// @f4 0x142c04ef0
namespace f4m_142c04ef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04ef0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04ef0

// @f4 0x142c04f00
namespace f4m_142c04f00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04f00()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04f00

// @f4 0x142c04f10
namespace f4m_142c04f10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04f10()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f10

// @f4 0x142c04f20
namespace f4m_142c04f20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04f20()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f20

// @f4 0x142c04f30
namespace f4m_142c04f30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04f30()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04f30

// @f4 0x142c04f40
namespace f4m_142c04f40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04f40()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f40

// @f4 0x142c04f50
namespace f4m_142c04f50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04f50()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f50

// @f4 0x142c04f60
namespace f4m_142c04f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04f60()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04f60

// @f4 0x142c04f70
namespace f4m_142c04f70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04f70()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f70

// @f4 0x142c04f80
namespace f4m_142c04f80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04f80()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04f80

// @f4 0x142c04f90
namespace f4m_142c04f90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04f90()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04f90

// @f4 0x142c04fa0
namespace f4m_142c04fa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04fa0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04fa0

// @f4 0x142c04fb0
namespace f4m_142c04fb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04fb0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04fb0

// @f4 0x142c04fc0
namespace f4m_142c04fc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04fc0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04fc0

// @f4 0x142c04fd0
namespace f4m_142c04fd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c04fd0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c04fd0

// @f4 0x142c04fe0
namespace f4m_142c04fe0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c04fe0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c04fe0

// @f4 0x142c04ff0
namespace f4m_142c04ff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c04ff0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c04ff0
