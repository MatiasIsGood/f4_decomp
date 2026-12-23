// src/f4staging/f4blk_142aa0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aa2010
namespace f4m_142aa2010 {
void DAT_142bdb440();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378f2a8 is statically initialised with the PathManagerPositionPlayerAdapter vtable)
// Registers the exit-time destructor of that PathManagerPositionPlayerAdapter object.
int RegisterExitDestructor_PathManagerPositionPlayerAdapter()
{
    return FUN_142936bcc(DAT_142bdb440);
}
}   // namespace f4m_142aa2010

// @f4 0x142aa20e0
namespace f4m_142aa20e0 {
class BSFixedString;

extern BSFixedString DAT_145aa42f8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bdb510();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aa20e0()
{
    FUN_141b41d40(&DAT_145aa42f8, "ScriptObject");
    FUN_142936bcc(FUN_142bdb510);
}
}   // namespace f4m_142aa20e0

// @f4 0x142aa2110
namespace f4m_142aa2110 {
struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Register(Setting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern SettingCollection* DAT_14609bdc0;
extern Setting DAT_14378f150;

void FUN_140d4d290();
void FUN_142bdb520();
int FUN_142936bcc(void (*cleanup)());

int FUN_142aa2110()
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    *context = 0x63;
    FUN_140d4d290();
    DAT_14609bdc0->Register(&DAT_14378f150);
    *context = previous;
    return FUN_142936bcc(FUN_142bdb520);
}
}   // namespace f4m_142aa2110

// @f4 0x142aa2290
namespace f4m_142aa2290 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e778;   // INISetting "sCellResourceIndexFileList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb620();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sCellResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sCellResourceIndexFileList:Archive" (the key of the setting at DAT_14378e778)
void InitINISetting_sCellResourceIndexFileList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e778);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb620);
}
}   // namespace f4m_142aa2290

// @f4 0x142aa24d0
namespace f4m_142aa24d0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145aa42d8[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bdb7a0();

void FUN_142aa24d0()
{
    FUN_141b41d40(DAT_145aa42d8, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bdb7a0);
}
}   // namespace f4m_142aa24d0

// @f4 0x142aa25c0
namespace f4m_142aa25c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e760;   // INISetting "sGeometryPackageList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb830();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sGeometryPackageList:Archive": registers it with the INISettingCollection.
// src: STRING "sGeometryPackageList:Archive" (the key of the setting at DAT_14378e760)
void InitINISetting_sGeometryPackageList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e760);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb830);
}
}   // namespace f4m_142aa25c0

// @f4 0x142aa2740
namespace f4m_142aa2740 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e700;   // INISetting "sResourceArchive2List:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb930();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchive2List:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchive2List:Archive" (the key of the setting at DAT_14378e700)
void InitINISetting_sResourceArchive2List_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e700);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb930);
}
}   // namespace f4m_142aa2740

// @f4 0x142aa27a0
namespace f4m_142aa27a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e730;   // INISetting "sResourceArchiveList2:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb970();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList2:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList2:Archive" (the key of the setting at DAT_14378e730)
void InitINISetting_sResourceArchiveList2_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e730);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb970);
}
}   // namespace f4m_142aa27a0

// @f4 0x142aa2800
namespace f4m_142aa2800 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e6e8;   // INISetting "sResourceArchiveList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb9b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList:Archive" (the key of the setting at DAT_14378e6e8)
void InitINISetting_sResourceArchiveList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e6e8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb9b0);
}
}   // namespace f4m_142aa2800

// @f4 0x142aa2860
namespace f4m_142aa2860 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e718;   // INISetting "sResourceArchiveMemoryCacheList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdb9f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveMemoryCacheList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveMemoryCacheList:Archive" (the key of the setting at DAT_14378e718)
void InitINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e718);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdb9f0);
}
}   // namespace f4m_142aa2860

// @f4 0x142aa28c0
namespace f4m_142aa28c0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e790;   // INISetting "sResourceArchiveRetainFileNameList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdba30();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveRetainFileNameList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveRetainFileNameList:Archive" (the key of the setting at DAT_14378e790)
void InitINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e790);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdba30);
}
}   // namespace f4m_142aa28c0

// @f4 0x142aa2920
namespace f4m_142aa2920 {
struct Registration;
struct Registry
{
    virtual void Reset();
    virtual void Register(Registration* registration);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern Registry* DAT_145edb528;
extern Registration DAT_14378e748;

void FUN_140024120();
void FUN_142bdba70();
void FUN_142936bcc(void (*cleanup)());

void FUN_142aa2920()
{
    
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_14378e748);
    DAT_146a8c9c0 = previousContext;
    FUN_142936bcc(FUN_142bdba70);
}
}   // namespace f4m_142aa2920

// @f4 0x142aa2980
namespace f4m_142aa2980 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e6b8;   // INISetting "sResourceIndexFileList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdbab0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceIndexFileList:Archive" (the key of the setting at DAT_14378e6b8)
void InitINISetting_sResourceIndexFileList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e6b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdbab0);
}
}   // namespace f4m_142aa2980

// @f4 0x142aa29e0
namespace f4m_142aa29e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e6d0;   // INISetting "sResourceStartUpArchiveList:Archive"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bdbaf0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceStartUpArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceStartUpArchiveList:Archive" (the key of the setting at DAT_14378e6d0)
void InitINISetting_sResourceStartUpArchiveList_Archive()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e6d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bdbaf0);
}
}   // namespace f4m_142aa29e0

// @f4 0x142aa2a40
namespace f4m_142aa2a40 {
class BSFixedString;

extern BSFixedString DAT_145aa42f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bdbb30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aa2a40()
{
    FUN_141b41d40(&DAT_145aa42f0, "self");
    FUN_142936bcc(FUN_142bdbb30);
}
}   // namespace f4m_142aa2a40

// @f4 0x142aa2c50
namespace f4m_142aa2c50 {
class BSFixedString;

extern BSFixedString DAT_145aa42e8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bdbc80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aa2c50()
{
    FUN_141b41d40(&DAT_145aa42e8, "::State");
    FUN_142936bcc(FUN_142bdbc80);
}
}   // namespace f4m_142aa2c50
