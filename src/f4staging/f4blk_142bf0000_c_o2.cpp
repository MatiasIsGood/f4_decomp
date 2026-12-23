// src/f4staging/f4blk_142bf0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc010
namespace f4m_142bfc010 {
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
extern void* DAT_143828f48;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DAT_143828f48)
void DestroyINISetting_sDLCArchiveNameSuffix_Archive()
{
	DAT_143828f48 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143828f48));
	FUN_141c91ef0(&DAT_143828f48);
}
}   // namespace f4m_142bfc010

// @f4 0x142bfc050
namespace f4m_142bfc050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14382a4d8;
void FUN_14174c980(void *object);

void FUN_142bfc050() { FUN_14174c980(&DAT_14382a4d8); }
}   // namespace f4m_142bfc050

// @f4 0x142bfc060
namespace f4m_142bfc060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14382a4d0;
void FUN_14174c980(void *object);

void FUN_142bfc060() { FUN_14174c980(&DAT_14382a4d0); }
}   // namespace f4m_142bfc060

// @f4 0x142bfc070
namespace f4m_142bfc070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14382a4c8;
void FUN_14174c980(void *object);

void FUN_142bfc070() { FUN_14174c980(&DAT_14382a4c8); }
}   // namespace f4m_142bfc070

// @f4 0x142bfc080
namespace f4m_142bfc080 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* DAT_145b02b98;

void FUN_142bfc080()
{
    DAT_145b02b98 = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfc080

// @f4 0x142bfc090
namespace f4m_142bfc090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc090()
{
}
}   // namespace f4m_142bfc090

// @f4 0x142bfc0a0
namespace f4m_142bfc0a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02bd8;
void FUN_14160c310(void *object);

void FUN_142bfc0a0() { FUN_14160c310(&DAT_145b02bd8); }
}   // namespace f4m_142bfc0a0

// @f4 0x142bfc0b0
namespace f4m_142bfc0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc0b0()
{
}
}   // namespace f4m_142bfc0b0

// @f4 0x142bfc0c0
namespace f4m_142bfc0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02cd8;
void FUN_141b41e60(void *object);

void FUN_142bfc0c0() { FUN_141b41e60(&DAT_145b02cd8); }
}   // namespace f4m_142bfc0c0

// @f4 0x142bfc0d0
namespace f4m_142bfc0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02ce0;
void FUN_141b41e60(void *object);

void FUN_142bfc0d0() { FUN_141b41e60(&DAT_145b02ce0); }
}   // namespace f4m_142bfc0d0

// @f4 0x142bfc0e0
namespace f4m_142bfc0e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* DAT_14382b060;

void FUN_142bfc0e0()
{
    DAT_14382b060 = &DAT_142db9b48;
}
}   // namespace f4m_142bfc0e0

// @f4 0x142bfc0f0
namespace f4m_142bfc0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02e50;
void FUN_141b41e60(void *object);

void FUN_142bfc0f0() { FUN_141b41e60(&DAT_145b02e50); }
}   // namespace f4m_142bfc0f0

// @f4 0x142bfc110
namespace f4m_142bfc110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02d08;
void FUN_141b41e60(void *object);

void FUN_142bfc110() { FUN_141b41e60(&DAT_145b02d08); }
}   // namespace f4m_142bfc110

// @f4 0x142bfc120
namespace f4m_142bfc120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02e80;
void FUN_141b41e60(void *object);

void FUN_142bfc120() { FUN_141b41e60(&DAT_145b02e80); }
}   // namespace f4m_142bfc120

// @f4 0x142bfc130
namespace f4m_142bfc130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02e90;
void FUN_141b41e60(void *object);

void FUN_142bfc130() { FUN_141b41e60(&DAT_145b02e90); }
}   // namespace f4m_142bfc130

// @f4 0x142bfc140
namespace f4m_142bfc140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02d00;
void FUN_141b41e60(void *object);

void FUN_142bfc140() { FUN_141b41e60(&DAT_145b02d00); }
}   // namespace f4m_142bfc140

// @f4 0x142bfc150
namespace f4m_142bfc150 {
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
extern void* DAT_14382b4b0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAlwaysSaveAllInfo:Animation" (the key of the setting at DAT_14382b4b0)
void DestroyINISetting_bAlwaysSaveAllInfo_Animation()
{
	DAT_14382b4b0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b4b0));
	FUN_141c91ef0(&DAT_14382b4b0);
}
}   // namespace f4m_142bfc150

// @f4 0x142bfc190
namespace f4m_142bfc190 {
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
extern void* DAT_14382b5a0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawAnimPoseInVDB:Animation" (the key of the setting at DAT_14382b5a0)
void DestroyINISetting_bDrawAnimPoseInVDB_Animation()
{
	DAT_14382b5a0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b5a0));
	FUN_141c91ef0(&DAT_14382b5a0);
}
}   // namespace f4m_142bfc190

// @f4 0x142bfc1d0
namespace f4m_142bfc1d0 {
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
extern void* DAT_14382b5b8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawRagdollPoseInVDB:Animation" (the key of the setting at DAT_14382b5b8)
void DestroyINISetting_bDrawRagdollPoseInVDB_Animation()
{
	DAT_14382b5b8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b5b8));
	FUN_141c91ef0(&DAT_14382b5b8);
}
}   // namespace f4m_142bfc1d0

// @f4 0x142bfc210
namespace f4m_142bfc210 {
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
extern void* DAT_14382b588;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDriveRagdollWithGraph:Animation" (the key of the setting at DAT_14382b588)
void DestroyINISetting_bDriveRagdollWithGraph_Animation()
{
	DAT_14382b588 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b588));
	FUN_141c91ef0(&DAT_14382b588);
}
}   // namespace f4m_142bfc210

// @f4 0x142bfc250
namespace f4m_142bfc250 {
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
extern void* DAT_14382b558;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bFootIK:Animation" (the key of the setting at DAT_14382b558)
void DestroyINISetting_bFootIK_Animation()
{
	DAT_14382b558 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b558));
	FUN_141c91ef0(&DAT_14382b558);
}
}   // namespace f4m_142bfc250

// @f4 0x142bfc290
namespace f4m_142bfc290 {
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
extern void* DAT_14382b570;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bHandIK:Animation" (the key of the setting at DAT_14382b570)
void DestroyINISetting_bHandIK_Animation()
{
	DAT_14382b570 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b570));
	FUN_141c91ef0(&DAT_14382b570);
}
}   // namespace f4m_142bfc290

// @f4 0x142bfc2d0
namespace f4m_142bfc2d0 {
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
extern void* DAT_14382b528;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAnimInterpFarDist:Animation" (the key of the setting at DAT_14382b528)
void DestroyINISetting_fAnimInterpFarDist_Animation()
{
	DAT_14382b528 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b528));
	FUN_141c91ef0(&DAT_14382b528);
}
}   // namespace f4m_142bfc2d0

// @f4 0x142bfc310
namespace f4m_142bfc310 {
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
extern void* DAT_14382b4f8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAnimInterpMaxTime:Animation" (the key of the setting at DAT_14382b4f8)
void DestroyINISetting_fAnimInterpMaxTime_Animation()
{
	DAT_14382b4f8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b4f8));
	FUN_141c91ef0(&DAT_14382b4f8);
}
}   // namespace f4m_142bfc310

// @f4 0x142bfc350
namespace f4m_142bfc350 {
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
extern void* DAT_14382b4e0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAnimInterpMinTime:Animation" (the key of the setting at DAT_14382b4e0)
void DestroyINISetting_fAnimInterpMinTime_Animation()
{
	DAT_14382b4e0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b4e0));
	FUN_141c91ef0(&DAT_14382b4e0);
}
}   // namespace f4m_142bfc350

// @f4 0x142bfc390
namespace f4m_142bfc390 {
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
extern void* DAT_14382b510;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAnimInterpNearDist:Animation" (the key of the setting at DAT_14382b510)
void DestroyINISetting_fAnimInterpNearDist_Animation()
{
	DAT_14382b510 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b510));
	FUN_141c91ef0(&DAT_14382b510);
}
}   // namespace f4m_142bfc390

// @f4 0x142bfc3d0
namespace f4m_142bfc3d0 {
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
extern void* DAT_14382b540;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAnimInterpSlop:Animation" (the key of the setting at DAT_14382b540)
void DestroyINISetting_fAnimInterpSlop_Animation()
{
	DAT_14382b540 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382b540));
	FUN_141c91ef0(&DAT_14382b540);
}
}   // namespace f4m_142bfc3d0

// @f4 0x142bfc410
namespace f4m_142bfc410 {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* DAT_142c4a930[];
extern INISetting DAT_14382b4c8;
extern INISettingCollection* DAT_145edb528;

void FUN_140024120();
void FUN_141c91ef0(INISetting* setting);

void FUN_142bfc410()
{
    DAT_14382b4c8.vtable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Unregister(&DAT_14382b4c8);
    FUN_141c91ef0(&DAT_14382b4c8);
}
}   // namespace f4m_142bfc410

// @f4 0x142bfc450
namespace f4m_142bfc450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dbede0;
extern void* DAT_14382b5d0;

void FUN_142bfc450()
{
    DAT_14382b5d0 = &DAT_142dbede0;
}
}   // namespace f4m_142bfc450

// @f4 0x142bfc460
namespace f4m_142bfc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02d10;
void FUN_141638540(void *object);

void FUN_142bfc460() { FUN_141638540(&DAT_145b02d10); }
}   // namespace f4m_142bfc460

// @f4 0x142bfc470
namespace f4m_142bfc470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc470()
{
}
}   // namespace f4m_142bfc470

// @f4 0x142bfc480
namespace f4m_142bfc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02eb8;
void FUN_141b41e60(void *object);

void FUN_142bfc480() { FUN_141b41e60(&DAT_145b02eb8); }
}   // namespace f4m_142bfc480

// @f4 0x142bfc490
namespace f4m_142bfc490 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* DAT_14382bad8;

void FUN_142bfc490()
{
    DAT_14382bad8 = &DAT_142db9b48;
}
}   // namespace f4m_142bfc490

// @f4 0x142bfc4a0
namespace f4m_142bfc4a0 {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

void FUN_142bfc4a0()
{
    hkMonitorStream__m_instance.~hkThreadLocalData();
}
}   // namespace f4m_142bfc4a0

// @f4 0x142bfc4b0
namespace f4m_142bfc4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc4b0()
{
}
}   // namespace f4m_142bfc4b0

// @f4 0x142bfc4c0
namespace f4m_142bfc4c0 {
extern BSTArrayHeapAllocator DAT_145b02f38;
extern BSTArrayBase DAT_145b02f48;
void FUN_1416aa090(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f38: its items (FUN_1416aa090), its block, then the base and allocator.
void FUN_142bfc4c0()
{
    char* item = static_cast<char*>(DAT_145b02f38.data);
    if (item) {
        uint32_t count = DAT_145b02f48.size;
        if (count) {
            size_t n = count;
            do {
                FUN_1416aa090(item);
                item += 0x28;
            } while (--n);
        }
        DAT_145b02f38.Deallocate();
        DAT_145b02f48.size = 0;
    }
    FUN_141b10fc0(&DAT_145b02f48);
    FUN_141b11250(&DAT_145b02f38);
}
}   // namespace f4m_142bfc4c0

// @f4 0x142bfc530
namespace f4m_142bfc530 {
extern BSTArrayHeapAllocator DAT_145b02f58;
extern BSTArrayBase DAT_145b02f68;
void FUN_1416aa1b0(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f58: its items (FUN_1416aa1b0), its block, then the base and allocator.
void FUN_142bfc530()
{
    char* item = static_cast<char*>(DAT_145b02f58.data);
    if (item) {
        uint32_t count = DAT_145b02f68.size;
        if (count) {
            size_t n = count;
            do {
                FUN_1416aa1b0(item);
                item += 0x28;
            } while (--n);
        }
        DAT_145b02f58.Deallocate();
        DAT_145b02f68.size = 0;
    }
    FUN_141b10fc0(&DAT_145b02f68);
    FUN_141b11250(&DAT_145b02f58);
}
}   // namespace f4m_142bfc530

// @f4 0x142bfc5a0
namespace f4m_142bfc5a0 {
struct FUN_142bfc5a0_Element {
    uint8_t data[0x28];
};

void FUN_1416aa1b0(FUN_142bfc5a0_Element* element);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

extern BSTArrayHeapAllocator DAT_145b02f70;
extern uint32_t DAT_145b02f80;

// Exit-time destructor of a global array: destroys each element, frees the storage and tears the array down.
void FUN_142bfc5a0()
{
    FUN_142bfc5a0_Element* element = (FUN_142bfc5a0_Element*)DAT_145b02f70.data;
    if (element) {
        uint32_t count = DAT_145b02f80;
        if (count) {
            uint64_t remaining = count;
            do {
                FUN_1416aa1b0(element);
                ++element;
                --remaining;
            } while (remaining);
        }
        DAT_145b02f70.Deallocate();
        DAT_145b02f80 = 0;
    }
    FUN_141b10fc0(&DAT_145b02f80);
    FUN_141b11250(&DAT_145b02f70);
}
}   // namespace f4m_142bfc5a0

// @f4 0x142bfc610
namespace f4m_142bfc610 {
struct EntryQueue_142bfc610 {
    void FUN_140005280(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22a00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1438ccfd0;
extern void* DAT_145b02f88;

bool FUN_141b6e100(void* apEntry);

void FUN_142bfc610()
{
    void* pEntry = DAT_145b02f88;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1438ccfd0;
        if (FUN_141b6e100(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].FUN_140005280(pEntry);
        }
    }
}
}   // namespace f4m_142bfc610

// @f4 0x142bfc680
namespace f4m_142bfc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02fb0;
void FUN_141b41e60(void *object);

void FUN_142bfc680() { FUN_141b41e60(&DAT_145b02fb0); }
}   // namespace f4m_142bfc680

// @f4 0x142bfc690
namespace f4m_142bfc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b02fd8;
void FUN_1416ac530(void *object);

void FUN_142bfc690() { FUN_1416ac530(&DAT_145b02fd8); }
}   // namespace f4m_142bfc690

// @f4 0x142bfc6a0
namespace f4m_142bfc6a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* DAT_14382c0c0;

void FUN_142bfc6a0()
{
    DAT_14382c0c0 = &DAT_142db9b48;
}
}   // namespace f4m_142bfc6a0

// @f4 0x142bfc6b0
namespace f4m_142bfc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03108;
void FUN_141b41e60(void *object);

void FUN_142bfc6b0() { FUN_141b41e60(&DAT_145b03108); }
}   // namespace f4m_142bfc6b0

// @f4 0x142bfc6c0
namespace f4m_142bfc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03100;
void FUN_141b41e60(void *object);

void FUN_142bfc6c0() { FUN_141b41e60(&DAT_145b03100); }
}   // namespace f4m_142bfc6c0

// @f4 0x142bfc6d0
namespace f4m_142bfc6d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc0b80;
extern void* DAT_145b03120;

void FUN_142bfc6d0()
{
    DAT_145b03120 = &DAT_142dc0b80;
}
}   // namespace f4m_142bfc6d0

// @f4 0x142bfc6e0
namespace f4m_142bfc6e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc0b80;
extern void* DAT_145b03110;

void FUN_142bfc6e0()
{
    DAT_145b03110 = &DAT_142dc0b80;
}
}   // namespace f4m_142bfc6e0

// @f4 0x142bfc6f0
namespace f4m_142bfc6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc6f0()
{
}
}   // namespace f4m_142bfc6f0

// @f4 0x142bfc700
namespace f4m_142bfc700 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);

extern "C" void* DAT_145b03150;
extern "C" uint32_t DAT_145b03160;

extern "C" void FUN_142bfc700()
{
    void* data = DAT_145b03150;
    if (data != nullptr) {
        uint32_t size = DAT_145b03160;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&DAT_145b03150)->Deallocate();
        DAT_145b03160 = 0;
    }
    FUN_141b10fc0(&DAT_145b03160);
    FUN_141b11250(&DAT_145b03150);
}
}   // namespace f4m_142bfc700

// @f4 0x142bfc770
namespace f4m_142bfc770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03148;
void FUN_141b41e60(void *object);

void FUN_142bfc770() { FUN_141b41e60(&DAT_145b03148); }
}   // namespace f4m_142bfc770

// @f4 0x142bfc780
namespace f4m_142bfc780 {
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
extern void* DAT_14382ccb8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fSameBinAdjustment:Animation" (the key of the setting at DAT_14382ccb8)
void DestroyINISetting_fSameBinAdjustment_Animation()
{
	DAT_14382ccb8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382ccb8));
	FUN_141c91ef0(&DAT_14382ccb8);
}
}   // namespace f4m_142bfc780

// @f4 0x142bfc7c0
namespace f4m_142bfc7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03218;
void FUN_1416ed940(void *object);

void FUN_142bfc7c0() { FUN_1416ed940(&DAT_145b03218); }
}   // namespace f4m_142bfc7c0

// @f4 0x142bfc7d0
namespace f4m_142bfc7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03560;
void FUN_141b41e60(void *object);

void FUN_142bfc7d0() { FUN_141b41e60(&DAT_145b03560); }
}   // namespace f4m_142bfc7d0

// @f4 0x142bfc7e0
namespace f4m_142bfc7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03550;
void FUN_141b41e60(void *object);

void FUN_142bfc7e0() { FUN_141b41e60(&DAT_145b03550); }
}   // namespace f4m_142bfc7e0

// @f4 0x142bfc7f0
namespace f4m_142bfc7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b03558;
void FUN_141b41e60(void *object);

void FUN_142bfc7f0() { FUN_141b41e60(&DAT_145b03558); }
}   // namespace f4m_142bfc7f0

// @f4 0x142bfc800
namespace f4m_142bfc800 {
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
extern void* DAT_14382cd10;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxSpeedAdjustmentPercent:Animation" (the key of the setting at DAT_14382cd10)
void DestroyINISetting_fMaxSpeedAdjustmentPercent_Animation()
{
	DAT_14382cd10 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382cd10));
	FUN_141c91ef0(&DAT_14382cd10);
}
}   // namespace f4m_142bfc800

// @f4 0x142bfc840
namespace f4m_142bfc840 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* DAT_145b03580;

void FUN_142bfc840()
{
    DAT_145b03580 = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc840

// @f4 0x142bfc850
namespace f4m_142bfc850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* DAT_145b03568;

void FUN_142bfc850()
{
    DAT_145b03568 = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc850

// @f4 0x142bfc860
namespace f4m_142bfc860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dc15d8;
extern void* DAT_145b03578;

void FUN_142bfc860()
{
    DAT_145b03578 = &DAT_142dc15d8;
}
}   // namespace f4m_142bfc860

// @f4 0x142bfc880
namespace f4m_142bfc880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc880()
{
}
}   // namespace f4m_142bfc880

// @f4 0x142bfc890
namespace f4m_142bfc890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc890()
{
}
}   // namespace f4m_142bfc890

// @f4 0x142bfc8a0
namespace f4m_142bfc8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b04750;
void FUN_141b41e60(void *object);

void FUN_142bfc8a0() { FUN_141b41e60(&DAT_145b04750); }
}   // namespace f4m_142bfc8a0

// @f4 0x142bfc8c0
namespace f4m_142bfc8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b04758;
void FUN_141b41e60(void *object);

void FUN_142bfc8c0() { FUN_141b41e60(&DAT_145b04758); }
}   // namespace f4m_142bfc8c0

// @f4 0x142bfc8d0
namespace f4m_142bfc8d0 {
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
extern void* DAT_14382e098;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bIgnoreNIFFlags:Animation" (the key of the setting at DAT_14382e098)
void DestroyINISetting_bIgnoreNIFFlags_Animation()
{
	DAT_14382e098 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382e098));
	FUN_141c91ef0(&DAT_14382e098);
}
}   // namespace f4m_142bfc8d0

// @f4 0x142bfc910
namespace f4m_142bfc910 {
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
extern void* DAT_14382e068;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bRandomizeGraphSeed:Animation" (the key of the setting at DAT_14382e068)
void DestroyINISetting_bRandomizeGraphSeed_Animation()
{
	DAT_14382e068 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382e068));
	FUN_141c91ef0(&DAT_14382e068);
}
}   // namespace f4m_142bfc910

// @f4 0x142bfc950
namespace f4m_142bfc950 {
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
extern void* DAT_14382e080;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bShowPoseTransformWarnings:Animation" (the key of the setting at DAT_14382e080)
void DestroyINISetting_bShowPoseTransformWarnings_Animation()
{
	DAT_14382e080 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382e080));
	FUN_141c91ef0(&DAT_14382e080);
}
}   // namespace f4m_142bfc950

// @f4 0x142bfc9a0
namespace f4m_142bfc9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc9a0()
{
}
}   // namespace f4m_142bfc9a0

// @f4 0x142bfc9b0
namespace f4m_142bfc9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfc9b0()
{
}
}   // namespace f4m_142bfc9b0

// @f4 0x142bfc9c0
namespace f4m_142bfc9c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* DAT_145b06780;

void FUN_142bfc9c0()
{
    DAT_145b06780 = &DAT_142ce9a90;
}
}   // namespace f4m_142bfc9c0

// @f4 0x142bfc9e0
namespace f4m_142bfc9e0 {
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
extern void* DAT_14382f3c0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseVariableCache:Animation" (the key of the setting at DAT_14382f3c0)
void DestroyINISetting_bUseVariableCache_Animation()
{
	DAT_14382f3c0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14382f3c0));
	FUN_141c91ef0(&DAT_14382f3c0);
}
}   // namespace f4m_142bfc9e0

// @f4 0x142bfca30
namespace f4m_142bfca30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfca30()
{
}
}   // namespace f4m_142bfca30

// @f4 0x142bfca70
namespace f4m_142bfca70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b06b70;
void FUN_1418e4b40(void *object);

void FUN_142bfca70() { FUN_1418e4b40(&DAT_145b06b70); }
}   // namespace f4m_142bfca70

// @f4 0x142bfca80
namespace f4m_142bfca80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* DAT_14382f9d8;

void FUN_142bfca80()
{
    DAT_14382f9d8 = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfca80

// @f4 0x142bfca90
namespace f4m_142bfca90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* DAT_143830478;

void FUN_142bfca90()
{
    DAT_143830478 = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfca90

// @f4 0x142bfcaa0
namespace f4m_142bfcaa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* DAT_145b07090;

void FUN_142bfcaa0()
{
    DAT_145b07090 = &DAT_142c4a7c0;
}
}   // namespace f4m_142bfcaa0

// @f4 0x142bfcab0
namespace f4m_142bfcab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143830c98;
void FUN_14174c980(void *object);

void FUN_142bfcab0() { FUN_14174c980(&DAT_143830c98); }
}   // namespace f4m_142bfcab0

// @f4 0x142bfcac0
namespace f4m_142bfcac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142dcb008;
extern void* DAT_145b070d0;

void FUN_142bfcac0()
{
    DAT_145b070d0 = &DAT_142dcb008;
}
}   // namespace f4m_142bfcac0

// @f4 0x142bfcad0
namespace f4m_142bfcad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bfcad0()
{
}
}   // namespace f4m_142bfcad0

// @f4 0x142bfcaf0
namespace f4m_142bfcaf0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_143833a60;
extern bool DAT_143833a88;

void FUN_142bfcaf0()
{
    DAT_143833a88 = false;
    DeleteCriticalSection(&DAT_143833a60);
}
}   // namespace f4m_142bfcaf0

// @f4 0x142bfcb10
namespace f4m_142bfcb10 {
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
extern unsigned long DAT_145b07bd4;

void FUN_142bfcb10()
{
    TlsFree(DAT_145b07bd4);
}
}   // namespace f4m_142bfcb10

// @f4 0x142bfcb20
namespace f4m_142bfcb20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142de0eb0;
extern void* DAT_1438382d0;

void FUN_142bfcb20()
{
    DAT_1438382d0 = &DAT_142de0eb0;
}
}   // namespace f4m_142bfcb20

// @f4 0x142bfcb30
namespace f4m_142bfcb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143841110;
void FUN_14174c980(void *object);

void FUN_142bfcb30() { FUN_14174c980(&DAT_143841110); }
}   // namespace f4m_142bfcb30

// @f4 0x142bfcb40
namespace f4m_142bfcb40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e088f8;
extern void* DAT_145b0d118;

void FUN_142bfcb40()
{
    DAT_145b0d118 = &DAT_142e088f8;
}
}   // namespace f4m_142bfcb40

// @f4 0x142bfcb50
namespace f4m_142bfcb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143841b88;
void FUN_141ade230(void *object);

void FUN_142bfcb50() { FUN_141ade230(&DAT_143841b88); }
}   // namespace f4m_142bfcb50

// @f4 0x142bfcb60
namespace f4m_142bfcb60 {
extern unsigned char DAT_143841b28[];
void FUN_141ad8cc0(void*, void (*)(), unsigned char);
void FUN_141adec40(void*);
void FUN_141ae57c0();

void FUN_142bfcb60()
{
    FUN_141ad8cc0(DAT_143841b28, FUN_141ae57c0, 1);
    FUN_141adec40(DAT_143841b28);
}
}   // namespace f4m_142bfcb60

// @f4 0x142bfcb90
namespace f4m_142bfcb90 {
extern unsigned char DAT_143841af8[];
void FUN_141ad90f0(void*, void (*)(), unsigned char);
void FUN_141adec80(void*);
void FUN_141ae5800();

void FUN_142bfcb90()
{
    FUN_141ad90f0(DAT_143841af8, FUN_141ae5800, 1);
    FUN_141adec80(DAT_143841af8);
}
}   // namespace f4m_142bfcb90

// @f4 0x142bfcbc0
namespace f4m_142bfcbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d238;
void FUN_141aee560(void *object);

void FUN_142bfcbc0() { FUN_141aee560(&DAT_145b0d238); }
}   // namespace f4m_142bfcbc0

// @f4 0x142bfcbd0
namespace f4m_142bfcbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d390;
void FUN_141adda50(void *object);

void FUN_142bfcbd0() { FUN_141adda50(&DAT_145b0d390); }
}   // namespace f4m_142bfcbd0

// @f4 0x142bfcbe0
namespace f4m_142bfcbe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d220;
void FUN_141aee3d0(void *object);

void FUN_142bfcbe0() { FUN_141aee3d0(&DAT_145b0d220); }
}   // namespace f4m_142bfcbe0

// @f4 0x142bfcc80
namespace f4m_142bfcc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d288;
void FUN_141add700(void *object);

void FUN_142bfcc80() { FUN_141add700(&DAT_145b0d288); }
}   // namespace f4m_142bfcc80

// @f4 0x142bfcc90
namespace f4m_142bfcc90 {
extern unsigned char DAT_143841b58[];
void FUN_141ad8dd0(void*, void (*)(), unsigned char);
void FUN_141adec50(void*);
void FUN_141ae57d0();

void FUN_142bfcc90()
{
    FUN_141ad8dd0(DAT_143841b58, FUN_141ae57d0, 1);
    FUN_141adec50(DAT_143841b58);
}
}   // namespace f4m_142bfcc90

// @f4 0x142bfccc0
namespace f4m_142bfccc0 {
extern unsigned char DAT_143841ac8[];
void FUN_141ad8f10(void*, void (*)(), unsigned char);
void FUN_141adec60(void*);
void FUN_141ae57e0();

void FUN_142bfccc0()
{
    FUN_141ad8f10(DAT_143841ac8, FUN_141ae57e0, 1);
    FUN_141adec60(DAT_143841ac8);
}
}   // namespace f4m_142bfccc0

// @f4 0x142bfccf0
namespace f4m_142bfccf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d4a8;
void FUN_141ade640(void *object);

void FUN_142bfccf0() { FUN_141ade640(&DAT_145b0d4a8); }
}   // namespace f4m_142bfccf0

// @f4 0x142bfcd00
namespace f4m_142bfcd00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145b0d590;
void FUN_141aedab0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bfcd00()
{
    if (DAT_145b0d590.heap.data) {
        FUN_141aedab0(&DAT_145b0d590, 0, DAT_145b0d590.base.size);
        DAT_145b0d590.heap.Deallocate();
        DAT_145b0d590.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145b0d590.base);
    FUN_141b11250(&DAT_145b0d590.heap);
}
}   // namespace f4m_142bfcd00

// @f4 0x142bfcd60
namespace f4m_142bfcd60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* DAT_145b0d5f0;

void FUN_142bfcd60()
{
    DAT_145b0d5f0 = &DAT_142e094d0;
}
}   // namespace f4m_142bfcd60

// @f4 0x142bfcd70
namespace f4m_142bfcd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d5e8;
void FUN_141b41e60(void *object);

void FUN_142bfcd70() { FUN_141b41e60(&DAT_145b0d5e8); }
}   // namespace f4m_142bfcd70

// @f4 0x142bfcd80
namespace f4m_142bfcd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* DAT_145b0d5b0;

void FUN_142bfcd80()
{
    DAT_145b0d5b0 = &DAT_142e094d0;
}
}   // namespace f4m_142bfcd80

// @f4 0x142bfcd90
namespace f4m_142bfcd90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d5a8;
void FUN_141b41e60(void *object);

void FUN_142bfcd90() { FUN_141b41e60(&DAT_145b0d5a8); }
}   // namespace f4m_142bfcd90

// @f4 0x142bfcda0
namespace f4m_142bfcda0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e094d0;
extern void* DAT_145b0d5d0;

void FUN_142bfcda0()
{
    DAT_145b0d5d0 = &DAT_142e094d0;
}
}   // namespace f4m_142bfcda0

// @f4 0x142bfcdb0
namespace f4m_142bfcdb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d5c8;
void FUN_141b41e60(void *object);

void FUN_142bfcdb0() { FUN_141b41e60(&DAT_145b0d5c8); }
}   // namespace f4m_142bfcdb0

// @f4 0x142bfcdf0
namespace f4m_142bfcdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d698;
void FUN_141b41e60(void *object);

void FUN_142bfcdf0() { FUN_141b41e60(&DAT_145b0d698); }
}   // namespace f4m_142bfcdf0

// @f4 0x142bfce00
namespace f4m_142bfce00 {
extern uint32_t DAT_143842870;
extern uint64_t DAT_143842878;
extern uint32_t DAT_1438428f8;

void FUN_141af35e0(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bfce00()
{
    if ((DAT_143842870 & 0x80000000u) != 0 || DAT_143842878 != 0)
    {
        FUN_141af35e0(&DAT_143842870, 0, DAT_1438428f8);
        FUN_141b11be0(&DAT_143842870);
        DAT_1438428f8 = 0;
    }
    FUN_141b10fc0(&DAT_1438428f8);
}
}   // namespace f4m_142bfce00

// @f4 0x142bfce60
namespace f4m_142bfce60 {
extern uint32_t DAT_143842900;
extern uint64_t DAT_143842908;
extern uint32_t DAT_143842988;

void FUN_141af35e0(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bfce60()
{
    if ((DAT_143842900 & 0x80000000u) != 0 || DAT_143842908 != 0)
    {
        FUN_141af35e0(&DAT_143842900, 0, DAT_143842988);
        FUN_141b11be0(&DAT_143842900);
        DAT_143842988 = 0;
    }
    FUN_141b10fc0(&DAT_143842988);
}
}   // namespace f4m_142bfce60

// @f4 0x142bfcec0
namespace f4m_142bfcec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b0d6b0;
void FUN_141b41e60(void *object);

void FUN_142bfcec0() { FUN_141b41e60(&DAT_145b0d6b0); }
}   // namespace f4m_142bfcec0

// @f4 0x142bfced0
namespace f4m_142bfced0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* DAT_145b0d6c0;
void FUN_141af2d80(void*, int);

void FUN_142bfced0()
{
    if (DAT_145b0d6c0 != 0)
    {
        FUN_141af2d80(DAT_145b0d6c0, 1);
        return;
    }
}
}   // namespace f4m_142bfced0

// @f4 0x142bfcef0
namespace f4m_142bfcef0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* DAT_145b0d6c8;
void FUN_141af2d80(void*, int);

void FUN_142bfcef0()
{
    if (DAT_145b0d6c8 != 0)
    {
        FUN_141af2d80(DAT_145b0d6c8, 1);
        return;
    }
}
}   // namespace f4m_142bfcef0

// @f4 0x142bfcf10
namespace f4m_142bfcf10 {
extern uint32_t DAT_143842d08;
extern uint64_t DAT_143842d10;
extern uint32_t DAT_143842d38;

void FUN_141af98a0(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bfcf10()
{
    if ((DAT_143842d08 & 0x80000000u) != 0 || DAT_143842d10 != 0)
    {
        FUN_141af98a0(&DAT_143842d08, 0, DAT_143842d38);
        FUN_141b11be0(&DAT_143842d08);
        DAT_143842d38 = 0;
    }
    FUN_141b10fc0(&DAT_143842d38);
}
}   // namespace f4m_142bfcf10

// @f4 0x142bfcf70
namespace f4m_142bfcf70 {
extern uint32_t DAT_143842d50;
extern uint64_t DAT_143842d58;
extern uint32_t DAT_143842d78;

void FUN_141af9870(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142bfcf70()
{
    if ((DAT_143842d50 & 0x80000000u) != 0 || DAT_143842d58 != 0)
    {
        FUN_141af9870(&DAT_143842d50, 0, DAT_143842d78);
        FUN_141b11be0(&DAT_143842d50);
        DAT_143842d78 = 0;
    }
    FUN_141b10fc0(&DAT_143842d78);
}
}   // namespace f4m_142bfcf70

// @f4 0x142bfcfd0
namespace f4m_142bfcfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143842d88;
void FUN_141af8d50(void *object);

void FUN_142bfcfd0() { FUN_141af8d50(&DAT_143842d88); }
}   // namespace f4m_142bfcfd0

// @f4 0x142bfcfe0
namespace f4m_142bfcfe0 {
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
extern void* DAT_143842ec0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bShowMissingAudioWarnings:MESSAGES" (the key of the setting at DAT_143842ec0)
void DestroyINISetting_bShowMissingAudioWarnings_MESSAGES()
{
	DAT_143842ec0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143842ec0));
	FUN_141c91ef0(&DAT_143842ec0);
}
}   // namespace f4m_142bfcfe0
