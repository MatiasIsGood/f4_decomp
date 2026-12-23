// src/f4staging/f4blk_142bf0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bf2190
namespace f4m_142bf2190 {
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
extern void* DAT_1438066d0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fUIPowerArmorGeometry_TranslateZ:Interface" (the key of the setting at DAT_1438066d0)
void DestroyINISetting_fUIPowerArmorGeometry_TranslateZ_Interface()
{
	DAT_1438066d0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438066d0));
	FUN_141c91ef0(&DAT_1438066d0);
}
}   // namespace f4m_142bf2190

// @f4 0x142bf2290
namespace f4m_142bf2290 {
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
extern void* DAT_1438067c0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at DAT_1438067c0)
void DestroyINISetting_iHUDColorAltWarningR_Interface()
{
	DAT_1438067c0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438067c0));
	FUN_141c91ef0(&DAT_1438067c0);
}
}   // namespace f4m_142bf2290

// @f4 0x142bf22d0
namespace f4m_142bf22d0 {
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
extern void* DAT_143806760;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iHUDColorB:Interface" (the key of the setting at DAT_143806760)
void DestroyINIPrefSetting_iHUDColorB_Interface()
{
	DAT_143806760 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_143806760));
	FUN_141c91ef0(&DAT_143806760);
}
}   // namespace f4m_142bf22d0

// @f4 0x142bf2310
namespace f4m_142bf2310 {
class INIPrefSettingCollection;

// src: RTTI
template <class Collection>
class SettingT
{
public:
    // Only installs the vtable.
    SettingT() {}
    virtual void unk00();
};

struct Collection_142bf2310
{
    virtual void unk00();
    virtual void unk01();
    virtual void Add(SettingT<INIPrefSettingCollection>* setting); // slot 2
};

extern SettingT<INIPrefSettingCollection> DAT_143806748;
extern Collection_142bf2310*              DAT_145b5be58;

void FUN_14010a0a0();
void FUN_141c91ef0(SettingT<INIPrefSettingCollection>* setting);

// Start-up initialiser: constructs the setting and adds it to the INI preference collection.
void FUN_142bf2310()
{
    DAT_143806748.SettingT<INIPrefSettingCollection>::SettingT();
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_143806748);
    FUN_141c91ef0(&DAT_143806748);
}
}   // namespace f4m_142bf2310

// @f4 0x142bf2350
namespace f4m_142bf2350 {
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
extern void* DAT_143806730;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iHUDColorR:Interface" (the key of the setting at DAT_143806730)
void DestroyINIPrefSetting_iHUDColorR_Interface()
{
	DAT_143806730 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_143806730));
	FUN_141c91ef0(&DAT_143806730);
}
}   // namespace f4m_142bf2350

// @f4 0x142bf2410
namespace f4m_142bf2410 {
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
extern void* DAT_143806778;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at DAT_143806778)
void DestroyINISetting_iHUDColorWarningR_Interface()
{
	DAT_143806778 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143806778));
	FUN_141c91ef0(&DAT_143806778);
}
}   // namespace f4m_142bf2410

// @f4 0x142bf2490
namespace f4m_142bf2490 {
class Setting;

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* DAT_1458e1030;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_1400240b0();
        DAT_1458e1030->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The game setting "iHUDElementDisplayTimeShort".
extern SettingT<GameSettingCollection> DAT_143806880;

// Exit-time destructor of the game setting "iHUDElementDisplayTimeShort".  src: STRING "iHUDElementDisplayTimeShort" (the setting's key)
void DestroyGameSetting_iHUDElementDisplayTimeShort()
{
    DAT_143806880.~SettingT();
}
}   // namespace f4m_142bf2490

// @f4 0x142bf2590
namespace f4m_142bf2590 {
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
void DestroyNiPtrArray_142bf2590() {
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
}   // namespace f4m_142bf2590

// @f4 0x142bf25f0
namespace f4m_142bf25f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf25f0()
{
}
}   // namespace f4m_142bf25f0

// @f4 0x142bf2600
namespace f4m_142bf2600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf2600()
{
}
}   // namespace f4m_142bf2600

// @f4 0x142bf2610
namespace f4m_142bf2610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf2610()
{
}
}   // namespace f4m_142bf2610

// @f4 0x142bf2620
namespace f4m_142bf2620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf2620()
{
}
}   // namespace f4m_142bf2620

// @f4 0x142bf2630
namespace f4m_142bf2630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf2630()
{
}
}   // namespace f4m_142bf2630

// @f4 0x142bf2640
namespace f4m_142bf2640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143807fc0;
void FUN_1412934d0(void *object);

void FUN_142bf2640() { FUN_1412934d0(&DAT_143807fc0); }
}   // namespace f4m_142bf2640
