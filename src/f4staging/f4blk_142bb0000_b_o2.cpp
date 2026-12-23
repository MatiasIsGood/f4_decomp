// src/f4staging/f4blk_142bb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142bbb000
namespace f4m_142bbb000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05640;

void FUN_142bbb000()
{
    DAT_145a05640 = &DAT_142c49d38;
}
}   // namespace f4m_142bbb000

// @f4 0x142bbb010
namespace f4m_142bbb010 {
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
void DestroyNiPtrArray_142bbb010() {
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
}   // namespace f4m_142bbb010

// @f4 0x142bbb070
namespace f4m_142bbb070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb070()
{
}
}   // namespace f4m_142bbb070

// @f4 0x142bbb080
namespace f4m_142bbb080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb080()
{
}
}   // namespace f4m_142bbb080

// @f4 0x142bbb090
namespace f4m_142bbb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb090()
{
}
}   // namespace f4m_142bbb090

// @f4 0x142bbb0a0
namespace f4m_142bbb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb0a0()
{
}
}   // namespace f4m_142bbb0a0

// @f4 0x142bbb0b0
namespace f4m_142bbb0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbb0b0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbb0b0

// @f4 0x142bbb0c0
namespace f4m_142bbb0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031b0;
void FUN_141b41e60(void *object);

void FUN_142bbb0c0() { FUN_141b41e60(&DAT_145a031b0); }
}   // namespace f4m_142bbb0c0

// @f4 0x142bbb0d0
namespace f4m_142bbb0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbb0d0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbb0d0

// @f4 0x142bbb0e0
namespace f4m_142bbb0e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbb0e0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbb0e0

// @f4 0x142bbb0f0
namespace f4m_142bbb0f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031b8;
void FUN_141b41e60(void *object);

void FUN_142bbb0f0() { FUN_141b41e60(&DAT_145a031b8); }
}   // namespace f4m_142bbb0f0

// @f4 0x142bbb100
namespace f4m_142bbb100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbb100() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbb100

// @f4 0x142bbb110
namespace f4m_142bbb110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbb110() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbb110

// @f4 0x142bbb120
namespace f4m_142bbb120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbb120() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbb120

// @f4 0x142bbb130
namespace f4m_142bbb130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbb130() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbb130

// @f4 0x142bbb140
namespace f4m_142bbb140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbb140() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbb140

// @f4 0x142bbb150
namespace f4m_142bbb150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbb150() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbb150

// @f4 0x142bbb160
namespace f4m_142bbb160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbb160() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbb160

// @f4 0x142bbb170
namespace f4m_142bbb170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbb170() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbb170

// @f4 0x142bbb180
namespace f4m_142bbb180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbb180() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbb180

// @f4 0x142bbb190
namespace f4m_142bbb190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a056a0;

void FUN_142bbb190()
{
    DAT_145a056a0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbb190

// @f4 0x142bbb1a0
namespace f4m_142bbb1a0 {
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
void FUN_142bbb1a0()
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
}   // namespace f4m_142bbb1a0

// @f4 0x142bbb200
namespace f4m_142bbb200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb200()
{
}
}   // namespace f4m_142bbb200

// @f4 0x142bbb210
namespace f4m_142bbb210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb210()
{
}
}   // namespace f4m_142bbb210

// @f4 0x142bbb220
namespace f4m_142bbb220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb220()
{
}
}   // namespace f4m_142bbb220

// @f4 0x142bbb230
namespace f4m_142bbb230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb230()
{
}
}   // namespace f4m_142bbb230

// @f4 0x142bbb240
namespace f4m_142bbb240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb240()
{
}
}   // namespace f4m_142bbb240

// @f4 0x142bbb250
namespace f4m_142bbb250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb250()
{
}
}   // namespace f4m_142bbb250

// @f4 0x142bbb260
namespace f4m_142bbb260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbb260() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbb260

// @f4 0x142bbb270
namespace f4m_142bbb270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031c0;
void FUN_141b41e60(void *object);

void FUN_142bbb270() { FUN_141b41e60(&DAT_145a031c0); }
}   // namespace f4m_142bbb270

// @f4 0x142bbb280
namespace f4m_142bbb280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e8;
void FUN_141b41e60(void *object);

void FUN_142bbb280() { FUN_141b41e60(&DAT_145a031e8); }
}   // namespace f4m_142bbb280

// @f4 0x142bbb290
namespace f4m_142bbb290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f0;
void FUN_141b41e60(void *object);

void FUN_142bbb290() { FUN_141b41e60(&DAT_145a031f0); }
}   // namespace f4m_142bbb290

// @f4 0x142bbb2a0
namespace f4m_142bbb2a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03200;
void FUN_141b41e60(void *object);

void FUN_142bbb2a0() { FUN_141b41e60(&DAT_145a03200); }
}   // namespace f4m_142bbb2a0

// @f4 0x142bbb2b0
namespace f4m_142bbb2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbb2b0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbb2b0

// @f4 0x142bbb2c0
namespace f4m_142bbb2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbb2c0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbb2c0

// @f4 0x142bbb2d0
namespace f4m_142bbb2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031c8;
void FUN_141b41e60(void *object);

void FUN_142bbb2d0() { FUN_141b41e60(&DAT_145a031c8); }
}   // namespace f4m_142bbb2d0

// @f4 0x142bbb2e0
namespace f4m_142bbb2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f8;
void FUN_141b41e60(void *object);

void FUN_142bbb2e0() { FUN_141b41e60(&DAT_145a031f8); }
}   // namespace f4m_142bbb2e0

// @f4 0x142bbb2f0
namespace f4m_142bbb2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbb2f0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbb2f0

// @f4 0x142bbb300
namespace f4m_142bbb300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbb300() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbb300

// @f4 0x142bbb310
namespace f4m_142bbb310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbb310() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbb310

// @f4 0x142bbb320
namespace f4m_142bbb320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbb320() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbb320

// @f4 0x142bbb330
namespace f4m_142bbb330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbb330() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbb330

// @f4 0x142bbb340
namespace f4m_142bbb340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbb340() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbb340

// @f4 0x142bbb350
namespace f4m_142bbb350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbb350() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbb350

// @f4 0x142bbb360
namespace f4m_142bbb360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbb360() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbb360

// @f4 0x142bbb370
namespace f4m_142bbb370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbb370() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbb370

// @f4 0x142bbb380
namespace f4m_142bbb380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03208;
void FUN_141b41e60(void *object);

void FUN_142bbb380() { FUN_141b41e60(&DAT_145a03208); }
}   // namespace f4m_142bbb380

// @f4 0x142bbb390
namespace f4m_142bbb390 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05700;

void FUN_142bbb390()
{
    DAT_145a05700 = &DAT_142c49d38;
}
}   // namespace f4m_142bbb390

// @f4 0x142bbb3a0
namespace f4m_142bbb3a0 {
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
void DestroyNiPtrArray_142bbb3a0() {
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
}   // namespace f4m_142bbb3a0

// @f4 0x142bbb400
namespace f4m_142bbb400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb400()
{
}
}   // namespace f4m_142bbb400

// @f4 0x142bbb410
namespace f4m_142bbb410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb410()
{
}
}   // namespace f4m_142bbb410

// @f4 0x142bbb420
namespace f4m_142bbb420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb420()
{
}
}   // namespace f4m_142bbb420

// @f4 0x142bbb430
namespace f4m_142bbb430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb430()
{
}
}   // namespace f4m_142bbb430

// @f4 0x142bbb440
namespace f4m_142bbb440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbb440() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbb440

// @f4 0x142bbb450
namespace f4m_142bbb450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03130;
void FUN_141b41e60(void *object);

void FUN_142bbb450() { FUN_141b41e60(&DAT_145a03130); }
}   // namespace f4m_142bbb450

// @f4 0x142bbb460
namespace f4m_142bbb460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03138;
void FUN_141b41e60(void *object);

void FUN_142bbb460() { FUN_141b41e60(&DAT_145a03138); }
}   // namespace f4m_142bbb460

// @f4 0x142bbb470
namespace f4m_142bbb470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031d0;
void FUN_141b41e60(void *object);

void FUN_142bbb470() { FUN_141b41e60(&DAT_145a031d0); }
}   // namespace f4m_142bbb470

// @f4 0x142bbb480
namespace f4m_142bbb480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbb480() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbb480

// @f4 0x142bbb490
namespace f4m_142bbb490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03140;
void FUN_141b41e60(void *object);

void FUN_142bbb490() { FUN_141b41e60(&DAT_145a03140); }
}   // namespace f4m_142bbb490

// @f4 0x142bbb4a0
namespace f4m_142bbb4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbb4a0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbb4a0

// @f4 0x142bbb4b0
namespace f4m_142bbb4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbb4b0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbb4b0

// @f4 0x142bbb4c0
namespace f4m_142bbb4c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbb4c0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbb4c0

// @f4 0x142bbb4d0
namespace f4m_142bbb4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbb4d0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbb4d0

// @f4 0x142bbb4e0
namespace f4m_142bbb4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbb4e0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbb4e0

// @f4 0x142bbb4f0
namespace f4m_142bbb4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbb4f0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbb4f0

// @f4 0x142bbb500
namespace f4m_142bbb500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbb500() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbb500

// @f4 0x142bbb510
namespace f4m_142bbb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbb510() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbb510

// @f4 0x142bbb520
namespace f4m_142bbb520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbb520() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbb520

// @f4 0x142bbb530
namespace f4m_142bbb530 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05770;

void FUN_142bbb530()
{
    DAT_145a05770 = &DAT_142c49d38;
}
}   // namespace f4m_142bbb530

// @f4 0x142bbb540
namespace f4m_142bbb540 {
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
void FUN_142bbb540()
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
}   // namespace f4m_142bbb540

// @f4 0x142bbb5a0
namespace f4m_142bbb5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5a0()
{
}
}   // namespace f4m_142bbb5a0

// @f4 0x142bbb5b0
namespace f4m_142bbb5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5b0()
{
}
}   // namespace f4m_142bbb5b0

// @f4 0x142bbb5c0
namespace f4m_142bbb5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5c0()
{
}
}   // namespace f4m_142bbb5c0

// @f4 0x142bbb5d0
namespace f4m_142bbb5d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5d0()
{
}
}   // namespace f4m_142bbb5d0

// @f4 0x142bbb5e0
namespace f4m_142bbb5e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5e0()
{
}
}   // namespace f4m_142bbb5e0

// @f4 0x142bbb5f0
namespace f4m_142bbb5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb5f0()
{
}
}   // namespace f4m_142bbb5f0

// @f4 0x142bbb600
namespace f4m_142bbb600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbb600() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbb600

// @f4 0x142bbb610
namespace f4m_142bbb610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e0;
void FUN_141b41e60(void *object);

void FUN_142bbb610() { FUN_141b41e60(&DAT_145a030e0); }
}   // namespace f4m_142bbb610

// @f4 0x142bbb620
namespace f4m_142bbb620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c0;
void FUN_141b41e60(void *object);

void FUN_142bbb620() { FUN_141b41e60(&DAT_1459da1c0); }
}   // namespace f4m_142bbb620

// @f4 0x142bbb630
namespace f4m_142bbb630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e8;
void FUN_141b41e60(void *object);

void FUN_142bbb630() { FUN_141b41e60(&DAT_145a031e8); }
}   // namespace f4m_142bbb630

// @f4 0x142bbb640
namespace f4m_142bbb640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f0;
void FUN_141b41e60(void *object);

void FUN_142bbb640() { FUN_141b41e60(&DAT_145a031f0); }
}   // namespace f4m_142bbb640

// @f4 0x142bbb650
namespace f4m_142bbb650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03200;
void FUN_141b41e60(void *object);

void FUN_142bbb650() { FUN_141b41e60(&DAT_145a03200); }
}   // namespace f4m_142bbb650

// @f4 0x142bbb660
namespace f4m_142bbb660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03240;
void FUN_141b41e60(void *object);

void FUN_142bbb660() { FUN_141b41e60(&DAT_145a03240); }
}   // namespace f4m_142bbb660

// @f4 0x142bbb670
namespace f4m_142bbb670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd030;
void FUN_141b41e60(void *object);

void FUN_142bbb670() { FUN_141b41e60(&DAT_1458cd030); }
}   // namespace f4m_142bbb670

// @f4 0x142bbb680
namespace f4m_142bbb680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbb680() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbb680

// @f4 0x142bbb690
namespace f4m_142bbb690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbb690() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbb690

// @f4 0x142bbb6a0
namespace f4m_142bbb6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e8;
void FUN_141b41e60(void *object);

void FUN_142bbb6a0() { FUN_141b41e60(&DAT_145a030e8); }
}   // namespace f4m_142bbb6a0

// @f4 0x142bbb6b0
namespace f4m_142bbb6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459da1c8;
void FUN_141b41e60(void *object);

void FUN_142bbb6b0() { FUN_141b41e60(&DAT_1459da1c8); }
}   // namespace f4m_142bbb6b0

// @f4 0x142bbb6c0
namespace f4m_142bbb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f8;
void FUN_141b41e60(void *object);

void FUN_142bbb6c0() { FUN_141b41e60(&DAT_145a031f8); }
}   // namespace f4m_142bbb6c0

// @f4 0x142bbb6d0
namespace f4m_142bbb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbb6d0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbb6d0

// @f4 0x142bbb6e0
namespace f4m_142bbb6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbb6e0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbb6e0

// @f4 0x142bbb6f0
namespace f4m_142bbb6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbb6f0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbb6f0

// @f4 0x142bbb700
namespace f4m_142bbb700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbb700() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbb700

// @f4 0x142bbb710
namespace f4m_142bbb710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbb710() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbb710

// @f4 0x142bbb720
namespace f4m_142bbb720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbb720() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbb720

// @f4 0x142bbb730
namespace f4m_142bbb730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbb730() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbb730

// @f4 0x142bbb740
namespace f4m_142bbb740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbb740() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbb740

// @f4 0x142bbb750
namespace f4m_142bbb750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbb750() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbb750

// @f4 0x142bbb760
namespace f4m_142bbb760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03208;
void FUN_141b41e60(void *object);

void FUN_142bbb760() { FUN_141b41e60(&DAT_145a03208); }
}   // namespace f4m_142bbb760

// @f4 0x142bbb770
namespace f4m_142bbb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03248;
void FUN_141b41e60(void *object);

void FUN_142bbb770() { FUN_141b41e60(&DAT_145a03248); }
}   // namespace f4m_142bbb770

// @f4 0x142bbb780
namespace f4m_142bbb780 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a057d0;

void FUN_142bbb780()
{
    DAT_145a057d0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbb780

// @f4 0x142bbb890
namespace f4m_142bbb890 {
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
void DestroyNiPtrArray_142bbb890() {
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
}   // namespace f4m_142bbb890

// @f4 0x142bbb8f0
namespace f4m_142bbb8f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb8f0()
{
}
}   // namespace f4m_142bbb8f0

// @f4 0x142bbb900
namespace f4m_142bbb900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb900()
{
}
}   // namespace f4m_142bbb900

// @f4 0x142bbb910
namespace f4m_142bbb910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb910()
{
}
}   // namespace f4m_142bbb910

// @f4 0x142bbb920
namespace f4m_142bbb920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbb920()
{
}
}   // namespace f4m_142bbb920

// @f4 0x142bbb930
namespace f4m_142bbb930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbb930() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbb930

// @f4 0x142bbb940
namespace f4m_142bbb940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031d8;
void FUN_141b41e60(void *object);

void FUN_142bbb940() { FUN_141b41e60(&DAT_145a031d8); }
}   // namespace f4m_142bbb940

// @f4 0x142bbb950
namespace f4m_142bbb950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbb950() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbb950

// @f4 0x142bbb960
namespace f4m_142bbb960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e0;
void FUN_141b41e60(void *object);

void FUN_142bbb960() { FUN_141b41e60(&DAT_145a031e0); }
}   // namespace f4m_142bbb960

// @f4 0x142bbb970
namespace f4m_142bbb970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbb970() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbb970

// @f4 0x142bbb980
namespace f4m_142bbb980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbb980() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbb980

// @f4 0x142bbb990
namespace f4m_142bbb990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbb990() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbb990

// @f4 0x142bbb9a0
namespace f4m_142bbb9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbb9a0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbb9a0

// @f4 0x142bbb9b0
namespace f4m_142bbb9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbb9b0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbb9b0

// @f4 0x142bbb9c0
namespace f4m_142bbb9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbb9c0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbb9c0

// @f4 0x142bbb9d0
namespace f4m_142bbb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbb9d0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbb9d0

// @f4 0x142bbb9e0
namespace f4m_142bbb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbb9e0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbb9e0

// @f4 0x142bbb9f0
namespace f4m_142bbb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbb9f0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbb9f0

// @f4 0x142bbba00
namespace f4m_142bbba00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05840;

void FUN_142bbba00()
{
    DAT_145a05840 = &DAT_142c49d38;
}
}   // namespace f4m_142bbba00

// @f4 0x142bbba10
namespace f4m_142bbba10 {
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
void FUN_142bbba10()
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
}   // namespace f4m_142bbba10

// @f4 0x142bbba70
namespace f4m_142bbba70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbba70()
{
}
}   // namespace f4m_142bbba70

// @f4 0x142bbba80
namespace f4m_142bbba80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbba80()
{
}
}   // namespace f4m_142bbba80

// @f4 0x142bbba90
namespace f4m_142bbba90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbba90()
{
}
}   // namespace f4m_142bbba90

// @f4 0x142bbbaa0
namespace f4m_142bbbaa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbaa0()
{
}
}   // namespace f4m_142bbbaa0

// @f4 0x142bbbab0
namespace f4m_142bbbab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbab0()
{
}
}   // namespace f4m_142bbbab0

// @f4 0x142bbbac0
namespace f4m_142bbbac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbac0()
{
}
}   // namespace f4m_142bbbac0

// @f4 0x142bbbad0
namespace f4m_142bbbad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b0;
void FUN_141b41e60(void *object);

void FUN_142bbbad0() { FUN_141b41e60(&DAT_145a030b0); }
}   // namespace f4m_142bbbad0

// @f4 0x142bbbae0
namespace f4m_142bbbae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbbae0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbbae0

// @f4 0x142bbbaf0
namespace f4m_142bbbaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031e8;
void FUN_141b41e60(void *object);

void FUN_142bbbaf0() { FUN_141b41e60(&DAT_145a031e8); }
}   // namespace f4m_142bbbaf0

// @f4 0x142bbbb00
namespace f4m_142bbbb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f0;
void FUN_141b41e60(void *object);

void FUN_142bbbb00() { FUN_141b41e60(&DAT_145a031f0); }
}   // namespace f4m_142bbbb00

// @f4 0x142bbbb10
namespace f4m_142bbbb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142bbbb10() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142bbbb10

// @f4 0x142bbbb20
namespace f4m_142bbbb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b8;
void FUN_141b41e60(void *object);

void FUN_142bbbb20() { FUN_141b41e60(&DAT_145a030b8); }
}   // namespace f4m_142bbbb20

// @f4 0x142bbbb30
namespace f4m_142bbbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbbb30() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbbb30

// @f4 0x142bbbb40
namespace f4m_142bbbb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a031f8;
void FUN_141b41e60(void *object);

void FUN_142bbbb40() { FUN_141b41e60(&DAT_145a031f8); }
}   // namespace f4m_142bbbb40

// @f4 0x142bbbb50
namespace f4m_142bbbb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbbb50() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbbb50

// @f4 0x142bbbb60
namespace f4m_142bbbb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbbb60() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbbb60

// @f4 0x142bbbb70
namespace f4m_142bbbb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbbb70() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbbb70

// @f4 0x142bbbb80
namespace f4m_142bbbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbbb80() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbbb80

// @f4 0x142bbbb90
namespace f4m_142bbbb90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbbb90() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbbb90

// @f4 0x142bbbba0
namespace f4m_142bbbba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbbba0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbbba0

// @f4 0x142bbbbb0
namespace f4m_142bbbbb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbbbb0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbbbb0

// @f4 0x142bbbbc0
namespace f4m_142bbbbc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbbbc0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbbbc0

// @f4 0x142bbbbd0
namespace f4m_142bbbbd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbbbd0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbbbd0

// @f4 0x142bbbbe0
namespace f4m_142bbbbe0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a058a0;

void FUN_142bbbbe0()
{
    DAT_145a058a0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbbbe0

// @f4 0x142bbbbf0
namespace f4m_142bbbbf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a058b0;

void FUN_142bbbbf0()
{
    DAT_145a058b0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbbbf0

// @f4 0x142bbbc00
namespace f4m_142bbbc00 {
struct ReferenceObject
{
    virtual ~ReferenceObject();
    virtual void DeleteThis();

    long referenceState;

    void Release()
    {
        const long remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct ReferenceSlot
{
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

const int referenceSlotCount = 0x200000;
extern ReferenceSlot DAT_1438cd038[referenceSlotCount];

void FUN_142bbbc00()
{
    int index = referenceSlotCount - 1;
    ReferenceSlot* slot = DAT_1438cd038 + referenceSlotCount;
    do
    {
        ReferenceObject* object = (--slot)->object;
        if (object)
            object->Release();
    } while (--index >= 0);
}
}   // namespace f4m_142bbbc00

// @f4 0x142bbbc60
namespace f4m_142bbbc60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbc60()
{
}
}   // namespace f4m_142bbbc60

// @f4 0x142bbbc70
namespace f4m_142bbbc70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbc70()
{
}
}   // namespace f4m_142bbbc70

// @f4 0x142bbbc80
namespace f4m_142bbbc80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbc80()
{
}
}   // namespace f4m_142bbbc80

// @f4 0x142bbbc90
namespace f4m_142bbbc90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbc90()
{
}
}   // namespace f4m_142bbbc90

// @f4 0x142bbbca0
namespace f4m_142bbbca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbbca0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbbca0

// @f4 0x142bbbcb0
namespace f4m_142bbbcb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bbbcb0() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bbbcb0

// @f4 0x142bbbcc0
namespace f4m_142bbbcc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbbcc0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbbcc0

// @f4 0x142bbbcd0
namespace f4m_142bbbcd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbbcd0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbbcd0

// @f4 0x142bbbce0
namespace f4m_142bbbce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bbbce0() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bbbce0

// @f4 0x142bbbcf0
namespace f4m_142bbbcf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbbcf0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbbcf0

// @f4 0x142bbbd00
namespace f4m_142bbbd00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbbd00() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbbd00

// @f4 0x142bbbd10
namespace f4m_142bbbd10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbbd10() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbbd10

// @f4 0x142bbbd20
namespace f4m_142bbbd20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbbd20() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbbd20

// @f4 0x142bbbd30
namespace f4m_142bbbd30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbbd30() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbbd30

// @f4 0x142bbbd40
namespace f4m_142bbbd40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbbd40() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbbd40

// @f4 0x142bbbd50
namespace f4m_142bbbd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbbd50() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbbd50

// @f4 0x142bbbd60
namespace f4m_142bbbd60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbbd60() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbbd60

// @f4 0x142bbbd70
namespace f4m_142bbbd70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbbd70() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbbd70

// @f4 0x142bbbd80
namespace f4m_142bbbd80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05910;

void FUN_142bbbd80()
{
    DAT_145a05910 = &DAT_142c49d38;
}
}   // namespace f4m_142bbbd80

// @f4 0x142bbbd90
namespace f4m_142bbbd90 {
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
void FUN_142bbbd90()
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
}   // namespace f4m_142bbbd90

// @f4 0x142bbbdf0
namespace f4m_142bbbdf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbdf0()
{
}
}   // namespace f4m_142bbbdf0

// @f4 0x142bbbe00
namespace f4m_142bbbe00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbe00()
{
}
}   // namespace f4m_142bbbe00

// @f4 0x142bbbe10
namespace f4m_142bbbe10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbe10()
{
}
}   // namespace f4m_142bbbe10

// @f4 0x142bbbe20
namespace f4m_142bbbe20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbe20()
{
}
}   // namespace f4m_142bbbe20

// @f4 0x142bbbe30
namespace f4m_142bbbe30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbbe30() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbbe30

// @f4 0x142bbbe40
namespace f4m_142bbbe40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbbe40() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbbe40

// @f4 0x142bbbe50
namespace f4m_142bbbe50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbbe50() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbbe50

// @f4 0x142bbbe60
namespace f4m_142bbbe60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbbe60() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbbe60

// @f4 0x142bbbe70
namespace f4m_142bbbe70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbbe70() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbbe70

// @f4 0x142bbbe80
namespace f4m_142bbbe80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbbe80() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbbe80

// @f4 0x142bbbe90
namespace f4m_142bbbe90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbbe90() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbbe90

// @f4 0x142bbbea0
namespace f4m_142bbbea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbbea0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbbea0

// @f4 0x142bbbeb0
namespace f4m_142bbbeb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbbeb0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbbeb0

// @f4 0x142bbbec0
namespace f4m_142bbbec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbbec0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbbec0

// @f4 0x142bbbed0
namespace f4m_142bbbed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbbed0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbbed0

// @f4 0x142bbbee0
namespace f4m_142bbbee0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bbbee0

// @f4 0x142bbbf40
namespace f4m_142bbbf40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbf40()
{
}
}   // namespace f4m_142bbbf40

// @f4 0x142bbbf50
namespace f4m_142bbbf50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbf50()
{
}
}   // namespace f4m_142bbbf50

// @f4 0x142bbbf60
namespace f4m_142bbbf60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbf60()
{
}
}   // namespace f4m_142bbbf60

// @f4 0x142bbbf70
namespace f4m_142bbbf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbbf70()
{
}
}   // namespace f4m_142bbbf70

// @f4 0x142bbbf80
namespace f4m_142bbbf80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbbf80() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbbf80

// @f4 0x142bbbf90
namespace f4m_142bbbf90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03200;
void FUN_141b41e60(void *object);

void FUN_142bbbf90() { FUN_141b41e60(&DAT_145a03200); }
}   // namespace f4m_142bbbf90

// @f4 0x142bbbfa0
namespace f4m_142bbbfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbbfa0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbbfa0

// @f4 0x142bbbfb0
namespace f4m_142bbbfb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbbfb0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbbfb0

// @f4 0x142bbbfc0
namespace f4m_142bbbfc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbbfc0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbbfc0

// @f4 0x142bbbfd0
namespace f4m_142bbbfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbbfd0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbbfd0

// @f4 0x142bbbfe0
namespace f4m_142bbbfe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbbfe0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbbfe0

// @f4 0x142bbbff0
namespace f4m_142bbbff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbbff0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbbff0
