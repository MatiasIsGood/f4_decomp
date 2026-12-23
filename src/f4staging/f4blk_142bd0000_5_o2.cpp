// src/f4staging/f4blk_142bd0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bd5050
namespace f4m_142bd5050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5050()
{
}
}   // namespace f4m_142bd5050

// @f4 0x142bd5060
namespace f4m_142bd5060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5060()
{
}
}   // namespace f4m_142bd5060

// @f4 0x142bd5070
namespace f4m_142bd5070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5070()
{
}
}   // namespace f4m_142bd5070

// @f4 0x142bd5080
namespace f4m_142bd5080 {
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
void DestroyNiPtrArray_142bd5080() {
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
}   // namespace f4m_142bd5080

// @f4 0x142bd50e0
namespace f4m_142bd50e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd50e0()
{
}
}   // namespace f4m_142bd50e0

// @f4 0x142bd50f0
namespace f4m_142bd50f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd50f0()
{
}
}   // namespace f4m_142bd50f0

// @f4 0x142bd5100
namespace f4m_142bd5100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5100()
{
}
}   // namespace f4m_142bd5100

// @f4 0x142bd5110
namespace f4m_142bd5110 {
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
void DestroyNiPtrArray_142bd5110() {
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
}   // namespace f4m_142bd5110

// @f4 0x142bd5170
namespace f4m_142bd5170 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5170()
{
}
}   // namespace f4m_142bd5170

// @f4 0x142bd5180
namespace f4m_142bd5180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5180()
{
}
}   // namespace f4m_142bd5180

// @f4 0x142bd5190
namespace f4m_142bd5190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5190()
{
}
}   // namespace f4m_142bd5190

// @f4 0x142bd51a0
namespace f4m_142bd51a0 {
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
void DestroyNiPtrArray_142bd51a0() {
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
}   // namespace f4m_142bd51a0

// @f4 0x142bd5200
namespace f4m_142bd5200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5200()
{
}
}   // namespace f4m_142bd5200

// @f4 0x142bd5210
namespace f4m_142bd5210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5210()
{
}
}   // namespace f4m_142bd5210

// @f4 0x142bd5220
namespace f4m_142bd5220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5220()
{
}
}   // namespace f4m_142bd5220

// @f4 0x142bd5230
namespace f4m_142bd5230 {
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
void DestroyNiPtrArray_142bd5230() {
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
}   // namespace f4m_142bd5230

// @f4 0x142bd5290
namespace f4m_142bd5290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5290()
{
}
}   // namespace f4m_142bd5290

// @f4 0x142bd52a0
namespace f4m_142bd52a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd52a0()
{
}
}   // namespace f4m_142bd52a0

// @f4 0x142bd52b0
namespace f4m_142bd52b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd52b0()
{
}
}   // namespace f4m_142bd52b0

// @f4 0x142bd52c0
namespace f4m_142bd52c0 {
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
void DestroyNiPtrArray_142bd52c0() {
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
}   // namespace f4m_142bd52c0

// @f4 0x142bd5320
namespace f4m_142bd5320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5320()
{
}
}   // namespace f4m_142bd5320

// @f4 0x142bd5330
namespace f4m_142bd5330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5330()
{
}
}   // namespace f4m_142bd5330

// @f4 0x142bd5340
namespace f4m_142bd5340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5340()
{
}
}   // namespace f4m_142bd5340

// @f4 0x142bd5350
namespace f4m_142bd5350 {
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
void DestroyNiPtrArray_142bd5350() {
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
}   // namespace f4m_142bd5350

// @f4 0x142bd53b0
namespace f4m_142bd53b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd53b0()
{
}
}   // namespace f4m_142bd53b0

// @f4 0x142bd53c0
namespace f4m_142bd53c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd53c0()
{
}
}   // namespace f4m_142bd53c0

// @f4 0x142bd53d0
namespace f4m_142bd53d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd53d0()
{
}
}   // namespace f4m_142bd53d0

// @f4 0x142bd53e0
namespace f4m_142bd53e0 {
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
void FUN_142bd53e0()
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
}   // namespace f4m_142bd53e0

// @f4 0x142bd5440
namespace f4m_142bd5440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5440()
{
}
}   // namespace f4m_142bd5440

// @f4 0x142bd5450
namespace f4m_142bd5450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5450()
{
}
}   // namespace f4m_142bd5450

// @f4 0x142bd5460
namespace f4m_142bd5460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5460()
{
}
}   // namespace f4m_142bd5460

// @f4 0x142bd5470
namespace f4m_142bd5470 {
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
void FUN_142bd5470()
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
}   // namespace f4m_142bd5470

// @f4 0x142bd55f0
namespace f4m_142bd55f0 {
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
void FUN_142bd55f0()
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
}   // namespace f4m_142bd55f0

// @f4 0x142bd5650
namespace f4m_142bd5650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5650()
{
}
}   // namespace f4m_142bd5650

// @f4 0x142bd5660
namespace f4m_142bd5660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5660()
{
}
}   // namespace f4m_142bd5660

// @f4 0x142bd5670
namespace f4m_142bd5670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5670()
{
}
}   // namespace f4m_142bd5670

// @f4 0x142bd5680
namespace f4m_142bd5680 {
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
void DestroyNiPtrArray_142bd5680() {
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
}   // namespace f4m_142bd5680

// @f4 0x142bd56e0
namespace f4m_142bd56e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd56e0()
{
}
}   // namespace f4m_142bd56e0

// @f4 0x142bd56f0
namespace f4m_142bd56f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd56f0()
{
}
}   // namespace f4m_142bd56f0

// @f4 0x142bd5700
namespace f4m_142bd5700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5700()
{
}
}   // namespace f4m_142bd5700

// @f4 0x142bd5710
namespace f4m_142bd5710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5710()
{
}
}   // namespace f4m_142bd5710

// @f4 0x142bd5720
namespace f4m_142bd5720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5720()
{
}
}   // namespace f4m_142bd5720

// @f4 0x142bd5730
namespace f4m_142bd5730 {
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
void DestroyNiPtrArray_142bd5730() {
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
}   // namespace f4m_142bd5730

// @f4 0x142bd5790
namespace f4m_142bd5790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5790()
{
}
}   // namespace f4m_142bd5790

// @f4 0x142bd57a0
namespace f4m_142bd57a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd57a0()
{
}
}   // namespace f4m_142bd57a0

// @f4 0x142bd57b0
namespace f4m_142bd57b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd57b0()
{
}
}   // namespace f4m_142bd57b0

// @f4 0x142bd57c0
namespace f4m_142bd57c0 {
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
void DestroyNiPtrArray_142bd57c0() {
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
}   // namespace f4m_142bd57c0

// @f4 0x142bd5820
namespace f4m_142bd5820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5820()
{
}
}   // namespace f4m_142bd5820

// @f4 0x142bd5830
namespace f4m_142bd5830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5830()
{
}
}   // namespace f4m_142bd5830

// @f4 0x142bd5840
namespace f4m_142bd5840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5840()
{
}
}   // namespace f4m_142bd5840

// @f4 0x142bd5850
namespace f4m_142bd5850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5850()
{
}
}   // namespace f4m_142bd5850

// @f4 0x142bd5860
namespace f4m_142bd5860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5860()
{
}
}   // namespace f4m_142bd5860

// @f4 0x142bd5870
namespace f4m_142bd5870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437871b8;
void FUN_140173ae0(void *object);

void FUN_142bd5870() { FUN_140173ae0(&DAT_1437871b8); }
}   // namespace f4m_142bd5870

// @f4 0x142bd5880
namespace f4m_142bd5880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6aaf0;
void FUN_141b41e60(void *object);

void FUN_142bd5880() { FUN_141b41e60(&DAT_145a6aaf0); }
}   // namespace f4m_142bd5880

// @f4 0x142bd5890
namespace f4m_142bd5890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a6aae0;
void FUN_141b41e60(void *object);

void FUN_142bd5890() { FUN_141b41e60(&DAT_145a6aae0); }
}   // namespace f4m_142bd5890

// @f4 0x142bd58a0
namespace f4m_142bd58a0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d30a20[];
extern void* DAT_143787218;
void FUN_14072e4d0(unsigned char);

void* FUN_142bd58a0()
{
    DAT_143787218 = DAT_142d30a20;
    FUN_14072e4d0(9);
    DAT_143787218 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd58a0

// @f4 0x142bd58d0
namespace f4m_142bd58d0 {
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
void DestroyNiPtrArray_142bd58d0() {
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
}   // namespace f4m_142bd58d0

// @f4 0x142bd5930
namespace f4m_142bd5930 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5930()
{
}
}   // namespace f4m_142bd5930

// @f4 0x142bd5940
namespace f4m_142bd5940 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5940()
{
}
}   // namespace f4m_142bd5940

// @f4 0x142bd5950
namespace f4m_142bd5950 {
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
void FUN_142bd5950()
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
}   // namespace f4m_142bd5950

// @f4 0x142bd59f0
namespace f4m_142bd59f0 {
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
void FUN_142bd59f0()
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
}   // namespace f4m_142bd59f0

// @f4 0x142bd5a50
namespace f4m_142bd5a50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5a50()
{
}
}   // namespace f4m_142bd5a50

// @f4 0x142bd5a60
namespace f4m_142bd5a60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5a60()
{
}
}   // namespace f4m_142bd5a60

// @f4 0x142bd5a70
namespace f4m_142bd5a70 {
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
void DestroyNiPtrArray_142bd5a70() {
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
}   // namespace f4m_142bd5a70

// @f4 0x142bd5ad0
namespace f4m_142bd5ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5ad0()
{
}
}   // namespace f4m_142bd5ad0

// @f4 0x142bd5ae0
namespace f4m_142bd5ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5ae0()
{
}
}   // namespace f4m_142bd5ae0

// @f4 0x142bd5af0
namespace f4m_142bd5af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5af0()
{
}
}   // namespace f4m_142bd5af0

// @f4 0x142bd5b00
namespace f4m_142bd5b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5b00()
{
}
}   // namespace f4m_142bd5b00

// @f4 0x142bd5b10
namespace f4m_142bd5b10 {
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
void DestroyNiPtrArray_142bd5b10() {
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
}   // namespace f4m_142bd5b10

// @f4 0x142bd5b70
namespace f4m_142bd5b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5b70()
{
}
}   // namespace f4m_142bd5b70

// @f4 0x142bd5b80
namespace f4m_142bd5b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5b80()
{
}
}   // namespace f4m_142bd5b80

// @f4 0x142bd5b90
namespace f4m_142bd5b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5b90()
{
}
}   // namespace f4m_142bd5b90

// @f4 0x142bd5ba0
namespace f4m_142bd5ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5ba0()
{
}
}   // namespace f4m_142bd5ba0

// @f4 0x142bd5bb0
namespace f4m_142bd5bb0 {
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
void FUN_142bd5bb0()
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
}   // namespace f4m_142bd5bb0

// @f4 0x142bd5c10
namespace f4m_142bd5c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5c10()
{
}
}   // namespace f4m_142bd5c10

// @f4 0x142bd5c20
namespace f4m_142bd5c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5c20()
{
}
}   // namespace f4m_142bd5c20

// @f4 0x142bd5c30
namespace f4m_142bd5c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5c30()
{
}
}   // namespace f4m_142bd5c30

// @f4 0x142bd5c40
namespace f4m_142bd5c40 {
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
void DestroyNiPtrArray_142bd5c40() {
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
}   // namespace f4m_142bd5c40

// @f4 0x142bd5ce0
namespace f4m_142bd5ce0 {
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
void DestroyNiPtrArray_142bd5ce0() {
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
}   // namespace f4m_142bd5ce0

// @f4 0x142bd5d40
namespace f4m_142bd5d40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5d40()
{
}
}   // namespace f4m_142bd5d40

// @f4 0x142bd5d50
namespace f4m_142bd5d50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5d50()
{
}
}   // namespace f4m_142bd5d50

// @f4 0x142bd5d60
namespace f4m_142bd5d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5d60()
{
}
}   // namespace f4m_142bd5d60

// @f4 0x142bd5d70
namespace f4m_142bd5d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5d70()
{
}
}   // namespace f4m_142bd5d70

// @f4 0x142bd5d80
namespace f4m_142bd5d80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5d80()
{
}
}   // namespace f4m_142bd5d80

// @f4 0x142bd5d90
namespace f4m_142bd5d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437874a0;
void FUN_140173ae0(void *object);

void FUN_142bd5d90() { FUN_140173ae0(&DAT_1437874a0); }
}   // namespace f4m_142bd5d90

// @f4 0x142bd5da0
namespace f4m_142bd5da0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d31840[];
extern void* DAT_1437874f8;
void FUN_14072e4d0(unsigned char);

void* FUN_142bd5da0()
{
    DAT_1437874f8 = DAT_142d31840;
    FUN_14072e4d0(8);
    DAT_1437874f8 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd5da0

// @f4 0x142bd5dd0
namespace f4m_142bd5dd0 {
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
void FUN_142bd5dd0()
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
}   // namespace f4m_142bd5dd0

// @f4 0x142bd5e30
namespace f4m_142bd5e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5e30()
{
}
}   // namespace f4m_142bd5e30

// @f4 0x142bd5e40
namespace f4m_142bd5e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5e40()
{
}
}   // namespace f4m_142bd5e40

// @f4 0x142bd5e50
namespace f4m_142bd5e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5e50()
{
}
}   // namespace f4m_142bd5e50

// @f4 0x142bd5e60
namespace f4m_142bd5e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5e60()
{
}
}   // namespace f4m_142bd5e60

// @f4 0x142bd5e70
namespace f4m_142bd5e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143787558;
void FUN_140173ae0(void *object);

void FUN_142bd5e70() { FUN_140173ae0(&DAT_143787558); }
}   // namespace f4m_142bd5e70

// @f4 0x142bd5e80
namespace f4m_142bd5e80 {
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
void DestroyNiPtrArray_142bd5e80() {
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
}   // namespace f4m_142bd5e80

// @f4 0x142bd5ee0
namespace f4m_142bd5ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5ee0()
{
}
}   // namespace f4m_142bd5ee0

// @f4 0x142bd5ef0
namespace f4m_142bd5ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5ef0()
{
}
}   // namespace f4m_142bd5ef0

// @f4 0x142bd5f00
namespace f4m_142bd5f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5f00()
{
}
}   // namespace f4m_142bd5f00

// @f4 0x142bd5f10
namespace f4m_142bd5f10 {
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
void DestroyNiPtrArray_142bd5f10() {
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
}   // namespace f4m_142bd5f10

// @f4 0x142bd5f70
namespace f4m_142bd5f70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5f70()
{
}
}   // namespace f4m_142bd5f70

// @f4 0x142bd5f80
namespace f4m_142bd5f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5f80()
{
}
}   // namespace f4m_142bd5f80

// @f4 0x142bd5f90
namespace f4m_142bd5f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5f90()
{
}
}   // namespace f4m_142bd5f90

// @f4 0x142bd5fa0
namespace f4m_142bd5fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5fa0()
{
}
}   // namespace f4m_142bd5fa0

// @f4 0x142bd5fb0
namespace f4m_142bd5fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd5fb0()
{
}
}   // namespace f4m_142bd5fb0

// @f4 0x142bd5fc0
namespace f4m_142bd5fc0 {
extern unsigned char DAT_142c5afb8[];
extern unsigned char DAT_142d32118[];
extern void* DAT_1437876b8;
void FUN_14072e4d0(unsigned char);

void* FUN_142bd5fc0()
{
    DAT_1437876b8 = DAT_142d32118;
    FUN_14072e4d0(0xa);
    DAT_1437876b8 = DAT_142c5afb8;
    return DAT_142c5afb8;
}
}   // namespace f4m_142bd5fc0

// @f4 0x142bd5ff0
namespace f4m_142bd5ff0 {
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
void DestroyNiPtrArray_142bd5ff0() {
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
}   // namespace f4m_142bd5ff0
