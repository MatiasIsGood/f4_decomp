// src/f4staging/f4blk_142bc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bc8000
namespace f4m_142bc8000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8000()
{
}
}   // namespace f4m_142bc8000

// @f4 0x142bc8010
namespace f4m_142bc8010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8010()
{
}
}   // namespace f4m_142bc8010

// @f4 0x142bc8020
namespace f4m_142bc8020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8020()
{
}
}   // namespace f4m_142bc8020

// @f4 0x142bc8030
namespace f4m_142bc8030 {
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
void DestroyNiPtrArray_142bc8030() {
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
}   // namespace f4m_142bc8030

// @f4 0x142bc8090
namespace f4m_142bc8090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8090()
{
}
}   // namespace f4m_142bc8090

// @f4 0x142bc80a0
namespace f4m_142bc80a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc80a0()
{
}
}   // namespace f4m_142bc80a0

// @f4 0x142bc80f0
namespace f4m_142bc80f0 {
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
void DestroyNiPtrArray_142bc80f0() {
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
}   // namespace f4m_142bc80f0

// @f4 0x142bc8190
namespace f4m_142bc8190 {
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
void DestroyNiPtrArray_142bc8190() {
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
}   // namespace f4m_142bc8190

// @f4 0x142bc81f0
namespace f4m_142bc81f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc81f0()
{
}
}   // namespace f4m_142bc81f0

// @f4 0x142bc8200
namespace f4m_142bc8200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8200()
{
}
}   // namespace f4m_142bc8200

// @f4 0x142bc8210
namespace f4m_142bc8210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8210()
{
}
}   // namespace f4m_142bc8210

// @f4 0x142bc8220
namespace f4m_142bc8220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8220()
{
}
}   // namespace f4m_142bc8220

// @f4 0x142bc8230
namespace f4m_142bc8230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8230()
{
}
}   // namespace f4m_142bc8230

// @f4 0x142bc8240
namespace f4m_142bc8240 {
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

// The INI setting "bCompMarkerLog:Interface".
extern SettingT<INISettingCollection> DAT_14375f3a0;

// Exit-time destructor of the INI setting "bCompMarkerLog:Interface".  src: STRING "bCompMarkerLog:Interface" (the setting's key)
void DestroyINISetting_bCompMarkerLog_Interface()
{
    DAT_14375f3a0.~SettingT();
}
}   // namespace f4m_142bc8240

// @f4 0x142bc82c0
namespace f4m_142bc82c0 {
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
void DestroyNiPtrArray_142bc82c0() {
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
}   // namespace f4m_142bc82c0

// @f4 0x142bc8320
namespace f4m_142bc8320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8320()
{
}
}   // namespace f4m_142bc8320

// @f4 0x142bc8330
namespace f4m_142bc8330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8330()
{
}
}   // namespace f4m_142bc8330

// @f4 0x142bc8340
namespace f4m_142bc8340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8340()
{
}
}   // namespace f4m_142bc8340

// @f4 0x142bc83d0
namespace f4m_142bc83d0 {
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
void DestroyNiPtrArray_142bc83d0() {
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
}   // namespace f4m_142bc83d0

// @f4 0x142bc8430
namespace f4m_142bc8430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8430()
{
}
}   // namespace f4m_142bc8430

// @f4 0x142bc8440
namespace f4m_142bc8440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8440()
{
}
}   // namespace f4m_142bc8440

// @f4 0x142bc8450
namespace f4m_142bc8450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8450()
{
}
}   // namespace f4m_142bc8450

// @f4 0x142bc84a0
namespace f4m_142bc84a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c38;
void FUN_141b41e60(void *object);

void FUN_142bc84a0() { FUN_141b41e60(&DAT_145a60c38); }
}   // namespace f4m_142bc84a0

// @f4 0x142bc84b0
namespace f4m_142bc84b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c28;
void FUN_141b41e60(void *object);

void FUN_142bc84b0() { FUN_141b41e60(&DAT_145a60c28); }
}   // namespace f4m_142bc84b0

// @f4 0x142bc84c0
namespace f4m_142bc84c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c58;
void FUN_141b41e60(void *object);

void FUN_142bc84c0() { FUN_141b41e60(&DAT_145a60c58); }
}   // namespace f4m_142bc84c0

// @f4 0x142bc84d0
namespace f4m_142bc84d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c08;
void FUN_141b41e60(void *object);

void FUN_142bc84d0() { FUN_141b41e60(&DAT_145a60c08); }
}   // namespace f4m_142bc84d0

// @f4 0x142bc84e0
namespace f4m_142bc84e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bc0;
void FUN_141b41e60(void *object);

void FUN_142bc84e0() { FUN_141b41e60(&DAT_145a60bc0); }
}   // namespace f4m_142bc84e0

// @f4 0x142bc84f0
namespace f4m_142bc84f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c40;
void FUN_141b41e60(void *object);

void FUN_142bc84f0() { FUN_141b41e60(&DAT_145a60c40); }
}   // namespace f4m_142bc84f0

// @f4 0x142bc8500
namespace f4m_142bc8500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60be0;
void FUN_141b41e60(void *object);

void FUN_142bc8500() { FUN_141b41e60(&DAT_145a60be0); }
}   // namespace f4m_142bc8500

// @f4 0x142bc8510
namespace f4m_142bc8510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60be8;
void FUN_141b41e60(void *object);

void FUN_142bc8510() { FUN_141b41e60(&DAT_145a60be8); }
}   // namespace f4m_142bc8510

// @f4 0x142bc8520
namespace f4m_142bc8520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bf0;
void FUN_141b41e60(void *object);

void FUN_142bc8520() { FUN_141b41e60(&DAT_145a60bf0); }
}   // namespace f4m_142bc8520

// @f4 0x142bc8530
namespace f4m_142bc8530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bc8;
void FUN_141b41e60(void *object);

void FUN_142bc8530() { FUN_141b41e60(&DAT_145a60bc8); }
}   // namespace f4m_142bc8530

// @f4 0x142bc8540
namespace f4m_142bc8540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bd0;
void FUN_141b41e60(void *object);

void FUN_142bc8540() { FUN_141b41e60(&DAT_145a60bd0); }
}   // namespace f4m_142bc8540

// @f4 0x142bc8550
namespace f4m_142bc8550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bd8;
void FUN_141b41e60(void *object);

void FUN_142bc8550() { FUN_141b41e60(&DAT_145a60bd8); }
}   // namespace f4m_142bc8550

// @f4 0x142bc8560
namespace f4m_142bc8560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c30;
void FUN_141b41e60(void *object);

void FUN_142bc8560() { FUN_141b41e60(&DAT_145a60c30); }
}   // namespace f4m_142bc8560

// @f4 0x142bc8570
namespace f4m_142bc8570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c20;
void FUN_141b41e60(void *object);

void FUN_142bc8570() { FUN_141b41e60(&DAT_145a60c20); }
}   // namespace f4m_142bc8570

// @f4 0x142bc8580
namespace f4m_142bc8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60bf8;
void FUN_141b41e60(void *object);

void FUN_142bc8580() { FUN_141b41e60(&DAT_145a60bf8); }
}   // namespace f4m_142bc8580

// @f4 0x142bc8590
namespace f4m_142bc8590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c18;
void FUN_141b41e60(void *object);

void FUN_142bc8590() { FUN_141b41e60(&DAT_145a60c18); }
}   // namespace f4m_142bc8590

// @f4 0x142bc85a0
namespace f4m_142bc85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c48;
void FUN_141b41e60(void *object);

void FUN_142bc85a0() { FUN_141b41e60(&DAT_145a60c48); }
}   // namespace f4m_142bc85a0

// @f4 0x142bc85b0
namespace f4m_142bc85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c50;
void FUN_141b41e60(void *object);

void FUN_142bc85b0() { FUN_141b41e60(&DAT_145a60c50); }
}   // namespace f4m_142bc85b0

// @f4 0x142bc85c0
namespace f4m_142bc85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c00;
void FUN_141b41e60(void *object);

void FUN_142bc85c0() { FUN_141b41e60(&DAT_145a60c00); }
}   // namespace f4m_142bc85c0

// @f4 0x142bc85d0
namespace f4m_142bc85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60c10;
void FUN_141b41e60(void *object);

void FUN_142bc85d0() { FUN_141b41e60(&DAT_145a60c10); }
}   // namespace f4m_142bc85d0

// @f4 0x142bc85e0
namespace f4m_142bc85e0 {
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
void DestroyNiPtrArray_142bc85e0() {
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
}   // namespace f4m_142bc85e0

// @f4 0x142bc8670
namespace f4m_142bc8670 {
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
void DestroyNiPtrArray_142bc8670() {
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
}   // namespace f4m_142bc8670

// @f4 0x142bc86d0
namespace f4m_142bc86d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc86d0()
{
}
}   // namespace f4m_142bc86d0

// @f4 0x142bc86e0
namespace f4m_142bc86e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc86e0()
{
}
}   // namespace f4m_142bc86e0

// @f4 0x142bc86f0
namespace f4m_142bc86f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc86f0()
{
}
}   // namespace f4m_142bc86f0

// @f4 0x142bc8700
namespace f4m_142bc8700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60d10;
void FUN_141b427e0(void *object);

void FUN_142bc8700() { FUN_141b427e0(&DAT_145a60d10); }
}   // namespace f4m_142bc8700

// @f4 0x142bc8710
namespace f4m_142bc8710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60d20;
void FUN_141b427e0(void *object);

void FUN_142bc8710() { FUN_141b427e0(&DAT_145a60d20); }
}   // namespace f4m_142bc8710

// @f4 0x142bc8720
namespace f4m_142bc8720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60d30;
void FUN_141b427e0(void *object);

void FUN_142bc8720() { FUN_141b427e0(&DAT_145a60d30); }
}   // namespace f4m_142bc8720

// @f4 0x142bc8730
namespace f4m_142bc8730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60cf0;
void FUN_141b427e0(void *object);

void FUN_142bc8730() { FUN_141b427e0(&DAT_145a60cf0); }
}   // namespace f4m_142bc8730

// @f4 0x142bc8740
namespace f4m_142bc8740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60d00;
void FUN_141b427e0(void *object);

void FUN_142bc8740() { FUN_141b427e0(&DAT_145a60d00); }
}   // namespace f4m_142bc8740

// @f4 0x142bc8790
namespace f4m_142bc8790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a60ce0;
void FUN_141b427e0(void *object);

void FUN_142bc8790() { FUN_141b427e0(&DAT_145a60ce0); }
}   // namespace f4m_142bc8790

// @f4 0x142bc87a0
namespace f4m_142bc87a0 {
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
void FUN_142bc87a0()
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
}   // namespace f4m_142bc87a0

// @f4 0x142bc8800
namespace f4m_142bc8800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8800()
{
}
}   // namespace f4m_142bc8800

// @f4 0x142bc8810
namespace f4m_142bc8810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8810()
{
}
}   // namespace f4m_142bc8810

// @f4 0x142bc8820
namespace f4m_142bc8820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8820()
{
}
}   // namespace f4m_142bc8820

// @f4 0x142bc8870
namespace f4m_142bc8870 {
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
void DestroyNiPtrArray_142bc8870() {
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
}   // namespace f4m_142bc8870

// @f4 0x142bc88d0
namespace f4m_142bc88d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc88d0()
{
}
}   // namespace f4m_142bc88d0

// @f4 0x142bc88e0
namespace f4m_142bc88e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc88e0()
{
}
}   // namespace f4m_142bc88e0

// @f4 0x142bc8930
namespace f4m_142bc8930 {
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
void FUN_142bc8930()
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
}   // namespace f4m_142bc8930

// @f4 0x142bc89f0
namespace f4m_142bc89f0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot DAT_1438cd038[0x200000];

void FUN_142bc89f0()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc89f0

// @f4 0x142bc8ac0
namespace f4m_142bc8ac0 {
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
void DestroyNiPtrArray_142bc8ac0() {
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
}   // namespace f4m_142bc8ac0

// @f4 0x142bc8b20
namespace f4m_142bc8b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8b20()
{
}
}   // namespace f4m_142bc8b20

// @f4 0x142bc8b30
namespace f4m_142bc8b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8b30()
{
}
}   // namespace f4m_142bc8b30

// @f4 0x142bc8b40
namespace f4m_142bc8b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8b40()
{
}
}   // namespace f4m_142bc8b40

// @f4 0x142bc8c50
namespace f4m_142bc8c50 {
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
void FUN_142bc8c50()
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
}   // namespace f4m_142bc8c50

// @f4 0x142bc8cb0
namespace f4m_142bc8cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8cb0()
{
}
}   // namespace f4m_142bc8cb0

// @f4 0x142bc8cc0
namespace f4m_142bc8cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8cc0()
{
}
}   // namespace f4m_142bc8cc0

// @f4 0x142bc8d10
namespace f4m_142bc8d10 {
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
void DestroyNiPtrArray_142bc8d10() {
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
}   // namespace f4m_142bc8d10

// @f4 0x142bc8da0
namespace f4m_142bc8da0 {
extern "C" {
extern uint8_t DAT_1458cd038;
long _InterlockedExchangeAdd(long* p, long value);
}

struct Elem {
    void* obj;
    uint64_t pad;
};

// FUN_142bc8da0: release a batch of referenced objects.
void FUN_142bc8da0()
{
    int i = 0x1fffff;
    Elem* p = (Elem*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        void* obj = p->obj;
        if (obj) {
            long old = _InterlockedExchangeAdd((long*)((char*)obj + 8), -1);
            long now = old - 1;
            if ((now & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                ((void(__fastcall*)(void*))vt[1])(obj);
            }
        }
    }
}
}   // namespace f4m_142bc8da0

// @f4 0x142bc8e00
namespace f4m_142bc8e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8e00()
{
}
}   // namespace f4m_142bc8e00

// @f4 0x142bc8e10
namespace f4m_142bc8e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8e10()
{
}
}   // namespace f4m_142bc8e10

// @f4 0x142bc8e20
namespace f4m_142bc8e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8e20()
{
}
}   // namespace f4m_142bc8e20

// @f4 0x142bc8e30
namespace f4m_142bc8e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8e30()
{
}
}   // namespace f4m_142bc8e30

// @f4 0x142bc8e40
namespace f4m_142bc8e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc8e40()
{
}
}   // namespace f4m_142bc8e40

// @f4 0x142bc8e50
namespace f4m_142bc8e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61560;
void FUN_141b427e0(void *object);

void FUN_142bc8e50() { FUN_141b427e0(&DAT_145a61560); }
}   // namespace f4m_142bc8e50

// @f4 0x142bc8e60
namespace f4m_142bc8e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616a0;
void FUN_141b427e0(void *object);

void FUN_142bc8e60() { FUN_141b427e0(&DAT_145a616a0); }
}   // namespace f4m_142bc8e60

// @f4 0x142bc8e70
namespace f4m_142bc8e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61540;
void FUN_141b427e0(void *object);

void FUN_142bc8e70() { FUN_141b427e0(&DAT_145a61540); }
}   // namespace f4m_142bc8e70

// @f4 0x142bc8e80
namespace f4m_142bc8e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61900;
void FUN_141b427e0(void *object);

void FUN_142bc8e80() { FUN_141b427e0(&DAT_145a61900); }
}   // namespace f4m_142bc8e80

// @f4 0x142bc8e90
namespace f4m_142bc8e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61a60;
void FUN_141b427e0(void *object);

void FUN_142bc8e90() { FUN_141b427e0(&DAT_145a61a60); }
}   // namespace f4m_142bc8e90

// @f4 0x142bc8ea0
namespace f4m_142bc8ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61910;
void FUN_141b427e0(void *object);

void FUN_142bc8ea0() { FUN_141b427e0(&DAT_145a61910); }
}   // namespace f4m_142bc8ea0

// @f4 0x142bc8eb0
namespace f4m_142bc8eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616b0;
void FUN_141b427e0(void *object);

void FUN_142bc8eb0() { FUN_141b427e0(&DAT_145a616b0); }
}   // namespace f4m_142bc8eb0

// @f4 0x142bc8ec0
namespace f4m_142bc8ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61920;
void FUN_141b427e0(void *object);

void FUN_142bc8ec0() { FUN_141b427e0(&DAT_145a61920); }
}   // namespace f4m_142bc8ec0

// @f4 0x142bc8ed0
namespace f4m_142bc8ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616c0;
void FUN_141b427e0(void *object);

void FUN_142bc8ed0() { FUN_141b427e0(&DAT_145a616c0); }
}   // namespace f4m_142bc8ed0

// @f4 0x142bc8ee0
namespace f4m_142bc8ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616d0;
void FUN_141b427e0(void *object);

void FUN_142bc8ee0() { FUN_141b427e0(&DAT_145a616d0); }
}   // namespace f4m_142bc8ee0

// @f4 0x142bc8ef0
namespace f4m_142bc8ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61930;
void FUN_141b427e0(void *object);

void FUN_142bc8ef0() { FUN_141b427e0(&DAT_145a61930); }
}   // namespace f4m_142bc8ef0

// @f4 0x142bc8f00
namespace f4m_142bc8f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a615a0;
void FUN_141b427e0(void *object);

void FUN_142bc8f00() { FUN_141b427e0(&DAT_145a615a0); }
}   // namespace f4m_142bc8f00

// @f4 0x142bc8f10
namespace f4m_142bc8f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616e0;
void FUN_141b427e0(void *object);

void FUN_142bc8f10() { FUN_141b427e0(&DAT_145a616e0); }
}   // namespace f4m_142bc8f10

// @f4 0x142bc8f20
namespace f4m_142bc8f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a615b0;
void FUN_141b427e0(void *object);

void FUN_142bc8f20() { FUN_141b427e0(&DAT_145a615b0); }
}   // namespace f4m_142bc8f20

// @f4 0x142bc8f30
namespace f4m_142bc8f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a616f0;
void FUN_141b427e0(void *object);

void FUN_142bc8f30() { FUN_141b427e0(&DAT_145a616f0); }
}   // namespace f4m_142bc8f30

// @f4 0x142bc8f40
namespace f4m_142bc8f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61700;
void FUN_141b427e0(void *object);

void FUN_142bc8f40() { FUN_141b427e0(&DAT_145a61700); }
}   // namespace f4m_142bc8f40

// @f4 0x142bc8f50
namespace f4m_142bc8f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a615c0;
void FUN_141b427e0(void *object);

void FUN_142bc8f50() { FUN_141b427e0(&DAT_145a615c0); }
}   // namespace f4m_142bc8f50

// @f4 0x142bc8f60
namespace f4m_142bc8f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61530;
void FUN_141b427e0(void *object);

void FUN_142bc8f60() { FUN_141b427e0(&DAT_145a61530); }
}   // namespace f4m_142bc8f60

// @f4 0x142bc8f70
namespace f4m_142bc8f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61af0;
void FUN_141b427e0(void *object);

void FUN_142bc8f70() { FUN_141b427e0(&DAT_145a61af0); }
}   // namespace f4m_142bc8f70

// @f4 0x142bc8f80
namespace f4m_142bc8f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61570;
void FUN_141b427e0(void *object);

void FUN_142bc8f80() { FUN_141b427e0(&DAT_145a61570); }
}   // namespace f4m_142bc8f80

// @f4 0x142bc8f90
namespace f4m_142bc8f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61a40;
void FUN_141b427e0(void *object);

void FUN_142bc8f90() { FUN_141b427e0(&DAT_145a61a40); }
}   // namespace f4m_142bc8f90

// @f4 0x142bc8fa0
namespace f4m_142bc8fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a619f0;
void FUN_141b427e0(void *object);

void FUN_142bc8fa0() { FUN_141b427e0(&DAT_145a619f0); }
}   // namespace f4m_142bc8fa0

// @f4 0x142bc8fb0
namespace f4m_142bc8fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61710;
void FUN_141b427e0(void *object);

void FUN_142bc8fb0() { FUN_141b427e0(&DAT_145a61710); }
}   // namespace f4m_142bc8fb0

// @f4 0x142bc8fc0
namespace f4m_142bc8fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61720;
void FUN_141b427e0(void *object);

void FUN_142bc8fc0() { FUN_141b427e0(&DAT_145a61720); }
}   // namespace f4m_142bc8fc0

// @f4 0x142bc8fd0
namespace f4m_142bc8fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a615d0;
void FUN_141b427e0(void *object);

void FUN_142bc8fd0() { FUN_141b427e0(&DAT_145a615d0); }
}   // namespace f4m_142bc8fd0

// @f4 0x142bc8fe0
namespace f4m_142bc8fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a614e0;
void FUN_141b427e0(void *object);

void FUN_142bc8fe0() { FUN_141b427e0(&DAT_145a614e0); }
}   // namespace f4m_142bc8fe0

// @f4 0x142bc8ff0
namespace f4m_142bc8ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a61500;
void FUN_141b427e0(void *object);

void FUN_142bc8ff0() { FUN_141b427e0(&DAT_145a61500); }
}   // namespace f4m_142bc8ff0
