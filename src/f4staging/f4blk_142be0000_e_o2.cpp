// src/f4staging/f4blk_142be0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bee020
namespace f4m_142bee020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee020()
{
}
}   // namespace f4m_142bee020

// @f4 0x142bee030
namespace f4m_142bee030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee030()
{
}
}   // namespace f4m_142bee030

// @f4 0x142bee040
namespace f4m_142bee040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee040()
{
}
}   // namespace f4m_142bee040

// @f4 0x142bee050
namespace f4m_142bee050 {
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
void FUN_142bee050()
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
}   // namespace f4m_142bee050

// @f4 0x142bee0b0
namespace f4m_142bee0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee0b0()
{
}
}   // namespace f4m_142bee0b0

// @f4 0x142bee0c0
namespace f4m_142bee0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee0c0()
{
}
}   // namespace f4m_142bee0c0

// @f4 0x142bee0d0
namespace f4m_142bee0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee0d0()
{
}
}   // namespace f4m_142bee0d0

// @f4 0x142bee0e0
namespace f4m_142bee0e0 {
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
void DestroyNiPtrArray_142bee0e0() {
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
}   // namespace f4m_142bee0e0

// @f4 0x142bee140
namespace f4m_142bee140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee140()
{
}
}   // namespace f4m_142bee140

// @f4 0x142bee150
namespace f4m_142bee150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee150()
{
}
}   // namespace f4m_142bee150

// @f4 0x142bee160
namespace f4m_142bee160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee160()
{
}
}   // namespace f4m_142bee160

// @f4 0x142bee170
namespace f4m_142bee170 {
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
void DestroyNiPtrArray_142bee170() {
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
}   // namespace f4m_142bee170

// @f4 0x142bee1d0
namespace f4m_142bee1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee1d0()
{
}
}   // namespace f4m_142bee1d0

// @f4 0x142bee1e0
namespace f4m_142bee1e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee1e0()
{
}
}   // namespace f4m_142bee1e0

// @f4 0x142bee1f0
namespace f4m_142bee1f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee1f0()
{
}
}   // namespace f4m_142bee1f0

// @f4 0x142bee200
namespace f4m_142bee200 {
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
void FUN_142bee200()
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
}   // namespace f4m_142bee200

// @f4 0x142bee260
namespace f4m_142bee260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee260()
{
}
}   // namespace f4m_142bee260

// @f4 0x142bee270
namespace f4m_142bee270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee270()
{
}
}   // namespace f4m_142bee270

// @f4 0x142bee280
namespace f4m_142bee280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee280()
{
}
}   // namespace f4m_142bee280

// @f4 0x142bee290
namespace f4m_142bee290 {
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
void FUN_142bee290()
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
}   // namespace f4m_142bee290

// @f4 0x142bee2f0
namespace f4m_142bee2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee2f0()
{
}
}   // namespace f4m_142bee2f0

// @f4 0x142bee300
namespace f4m_142bee300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee300()
{
}
}   // namespace f4m_142bee300

// @f4 0x142bee310
namespace f4m_142bee310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee310()
{
}
}   // namespace f4m_142bee310

// @f4 0x142bee320
namespace f4m_142bee320 {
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
void DestroyNiPtrArray_142bee320() {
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
}   // namespace f4m_142bee320

// @f4 0x142bee380
namespace f4m_142bee380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee380()
{
}
}   // namespace f4m_142bee380

// @f4 0x142bee390
namespace f4m_142bee390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee390()
{
}
}   // namespace f4m_142bee390

// @f4 0x142bee3a0
namespace f4m_142bee3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee3a0()
{
}
}   // namespace f4m_142bee3a0

// @f4 0x142bee3b0
namespace f4m_142bee3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee3b0()
{
}
}   // namespace f4m_142bee3b0

// @f4 0x142bee3c0
namespace f4m_142bee3c0 {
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
void DestroyNiPtrArray_142bee3c0() {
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
}   // namespace f4m_142bee3c0

// @f4 0x142bee420
namespace f4m_142bee420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee420()
{
}
}   // namespace f4m_142bee420

// @f4 0x142bee430
namespace f4m_142bee430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee430()
{
}
}   // namespace f4m_142bee430

// @f4 0x142bee440
namespace f4m_142bee440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee440()
{
}
}   // namespace f4m_142bee440

// @f4 0x142bee450
namespace f4m_142bee450 {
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
void DestroyNiPtrArray_142bee450() {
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
}   // namespace f4m_142bee450

// @f4 0x142bee4b0
namespace f4m_142bee4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee4b0()
{
}
}   // namespace f4m_142bee4b0

// @f4 0x142bee4c0
namespace f4m_142bee4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee4c0()
{
}
}   // namespace f4m_142bee4c0

// @f4 0x142bee4d0
namespace f4m_142bee4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee4d0()
{
}
}   // namespace f4m_142bee4d0

// @f4 0x142bee5a0
namespace f4m_142bee5a0 {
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
void DestroyNiPtrArray_142bee5a0() {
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
}   // namespace f4m_142bee5a0

// @f4 0x142bee600
namespace f4m_142bee600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee600()
{
}
}   // namespace f4m_142bee600

// @f4 0x142bee610
namespace f4m_142bee610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee610()
{
}
}   // namespace f4m_142bee610

// @f4 0x142bee620
namespace f4m_142bee620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee620()
{
}
}   // namespace f4m_142bee620

// @f4 0x142bee670
namespace f4m_142bee670 {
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
void FUN_142bee670()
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
}   // namespace f4m_142bee670

// @f4 0x142bee6d0
namespace f4m_142bee6d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee6d0()
{
}
}   // namespace f4m_142bee6d0

// @f4 0x142bee6e0
namespace f4m_142bee6e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee6e0()
{
}
}   // namespace f4m_142bee6e0

// @f4 0x142bee6f0
namespace f4m_142bee6f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee6f0()
{
}
}   // namespace f4m_142bee6f0

// @f4 0x142bee700
namespace f4m_142bee700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee700()
{
}
}   // namespace f4m_142bee700

// @f4 0x142bee710
namespace f4m_142bee710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee710()
{
}
}   // namespace f4m_142bee710

// @f4 0x142bee720
namespace f4m_142bee720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bee720()
{
}
}   // namespace f4m_142bee720

// @f4 0x142beea70
namespace f4m_142beea70 {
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
extern void* DAT_143804760;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fFirstPersonSittingAngleLimit:Camera" (the key of the setting at DAT_143804760)
void DestroyINISetting_fFirstPersonSittingAngleLimit_Camera()
{
	DAT_143804760 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_143804760));
	FUN_141c91ef0(&DAT_143804760);
}
}   // namespace f4m_142beea70

// @f4 0x142beebb0
namespace f4m_142beebb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf18;
void FUN_141b41e60(void *object);

void FUN_142beebb0() { FUN_141b41e60(&DAT_145adaf18); }
}   // namespace f4m_142beebb0

// @f4 0x142beecc0
namespace f4m_142beecc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf50;
void FUN_141b41e60(void *object);

void FUN_142beecc0() { FUN_141b41e60(&DAT_145adaf50); }
}   // namespace f4m_142beecc0

// @f4 0x142beecd0
namespace f4m_142beecd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf48;
void FUN_141b41e60(void *object);

void FUN_142beecd0() { FUN_141b41e60(&DAT_145adaf48); }
}   // namespace f4m_142beecd0

// @f4 0x142beece0
namespace f4m_142beece0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf68;
void FUN_141b41e60(void *object);

void FUN_142beece0() { FUN_141b41e60(&DAT_145adaf68); }
}   // namespace f4m_142beece0

// @f4 0x142beecf0
namespace f4m_142beecf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf60;
void FUN_141b41e60(void *object);

void FUN_142beecf0() { FUN_141b41e60(&DAT_145adaf60); }
}   // namespace f4m_142beecf0

// @f4 0x142beed00
namespace f4m_142beed00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adaf58;
void FUN_141b41e60(void *object);

void FUN_142beed00() { FUN_141b41e60(&DAT_145adaf58); }
}   // namespace f4m_142beed00

// @f4 0x142beed10
namespace f4m_142beed10 {
// FUN_142beed10: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void FUN_142beed10()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142beed10

// @f4 0x142beeda0
namespace f4m_142beeda0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adafc0;
void FUN_141b41e60(void *object);

void FUN_142beeda0() { FUN_141b41e60(&DAT_145adafc0); }
}   // namespace f4m_142beeda0

// @f4 0x142beefb0
namespace f4m_142beefb0 {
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
void FUN_142beefb0()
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
}   // namespace f4m_142beefb0
