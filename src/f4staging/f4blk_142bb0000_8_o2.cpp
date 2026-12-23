// src/f4staging/f4blk_142bb0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bb8000
namespace f4m_142bb8000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a014a0;
void FUN_1402d1cf0(void *object);

void FUN_142bb8000() { FUN_1402d1cf0(&DAT_145a014a0); }
}   // namespace f4m_142bb8000

// @f4 0x142bb8010
namespace f4m_142bb8010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01510;
void FUN_1402d1cf0(void *object);

void FUN_142bb8010() { FUN_1402d1cf0(&DAT_145a01510); }
}   // namespace f4m_142bb8010

// @f4 0x142bb8020
namespace f4m_142bb8020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a015f0;
void FUN_1402d1cf0(void *object);

void FUN_142bb8020() { FUN_1402d1cf0(&DAT_145a015f0); }
}   // namespace f4m_142bb8020

// @f4 0x142bb8030
namespace f4m_142bb8030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a013c0;
void FUN_1402d1cf0(void *object);

void FUN_142bb8030() { FUN_1402d1cf0(&DAT_145a013c0); }
}   // namespace f4m_142bb8030

// @f4 0x142bb8040
namespace f4m_142bb8040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01430;
void FUN_1402d1cf0(void *object);

void FUN_142bb8040() { FUN_1402d1cf0(&DAT_145a01430); }
}   // namespace f4m_142bb8040

// @f4 0x142bb8050
namespace f4m_142bb8050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a015b8;
void FUN_1402d1cf0(void *object);

void FUN_142bb8050() { FUN_1402d1cf0(&DAT_145a015b8); }
}   // namespace f4m_142bb8050

// @f4 0x142bb8060
namespace f4m_142bb8060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a013f8;
void FUN_1402d1cf0(void *object);

void FUN_142bb8060() { FUN_1402d1cf0(&DAT_145a013f8); }
}   // namespace f4m_142bb8060

// @f4 0x142bb8070
namespace f4m_142bb8070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01548;
void FUN_1402d1cf0(void *object);

void FUN_142bb8070() { FUN_1402d1cf0(&DAT_145a01548); }
}   // namespace f4m_142bb8070

// @f4 0x142bb8080
namespace f4m_142bb8080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01580;
void FUN_1402d1cf0(void *object);

void FUN_142bb8080() { FUN_1402d1cf0(&DAT_145a01580); }
}   // namespace f4m_142bb8080

// @f4 0x142bb8090
namespace f4m_142bb8090 {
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
void DestroyNiPtrArray_142bb8090() {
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
}   // namespace f4m_142bb8090

// @f4 0x142bb8150
namespace f4m_142bb8150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8150()
{
}
}   // namespace f4m_142bb8150

// @f4 0x142bb8160
namespace f4m_142bb8160 {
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
void DestroyNiPtrArray_142bb8160() {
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
}   // namespace f4m_142bb8160

// @f4 0x142bb81c0
namespace f4m_142bb81c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb81c0()
{
}
}   // namespace f4m_142bb81c0

// @f4 0x142bb81d0
namespace f4m_142bb81d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb81d0()
{
}
}   // namespace f4m_142bb81d0

// @f4 0x142bb81e0
namespace f4m_142bb81e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb81e0()
{
}
}   // namespace f4m_142bb81e0

// @f4 0x142bb81f0
namespace f4m_142bb81f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb81f0()
{
}
}   // namespace f4m_142bb81f0

// @f4 0x142bb8200
namespace f4m_142bb8200 {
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
void DestroyNiPtrArray_142bb8200() {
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
}   // namespace f4m_142bb8200

// @f4 0x142bb8260
namespace f4m_142bb8260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8260()
{
}
}   // namespace f4m_142bb8260

// @f4 0x142bb8270
namespace f4m_142bb8270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8270()
{
}
}   // namespace f4m_142bb8270

// @f4 0x142bb8280
namespace f4m_142bb8280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8280()
{
}
}   // namespace f4m_142bb8280

// @f4 0x142bb8390
namespace f4m_142bb8390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8390()
{
}
}   // namespace f4m_142bb8390

// @f4 0x142bb83a0
namespace f4m_142bb83a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83a0()
{
}
}   // namespace f4m_142bb83a0

// @f4 0x142bb83b0
namespace f4m_142bb83b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83b0()
{
}
}   // namespace f4m_142bb83b0

// @f4 0x142bb83c0
namespace f4m_142bb83c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83c0()
{
}
}   // namespace f4m_142bb83c0

// @f4 0x142bb83d0
namespace f4m_142bb83d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83d0()
{
}
}   // namespace f4m_142bb83d0

// @f4 0x142bb83e0
namespace f4m_142bb83e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83e0()
{
}
}   // namespace f4m_142bb83e0

// @f4 0x142bb83f0
namespace f4m_142bb83f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb83f0()
{
}
}   // namespace f4m_142bb83f0

// @f4 0x142bb8400
namespace f4m_142bb8400 {
struct RefObject_142bb8400
{
    virtual ~RefObject_142bb8400();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bb8400* DAT_145a01740;

void FUN_142bb8400()
{
    RefObject_142bb8400* object = DAT_145a01740;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bb8400

// @f4 0x142bb8420
namespace f4m_142bb8420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a01768;
void FUN_1406a8830(void *object);

void FUN_142bb8420() { FUN_1406a8830(&DAT_145a01768); }
}   // namespace f4m_142bb8420

// @f4 0x142bb8430
namespace f4m_142bb8430 {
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
void FUN_142bb8430()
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
}   // namespace f4m_142bb8430

// @f4 0x142bb8490
namespace f4m_142bb8490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8490()
{
}
}   // namespace f4m_142bb8490

// @f4 0x142bb84a0
namespace f4m_142bb84a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb84a0()
{
}
}   // namespace f4m_142bb84a0

// @f4 0x142bb84b0
namespace f4m_142bb84b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb84b0()
{
}
}   // namespace f4m_142bb84b0

// @f4 0x142bb84c0
namespace f4m_142bb84c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb84c0()
{
}
}   // namespace f4m_142bb84c0

// @f4 0x142bb84d0
namespace f4m_142bb84d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb84d0()
{
}
}   // namespace f4m_142bb84d0

// @f4 0x142bb84e0
namespace f4m_142bb84e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb84e0()
{
}
}   // namespace f4m_142bb84e0

// @f4 0x142bb84f0
namespace f4m_142bb84f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb84f0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb84f0

// @f4 0x142bb8500
namespace f4m_142bb8500 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e50;

void FUN_142bb8500()
{
    DAT_143734e50 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8500

// @f4 0x142bb8510
namespace f4m_142bb8510 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e40;

void FUN_142bb8510()
{
    DAT_143734e40 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8510

// @f4 0x142bb8520
namespace f4m_142bb8520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e48;

void FUN_142bb8520()
{
    DAT_143734e48 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8520

// @f4 0x142bb8530
namespace f4m_142bb8530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e28;

void FUN_142bb8530()
{
    DAT_143734e28 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8530

// @f4 0x142bb8540
namespace f4m_142bb8540 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_145a02fe0;

void FUN_142bb8540()
{
    DAT_145a02fe0 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8540

// @f4 0x142bb8550
namespace f4m_142bb8550 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e58;

void FUN_142bb8550()
{
    DAT_143734e58 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8550

// @f4 0x142bb8560
namespace f4m_142bb8560 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e38;

void FUN_142bb8560()
{
    DAT_143734e38 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8560

// @f4 0x142bb8570
namespace f4m_142bb8570 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143734e30;

void FUN_142bb8570()
{
    DAT_143734e30 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8570

// @f4 0x142bb8580
namespace f4m_142bb8580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fb8;
void FUN_141b41e60(void *object);

void FUN_142bb8580() { FUN_141b41e60(&DAT_145a02fb8); }
}   // namespace f4m_142bb8580

// @f4 0x142bb8590
namespace f4m_142bb8590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fb0;
void FUN_141b41e60(void *object);

void FUN_142bb8590() { FUN_141b41e60(&DAT_145a02fb0); }
}   // namespace f4m_142bb8590

// @f4 0x142bb85a0
namespace f4m_142bb85a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fc0;
void FUN_141b41e60(void *object);

void FUN_142bb85a0() { FUN_141b41e60(&DAT_145a02fc0); }
}   // namespace f4m_142bb85a0

// @f4 0x142bb85b0
namespace f4m_142bb85b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fc8;
void FUN_141b41e60(void *object);

void FUN_142bb85b0() { FUN_141b41e60(&DAT_145a02fc8); }
}   // namespace f4m_142bb85b0

// @f4 0x142bb85c0
namespace f4m_142bb85c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fd8;
void FUN_141b41e60(void *object);

void FUN_142bb85c0() { FUN_141b41e60(&DAT_145a02fd8); }
}   // namespace f4m_142bb85c0

// @f4 0x142bb85d0
namespace f4m_142bb85d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fa8;
void FUN_141b41e60(void *object);

void FUN_142bb85d0() { FUN_141b41e60(&DAT_145a02fa8); }
}   // namespace f4m_142bb85d0

// @f4 0x142bb85e0
namespace f4m_142bb85e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a02fd0;
void FUN_141b41e60(void *object);

void FUN_142bb85e0() { FUN_141b41e60(&DAT_145a02fd0); }
}   // namespace f4m_142bb85e0

// @f4 0x142bb85f0
namespace f4m_142bb85f0 {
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
void DestroyNiPtrArray_142bb85f0() {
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
}   // namespace f4m_142bb85f0

// @f4 0x142bb8690
namespace f4m_142bb8690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd030;
void FUN_141b41e60(void *object);

void FUN_142bb8690() { FUN_141b41e60(&DAT_1458cd030); }
}   // namespace f4m_142bb8690

// @f4 0x142bb86a0
namespace f4m_142bb86a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb86a0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb86a0

// @f4 0x142bb86b0
namespace f4m_142bb86b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143736148;

void FUN_142bb86b0()
{
    DAT_143736148 = &DAT_142ceec90;
}
}   // namespace f4m_142bb86b0

// @f4 0x142bb86c0
namespace f4m_142bb86c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03000;
void FUN_141b41e60(void *object);

void FUN_142bb86c0() { FUN_141b41e60(&DAT_145a03000); }
}   // namespace f4m_142bb86c0

// @f4 0x142bb86d0
namespace f4m_142bb86d0 {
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
void FUN_142bb86d0()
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
}   // namespace f4m_142bb86d0

// @f4 0x142bb8770
namespace f4m_142bb8770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd030;
void FUN_141b41e60(void *object);

void FUN_142bb8770() { FUN_141b41e60(&DAT_1458cd030); }
}   // namespace f4m_142bb8770

// @f4 0x142bb8780
namespace f4m_142bb8780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb8780() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb8780

// @f4 0x142bb8790
namespace f4m_142bb8790 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_143736350;

void FUN_142bb8790()
{
    DAT_143736350 = &DAT_142ceec90;
}
}   // namespace f4m_142bb8790

// @f4 0x142bb87a0
namespace f4m_142bb87a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03020;
void FUN_141b41e60(void *object);

void FUN_142bb87a0() { FUN_141b41e60(&DAT_145a03020); }
}   // namespace f4m_142bb87a0

// @f4 0x142bb87d0
namespace f4m_142bb87d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03030;
void FUN_141b41e60(void *object);

void FUN_142bb87d0() { FUN_141b41e60(&DAT_145a03030); }
}   // namespace f4m_142bb87d0

// @f4 0x142bb87e0
namespace f4m_142bb87e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ceec90;
extern void* DAT_145a03038;

void FUN_142bb87e0()
{
    DAT_145a03038 = &DAT_142ceec90;
}
}   // namespace f4m_142bb87e0

// @f4 0x142bb87f0
namespace f4m_142bb87f0 {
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
void DestroyNiPtrArray_142bb87f0() {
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
}   // namespace f4m_142bb87f0

// @f4 0x142bb8850
namespace f4m_142bb8850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8850()
{
}
}   // namespace f4m_142bb8850

// @f4 0x142bb8860
namespace f4m_142bb8860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8860()
{
}
}   // namespace f4m_142bb8860

// @f4 0x142bb8870
namespace f4m_142bb8870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8870()
{
}
}   // namespace f4m_142bb8870

// @f4 0x142bb8880
namespace f4m_142bb8880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb8880()
{
}
}   // namespace f4m_142bb8880

// @f4 0x142bb8890
namespace f4m_142bb8890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030a0;
void FUN_141b41e60(void *object);

void FUN_142bb8890() { FUN_141b41e60(&DAT_145a030a0); }
}   // namespace f4m_142bb8890

// @f4 0x142bb88a0
namespace f4m_142bb88a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b0;
void FUN_141b41e60(void *object);

void FUN_142bb88a0() { FUN_141b41e60(&DAT_145a030b0); }
}   // namespace f4m_142bb88a0

// @f4 0x142bb88b0
namespace f4m_142bb88b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030d0;
void FUN_141b41e60(void *object);

void FUN_142bb88b0() { FUN_141b41e60(&DAT_145a030d0); }
}   // namespace f4m_142bb88b0

// @f4 0x142bb88c0
namespace f4m_142bb88c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c0;
void FUN_141b41e60(void *object);

void FUN_142bb88c0() { FUN_141b41e60(&DAT_145a030c0); }
}   // namespace f4m_142bb88c0

// @f4 0x142bb88d0
namespace f4m_142bb88d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb88d0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb88d0

// @f4 0x142bb88e0
namespace f4m_142bb88e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e0;
void FUN_141b41e60(void *object);

void FUN_142bb88e0() { FUN_141b41e60(&DAT_145a030e0); }
}   // namespace f4m_142bb88e0

// @f4 0x142bb88f0
namespace f4m_142bb88f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030f0;
void FUN_141b41e60(void *object);

void FUN_142bb88f0() { FUN_141b41e60(&DAT_145a030f0); }
}   // namespace f4m_142bb88f0

// @f4 0x142bb8900
namespace f4m_142bb8900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03100;
void FUN_141b41e60(void *object);

void FUN_142bb8900() { FUN_141b41e60(&DAT_145a03100); }
}   // namespace f4m_142bb8900

// @f4 0x142bb8910
namespace f4m_142bb8910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03110;
void FUN_141b41e60(void *object);

void FUN_142bb8910() { FUN_141b41e60(&DAT_145a03110); }
}   // namespace f4m_142bb8910

// @f4 0x142bb8920
namespace f4m_142bb8920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03120;
void FUN_141b41e60(void *object);

void FUN_142bb8920() { FUN_141b41e60(&DAT_145a03120); }
}   // namespace f4m_142bb8920

// @f4 0x142bb8930
namespace f4m_142bb8930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03130;
void FUN_141b41e60(void *object);

void FUN_142bb8930() { FUN_141b41e60(&DAT_145a03130); }
}   // namespace f4m_142bb8930

// @f4 0x142bb8940
namespace f4m_142bb8940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03138;
void FUN_141b41e60(void *object);

void FUN_142bb8940() { FUN_141b41e60(&DAT_145a03138); }
}   // namespace f4m_142bb8940

// @f4 0x142bb8950
namespace f4m_142bb8950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03148;
void FUN_141b41e60(void *object);

void FUN_142bb8950() { FUN_141b41e60(&DAT_145a03148); }
}   // namespace f4m_142bb8950

// @f4 0x142bb8960
namespace f4m_142bb8960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03158;
void FUN_141b41e60(void *object);

void FUN_142bb8960() { FUN_141b41e60(&DAT_145a03158); }
}   // namespace f4m_142bb8960

// @f4 0x142bb8970
namespace f4m_142bb8970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03150;
void FUN_141b41e60(void *object);

void FUN_142bb8970() { FUN_141b41e60(&DAT_145a03150); }
}   // namespace f4m_142bb8970

// @f4 0x142bb8980
namespace f4m_142bb8980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd178;
void FUN_141b41e60(void *object);

void FUN_142bb8980() { FUN_141b41e60(&DAT_1458cd178); }
}   // namespace f4m_142bb8980

// @f4 0x142bb8990
namespace f4m_142bb8990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03168;
void FUN_141b41e60(void *object);

void FUN_142bb8990() { FUN_141b41e60(&DAT_145a03168); }
}   // namespace f4m_142bb8990

// @f4 0x142bb89a0
namespace f4m_142bb89a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03178;
void FUN_141b41e60(void *object);

void FUN_142bb89a0() { FUN_141b41e60(&DAT_145a03178); }
}   // namespace f4m_142bb89a0

// @f4 0x142bb89b0
namespace f4m_142bb89b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03188;
void FUN_141b41e60(void *object);

void FUN_142bb89b0() { FUN_141b41e60(&DAT_145a03188); }
}   // namespace f4m_142bb89b0

// @f4 0x142bb89c0
namespace f4m_142bb89c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03198;
void FUN_141b41e60(void *object);

void FUN_142bb89c0() { FUN_141b41e60(&DAT_145a03198); }
}   // namespace f4m_142bb89c0

// @f4 0x142bb89d0
namespace f4m_142bb89d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031b0;
void FUN_141b41e60(void *object);

void FUN_142bb89d0() { FUN_141b41e60(&DAT_145a031b0); }
}   // namespace f4m_142bb89d0

// @f4 0x142bb89e0
namespace f4m_142bb89e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031c0;
void FUN_141b41e60(void *object);

void FUN_142bb89e0() { FUN_141b41e60(&DAT_145a031c0); }
}   // namespace f4m_142bb89e0

// @f4 0x142bb89f0
namespace f4m_142bb89f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cea60;
void FUN_141b41e60(void *object);

void FUN_142bb89f0() { FUN_141b41e60(&DAT_1458cea60); }
}   // namespace f4m_142bb89f0

// @f4 0x142bb8a00
namespace f4m_142bb8a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031d0;
void FUN_141b41e60(void *object);

void FUN_142bb8a00() { FUN_141b41e60(&DAT_145a031d0); }
}   // namespace f4m_142bb8a00

// @f4 0x142bb8a10
namespace f4m_142bb8a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceae0;
void FUN_141b41e60(void *object);

void FUN_142bb8a10() { FUN_141b41e60(&DAT_1458ceae0); }
}   // namespace f4m_142bb8a10

// @f4 0x142bb8a20
namespace f4m_142bb8a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142bb8a20() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142bb8a20

// @f4 0x142bb8a30
namespace f4m_142bb8a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031d8;
void FUN_141b41e60(void *object);

void FUN_142bb8a30() { FUN_141b41e60(&DAT_145a031d8); }
}   // namespace f4m_142bb8a30

// @f4 0x142bb8a40
namespace f4m_142bb8a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e8;
void FUN_141b41e60(void *object);

void FUN_142bb8a40() { FUN_141b41e60(&DAT_145a031e8); }
}   // namespace f4m_142bb8a40

// @f4 0x142bb8a50
namespace f4m_142bb8a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f0;
void FUN_141b41e60(void *object);

void FUN_142bb8a50() { FUN_141b41e60(&DAT_145a031f0); }
}   // namespace f4m_142bb8a50

// @f4 0x142bb8a60
namespace f4m_142bb8a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceb90;
void FUN_141b41e60(void *object);

void FUN_142bb8a60() { FUN_141b41e60(&DAT_1458ceb90); }
}   // namespace f4m_142bb8a60

// @f4 0x142bb8a70
namespace f4m_142bb8a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bb8a70() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bb8a70

// @f4 0x142bb8a80
namespace f4m_142bb8a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031a0;
void FUN_141b41e60(void *object);

void FUN_142bb8a80() { FUN_141b41e60(&DAT_145a031a0); }
}   // namespace f4m_142bb8a80

// @f4 0x142bb8a90
namespace f4m_142bb8a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03200;
void FUN_141b41e60(void *object);

void FUN_142bb8a90() { FUN_141b41e60(&DAT_145a03200); }
}   // namespace f4m_142bb8a90

// @f4 0x142bb8aa0
namespace f4m_142bb8aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03210;
void FUN_141b41e60(void *object);

void FUN_142bb8aa0() { FUN_141b41e60(&DAT_145a03210); }
}   // namespace f4m_142bb8aa0

// @f4 0x142bb8ab0
namespace f4m_142bb8ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03220;
void FUN_141b41e60(void *object);

void FUN_142bb8ab0() { FUN_141b41e60(&DAT_145a03220); }
}   // namespace f4m_142bb8ab0

// @f4 0x142bb8ac0
namespace f4m_142bb8ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03230;
void FUN_141b41e60(void *object);

void FUN_142bb8ac0() { FUN_141b41e60(&DAT_145a03230); }
}   // namespace f4m_142bb8ac0

// @f4 0x142bb8ad0
namespace f4m_142bb8ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03240;
void FUN_141b41e60(void *object);

void FUN_142bb8ad0() { FUN_141b41e60(&DAT_145a03240); }
}   // namespace f4m_142bb8ad0

// @f4 0x142bb8ae0
namespace f4m_142bb8ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438ccff0;
void FUN_141b41e60(void *object);

void FUN_142bb8ae0() { FUN_141b41e60(&DAT_1438ccff0); }
}   // namespace f4m_142bb8ae0

// @f4 0x142bb8af0
namespace f4m_142bb8af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142bb8af0() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142bb8af0

// @f4 0x142bb8b00
namespace f4m_142bb8b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd030;
void FUN_141b41e60(void *object);

void FUN_142bb8b00() { FUN_141b41e60(&DAT_1458cd030); }
}   // namespace f4m_142bb8b00

// @f4 0x142bb8b10
namespace f4m_142bb8b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb8b10() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb8b10

// @f4 0x142bb8b20
namespace f4m_142bb8b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030a8;
void FUN_141b41e60(void *object);

void FUN_142bb8b20() { FUN_141b41e60(&DAT_145a030a8); }
}   // namespace f4m_142bb8b20

// @f4 0x142bb8b30
namespace f4m_142bb8b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b8;
void FUN_141b41e60(void *object);

void FUN_142bb8b30() { FUN_141b41e60(&DAT_145a030b8); }
}   // namespace f4m_142bb8b30

// @f4 0x142bb8b40
namespace f4m_142bb8b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030d8;
void FUN_141b41e60(void *object);

void FUN_142bb8b40() { FUN_141b41e60(&DAT_145a030d8); }
}   // namespace f4m_142bb8b40

// @f4 0x142bb8b50
namespace f4m_142bb8b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c8;
void FUN_141b41e60(void *object);

void FUN_142bb8b50() { FUN_141b41e60(&DAT_145a030c8); }
}   // namespace f4m_142bb8b50

// @f4 0x142bb8b60
namespace f4m_142bb8b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb8b60() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb8b60

// @f4 0x142bb8b70
namespace f4m_142bb8b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e8;
void FUN_141b41e60(void *object);

void FUN_142bb8b70() { FUN_141b41e60(&DAT_145a030e8); }
}   // namespace f4m_142bb8b70

// @f4 0x142bb8b80
namespace f4m_142bb8b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030f8;
void FUN_141b41e60(void *object);

void FUN_142bb8b80() { FUN_141b41e60(&DAT_145a030f8); }
}   // namespace f4m_142bb8b80

// @f4 0x142bb8b90
namespace f4m_142bb8b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03108;
void FUN_141b41e60(void *object);

void FUN_142bb8b90() { FUN_141b41e60(&DAT_145a03108); }
}   // namespace f4m_142bb8b90

// @f4 0x142bb8ba0
namespace f4m_142bb8ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03118;
void FUN_141b41e60(void *object);

void FUN_142bb8ba0() { FUN_141b41e60(&DAT_145a03118); }
}   // namespace f4m_142bb8ba0

// @f4 0x142bb8bb0
namespace f4m_142bb8bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03128;
void FUN_141b41e60(void *object);

void FUN_142bb8bb0() { FUN_141b41e60(&DAT_145a03128); }
}   // namespace f4m_142bb8bb0

// @f4 0x142bb8bc0
namespace f4m_142bb8bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03140;
void FUN_141b41e60(void *object);

void FUN_142bb8bc0() { FUN_141b41e60(&DAT_145a03140); }
}   // namespace f4m_142bb8bc0

// @f4 0x142bb8bd0
namespace f4m_142bb8bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03160;
void FUN_141b41e60(void *object);

void FUN_142bb8bd0() { FUN_141b41e60(&DAT_145a03160); }
}   // namespace f4m_142bb8bd0

// @f4 0x142bb8be0
namespace f4m_142bb8be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd180;
void FUN_141b41e60(void *object);

void FUN_142bb8be0() { FUN_141b41e60(&DAT_1458cd180); }
}   // namespace f4m_142bb8be0

// @f4 0x142bb8bf0
namespace f4m_142bb8bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03170;
void FUN_141b41e60(void *object);

void FUN_142bb8bf0() { FUN_141b41e60(&DAT_145a03170); }
}   // namespace f4m_142bb8bf0

// @f4 0x142bb8c00
namespace f4m_142bb8c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03180;
void FUN_141b41e60(void *object);

void FUN_142bb8c00() { FUN_141b41e60(&DAT_145a03180); }
}   // namespace f4m_142bb8c00

// @f4 0x142bb8c10
namespace f4m_142bb8c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03190;
void FUN_141b41e60(void *object);

void FUN_142bb8c10() { FUN_141b41e60(&DAT_145a03190); }
}   // namespace f4m_142bb8c10

// @f4 0x142bb8c20
namespace f4m_142bb8c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031a8;
void FUN_141b41e60(void *object);

void FUN_142bb8c20() { FUN_141b41e60(&DAT_145a031a8); }
}   // namespace f4m_142bb8c20

// @f4 0x142bb8c30
namespace f4m_142bb8c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031b8;
void FUN_141b41e60(void *object);

void FUN_142bb8c30() { FUN_141b41e60(&DAT_145a031b8); }
}   // namespace f4m_142bb8c30

// @f4 0x142bb8c40
namespace f4m_142bb8c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031c8;
void FUN_141b41e60(void *object);

void FUN_142bb8c40() { FUN_141b41e60(&DAT_145a031c8); }
}   // namespace f4m_142bb8c40

// @f4 0x142bb8c50
namespace f4m_142bb8c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cea68;
void FUN_141b41e60(void *object);

void FUN_142bb8c50() { FUN_141b41e60(&DAT_1458cea68); }
}   // namespace f4m_142bb8c50

// @f4 0x142bb8c60
namespace f4m_142bb8c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceae8;
void FUN_141b41e60(void *object);

void FUN_142bb8c60() { FUN_141b41e60(&DAT_1458ceae8); }
}   // namespace f4m_142bb8c60

// @f4 0x142bb8c70
namespace f4m_142bb8c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142bb8c70() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142bb8c70

// @f4 0x142bb8c80
namespace f4m_142bb8c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e0;
void FUN_141b41e60(void *object);

void FUN_142bb8c80() { FUN_141b41e60(&DAT_145a031e0); }
}   // namespace f4m_142bb8c80

// @f4 0x142bb8c90
namespace f4m_142bb8c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f8;
void FUN_141b41e60(void *object);

void FUN_142bb8c90() { FUN_141b41e60(&DAT_145a031f8); }
}   // namespace f4m_142bb8c90

// @f4 0x142bb8ca0
namespace f4m_142bb8ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceb98;
void FUN_141b41e60(void *object);

void FUN_142bb8ca0() { FUN_141b41e60(&DAT_1458ceb98); }
}   // namespace f4m_142bb8ca0

// @f4 0x142bb8cb0
namespace f4m_142bb8cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bb8cb0() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bb8cb0

// @f4 0x142bb8cc0
namespace f4m_142bb8cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb8cc0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb8cc0

// @f4 0x142bb8cd0
namespace f4m_142bb8cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb8cd0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb8cd0

// @f4 0x142bb8ce0
namespace f4m_142bb8ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb8ce0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb8ce0

// @f4 0x142bb8cf0
namespace f4m_142bb8cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb8cf0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb8cf0

// @f4 0x142bb8d00
namespace f4m_142bb8d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb8d00() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb8d00

// @f4 0x142bb8d10
namespace f4m_142bb8d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb8d10() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb8d10

// @f4 0x142bb8d20
namespace f4m_142bb8d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb8d20() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb8d20

// @f4 0x142bb8d30
namespace f4m_142bb8d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb8d30() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb8d30

// @f4 0x142bb8d40
namespace f4m_142bb8d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb8d40() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb8d40

// @f4 0x142bb8d50
namespace f4m_142bb8d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03208;
void FUN_141b41e60(void *object);

void FUN_142bb8d50() { FUN_141b41e60(&DAT_145a03208); }
}   // namespace f4m_142bb8d50

// @f4 0x142bb8d60
namespace f4m_142bb8d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03218;
void FUN_141b41e60(void *object);

void FUN_142bb8d60() { FUN_141b41e60(&DAT_145a03218); }
}   // namespace f4m_142bb8d60

// @f4 0x142bb8d70
namespace f4m_142bb8d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03228;
void FUN_141b41e60(void *object);

void FUN_142bb8d70() { FUN_141b41e60(&DAT_145a03228); }
}   // namespace f4m_142bb8d70

// @f4 0x142bb8d80
namespace f4m_142bb8d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03238;
void FUN_141b41e60(void *object);

void FUN_142bb8d80() { FUN_141b41e60(&DAT_145a03238); }
}   // namespace f4m_142bb8d80

// @f4 0x142bb8d90
namespace f4m_142bb8d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03248;
void FUN_141b41e60(void *object);

void FUN_142bb8d90() { FUN_141b41e60(&DAT_145a03248); }
}   // namespace f4m_142bb8d90

// @f4 0x142bb8da0
namespace f4m_142bb8da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a033d8;
void FUN_1406b93e0(void *object);

void FUN_142bb8da0() { FUN_1406b93e0(&DAT_145a033d8); }
}   // namespace f4m_142bb8da0

// @f4 0x142bb8db0
namespace f4m_142bb8db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a04c08;
void FUN_1406b9480(void *object);

void FUN_142bb8db0() { FUN_1406b9480(&DAT_145a04c08); }
}   // namespace f4m_142bb8db0

// @f4 0x142bb8dc0
namespace f4m_142bb8dc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* DAT_145a03268;

void FUN_142bb8dc0()
{
    DAT_145a03268 = &DAT_142cf0570;
}
}   // namespace f4m_142bb8dc0

// @f4 0x142bb8dd0
namespace f4m_142bb8dd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* DAT_145a03260;

void FUN_142bb8dd0()
{
    DAT_145a03260 = &DAT_142cf0570;
}
}   // namespace f4m_142bb8dd0

// @f4 0x142bb8de0
namespace f4m_142bb8de0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* DAT_145a03270;

void FUN_142bb8de0()
{
    DAT_145a03270 = &DAT_142cf0570;
}
}   // namespace f4m_142bb8de0

// @f4 0x142bb8df0
namespace f4m_142bb8df0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0570;
extern void* DAT_145a03250;

void FUN_142bb8df0()
{
    DAT_145a03250 = &DAT_142cf0570;
}
}   // namespace f4m_142bb8df0

// @f4 0x142bb8e00
namespace f4m_142bb8e00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032c0;

void FUN_142bb8e00()
{
    DAT_145a032c0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e00

// @f4 0x142bb8e10
namespace f4m_142bb8e10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032c8;

void FUN_142bb8e10()
{
    DAT_145a032c8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e10

// @f4 0x142bb8e20
namespace f4m_142bb8e20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032d0;

void FUN_142bb8e20()
{
    DAT_145a032d0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e20

// @f4 0x142bb8e30
namespace f4m_142bb8e30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032d8;

void FUN_142bb8e30()
{
    DAT_145a032d8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e30

// @f4 0x142bb8e40
namespace f4m_142bb8e40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032e0;

void FUN_142bb8e40()
{
    DAT_145a032e0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e40

// @f4 0x142bb8e50
namespace f4m_142bb8e50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032e8;

void FUN_142bb8e50()
{
    DAT_145a032e8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e50

// @f4 0x142bb8e60
namespace f4m_142bb8e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032f0;

void FUN_142bb8e60()
{
    DAT_145a032f0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e60

// @f4 0x142bb8e70
namespace f4m_142bb8e70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032f8;

void FUN_142bb8e70()
{
    DAT_145a032f8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e70

// @f4 0x142bb8e80
namespace f4m_142bb8e80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03300;

void FUN_142bb8e80()
{
    DAT_145a03300 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e80

// @f4 0x142bb8e90
namespace f4m_142bb8e90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03308;

void FUN_142bb8e90()
{
    DAT_145a03308 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8e90

// @f4 0x142bb8ea0
namespace f4m_142bb8ea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03310;

void FUN_142bb8ea0()
{
    DAT_145a03310 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ea0

// @f4 0x142bb8eb0
namespace f4m_142bb8eb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03318;

void FUN_142bb8eb0()
{
    DAT_145a03318 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8eb0

// @f4 0x142bb8ec0
namespace f4m_142bb8ec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03320;

void FUN_142bb8ec0()
{
    DAT_145a03320 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ec0

// @f4 0x142bb8ed0
namespace f4m_142bb8ed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03328;

void FUN_142bb8ed0()
{
    DAT_145a03328 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ed0

// @f4 0x142bb8ee0
namespace f4m_142bb8ee0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03330;

void FUN_142bb8ee0()
{
    DAT_145a03330 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ee0

// @f4 0x142bb8ef0
namespace f4m_142bb8ef0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03338;

void FUN_142bb8ef0()
{
    DAT_145a03338 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8ef0

// @f4 0x142bb8f00
namespace f4m_142bb8f00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03340;

void FUN_142bb8f00()
{
    DAT_145a03340 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f00

// @f4 0x142bb8f10
namespace f4m_142bb8f10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03348;

void FUN_142bb8f10()
{
    DAT_145a03348 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f10

// @f4 0x142bb8f20
namespace f4m_142bb8f20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03350;

void FUN_142bb8f20()
{
    DAT_145a03350 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f20

// @f4 0x142bb8f30
namespace f4m_142bb8f30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03358;

void FUN_142bb8f30()
{
    DAT_145a03358 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f30

// @f4 0x142bb8f40
namespace f4m_142bb8f40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a033b8;

void FUN_142bb8f40()
{
    DAT_145a033b8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f40

// @f4 0x142bb8f50
namespace f4m_142bb8f50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03368;

void FUN_142bb8f50()
{
    DAT_145a03368 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f50

// @f4 0x142bb8f60
namespace f4m_142bb8f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03370;

void FUN_142bb8f60()
{
    DAT_145a03370 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f60

// @f4 0x142bb8f70
namespace f4m_142bb8f70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03378;

void FUN_142bb8f70()
{
    DAT_145a03378 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f70

// @f4 0x142bb8f80
namespace f4m_142bb8f80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03380;

void FUN_142bb8f80()
{
    DAT_145a03380 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f80

// @f4 0x142bb8f90
namespace f4m_142bb8f90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03388;

void FUN_142bb8f90()
{
    DAT_145a03388 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8f90

// @f4 0x142bb8fa0
namespace f4m_142bb8fa0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* DAT_145a03278;

void FUN_142bb8fa0()
{
    DAT_145a03278 = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fa0

// @f4 0x142bb8fb0
namespace f4m_142bb8fb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* DAT_145a03298;

void FUN_142bb8fb0()
{
    DAT_145a03298 = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fb0

// @f4 0x142bb8fc0
namespace f4m_142bb8fc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032b8;

void FUN_142bb8fc0()
{
    DAT_145a032b8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8fc0

// @f4 0x142bb8fd0
namespace f4m_142bb8fd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* DAT_145a03280;

void FUN_142bb8fd0()
{
    DAT_145a03280 = &DAT_142cf0738;
}
}   // namespace f4m_142bb8fd0

// @f4 0x142bb8fe0
namespace f4m_142bb8fe0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032a0;

void FUN_142bb8fe0()
{
    DAT_145a032a0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb8fe0

// @f4 0x142bb8ff0
namespace f4m_142bb8ff0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* DAT_145a03290;

void FUN_142bb8ff0()
{
    DAT_145a03290 = &DAT_142cf0738;
}
}   // namespace f4m_142bb8ff0
