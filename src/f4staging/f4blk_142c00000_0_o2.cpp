// src/f4staging/f4blk_142c00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00000
namespace f4m_142c00000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146543e70;
void FUN_141b41e60(void *object);

void FUN_142c00000() { FUN_141b41e60(&DAT_146543e70); }
}   // namespace f4m_142c00000

// @f4 0x142c00010
namespace f4m_142c00010 {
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
extern void* DAT_143853300;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void DestroyINISetting_bAllowCharacterBumper_HAVOK()
{
	DAT_143853300 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853300));
	FUN_141c91ef0(&DAT_143853300);
}
}   // namespace f4m_142c00010

// @f4 0x142c00050
namespace f4m_142c00050 {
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
extern void* DAT_143853330;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fGoodPosCastCheckDepth:HAVOK" (the key of the setting at DAT_143853330)
void DestroyINISetting_fGoodPosCastCheckDepth_HAVOK()
{
	DAT_143853330 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853330));
	FUN_141c91ef0(&DAT_143853330);
}
}   // namespace f4m_142c00050

// @f4 0x142c00090
namespace f4m_142c00090 {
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
extern void* DAT_143853318;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fGoodPosCheckDepth:HAVOK" (the key of the setting at DAT_143853318)
void DestroyINISetting_fGoodPosCheckDepth_HAVOK()
{
	DAT_143853318 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853318));
	FUN_141c91ef0(&DAT_143853318);
}
}   // namespace f4m_142c00090

// @f4 0x142c000d0
namespace f4m_142c000d0 {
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
extern void* DAT_143853348;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fStepHeightModifier:HAVOK" (the key of the setting at DAT_143853348)
void DestroyINISetting_fStepHeightModifier_HAVOK()
{
	DAT_143853348 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853348));
	FUN_141c91ef0(&DAT_143853348);
}
}   // namespace f4m_142c000d0

// @f4 0x142c00110
namespace f4m_142c00110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146544208;
void FUN_141b41e60(void *object);

void FUN_142c00110() { FUN_141b41e60(&DAT_146544208); }
}   // namespace f4m_142c00110

// @f4 0x142c00120
namespace f4m_142c00120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146544230;
void FUN_141b41e60(void *object);

void FUN_142c00120() { FUN_141b41e60(&DAT_146544230); }
}   // namespace f4m_142c00120

// @f4 0x142c00130
namespace f4m_142c00130 {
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
extern void* DAT_143853858;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at DAT_143853858)
void DestroyINISetting_bAnimClothLOD_Cloth()
{
	DAT_143853858 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853858));
	FUN_141c91ef0(&DAT_143853858);
}
}   // namespace f4m_142c00130

// @f4 0x142c00170
namespace f4m_142c00170 {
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
extern void* DAT_143853828;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at DAT_143853828)
void DestroyINISetting_bDrawClothDeformedBones_Cloth()
{
	DAT_143853828 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853828));
	FUN_141c91ef0(&DAT_143853828);
}
}   // namespace f4m_142c00170

// @f4 0x142c001b0
namespace f4m_142c001b0 {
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
extern void* DAT_143853840;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at DAT_143853840)
void DestroyINISetting_bDrawParticleStepPositions_Cloth()
{
	DAT_143853840 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853840));
	FUN_141c91ef0(&DAT_143853840);
}
}   // namespace f4m_142c001b0

// @f4 0x142c001f0
namespace f4m_142c001f0 {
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
extern void* DAT_143853870;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bEnablePrediction:Cloth" (the key of the setting at DAT_143853870)
void DestroyINISetting_bEnablePrediction_Cloth()
{
	DAT_143853870 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853870));
	FUN_141c91ef0(&DAT_143853870);
}
}   // namespace f4m_142c001f0

// @f4 0x142c00230
namespace f4m_142c00230 {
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
extern void* DAT_143853888;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bEnableScaling:Cloth" (the key of the setting at DAT_143853888)
void DestroyINISetting_bEnableScaling_Cloth()
{
	DAT_143853888 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853888));
	FUN_141c91ef0(&DAT_143853888);
}
}   // namespace f4m_142c00230

// @f4 0x142c00270
namespace f4m_142c00270 {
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
extern void* DAT_143853810;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at DAT_143853810)
void DestroyINISetting_bLoadLocalSetupData_Cloth()
{
	DAT_143853810 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853810));
	FUN_141c91ef0(&DAT_143853810);
}
}   // namespace f4m_142c00270

// @f4 0x142c002b0
namespace f4m_142c002b0 {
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
extern void* DAT_1438538d0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxBoneSpeedBeforeDefaultStiffness" (the key of the setting at DAT_1438538d0)
void DestroyINISetting_fMaxBoneSpeedBeforeDefaultStiffness()
{
	DAT_1438538d0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438538d0));
	FUN_141c91ef0(&DAT_1438538d0);
}
}   // namespace f4m_142c002b0

// @f4 0x142c002f0
namespace f4m_142c002f0 {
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
extern void* DAT_1438538b8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxRootAngleBeforeTeleport:Cloth" (the key of the setting at DAT_1438538b8)
void DestroyINISetting_fMaxRootAngleBeforeTeleport_Cloth()
{
	DAT_1438538b8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438538b8));
	FUN_141c91ef0(&DAT_1438538b8);
}
}   // namespace f4m_142c002f0

// @f4 0x142c00330
namespace f4m_142c00330 {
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
extern void* DAT_1438538a0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fMaxRootDistanceBeforeTeleport:Cloth" (the key of the setting at DAT_1438538a0)
void DestroyINISetting_fMaxRootDistanceBeforeTeleport_Cloth()
{
	DAT_1438538a0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438538a0));
	FUN_141c91ef0(&DAT_1438538a0);
}
}   // namespace f4m_142c00330

// @f4 0x142c00370
namespace f4m_142c00370 {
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
extern void* DAT_143853b18;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDesiredVel:RagdollAnim" (the key of the setting at DAT_143853b18)
void DestroyINISetting_fDesiredVel_RagdollAnim()
{
	DAT_143853b18 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853b18));
	FUN_141c91ef0(&DAT_143853b18);
}
}   // namespace f4m_142c00370

// @f4 0x142c003b0
namespace f4m_142c003b0 {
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
extern void* DAT_143853b48;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDetectionUpdateTimeSec:RagdollAnim" (the key of the setting at DAT_143853b48)
void DestroyINISetting_fDetectionUpdateTimeSec_RagdollAnim()
{
	DAT_143853b48 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853b48));
	FUN_141c91ef0(&DAT_143853b48);
}
}   // namespace f4m_142c003b0

// @f4 0x142c003f0
namespace f4m_142c003f0 {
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
extern void* DAT_143853b30;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fImpulseLimit:RagdollAnim" (the key of the setting at DAT_143853b30)
void DestroyINISetting_fImpulseLimit_RagdollAnim()
{
	DAT_143853b30 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143853b30));
	FUN_141c91ef0(&DAT_143853b30);
}
}   // namespace f4m_142c003f0

// @f4 0x142c00430
namespace f4m_142c00430 {
extern unsigned char DAT_143853c88[];
void FUN_141dbb230(void*, void (*)(), unsigned char);
void FUN_141dbb980(void*);
void FUN_141dbc250();

void FUN_142c00430()
{
    FUN_141dbb230(DAT_143853c88, FUN_141dbc250, 1);
    FUN_141dbb980(DAT_143853c88);
}
}   // namespace f4m_142c00430

// @f4 0x142c00460
namespace f4m_142c00460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c00460()
{
}
}   // namespace f4m_142c00460

// @f4 0x142c00470
namespace f4m_142c00470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465442d8;
void FUN_141b41e60(void *object);

void FUN_142c00470() { FUN_141b41e60(&DAT_1465442d8); }
}   // namespace f4m_142c00470

// @f4 0x142c00480
namespace f4m_142c00480 {
struct RefObject_142c00480
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00480
{
    RefObject_142c00480* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00480 DAT_14655f3f8;

void FUN_142c00480()
{
    int remaining = 0xff;
    Slot_142c00480* slot = &DAT_14655f3f8;
    do
    {
        RefObject_142c00480* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00480

// @f4 0x142c00500
namespace f4m_142c00500 {
struct RefObject_142c00500
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00500
{
    RefObject_142c00500* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00500 DAT_1465493f8;

void FUN_142c00500()
{
    int remaining = 0xff;
    Slot_142c00500* slot = &DAT_1465493f8;
    do
    {
        RefObject_142c00500* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00500

// @f4 0x142c00580
namespace f4m_142c00580 {
struct RefObject_142c00580
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot_142c00580
{
    RefObject_142c00580* object;
    uint8_t unk08[0x48];
};

extern Slot_142c00580 DAT_1465543f8;

void FUN_142c00580()
{
    int remaining = 0xff;
    Slot_142c00580* slot = &DAT_1465543f8;
    do
    {
        RefObject_142c00580* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace f4m_142c00580

// @f4 0x142c00600
namespace f4m_142c00600 {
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
extern void* DAT_143854f60;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawVDBClosestResults:CollisionQuery" (the key of the setting at DAT_143854f60)
void DestroyINISetting_bDrawVDBClosestResults_CollisionQuery()
{
	DAT_143854f60 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143854f60));
	FUN_141c91ef0(&DAT_143854f60);
}
}   // namespace f4m_142c00600

// @f4 0x142c00640
namespace f4m_142c00640 {
struct IniSetting
{
    const void* dispatch;
};

struct IniSettingCollection
{
    virtual void Destroy();
    virtual bool Register(IniSetting* setting);
    virtual bool Unregister(IniSetting* setting);
};

extern const void* DAT_142c4a930[];
extern IniSetting DAT_143854f48;
extern IniSettingCollection* DAT_145edb528;

void FUN_140024120();
void FUN_141c91ef0(IniSetting* setting);

void FUN_142c00640()
{
    DAT_143854f48.dispatch = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->Unregister(&DAT_143854f48);
    return FUN_141c91ef0(&DAT_143854f48);
}
}   // namespace f4m_142c00640

// @f4 0x142c00680
namespace f4m_142c00680 {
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
extern void* DAT_143854f30;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at DAT_143854f30)
void DestroyINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
	DAT_143854f30 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143854f30));
	FUN_141c91ef0(&DAT_143854f30);
}
}   // namespace f4m_142c00680

// @f4 0x142c006c0
namespace f4m_142c006c0 {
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
extern void* DAT_143854f18;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bForceToPPU:CollisionQuery" (the key of the setting at DAT_143854f18)
void DestroyINISetting_bForceToPPU_CollisionQuery()
{
	DAT_143854f18 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143854f18));
	FUN_141c91ef0(&DAT_143854f18);
}
}   // namespace f4m_142c006c0

// @f4 0x142c00700
namespace f4m_142c00700 {
extern uint32_t DAT_143855000;
extern uint64_t DAT_143855008;
extern uint32_t DAT_1438550a8;

void FUN_141dc7ad0(uint32_t* object, uint32_t mode, uint32_t value);
void FUN_141b11be0(uint32_t* object);
void FUN_141b10fc0(uint32_t* state);

void FUN_142c00700()
{
    if ((DAT_143855000 & 0x80000000u) != 0 || DAT_143855008 != 0)
    {
        FUN_141dc7ad0(&DAT_143855000, 0, DAT_1438550a8);
        FUN_141b11be0(&DAT_143855000);
        DAT_1438550a8 = 0;
    }
    FUN_141b10fc0(&DAT_1438550a8);
}
}   // namespace f4m_142c00700

// @f4 0x142c00760
namespace f4m_142c00760 {
// Stand-in (Q5 flagged until include/ has the class).
class Obj142c00760 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, uint32_t);
};

extern Obj142c00760 DAT_14382a4d0;
extern void* DAT_1438551e0;
extern uint32_t DAT_1438551e8;
extern uint32_t DAT_1438551ec;

void FUN_142c00760()
{
    uint32_t v = DAT_1438551ec;
    DAT_1438551e8 = 0;
    if ((int)v >= 0) {
        Obj142c00760* gp = &DAT_14382a4d0;
        gp->Slot4(DAT_1438551e0, (v & 0x3fffffff) * 8);
    }
    DAT_1438551e0 = 0;
    DAT_1438551ec = 0x80000000u;
}
}   // namespace f4m_142c00760

// @f4 0x142c007c0
namespace f4m_142c007c0 {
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
extern void* DAT_143855208;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bHavokDebug:HAVOK" (the key of the setting at DAT_143855208)
void DestroyINISetting_bHavokDebug_HAVOK()
{
	DAT_143855208 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143855208));
	FUN_141c91ef0(&DAT_143855208);
}
}   // namespace f4m_142c007c0

// @f4 0x142c00800
namespace f4m_142c00800 {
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
extern void* DAT_1438551f0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at DAT_1438551f0)
void DestroyINISetting_bRegisterAllVDBViewers_HAVOK()
{
	DAT_1438551f0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438551f0));
	FUN_141c91ef0(&DAT_1438551f0);
}
}   // namespace f4m_142c00800

// @f4 0x142c00840
namespace f4m_142c00840 {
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
extern void* DAT_143855220;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at DAT_143855220)
void DestroyINISetting_bshowDisabledAsserts_HAVOK()
{
	DAT_143855220 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143855220));
	FUN_141c91ef0(&DAT_143855220);
}
}   // namespace f4m_142c00840

// @f4 0x142c00880
namespace f4m_142c00880 {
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
extern void* DAT_143855240;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseCharRBExtrapolation:HAVOK" (the key of the setting at DAT_143855240)
void DestroyINISetting_bUseCharRBExtrapolation_HAVOK()
{
	DAT_143855240 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143855240));
	FUN_141c91ef0(&DAT_143855240);
}
}   // namespace f4m_142c00880

// @f4 0x142c008c0
namespace f4m_142c008c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2c8;

void FUN_142c008c0()
{
    DAT_14378a2c8 = &DAT_142c67040;
}
}   // namespace f4m_142c008c0

// @f4 0x142c008d0
namespace f4m_142c008d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_1436dddb8;

void FUN_142c008d0()
{
    DAT_1436dddb8 = &DAT_142c67040;
}
}   // namespace f4m_142c008d0

// @f4 0x142c008e0
namespace f4m_142c008e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* DAT_14378a2d0;

void FUN_142c008e0()
{
    DAT_14378a2d0 = &DAT_142c67040;
}
}   // namespace f4m_142c008e0

// @f4 0x142c008f0
namespace f4m_142c008f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465655d0;
void FUN_141b41e60(void *object);

void FUN_142c008f0() { FUN_141b41e60(&DAT_1465655d0); }
}   // namespace f4m_142c008f0

// @f4 0x142c00900
namespace f4m_142c00900 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142e45618[];
extern void* DAT_143855970;
void FUN_14174c980(void*);

void FUN_142c00900()
{
    DAT_143855970 = DAT_142e45618;
    FUN_14174c980(&DAT_143855970);
}
}   // namespace f4m_142c00900

// @f4 0x142c00920
namespace f4m_142c00920 {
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
extern void* DAT_143863688;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fInAirFallingCharGravityMult:Havok" (the key of the setting at DAT_143863688)
void DestroyINISetting_fInAirFallingCharGravityMult_Havok()
{
	DAT_143863688 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143863688));
	FUN_141c91ef0(&DAT_143863688);
}
}   // namespace f4m_142c00920

// @f4 0x142c00960
namespace f4m_142c00960 {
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
extern void* DAT_143863718;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseUnsupportedCast:HAVOK" (the key of the setting at DAT_143863718)
void DestroyINISetting_bUseUnsupportedCast_HAVOK()
{
	DAT_143863718 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143863718));
	FUN_141c91ef0(&DAT_143863718);
}
}   // namespace f4m_142c00960

// @f4 0x142c009a0
namespace f4m_142c009a0 {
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
extern void* DAT_143863748;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fUnsupportCastLength:HAVOK" (the key of the setting at DAT_143863748)
void DestroyINISetting_fUnsupportCastLength_HAVOK()
{
	DAT_143863748 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143863748));
	FUN_141c91ef0(&DAT_143863748);
}
}   // namespace f4m_142c009a0

// @f4 0x142c009e0
namespace f4m_142c009e0 {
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
extern void* DAT_143863730;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fUnsupportedGravMult:HAVOK" (the key of the setting at DAT_143863730)
void DestroyINISetting_fUnsupportedGravMult_HAVOK()
{
	DAT_143863730 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143863730));
	FUN_141c91ef0(&DAT_143863730);
}
}   // namespace f4m_142c009e0

// @f4 0x142c00a20
namespace f4m_142c00a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465772c0;
void FUN_141b41e60(void *object);

void FUN_142c00a20() { FUN_141b41e60(&DAT_1465772c0); }
}   // namespace f4m_142c00a20

// @f4 0x142c00a30
namespace f4m_142c00a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465772b8;
void FUN_141b41e60(void *object);

void FUN_142c00a30() { FUN_141b41e60(&DAT_1465772b8); }
}   // namespace f4m_142c00a30

// @f4 0x142c00a40
namespace f4m_142c00a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465772c8;
void FUN_141b41e60(void *object);

void FUN_142c00a40() { FUN_141b41e60(&DAT_1465772c8); }
}   // namespace f4m_142c00a40

// @f4 0x142c00a50
namespace f4m_142c00a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465772d0;
void FUN_141b41e60(void *object);

void FUN_142c00a50() { FUN_141b41e60(&DAT_1465772d0); }
}   // namespace f4m_142c00a50

// @f4 0x142c00a60
namespace f4m_142c00a60 {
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
extern void* DAT_1438637d8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void DestroyINISetting_bUseCastFromOffset_Havok()
{
	DAT_1438637d8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438637d8));
	FUN_141c91ef0(&DAT_1438637d8);
}
}   // namespace f4m_142c00a60

// @f4 0x142c00aa0
namespace f4m_142c00aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577398;
void FUN_141b41e60(void *object);

void FUN_142c00aa0() { FUN_141b41e60(&DAT_146577398); }
}   // namespace f4m_142c00aa0

// @f4 0x142c00ab0
namespace f4m_142c00ab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c4a7c0;
extern void* DAT_1465773c8;

void FUN_142c00ab0()
{
    DAT_1465773c8 = &DAT_142c4a7c0;
}
}   // namespace f4m_142c00ab0

// @f4 0x142c00ac0
namespace f4m_142c00ac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c54d40;
extern void* DAT_146577480;

void FUN_142c00ac0()
{
    DAT_146577480 = &DAT_142c54d40;
}
}   // namespace f4m_142c00ac0

// @f4 0x142c00ad0
namespace f4m_142c00ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577710;
void FUN_141b41e60(void *object);

void FUN_142c00ad0() { FUN_141b41e60(&DAT_146577710); }
}   // namespace f4m_142c00ad0

// @f4 0x142c00ae0
namespace f4m_142c00ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577cb0;
void FUN_141b41e60(void *object);

void FUN_142c00ae0() { FUN_141b41e60(&DAT_146577cb0); }
}   // namespace f4m_142c00ae0

// @f4 0x142c00af0
namespace f4m_142c00af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465776f0;
void FUN_141b41e60(void *object);

void FUN_142c00af0() { FUN_141b41e60(&DAT_1465776f0); }
}   // namespace f4m_142c00af0

// @f4 0x142c00b00
namespace f4m_142c00b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577700;
void FUN_141b41e60(void *object);

void FUN_142c00b00() { FUN_141b41e60(&DAT_146577700); }
}   // namespace f4m_142c00b00

// @f4 0x142c00b10
namespace f4m_142c00b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577720;
void FUN_141b41e60(void *object);

void FUN_142c00b10() { FUN_141b41e60(&DAT_146577720); }
}   // namespace f4m_142c00b10

// @f4 0x142c00b20
namespace f4m_142c00b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577730;
void FUN_141b41e60(void *object);

void FUN_142c00b20() { FUN_141b41e60(&DAT_146577730); }
}   // namespace f4m_142c00b20

// @f4 0x142c00b30
namespace f4m_142c00b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577740;
void FUN_141b41e60(void *object);

void FUN_142c00b30() { FUN_141b41e60(&DAT_146577740); }
}   // namespace f4m_142c00b30

// @f4 0x142c00b40
namespace f4m_142c00b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577750;
void FUN_141b41e60(void *object);

void FUN_142c00b40() { FUN_141b41e60(&DAT_146577750); }
}   // namespace f4m_142c00b40

// @f4 0x142c00b50
namespace f4m_142c00b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577770;
void FUN_141b41e60(void *object);

void FUN_142c00b50() { FUN_141b41e60(&DAT_146577770); }
}   // namespace f4m_142c00b50

// @f4 0x142c00b60
namespace f4m_142c00b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577760;
void FUN_141b41e60(void *object);

void FUN_142c00b60() { FUN_141b41e60(&DAT_146577760); }
}   // namespace f4m_142c00b60

// @f4 0x142c00b70
namespace f4m_142c00b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577780;
void FUN_141b41e60(void *object);

void FUN_142c00b70() { FUN_141b41e60(&DAT_146577780); }
}   // namespace f4m_142c00b70

// @f4 0x142c00b80
namespace f4m_142c00b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577790;
void FUN_141b41e60(void *object);

void FUN_142c00b80() { FUN_141b41e60(&DAT_146577790); }
}   // namespace f4m_142c00b80

// @f4 0x142c00b90
namespace f4m_142c00b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777a0;
void FUN_141b41e60(void *object);

void FUN_142c00b90() { FUN_141b41e60(&DAT_1465777a0); }
}   // namespace f4m_142c00b90

// @f4 0x142c00ba0
namespace f4m_142c00ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777b0;
void FUN_141b41e60(void *object);

void FUN_142c00ba0() { FUN_141b41e60(&DAT_1465777b0); }
}   // namespace f4m_142c00ba0

// @f4 0x142c00bb0
namespace f4m_142c00bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777c0;
void FUN_141b41e60(void *object);

void FUN_142c00bb0() { FUN_141b41e60(&DAT_1465777c0); }
}   // namespace f4m_142c00bb0

// @f4 0x142c00bc0
namespace f4m_142c00bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777d0;
void FUN_141b41e60(void *object);

void FUN_142c00bc0() { FUN_141b41e60(&DAT_1465777d0); }
}   // namespace f4m_142c00bc0

// @f4 0x142c00bd0
namespace f4m_142c00bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777e0;
void FUN_141b41e60(void *object);

void FUN_142c00bd0() { FUN_141b41e60(&DAT_1465777e0); }
}   // namespace f4m_142c00bd0

// @f4 0x142c00be0
namespace f4m_142c00be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465777f0;
void FUN_141b41e60(void *object);

void FUN_142c00be0() { FUN_141b41e60(&DAT_1465777f0); }
}   // namespace f4m_142c00be0

// @f4 0x142c00bf0
namespace f4m_142c00bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577800;
void FUN_141b41e60(void *object);

void FUN_142c00bf0() { FUN_141b41e60(&DAT_146577800); }
}   // namespace f4m_142c00bf0

// @f4 0x142c00c00
namespace f4m_142c00c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577810;
void FUN_141b41e60(void *object);

void FUN_142c00c00() { FUN_141b41e60(&DAT_146577810); }
}   // namespace f4m_142c00c00

// @f4 0x142c00c10
namespace f4m_142c00c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577820;
void FUN_141b41e60(void *object);

void FUN_142c00c10() { FUN_141b41e60(&DAT_146577820); }
}   // namespace f4m_142c00c10

// @f4 0x142c00c20
namespace f4m_142c00c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577830;
void FUN_141b41e60(void *object);

void FUN_142c00c20() { FUN_141b41e60(&DAT_146577830); }
}   // namespace f4m_142c00c20

// @f4 0x142c00c30
namespace f4m_142c00c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577840;
void FUN_141b41e60(void *object);

void FUN_142c00c30() { FUN_141b41e60(&DAT_146577840); }
}   // namespace f4m_142c00c30

// @f4 0x142c00c40
namespace f4m_142c00c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577850;
void FUN_141b41e60(void *object);

void FUN_142c00c40() { FUN_141b41e60(&DAT_146577850); }
}   // namespace f4m_142c00c40

// @f4 0x142c00c50
namespace f4m_142c00c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577860;
void FUN_141b41e60(void *object);

void FUN_142c00c50() { FUN_141b41e60(&DAT_146577860); }
}   // namespace f4m_142c00c50

// @f4 0x142c00c60
namespace f4m_142c00c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577880;
void FUN_141b41e60(void *object);

void FUN_142c00c60() { FUN_141b41e60(&DAT_146577880); }
}   // namespace f4m_142c00c60

// @f4 0x142c00c70
namespace f4m_142c00c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577870;
void FUN_141b41e60(void *object);

void FUN_142c00c70() { FUN_141b41e60(&DAT_146577870); }
}   // namespace f4m_142c00c70

// @f4 0x142c00c80
namespace f4m_142c00c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577890;
void FUN_141b41e60(void *object);

void FUN_142c00c80() { FUN_141b41e60(&DAT_146577890); }
}   // namespace f4m_142c00c80

// @f4 0x142c00c90
namespace f4m_142c00c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778a0;
void FUN_141b41e60(void *object);

void FUN_142c00c90() { FUN_141b41e60(&DAT_1465778a0); }
}   // namespace f4m_142c00c90

// @f4 0x142c00ca0
namespace f4m_142c00ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778b0;
void FUN_141b41e60(void *object);

void FUN_142c00ca0() { FUN_141b41e60(&DAT_1465778b0); }
}   // namespace f4m_142c00ca0

// @f4 0x142c00cb0
namespace f4m_142c00cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778c0;
void FUN_141b41e60(void *object);

void FUN_142c00cb0() { FUN_141b41e60(&DAT_1465778c0); }
}   // namespace f4m_142c00cb0

// @f4 0x142c00cc0
namespace f4m_142c00cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778d0;
void FUN_141b41e60(void *object);

void FUN_142c00cc0() { FUN_141b41e60(&DAT_1465778d0); }
}   // namespace f4m_142c00cc0

// @f4 0x142c00cd0
namespace f4m_142c00cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778e0;
void FUN_141b41e60(void *object);

void FUN_142c00cd0() { FUN_141b41e60(&DAT_1465778e0); }
}   // namespace f4m_142c00cd0

// @f4 0x142c00ce0
namespace f4m_142c00ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465778f0;
void FUN_141b41e60(void *object);

void FUN_142c00ce0() { FUN_141b41e60(&DAT_1465778f0); }
}   // namespace f4m_142c00ce0

// @f4 0x142c00cf0
namespace f4m_142c00cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577900;
void FUN_141b41e60(void *object);

void FUN_142c00cf0() { FUN_141b41e60(&DAT_146577900); }
}   // namespace f4m_142c00cf0

// @f4 0x142c00d00
namespace f4m_142c00d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577910;
void FUN_141b41e60(void *object);

void FUN_142c00d00() { FUN_141b41e60(&DAT_146577910); }
}   // namespace f4m_142c00d00

// @f4 0x142c00d10
namespace f4m_142c00d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577920;
void FUN_141b41e60(void *object);

void FUN_142c00d10() { FUN_141b41e60(&DAT_146577920); }
}   // namespace f4m_142c00d10

// @f4 0x142c00d20
namespace f4m_142c00d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577930;
void FUN_141b41e60(void *object);

void FUN_142c00d20() { FUN_141b41e60(&DAT_146577930); }
}   // namespace f4m_142c00d20

// @f4 0x142c00d30
namespace f4m_142c00d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577940;
void FUN_141b41e60(void *object);

void FUN_142c00d30() { FUN_141b41e60(&DAT_146577940); }
}   // namespace f4m_142c00d30

// @f4 0x142c00d40
namespace f4m_142c00d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577950;
void FUN_141b41e60(void *object);

void FUN_142c00d40() { FUN_141b41e60(&DAT_146577950); }
}   // namespace f4m_142c00d40

// @f4 0x142c00d50
namespace f4m_142c00d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577970;
void FUN_141b41e60(void *object);

void FUN_142c00d50() { FUN_141b41e60(&DAT_146577970); }
}   // namespace f4m_142c00d50

// @f4 0x142c00d60
namespace f4m_142c00d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577980;
void FUN_141b41e60(void *object);

void FUN_142c00d60() { FUN_141b41e60(&DAT_146577980); }
}   // namespace f4m_142c00d60

// @f4 0x142c00d70
namespace f4m_142c00d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577960;
void FUN_141b41e60(void *object);

void FUN_142c00d70() { FUN_141b41e60(&DAT_146577960); }
}   // namespace f4m_142c00d70

// @f4 0x142c00d80
namespace f4m_142c00d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779a0;
void FUN_141b41e60(void *object);

void FUN_142c00d80() { FUN_141b41e60(&DAT_1465779a0); }
}   // namespace f4m_142c00d80

// @f4 0x142c00d90
namespace f4m_142c00d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577990;
void FUN_141b41e60(void *object);

void FUN_142c00d90() { FUN_141b41e60(&DAT_146577990); }
}   // namespace f4m_142c00d90

// @f4 0x142c00da0
namespace f4m_142c00da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779b0;
void FUN_141b41e60(void *object);

void FUN_142c00da0() { FUN_141b41e60(&DAT_1465779b0); }
}   // namespace f4m_142c00da0

// @f4 0x142c00db0
namespace f4m_142c00db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779c0;
void FUN_141b41e60(void *object);

void FUN_142c00db0() { FUN_141b41e60(&DAT_1465779c0); }
}   // namespace f4m_142c00db0

// @f4 0x142c00dc0
namespace f4m_142c00dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779d0;
void FUN_141b41e60(void *object);

void FUN_142c00dc0() { FUN_141b41e60(&DAT_1465779d0); }
}   // namespace f4m_142c00dc0

// @f4 0x142c00dd0
namespace f4m_142c00dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779e0;
void FUN_141b41e60(void *object);

void FUN_142c00dd0() { FUN_141b41e60(&DAT_1465779e0); }
}   // namespace f4m_142c00dd0

// @f4 0x142c00de0
namespace f4m_142c00de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1465779f0;
void FUN_141b41e60(void *object);

void FUN_142c00de0() { FUN_141b41e60(&DAT_1465779f0); }
}   // namespace f4m_142c00de0

// @f4 0x142c00df0
namespace f4m_142c00df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a00;
void FUN_141b41e60(void *object);

void FUN_142c00df0() { FUN_141b41e60(&DAT_146577a00); }
}   // namespace f4m_142c00df0

// @f4 0x142c00e00
namespace f4m_142c00e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a10;
void FUN_141b41e60(void *object);

void FUN_142c00e00() { FUN_141b41e60(&DAT_146577a10); }
}   // namespace f4m_142c00e00

// @f4 0x142c00e10
namespace f4m_142c00e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a20;
void FUN_141b41e60(void *object);

void FUN_142c00e10() { FUN_141b41e60(&DAT_146577a20); }
}   // namespace f4m_142c00e10

// @f4 0x142c00e20
namespace f4m_142c00e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a30;
void FUN_141b41e60(void *object);

void FUN_142c00e20() { FUN_141b41e60(&DAT_146577a30); }
}   // namespace f4m_142c00e20

// @f4 0x142c00e30
namespace f4m_142c00e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a50;
void FUN_141b41e60(void *object);

void FUN_142c00e30() { FUN_141b41e60(&DAT_146577a50); }
}   // namespace f4m_142c00e30

// @f4 0x142c00e40
namespace f4m_142c00e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a40;
void FUN_141b41e60(void *object);

void FUN_142c00e40() { FUN_141b41e60(&DAT_146577a40); }
}   // namespace f4m_142c00e40

// @f4 0x142c00e50
namespace f4m_142c00e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a60;
void FUN_141b41e60(void *object);

void FUN_142c00e50() { FUN_141b41e60(&DAT_146577a60); }
}   // namespace f4m_142c00e50

// @f4 0x142c00e60
namespace f4m_142c00e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a70;
void FUN_141b41e60(void *object);

void FUN_142c00e60() { FUN_141b41e60(&DAT_146577a70); }
}   // namespace f4m_142c00e60

// @f4 0x142c00e70
namespace f4m_142c00e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a80;
void FUN_141b41e60(void *object);

void FUN_142c00e70() { FUN_141b41e60(&DAT_146577a80); }
}   // namespace f4m_142c00e70

// @f4 0x142c00e80
namespace f4m_142c00e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577a90;
void FUN_141b41e60(void *object);

void FUN_142c00e80() { FUN_141b41e60(&DAT_146577a90); }
}   // namespace f4m_142c00e80

// @f4 0x142c00e90
namespace f4m_142c00e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577aa0;
void FUN_141b41e60(void *object);

void FUN_142c00e90() { FUN_141b41e60(&DAT_146577aa0); }
}   // namespace f4m_142c00e90

// @f4 0x142c00ea0
namespace f4m_142c00ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ab0;
void FUN_141b41e60(void *object);

void FUN_142c00ea0() { FUN_141b41e60(&DAT_146577ab0); }
}   // namespace f4m_142c00ea0

// @f4 0x142c00eb0
namespace f4m_142c00eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ac0;
void FUN_141b41e60(void *object);

void FUN_142c00eb0() { FUN_141b41e60(&DAT_146577ac0); }
}   // namespace f4m_142c00eb0

// @f4 0x142c00ec0
namespace f4m_142c00ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ad0;
void FUN_141b41e60(void *object);

void FUN_142c00ec0() { FUN_141b41e60(&DAT_146577ad0); }
}   // namespace f4m_142c00ec0

// @f4 0x142c00ed0
namespace f4m_142c00ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ae0;
void FUN_141b41e60(void *object);

void FUN_142c00ed0() { FUN_141b41e60(&DAT_146577ae0); }
}   // namespace f4m_142c00ed0

// @f4 0x142c00ee0
namespace f4m_142c00ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577af0;
void FUN_141b41e60(void *object);

void FUN_142c00ee0() { FUN_141b41e60(&DAT_146577af0); }
}   // namespace f4m_142c00ee0

// @f4 0x142c00ef0
namespace f4m_142c00ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b00;
void FUN_141b41e60(void *object);

void FUN_142c00ef0() { FUN_141b41e60(&DAT_146577b00); }
}   // namespace f4m_142c00ef0

// @f4 0x142c00f00
namespace f4m_142c00f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b10;
void FUN_141b41e60(void *object);

void FUN_142c00f00() { FUN_141b41e60(&DAT_146577b10); }
}   // namespace f4m_142c00f00

// @f4 0x142c00f10
namespace f4m_142c00f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b20;
void FUN_141b41e60(void *object);

void FUN_142c00f10() { FUN_141b41e60(&DAT_146577b20); }
}   // namespace f4m_142c00f10

// @f4 0x142c00f20
namespace f4m_142c00f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b90;
void FUN_141b41e60(void *object);

void FUN_142c00f20() { FUN_141b41e60(&DAT_146577b90); }
}   // namespace f4m_142c00f20

// @f4 0x142c00f30
namespace f4m_142c00f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b30;
void FUN_141b41e60(void *object);

void FUN_142c00f30() { FUN_141b41e60(&DAT_146577b30); }
}   // namespace f4m_142c00f30

// @f4 0x142c00f40
namespace f4m_142c00f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b40;
void FUN_141b41e60(void *object);

void FUN_142c00f40() { FUN_141b41e60(&DAT_146577b40); }
}   // namespace f4m_142c00f40

// @f4 0x142c00f50
namespace f4m_142c00f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b50;
void FUN_141b41e60(void *object);

void FUN_142c00f50() { FUN_141b41e60(&DAT_146577b50); }
}   // namespace f4m_142c00f50

// @f4 0x142c00f60
namespace f4m_142c00f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b60;
void FUN_141b41e60(void *object);

void FUN_142c00f60() { FUN_141b41e60(&DAT_146577b60); }
}   // namespace f4m_142c00f60

// @f4 0x142c00f70
namespace f4m_142c00f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b70;
void FUN_141b41e60(void *object);

void FUN_142c00f70() { FUN_141b41e60(&DAT_146577b70); }
}   // namespace f4m_142c00f70

// @f4 0x142c00f80
namespace f4m_142c00f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577b80;
void FUN_141b41e60(void *object);

void FUN_142c00f80() { FUN_141b41e60(&DAT_146577b80); }
}   // namespace f4m_142c00f80

// @f4 0x142c00f90
namespace f4m_142c00f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577ba0;
void FUN_141b41e60(void *object);

void FUN_142c00f90() { FUN_141b41e60(&DAT_146577ba0); }
}   // namespace f4m_142c00f90

// @f4 0x142c00fa0
namespace f4m_142c00fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577bb0;
void FUN_141b41e60(void *object);

void FUN_142c00fa0() { FUN_141b41e60(&DAT_146577bb0); }
}   // namespace f4m_142c00fa0

// @f4 0x142c00fb0
namespace f4m_142c00fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577bc0;
void FUN_141b41e60(void *object);

void FUN_142c00fb0() { FUN_141b41e60(&DAT_146577bc0); }
}   // namespace f4m_142c00fb0

// @f4 0x142c00fc0
namespace f4m_142c00fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577bd0;
void FUN_141b41e60(void *object);

void FUN_142c00fc0() { FUN_141b41e60(&DAT_146577bd0); }
}   // namespace f4m_142c00fc0

// @f4 0x142c00fd0
namespace f4m_142c00fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577be0;
void FUN_141b41e60(void *object);

void FUN_142c00fd0() { FUN_141b41e60(&DAT_146577be0); }
}   // namespace f4m_142c00fd0

// @f4 0x142c00fe0
namespace f4m_142c00fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577c00;
void FUN_141b41e60(void *object);

void FUN_142c00fe0() { FUN_141b41e60(&DAT_146577c00); }
}   // namespace f4m_142c00fe0

// @f4 0x142c00ff0
namespace f4m_142c00ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_146577bf0;
void FUN_141b41e60(void *object);

void FUN_142c00ff0() { FUN_141b41e60(&DAT_146577bf0); }
}   // namespace f4m_142c00ff0
