// src/f4staging/f4blk_142bb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bbe000
namespace f4m_142bbe000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe000()
{
}
}   // namespace f4m_142bbe000

// @f4 0x142bbe010
namespace f4m_142bbe010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe010()
{
}
}   // namespace f4m_142bbe010

// @f4 0x142bbe020
namespace f4m_142bbe020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe020()
{
}
}   // namespace f4m_142bbe020

// @f4 0x142bbe030
namespace f4m_142bbe030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe030()
{
}
}   // namespace f4m_142bbe030

// @f4 0x142bbe040
namespace f4m_142bbe040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe040()
{
}
}   // namespace f4m_142bbe040

// @f4 0x142bbe050
namespace f4m_142bbe050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06108;
void FUN_140776f20(void *object);

void FUN_142bbe050() { FUN_140776f20(&DAT_145a06108); }
}   // namespace f4m_142bbe050

// @f4 0x142bbe060
namespace f4m_142bbe060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cff8d0;
extern void* DAT_145a060f0;

void FUN_142bbe060()
{
    DAT_145a060f0 = &DAT_142cff8d0;
}
}   // namespace f4m_142bbe060

// @f4 0x142bbe070
namespace f4m_142bbe070 {
// Object whose low 10 bits of the word at 0x08 count references.
class HandleObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();  // slot 1

    volatile long refCountAndFlags;  // 0x08
};

// One slot of the global handle table.
struct HandleEntry
{
    HandleObject* object;
    uint64_t data;
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time cleanup of the handle table: releases every slot's object, last slot first.
void FUN_142bbe070()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = &DAT_1438cd038[0x200000];
    for (; remaining >= 0; --remaining)
    {
        --entry;
        HandleObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndFlags) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142bbe070

// @f4 0x142bbe100
namespace f4m_142bbe100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06740;
void FUN_1402d1cf0(void *object);

void FUN_142bbe100() { FUN_1402d1cf0(&DAT_145a06740); }
}   // namespace f4m_142bbe100

// @f4 0x142bbe110
namespace f4m_142bbe110 {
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

// The INI setting "fExpensiveDoorCost:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744d08;

// Exit-time destructor of the INI setting "fExpensiveDoorCost:Pathfinding".  src: STRING "fExpensiveDoorCost:Pathfinding" (the setting's key)
void DestroyINISetting_fExpensiveDoorCost_Pathfinding()
{
    DAT_143744d08.~SettingT();
}
}   // namespace f4m_142bbe110

// @f4 0x142bbe150
namespace f4m_142bbe150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06788;
void FUN_140779200(void *object);

void FUN_142bbe150() { FUN_140779200(&DAT_145a06788); }
}   // namespace f4m_142bbe150

// @f4 0x142bbe160
namespace f4m_142bbe160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffac8;
extern void* DAT_145a06738;

void FUN_142bbe160()
{
    DAT_145a06738 = &DAT_142cffac8;
}
}   // namespace f4m_142bbe160

// @f4 0x142bbe170
namespace f4m_142bbe170 {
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
void DestroyNiPtrArray_142bbe170() {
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
}   // namespace f4m_142bbe170

// @f4 0x142bbe210
namespace f4m_142bbe210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06e18;
void FUN_14077aa70(void *object);

void FUN_142bbe210() { FUN_14077aa70(&DAT_145a06e18); }
}   // namespace f4m_142bbe210

// @f4 0x142bbe220
namespace f4m_142bbe220 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* DAT_145a06dd0;

void FUN_142bbe220()
{
    DAT_145a06dd0 = &DAT_142cffdc0;
}
}   // namespace f4m_142bbe220

// @f4 0x142bbe230
namespace f4m_142bbe230 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07440;

void FUN_142bbe230()
{
    DAT_145a07440 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe230

// @f4 0x142bbe270
namespace f4m_142bbe270 {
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
void DestroyNiPtrArray_142bbe270() {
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
}   // namespace f4m_142bbe270

// @f4 0x142bbe320
namespace f4m_142bbe320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe320()
{
}
}   // namespace f4m_142bbe320

// @f4 0x142bbe330
namespace f4m_142bbe330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe330()
{
}
}   // namespace f4m_142bbe330

// @f4 0x142bbe340
namespace f4m_142bbe340 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a074b8;

void FUN_142bbe340()
{
    DAT_145a074b8 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe340

// @f4 0x142bbe350
namespace f4m_142bbe350 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a074e8;

void FUN_142bbe350()
{
    DAT_145a074e8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe350

// @f4 0x142bbe360
namespace f4m_142bbe360 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a074e0;

void FUN_142bbe360()
{
    DAT_145a074e0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe360

// @f4 0x142bbe370
namespace f4m_142bbe370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe370()
{
}
}   // namespace f4m_142bbe370

// @f4 0x142bbe380
namespace f4m_142bbe380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe380()
{
}
}   // namespace f4m_142bbe380

// @f4 0x142bbe390
namespace f4m_142bbe390 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07510;

void FUN_142bbe390()
{
    DAT_145a07510 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe390

// @f4 0x142bbe3a0
namespace f4m_142bbe3a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07548;

void FUN_142bbe3a0()
{
    DAT_145a07548 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe3a0

// @f4 0x142bbe3b0
namespace f4m_142bbe3b0 {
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
void DestroyNiPtrArray_142bbe3b0() {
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
}   // namespace f4m_142bbe3b0

// @f4 0x142bbe430
namespace f4m_142bbe430 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07560;

void FUN_142bbe430()
{
    DAT_145a07560 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe430

// @f4 0x142bbe440
namespace f4m_142bbe440 {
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
void DestroyNiPtrArray_142bbe440() {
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
}   // namespace f4m_142bbe440

// @f4 0x142bbe4c0
namespace f4m_142bbe4c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07578;

void FUN_142bbe4c0()
{
    DAT_145a07578 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe4c0

// @f4 0x142bbe4d0
namespace f4m_142bbe4d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07588;

void FUN_142bbe4d0()
{
    DAT_145a07588 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe4d0

// @f4 0x142bbe4e0
namespace f4m_142bbe4e0 {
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
void DestroyNiPtrArray_142bbe4e0() {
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
}   // namespace f4m_142bbe4e0

// @f4 0x142bbe560
namespace f4m_142bbe560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075a0;

void FUN_142bbe560()
{
    DAT_145a075a0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe560

// @f4 0x142bbe570
namespace f4m_142bbe570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075b0;

void FUN_142bbe570()
{
    DAT_145a075b0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe570

// @f4 0x142bbe580
namespace f4m_142bbe580 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075c0;

void FUN_142bbe580()
{
    DAT_145a075c0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe580

// @f4 0x142bbe590
namespace f4m_142bbe590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075d0;

void FUN_142bbe590()
{
    DAT_145a075d0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe590

// @f4 0x142bbe5a0
namespace f4m_142bbe5a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075e0;

void FUN_142bbe5a0()
{
    DAT_145a075e0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5a0

// @f4 0x142bbe5b0
namespace f4m_142bbe5b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075f0;

void FUN_142bbe5b0()
{
    DAT_145a075f0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5b0

// @f4 0x142bbe5c0
namespace f4m_142bbe5c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07600;

void FUN_142bbe5c0()
{
    DAT_145a07600 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5c0

// @f4 0x142bbe5d0
namespace f4m_142bbe5d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07610;

void FUN_142bbe5d0()
{
    DAT_145a07610 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5d0

// @f4 0x142bbe5e0
namespace f4m_142bbe5e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07620;

void FUN_142bbe5e0()
{
    DAT_145a07620 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5e0

// @f4 0x142bbe5f0
namespace f4m_142bbe5f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07648;

void FUN_142bbe5f0()
{
    DAT_145a07648 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe5f0

// @f4 0x142bbe600
namespace f4m_142bbe600 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07668;

void FUN_142bbe600()
{
    DAT_145a07668 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe600

// @f4 0x142bbe610
namespace f4m_142bbe610 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07678;

void FUN_142bbe610()
{
    DAT_145a07678 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe610

// @f4 0x142bbe620
namespace f4m_142bbe620 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07670;

void FUN_142bbe620()
{
    DAT_145a07670 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe620

// @f4 0x142bbe630
namespace f4m_142bbe630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe630()
{
}
}   // namespace f4m_142bbe630

// @f4 0x142bbe640
namespace f4m_142bbe640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe640()
{
}
}   // namespace f4m_142bbe640

// @f4 0x142bbe650
namespace f4m_142bbe650 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07698;

void FUN_142bbe650()
{
    DAT_145a07698 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe650

// @f4 0x142bbe660
namespace f4m_142bbe660 {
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
void DestroyNiPtrArray_142bbe660() {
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
}   // namespace f4m_142bbe660

// @f4 0x142bbe6c0
namespace f4m_142bbe6c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe6c0()
{
}
}   // namespace f4m_142bbe6c0

// @f4 0x142bbe6d0
namespace f4m_142bbe6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe6d0()
{
}
}   // namespace f4m_142bbe6d0

// @f4 0x142bbe6e0
namespace f4m_142bbe6e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe6e0()
{
}
}   // namespace f4m_142bbe6e0

// @f4 0x142bbe6f0
namespace f4m_142bbe6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe6f0()
{
}
}   // namespace f4m_142bbe6f0

// @f4 0x142bbe700
namespace f4m_142bbe700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076d8;

void FUN_142bbe700()
{
    DAT_145a076d8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe700

// @f4 0x142bbe710
namespace f4m_142bbe710 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076e0;

void FUN_142bbe710()
{
    DAT_145a076e0 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe710

// @f4 0x142bbe720
namespace f4m_142bbe720 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076f0;

void FUN_142bbe720()
{
    DAT_145a076f0 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe720

// @f4 0x142bbe730
namespace f4m_142bbe730 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076e8;

void FUN_142bbe730()
{
    DAT_145a076e8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe730

// @f4 0x142bbe740
namespace f4m_142bbe740 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076d0;

void FUN_142bbe740()
{
    DAT_145a076d0 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe740

// @f4 0x142bbe750
namespace f4m_142bbe750 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a076f8;

void FUN_142bbe750()
{
    DAT_145a076f8 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe750

// @f4 0x142bbe760
namespace f4m_142bbe760 {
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

// The INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".
extern SettingT<INISettingCollection> DAT_143748470;

// Exit-time destructor of the INI setting "bFlightFavorXYCorrectionOnPathFailure:Pathfinding".  src: STRING "bFlightFavorXYCorrectionOnPathFailure:Pathfinding" (the setting's key)
void DestroyINISetting_bFlightFavorXYCorrectionOnPathFailure_Pathfinding()
{
    DAT_143748470.~SettingT();
}
}   // namespace f4m_142bbe760

// @f4 0x142bbe7e0
namespace f4m_142bbe7e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07738;

void FUN_142bbe7e0()
{
    DAT_145a07738 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe7e0

// @f4 0x142bbe7f0
namespace f4m_142bbe7f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07758;

void FUN_142bbe7f0()
{
    DAT_145a07758 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe7f0

// @f4 0x142bbe800
namespace f4m_142bbe800 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07778;

void FUN_142bbe800()
{
    DAT_145a07778 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe800

// @f4 0x142bbe810
namespace f4m_142bbe810 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145a07798;

void FUN_142bbe810()
{
    DAT_145a07798 = &DAT_142c69d00;
}
}   // namespace f4m_142bbe810

// @f4 0x142bbe820
namespace f4m_142bbe820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe820()
{
}
}   // namespace f4m_142bbe820

// @f4 0x142bbe830
namespace f4m_142bbe830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe830()
{
}
}   // namespace f4m_142bbe830

// @f4 0x142bbe840
namespace f4m_142bbe840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe840()
{
}
}   // namespace f4m_142bbe840

// @f4 0x142bbe850
namespace f4m_142bbe850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe850()
{
}
}   // namespace f4m_142bbe850

// @f4 0x142bbe860
namespace f4m_142bbe860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe860()
{
}
}   // namespace f4m_142bbe860

// @f4 0x142bbe870
namespace f4m_142bbe870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe870()
{
}
}   // namespace f4m_142bbe870

// @f4 0x142bbe880
namespace f4m_142bbe880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe880()
{
}
}   // namespace f4m_142bbe880

// @f4 0x142bbe890
namespace f4m_142bbe890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe890()
{
}
}   // namespace f4m_142bbe890

// @f4 0x142bbe8a0
namespace f4m_142bbe8a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8a0()
{
}
}   // namespace f4m_142bbe8a0

// @f4 0x142bbe8b0
namespace f4m_142bbe8b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8b0()
{
}
}   // namespace f4m_142bbe8b0

// @f4 0x142bbe8c0
namespace f4m_142bbe8c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8c0()
{
}
}   // namespace f4m_142bbe8c0

// @f4 0x142bbe8d0
namespace f4m_142bbe8d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8d0()
{
}
}   // namespace f4m_142bbe8d0

// @f4 0x142bbe8e0
namespace f4m_142bbe8e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8e0()
{
}
}   // namespace f4m_142bbe8e0

// @f4 0x142bbe8f0
namespace f4m_142bbe8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbe8f0()
{
}
}   // namespace f4m_142bbe8f0

// @f4 0x142bbe900
namespace f4m_142bbe900 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* DAT_145a1cbf0;
extern int DAT_145a1cc00;
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);

void FUN_142bbe900()
{
    Object2* value6 = (Object2*)DAT_145a1cbf0;
    if (DAT_145a1cbf0 != 0)
    {
        Object2* value5 = (Object2*)DAT_145a1cbf0;
        if (DAT_145a1cc00 != 0)
        {
            int value = DAT_145a1cc00;
            Object2* cur = (Object2*)&DAT_145a1cbf0->m20;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value4 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value4->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value5 = cur;
        }
        FUN_141b111f0(&DAT_145a1cbf0);
        DAT_145a1cc00 = 0;
        value6 = value5;
    }
    FUN_141b10fc0(&DAT_145a1cc00);
    FUN_141b11250(&DAT_145a1cbf0);
}
}   // namespace f4m_142bbe900

// @f4 0x142bbe980
namespace f4m_142bbe980 {
struct RefObject_142bbe980
{
    virtual ~RefObject_142bbe980();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbe980* DAT_145a1cbe0;

void FUN_142bbe980()
{
    RefObject_142bbe980* object = DAT_145a1cbe0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbe980

// @f4 0x142bbe9a0
namespace f4m_142bbe9a0 {
struct RefObject_142bbe9a0
{
    virtual ~RefObject_142bbe9a0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbe9a0* DAT_145a1cbe8;

void FUN_142bbe9a0()
{
    RefObject_142bbe9a0* object = DAT_145a1cbe8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbe9a0

// @f4 0x142bbea80
namespace f4m_142bbea80 {
struct EntryQueue_142bfc610 {
    void FUN_1400f06c0(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145a40038;

bool FUN_141b6e100(void* apEntry);

void FUN_142bbea80()
{
    void* pEntry = DAT_145a40038;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (FUN_141b6e100(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].FUN_1400f06c0(pEntry);
        }
    }
}
}   // namespace f4m_142bbea80

// @f4 0x142bbeae0
namespace f4m_142bbeae0 {
struct EntryQueue_142bfc610 {
    void FUN_1400f06c0(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x22d00];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458d0800;
extern void* DAT_145a40030;

bool FUN_141b6e100(void* apEntry);

void FUN_142bbeae0()
{
    void* pEntry = DAT_145a40030;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458d0800;
        if (FUN_141b6e100(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 63;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~63u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].FUN_1400f06c0(pEntry);
        }
    }
}
}   // namespace f4m_142bbeae0

// @f4 0x142bbeb40
namespace f4m_142bbeb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a40050;
void FUN_141b41e60(void *object);

void FUN_142bbeb40() { FUN_141b41e60(&DAT_145a40050); }
}   // namespace f4m_142bbeb40

// @f4 0x142bbeb50
namespace f4m_142bbeb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a40060;
void FUN_141b41e60(void *object);

void FUN_142bbeb50() { FUN_141b41e60(&DAT_145a40060); }
}   // namespace f4m_142bbeb50

// @f4 0x142bbeb60
namespace f4m_142bbeb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a40068;
void FUN_141b41e60(void *object);

void FUN_142bbeb60() { FUN_141b41e60(&DAT_145a40068); }
}   // namespace f4m_142bbeb60

// @f4 0x142bbeb70
namespace f4m_142bbeb70 {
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
void DestroyNiPtrArray_142bbeb70() {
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
}   // namespace f4m_142bbeb70

// @f4 0x142bbebd0
namespace f4m_142bbebd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbebd0()
{
}
}   // namespace f4m_142bbebd0

// @f4 0x142bbebe0
namespace f4m_142bbebe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbebe0()
{
}
}   // namespace f4m_142bbebe0

// @f4 0x142bbebf0
namespace f4m_142bbebf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbebf0()
{
}
}   // namespace f4m_142bbebf0

// @f4 0x142bbec00
namespace f4m_142bbec00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbec00()
{
}
}   // namespace f4m_142bbec00

// @f4 0x142bbec10
namespace f4m_142bbec10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbec10()
{
}
}   // namespace f4m_142bbec10

// @f4 0x142bbec20
namespace f4m_142bbec20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbec20()
{
}
}   // namespace f4m_142bbec20

// @f4 0x142bbec30
namespace f4m_142bbec30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbec30()
{
}
}   // namespace f4m_142bbec30

// @f4 0x142bbec40
namespace f4m_142bbec40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbec40()
{
}
}   // namespace f4m_142bbec40

// @f4 0x142bbec50
namespace f4m_142bbec50 {
struct RefObject_142bbec50
{
    virtual ~RefObject_142bbec50();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbec50* DAT_145a544d0;

void FUN_142bbec50()
{
    RefObject_142bbec50* object = DAT_145a544d0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbec50

// @f4 0x142bbec70
namespace f4m_142bbec70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; FUN_142bbec70 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a544e0[4];

void FUN_142bbec70()
{
	NiPointer<NiRefObject>* element = DAT_145a544e0 + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bbec70

// @f4 0x142bbecc0
namespace f4m_142bbecc0 {
struct RefObject_142bbecc0
{
    virtual ~RefObject_142bbecc0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbecc0* DAT_145a544d8;

void FUN_142bbecc0()
{
    RefObject_142bbecc0* object = DAT_145a544d8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbecc0

// @f4 0x142bbece0
namespace f4m_142bbece0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; FUN_142bbece0 is its atexit destructor.
extern NiPointer<NiRefObject> DAT_145a54500[4];

void FUN_142bbece0()
{
	NiPointer<NiRefObject>* element = DAT_145a54500 + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace f4m_142bbece0

// @f4 0x142bbed30
namespace f4m_142bbed30 {
struct RefObject_142bbed30
{
    virtual ~RefObject_142bbed30();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed30* DAT_145a544c8;

void FUN_142bbed30()
{
    RefObject_142bbed30* object = DAT_145a544c8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed30

// @f4 0x142bbed50
namespace f4m_142bbed50 {
struct RefObject_142bbed50
{
    virtual ~RefObject_142bbed50();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed50* DAT_145a544b8;

void FUN_142bbed50()
{
    RefObject_142bbed50* object = DAT_145a544b8;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed50

// @f4 0x142bbed70
namespace f4m_142bbed70 {
struct RefObject_142bbed70
{
    virtual ~RefObject_142bbed70();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bbed70* DAT_145a544c0;

void FUN_142bbed70()
{
    RefObject_142bbed70* object = DAT_145a544c0;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bbed70

// @f4 0x142bbed90
namespace f4m_142bbed90 {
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

// The INI setting "bDisplayCloudLOD:TerrainManager".
extern SettingT<INISettingCollection> DAT_143749868;

// Exit-time destructor of the INI setting "bDisplayCloudLOD:TerrainManager".  src: STRING "bDisplayCloudLOD:TerrainManager" (the setting's key)
void DestroyINISetting_bDisplayCloudLOD_TerrainManager()
{
    DAT_143749868.~SettingT();
}
}   // namespace f4m_142bbed90

// @f4 0x142bbee90
namespace f4m_142bbee90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbee90()
{
}
}   // namespace f4m_142bbee90

// @f4 0x142bbeea0
namespace f4m_142bbeea0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbeea0()
{
}
}   // namespace f4m_142bbeea0

// @f4 0x142bbeeb0
namespace f4m_142bbeeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbeeb0()
{
}
}   // namespace f4m_142bbeeb0

// @f4 0x142bbeec0
namespace f4m_142bbeec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbeec0()
{
}
}   // namespace f4m_142bbeec0

// @f4 0x142bbeed0
namespace f4m_142bbeed0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbeed0()
{
}
}   // namespace f4m_142bbeed0

// @f4 0x142bbeee0
namespace f4m_142bbeee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbeee0()
{
}
}   // namespace f4m_142bbeee0
