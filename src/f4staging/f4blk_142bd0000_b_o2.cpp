// src/f4staging/f4blk_142bd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x142bdb1f0
namespace f4m_142bdb1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa4690;
void FUN_140d46ae0(void *object);

void FUN_142bdb1f0() { FUN_140d46ae0(&DAT_145aa4690); }
}   // namespace f4m_142bdb1f0

// @f4 0x142bdb200
namespace f4m_142bdb200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c55790;
extern void* DAT_14378f2a0;

void FUN_142bdb200()
{
    DAT_14378f2a0 = &DAT_142c55790;
}
}   // namespace f4m_142bdb200

// @f4 0x142bdb350
namespace f4m_142bdb350 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class PlayerCharacter : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<PlayerCharacter> pPlayer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bdb350()
{
    pPlayer.~NiPointer<PlayerCharacter>();
}
}   // namespace f4m_142bdb350

// @f4 0x142bdb440
namespace f4m_142bdb440 {
struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PathManagerPositionPlayerAdapter :
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>
{
};
extern PathManagerPositionPlayerAdapter DAT_14378f2a8;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void FUN_142bdb440()
{
    DAT_14378f2a8.PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
}
}   // namespace f4m_142bdb440

// @f4 0x142bdb510
namespace f4m_142bdb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa42f8;
void FUN_141b41e60(void *object);

void FUN_142bdb510() { FUN_141b41e60(&DAT_145aa42f8); }
}   // namespace f4m_142bdb510

// @f4 0x142bdb520
namespace f4m_142bdb520 {
class Setting;

// src: RTTI (RegSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class RegSettingCollection
{
public:
	virtual ~RegSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern RegSettingCollection* DAT_14609bdc0;
extern void* DAT_14378f150;
extern unsigned char DAT_142d3d260[];
void FUN_140d4d290();
void FUN_141c91ef0(void* apSetting);

// src: STRING "sBasePath" (the key of the setting at DAT_14378f150)
void DestroyRegSetting_sBasePath()
{
	DAT_14378f150 = DAT_142d3d260;
	FUN_140d4d290();
	DAT_14609bdc0->Remove(reinterpret_cast<Setting*>(&DAT_14378f150));
	FUN_141c91ef0(&DAT_14378f150);
}
}   // namespace f4m_142bdb520

// @f4 0x142bdb620
namespace f4m_142bdb620 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sCellResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e778;

// Exit-time destructor of the INI setting "sCellResourceIndexFileList:Archive".  src: STRING "sCellResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sCellResourceIndexFileList_Archive()
{
    DAT_14378e778.~SettingT();
}
}   // namespace f4m_142bdb620

// @f4 0x142bdb7a0
namespace f4m_142bdb7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa42d8;
void FUN_141b41e60(void *object);

void FUN_142bdb7a0() { FUN_141b41e60(&DAT_145aa42d8); }
}   // namespace f4m_142bdb7a0

// @f4 0x142bdb830
namespace f4m_142bdb830 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sGeometryPackageList:Archive".
extern SettingT<INISettingCollection> DAT_14378e760;

// Exit-time destructor of the INI setting "sGeometryPackageList:Archive".  src: STRING "sGeometryPackageList:Archive" (the setting's key)
void DestroyINISetting_sGeometryPackageList_Archive()
{
    DAT_14378e760.~SettingT();
}
}   // namespace f4m_142bdb830

// @f4 0x142bdb930
namespace f4m_142bdb930 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceArchive2List:Archive".
extern SettingT<INISettingCollection> DAT_14378e700;

// Exit-time destructor of the INI setting "sResourceArchive2List:Archive".  src: STRING "sResourceArchive2List:Archive" (the setting's key)
void DestroyINISetting_sResourceArchive2List_Archive()
{
    DAT_14378e700.~SettingT();
}
}   // namespace f4m_142bdb930

// @f4 0x142bdb970
namespace f4m_142bdb970 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceArchiveList2:Archive".
extern SettingT<INISettingCollection> DAT_14378e730;

// Exit-time destructor of the INI setting "sResourceArchiveList2:Archive".  src: STRING "sResourceArchiveList2:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList2_Archive()
{
    DAT_14378e730.~SettingT();
}
}   // namespace f4m_142bdb970

// @f4 0x142bdb9b0
namespace f4m_142bdb9b0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6e8;

// Exit-time destructor of the INI setting "sResourceArchiveList:Archive".  src: STRING "sResourceArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList_Archive()
{
    DAT_14378e6e8.~SettingT();
}
}   // namespace f4m_142bdb9b0

// @f4 0x142bdb9f0
namespace f4m_142bdb9f0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceArchiveMemoryCacheList:Archive".
extern SettingT<INISettingCollection> DAT_14378e718;

// Exit-time destructor of the INI setting "sResourceArchiveMemoryCacheList:Archive".  src: STRING "sResourceArchiveMemoryCacheList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    DAT_14378e718.~SettingT();
}
}   // namespace f4m_142bdb9f0

// @f4 0x142bdba30
namespace f4m_142bdba30 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceArchiveRetainFileNameList:Archive".
extern SettingT<INISettingCollection> DAT_14378e790;

// Exit-time destructor of the INI setting "sResourceArchiveRetainFileNameList:Archive".  src: STRING "sResourceArchiveRetainFileNameList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    DAT_14378e790.~SettingT();
}
}   // namespace f4m_142bdba30

// @f4 0x142bdba70
namespace f4m_142bdba70 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceDataDirsFinal:Archive".
extern SettingT<INISettingCollection> DAT_14378e748;

// Exit-time destructor of the INI setting "sResourceDataDirsFinal:Archive".  src: STRING "sResourceDataDirsFinal:Archive" (the setting's key)
void DestroyINISetting_sResourceDataDirsFinal_Archive()
{
    DAT_14378e748.~SettingT();
}
}   // namespace f4m_142bdba70

// @f4 0x142bdbab0
namespace f4m_142bdbab0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6b8;

// Exit-time destructor of the INI setting "sResourceIndexFileList:Archive".  src: STRING "sResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sResourceIndexFileList_Archive()
{
    DAT_14378e6b8.~SettingT();
}
}   // namespace f4m_142bdbab0

// @f4 0x142bdbaf0
namespace f4m_142bdbaf0 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "sResourceStartUpArchiveList:Archive".
extern SettingT<INISettingCollection> DAT_14378e6d0;

// Exit-time destructor of the INI setting "sResourceStartUpArchiveList:Archive".  src: STRING "sResourceStartUpArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceStartUpArchiveList_Archive()
{
    DAT_14378e6d0.~SettingT();
}
}   // namespace f4m_142bdbaf0

// @f4 0x142bdbb30
namespace f4m_142bdbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa42f0;
void FUN_141b41e60(void *object);

void FUN_142bdbb30() { FUN_141b41e60(&DAT_145aa42f0); }
}   // namespace f4m_142bdbb30

// @f4 0x142bdbc80
namespace f4m_142bdbc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa42e8;
void FUN_141b41e60(void *object);

void FUN_142bdbc80() { FUN_141b41e60(&DAT_145aa42e8); }
}   // namespace f4m_142bdbc80

// @f4 0x142bdbf50
namespace f4m_142bdbf50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145aa42e0;
void FUN_141b41e60(void *object);

void FUN_142bdbf50() { FUN_141b41e60(&DAT_145aa42e0); }
}   // namespace f4m_142bdbf50

// @f4 0x142bdbf60
namespace f4m_142bdbf60 {
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PlayerSleepWaitMovementControllerAdapter :
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>,
    public BSTEventSink<PositionPlayerEvent>
{
};
extern PlayerSleepWaitMovementControllerAdapter DAT_14378f2d8;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void FUN_142bdbf60()
{
    DAT_14378f2d8.PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
}
}   // namespace f4m_142bdbf60

// @f4 0x142bdbfb0
namespace f4m_142bdbfb0 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_145aa4518;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bdbfb0()
{
    DAT_145aa4518.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bdbfb0

// @f4 0x142bdbfe0
namespace f4m_142bdbfe0 {
struct RefObject_142bdbfe0
{
    virtual ~RefObject_142bdbfe0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bdbfe0* DAT_145aa4398;

void FUN_142bdbfe0()
{
    RefObject_142bdbfe0* object = DAT_145aa4398;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bdbfe0
