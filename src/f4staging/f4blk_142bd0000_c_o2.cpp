// src/f4staging/f4blk_142bd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bdc180
namespace f4m_142bdc180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc180()
{
}
}   // namespace f4m_142bdc180

// @f4 0x142bdc190
namespace f4m_142bdc190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc190()
{
}
}   // namespace f4m_142bdc190

// @f4 0x142bdc1a0
namespace f4m_142bdc1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1a0()
{
}
}   // namespace f4m_142bdc1a0

// @f4 0x142bdc1b0
namespace f4m_142bdc1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1b0()
{
}
}   // namespace f4m_142bdc1b0

// @f4 0x142bdc1c0
namespace f4m_142bdc1c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1c0()
{
}
}   // namespace f4m_142bdc1c0

// @f4 0x142bdc1d0
namespace f4m_142bdc1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1d0()
{
}
}   // namespace f4m_142bdc1d0

// @f4 0x142bdc1e0
namespace f4m_142bdc1e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1e0()
{
}
}   // namespace f4m_142bdc1e0

// @f4 0x142bdc1f0
namespace f4m_142bdc1f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc1f0()
{
}
}   // namespace f4m_142bdc1f0

// @f4 0x142bdc200
namespace f4m_142bdc200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc200()
{
}
}   // namespace f4m_142bdc200

// @f4 0x142bdc210
namespace f4m_142bdc210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc210()
{
}
}   // namespace f4m_142bdc210

// @f4 0x142bdc220
namespace f4m_142bdc220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc220()
{
}
}   // namespace f4m_142bdc220

// @f4 0x142bdc3b0
namespace f4m_142bdc3b0 {
class FileFactory;
// The destructor of the base class, still without a name in the symbol map.
void FUN_141b0f520(FileFactory* factory);

namespace {
class MemoryManagerFileFactory
{
public:
    virtual ~MemoryManagerFileFactory() { FUN_141b0f520(reinterpret_cast<FileFactory*>(this)); }
};
}
extern uint64_t DAT_143790290;

// Exit-time destructor of the global file factory of the memory manager.
void FUN_142bdc3b0()
{
    reinterpret_cast<MemoryManagerFileFactory&>(DAT_143790290).MemoryManagerFileFactory::~MemoryManagerFileFactory();
}
}   // namespace f4m_142bdc3b0

// @f4 0x142bdc3d0
namespace f4m_142bdc3d0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bdc3d0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc3d0

// @f4 0x142bdc430
namespace f4m_142bdc430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc430()
{
}
}   // namespace f4m_142bdc430

// @f4 0x142bdc440
namespace f4m_142bdc440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc440()
{
}
}   // namespace f4m_142bdc440

// @f4 0x142bdc450
namespace f4m_142bdc450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc450()
{
}
}   // namespace f4m_142bdc450

// @f4 0x142bdc460
namespace f4m_142bdc460 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bdc460()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc460

// @f4 0x142bdc4c0
namespace f4m_142bdc4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc4c0()
{
}
}   // namespace f4m_142bdc4c0

// @f4 0x142bdc4d0
namespace f4m_142bdc4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc4d0()
{
}
}   // namespace f4m_142bdc4d0

// @f4 0x142bdc4e0
namespace f4m_142bdc4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc4e0()
{
}
}   // namespace f4m_142bdc4e0

// @f4 0x142bdc4f0
namespace f4m_142bdc4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc4f0()
{
}
}   // namespace f4m_142bdc4f0

// @f4 0x142bdc500
namespace f4m_142bdc500 {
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

// The INI setting "bScreenshotToClipboard:Display".
extern SettingT<INISettingCollection> DAT_143790540;

// Exit-time destructor of the INI setting "bScreenshotToClipboard:Display".  src: STRING "bScreenshotToClipboard:Display" (the setting's key)
void DestroyINISetting_bScreenshotToClipboard_Display()
{
    DAT_143790540.~SettingT();
}
}   // namespace f4m_142bdc500

// @f4 0x142bdc540
namespace f4m_142bdc540 {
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

// The INI setting "bScreenshotToFile:Display".
extern SettingT<INISettingCollection> DAT_143790528;

// Exit-time destructor of the INI setting "bScreenshotToFile:Display".  src: STRING "bScreenshotToFile:Display" (the setting's key)
void DestroyINISetting_bScreenshotToFile_Display()
{
    DAT_143790528.~SettingT();
}
}   // namespace f4m_142bdc540

// @f4 0x142bdc580
namespace f4m_142bdc580 {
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
extern void* DAT_143790510;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "iScreenShotIndex:Display" (the key of the setting at DAT_143790510)
void DestroyINIPrefSetting_iScreenShotIndex_Display()
{
	DAT_143790510 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_143790510));
	FUN_141c91ef0(&DAT_143790510);
}
}   // namespace f4m_142bdc580

// @f4 0x142bdc5c0
namespace f4m_142bdc5c0 {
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

// The INI setting "sScreenShotBaseName:Display".
extern SettingT<INISettingCollection> DAT_1437904f8;

// Exit-time destructor of the INI setting "sScreenShotBaseName:Display".  src: STRING "sScreenShotBaseName:Display" (the setting's key)
void DestroyINISetting_sScreenShotBaseName_Display()
{
    DAT_1437904f8.~SettingT();
}
}   // namespace f4m_142bdc5c0

// @f4 0x142bdc660
namespace f4m_142bdc660 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bdc660()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdc660

// @f4 0x142bdc6f0
namespace f4m_142bdc6f0 {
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
void DestroyNiPtrArray_142bdc6f0() {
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
}   // namespace f4m_142bdc6f0

// @f4 0x142bdc750
namespace f4m_142bdc750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc750()
{
}
}   // namespace f4m_142bdc750

// @f4 0x142bdc760
namespace f4m_142bdc760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc760()
{
}
}   // namespace f4m_142bdc760

// @f4 0x142bdc770
namespace f4m_142bdc770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc770()
{
}
}   // namespace f4m_142bdc770

// @f4 0x142bdc780
namespace f4m_142bdc780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc780()
{
}
}   // namespace f4m_142bdc780

// @f4 0x142bdc790
namespace f4m_142bdc790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc790()
{
}
}   // namespace f4m_142bdc790

// @f4 0x142bdc7a0
namespace f4m_142bdc7a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc7a0()
{
}
}   // namespace f4m_142bdc7a0

// @f4 0x142bdc7b0
namespace f4m_142bdc7b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc7b0()
{
}
}   // namespace f4m_142bdc7b0

// @f4 0x142bdc7c0
namespace f4m_142bdc7c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc7c0()
{
}
}   // namespace f4m_142bdc7c0

// @f4 0x142bdc7d0
namespace f4m_142bdc7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6550;
void FUN_141b41e60(void *object);

void FUN_142bdc7d0() { FUN_141b41e60(&DAT_145ac6550); }
}   // namespace f4m_142bdc7d0

// @f4 0x142bdc7e0
namespace f4m_142bdc7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143790648;
void FUN_140d64e40(void *object);

void FUN_142bdc7e0() { FUN_140d64e40(&DAT_143790648); }
}   // namespace f4m_142bdc7e0

// @f4 0x142bdc7f0
namespace f4m_142bdc7f0 {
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
void DestroyNiPtrArray_142bdc7f0() {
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
}   // namespace f4m_142bdc7f0

// @f4 0x142bdc850
namespace f4m_142bdc850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc850()
{
}
}   // namespace f4m_142bdc850

// @f4 0x142bdc860
namespace f4m_142bdc860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc860()
{
}
}   // namespace f4m_142bdc860

// @f4 0x142bdc870
namespace f4m_142bdc870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc870()
{
}
}   // namespace f4m_142bdc870

// @f4 0x142bdc880
namespace f4m_142bdc880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc880()
{
}
}   // namespace f4m_142bdc880

// @f4 0x142bdc890
namespace f4m_142bdc890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc890()
{
}
}   // namespace f4m_142bdc890

// @f4 0x142bdc8a0
namespace f4m_142bdc8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdc8a0()
{
}
}   // namespace f4m_142bdc8a0

// @f4 0x142bdc8b0
namespace f4m_142bdc8b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a3e0;
extern void* DAT_143790748;

void FUN_142bdc8b0()
{
    DAT_143790748 = &DAT_142d2a3e0;
}
}   // namespace f4m_142bdc8b0

// @f4 0x142bdc8c0
namespace f4m_142bdc8c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e488;
extern void* DAT_143790738;

void FUN_142bdc8c0()
{
    DAT_143790738 = &DAT_142d3e488;
}
}   // namespace f4m_142bdc8c0

// @f4 0x142bdc8d0
namespace f4m_142bdc8d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea40;
extern void* DAT_143790870;

void FUN_142bdc8d0()
{
    DAT_143790870 = &DAT_142d3ea40;
}
}   // namespace f4m_142bdc8d0

// @f4 0x142bdc8e0
namespace f4m_142bdc8e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea10;
extern void* DAT_143790858;

void FUN_142bdc8e0()
{
    DAT_143790858 = &DAT_142d3ea10;
}
}   // namespace f4m_142bdc8e0

// @f4 0x142bdc8f0
namespace f4m_142bdc8f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e560;
extern void* DAT_143790768;

void FUN_142bdc8f0()
{
    DAT_143790768 = &DAT_142d3e560;
}
}   // namespace f4m_142bdc8f0

// @f4 0x142bdc900
namespace f4m_142bdc900 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e590;
extern void* DAT_143790770;

void FUN_142bdc900()
{
    DAT_143790770 = &DAT_142d3e590;
}
}   // namespace f4m_142bdc900

// @f4 0x142bdc910
namespace f4m_142bdc910 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e9b0;
extern void* DAT_143790828;

void FUN_142bdc910()
{
    DAT_143790828 = &DAT_142d3e9b0;
}
}   // namespace f4m_142bdc910

// @f4 0x142bdc920
namespace f4m_142bdc920 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e770;
extern void* DAT_1437907c0;

void FUN_142bdc920()
{
    DAT_1437907c0 = &DAT_142d3e770;
}
}   // namespace f4m_142bdc920

// @f4 0x142bdc930
namespace f4m_142bdc930 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e740;
extern void* DAT_1437907b8;

void FUN_142bdc930()
{
    DAT_1437907b8 = &DAT_142d3e740;
}
}   // namespace f4m_142bdc930

// @f4 0x142bdc940
namespace f4m_142bdc940 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e7a0;
extern void* DAT_1437907c8;

void FUN_142bdc940()
{
    DAT_1437907c8 = &DAT_142d3e7a0;
}
}   // namespace f4m_142bdc940

// @f4 0x142bdc950
namespace f4m_142bdc950 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ead0;
extern void* DAT_1437908b8;

void FUN_142bdc950()
{
    DAT_1437908b8 = &DAT_142d3ead0;
}
}   // namespace f4m_142bdc950

// @f4 0x142bdc960
namespace f4m_142bdc960 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e6e0;
extern void* DAT_1437907a8;

void FUN_142bdc960()
{
    DAT_1437907a8 = &DAT_142d3e6e0;
}
}   // namespace f4m_142bdc960

// @f4 0x142bdc970
namespace f4m_142bdc970 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e4d0;
extern void* DAT_143790750;

void FUN_142bdc970()
{
    DAT_143790750 = &DAT_142d3e4d0;
}
}   // namespace f4m_142bdc970

// @f4 0x142bdc980
namespace f4m_142bdc980 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e500;
extern void* DAT_143790758;

void FUN_142bdc980()
{
    DAT_143790758 = &DAT_142d3e500;
}
}   // namespace f4m_142bdc980

// @f4 0x142bdc990
namespace f4m_142bdc990 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c66380;
extern void* DAT_143790730;

void FUN_142bdc990()
{
    DAT_143790730 = &DAT_142c66380;
}
}   // namespace f4m_142bdc990

// @f4 0x142bdc9a0
namespace f4m_142bdc9a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e710;
extern void* DAT_1437907b0;

void FUN_142bdc9a0()
{
    DAT_1437907b0 = &DAT_142d3e710;
}
}   // namespace f4m_142bdc9a0

// @f4 0x142bdc9b0
namespace f4m_142bdc9b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e620;
extern void* DAT_143790788;

void FUN_142bdc9b0()
{
    DAT_143790788 = &DAT_142d3e620;
}
}   // namespace f4m_142bdc9b0

// @f4 0x142bdc9c0
namespace f4m_142bdc9c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e5c0;
extern void* DAT_143790778;

void FUN_142bdc9c0()
{
    DAT_143790778 = &DAT_142d3e5c0;
}
}   // namespace f4m_142bdc9c0

// @f4 0x142bdc9d0
namespace f4m_142bdc9d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eb00;
extern void* DAT_1437908d0;

void FUN_142bdc9d0()
{
    DAT_1437908d0 = &DAT_142d3eb00;
}
}   // namespace f4m_142bdc9d0

// @f4 0x142bdc9e0
namespace f4m_142bdc9e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e890;
extern void* DAT_1437907f0;

void FUN_142bdc9e0()
{
    DAT_1437907f0 = &DAT_142d3e890;
}
}   // namespace f4m_142bdc9e0

// @f4 0x142bdc9f0
namespace f4m_142bdc9f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e8f0;
extern void* DAT_143790800;

void FUN_142bdc9f0()
{
    DAT_143790800 = &DAT_142d3e8f0;
}
}   // namespace f4m_142bdc9f0

// @f4 0x142bdca00
namespace f4m_142bdca00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e8c0;
extern void* DAT_1437907f8;

void FUN_142bdca00()
{
    DAT_1437907f8 = &DAT_142d3e8c0;
}
}   // namespace f4m_142bdca00

// @f4 0x142bdca10
namespace f4m_142bdca10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e800;
extern void* DAT_1437907d8;

void FUN_142bdca10()
{
    DAT_1437907d8 = &DAT_142d3e800;
}
}   // namespace f4m_142bdca10

// @f4 0x142bdca20
namespace f4m_142bdca20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e860;
extern void* DAT_1437907e8;

void FUN_142bdca20()
{
    DAT_1437907e8 = &DAT_142d3e860;
}
}   // namespace f4m_142bdca20

// @f4 0x142bdca30
namespace f4m_142bdca30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e5f0;
extern void* DAT_143790780;

void FUN_142bdca30()
{
    DAT_143790780 = &DAT_142d3e5f0;
}
}   // namespace f4m_142bdca30

// @f4 0x142bdca40
namespace f4m_142bdca40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a350;
extern void* DAT_143790818;

void FUN_142bdca40()
{
    DAT_143790818 = &DAT_142d2a350;
}
}   // namespace f4m_142bdca40

// @f4 0x142bdca50
namespace f4m_142bdca50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d2a278;
extern void* DAT_143790820;

void FUN_142bdca50()
{
    DAT_143790820 = &DAT_142d2a278;
}
}   // namespace f4m_142bdca50

// @f4 0x142bdca60
namespace f4m_142bdca60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eaa0;
extern void* DAT_1437908a0;

void FUN_142bdca60()
{
    DAT_1437908a0 = &DAT_142d3eaa0;
}
}   // namespace f4m_142bdca60

// @f4 0x142bdca70
namespace f4m_142bdca70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e920;
extern void* DAT_143790808;

void FUN_142bdca70()
{
    DAT_143790808 = &DAT_142d3e920;
}
}   // namespace f4m_142bdca70

// @f4 0x142bdca80
namespace f4m_142bdca80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3ea70;
extern void* DAT_143790888;

void FUN_142bdca80()
{
    DAT_143790888 = &DAT_142d3ea70;
}
}   // namespace f4m_142bdca80

// @f4 0x142bdca90
namespace f4m_142bdca90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e950;
extern void* DAT_143790810;

void FUN_142bdca90()
{
    DAT_143790810 = &DAT_142d3e950;
}
}   // namespace f4m_142bdca90

// @f4 0x142bdcaa0
namespace f4m_142bdcaa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e680;
extern void* DAT_143790798;

void FUN_142bdcaa0()
{
    DAT_143790798 = &DAT_142d3e680;
}
}   // namespace f4m_142bdcaa0

// @f4 0x142bdcab0
namespace f4m_142bdcab0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e530;
extern void* DAT_143790760;

void FUN_142bdcab0()
{
    DAT_143790760 = &DAT_142d3e530;
}
}   // namespace f4m_142bdcab0

// @f4 0x142bdcac0
namespace f4m_142bdcac0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e650;
extern void* DAT_143790790;

void FUN_142bdcac0()
{
    DAT_143790790 = &DAT_142d3e650;
}
}   // namespace f4m_142bdcac0

// @f4 0x142bdcad0
namespace f4m_142bdcad0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3eb30;
extern void* DAT_1437908e8;

void FUN_142bdcad0()
{
    DAT_1437908e8 = &DAT_142d3eb30;
}
}   // namespace f4m_142bdcad0

// @f4 0x142bdcae0
namespace f4m_142bdcae0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e9e0;
extern void* DAT_143790840;

void FUN_142bdcae0()
{
    DAT_143790840 = &DAT_142d3e9e0;
}
}   // namespace f4m_142bdcae0

// @f4 0x142bdcaf0
namespace f4m_142bdcaf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e7d0;
extern void* DAT_1437907d0;

void FUN_142bdcaf0()
{
    DAT_1437907d0 = &DAT_142d3e7d0;
}
}   // namespace f4m_142bdcaf0

// @f4 0x142bdcb00
namespace f4m_142bdcb00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e830;
extern void* DAT_1437907e0;

void FUN_142bdcb00()
{
    DAT_1437907e0 = &DAT_142d3e830;
}
}   // namespace f4m_142bdcb00

// @f4 0x142bdcb10
namespace f4m_142bdcb10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d3e6b0;
extern void* DAT_1437907a0;

void FUN_142bdcb10()
{
    DAT_1437907a0 = &DAT_142d3e6b0;
}
}   // namespace f4m_142bdcb10

// @f4 0x142bdcb20
namespace f4m_142bdcb20 {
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
void DestroyNiPtrArray_142bdcb20() {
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
}   // namespace f4m_142bdcb20

// @f4 0x142bdcb80
namespace f4m_142bdcb80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdcb80()
{
}
}   // namespace f4m_142bdcb80

// @f4 0x142bdcb90
namespace f4m_142bdcb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdcb90()
{
}
}   // namespace f4m_142bdcb90

// @f4 0x142bdcba0
namespace f4m_142bdcba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdcba0()
{
}
}   // namespace f4m_142bdcba0

// @f4 0x142bdcbb0
namespace f4m_142bdcbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdcbb0()
{
}
}   // namespace f4m_142bdcbb0

// @f4 0x142bdcbc0
namespace f4m_142bdcbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdcbc0()
{
}
}   // namespace f4m_142bdcbc0

// @f4 0x142bdcbd0
namespace f4m_142bdcbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac6660;
void FUN_141caed10(void *object);

void FUN_142bdcbd0() { FUN_141caed10(&DAT_145ac6660); }
}   // namespace f4m_142bdcbd0

// @f4 0x142bdcbe0
namespace f4m_142bdcbe0 {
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

// The INI setting "bUseTextureUpgrade:LOD".
extern SettingT<INISettingCollection> DAT_143791ed8;

// Exit-time destructor of the INI setting "bUseTextureUpgrade:LOD".  src: STRING "bUseTextureUpgrade:LOD" (the setting's key)
void DestroyINISetting_bUseTextureUpgrade_LOD()
{
    DAT_143791ed8.~SettingT();
}
}   // namespace f4m_142bdcbe0

// @f4 0x142bdcc20
namespace f4m_142bdcc20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cff5b8;
extern void* DAT_143791ed0;

void FUN_142bdcc20()
{
    DAT_143791ed0 = &DAT_142cff5b8;
}
}   // namespace f4m_142bdcc20

// @f4 0x142bdcc30
namespace f4m_142bdcc30 {
// src: PC_PDB_2019 0x142bdcc30
// `anonymous namespace'::`dynamic atexit destructor for 'DetachedCellIDA''
// Game/Misc/TextureManager.cpp: releases the static list of detached cell ids.

extern "C" char DAT_145ac6630[];
extern "C" void FUN_141b10fc0(void* self);   // BSTArrayBase::~BSTArrayBase
extern "C" void FUN_141b11250(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

// A BSTArray of the engine: the heap allocator block first (data, capacity),
// then the element count of BSTArrayBase at +0x10.
template <class T, class A>
class BSTArray : public A {
public:
    BSTArrayBase base;
private:
    void DestructItems(uint32_t first, uint32_t count);
    friend void FUN_142bdcc30();
};

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> DetachedCellIDA;

void FUN_142bdcc30()
{
    DetachedCellIDA* p = reinterpret_cast<DetachedCellIDA*>(DAT_145ac6630);
    int i = 1;
    do {
        --p;
        DetachedCellIDA& ids = *p;
        if (ids.data) {
            ids.DestructItems(0, ids.base.size);
            ids.Deallocate();
            ids.base.size = 0;
        }
        FUN_141b10fc0(&ids.base);
        FUN_141b11250(static_cast<BSTArrayHeapAllocator*>(&ids));
    } while (--i >= 0);
}
}   // namespace f4m_142bdcc30

// @f4 0x142bdcca0
namespace f4m_142bdcca0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791ef8;
extern void* DAT_143791f00;

void* FUN_142bdcca0()
{
    DAT_143791ef8 = DAT_142d3ee10;
    DAT_143791f00 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcca0

// @f4 0x142bdccc0
namespace f4m_142bdccc0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791f28;
extern void* DAT_143791f30;

void* FUN_142bdccc0()
{
    DAT_143791f28 = DAT_142d3ee10;
    DAT_143791f30 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdccc0

// @f4 0x142bdcce0
namespace f4m_142bdcce0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791f58;
extern void* DAT_143791f60;

void* FUN_142bdcce0()
{
    DAT_143791f58 = DAT_142d3ee10;
    DAT_143791f60 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcce0

// @f4 0x142bdcd00
namespace f4m_142bdcd00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791f88;
extern void* DAT_143791f90;

void* FUN_142bdcd00()
{
    DAT_143791f88 = DAT_142d3ee10;
    DAT_143791f90 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd00

// @f4 0x142bdcd20
namespace f4m_142bdcd20 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791fb8;
extern void* DAT_143791fc0;

void* FUN_142bdcd20()
{
    DAT_143791fb8 = DAT_142d3ee10;
    DAT_143791fc0 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd20

// @f4 0x142bdcd40
namespace f4m_142bdcd40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143792048;
extern void* DAT_143792050;

void* FUN_142bdcd40()
{
    DAT_143792048 = DAT_142d3ee10;
    DAT_143792050 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd40

// @f4 0x142bdcd60
namespace f4m_142bdcd60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143792018;
extern void* DAT_143792020;

void* FUN_142bdcd60()
{
    DAT_143792018 = DAT_142d3ee10;
    DAT_143792020 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd60

// @f4 0x142bdcd80
namespace f4m_142bdcd80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d3ec88[];
extern unsigned char DAT_142d3ee10[];
extern void* DAT_143791fe8;
extern void* DAT_143791ff0;

void* FUN_142bdcd80()
{
    DAT_143791fe8 = DAT_142d3ee10;
    DAT_143791ff0 = DAT_142d3ec88;
    return DAT_142d3ec88;
}
}   // namespace f4m_142bdcd80

// @f4 0x142bdcda0
namespace f4m_142bdcda0 {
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

// The INI setting "bDegradeDetachedTextures:General".
extern SettingT<INISettingCollection> DAT_143791eb8;

// Exit-time destructor of the INI setting "bDegradeDetachedTextures:General".  src: STRING "bDegradeDetachedTextures:General" (the setting's key)
void DestroyINISetting_bDegradeDetachedTextures_General()
{
    DAT_143791eb8.~SettingT();
}
}   // namespace f4m_142bdcda0

// @f4 0x142bdcde0
namespace f4m_142bdcde0 {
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

// The INI setting "bForceUpdateDiffuseOnly:General".
extern SettingT<INISettingCollection> DAT_143791e28;

// Exit-time destructor of the INI setting "bForceUpdateDiffuseOnly:General".  src: STRING "bForceUpdateDiffuseOnly:General" (the setting's key)
void DestroyINISetting_bForceUpdateDiffuseOnly_General()
{
    DAT_143791e28.~SettingT();
}
}   // namespace f4m_142bdcde0

// @f4 0x142bdce20
namespace f4m_142bdce20 {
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

// The INI setting "fTextureUpgradeDisabledMinSpeed:General".
extern SettingT<INISettingCollection> DAT_143791ea0;

// Exit-time destructor of the INI setting "fTextureUpgradeDisabledMinSpeed:General".  src: STRING "fTextureUpgradeDisabledMinSpeed:General" (the setting's key)
void DestroyINISetting_fTextureUpgradeDisabledMinSpeed_General()
{
    DAT_143791ea0.~SettingT();
}
}   // namespace f4m_142bdce20

// @f4 0x142bdce60
namespace f4m_142bdce60 {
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

// The INI setting "fUpdateTextureTime:General".
extern SettingT<INISettingCollection> DAT_143791e10;

// Exit-time destructor of the INI setting "fUpdateTextureTime:General".  src: STRING "fUpdateTextureTime:General" (the setting's key)
void DestroyINISetting_fUpdateTextureTime_General()
{
    DAT_143791e10.~SettingT();
}
}   // namespace f4m_142bdce60

// @f4 0x142bdcea0
namespace f4m_142bdcea0 {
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

// The INI setting "iTextureDegradeDistance0:General".
extern SettingT<INISettingCollection> DAT_143791e40;

// Exit-time destructor of the INI setting "iTextureDegradeDistance0:General".  src: STRING "iTextureDegradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance0_General()
{
    DAT_143791e40.~SettingT();
}
}   // namespace f4m_142bdcea0

// @f4 0x142bdcee0
namespace f4m_142bdcee0 {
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

// The INI setting "iTextureDegradeDistance1:General".
extern SettingT<INISettingCollection> DAT_143791e58;

// Exit-time destructor of the INI setting "iTextureDegradeDistance1:General".  src: STRING "iTextureDegradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureDegradeDistance1_General()
{
    DAT_143791e58.~SettingT();
}
}   // namespace f4m_142bdcee0

// @f4 0x142bdcf20
namespace f4m_142bdcf20 {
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

// The INI setting "iTextureUpgradeDistance0:General".
extern SettingT<INISettingCollection> DAT_143791e70;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance0:General".  src: STRING "iTextureUpgradeDistance0:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance0_General()
{
    DAT_143791e70.~SettingT();
}
}   // namespace f4m_142bdcf20

// @f4 0x142bdcf60
namespace f4m_142bdcf60 {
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

// The INI setting "iTextureUpgradeDistance1:General".
extern SettingT<INISettingCollection> DAT_143791e88;

// Exit-time destructor of the INI setting "iTextureUpgradeDistance1:General".  src: STRING "iTextureUpgradeDistance1:General" (the setting's key)
void DestroyINISetting_iTextureUpgradeDistance1_General()
{
    DAT_143791e88.~SettingT();
}
}   // namespace f4m_142bdcf60

// @f4 0x142bdcfa0
namespace f4m_142bdcfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac66a0;
void FUN_141b41e60(void *object);

void FUN_142bdcfa0() { FUN_141b41e60(&DAT_145ac66a0); }
}   // namespace f4m_142bdcfa0

// @f4 0x142bdcfb0
namespace f4m_142bdcfb0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bdcfb0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bdcfb0
