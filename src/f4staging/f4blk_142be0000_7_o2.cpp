// src/f4staging/f4blk_142be0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142be7020
namespace f4m_142be7020 {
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
extern void* DAT_14379b710;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerYOffset:Animation" (the key of the setting at DAT_14379b710)
void DestroyINISetting_fControllerYOffset_Animation()
{
	DAT_14379b710 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b710));
	FUN_141c91ef0(&DAT_14379b710);
}
}   // namespace f4m_142be7020

// @f4 0x142be7060
namespace f4m_142be7060 {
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
extern void* DAT_14379b6c8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fControllerYSpeed:Animation" (the key of the setting at DAT_14379b6c8)
void DestroyINISetting_fControllerYSpeed_Animation()
{
	DAT_14379b6c8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b6c8));
	FUN_141c91ef0(&DAT_14379b6c8);
}
}   // namespace f4m_142be7060

// @f4 0x142be70a0
namespace f4m_142be70a0 {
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
extern void* DAT_14379b5a8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDirectionDeadZone" (the key of the setting at DAT_14379b5a8)
void DestroyINISetting_fDirectionDeadZone()
{
	DAT_14379b5a8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b5a8));
	FUN_141c91ef0(&DAT_14379b5a8);
}
}   // namespace f4m_142be70a0

// @f4 0x142be70e0
namespace f4m_142be70e0 {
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
extern void* DAT_14379b668;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fDirectionSmoothedAcceleration:Animation" (the key of the setting at DAT_14379b668)
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation()
{
	DAT_14379b668 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b668));
	FUN_141c91ef0(&DAT_14379b668);
}
}   // namespace f4m_142be70e0

// @f4 0x142be7120
namespace f4m_142be7120 {
// A static INI setting: only its vtable pointer is touched here.
struct Setting {
    const void* const* vtable;
};

// src: RTTI (the vtable stored in the singleton is INISettingCollection's)
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

extern INISettingCollection* DAT_145edb528;
extern Setting DAT_14379b650;
extern const void* DAT_142c4a930[];

// Destroys the static setting at exit: restores its SettingT<INISettingCollection> vtable, removes it from the
// INI setting collection and runs the base Setting destructor.
void FUN_142be7120()
{
    DAT_14379b650.vtable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->RemoveSetting(&DAT_14379b650);
    FUN_141c91ef0(&DAT_14379b650);
}
}   // namespace f4m_142be7120

// @f4 0x142be7160
namespace f4m_142be7160 {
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
extern void* DAT_14379b638;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPlayerFirstSpeedBlendOutTime:Animation" (the key of the setting at DAT_14379b638)
void DestroyINISetting_fPlayerFirstSpeedBlendOutTime_Animation()
{
	DAT_14379b638 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b638));
	FUN_141c91ef0(&DAT_14379b638);
}
}   // namespace f4m_142be7160

// @f4 0x142be71a0
namespace f4m_142be71a0 {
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
extern void* DAT_14379b620;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at DAT_14379b620)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	DAT_14379b620 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b620));
	FUN_141c91ef0(&DAT_14379b620);
}
}   // namespace f4m_142be71a0

// @f4 0x142be71e0
namespace f4m_142be71e0 {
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
extern void* DAT_14379b608;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at DAT_14379b608)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxSpeed_Animation()
{
	DAT_14379b608 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b608));
	FUN_141c91ef0(&DAT_14379b608);
}
}   // namespace f4m_142be71e0

// @f4 0x142be7220
namespace f4m_142be7220 {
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
extern void* DAT_14379b5f0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fRotationSpeedBlendOutTime:Animation" (the key of the setting at DAT_14379b5f0)
void DestroyINISetting_fRotationSpeedBlendOutTime_Animation()
{
	DAT_14379b5f0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b5f0));
	FUN_141c91ef0(&DAT_14379b5f0);
}
}   // namespace f4m_142be7220

// @f4 0x142be7260
namespace f4m_142be7260 {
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
extern void* DAT_14379b5d8;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at DAT_14379b5d8)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	DAT_14379b5d8 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b5d8));
	FUN_141c91ef0(&DAT_14379b5d8);
}
}   // namespace f4m_142be7260

// @f4 0x142be72a0
namespace f4m_142be72a0 {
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
extern void* DAT_14379b5c0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at DAT_14379b5c0)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation()
{
	DAT_14379b5c0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_14379b5c0));
	FUN_141c91ef0(&DAT_14379b5c0);
}
}   // namespace f4m_142be72a0

// @f4 0x142be72e0
namespace f4m_142be72e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad49d0;
void FUN_141b41e60(void *object);

void FUN_142be72e0() { FUN_141b41e60(&DAT_145ad49d0); }
}   // namespace f4m_142be72e0

// @f4 0x142be72f0
namespace f4m_142be72f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad49e8;
void FUN_140f66370(void *object);

void FUN_142be72f0() { FUN_140f66370(&DAT_145ad49e8); }
}   // namespace f4m_142be72f0

// @f4 0x142be7300
namespace f4m_142be7300 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be7300() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be7300

// @f4 0x142be73e0
namespace f4m_142be73e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14379b838;
void FUN_140173ae0(void *object);

void FUN_142be73e0() { FUN_140173ae0(&DAT_14379b838); }
}   // namespace f4m_142be73e0

// @f4 0x142be73f0
namespace f4m_142be73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad6248;
void FUN_141b41e60(void *object);

void FUN_142be73f0() { FUN_141b41e60(&DAT_145ad6248); }
}   // namespace f4m_142be73f0

// @f4 0x142be7400
namespace f4m_142be7400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6590;

void FUN_142be7400()
{
    DAT_145ad6590 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7400

// @f4 0x142be7410
namespace f4m_142be7410 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65d8;

void FUN_142be7410()
{
    DAT_145ad65d8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7410

// @f4 0x142be7420
namespace f4m_142be7420 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65a8;

void FUN_142be7420()
{
    DAT_145ad65a8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7420

// @f4 0x142be7430
namespace f4m_142be7430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65b0;

void FUN_142be7430()
{
    DAT_145ad65b0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7430

// @f4 0x142be7440
namespace f4m_142be7440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65b8;

void FUN_142be7440()
{
    DAT_145ad65b8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7440

// @f4 0x142be7450
namespace f4m_142be7450 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65c0;

void FUN_142be7450()
{
    DAT_145ad65c0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7450

// @f4 0x142be7460
namespace f4m_142be7460 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65c8;

void FUN_142be7460()
{
    DAT_145ad65c8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7460

// @f4 0x142be7470
namespace f4m_142be7470 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65a0;

void FUN_142be7470()
{
    DAT_145ad65a0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7470

// @f4 0x142be74c0
namespace f4m_142be74c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65e8;

void FUN_142be74c0()
{
    DAT_145ad65e8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74c0

// @f4 0x142be74d0
namespace f4m_142be74d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65f8;

void FUN_142be74d0()
{
    DAT_145ad65f8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74d0

// @f4 0x142be74e0
namespace f4m_142be74e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65e0;

void FUN_142be74e0()
{
    DAT_145ad65e0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74e0

// @f4 0x142be74f0
namespace f4m_142be74f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6438;

void FUN_142be74f0()
{
    DAT_145ad6438 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be74f0

// @f4 0x142be7500
namespace f4m_142be7500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6488;

void FUN_142be7500()
{
    DAT_145ad6488 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7500

// @f4 0x142be7510
namespace f4m_142be7510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6480;

void FUN_142be7510()
{
    DAT_145ad6480 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7510

// @f4 0x142be7520
namespace f4m_142be7520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6538;

void FUN_142be7520()
{
    DAT_145ad6538 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7520

// @f4 0x142be7530
namespace f4m_142be7530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6540;

void FUN_142be7530()
{
    DAT_145ad6540 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7530

// @f4 0x142be7540
namespace f4m_142be7540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6530;

void FUN_142be7540()
{
    DAT_145ad6530 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7540

// @f4 0x142be7550
namespace f4m_142be7550 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6478;

void FUN_142be7550()
{
    DAT_145ad6478 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7550

// @f4 0x142be7560
namespace f4m_142be7560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6500;

void FUN_142be7560()
{
    DAT_145ad6500 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7560

// @f4 0x142be7570
namespace f4m_142be7570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64f8;

void FUN_142be7570()
{
    DAT_145ad64f8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7570

// @f4 0x142be7580
namespace f4m_142be7580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6310;

void FUN_142be7580()
{
    DAT_145ad6310 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7580

// @f4 0x142be7590
namespace f4m_142be7590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63f8;

void FUN_142be7590()
{
    DAT_145ad63f8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7590

// @f4 0x142be75a0
namespace f4m_142be75a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6400;

void FUN_142be75a0()
{
    DAT_145ad6400 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75a0

// @f4 0x142be75b0
namespace f4m_142be75b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6658;

void FUN_142be75b0()
{
    DAT_145ad6658 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75b0

// @f4 0x142be75c0
namespace f4m_142be75c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6298;

void FUN_142be75c0()
{
    DAT_145ad6298 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75c0

// @f4 0x142be75d0
namespace f4m_142be75d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6290;

void FUN_142be75d0()
{
    DAT_145ad6290 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75d0

// @f4 0x142be75e0
namespace f4m_142be75e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6288;

void FUN_142be75e0()
{
    DAT_145ad6288 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75e0

// @f4 0x142be75f0
namespace f4m_142be75f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6688;

void FUN_142be75f0()
{
    DAT_145ad6688 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be75f0

// @f4 0x142be7600
namespace f4m_142be7600 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6698;

void FUN_142be7600()
{
    DAT_145ad6698 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7600

// @f4 0x142be7610
namespace f4m_142be7610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66a8;

void FUN_142be7610()
{
    DAT_145ad66a8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7610

// @f4 0x142be7620
namespace f4m_142be7620 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6690;

void FUN_142be7620()
{
    DAT_145ad6690 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7620

// @f4 0x142be7630
namespace f4m_142be7630 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6328;

void FUN_142be7630()
{
    DAT_145ad6328 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7630

// @f4 0x142be7640
namespace f4m_142be7640 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6338;

void FUN_142be7640()
{
    DAT_145ad6338 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7640

// @f4 0x142be7650
namespace f4m_142be7650 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63e8;

void FUN_142be7650()
{
    DAT_145ad63e8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7650

// @f4 0x142be7660
namespace f4m_142be7660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63f0;

void FUN_142be7660()
{
    DAT_145ad63f0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7660

// @f4 0x142be7670
namespace f4m_142be7670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6408;

void FUN_142be7670()
{
    DAT_145ad6408 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7670

// @f4 0x142be7680
namespace f4m_142be7680 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6410;

void FUN_142be7680()
{
    DAT_145ad6410 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7680

// @f4 0x142be7690
namespace f4m_142be7690 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62f8;

void FUN_142be7690()
{
    DAT_145ad62f8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7690

// @f4 0x142be76a0
namespace f4m_142be76a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6300;

void FUN_142be76a0()
{
    DAT_145ad6300 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76a0

// @f4 0x142be76b0
namespace f4m_142be76b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6460;

void FUN_142be76b0()
{
    DAT_145ad6460 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76b0

// @f4 0x142be76c0
namespace f4m_142be76c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6320;

void FUN_142be76c0()
{
    DAT_145ad6320 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76c0

// @f4 0x142be76d0
namespace f4m_142be76d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6330;

void FUN_142be76d0()
{
    DAT_145ad6330 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76d0

// @f4 0x142be76e0
namespace f4m_142be76e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6618;

void FUN_142be76e0()
{
    DAT_145ad6618 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76e0

// @f4 0x142be76f0
namespace f4m_142be76f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6628;

void FUN_142be76f0()
{
    DAT_145ad6628 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be76f0

// @f4 0x142be7700
namespace f4m_142be7700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6468;

void FUN_142be7700()
{
    DAT_145ad6468 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7700

// @f4 0x142be7710
namespace f4m_142be7710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6430;

void FUN_142be7710()
{
    DAT_145ad6430 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7710

// @f4 0x142be7720
namespace f4m_142be7720 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6710;

void FUN_142be7720()
{
    DAT_145ad6710 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7720

// @f4 0x142be7730
namespace f4m_142be7730 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6528;

void FUN_142be7730()
{
    DAT_145ad6528 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7730

// @f4 0x142be7740
namespace f4m_142be7740 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64d0;

void FUN_142be7740()
{
    DAT_145ad64d0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7740

// @f4 0x142be7750
namespace f4m_142be7750 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6510;

void FUN_142be7750()
{
    DAT_145ad6510 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7750

// @f4 0x142be7760
namespace f4m_142be7760 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64e0;

void FUN_142be7760()
{
    DAT_145ad64e0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7760

// @f4 0x142be7770
namespace f4m_142be7770 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6700;

void FUN_142be7770()
{
    DAT_145ad6700 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7770

// @f4 0x142be7780
namespace f4m_142be7780 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66d0;

void FUN_142be7780()
{
    DAT_145ad66d0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7780

// @f4 0x142be7790
namespace f4m_142be7790 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64c8;

void FUN_142be7790()
{
    DAT_145ad64c8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7790

// @f4 0x142be77a0
namespace f4m_142be77a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6508;

void FUN_142be77a0()
{
    DAT_145ad6508 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77a0

// @f4 0x142be77b0
namespace f4m_142be77b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64d8;

void FUN_142be77b0()
{
    DAT_145ad64d8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77b0

// @f4 0x142be77c0
namespace f4m_142be77c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6420;

void FUN_142be77c0()
{
    DAT_145ad6420 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77c0

// @f4 0x142be77d0
namespace f4m_142be77d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6670;

void FUN_142be77d0()
{
    DAT_145ad6670 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77d0

// @f4 0x142be77e0
namespace f4m_142be77e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63b8;

void FUN_142be77e0()
{
    DAT_145ad63b8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77e0

// @f4 0x142be77f0
namespace f4m_142be77f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63b0;

void FUN_142be77f0()
{
    DAT_145ad63b0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be77f0

// @f4 0x142be7800
namespace f4m_142be7800 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63c0;

void FUN_142be7800()
{
    DAT_145ad63c0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7800

// @f4 0x142be7810
namespace f4m_142be7810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63a8;

void FUN_142be7810()
{
    DAT_145ad63a8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7810

// @f4 0x142be7820
namespace f4m_142be7820 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63c8;

void FUN_142be7820()
{
    DAT_145ad63c8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7820

// @f4 0x142be7830
namespace f4m_142be7830 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63d0;

void FUN_142be7830()
{
    DAT_145ad63d0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7830

// @f4 0x142be7840
namespace f4m_142be7840 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6370;

void FUN_142be7840()
{
    DAT_145ad6370 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7840

// @f4 0x142be7850
namespace f4m_142be7850 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6378;

void FUN_142be7850()
{
    DAT_145ad6378 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7850

// @f4 0x142be7860
namespace f4m_142be7860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63a0;

void FUN_142be7860()
{
    DAT_145ad63a0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7860

// @f4 0x142be7870
namespace f4m_142be7870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6398;

void FUN_142be7870()
{
    DAT_145ad6398 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7870

// @f4 0x142be7880
namespace f4m_142be7880 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6380;

void FUN_142be7880()
{
    DAT_145ad6380 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7880

// @f4 0x142be7890
namespace f4m_142be7890 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6390;

void FUN_142be7890()
{
    DAT_145ad6390 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7890

// @f4 0x142be78a0
namespace f4m_142be78a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6368;

void FUN_142be78a0()
{
    DAT_145ad6368 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78a0

// @f4 0x142be78b0
namespace f4m_142be78b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64b0;

void FUN_142be78b0()
{
    DAT_145ad64b0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78b0

// @f4 0x142be78c0
namespace f4m_142be78c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64a8;

void FUN_142be78c0()
{
    DAT_145ad64a8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78c0

// @f4 0x142be78d0
namespace f4m_142be78d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63e0;

void FUN_142be78d0()
{
    DAT_145ad63e0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78d0

// @f4 0x142be78e0
namespace f4m_142be78e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad63d8;

void FUN_142be78e0()
{
    DAT_145ad63d8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78e0

// @f4 0x142be78f0
namespace f4m_142be78f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6640;

void FUN_142be78f0()
{
    DAT_145ad6640 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be78f0

// @f4 0x142be7900
namespace f4m_142be7900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6638;

void FUN_142be7900()
{
    DAT_145ad6638 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7900

// @f4 0x142be7910
namespace f4m_142be7910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6308;

void FUN_142be7910()
{
    DAT_145ad6308 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7910

// @f4 0x142be7920
namespace f4m_142be7920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6668;

void FUN_142be7920()
{
    DAT_145ad6668 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7920

// @f4 0x142be7930
namespace f4m_142be7930 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6520;

void FUN_142be7930()
{
    DAT_145ad6520 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7930

// @f4 0x142be7940
namespace f4m_142be7940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6648;

void FUN_142be7940()
{
    DAT_145ad6648 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7940

// @f4 0x142be7950
namespace f4m_142be7950 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6418;

void FUN_142be7950()
{
    DAT_145ad6418 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7950

// @f4 0x142be7960
namespace f4m_142be7960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6518;

void FUN_142be7960()
{
    DAT_145ad6518 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7960

// @f4 0x142be7970
namespace f4m_142be7970 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6360;

void FUN_142be7970()
{
    DAT_145ad6360 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7970

// @f4 0x142be7980
namespace f4m_142be7980 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6450;

void FUN_142be7980()
{
    DAT_145ad6450 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7980

// @f4 0x142be7990
namespace f4m_142be7990 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6448;

void FUN_142be7990()
{
    DAT_145ad6448 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7990

// @f4 0x142be79a0
namespace f4m_142be79a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66e0;

void FUN_142be79a0()
{
    DAT_145ad66e0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79a0

// @f4 0x142be79b0
namespace f4m_142be79b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66e8;

void FUN_142be79b0()
{
    DAT_145ad66e8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79b0

// @f4 0x142be79c0
namespace f4m_142be79c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62c0;

void FUN_142be79c0()
{
    DAT_145ad62c0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79c0

// @f4 0x142be79d0
namespace f4m_142be79d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62a8;

void FUN_142be79d0()
{
    DAT_145ad62a8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79d0

// @f4 0x142be79e0
namespace f4m_142be79e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6600;

void FUN_142be79e0()
{
    DAT_145ad6600 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79e0

// @f4 0x142be79f0
namespace f4m_142be79f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6470;

void FUN_142be79f0()
{
    DAT_145ad6470 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be79f0

// @f4 0x142be7a00
namespace f4m_142be7a00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64c0;

void FUN_142be7a00()
{
    DAT_145ad64c0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a00

// @f4 0x142be7a10
namespace f4m_142be7a10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6548;

void FUN_142be7a10()
{
    DAT_145ad6548 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a10

// @f4 0x142be7a20
namespace f4m_142be7a20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6550;

void FUN_142be7a20()
{
    DAT_145ad6550 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a20

// @f4 0x142be7a30
namespace f4m_142be7a30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66b0;

void FUN_142be7a30()
{
    DAT_145ad66b0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a30

// @f4 0x142be7a40
namespace f4m_142be7a40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6458;

void FUN_142be7a40()
{
    DAT_145ad6458 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a40

// @f4 0x142be7a50
namespace f4m_142be7a50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6650;

void FUN_142be7a50()
{
    DAT_145ad6650 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a50

// @f4 0x142be7a60
namespace f4m_142be7a60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6428;

void FUN_142be7a60()
{
    DAT_145ad6428 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a60

// @f4 0x142be7a70
namespace f4m_142be7a70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6660;

void FUN_142be7a70()
{
    DAT_145ad6660 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a70

// @f4 0x142be7a80
namespace f4m_142be7a80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6560;

void FUN_142be7a80()
{
    DAT_145ad6560 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a80

// @f4 0x142be7a90
namespace f4m_142be7a90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6558;

void FUN_142be7a90()
{
    DAT_145ad6558 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7a90

// @f4 0x142be7aa0
namespace f4m_142be7aa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6350;

void FUN_142be7aa0()
{
    DAT_145ad6350 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7aa0

// @f4 0x142be7ab0
namespace f4m_142be7ab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6340;

void FUN_142be7ab0()
{
    DAT_145ad6340 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ab0

// @f4 0x142be7ac0
namespace f4m_142be7ac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6708;

void FUN_142be7ac0()
{
    DAT_145ad6708 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ac0

// @f4 0x142be7ad0
namespace f4m_142be7ad0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6358;

void FUN_142be7ad0()
{
    DAT_145ad6358 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ad0

// @f4 0x142be7ae0
namespace f4m_142be7ae0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6348;

void FUN_142be7ae0()
{
    DAT_145ad6348 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ae0

// @f4 0x142be7af0
namespace f4m_142be7af0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64b8;

void FUN_142be7af0()
{
    DAT_145ad64b8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7af0

// @f4 0x142be7b00
namespace f4m_142be7b00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62a0;

void FUN_142be7b00()
{
    DAT_145ad62a0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b00

// @f4 0x142be7b10
namespace f4m_142be7b10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6608;

void FUN_142be7b10()
{
    DAT_145ad6608 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b10

// @f4 0x142be7b20
namespace f4m_142be7b20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64a0;

void FUN_142be7b20()
{
    DAT_145ad64a0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b20

// @f4 0x142be7b30
namespace f4m_142be7b30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6498;

void FUN_142be7b30()
{
    DAT_145ad6498 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b30

// @f4 0x142be7b40
namespace f4m_142be7b40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62c8;

void FUN_142be7b40()
{
    DAT_145ad62c8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b40

// @f4 0x142be7b50
namespace f4m_142be7b50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62b0;

void FUN_142be7b50()
{
    DAT_145ad62b0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b50

// @f4 0x142be7b60
namespace f4m_142be7b60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66d8;

void FUN_142be7b60()
{
    DAT_145ad66d8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b60

// @f4 0x142be7b70
namespace f4m_142be7b70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6318;

void FUN_142be7b70()
{
    DAT_145ad6318 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b70

// @f4 0x142be7b80
namespace f4m_142be7b80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64e8;

void FUN_142be7b80()
{
    DAT_145ad64e8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b80

// @f4 0x142be7b90
namespace f4m_142be7b90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66c8;

void FUN_142be7b90()
{
    DAT_145ad66c8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7b90

// @f4 0x142be7ba0
namespace f4m_142be7ba0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad64f0;

void FUN_142be7ba0()
{
    DAT_145ad64f0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ba0

// @f4 0x142be7bb0
namespace f4m_142be7bb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6440;

void FUN_142be7bb0()
{
    DAT_145ad6440 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bb0

// @f4 0x142be7bc0
namespace f4m_142be7bc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66f0;

void FUN_142be7bc0()
{
    DAT_145ad66f0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bc0

// @f4 0x142be7bd0
namespace f4m_142be7bd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66f8;

void FUN_142be7bd0()
{
    DAT_145ad66f8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bd0

// @f4 0x142be7be0
namespace f4m_142be7be0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6610;

void FUN_142be7be0()
{
    DAT_145ad6610 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7be0

// @f4 0x142be7bf0
namespace f4m_142be7bf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6620;

void FUN_142be7bf0()
{
    DAT_145ad6620 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7bf0

// @f4 0x142be7c00
namespace f4m_142be7c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6630;

void FUN_142be7c00()
{
    DAT_145ad6630 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c00

// @f4 0x142be7c10
namespace f4m_142be7c10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6718;

void FUN_142be7c10()
{
    DAT_145ad6718 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c10

// @f4 0x142be7c20
namespace f4m_142be7c20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6680;

void FUN_142be7c20()
{
    DAT_145ad6680 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c20

// @f4 0x142be7c30
namespace f4m_142be7c30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6678;

void FUN_142be7c30()
{
    DAT_145ad6678 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c30

// @f4 0x142be7c40
namespace f4m_142be7c40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62d0;

void FUN_142be7c40()
{
    DAT_145ad62d0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c40

// @f4 0x142be7c50
namespace f4m_142be7c50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62b8;

void FUN_142be7c50()
{
    DAT_145ad62b8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c50

// @f4 0x142be7c60
namespace f4m_142be7c60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66b8;

void FUN_142be7c60()
{
    DAT_145ad66b8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c60

// @f4 0x142be7c70
namespace f4m_142be7c70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62d8;

void FUN_142be7c70()
{
    DAT_145ad62d8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c70

// @f4 0x142be7c80
namespace f4m_142be7c80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62e0;

void FUN_142be7c80()
{
    DAT_145ad62e0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c80

// @f4 0x142be7c90
namespace f4m_142be7c90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad66c0;

void FUN_142be7c90()
{
    DAT_145ad66c0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7c90

// @f4 0x142be7ca0
namespace f4m_142be7ca0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62e8;

void FUN_142be7ca0()
{
    DAT_145ad62e8 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ca0

// @f4 0x142be7cb0
namespace f4m_142be7cb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad62f0;

void FUN_142be7cb0()
{
    DAT_145ad62f0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cb0

// @f4 0x142be7cc0
namespace f4m_142be7cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6278;

void FUN_142be7cc0()
{
    DAT_145ad6278 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cc0

// @f4 0x142be7cd0
namespace f4m_142be7cd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6568;

void FUN_142be7cd0()
{
    DAT_145ad6568 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cd0

// @f4 0x142be7ce0
namespace f4m_142be7ce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65d0;

void FUN_142be7ce0()
{
    DAT_145ad65d0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7ce0

// @f4 0x142be7cf0
namespace f4m_142be7cf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6580;

void FUN_142be7cf0()
{
    DAT_145ad6580 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7cf0

// @f4 0x142be7d00
namespace f4m_142be7d00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6578;

void FUN_142be7d00()
{
    DAT_145ad6578 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d00

// @f4 0x142be7d50
namespace f4m_142be7d50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6588;

void FUN_142be7d50()
{
    DAT_145ad6588 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d50

// @f4 0x142be7d60
namespace f4m_142be7d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad65f0;

void FUN_142be7d60()
{
    DAT_145ad65f0 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d60

// @f4 0x142be7d70
namespace f4m_142be7d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d4cbf8;
extern void* DAT_145ad6570;

void FUN_142be7d70()
{
    DAT_145ad6570 = &DAT_142d4cbf8;
}
}   // namespace f4m_142be7d70

// @f4 0x142be7d80
namespace f4m_142be7d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7d80()
{
}
}   // namespace f4m_142be7d80

// @f4 0x142be7d90
namespace f4m_142be7d90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7d90()
{
}
}   // namespace f4m_142be7d90

// @f4 0x142be7da0
namespace f4m_142be7da0 {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    long references;
};

struct ReferenceSlot
{
    RefObject* object;
    uint64_t state;
};

extern ReferenceSlot DAT_1438cd038[0x200000];

void FUN_142be7da0()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        RefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
    while (--remaining >= 0);
}
}   // namespace f4m_142be7da0

// @f4 0x142be7e00
namespace f4m_142be7e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7e00()
{
}
}   // namespace f4m_142be7e00

// @f4 0x142be7e10
namespace f4m_142be7e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7e10()
{
}
}   // namespace f4m_142be7e10

// @f4 0x142be7e20
namespace f4m_142be7e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7e20()
{
}
}   // namespace f4m_142be7e20

// @f4 0x142be7e30
namespace f4m_142be7e30 {
// Exit-time teardown of the global handle table (0x200000 entries): releases each entry's reference, last entry
// first, deleting objects whose handle reference count drops to zero.

class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08 (low 10 bits: references)
};

struct HandleEntry
{
	void Release()
	{
		BSHandleRefObject* held = object;
		if (held && (_InterlockedDecrement(&held->refCount) & 0x3FF) == 0)
			held->DeleteThis();
	}

	BSHandleRefObject* object;  // 00
	uint64_t unk08;             // 08
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142be7e30()
{
	int32_t i = 0x1FFFFF;
	HandleEntry* entry = &DAT_1438cd038[0x200000];
	for (; i >= 0; --i) {
		--entry;
		entry->Release();
	}
}
}   // namespace f4m_142be7e30

// @f4 0x142be7e90
namespace f4m_142be7e90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7e90()
{
}
}   // namespace f4m_142be7e90

// @f4 0x142be7ea0
namespace f4m_142be7ea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7ea0()
{
}
}   // namespace f4m_142be7ea0

// @f4 0x142be7eb0
namespace f4m_142be7eb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7eb0()
{
}
}   // namespace f4m_142be7eb0

// @f4 0x142be7ec0
namespace f4m_142be7ec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142be7ec0()
{
}
}   // namespace f4m_142be7ec0

// @f4 0x142be7ed0
namespace f4m_142be7ed0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

extern BSFixedString DAT_145ad67b0[36];

void FUN_142be7ed0()
{
    BSFixedString* p = DAT_145ad67b0 + 36;
    for (int i = 35; i >= 0; --i)
    {
        --p;
        p->~BSFixedString();
    }
}
}   // namespace f4m_142be7ed0

// @f4 0x142be7f10
namespace f4m_142be7f10 {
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
extern void* DAT_1437b0248;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bUseContoursToControlSpeeds:Animation" (the key of the setting at DAT_1437b0248)
void DestroyINISetting_bUseContoursToControlSpeeds_Animation()
{
	DAT_1437b0248 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1437b0248));
	FUN_141c91ef0(&DAT_1437b0248);
}
}   // namespace f4m_142be7f10

// @f4 0x142be7f50
namespace f4m_142be7f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad68f0;
void FUN_141b41e60(void *object);

void FUN_142be7f50() { FUN_141b41e60(&DAT_145ad68f0); }
}   // namespace f4m_142be7f50

// @f4 0x142be7f60
namespace f4m_142be7f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* DAT_145ad6a40;

void FUN_142be7f60()
{
    DAT_145ad6a40 = &DAT_142ce9a90;
}
}   // namespace f4m_142be7f60

// @f4 0x142be7f70
namespace f4m_142be7f70 {
// A handle-table slot: the object it points at; slots are 16 bytes apart.
struct HandleEntry {
    void* object;
    uint64_t pad08;
};

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct RefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t refCount;
};

extern HandleEntry DAT_1458cd038[];

// Releases every object still held by the global handle table.
void FUN_142be7f70()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = DAT_1458cd038;
    for (; i >= 0; --i)
    {
        --slot;
        RefObject* object = (RefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->refCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142be7f70
