// src/f4staging/f4blk_142b60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b62000
namespace f4m_142b62000 {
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

// The INI setting "bDisplayCutPlanes:Dismemberment".
extern SettingT<INISettingCollection> DAT_1436e00c8;

// Exit-time destructor of the INI setting "bDisplayCutPlanes:Dismemberment".  src: STRING "bDisplayCutPlanes:Dismemberment" (the setting's key)
void DestroyINISetting_bDisplayCutPlanes_Dismemberment()
{
    DAT_1436e00c8.~SettingT();
}
}   // namespace f4m_142b62000

// @f4 0x142b62040
namespace f4m_142b62040 {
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

// The INI setting "iNumSteps:Dismemberment".
extern SettingT<INISettingCollection> DAT_1436e00b0;

// Exit-time destructor of the INI setting "iNumSteps:Dismemberment".  src: STRING "iNumSteps:Dismemberment" (the setting's key)
void DestroyINISetting_iNumSteps_Dismemberment()
{
    DAT_1436e00b0.~SettingT();
}
}   // namespace f4m_142b62040

// @f4 0x142b62080
namespace f4m_142b62080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e29e8;
void FUN_141b41e60(void *object);

void FUN_142b62080() { FUN_141b41e60(&DAT_1458e29e8); }
}   // namespace f4m_142b62080

// @f4 0x142b62090
namespace f4m_142b62090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2a00;
void FUN_141b41e60(void *object);

void FUN_142b62090() { FUN_141b41e60(&DAT_1458e2a00); }
}   // namespace f4m_142b62090

// @f4 0x142b620a0
namespace f4m_142b620a0 {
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

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> DAT_1436e0098;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    DAT_1436e0098.~SettingT();
}
}   // namespace f4m_142b620a0

// @f4 0x142b620e0
namespace f4m_142b620e0 {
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
void DestroyNiPtrArray_142b620e0() {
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
}   // namespace f4m_142b620e0

// @f4 0x142b62140
namespace f4m_142b62140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62140()
{
}
}   // namespace f4m_142b62140

// @f4 0x142b62150
namespace f4m_142b62150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62150()
{
}
}   // namespace f4m_142b62150

// @f4 0x142b62160
namespace f4m_142b62160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62160()
{
}
}   // namespace f4m_142b62160

// @f4 0x142b62170
namespace f4m_142b62170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62170()
{
}
}   // namespace f4m_142b62170

// @f4 0x142b62180
namespace f4m_142b62180 {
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
void FUN_142b62180()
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
}   // namespace f4m_142b62180

// @f4 0x142b621e0
namespace f4m_142b621e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b621e0()
{
}
}   // namespace f4m_142b621e0

// @f4 0x142b621f0
namespace f4m_142b621f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b621f0()
{
}
}   // namespace f4m_142b621f0

// @f4 0x142b62200
namespace f4m_142b62200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62200()
{
}
}   // namespace f4m_142b62200

// @f4 0x142b62210
namespace f4m_142b62210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62210()
{
}
}   // namespace f4m_142b62210

// @f4 0x142b62220
namespace f4m_142b62220 {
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
void DestroyNiPtrArray_142b62220() {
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
}   // namespace f4m_142b62220

// @f4 0x142b62280
namespace f4m_142b62280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62280()
{
}
}   // namespace f4m_142b62280

// @f4 0x142b62290
namespace f4m_142b62290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62290()
{
}
}   // namespace f4m_142b62290

// @f4 0x142b622a0
namespace f4m_142b622a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b622a0()
{
}
}   // namespace f4m_142b622a0

// @f4 0x142b622b0
namespace f4m_142b622b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b622b0()
{
}
}   // namespace f4m_142b622b0

// @f4 0x142b622c0
namespace f4m_142b622c0 {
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
void DestroyNiPtrArray_142b622c0() {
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
}   // namespace f4m_142b622c0

// @f4 0x142b62320
namespace f4m_142b62320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62320()
{
}
}   // namespace f4m_142b62320

// @f4 0x142b62330
namespace f4m_142b62330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62330()
{
}
}   // namespace f4m_142b62330

// @f4 0x142b62340
namespace f4m_142b62340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62340()
{
}
}   // namespace f4m_142b62340

// @f4 0x142b62350
namespace f4m_142b62350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62350()
{
}
}   // namespace f4m_142b62350

// @f4 0x142b62360
namespace f4m_142b62360 {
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
void DestroyNiPtrArray_142b62360() {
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
}   // namespace f4m_142b62360

// @f4 0x142b623c0
namespace f4m_142b623c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b623c0()
{
}
}   // namespace f4m_142b623c0

// @f4 0x142b623d0
namespace f4m_142b623d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b623d0()
{
}
}   // namespace f4m_142b623d0

// @f4 0x142b623e0
namespace f4m_142b623e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b623e0()
{
}
}   // namespace f4m_142b623e0

// @f4 0x142b623f0
namespace f4m_142b623f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2be8;
void FUN_1402ca7e0(void *object);

void FUN_142b623f0() { FUN_1402ca7e0(&DAT_1458e2be8); }
}   // namespace f4m_142b623f0

// @f4 0x142b62430
namespace f4m_142b62430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2cf8;
void FUN_1402cc2d0(void *object);

void FUN_142b62430() { FUN_1402cc2d0(&DAT_1458e2cf8); }
}   // namespace f4m_142b62430

// @f4 0x142b62440
namespace f4m_142b62440 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1458e2cd8;

void FUN_142b62440()
{
    DAT_1458e2cd8 = &DAT_142c6c318;
}
}   // namespace f4m_142b62440

// @f4 0x142b62450
namespace f4m_142b62450 {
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
void DestroyNiPtrArray_142b62450() {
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
}   // namespace f4m_142b62450

// @f4 0x142b62510
namespace f4m_142b62510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c6c318;
extern void* DAT_1458e2e38;

void FUN_142b62510()
{
    DAT_1458e2e38 = &DAT_142c6c318;
}
}   // namespace f4m_142b62510

// @f4 0x142b62540
namespace f4m_142b62540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2e40;
void FUN_1402d1cf0(void *object);

void FUN_142b62540() { FUN_1402d1cf0(&DAT_1458e2e40); }
}   // namespace f4m_142b62540

// @f4 0x142b62580
namespace f4m_142b62580 {
extern unsigned char DAT_142c6d038[];
extern void* DAT_1436e0d18;
void FUN_140151af0(void*);
void FUN_140151c30(unsigned char);

void FUN_142b62580()
{
    DAT_1436e0d18 = DAT_142c6d038;
    FUN_140151c30(0x6f);
    FUN_140151af0(&DAT_1436e0d18);
}
}   // namespace f4m_142b62580

// @f4 0x142b62750
namespace f4m_142b62750 {
extern unsigned char DAT_1436e12f8[];
void FUN_1402e2c40(void*, void (*)(), unsigned char);
void FUN_1402e3780(void*);
void FUN_1402e4250();

void FUN_142b62750()
{
    FUN_1402e2c40(DAT_1436e12f8, FUN_1402e4250, 1);
    FUN_1402e3780(DAT_1436e12f8);
}
}   // namespace f4m_142b62750

// @f4 0x142b627b0
namespace f4m_142b627b0 {
// Global singleton storage and its vftable.  src: RTTI / vtable in the executable
extern "C" {
    extern unsigned char DAT_142c6eb78[];
    extern void* DAT_1436e13f8;
    void FUN_140151c30(unsigned char);
    void FUN_140151af0(void**);
}

void FUN_142b627b0()
{
    DAT_1436e13f8 = DAT_142c6eb78;
    FUN_140151c30(0x8d);
    FUN_140151af0(&DAT_1436e13f8);
}
}   // namespace f4m_142b627b0

// @f4 0x142b629a0
namespace f4m_142b629a0 {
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
void FUN_142b629a0()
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
}   // namespace f4m_142b629a0

// @f4 0x142b62a40
namespace f4m_142b62a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2ed0;
void FUN_1402d1cf0(void *object);

void FUN_142b62a40() { FUN_1402d1cf0(&DAT_1458e2ed0); }
}   // namespace f4m_142b62a40

// @f4 0x142b62a50
namespace f4m_142b62a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2f08;
void FUN_1402d1cf0(void *object);

void FUN_142b62a50() { FUN_1402d1cf0(&DAT_1458e2f08); }
}   // namespace f4m_142b62a50

// @f4 0x142b62a60
namespace f4m_142b62a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e1828;
void FUN_1402e9b40(void *object);

void FUN_142b62a60() { FUN_1402e9b40(&DAT_1436e1828); }
}   // namespace f4m_142b62a60

// @f4 0x142b62a70
namespace f4m_142b62a70 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436e17d8;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b62a70()
{
    DAT_1436e17d8.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e17d8);
    FUN_141c91ef0(&DAT_1436e17d8);
}
}   // namespace f4m_142b62a70

// @f4 0x142b62ab0
namespace f4m_142b62ab0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iCraftingAptitudeComponentSecondary" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e17f0;

void SettingDestructor_iCraftingAptitudeComponentSecondary()
{
    DAT_1436e17f0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e17f0);

    FUN_141c91ef0(&DAT_1436e17f0);
}
}   // namespace f4m_142b62ab0

// @f4 0x142b62af0
namespace f4m_142b62af0 {
struct Setting;
struct GameSettingCollection;

extern "C" {
void FUN_1400240b0();
void FUN_141c91ef0(Setting* pSetting);
extern const unsigned char DAT_142c4a918[];
extern GameSettingCollection* DAT_1458e1030;
extern Setting DAT_1436e1808;
}

// Global setting object; only its vftable pointer is touched here. // src: PDB 1.10.155
struct Setting {
    const void* __vftable;
};

// Game setting collection; Remove is the third virtual slot (offset 0x10). // src: PDB 1.10.155
struct GameSettingCollection {
    virtual void slot0();
    virtual void slot1();
    virtual void Remove(Setting* pSetting);
};

// dynamic atexit destructor for iCraftingAptitudeComponentTertiary // src: PDB 1.10.155
void FUN_142b62af0()
{
    DAT_1436e1808.__vftable = DAT_142c4a918;
    FUN_1400240b0();
    GameSettingCollection* pCollection = DAT_1458e1030;
    pCollection->Remove(&DAT_1436e1808);
    FUN_141c91ef0(&DAT_1436e1808);
}
}   // namespace f4m_142b62af0

// @f4 0x142b62b60
namespace f4m_142b62b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62b60()
{
}
}   // namespace f4m_142b62b60

// @f4 0x142b62b70
namespace f4m_142b62b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62b70()
{
}
}   // namespace f4m_142b62b70

// @f4 0x142b62b80
namespace f4m_142b62b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62b80()
{
}
}   // namespace f4m_142b62b80

// @f4 0x142b62b90
namespace f4m_142b62b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142b62b90()
{
}
}   // namespace f4m_142b62b90

// @f4 0x142b62d50
namespace f4m_142b62d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2f78;
void FUN_1402d1cf0(void *object);

void FUN_142b62d50() { FUN_1402d1cf0(&DAT_1458e2f78); }
}   // namespace f4m_142b62d50

// @f4 0x142b62dc0
namespace f4m_142b62dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e2148;
void FUN_1402f5ad0(void *object);

void FUN_142b62dc0() { FUN_1402f5ad0(&DAT_1436e2148); }
}   // namespace f4m_142b62dc0

// @f4 0x142b62dd0
namespace f4m_142b62dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436e2118;
void FUN_1402f5a10(void *object);

void FUN_142b62dd0() { FUN_1402f5a10(&DAT_1436e2118); }
}   // namespace f4m_142b62dd0

// @f4 0x142b62de0
namespace f4m_142b62de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3068;
void FUN_141b41e60(void *object);

void FUN_142b62de0() { FUN_141b41e60(&DAT_1458e3068); }
}   // namespace f4m_142b62de0

// @f4 0x142b62df0
namespace f4m_142b62df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3070;
void FUN_141b41e60(void *object);

void FUN_142b62df0() { FUN_141b41e60(&DAT_1458e3070); }
}   // namespace f4m_142b62df0

// @f4 0x142b62e00
namespace f4m_142b62e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2fc0;
void FUN_1402d1cf0(void *object);

void FUN_142b62e00() { FUN_1402d1cf0(&DAT_1458e2fc0); }
}   // namespace f4m_142b62e00

// @f4 0x142b62e10
namespace f4m_142b62e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3030;
void FUN_1402d1cf0(void *object);

void FUN_142b62e10() { FUN_1402d1cf0(&DAT_1458e3030); }
}   // namespace f4m_142b62e10

// @f4 0x142b62e20
namespace f4m_142b62e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e2ff8;
void FUN_1402d1cf0(void *object);

void FUN_142b62e20() { FUN_1402d1cf0(&DAT_1458e2ff8); }
}   // namespace f4m_142b62e20

// @f4 0x142b62e30
namespace f4m_142b62e30 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void FUN_1400240b0();
void FUN_141c91ef0(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting DAT_1436e2170;
extern SettingCollection* DAT_1458e1030;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void FUN_142b62e30()
{
    DAT_1436e2170.vtable = DAT_142c4a918;
    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e2170);
    FUN_141c91ef0(&DAT_1436e2170);
}
}   // namespace f4m_142b62e30

// @f4 0x142b62e70
namespace f4m_142b62e70 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iLootJoyEpicTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fc0;

void SettingDestructor_iLootJoyEpicTiersAllowedBelow()
{
    DAT_1436e1fc0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1fc0);

    FUN_141c91ef0(&DAT_1436e1fc0);
}
}   // namespace f4m_142b62e70

// @f4 0x142b62eb0
namespace f4m_142b62eb0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iLootJoyLevelsPerTier" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1f78;

void SettingDestructor_iLootJoyLevelsPerTier()
{
    DAT_1436e1f78 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1f78);

    FUN_141c91ef0(&DAT_1436e1f78);
}
}   // namespace f4m_142b62eb0

// @f4 0x142b62ef0
namespace f4m_142b62ef0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iLootJoyLvlsPerTierScaledOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1f90;

void SettingDestructor_iLootJoyLvlsPerTierScaledOffset()
{
    DAT_1436e1f90 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1f90);

    FUN_141c91ef0(&DAT_1436e1f90);
}
}   // namespace f4m_142b62ef0

// @f4 0x142b62f30
namespace f4m_142b62f30 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iLootJoyMaxRankDefault" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fd8;

void SettingDestructor_iLootJoyMaxRankDefault()
{
    DAT_1436e1fd8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1fd8);

    FUN_141c91ef0(&DAT_1436e1fd8);
}
}   // namespace f4m_142b62f30

// @f4 0x142b62f70
namespace f4m_142b62f70 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "iLootJoyStandardTiersAllowedBelow" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1fa8;

void SettingDestructor_iLootJoyStandardTiersAllowedBelow()
{
    DAT_1436e1fa8 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1fa8);

    FUN_141c91ef0(&DAT_1436e1fa8);
}
}   // namespace f4m_142b62f70

// @f4 0x142b62fb0
namespace f4m_142b62fb0 {
extern unsigned char DAT_142c71ca8[];
extern void* DAT_1436e2188;
void FUN_140151af0(void*);
void FUN_140151c30(unsigned char);

void FUN_142b62fb0()
{
    DAT_1436e2188 = DAT_142c71ca8;
    FUN_140151c30(0x90);
    FUN_140151af0(&DAT_1436e2188);
}
}   // namespace f4m_142b62fb0

// @f4 0x142b62fe0
namespace f4m_142b62fe0 {
extern "C" void FUN_1400240b0();
extern "C" void FUN_141c91ef0(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *DAT_1458e1030;

// src: STRING "sRankSuffix00" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1436e1ff0;

void SettingDestructor_sRankSuffix00()
{
    DAT_1436e1ff0 = &DAT_142c4a918;

    FUN_1400240b0();
    DAT_1458e1030->Remove(&DAT_1436e1ff0);

    FUN_141c91ef0(&DAT_1436e1ff0);
}
}   // namespace f4m_142b62fe0
