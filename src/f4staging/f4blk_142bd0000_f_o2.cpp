// src/f4staging/f4blk_142bd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bdf010
namespace f4m_142bdf010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7290;
void FUN_141b41e60(void *object);

void FUN_142bdf010() { FUN_141b41e60(&DAT_145ac7290); }
}   // namespace f4m_142bdf010

// @f4 0x142bdf020
namespace f4m_142bdf020 {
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
void DestroyNiPtrArray_142bdf020() {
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
}   // namespace f4m_142bdf020

// @f4 0x142bdf080
namespace f4m_142bdf080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf080()
{
}
}   // namespace f4m_142bdf080

// @f4 0x142bdf090
namespace f4m_142bdf090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf090()
{
}
}   // namespace f4m_142bdf090

// @f4 0x142bdf0a0
namespace f4m_142bdf0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0a0()
{
}
}   // namespace f4m_142bdf0a0

// @f4 0x142bdf0b0
namespace f4m_142bdf0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0b0()
{
}
}   // namespace f4m_142bdf0b0

// @f4 0x142bdf0c0
namespace f4m_142bdf0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0c0()
{
}
}   // namespace f4m_142bdf0c0

// @f4 0x142bdf0d0
namespace f4m_142bdf0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0d0()
{
}
}   // namespace f4m_142bdf0d0

// @f4 0x142bdf0e0
namespace f4m_142bdf0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0e0()
{
}
}   // namespace f4m_142bdf0e0

// @f4 0x142bdf0f0
namespace f4m_142bdf0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf0f0()
{
}
}   // namespace f4m_142bdf0f0

// @f4 0x142bdf100
namespace f4m_142bdf100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf100()
{
}
}   // namespace f4m_142bdf100

// @f4 0x142bdf110
namespace f4m_142bdf110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf110()
{
}
}   // namespace f4m_142bdf110

// @f4 0x142bdf120
namespace f4m_142bdf120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf120()
{
}
}   // namespace f4m_142bdf120

// @f4 0x142bdf130
namespace f4m_142bdf130 {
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
void DestroyNiPtrArray_142bdf130() {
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
}   // namespace f4m_142bdf130

// @f4 0x142bdf190
namespace f4m_142bdf190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf190()
{
}
}   // namespace f4m_142bdf190

// @f4 0x142bdf1a0
namespace f4m_142bdf1a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf1a0()
{
}
}   // namespace f4m_142bdf1a0

// @f4 0x142bdf1b0
namespace f4m_142bdf1b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf1b0()
{
}
}   // namespace f4m_142bdf1b0

// @f4 0x142bdf1c0
namespace f4m_142bdf1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bdf1c0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bdf1c0

// @f4 0x142bdf1d0
namespace f4m_142bdf1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bdf1d0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bdf1d0

// @f4 0x142bdf1e0
namespace f4m_142bdf1e0 {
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
void FUN_142bdf1e0()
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
}   // namespace f4m_142bdf1e0

// @f4 0x142bdf240
namespace f4m_142bdf240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf240()
{
}
}   // namespace f4m_142bdf240

// @f4 0x142bdf250
namespace f4m_142bdf250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf250()
{
}
}   // namespace f4m_142bdf250

// @f4 0x142bdf260
namespace f4m_142bdf260 {
// Object whose low 10 bits of the count at 0x08 are its references (BSHandleRefObject).
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCountAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the handle table: the object and its handle bits.
struct HandleEntry
{
    BSHandleRefObject* object;
    uint64_t handleBits;  // 0x08

    ~HandleEntry()
    {
        if (object)
            object->DecRef();
    }
};

extern HandleEntry DAT_1438cd038[0x200000];

// At-exit destructor of the handle table: releases every slot, last to first.
void FUN_142bdf260()
{
    int i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142bdf260

// @f4 0x142bdf2c0
namespace f4m_142bdf2c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf2c0()
{
}
}   // namespace f4m_142bdf2c0

// @f4 0x142bdf2d0
namespace f4m_142bdf2d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf2d0()
{
}
}   // namespace f4m_142bdf2d0

// @f4 0x142bdf2e0
namespace f4m_142bdf2e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf2e0()
{
}
}   // namespace f4m_142bdf2e0

// @f4 0x142bdf2f0
namespace f4m_142bdf2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf2f0()
{
}
}   // namespace f4m_142bdf2f0

// @f4 0x142bdf300
namespace f4m_142bdf300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf300()
{
}
}   // namespace f4m_142bdf300

// @f4 0x142bdf310
namespace f4m_142bdf310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf310()
{
}
}   // namespace f4m_142bdf310

// @f4 0x142bdf320
namespace f4m_142bdf320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7380;
void FUN_141b41e60(void *object);

void FUN_142bdf320() { FUN_141b41e60(&DAT_145ac7380); }
}   // namespace f4m_142bdf320

// @f4 0x142bdf330
namespace f4m_142bdf330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7388;
void FUN_141b41e60(void *object);

void FUN_142bdf330() { FUN_141b41e60(&DAT_145ac7388); }
}   // namespace f4m_142bdf330

// @f4 0x142bdf340
namespace f4m_142bdf340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7390;
void FUN_141b41e60(void *object);

void FUN_142bdf340() { FUN_141b41e60(&DAT_145ac7390); }
}   // namespace f4m_142bdf340

// @f4 0x142bdf350
namespace f4m_142bdf350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac73a8;
void FUN_141b41e60(void *object);

void FUN_142bdf350() { FUN_141b41e60(&DAT_145ac73a8); }
}   // namespace f4m_142bdf350

// @f4 0x142bdf360
namespace f4m_142bdf360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac73b0;
void FUN_141b41e60(void *object);

void FUN_142bdf360() { FUN_141b41e60(&DAT_145ac73b0); }
}   // namespace f4m_142bdf360

// @f4 0x142bdf370
namespace f4m_142bdf370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7398;
void FUN_141b41e60(void *object);

void FUN_142bdf370() { FUN_141b41e60(&DAT_145ac7398); }
}   // namespace f4m_142bdf370

// @f4 0x142bdf380
namespace f4m_142bdf380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac73a0;
void FUN_141b41e60(void *object);

void FUN_142bdf380() { FUN_141b41e60(&DAT_145ac73a0); }
}   // namespace f4m_142bdf380

// @f4 0x142bdf390
namespace f4m_142bdf390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7378;
void FUN_141b41e60(void *object);

void FUN_142bdf390() { FUN_141b41e60(&DAT_145ac7378); }
}   // namespace f4m_142bdf390

// @f4 0x142bdf3a0
namespace f4m_142bdf3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf3a0()
{
}
}   // namespace f4m_142bdf3a0

// @f4 0x142bdf3b0
namespace f4m_142bdf3b0 {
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
void DestroyNiPtrArray_142bdf3b0() {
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
}   // namespace f4m_142bdf3b0

// @f4 0x142bdf410
namespace f4m_142bdf410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf410()
{
}
}   // namespace f4m_142bdf410

// @f4 0x142bdf420
namespace f4m_142bdf420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf420()
{
}
}   // namespace f4m_142bdf420

// @f4 0x142bdf430
namespace f4m_142bdf430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf430()
{
}
}   // namespace f4m_142bdf430

// @f4 0x142bdf440
namespace f4m_142bdf440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf440()
{
}
}   // namespace f4m_142bdf440

// @f4 0x142bdf450
namespace f4m_142bdf450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf450()
{
}
}   // namespace f4m_142bdf450

// @f4 0x142bdf460
namespace f4m_142bdf460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf460()
{
}
}   // namespace f4m_142bdf460

// @f4 0x142bdf470
namespace f4m_142bdf470 {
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
void DestroyNiPtrArray_142bdf470() {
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
}   // namespace f4m_142bdf470

// @f4 0x142bdf4d0
namespace f4m_142bdf4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf4d0()
{
}
}   // namespace f4m_142bdf4d0

// @f4 0x142bdf4e0
namespace f4m_142bdf4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf4e0()
{
}
}   // namespace f4m_142bdf4e0

// @f4 0x142bdf4f0
namespace f4m_142bdf4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf4f0()
{
}
}   // namespace f4m_142bdf4f0

// @f4 0x142bdf500
namespace f4m_142bdf500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf500()
{
}
}   // namespace f4m_142bdf500

// @f4 0x142bdf510
namespace f4m_142bdf510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf510()
{
}
}   // namespace f4m_142bdf510

// @f4 0x142bdf520
namespace f4m_142bdf520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdf520()
{
}
}   // namespace f4m_142bdf520

// @f4 0x142bdf530
namespace f4m_142bdf530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bdf530() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bdf530

// @f4 0x142bdf540
namespace f4m_142bdf540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142bdf540() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142bdf540

// @f4 0x142bdf550
namespace f4m_142bdf550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bdf550() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bdf550

// @f4 0x142bdf560
namespace f4m_142bdf560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142bdf560() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142bdf560

// @f4 0x142bdf570
namespace f4m_142bdf570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bdf570() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bdf570

// @f4 0x142bdf580
namespace f4m_142bdf580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bdf580() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bdf580

// @f4 0x142bdf590
namespace f4m_142bdf590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bdf590() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bdf590

// @f4 0x142bdf5a0
namespace f4m_142bdf5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bdf5a0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bdf5a0

// @f4 0x142bdf5b0
namespace f4m_142bdf5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bdf5b0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bdf5b0

// @f4 0x142bdf5c0
namespace f4m_142bdf5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bdf5c0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bdf5c0

// @f4 0x142bdf5d0
namespace f4m_142bdf5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bdf5d0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bdf5d0

// @f4 0x142bdf5e0
namespace f4m_142bdf5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bdf5e0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bdf5e0

// @f4 0x142bdf5f0
namespace f4m_142bdf5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bdf5f0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bdf5f0

// @f4 0x142bdf600
namespace f4m_142bdf600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143794df8;
void FUN_140e69ee0(void *object);

void FUN_142bdf600() { FUN_140e69ee0(&DAT_143794df8); }
}   // namespace f4m_142bdf600

// @f4 0x142bdf610
namespace f4m_142bdf610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d42418;
extern void* DAT_143794e20;

void FUN_142bdf610()
{
    DAT_143794e20 = &DAT_142d42418;
}
}   // namespace f4m_142bdf610

// @f4 0x142bdf660
namespace f4m_142bdf660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d42448;
extern void* DAT_143794e28;

void FUN_142bdf660()
{
    DAT_143794e28 = &DAT_142d42448;
}
}   // namespace f4m_142bdf660

// @f4 0x142bdf6f0
namespace f4m_142bdf6f0 {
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

// The INI setting "fFlightLandingSearchStartDist:Pathfinding".
extern SettingT<INISettingCollection> DAT_143794da8;

// Exit-time destructor of the INI setting "fFlightLandingSearchStartDist:Pathfinding".  src: STRING "fFlightLandingSearchStartDist:Pathfinding" (the setting's key)
void DestroyINISetting_fFlightLandingSearchStartDist_Pathfinding()
{
    DAT_143794da8.~SettingT();
}
}   // namespace f4m_142bdf6f0

// @f4 0x142bdf870
namespace f4m_142bdf870 {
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

// The INI setting "fSpecialIdlePickTime:Animation".
extern SettingT<INISettingCollection> DAT_143794dd8;

// Exit-time destructor of the INI setting "fSpecialIdlePickTime:Animation".  src: STRING "fSpecialIdlePickTime:Animation" (the setting's key)
void DestroyINISetting_fSpecialIdlePickTime_Animation()
{
    DAT_143794dd8.~SettingT();
}
}   // namespace f4m_142bdf870

// @f4 0x142bdf8b0
namespace f4m_142bdf8b0 {
// BSResource entry-DB stand-ins: include/ does not define these types.
// Source shape of EntryBucketQueue::Push is the one recorded in technique L0545
// (a 32-bit add, then a size_t mask), which keeps the +1 add alive.
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipSynchEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x4e0];

        EntryBucketQueue<LipSynchEntry, 2> ReleaseQueue;
    };
}

// The static lip-synch handle, whose destruction this function performs.
struct RHandleType
{
    BSResource::LipSynchEntry* pEntry;
};

extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;
extern RHandleType DAT_145ac74f8;

// src: PC_PDB_2019 0x142bdf8b0
void FUN_142bdf8b0()
{
    BSResource::LipSynchEntry* pEntry = DAT_145ac74f8.pEntry;
    if (pEntry)
    {
        BSResource::EntryDB<LipSynchAnimDB::DBTraits>* pDB = DAT_1458d0790;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
        {
            pDB->ReleaseQueue.Push(pEntry);
        }
    }
}
}   // namespace f4m_142bdf8b0

// @f4 0x142bdf950
namespace f4m_142bdf950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7508;
void FUN_141b41e60(void *object);

void FUN_142bdf950() { FUN_141b41e60(&DAT_145ac7508); }
}   // namespace f4m_142bdf950

// @f4 0x142bdf960
namespace f4m_142bdf960 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ListNode;
void FUN_1400aa8e0(ListNode* node);

// A node of a singly linked list, freed through the engine's heap.
struct ListNode {
    ~ListNode() { FUN_1400aa8e0(this); }
    void operator delete(void* block) { FUN_141b0f2e0(GetMemoryManager(), block, false); }

    void* item;
    ListNode* next;
};

extern ListNode* DAT_145ac79a0;
extern ListNode* DAT_145ac7998;

// Exit-time teardown of a global list: unlinks and deletes the nodes one by one from the head, then clears the
// second pointer.
void FUN_142bdf960()
{
    while (DAT_145ac79a0) {
        ListNode* next = DAT_145ac79a0->next;
        DAT_145ac79a0->next = 0;
        delete DAT_145ac79a0;
        DAT_145ac79a0 = next;
    }
    DAT_145ac7998 = 0;
}
}   // namespace f4m_142bdf960

// @f4 0x142bdf9f0
namespace f4m_142bdf9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac79d0;
void FUN_141b41e60(void *object);

void FUN_142bdf9f0() { FUN_141b41e60(&DAT_145ac79d0); }
}   // namespace f4m_142bdf9f0

// @f4 0x142bdfa00
namespace f4m_142bdfa00 {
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
void DestroyNiPtrArray_142bdfa00() {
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
}   // namespace f4m_142bdfa00

// @f4 0x142bdfac0
namespace f4m_142bdfac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bdfac0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bdfac0

// @f4 0x142bdfad0
namespace f4m_142bdfad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142bdfad0() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142bdfad0

// @f4 0x142bdfae0
namespace f4m_142bdfae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bdfae0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bdfae0

// @f4 0x142bdfaf0
namespace f4m_142bdfaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142bdfaf0() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142bdfaf0

// @f4 0x142bdfb00
namespace f4m_142bdfb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bdfb00() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bdfb00

// @f4 0x142bdfb10
namespace f4m_142bdfb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bdfb10() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bdfb10

// @f4 0x142bdfb20
namespace f4m_142bdfb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bdfb20() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bdfb20

// @f4 0x142bdfb30
namespace f4m_142bdfb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bdfb30() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bdfb30

// @f4 0x142bdfb40
namespace f4m_142bdfb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bdfb40() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bdfb40

// @f4 0x142bdfb50
namespace f4m_142bdfb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bdfb50() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bdfb50

// @f4 0x142bdfb60
namespace f4m_142bdfb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bdfb60() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bdfb60

// @f4 0x142bdfb70
namespace f4m_142bdfb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bdfb70() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bdfb70

// @f4 0x142bdfb80
namespace f4m_142bdfb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bdfb80() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bdfb80

// @f4 0x142bdfb90
namespace f4m_142bdfb90 {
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
extern void* DAT_143795198;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bAllowShadowcasterNPCLights:Display" (the key of the setting at DAT_143795198)
void DestroyINIPrefSetting_bAllowShadowcasterNPCLights_Display()
{
	DAT_143795198 = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->Remove(reinterpret_cast<Setting*>(&DAT_143795198));
	FUN_141c91ef0(&DAT_143795198);
}
}   // namespace f4m_142bdfb90

// @f4 0x142bdfe50
namespace f4m_142bdfe50 {
class RefObject_142bdfe50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bdfe50* DAT_145ac79b8;

// Releases the reference held at 0x145ac79b8 and clears it.
void FUN_142bdfe50()
{
    if (DAT_145ac79b8) {
        DAT_145ac79b8->RemoveReference();
    }
    DAT_145ac79b8 = 0;
}
}   // namespace f4m_142bdfe50

// @f4 0x142bdfeb0
namespace f4m_142bdfeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdfeb0()
{
}
}   // namespace f4m_142bdfeb0

// @f4 0x142bdfec0
namespace f4m_142bdfec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143795270;
void FUN_14054a210(void *object);

void FUN_142bdfec0() { FUN_14054a210(&DAT_143795270); }
}   // namespace f4m_142bdfec0

// @f4 0x142bdfed0
namespace f4m_142bdfed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437952a0;
void FUN_14054a210(void *object);

void FUN_142bdfed0() { FUN_14054a210(&DAT_1437952a0); }
}   // namespace f4m_142bdfed0

// @f4 0x142bdfee0
namespace f4m_142bdfee0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry_142bdfee0
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry_142bdfee0 DAT_1438cd030[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void FUN_142bdfee0()
{
    HandleEntry_142bdfee0* entry = &DAT_1438cd030[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_142bdfee0

// @f4 0x142bdff40
namespace f4m_142bdff40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdff40()
{
}
}   // namespace f4m_142bdff40

// @f4 0x142bdff50
namespace f4m_142bdff50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdff50()
{
}
}   // namespace f4m_142bdff50

// @f4 0x142bdff60
namespace f4m_142bdff60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdff60()
{
}
}   // namespace f4m_142bdff60

// @f4 0x142bdff70
namespace f4m_142bdff70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdff70()
{
}
}   // namespace f4m_142bdff70

// @f4 0x142bdff80
namespace f4m_142bdff80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bdff80()
{
}
}   // namespace f4m_142bdff80

// @f4 0x142bdff90
namespace f4m_142bdff90 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_145ac7a78;

void FUN_142bdff90()
{
    DeleteCriticalSection(&DAT_145ac7a78);
}
}   // namespace f4m_142bdff90

// @f4 0x142bdffc0
namespace f4m_142bdffc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac7a68;
void FUN_1400aa8e0(void *object);

void FUN_142bdffc0() { FUN_1400aa8e0(&DAT_145ac7a68); }
}   // namespace f4m_142bdffc0

// @f4 0x142bdffd0
namespace f4m_142bdffd0 {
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
void FUN_142bdffd0()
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
}   // namespace f4m_142bdffd0
