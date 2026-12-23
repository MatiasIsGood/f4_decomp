// src/f4staging/f4blk_142b50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142b570e0
namespace f4m_142b570e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b570e0()
{
}
}   // namespace f4m_142b570e0

// @f4 0x142b570f0
namespace f4m_142b570f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b570f0()
{
}
}   // namespace f4m_142b570f0

// @f4 0x142b57100
namespace f4m_142b57100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57100()
{
}
}   // namespace f4m_142b57100

// @f4 0x142b57110
namespace f4m_142b57110 {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct TheType {
    virtual void v0();
    virtual void Destroy();
    long field08;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    TheType* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot DAT_1458cd038;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void FUN_142b57110() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        TheType* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->field08) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace f4m_142b57110

// @f4 0x142b57170
namespace f4m_142b57170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57170()
{
}
}   // namespace f4m_142b57170

// @f4 0x142b57180
namespace f4m_142b57180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57180()
{
}
}   // namespace f4m_142b57180

// @f4 0x142b57190
namespace f4m_142b57190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57190()
{
}
}   // namespace f4m_142b57190

// @f4 0x142b571a0
namespace f4m_142b571a0 {
class BSHandleRefObject142b571a0 {
public:
    virtual ~BSHandleRefObject142b571a0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b571a0 {
    BSHandleRefObject142b571a0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b571a0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b571a0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b571a0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b571a0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b571a0

// @f4 0x142b57200
namespace f4m_142b57200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57200()
{
}
}   // namespace f4m_142b57200

// @f4 0x142b57210
namespace f4m_142b57210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57210()
{
}
}   // namespace f4m_142b57210

// @f4 0x142b57220
namespace f4m_142b57220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57220()
{
}
}   // namespace f4m_142b57220

// @f4 0x142b57230
namespace f4m_142b57230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57230()
{
}
}   // namespace f4m_142b57230

// @f4 0x142b57240
namespace f4m_142b57240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57240()
{
}
}   // namespace f4m_142b57240

// @f4 0x142b57250
namespace f4m_142b57250 {
// The map class's two vtables, kept as data because the template classes are
// not re-created here.  src: RTTI (NiTMap and NiTMapBase vtables)
extern char DAT_142c58018[];
extern char DAT_142c57fd8[];

// Walks the bucket chains of a map and releases every entry through the
// key and value cleanup slots, then clears the item count.
// src: reasoned name (NiTMapBase entry clearing)
void FUN_14013ee70(void* map);

// Returns a block to the engine heap.  src: reasoned name
void FUN_141b3d920(void* block);

// The storage of one global handle map: vtable, bucket count, bucket array and
// item count.  src: reasoned name (layout read from the code)
struct HandleMapStorage {
    void* vftable;          // +0x00
    uint32_t bucketCount;   // +0x08
    uint32_t unk0c;         // +0x0c
    void* buckets;          // +0x10
    uint32_t itemCount;     // +0x18
};

extern HandleMapStorage DAT_1458d3450;  // src: reasoned name (global handle map)

// Tears the global handle map down: clears the entries at both class levels and
// frees the bucket array.
void FUN_142b57250()
{
    DAT_1458d3450.vftable = &DAT_142c58018;
    FUN_14013ee70(&DAT_1458d3450);
    DAT_1458d3450.vftable = &DAT_142c57fd8;
    FUN_14013ee70(&DAT_1458d3450);
    FUN_141b3d920(DAT_1458d3450.buckets);
}
}   // namespace f4m_142b57250

// @f4 0x142b572a0
namespace f4m_142b572a0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1458d3408;

void FUN_142b572a0()
{
    DeleteCriticalSection(&DAT_1458d3408);
}
}   // namespace f4m_142b572a0

// @f4 0x142b572b0
namespace f4m_142b572b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b572b0()
{
}
}   // namespace f4m_142b572b0

// @f4 0x142b572c0
namespace f4m_142b572c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b572c0()
{
}
}   // namespace f4m_142b572c0

// @f4 0x142b572d0
namespace f4m_142b572d0 {
class BSHandleRefObject142b572d0 {
public:
    virtual ~BSHandleRefObject142b572d0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b572d0 {
    BSHandleRefObject142b572d0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b572d0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b572d0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b572d0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b572d0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b572d0

// @f4 0x142b57330
namespace f4m_142b57330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57330()
{
}
}   // namespace f4m_142b57330

// @f4 0x142b57340
namespace f4m_142b57340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57340()
{
}
}   // namespace f4m_142b57340

// @f4 0x142b57350
namespace f4m_142b57350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57350()
{
}
}   // namespace f4m_142b57350

// @f4 0x142b57360
namespace f4m_142b57360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57360()
{
}
}   // namespace f4m_142b57360

// @f4 0x142b57370
namespace f4m_142b57370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57370()
{
}
}   // namespace f4m_142b57370

// @f4 0x142b57380
namespace f4m_142b57380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57380()
{
}
}   // namespace f4m_142b57380

// @f4 0x142b57390
namespace f4m_142b57390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57390()
{
}
}   // namespace f4m_142b57390

// @f4 0x142b573a0
namespace f4m_142b573a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b573a0()
{
}
}   // namespace f4m_142b573a0

// @f4 0x142b573b0
namespace f4m_142b573b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b573b0()
{
}
}   // namespace f4m_142b573b0

// @f4 0x142b573c0
namespace f4m_142b573c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b573c0()
{
}
}   // namespace f4m_142b573c0

// @f4 0x142b573d0
namespace f4m_142b573d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3508;
void FUN_141b41e60(void *object);

void FUN_142b573d0() { FUN_141b41e60(&DAT_1458d3508); }
}   // namespace f4m_142b573d0

// @f4 0x142b573e0
namespace f4m_142b573e0 {
class BSHandleRefObject142b573e0 {
public:
    virtual ~BSHandleRefObject142b573e0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b573e0 {
    BSHandleRefObject142b573e0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b573e0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b573e0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b573e0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b573e0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b573e0

// @f4 0x142b57490
namespace f4m_142b57490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3500;
void FUN_141b41e60(void *object);

void FUN_142b57490() { FUN_141b41e60(&DAT_1458d3500); }
}   // namespace f4m_142b57490

// @f4 0x142b574a0
namespace f4m_142b574a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3510;
void FUN_141b41e60(void *object);

void FUN_142b574a0() { FUN_141b41e60(&DAT_1458d3510); }
}   // namespace f4m_142b574a0

// @f4 0x142b574b0
namespace f4m_142b574b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d5fd8;
void FUN_140144a70(void *object);

void FUN_142b574b0() { FUN_140144a70(&DAT_1436d5fd8); }
}   // namespace f4m_142b574b0

// @f4 0x142b57540
namespace f4m_142b57540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3520;
void FUN_141b41e60(void *object);

void FUN_142b57540() { FUN_141b41e60(&DAT_1458d3520); }
}   // namespace f4m_142b57540

// @f4 0x142b57550
namespace f4m_142b57550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3518;
void FUN_141b41e60(void *object);

void FUN_142b57550() { FUN_141b41e60(&DAT_1458d3518); }
}   // namespace f4m_142b57550

// @f4 0x142b57560
namespace f4m_142b57560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3548;
void FUN_141b41e60(void *object);

void FUN_142b57560() { FUN_141b41e60(&DAT_1458d3548); }
}   // namespace f4m_142b57560

// @f4 0x142b57570
namespace f4m_142b57570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3540;
void FUN_141b41e60(void *object);

void FUN_142b57570() { FUN_141b41e60(&DAT_1458d3540); }
}   // namespace f4m_142b57570

// @f4 0x142b57580
namespace f4m_142b57580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57580()
{
}
}   // namespace f4m_142b57580

// @f4 0x142b57590
namespace f4m_142b57590 {
class BSHandleRefObject142b57590 {
public:
    virtual ~BSHandleRefObject142b57590();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57590 {
    BSHandleRefObject142b57590* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57590 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57590()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57590* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57590* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57590

// @f4 0x142b575f0
namespace f4m_142b575f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b575f0()
{
}
}   // namespace f4m_142b575f0

// @f4 0x142b57600
namespace f4m_142b57600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57600()
{
}
}   // namespace f4m_142b57600

// @f4 0x142b57610
namespace f4m_142b57610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57610()
{
}
}   // namespace f4m_142b57610

// @f4 0x142b57620
namespace f4m_142b57620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57620()
{
}
}   // namespace f4m_142b57620

// @f4 0x142b57630
namespace f4m_142b57630 {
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

// The game setting "fAlignEvilMaxKarma".
extern SettingT<GameSettingCollection> DAT_1436d63e8;

// Exit-time destructor of the game setting "fAlignEvilMaxKarma".  src: STRING "fAlignEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignEvilMaxKarma()
{
    DAT_1436d63e8.~SettingT();
}
}   // namespace f4m_142b57630

// @f4 0x142b57670
namespace f4m_142b57670 {
class GameSettingCollection {};

template <class T>
struct SettingT {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};

struct SettingRegistrar {
    virtual void slot0();
    virtual void slot1();
    virtual void registerSetting(SettingT<GameSettingCollection>*);
};

extern SettingT<GameSettingCollection> DAT_1436d6400;
extern SettingRegistrar* DAT_1458e1030;

void FUN_1400240b0();
void FUN_141c91ef0(SettingT<GameSettingCollection>*);

void FUN_142b57670()
{
    DAT_1436d6400.SettingT<GameSettingCollection>::SettingT();
    FUN_1400240b0();
    DAT_1458e1030->registerSetting(&DAT_1436d6400);
    FUN_141c91ef0(&DAT_1436d6400);
}
}   // namespace f4m_142b57670

// @f4 0x142b576b0
namespace f4m_142b576b0 {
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

// The game setting "fAlignVeryEvilMaxKarma".
extern SettingT<GameSettingCollection> DAT_1436d63d0;

// Exit-time destructor of the game setting "fAlignVeryEvilMaxKarma".  src: STRING "fAlignVeryEvilMaxKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryEvilMaxKarma()
{
    DAT_1436d63d0.~SettingT();
}
}   // namespace f4m_142b576b0

// @f4 0x142b576f0
namespace f4m_142b576f0 {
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

// The game setting "fAlignVeryGoodMinKarma".
extern SettingT<GameSettingCollection> DAT_1436d6418;

// Exit-time destructor of the game setting "fAlignVeryGoodMinKarma".  src: STRING "fAlignVeryGoodMinKarma" (the setting's key)
void DestroyGameSetting_fAlignVeryGoodMinKarma()
{
    DAT_1436d6418.~SettingT();
}
}   // namespace f4m_142b576f0

// @f4 0x142b57730
namespace f4m_142b57730 {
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

// The game setting "iBaseDisposition".
extern SettingT<GameSettingCollection> DAT_1436d6430;

// Exit-time destructor of the game setting "iBaseDisposition".  src: STRING "iBaseDisposition" (the setting's key)
void DestroyGameSetting_iBaseDisposition()
{
    DAT_1436d6430.~SettingT();
}
}   // namespace f4m_142b57730

// @f4 0x142b57770
namespace f4m_142b57770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d3590;
void FUN_1402d1cf0(void *object);

void FUN_142b57770() { FUN_1402d1cf0(&DAT_1458d3590); }
}   // namespace f4m_142b57770

// @f4 0x142b57780
namespace f4m_142b57780 {
struct MapNode;

struct FormMap
{
    const void* dispatch;
    uint32_t bucketCount;
    MapNode** buckets;
    uint32_t entryCount;
};

extern FormMap DAT_1458d35f8;
extern const void* const DAT_142c58b48[];
extern const void* const DAT_142c58b08[];

void FUN_14014c350(FormMap* map);
void FUN_141b3d920(MapNode** buckets);

void FUN_142b57780()
{
    DAT_1458d35f8.dispatch = DAT_142c58b48;
    FUN_14014c350(&DAT_1458d35f8);
    DAT_1458d35f8.dispatch = DAT_142c58b08;
    FUN_14014c350(&DAT_1458d35f8);
    return FUN_141b3d920(DAT_1458d35f8.buckets);
}
}   // namespace f4m_142b57780

// @f4 0x142b57890
namespace f4m_142b57890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57890()
{
}
}   // namespace f4m_142b57890

// @f4 0x142b578a0
namespace f4m_142b578a0 {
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

// The INI setting "bFixAIPackagesOnLoad:General".
extern SettingT<INISettingCollection> DAT_1436d6618;

// Exit-time destructor of the INI setting "bFixAIPackagesOnLoad:General".  src: STRING "bFixAIPackagesOnLoad:General" (the setting's key)
void DestroyINISetting_bFixAIPackagesOnLoad_General()
{
    DAT_1436d6618.~SettingT();
}
}   // namespace f4m_142b578a0

// @f4 0x142b57a20
namespace f4m_142b57a20 {
class BSHandleRefObject142b57a20 {
public:
    virtual ~BSHandleRefObject142b57a20();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57a20 {
    BSHandleRefObject142b57a20* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57a20 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57a20()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57a20* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57a20* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57a20

// @f4 0x142b57ab0
namespace f4m_142b57ab0 {
class BSHandleRefObject142b57ab0 {
public:
    virtual ~BSHandleRefObject142b57ab0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57ab0 {
    BSHandleRefObject142b57ab0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57ab0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57ab0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57ab0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57ab0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57ab0

// @f4 0x142b57b10
namespace f4m_142b57b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57b10()
{
}
}   // namespace f4m_142b57b10

// @f4 0x142b57b20
namespace f4m_142b57b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57b20()
{
}
}   // namespace f4m_142b57b20

// @f4 0x142b57b30
namespace f4m_142b57b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57b30()
{
}
}   // namespace f4m_142b57b30

// @f4 0x142b57b40
namespace f4m_142b57b40 {
extern void* DAT_1436d6740;
extern void* DAT_142c58fc8[];
extern void* DAT_142c4bf38[];
void FUN_14014e890(void* apThis);

void FUN_142b57b40()
{
	DAT_1436d6740 = DAT_142c58fc8;
	FUN_14014e890(&DAT_1436d6740);
	DAT_1436d6740 = DAT_142c4bf38;
}
}   // namespace f4m_142b57b40

// @f4 0x142b57b80
namespace f4m_142b57b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57b80()
{
}
}   // namespace f4m_142b57b80

// @f4 0x142b57b90
namespace f4m_142b57b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57b90()
{
}
}   // namespace f4m_142b57b90

// @f4 0x142b57ba0
namespace f4m_142b57ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57ba0()
{
}
}   // namespace f4m_142b57ba0

// @f4 0x142b57bb0
namespace f4m_142b57bb0 {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray_142b57bb0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray_142b57bb0 DAT_1458d36a0;
void FUN_1401519f0(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458d36a0 at exit: its elements, its block, then the base and the allocator.
void FUN_142b57bb0()
{
    if (DAT_1458d36a0.allocator.data) {
        FUN_1401519f0(&DAT_1458d36a0.allocator, 0, DAT_1458d36a0.base.size);
        DAT_1458d36a0.allocator.Deallocate();
        DAT_1458d36a0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_1458d36a0.base);
    FUN_141b11250(&DAT_1458d36a0.allocator);
}
}   // namespace f4m_142b57bb0

// @f4 0x142b57c10
namespace f4m_142b57c10 {
class BSHandleRefObject142b57c10 {
public:
    virtual ~BSHandleRefObject142b57c10();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57c10 {
    BSHandleRefObject142b57c10* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57c10 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57c10()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57c10* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57c10* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57c10

// @f4 0x142b57c70
namespace f4m_142b57c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57c70()
{
}
}   // namespace f4m_142b57c70

// @f4 0x142b57c80
namespace f4m_142b57c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57c80()
{
}
}   // namespace f4m_142b57c80

// @f4 0x142b57c90
namespace f4m_142b57c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57c90()
{
}
}   // namespace f4m_142b57c90

// @f4 0x142b57ca0
namespace f4m_142b57ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57ca0()
{
}
}   // namespace f4m_142b57ca0

// @f4 0x142b57cb0
namespace f4m_142b57cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57cb0()
{
}
}   // namespace f4m_142b57cb0

// @f4 0x142b57cc0
namespace f4m_142b57cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7740;
void FUN_1400ab2d0(void *object);

void FUN_142b57cc0() { FUN_1400ab2d0(&DAT_1436d7740); }
}   // namespace f4m_142b57cc0

// @f4 0x142b57d10
namespace f4m_142b57d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4170;
void FUN_141b41e60(void *object);

void FUN_142b57d10() { FUN_141b41e60(&DAT_1458d4170); }
}   // namespace f4m_142b57d10

// @f4 0x142b57d20
namespace f4m_142b57d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4118;
void FUN_141b41e60(void *object);

void FUN_142b57d20() { FUN_141b41e60(&DAT_1458d4118); }
}   // namespace f4m_142b57d20

// @f4 0x142b57d30
namespace f4m_142b57d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d40f8;
void FUN_141b41e60(void *object);

void FUN_142b57d30() { FUN_141b41e60(&DAT_1458d40f8); }
}   // namespace f4m_142b57d30

// @f4 0x142b57d40
namespace f4m_142b57d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4110;
void FUN_141b41e60(void *object);

void FUN_142b57d40() { FUN_141b41e60(&DAT_1458d4110); }
}   // namespace f4m_142b57d40

// @f4 0x142b57d50
namespace f4m_142b57d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4108;
void FUN_141b41e60(void *object);

void FUN_142b57d50() { FUN_141b41e60(&DAT_1458d4108); }
}   // namespace f4m_142b57d50

// @f4 0x142b57d60
namespace f4m_142b57d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4100;
void FUN_141b41e60(void *object);

void FUN_142b57d60() { FUN_141b41e60(&DAT_1458d4100); }
}   // namespace f4m_142b57d60

// @f4 0x142b57d70
namespace f4m_142b57d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7890;
void FUN_14015a2c0(void *object);

void FUN_142b57d70() { FUN_14015a2c0(&DAT_1436d7890); }
}   // namespace f4m_142b57d70

// @f4 0x142b57d80
namespace f4m_142b57d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57d80()
{
}
}   // namespace f4m_142b57d80

// @f4 0x142b57d90
namespace f4m_142b57d90 {
extern unsigned char DAT_1458cd038[];

// An entry of the handle table holds an atomically reference-counted object pointer.
struct RefCountedHandle {
    void** vtable;             // object vtable, offset 0
    volatile long refCount;    // reference count, offset 8
};

// HandleEntries is an array of 16-byte slots, each holding one of those pointers.
struct HandleSlot {
    RefCountedHandle* handle;
    char unused[8];
};

typedef void (__fastcall *HandleDestructor)(RefCountedHandle*);

// dynamic atexit destructor for BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries  // src: PDB 1.10.155
void FUN_142b57d90()
{
    int index = 0x1FFFFF;
    HandleSlot* cursor = reinterpret_cast<HandleSlot*>(DAT_1458cd038);

    do
    {
        HandleSlot* slot = --cursor;
        RefCountedHandle* handle = slot->handle;
        if (handle != nullptr)
        {
            unsigned int remaining = _InterlockedDecrement(&handle->refCount);
            if ((remaining & 0x3FF) == 0)
                ((HandleDestructor*)handle->vtable)[1](handle);
        }
    } while (--index >= 0);
}
}   // namespace f4m_142b57d90

// @f4 0x142b57df0
namespace f4m_142b57df0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57df0()
{
}
}   // namespace f4m_142b57df0

// @f4 0x142b57e00
namespace f4m_142b57e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57e00()
{
}
}   // namespace f4m_142b57e00

// @f4 0x142b57e10
namespace f4m_142b57e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b57e10()
{
}
}   // namespace f4m_142b57e10

// @f4 0x142b57e20
namespace f4m_142b57e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7a08;
void FUN_14015ee60(void *object);

void FUN_142b57e20() { FUN_14015ee60(&DAT_1436d7a08); }
}   // namespace f4m_142b57e20

// @f4 0x142b57e30
namespace f4m_142b57e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d41b0;
void FUN_1402d1cf0(void *object);

void FUN_142b57e30() { FUN_1402d1cf0(&DAT_1458d41b0); }
}   // namespace f4m_142b57e30

// @f4 0x142b57e40
namespace f4m_142b57e40 {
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

// The INI setting "bShowLLRandomRolls:Debug".
extern SettingT<INISettingCollection> DAT_1436d7a30;

// Exit-time destructor of the INI setting "bShowLLRandomRolls:Debug".  src: STRING "bShowLLRandomRolls:Debug" (the setting's key)
void DestroyINISetting_bShowLLRandomRolls_Debug()
{
    DAT_1436d7a30.~SettingT();
}
}   // namespace f4m_142b57e40
