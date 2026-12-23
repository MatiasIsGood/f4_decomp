// src/f4staging/f4blk_142bb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bbc000
namespace f4m_142bbc000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc000() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc000

// @f4 0x142bbc010
namespace f4m_142bbc010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc010() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc010

// @f4 0x142bbc020
namespace f4m_142bbc020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc020() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc020

// @f4 0x142bbc030
namespace f4m_142bbc030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc030() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc030

// @f4 0x142bbc040
namespace f4m_142bbc040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03208;
void FUN_141b41e60(void *object);

void FUN_142bbc040() { FUN_141b41e60(&DAT_145a03208); }
}   // namespace f4m_142bbc040

// @f4 0x142bbc050
namespace f4m_142bbc050 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a059c0;

void FUN_142bbc050()
{
    DAT_145a059c0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbc050

// @f4 0x142bbc060
namespace f4m_142bbc060 {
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
void DestroyNiPtrArray_142bbc060() {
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
}   // namespace f4m_142bbc060

// @f4 0x142bbc0c0
namespace f4m_142bbc0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc0c0()
{
}
}   // namespace f4m_142bbc0c0

// @f4 0x142bbc0d0
namespace f4m_142bbc0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc0d0()
{
}
}   // namespace f4m_142bbc0d0

// @f4 0x142bbc0e0
namespace f4m_142bbc0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc0e0()
{
}
}   // namespace f4m_142bbc0e0

// @f4 0x142bbc0f0
namespace f4m_142bbc0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc0f0()
{
}
}   // namespace f4m_142bbc0f0

// @f4 0x142bbc100
namespace f4m_142bbc100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbc100() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbc100

// @f4 0x142bbc110
namespace f4m_142bbc110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bbc110() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bbc110

// @f4 0x142bbc120
namespace f4m_142bbc120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03210;
void FUN_141b41e60(void *object);

void FUN_142bbc120() { FUN_141b41e60(&DAT_145a03210); }
}   // namespace f4m_142bbc120

// @f4 0x142bbc130
namespace f4m_142bbc130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbc130() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbc130

// @f4 0x142bbc140
namespace f4m_142bbc140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bbc140() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bbc140

// @f4 0x142bbc150
namespace f4m_142bbc150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbc150() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbc150

// @f4 0x142bbc160
namespace f4m_142bbc160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbc160() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbc160

// @f4 0x142bbc170
namespace f4m_142bbc170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbc170() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbc170

// @f4 0x142bbc180
namespace f4m_142bbc180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbc180() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbc180

// @f4 0x142bbc190
namespace f4m_142bbc190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbc190() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbc190

// @f4 0x142bbc1a0
namespace f4m_142bbc1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc1a0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc1a0

// @f4 0x142bbc1b0
namespace f4m_142bbc1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc1b0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc1b0

// @f4 0x142bbc1c0
namespace f4m_142bbc1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc1c0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc1c0

// @f4 0x142bbc1d0
namespace f4m_142bbc1d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc1d0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc1d0

// @f4 0x142bbc1e0
namespace f4m_142bbc1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03218;
void FUN_141b41e60(void *object);

void FUN_142bbc1e0() { FUN_141b41e60(&DAT_145a03218); }
}   // namespace f4m_142bbc1e0

// @f4 0x142bbc1f0
namespace f4m_142bbc1f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143741c80;
void FUN_140173ae0(void *object);

void FUN_142bbc1f0() { FUN_140173ae0(&DAT_143741c80); }
}   // namespace f4m_142bbc1f0

// @f4 0x142bbc200
namespace f4m_142bbc200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05a20;

void FUN_142bbc200()
{
    DAT_145a05a20 = &DAT_142c49d38;
}
}   // namespace f4m_142bbc200

// @f4 0x142bbc210
namespace f4m_142bbc210 {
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
void DestroyNiPtrArray_142bbc210() {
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
}   // namespace f4m_142bbc210

// @f4 0x142bbc270
namespace f4m_142bbc270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc270()
{
}
}   // namespace f4m_142bbc270

// @f4 0x142bbc280
namespace f4m_142bbc280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc280()
{
}
}   // namespace f4m_142bbc280

// @f4 0x142bbc290
namespace f4m_142bbc290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc290()
{
}
}   // namespace f4m_142bbc290

// @f4 0x142bbc2a0
namespace f4m_142bbc2a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc2a0()
{
}
}   // namespace f4m_142bbc2a0

// @f4 0x142bbc2b0
namespace f4m_142bbc2b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbc2b0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbc2b0

// @f4 0x142bbc2c0
namespace f4m_142bbc2c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bbc2c0() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bbc2c0

// @f4 0x142bbc2d0
namespace f4m_142bbc2d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03220;
void FUN_141b41e60(void *object);

void FUN_142bbc2d0() { FUN_141b41e60(&DAT_145a03220); }
}   // namespace f4m_142bbc2d0

// @f4 0x142bbc2e0
namespace f4m_142bbc2e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbc2e0() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbc2e0

// @f4 0x142bbc2f0
namespace f4m_142bbc2f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bbc2f0() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bbc2f0

// @f4 0x142bbc300
namespace f4m_142bbc300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbc300() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbc300

// @f4 0x142bbc310
namespace f4m_142bbc310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbc310() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbc310

// @f4 0x142bbc320
namespace f4m_142bbc320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbc320() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbc320

// @f4 0x142bbc330
namespace f4m_142bbc330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbc330() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbc330

// @f4 0x142bbc340
namespace f4m_142bbc340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbc340() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbc340

// @f4 0x142bbc350
namespace f4m_142bbc350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc350() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc350

// @f4 0x142bbc360
namespace f4m_142bbc360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc360() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc360

// @f4 0x142bbc370
namespace f4m_142bbc370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc370() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc370

// @f4 0x142bbc380
namespace f4m_142bbc380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc380() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc380

// @f4 0x142bbc390
namespace f4m_142bbc390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03228;
void FUN_141b41e60(void *object);

void FUN_142bbc390() { FUN_141b41e60(&DAT_145a03228); }
}   // namespace f4m_142bbc390

// @f4 0x142bbc3a0
namespace f4m_142bbc3a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05a80;

void FUN_142bbc3a0()
{
    DAT_145a05a80 = &DAT_142c49d38;
}
}   // namespace f4m_142bbc3a0

// @f4 0x142bbc3b0
namespace f4m_142bbc3b0 {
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
void DestroyNiPtrArray_142bbc3b0() {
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
}   // namespace f4m_142bbc3b0

// @f4 0x142bbc410
namespace f4m_142bbc410 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc410()
{
}
}   // namespace f4m_142bbc410

// @f4 0x142bbc420
namespace f4m_142bbc420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc420()
{
}
}   // namespace f4m_142bbc420

// @f4 0x142bbc430
namespace f4m_142bbc430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc430()
{
}
}   // namespace f4m_142bbc430

// @f4 0x142bbc440
namespace f4m_142bbc440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc440()
{
}
}   // namespace f4m_142bbc440

// @f4 0x142bbc450
namespace f4m_142bbc450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbc450() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbc450

// @f4 0x142bbc460
namespace f4m_142bbc460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03230;
void FUN_141b41e60(void *object);

void FUN_142bbc460() { FUN_141b41e60(&DAT_145a03230); }
}   // namespace f4m_142bbc460

// @f4 0x142bbc470
namespace f4m_142bbc470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbc470() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbc470

// @f4 0x142bbc480
namespace f4m_142bbc480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbc480() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbc480

// @f4 0x142bbc490
namespace f4m_142bbc490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbc490() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbc490

// @f4 0x142bbc4a0
namespace f4m_142bbc4a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbc4a0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbc4a0

// @f4 0x142bbc4b0
namespace f4m_142bbc4b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbc4b0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbc4b0

// @f4 0x142bbc4c0
namespace f4m_142bbc4c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbc4c0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbc4c0

// @f4 0x142bbc4d0
namespace f4m_142bbc4d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc4d0() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc4d0

// @f4 0x142bbc4e0
namespace f4m_142bbc4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc4e0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc4e0

// @f4 0x142bbc4f0
namespace f4m_142bbc4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc4f0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc4f0

// @f4 0x142bbc500
namespace f4m_142bbc500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc500() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc500

// @f4 0x142bbc510
namespace f4m_142bbc510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03238;
void FUN_141b41e60(void *object);

void FUN_142bbc510() { FUN_141b41e60(&DAT_145a03238); }
}   // namespace f4m_142bbc510

// @f4 0x142bbc520
namespace f4m_142bbc520 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05ae0;

void FUN_142bbc520()
{
    DAT_145a05ae0 = &DAT_142c49d38;
}
}   // namespace f4m_142bbc520

// @f4 0x142bbc530
namespace f4m_142bbc530 {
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
void FUN_142bbc530()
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
}   // namespace f4m_142bbc530

// @f4 0x142bbc590
namespace f4m_142bbc590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc590()
{
}
}   // namespace f4m_142bbc590

// @f4 0x142bbc5a0
namespace f4m_142bbc5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc5a0()
{
}
}   // namespace f4m_142bbc5a0

// @f4 0x142bbc5b0
namespace f4m_142bbc5b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc5b0()
{
}
}   // namespace f4m_142bbc5b0

// @f4 0x142bbc5c0
namespace f4m_142bbc5c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc5c0()
{
}
}   // namespace f4m_142bbc5c0

// @f4 0x142bbc5d0
namespace f4m_142bbc5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbc5d0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbc5d0

// @f4 0x142bbc5e0
namespace f4m_142bbc5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba0;
void FUN_141b41e60(void *object);

void FUN_142bbc5e0() { FUN_141b41e60(&DAT_1458ceba0); }
}   // namespace f4m_142bbc5e0

// @f4 0x142bbc5f0
namespace f4m_142bbc5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03240;
void FUN_141b41e60(void *object);

void FUN_142bbc5f0() { FUN_141b41e60(&DAT_145a03240); }
}   // namespace f4m_142bbc5f0

// @f4 0x142bbc600
namespace f4m_142bbc600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbc600() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbc600

// @f4 0x142bbc610
namespace f4m_142bbc610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbc610() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbc610

// @f4 0x142bbc620
namespace f4m_142bbc620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458ceba8;
void FUN_141b41e60(void *object);

void FUN_142bbc620() { FUN_141b41e60(&DAT_1458ceba8); }
}   // namespace f4m_142bbc620

// @f4 0x142bbc630
namespace f4m_142bbc630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbc630() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbc630

// @f4 0x142bbc640
namespace f4m_142bbc640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbc640() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbc640

// @f4 0x142bbc650
namespace f4m_142bbc650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbc650() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbc650

// @f4 0x142bbc660
namespace f4m_142bbc660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbc660() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbc660

// @f4 0x142bbc670
namespace f4m_142bbc670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbc670() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbc670

// @f4 0x142bbc680
namespace f4m_142bbc680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc680() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc680

// @f4 0x142bbc690
namespace f4m_142bbc690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc690() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc690

// @f4 0x142bbc6a0
namespace f4m_142bbc6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc6a0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc6a0

// @f4 0x142bbc6b0
namespace f4m_142bbc6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc6b0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc6b0

// @f4 0x142bbc6c0
namespace f4m_142bbc6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03248;
void FUN_141b41e60(void *object);

void FUN_142bbc6c0() { FUN_141b41e60(&DAT_145a03248); }
}   // namespace f4m_142bbc6c0

// @f4 0x142bbc6d0
namespace f4m_142bbc6d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* DAT_145a05b40;

void FUN_142bbc6d0()
{
    DAT_145a05b40 = &DAT_142c49d38;
}
}   // namespace f4m_142bbc6d0

// @f4 0x142bbc720
namespace f4m_142bbc720 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry_142bbc720
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry_142bbc720 DAT_1438cd030[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void FUN_142bbc720()
{
    HandleEntry_142bbc720* entry = &DAT_1438cd030[0x200000];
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
}   // namespace f4m_142bbc720

// @f4 0x142bbc780
namespace f4m_142bbc780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc780()
{
}
}   // namespace f4m_142bbc780

// @f4 0x142bbc790
namespace f4m_142bbc790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc790()
{
}
}   // namespace f4m_142bbc790

// @f4 0x142bbc7a0
namespace f4m_142bbc7a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc7a0()
{
}
}   // namespace f4m_142bbc7a0

// @f4 0x142bbc7b0
namespace f4m_142bbc7b0 {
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
void DestroyNiPtrArray_142bbc7b0() {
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
}   // namespace f4m_142bbc7b0

// @f4 0x142bbc810
namespace f4m_142bbc810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc810()
{
}
}   // namespace f4m_142bbc810

// @f4 0x142bbc820
namespace f4m_142bbc820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc820()
{
}
}   // namespace f4m_142bbc820

// @f4 0x142bbc830
namespace f4m_142bbc830 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc830()
{
}
}   // namespace f4m_142bbc830

// @f4 0x142bbc840
namespace f4m_142bbc840 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc840()
{
}
}   // namespace f4m_142bbc840

// @f4 0x142bbc850
namespace f4m_142bbc850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc850()
{
}
}   // namespace f4m_142bbc850

// @f4 0x142bbc860
namespace f4m_142bbc860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbc860()
{
}
}   // namespace f4m_142bbc860

// @f4 0x142bbc870
namespace f4m_142bbc870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbc870() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbc870

// @f4 0x142bbc880
namespace f4m_142bbc880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03168;
void FUN_141b41e60(void *object);

void FUN_142bbc880() { FUN_141b41e60(&DAT_145a03168); }
}   // namespace f4m_142bbc880

// @f4 0x142bbc890
namespace f4m_142bbc890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbc890() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbc890

// @f4 0x142bbc8a0
namespace f4m_142bbc8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03170;
void FUN_141b41e60(void *object);

void FUN_142bbc8a0() { FUN_141b41e60(&DAT_145a03170); }
}   // namespace f4m_142bbc8a0

// @f4 0x142bbc8b0
namespace f4m_142bbc8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbc8b0() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbc8b0

// @f4 0x142bbc8c0
namespace f4m_142bbc8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbc8c0() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbc8c0

// @f4 0x142bbc8d0
namespace f4m_142bbc8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbc8d0() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbc8d0

// @f4 0x142bbc8e0
namespace f4m_142bbc8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbc8e0() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbc8e0

// @f4 0x142bbc8f0
namespace f4m_142bbc8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbc8f0() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbc8f0

// @f4 0x142bbc900
namespace f4m_142bbc900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbc900() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbc900

// @f4 0x142bbc910
namespace f4m_142bbc910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbc910() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbc910

// @f4 0x142bbc920
namespace f4m_142bbc920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbc920() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbc920

// @f4 0x142bbc930
namespace f4m_142bbc930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbc930() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbc930

// @f4 0x142bbcb00
namespace f4m_142bbcb00 {
extern unsigned char DAT_142cfbf08[];
extern void* DAT_143743040;
void FUN_140151af0(void*);
void FUN_140151c30(unsigned char);

void FUN_142bbcb00()
{
    DAT_143743040 = DAT_142cfbf08;
    FUN_140151c30(0x52);
    FUN_140151af0(&DAT_143743040);
}
}   // namespace f4m_142bbcb00

// @f4 0x142bbcb30
namespace f4m_142bbcb30 {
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
void DestroyNiPtrArray_142bbcb30() {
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
}   // namespace f4m_142bbcb30

// @f4 0x142bbcb90
namespace f4m_142bbcb90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcb90()
{
}
}   // namespace f4m_142bbcb90

// @f4 0x142bbcba0
namespace f4m_142bbcba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcba0()
{
}
}   // namespace f4m_142bbcba0

// @f4 0x142bbcbb0
namespace f4m_142bbcbb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcbb0()
{
}
}   // namespace f4m_142bbcbb0

// @f4 0x142bbcbc0
namespace f4m_142bbcbc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcbc0()
{
}
}   // namespace f4m_142bbcbc0

// @f4 0x142bbcbd0
namespace f4m_142bbcbd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcbd0()
{
}
}   // namespace f4m_142bbcbd0

// @f4 0x142bbcbe0
namespace f4m_142bbcbe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcbe0()
{
}
}   // namespace f4m_142bbcbe0

// @f4 0x142bbcbf0
namespace f4m_142bbcbf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd128;
void FUN_141b41e60(void *object);

void FUN_142bbcbf0() { FUN_141b41e60(&DAT_1458cd128); }
}   // namespace f4m_142bbcbf0

// @f4 0x142bbcc00
namespace f4m_142bbcc00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03130;
void FUN_141b41e60(void *object);

void FUN_142bbcc00() { FUN_141b41e60(&DAT_145a03130); }
}   // namespace f4m_142bbcc00

// @f4 0x142bbcc10
namespace f4m_142bbcc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03138;
void FUN_141b41e60(void *object);

void FUN_142bbcc10() { FUN_141b41e60(&DAT_145a03138); }
}   // namespace f4m_142bbcc10

// @f4 0x142bbcc20
namespace f4m_142bbcc20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd120;
void FUN_141b41e60(void *object);

void FUN_142bbcc20() { FUN_141b41e60(&DAT_1458cd120); }
}   // namespace f4m_142bbcc20

// @f4 0x142bbcc30
namespace f4m_142bbcc30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a03140;
void FUN_141b41e60(void *object);

void FUN_142bbcc30() { FUN_141b41e60(&DAT_145a03140); }
}   // namespace f4m_142bbcc30

// @f4 0x142bbcc40
namespace f4m_142bbcc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd130;
void FUN_141b41e60(void *object);

void FUN_142bbcc40() { FUN_141b41e60(&DAT_1458cd130); }
}   // namespace f4m_142bbcc40

// @f4 0x142bbcc50
namespace f4m_142bbcc50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd168;
void FUN_141b41e60(void *object);

void FUN_142bbcc50() { FUN_141b41e60(&DAT_1458cd168); }
}   // namespace f4m_142bbcc50

// @f4 0x142bbcc60
namespace f4m_142bbcc60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd170;
void FUN_141b41e60(void *object);

void FUN_142bbcc60() { FUN_141b41e60(&DAT_1458cd170); }
}   // namespace f4m_142bbcc60

// @f4 0x142bbcc70
namespace f4m_142bbcc70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd138;
void FUN_141b41e60(void *object);

void FUN_142bbcc70() { FUN_141b41e60(&DAT_1458cd138); }
}   // namespace f4m_142bbcc70

// @f4 0x142bbcc80
namespace f4m_142bbcc80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd140;
void FUN_141b41e60(void *object);

void FUN_142bbcc80() { FUN_141b41e60(&DAT_1458cd140); }
}   // namespace f4m_142bbcc80

// @f4 0x142bbcc90
namespace f4m_142bbcc90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd158;
void FUN_141b41e60(void *object);

void FUN_142bbcc90() { FUN_141b41e60(&DAT_1458cd158); }
}   // namespace f4m_142bbcc90

// @f4 0x142bbcca0
namespace f4m_142bbcca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd160;
void FUN_141b41e60(void *object);

void FUN_142bbcca0() { FUN_141b41e60(&DAT_1458cd160); }
}   // namespace f4m_142bbcca0

// @f4 0x142bbccb0
namespace f4m_142bbccb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd148;
void FUN_141b41e60(void *object);

void FUN_142bbccb0() { FUN_141b41e60(&DAT_1458cd148); }
}   // namespace f4m_142bbccb0

// @f4 0x142bbccc0
namespace f4m_142bbccc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd150;
void FUN_141b41e60(void *object);

void FUN_142bbccc0() { FUN_141b41e60(&DAT_1458cd150); }
}   // namespace f4m_142bbccc0

// @f4 0x142bbccd0
namespace f4m_142bbccd0 {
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
void DestroyNiPtrArray_142bbccd0() {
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
}   // namespace f4m_142bbccd0

// @f4 0x142bbcd30
namespace f4m_142bbcd30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcd30()
{
}
}   // namespace f4m_142bbcd30

// @f4 0x142bbcd40
namespace f4m_142bbcd40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcd40()
{
}
}   // namespace f4m_142bbcd40

// @f4 0x142bbcd50
namespace f4m_142bbcd50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcd50()
{
}
}   // namespace f4m_142bbcd50

// @f4 0x142bbcd60
namespace f4m_142bbcd60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcd60()
{
}
}   // namespace f4m_142bbcd60

// @f4 0x142bbcd70
namespace f4m_142bbcd70 {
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
void DestroyNiPtrArray_142bbcd70() {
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
}   // namespace f4m_142bbcd70

// @f4 0x142bbcdd0
namespace f4m_142bbcdd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcdd0()
{
}
}   // namespace f4m_142bbcdd0

// @f4 0x142bbcde0
namespace f4m_142bbcde0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcde0()
{
}
}   // namespace f4m_142bbcde0

// @f4 0x142bbcdf0
namespace f4m_142bbcdf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcdf0()
{
}
}   // namespace f4m_142bbcdf0

// @f4 0x142bbce00
namespace f4m_142bbce00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbce00()
{
}
}   // namespace f4m_142bbce00

// @f4 0x142bbce10
namespace f4m_142bbce10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbce10()
{
}
}   // namespace f4m_142bbce10

// @f4 0x142bbce20
namespace f4m_142bbce20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbce20()
{
}
}   // namespace f4m_142bbce20

// @f4 0x142bbce30
namespace f4m_142bbce30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438ccff0;
void FUN_141b41e60(void *object);

void FUN_142bbce30() { FUN_141b41e60(&DAT_1438ccff0); }
}   // namespace f4m_142bbce30

// @f4 0x142bbce40
namespace f4m_142bbce40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438cd008;
void FUN_141b41e60(void *object);

void FUN_142bbce40() { FUN_141b41e60(&DAT_1438cd008); }
}   // namespace f4m_142bbce40

// @f4 0x142bbce50
namespace f4m_142bbce50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd030;
void FUN_141b41e60(void *object);

void FUN_142bbce50() { FUN_141b41e60(&DAT_1458cd030); }
}   // namespace f4m_142bbce50

// @f4 0x142bbce60
namespace f4m_142bbce60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458cd050;
void FUN_141b41e60(void *object);

void FUN_142bbce60() { FUN_141b41e60(&DAT_1458cd050); }
}   // namespace f4m_142bbce60

// @f4 0x142bbce70
namespace f4m_142bbce70 {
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
void DestroyNiPtrArray_142bbce70() {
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
}   // namespace f4m_142bbce70

// @f4 0x142bbced0
namespace f4m_142bbced0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbced0()
{
}
}   // namespace f4m_142bbced0

// @f4 0x142bbcee0
namespace f4m_142bbcee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcee0()
{
}
}   // namespace f4m_142bbcee0

// @f4 0x142bbcef0
namespace f4m_142bbcef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcef0()
{
}
}   // namespace f4m_142bbcef0

// @f4 0x142bbcf00
namespace f4m_142bbcf00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcf00()
{
}
}   // namespace f4m_142bbcf00

// @f4 0x142bbcf10
namespace f4m_142bbcf10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcf10()
{
}
}   // namespace f4m_142bbcf10

// @f4 0x142bbcf20
namespace f4m_142bbcf20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcf20()
{
}
}   // namespace f4m_142bbcf20

// @f4 0x142bbcf30
namespace f4m_142bbcf30 {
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
void DestroyNiPtrArray_142bbcf30() {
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
}   // namespace f4m_142bbcf30

// @f4 0x142bbcf90
namespace f4m_142bbcf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcf90()
{
}
}   // namespace f4m_142bbcf90

// @f4 0x142bbcfa0
namespace f4m_142bbcfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcfa0()
{
}
}   // namespace f4m_142bbcfa0

// @f4 0x142bbcfb0
namespace f4m_142bbcfb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcfb0()
{
}
}   // namespace f4m_142bbcfb0

// @f4 0x142bbcfc0
namespace f4m_142bbcfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcfc0()
{
}
}   // namespace f4m_142bbcfc0

// @f4 0x142bbcfd0
namespace f4m_142bbcfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcfd0()
{
}
}   // namespace f4m_142bbcfd0

// @f4 0x142bbcfe0
namespace f4m_142bbcfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bbcfe0()
{
}
}   // namespace f4m_142bbcfe0

// @f4 0x142bbcff0
namespace f4m_142bbcff0 {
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
void DestroyNiPtrArray_142bbcff0() {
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
}   // namespace f4m_142bbcff0
