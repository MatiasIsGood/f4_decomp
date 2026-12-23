// src/f4staging/f4blk_142bb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142bb9000
namespace f4m_142bb9000 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032b0;

void FUN_142bb9000()
{
    DAT_145a032b0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9000

// @f4 0x142bb9010
namespace f4m_142bb9010 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0738;
extern void* DAT_145a03288;

void FUN_142bb9010()
{
    DAT_145a03288 = &DAT_142cf0738;
}
}   // namespace f4m_142bb9010

// @f4 0x142bb9020
namespace f4m_142bb9020 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a032a8;

void FUN_142bb9020()
{
    DAT_145a032a8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9020

// @f4 0x142bb9030
namespace f4m_142bb9030 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03390;

void FUN_142bb9030()
{
    DAT_145a03390 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9030

// @f4 0x142bb9040
namespace f4m_142bb9040 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a03398;

void FUN_142bb9040()
{
    DAT_145a03398 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9040

// @f4 0x142bb9050
namespace f4m_142bb9050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a033a0;

void FUN_142bb9050()
{
    DAT_145a033a0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9050

// @f4 0x142bb9060
namespace f4m_142bb9060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a033a8;

void FUN_142bb9060()
{
    DAT_145a033a8 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9060

// @f4 0x142bb9070
namespace f4m_142bb9070 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cf0968;
extern void* DAT_145a033b0;

void FUN_142bb9070()
{
    DAT_145a033b0 = &DAT_142cf0968;
}
}   // namespace f4m_142bb9070

// @f4 0x142bb9080
namespace f4m_142bb9080 {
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
void DestroyNiPtrArray_142bb9080() {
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
}   // namespace f4m_142bb9080

// @f4 0x142bb90e0
namespace f4m_142bb90e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb90e0()
{
}
}   // namespace f4m_142bb90e0

// @f4 0x142bb90f0
namespace f4m_142bb90f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb90f0()
{
}
}   // namespace f4m_142bb90f0

// @f4 0x142bb9100
namespace f4m_142bb9100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9100()
{
}
}   // namespace f4m_142bb9100

// @f4 0x142bb9110
namespace f4m_142bb9110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9110()
{
}
}   // namespace f4m_142bb9110

// @f4 0x142bb9120
namespace f4m_142bb9120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9120() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9120

// @f4 0x142bb9130
namespace f4m_142bb9130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9130() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9130

// @f4 0x142bb9140
namespace f4m_142bb9140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9140() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9140

// @f4 0x142bb9150
namespace f4m_142bb9150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9150() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9150

// @f4 0x142bb9160
namespace f4m_142bb9160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9160() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9160

// @f4 0x142bb9170
namespace f4m_142bb9170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9170() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9170

// @f4 0x142bb9180
namespace f4m_142bb9180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9180() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9180

// @f4 0x142bb9190
namespace f4m_142bb9190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9190() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9190

// @f4 0x142bb91a0
namespace f4m_142bb91a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb91a0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb91a0

// @f4 0x142bb91b0
namespace f4m_142bb91b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb91b0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb91b0

// @f4 0x142bb91c0
namespace f4m_142bb91c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb91c0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb91c0

// @f4 0x142bb91d0
namespace f4m_142bb91d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a04f80;

void FUN_142bb91d0()
{
    DAT_145a04f80 = &DAT_142c49d38;
}
}   // namespace f4m_142bb91d0

// @f4 0x142bb91e0
namespace f4m_142bb91e0 {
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
void DestroyNiPtrArray_142bb91e0() {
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
}   // namespace f4m_142bb91e0

// @f4 0x142bb9240
namespace f4m_142bb9240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9240()
{
}
}   // namespace f4m_142bb9240

// @f4 0x142bb9250
namespace f4m_142bb9250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9250()
{
}
}   // namespace f4m_142bb9250

// @f4 0x142bb9260
namespace f4m_142bb9260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9260()
{
}
}   // namespace f4m_142bb9260

// @f4 0x142bb9270
namespace f4m_142bb9270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9270()
{
}
}   // namespace f4m_142bb9270

// @f4 0x142bb9280
namespace f4m_142bb9280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030a0;
void FUN_141b41e60(void *object);

void FUN_142bb9280() { FUN_141b41e60(&DAT_145a030a0); }
}   // namespace f4m_142bb9280

// @f4 0x142bb9290
namespace f4m_142bb9290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b0;
void FUN_141b41e60(void *object);

void FUN_142bb9290() { FUN_141b41e60(&DAT_145a030b0); }
}   // namespace f4m_142bb9290

// @f4 0x142bb92a0
namespace f4m_142bb92a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb92a0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb92a0

// @f4 0x142bb92b0
namespace f4m_142bb92b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb92b0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb92b0

// @f4 0x142bb92c0
namespace f4m_142bb92c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030a8;
void FUN_141b41e60(void *object);

void FUN_142bb92c0() { FUN_141b41e60(&DAT_145a030a8); }
}   // namespace f4m_142bb92c0

// @f4 0x142bb92d0
namespace f4m_142bb92d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b8;
void FUN_141b41e60(void *object);

void FUN_142bb92d0() { FUN_141b41e60(&DAT_145a030b8); }
}   // namespace f4m_142bb92d0

// @f4 0x142bb92e0
namespace f4m_142bb92e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb92e0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb92e0

// @f4 0x142bb92f0
namespace f4m_142bb92f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb92f0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb92f0

// @f4 0x142bb9300
namespace f4m_142bb9300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9300() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9300

// @f4 0x142bb9310
namespace f4m_142bb9310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9310() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9310

// @f4 0x142bb9320
namespace f4m_142bb9320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9320() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9320

// @f4 0x142bb9330
namespace f4m_142bb9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9330() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9330

// @f4 0x142bb9340
namespace f4m_142bb9340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9340() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9340

// @f4 0x142bb9350
namespace f4m_142bb9350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9350() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9350

// @f4 0x142bb9360
namespace f4m_142bb9360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9360() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9360

// @f4 0x142bb9370
namespace f4m_142bb9370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9370() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9370

// @f4 0x142bb9380
namespace f4m_142bb9380 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a04fe0;

void FUN_142bb9380()
{
    DAT_145a04fe0 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9380

// @f4 0x142bb9390
namespace f4m_142bb9390 {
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
void DestroyNiPtrArray_142bb9390() {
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
}   // namespace f4m_142bb9390

// @f4 0x142bb93f0
namespace f4m_142bb93f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb93f0()
{
}
}   // namespace f4m_142bb93f0

// @f4 0x142bb9400
namespace f4m_142bb9400 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9400()
{
}
}   // namespace f4m_142bb9400

// @f4 0x142bb9410
namespace f4m_142bb9410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9410()
{
}
}   // namespace f4m_142bb9410

// @f4 0x142bb9420
namespace f4m_142bb9420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9420()
{
}
}   // namespace f4m_142bb9420

// @f4 0x142bb9430
namespace f4m_142bb9430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b0;
void FUN_141b41e60(void *object);

void FUN_142bb9430() { FUN_141b41e60(&DAT_145a030b0); }
}   // namespace f4m_142bb9430

// @f4 0x142bb9440
namespace f4m_142bb9440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9440() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9440

// @f4 0x142bb9450
namespace f4m_142bb9450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142bb9450() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142bb9450

// @f4 0x142bb9460
namespace f4m_142bb9460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb9460() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb9460

// @f4 0x142bb9470
namespace f4m_142bb9470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b8;
void FUN_141b41e60(void *object);

void FUN_142bb9470() { FUN_141b41e60(&DAT_145a030b8); }
}   // namespace f4m_142bb9470

// @f4 0x142bb9480
namespace f4m_142bb9480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9480() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9480

// @f4 0x142bb9490
namespace f4m_142bb9490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9490() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9490

// @f4 0x142bb94a0
namespace f4m_142bb94a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb94a0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb94a0

// @f4 0x142bb94b0
namespace f4m_142bb94b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb94b0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb94b0

// @f4 0x142bb94c0
namespace f4m_142bb94c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb94c0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb94c0

// @f4 0x142bb94d0
namespace f4m_142bb94d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb94d0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb94d0

// @f4 0x142bb94e0
namespace f4m_142bb94e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb94e0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb94e0

// @f4 0x142bb94f0
namespace f4m_142bb94f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb94f0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb94f0

// @f4 0x142bb9500
namespace f4m_142bb9500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9500() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9500

// @f4 0x142bb9510
namespace f4m_142bb9510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9510() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9510

// @f4 0x142bb9520
namespace f4m_142bb9520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05040;

void FUN_142bb9520()
{
    DAT_145a05040 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9520

// @f4 0x142bb9530
namespace f4m_142bb9530 {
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
void DestroyNiPtrArray_142bb9530() {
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
}   // namespace f4m_142bb9530

// @f4 0x142bb9590
namespace f4m_142bb9590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9590()
{
}
}   // namespace f4m_142bb9590

// @f4 0x142bb95a0
namespace f4m_142bb95a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb95a0()
{
}
}   // namespace f4m_142bb95a0

// @f4 0x142bb95b0
namespace f4m_142bb95b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb95b0()
{
}
}   // namespace f4m_142bb95b0

// @f4 0x142bb95c0
namespace f4m_142bb95c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb95c0()
{
}
}   // namespace f4m_142bb95c0

// @f4 0x142bb95d0
namespace f4m_142bb95d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c0;
void FUN_141b41e60(void *object);

void FUN_142bb95d0() { FUN_141b41e60(&DAT_145a030c0); }
}   // namespace f4m_142bb95d0

// @f4 0x142bb95e0
namespace f4m_142bb95e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb95e0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb95e0

// @f4 0x142bb95f0
namespace f4m_142bb95f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c8;
void FUN_141b41e60(void *object);

void FUN_142bb95f0() { FUN_141b41e60(&DAT_145a030c8); }
}   // namespace f4m_142bb95f0

// @f4 0x142bb9600
namespace f4m_142bb9600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9600() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9600

// @f4 0x142bb9610
namespace f4m_142bb9610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9610() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9610

// @f4 0x142bb9620
namespace f4m_142bb9620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9620() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9620

// @f4 0x142bb9630
namespace f4m_142bb9630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9630() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9630

// @f4 0x142bb9640
namespace f4m_142bb9640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9640() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9640

// @f4 0x142bb9650
namespace f4m_142bb9650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9650() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9650

// @f4 0x142bb9660
namespace f4m_142bb9660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9660() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9660

// @f4 0x142bb9670
namespace f4m_142bb9670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9670() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9670

// @f4 0x142bb9680
namespace f4m_142bb9680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9680() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9680

// @f4 0x142bb9690
namespace f4m_142bb9690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9690() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9690

// @f4 0x142bb96a0
namespace f4m_142bb96a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a050b0;

void FUN_142bb96a0()
{
    DAT_145a050b0 = &DAT_142c49858;
}
}   // namespace f4m_142bb96a0

// @f4 0x142bb96b0
namespace f4m_142bb96b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a050a0;

void FUN_142bb96b0()
{
    DAT_145a050a0 = &DAT_142c49d38;
}
}   // namespace f4m_142bb96b0

// @f4 0x142bb96c0
namespace f4m_142bb96c0 {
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
void DestroyNiPtrArray_142bb96c0() {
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
}   // namespace f4m_142bb96c0

// @f4 0x142bb9720
namespace f4m_142bb9720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9720()
{
}
}   // namespace f4m_142bb9720

// @f4 0x142bb9730
namespace f4m_142bb9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9730()
{
}
}   // namespace f4m_142bb9730

// @f4 0x142bb9740
namespace f4m_142bb9740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9740()
{
}
}   // namespace f4m_142bb9740

// @f4 0x142bb9750
namespace f4m_142bb9750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9750()
{
}
}   // namespace f4m_142bb9750

// @f4 0x142bb9760
namespace f4m_142bb9760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030d0;
void FUN_141b41e60(void *object);

void FUN_142bb9760() { FUN_141b41e60(&DAT_145a030d0); }
}   // namespace f4m_142bb9760

// @f4 0x142bb9770
namespace f4m_142bb9770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c0;
void FUN_141b41e60(void *object);

void FUN_142bb9770() { FUN_141b41e60(&DAT_145a030c0); }
}   // namespace f4m_142bb9770

// @f4 0x142bb9780
namespace f4m_142bb9780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9780() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9780

// @f4 0x142bb9790
namespace f4m_142bb9790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb9790() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb9790

// @f4 0x142bb97a0
namespace f4m_142bb97a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030d8;
void FUN_141b41e60(void *object);

void FUN_142bb97a0() { FUN_141b41e60(&DAT_145a030d8); }
}   // namespace f4m_142bb97a0

// @f4 0x142bb97b0
namespace f4m_142bb97b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030c8;
void FUN_141b41e60(void *object);

void FUN_142bb97b0() { FUN_141b41e60(&DAT_145a030c8); }
}   // namespace f4m_142bb97b0

// @f4 0x142bb97c0
namespace f4m_142bb97c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb97c0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb97c0

// @f4 0x142bb97d0
namespace f4m_142bb97d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb97d0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb97d0

// @f4 0x142bb97e0
namespace f4m_142bb97e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb97e0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb97e0

// @f4 0x142bb97f0
namespace f4m_142bb97f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb97f0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb97f0

// @f4 0x142bb9800
namespace f4m_142bb9800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9800() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9800

// @f4 0x142bb9810
namespace f4m_142bb9810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9810() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9810

// @f4 0x142bb9820
namespace f4m_142bb9820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9820() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9820

// @f4 0x142bb9830
namespace f4m_142bb9830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9830() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9830

// @f4 0x142bb9840
namespace f4m_142bb9840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9840() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9840

// @f4 0x142bb9850
namespace f4m_142bb9850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9850() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9850

// @f4 0x142bb9860
namespace f4m_142bb9860 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a05130;

void FUN_142bb9860()
{
    DAT_145a05130 = &DAT_142c49858;
}
}   // namespace f4m_142bb9860

// @f4 0x142bb9870
namespace f4m_142bb9870 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05120;

void FUN_142bb9870()
{
    DAT_145a05120 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9870

// @f4 0x142bb9880
namespace f4m_142bb9880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a05110;
void FUN_141b41e60(void *object);

void FUN_142bb9880() { FUN_141b41e60(&DAT_145a05110); }
}   // namespace f4m_142bb9880

// @f4 0x142bb9890
namespace f4m_142bb9890 {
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
void DestroyNiPtrArray_142bb9890() {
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
}   // namespace f4m_142bb9890

// @f4 0x142bb98f0
namespace f4m_142bb98f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb98f0()
{
}
}   // namespace f4m_142bb98f0

// @f4 0x142bb9900
namespace f4m_142bb9900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9900()
{
}
}   // namespace f4m_142bb9900

// @f4 0x142bb9910
namespace f4m_142bb9910 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9910()
{
}
}   // namespace f4m_142bb9910

// @f4 0x142bb9920
namespace f4m_142bb9920 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9920()
{
}
}   // namespace f4m_142bb9920

// @f4 0x142bb9930
namespace f4m_142bb9930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b0;
void FUN_141b41e60(void *object);

void FUN_142bb9930() { FUN_141b41e60(&DAT_145a030b0); }
}   // namespace f4m_142bb9930

// @f4 0x142bb9940
namespace f4m_142bb9940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9940() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9940

// @f4 0x142bb9950
namespace f4m_142bb9950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e0;
void FUN_141b41e60(void *object);

void FUN_142bb9950() { FUN_141b41e60(&DAT_145a030e0); }
}   // namespace f4m_142bb9950

// @f4 0x142bb9960
namespace f4m_142bb9960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb9960() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb9960

// @f4 0x142bb9970
namespace f4m_142bb9970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030b8;
void FUN_141b41e60(void *object);

void FUN_142bb9970() { FUN_141b41e60(&DAT_145a030b8); }
}   // namespace f4m_142bb9970

// @f4 0x142bb9980
namespace f4m_142bb9980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9980() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9980

// @f4 0x142bb9990
namespace f4m_142bb9990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030e8;
void FUN_141b41e60(void *object);

void FUN_142bb9990() { FUN_141b41e60(&DAT_145a030e8); }
}   // namespace f4m_142bb9990

// @f4 0x142bb99a0
namespace f4m_142bb99a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb99a0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb99a0

// @f4 0x142bb99b0
namespace f4m_142bb99b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb99b0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb99b0

// @f4 0x142bb99c0
namespace f4m_142bb99c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb99c0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb99c0

// @f4 0x142bb99d0
namespace f4m_142bb99d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb99d0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb99d0

// @f4 0x142bb99e0
namespace f4m_142bb99e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb99e0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb99e0

// @f4 0x142bb99f0
namespace f4m_142bb99f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb99f0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb99f0

// @f4 0x142bb9a00
namespace f4m_142bb9a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9a00() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9a00

// @f4 0x142bb9a10
namespace f4m_142bb9a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9a10() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9a10

// @f4 0x142bb9a20
namespace f4m_142bb9a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9a20() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9a20

// @f4 0x142bb9a30
namespace f4m_142bb9a30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05190;

void FUN_142bb9a30()
{
    DAT_145a05190 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9a30

// @f4 0x142bb9a40
namespace f4m_142bb9a40 {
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
void DestroyNiPtrArray_142bb9a40() {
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
}   // namespace f4m_142bb9a40

// @f4 0x142bb9aa0
namespace f4m_142bb9aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9aa0()
{
}
}   // namespace f4m_142bb9aa0

// @f4 0x142bb9ab0
namespace f4m_142bb9ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9ab0()
{
}
}   // namespace f4m_142bb9ab0

// @f4 0x142bb9ac0
namespace f4m_142bb9ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9ac0()
{
}
}   // namespace f4m_142bb9ac0

// @f4 0x142bb9ad0
namespace f4m_142bb9ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9ad0()
{
}
}   // namespace f4m_142bb9ad0

// @f4 0x142bb9ae0
namespace f4m_142bb9ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9ae0()
{
}
}   // namespace f4m_142bb9ae0

// @f4 0x142bb9af0
namespace f4m_142bb9af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9af0()
{
}
}   // namespace f4m_142bb9af0

// @f4 0x142bb9b00
namespace f4m_142bb9b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9b00() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9b00

// @f4 0x142bb9b10
namespace f4m_142bb9b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030f0;
void FUN_141b41e60(void *object);

void FUN_142bb9b10() { FUN_141b41e60(&DAT_145a030f0); }
}   // namespace f4m_142bb9b10

// @f4 0x142bb9b20
namespace f4m_142bb9b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9b20() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9b20

// @f4 0x142bb9b30
namespace f4m_142bb9b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a030f8;
void FUN_141b41e60(void *object);

void FUN_142bb9b30() { FUN_141b41e60(&DAT_145a030f8); }
}   // namespace f4m_142bb9b30

// @f4 0x142bb9b40
namespace f4m_142bb9b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9b40() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9b40

// @f4 0x142bb9b50
namespace f4m_142bb9b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9b50() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9b50

// @f4 0x142bb9b60
namespace f4m_142bb9b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9b60() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9b60

// @f4 0x142bb9b70
namespace f4m_142bb9b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9b70() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9b70

// @f4 0x142bb9b80
namespace f4m_142bb9b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9b80() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9b80

// @f4 0x142bb9b90
namespace f4m_142bb9b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9b90() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9b90

// @f4 0x142bb9ba0
namespace f4m_142bb9ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9ba0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9ba0

// @f4 0x142bb9bb0
namespace f4m_142bb9bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9bb0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9bb0

// @f4 0x142bb9bc0
namespace f4m_142bb9bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9bc0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9bc0

// @f4 0x142bb9bd0
namespace f4m_142bb9bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a051c8;
void FUN_1402d1cf0(void *object);

void FUN_142bb9bd0() { FUN_1402d1cf0(&DAT_145a051c8); }
}   // namespace f4m_142bb9bd0

// @f4 0x142bb9be0
namespace f4m_142bb9be0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05220;

void FUN_142bb9be0()
{
    DAT_145a05220 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9be0

// @f4 0x142bb9bf0
namespace f4m_142bb9bf0 {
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
void DestroyNiPtrArray_142bb9bf0() {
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
}   // namespace f4m_142bb9bf0

// @f4 0x142bb9c50
namespace f4m_142bb9c50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9c50()
{
}
}   // namespace f4m_142bb9c50

// @f4 0x142bb9c60
namespace f4m_142bb9c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9c60()
{
}
}   // namespace f4m_142bb9c60

// @f4 0x142bb9c70
namespace f4m_142bb9c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9c70()
{
}
}   // namespace f4m_142bb9c70

// @f4 0x142bb9c80
namespace f4m_142bb9c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9c80()
{
}
}   // namespace f4m_142bb9c80

// @f4 0x142bb9c90
namespace f4m_142bb9c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9c90()
{
}
}   // namespace f4m_142bb9c90

// @f4 0x142bb9ca0
namespace f4m_142bb9ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9ca0()
{
}
}   // namespace f4m_142bb9ca0

// @f4 0x142bb9cb0
namespace f4m_142bb9cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9cb0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9cb0

// @f4 0x142bb9cc0
namespace f4m_142bb9cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03100;
void FUN_141b41e60(void *object);

void FUN_142bb9cc0() { FUN_141b41e60(&DAT_145a03100); }
}   // namespace f4m_142bb9cc0

// @f4 0x142bb9cd0
namespace f4m_142bb9cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bb9cd0() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bb9cd0

// @f4 0x142bb9ce0
namespace f4m_142bb9ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9ce0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9ce0

// @f4 0x142bb9cf0
namespace f4m_142bb9cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03108;
void FUN_141b41e60(void *object);

void FUN_142bb9cf0() { FUN_141b41e60(&DAT_145a03108); }
}   // namespace f4m_142bb9cf0

// @f4 0x142bb9d00
namespace f4m_142bb9d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9d00() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9d00

// @f4 0x142bb9d10
namespace f4m_142bb9d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9d10() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9d10

// @f4 0x142bb9d20
namespace f4m_142bb9d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9d20() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9d20

// @f4 0x142bb9d30
namespace f4m_142bb9d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9d30() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9d30

// @f4 0x142bb9d40
namespace f4m_142bb9d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9d40() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9d40

// @f4 0x142bb9d50
namespace f4m_142bb9d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9d50() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9d50

// @f4 0x142bb9d60
namespace f4m_142bb9d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9d60() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9d60

// @f4 0x142bb9d70
namespace f4m_142bb9d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9d70() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9d70

// @f4 0x142bb9d80
namespace f4m_142bb9d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9d80() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9d80

// @f4 0x142bb9d90
namespace f4m_142bb9d90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_145a05290;

void FUN_142bb9d90()
{
    DAT_145a05290 = &DAT_142c49858;
}
}   // namespace f4m_142bb9d90

// @f4 0x142bb9da0
namespace f4m_142bb9da0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05280;

void FUN_142bb9da0()
{
    DAT_145a05280 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9da0

// @f4 0x142bb9db0
namespace f4m_142bb9db0 {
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
void DestroyNiPtrArray_142bb9db0() {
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
}   // namespace f4m_142bb9db0

// @f4 0x142bb9e10
namespace f4m_142bb9e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e10()
{
}
}   // namespace f4m_142bb9e10

// @f4 0x142bb9e20
namespace f4m_142bb9e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e20()
{
}
}   // namespace f4m_142bb9e20

// @f4 0x142bb9e30
namespace f4m_142bb9e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e30()
{
}
}   // namespace f4m_142bb9e30

// @f4 0x142bb9e40
namespace f4m_142bb9e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e40()
{
}
}   // namespace f4m_142bb9e40

// @f4 0x142bb9e50
namespace f4m_142bb9e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e50()
{
}
}   // namespace f4m_142bb9e50

// @f4 0x142bb9e60
namespace f4m_142bb9e60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bb9e60()
{
}
}   // namespace f4m_142bb9e60

// @f4 0x142bb9e70
namespace f4m_142bb9e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bb9e70() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bb9e70

// @f4 0x142bb9e80
namespace f4m_142bb9e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03110;
void FUN_141b41e60(void *object);

void FUN_142bb9e80() { FUN_141b41e60(&DAT_145a03110); }
}   // namespace f4m_142bb9e80

// @f4 0x142bb9e90
namespace f4m_142bb9e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bb9e90() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bb9e90

// @f4 0x142bb9ea0
namespace f4m_142bb9ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bb9ea0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bb9ea0

// @f4 0x142bb9eb0
namespace f4m_142bb9eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03118;
void FUN_141b41e60(void *object);

void FUN_142bb9eb0() { FUN_141b41e60(&DAT_145a03118); }
}   // namespace f4m_142bb9eb0

// @f4 0x142bb9ec0
namespace f4m_142bb9ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bb9ec0() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bb9ec0

// @f4 0x142bb9ed0
namespace f4m_142bb9ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bb9ed0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bb9ed0

// @f4 0x142bb9ee0
namespace f4m_142bb9ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bb9ee0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bb9ee0

// @f4 0x142bb9ef0
namespace f4m_142bb9ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bb9ef0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bb9ef0

// @f4 0x142bb9f00
namespace f4m_142bb9f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bb9f00() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bb9f00

// @f4 0x142bb9f10
namespace f4m_142bb9f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bb9f10() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bb9f10

// @f4 0x142bb9f20
namespace f4m_142bb9f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bb9f20() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bb9f20

// @f4 0x142bb9f30
namespace f4m_142bb9f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bb9f30() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bb9f30

// @f4 0x142bb9f40
namespace f4m_142bb9f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bb9f40() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bb9f40

// @f4 0x142bb9f50
namespace f4m_142bb9f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bb9f50() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bb9f50

// @f4 0x142bb9f60
namespace f4m_142bb9f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05300;

void FUN_142bb9f60()
{
    DAT_145a05300 = &DAT_142c49d38;
}
}   // namespace f4m_142bb9f60

// @f4 0x142bb9f70
namespace f4m_142bb9f70 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> DAT_145a052d0;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void FUN_142bb9f70()
{
    DAT_145a052d0.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bb9f70

// @f4 0x142bb9fa0
namespace f4m_142bb9fa0 {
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
void FUN_142bb9fa0()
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
}   // namespace f4m_142bb9fa0
