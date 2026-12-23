// src/f4staging/f4blk_142bf0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142bf7080
namespace f4m_142bf7080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca90;
void FUN_141b41e60(void *object);

void FUN_142bf7080() { FUN_141b41e60(&DAT_145adca90); }
}   // namespace f4m_142bf7080

// @f4 0x142bf7090
namespace f4m_142bf7090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca70;
void FUN_141b41e60(void *object);

void FUN_142bf7090() { FUN_141b41e60(&DAT_145adca70); }
}   // namespace f4m_142bf7090

// @f4 0x142bf70a0
namespace f4m_142bf70a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca88;
void FUN_141b41e60(void *object);

void FUN_142bf70a0() { FUN_141b41e60(&DAT_145adca88); }
}   // namespace f4m_142bf70a0

// @f4 0x142bf70b0
namespace f4m_142bf70b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca80;
void FUN_141b41e60(void *object);

void FUN_142bf70b0() { FUN_141b41e60(&DAT_145adca80); }
}   // namespace f4m_142bf70b0

// @f4 0x142bf70c0
namespace f4m_142bf70c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adca78;
void FUN_141b41e60(void *object);

void FUN_142bf70c0() { FUN_141b41e60(&DAT_145adca78); }
}   // namespace f4m_142bf70c0

// @f4 0x142bf70d0
namespace f4m_142bf70d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcaa8;
void FUN_141b41e60(void *object);

void FUN_142bf70d0() { FUN_141b41e60(&DAT_145adcaa8); }
}   // namespace f4m_142bf70d0

// @f4 0x142bf70e0
namespace f4m_142bf70e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb10;
void FUN_141b41e60(void *object);

void FUN_142bf70e0() { FUN_141b41e60(&DAT_145adcb10); }
}   // namespace f4m_142bf70e0

// @f4 0x142bf70f0
namespace f4m_142bf70f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcaf0;
void FUN_141b41e60(void *object);

void FUN_142bf70f0() { FUN_141b41e60(&DAT_145adcaf0); }
}   // namespace f4m_142bf70f0

// @f4 0x142bf7100
namespace f4m_142bf7100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb08;
void FUN_141b41e60(void *object);

void FUN_142bf7100() { FUN_141b41e60(&DAT_145adcb08); }
}   // namespace f4m_142bf7100

// @f4 0x142bf7110
namespace f4m_142bf7110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb00;
void FUN_141b41e60(void *object);

void FUN_142bf7110() { FUN_141b41e60(&DAT_145adcb00); }
}   // namespace f4m_142bf7110

// @f4 0x142bf7120
namespace f4m_142bf7120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcaf8;
void FUN_141b41e60(void *object);

void FUN_142bf7120() { FUN_141b41e60(&DAT_145adcaf8); }
}   // namespace f4m_142bf7120

// @f4 0x142bf7130
namespace f4m_142bf7130 {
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
void DestroyNiPtrArray_142bf7130() {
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
}   // namespace f4m_142bf7130

// @f4 0x142bf71c0
namespace f4m_142bf71c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb40;
void FUN_141b41e60(void *object);

void FUN_142bf71c0() { FUN_141b41e60(&DAT_145adcb40); }
}   // namespace f4m_142bf71c0

// @f4 0x142bf71d0
namespace f4m_142bf71d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb20;
void FUN_141b41e60(void *object);

void FUN_142bf71d0() { FUN_141b41e60(&DAT_145adcb20); }
}   // namespace f4m_142bf71d0

// @f4 0x142bf71e0
namespace f4m_142bf71e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb70;
void FUN_141b41e60(void *object);

void FUN_142bf71e0() { FUN_141b41e60(&DAT_145adcb70); }
}   // namespace f4m_142bf71e0

// @f4 0x142bf71f0
namespace f4m_142bf71f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb78;
void FUN_141b41e60(void *object);

void FUN_142bf71f0() { FUN_141b41e60(&DAT_145adcb78); }
}   // namespace f4m_142bf71f0

// @f4 0x142bf7200
namespace f4m_142bf7200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb80;
void FUN_141b41e60(void *object);

void FUN_142bf7200() { FUN_141b41e60(&DAT_145adcb80); }
}   // namespace f4m_142bf7200

// @f4 0x142bf7210
namespace f4m_142bf7210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb38;
void FUN_141b41e60(void *object);

void FUN_142bf7210() { FUN_141b41e60(&DAT_145adcb38); }
}   // namespace f4m_142bf7210

// @f4 0x142bf7220
namespace f4m_142bf7220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb30;
void FUN_141b41e60(void *object);

void FUN_142bf7220() { FUN_141b41e60(&DAT_145adcb30); }
}   // namespace f4m_142bf7220

// @f4 0x142bf7230
namespace f4m_142bf7230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb28;
void FUN_141b41e60(void *object);

void FUN_142bf7230() { FUN_141b41e60(&DAT_145adcb28); }
}   // namespace f4m_142bf7230

// @f4 0x142bf7240
namespace f4m_142bf7240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcb68;
void FUN_141b41e60(void *object);

void FUN_142bf7240() { FUN_141b41e60(&DAT_145adcb68); }
}   // namespace f4m_142bf7240

// @f4 0x142bf7250
namespace f4m_142bf7250 {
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
void DestroyNiPtrArray_142bf7250() {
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
}   // namespace f4m_142bf7250

// @f4 0x142bf72b0
namespace f4m_142bf72b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf72b0()
{
}
}   // namespace f4m_142bf72b0

// @f4 0x142bf72c0
namespace f4m_142bf72c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf72c0()
{
}
}   // namespace f4m_142bf72c0

// @f4 0x142bf72d0
namespace f4m_142bf72d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf72d0()
{
}
}   // namespace f4m_142bf72d0

// @f4 0x142bf72e0
namespace f4m_142bf72e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc08;
void FUN_141b41e60(void *object);

void FUN_142bf72e0() { FUN_141b41e60(&DAT_145adcc08); }
}   // namespace f4m_142bf72e0

// @f4 0x142bf72f0
namespace f4m_142bf72f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc10;
void FUN_141b41e60(void *object);

void FUN_142bf72f0() { FUN_141b41e60(&DAT_145adcc10); }
}   // namespace f4m_142bf72f0

// @f4 0x142bf7300
namespace f4m_142bf7300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc18;
void FUN_141b41e60(void *object);

void FUN_142bf7300() { FUN_141b41e60(&DAT_145adcc18); }
}   // namespace f4m_142bf7300

// @f4 0x142bf7310
namespace f4m_142bf7310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc20;
void FUN_141b41e60(void *object);

void FUN_142bf7310() { FUN_141b41e60(&DAT_145adcc20); }
}   // namespace f4m_142bf7310

// @f4 0x142bf7320
namespace f4m_142bf7320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc28;
void FUN_141b41e60(void *object);

void FUN_142bf7320() { FUN_141b41e60(&DAT_145adcc28); }
}   // namespace f4m_142bf7320

// @f4 0x142bf7330
namespace f4m_142bf7330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc30;
void FUN_141b41e60(void *object);

void FUN_142bf7330() { FUN_141b41e60(&DAT_145adcc30); }
}   // namespace f4m_142bf7330

// @f4 0x142bf7340
namespace f4m_142bf7340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc38;
void FUN_141b41e60(void *object);

void FUN_142bf7340() { FUN_141b41e60(&DAT_145adcc38); }
}   // namespace f4m_142bf7340

// @f4 0x142bf7350
namespace f4m_142bf7350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc40;
void FUN_141b41e60(void *object);

void FUN_142bf7350() { FUN_141b41e60(&DAT_145adcc40); }
}   // namespace f4m_142bf7350

// @f4 0x142bf7360
namespace f4m_142bf7360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc48;
void FUN_141b41e60(void *object);

void FUN_142bf7360() { FUN_141b41e60(&DAT_145adcc48); }
}   // namespace f4m_142bf7360

// @f4 0x142bf7370
namespace f4m_142bf7370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc50;
void FUN_141b41e60(void *object);

void FUN_142bf7370() { FUN_141b41e60(&DAT_145adcc50); }
}   // namespace f4m_142bf7370

// @f4 0x142bf7380
namespace f4m_142bf7380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcbe0;
void FUN_141b41e60(void *object);

void FUN_142bf7380() { FUN_141b41e60(&DAT_145adcbe0); }
}   // namespace f4m_142bf7380

// @f4 0x142bf7390
namespace f4m_142bf7390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcbc0;
void FUN_141b41e60(void *object);

void FUN_142bf7390() { FUN_141b41e60(&DAT_145adcbc0); }
}   // namespace f4m_142bf7390

// @f4 0x142bf73a0
namespace f4m_142bf73a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcbd8;
void FUN_141b41e60(void *object);

void FUN_142bf73a0() { FUN_141b41e60(&DAT_145adcbd8); }
}   // namespace f4m_142bf73a0

// @f4 0x142bf73b0
namespace f4m_142bf73b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcbd0;
void FUN_141b41e60(void *object);

void FUN_142bf73b0() { FUN_141b41e60(&DAT_145adcbd0); }
}   // namespace f4m_142bf73b0

// @f4 0x142bf73c0
namespace f4m_142bf73c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcbc8;
void FUN_141b41e60(void *object);

void FUN_142bf73c0() { FUN_141b41e60(&DAT_145adcbc8); }
}   // namespace f4m_142bf73c0

// @f4 0x142bf73d0
namespace f4m_142bf73d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcca8;
void FUN_141b41e60(void *object);

void FUN_142bf73d0() { FUN_141b41e60(&DAT_145adcca8); }
}   // namespace f4m_142bf73d0

// @f4 0x142bf73e0
namespace f4m_142bf73e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc88;
void FUN_141b41e60(void *object);

void FUN_142bf73e0() { FUN_141b41e60(&DAT_145adcc88); }
}   // namespace f4m_142bf73e0

// @f4 0x142bf73f0
namespace f4m_142bf73f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcca0;
void FUN_141b41e60(void *object);

void FUN_142bf73f0() { FUN_141b41e60(&DAT_145adcca0); }
}   // namespace f4m_142bf73f0

// @f4 0x142bf7400
namespace f4m_142bf7400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc98;
void FUN_141b41e60(void *object);

void FUN_142bf7400() { FUN_141b41e60(&DAT_145adcc98); }
}   // namespace f4m_142bf7400

// @f4 0x142bf7410
namespace f4m_142bf7410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcc90;
void FUN_141b41e60(void *object);

void FUN_142bf7410() { FUN_141b41e60(&DAT_145adcc90); }
}   // namespace f4m_142bf7410

// @f4 0x142bf7420
namespace f4m_142bf7420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adccb0;
void FUN_141b41e60(void *object);

void FUN_142bf7420() { FUN_141b41e60(&DAT_145adccb0); }
}   // namespace f4m_142bf7420

// @f4 0x142bf7470
namespace f4m_142bf7470 {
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
void FUN_142bf7470()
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
}   // namespace f4m_142bf7470

// @f4 0x142bf7500
namespace f4m_142bf7500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd00;
void FUN_141b41e60(void *object);

void FUN_142bf7500() { FUN_141b41e60(&DAT_145adcd00); }
}   // namespace f4m_142bf7500

// @f4 0x142bf7510
namespace f4m_142bf7510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcce0;
void FUN_141b41e60(void *object);

void FUN_142bf7510() { FUN_141b41e60(&DAT_145adcce0); }
}   // namespace f4m_142bf7510

// @f4 0x142bf7520
namespace f4m_142bf7520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adccf8;
void FUN_141b41e60(void *object);

void FUN_142bf7520() { FUN_141b41e60(&DAT_145adccf8); }
}   // namespace f4m_142bf7520

// @f4 0x142bf7530
namespace f4m_142bf7530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adccf0;
void FUN_141b41e60(void *object);

void FUN_142bf7530() { FUN_141b41e60(&DAT_145adccf0); }
}   // namespace f4m_142bf7530

// @f4 0x142bf7540
namespace f4m_142bf7540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcce8;
void FUN_141b41e60(void *object);

void FUN_142bf7540() { FUN_141b41e60(&DAT_145adcce8); }
}   // namespace f4m_142bf7540

// @f4 0x142bf7550
namespace f4m_142bf7550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7550()
{
}
}   // namespace f4m_142bf7550

// @f4 0x142bf7560
namespace f4m_142bf7560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7560()
{
}
}   // namespace f4m_142bf7560

// @f4 0x142bf7570
namespace f4m_142bf7570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd50;
void FUN_141b41e60(void *object);

void FUN_142bf7570() { FUN_141b41e60(&DAT_145adcd50); }
}   // namespace f4m_142bf7570

// @f4 0x142bf7580
namespace f4m_142bf7580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd30;
void FUN_141b41e60(void *object);

void FUN_142bf7580() { FUN_141b41e60(&DAT_145adcd30); }
}   // namespace f4m_142bf7580

// @f4 0x142bf7590
namespace f4m_142bf7590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd70;
void FUN_141b41e60(void *object);

void FUN_142bf7590() { FUN_141b41e60(&DAT_145adcd70); }
}   // namespace f4m_142bf7590

// @f4 0x142bf75a0
namespace f4m_142bf75a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd78;
void FUN_141b41e60(void *object);

void FUN_142bf75a0() { FUN_141b41e60(&DAT_145adcd78); }
}   // namespace f4m_142bf75a0

// @f4 0x142bf75b0
namespace f4m_142bf75b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd80;
void FUN_141b41e60(void *object);

void FUN_142bf75b0() { FUN_141b41e60(&DAT_145adcd80); }
}   // namespace f4m_142bf75b0

// @f4 0x142bf75c0
namespace f4m_142bf75c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd88;
void FUN_141b41e60(void *object);

void FUN_142bf75c0() { FUN_141b41e60(&DAT_145adcd88); }
}   // namespace f4m_142bf75c0

// @f4 0x142bf75d0
namespace f4m_142bf75d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd90;
void FUN_141b41e60(void *object);

void FUN_142bf75d0() { FUN_141b41e60(&DAT_145adcd90); }
}   // namespace f4m_142bf75d0

// @f4 0x142bf75e0
namespace f4m_142bf75e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcda0;
void FUN_141b41e60(void *object);

void FUN_142bf75e0() { FUN_141b41e60(&DAT_145adcda0); }
}   // namespace f4m_142bf75e0

// @f4 0x142bf75f0
namespace f4m_142bf75f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd98;
void FUN_141b41e60(void *object);

void FUN_142bf75f0() { FUN_141b41e60(&DAT_145adcd98); }
}   // namespace f4m_142bf75f0

// @f4 0x142bf7600
namespace f4m_142bf7600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcda8;
void FUN_141b41e60(void *object);

void FUN_142bf7600() { FUN_141b41e60(&DAT_145adcda8); }
}   // namespace f4m_142bf7600

// @f4 0x142bf7610
namespace f4m_142bf7610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcdb0;
void FUN_141b41e60(void *object);

void FUN_142bf7610() { FUN_141b41e60(&DAT_145adcdb0); }
}   // namespace f4m_142bf7610

// @f4 0x142bf7620
namespace f4m_142bf7620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd48;
void FUN_141b41e60(void *object);

void FUN_142bf7620() { FUN_141b41e60(&DAT_145adcd48); }
}   // namespace f4m_142bf7620

// @f4 0x142bf7630
namespace f4m_142bf7630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd40;
void FUN_141b41e60(void *object);

void FUN_142bf7630() { FUN_141b41e60(&DAT_145adcd40); }
}   // namespace f4m_142bf7630

// @f4 0x142bf7640
namespace f4m_142bf7640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd38;
void FUN_141b41e60(void *object);

void FUN_142bf7640() { FUN_141b41e60(&DAT_145adcd38); }
}   // namespace f4m_142bf7640

// @f4 0x142bf7650
namespace f4m_142bf7650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adcd68;
void FUN_141b41e60(void *object);

void FUN_142bf7650() { FUN_141b41e60(&DAT_145adcd68); }
}   // namespace f4m_142bf7650

// @f4 0x142bf7660
namespace f4m_142bf7660 {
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
void FUN_142bf7660()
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
}   // namespace f4m_142bf7660

// @f4 0x142bf76c0
namespace f4m_142bf76c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf76c0()
{
}
}   // namespace f4m_142bf76c0

// @f4 0x142bf76d0
namespace f4m_142bf76d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf76d0()
{
}
}   // namespace f4m_142bf76d0

// @f4 0x142bf76e0
namespace f4m_142bf76e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf76e0()
{
}
}   // namespace f4m_142bf76e0

// @f4 0x142bf76f0
namespace f4m_142bf76f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adce10;
void FUN_141b41e60(void *object);

void FUN_142bf76f0() { FUN_141b41e60(&DAT_145adce10); }
}   // namespace f4m_142bf76f0

// @f4 0x142bf7700
namespace f4m_142bf7700 {
void FUN_141b41e60(void* object);
extern char DAT_145adcdf0;

void FUN_142bf7700()
{
    FUN_141b41e60(&DAT_145adcdf0);
}
}   // namespace f4m_142bf7700

// @f4 0x142bf7710
namespace f4m_142bf7710 {
class BSFixedString;
extern BSFixedString DAT_145adce40;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7710 destroys the static string. The paired initializer constructs the "OnGainLOS" fixed string.
void DestroyOnGainLOSString()
{
    FUN_141b41e60(&DAT_145adce40);
}
}   // namespace f4m_142bf7710

// @f4 0x142bf7720
namespace f4m_142bf7720 {
class BSFixedString;
extern BSFixedString DAT_145adce48;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7720 destroys the static string. The paired initializer constructs the "OnLostLOS" fixed string.
void DestroyOnLostLOSString()
{
    FUN_141b41e60(&DAT_145adce48);
}
}   // namespace f4m_142bf7720

// @f4 0x142bf7730
namespace f4m_142bf7730 {
class BSFixedString;
extern BSFixedString DAT_145adce08;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7730.
void FUN_142bf7730()
{
    FUN_141b41e60(&DAT_145adce08);
}
}   // namespace f4m_142bf7730

// @f4 0x142bf7740
namespace f4m_142bf7740 {
class BSFixedString;
extern BSFixedString DAT_145adce00;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7740.
void FUN_142bf7740()
{
    FUN_141b41e60(&DAT_145adce00);
}
}   // namespace f4m_142bf7740

// @f4 0x142bf7750
namespace f4m_142bf7750 {
void FUN_141b41e60(void* object);
extern char DAT_145adcdf8;

void FUN_142bf7750()
{
    FUN_141b41e60(&DAT_145adcdf8);
}
}   // namespace f4m_142bf7750

// @f4 0x142bf7760
namespace f4m_142bf7760 {
class BSFixedString;
extern BSFixedString DAT_145adce38;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by FUN_142bf7760.
void FUN_142bf7760()
{
    FUN_141b41e60(&DAT_145adce38);
}
}   // namespace f4m_142bf7760

// @f4 0x142bf7770
namespace f4m_142bf7770 {
// Does nothing (an empty override or callback).
void FUN_142bf7770()
{
}
}   // namespace f4m_142bf7770

// @f4 0x142bf7780
namespace f4m_142bf7780 {
// Does nothing (an empty override or callback).
void FUN_142bf7780()
{
}
}   // namespace f4m_142bf7780

// @f4 0x142bf7790
namespace f4m_142bf7790 {
// Does nothing (an empty override or callback).
void FUN_142bf7790()
{
}
}   // namespace f4m_142bf7790

// @f4 0x142bf77a0
namespace f4m_142bf77a0 {
class BSFixedString;
extern BSFixedString DAT_145adcea0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf77a0.
void FUN_142bf77a0()
{
    FUN_141b41e60(&DAT_145adcea0);
}
}   // namespace f4m_142bf77a0

// @f4 0x142bf77b0
namespace f4m_142bf77b0 {
void FUN_141b41e60(void* object);
extern char DAT_145adce80;

void FUN_142bf77b0()
{
    FUN_141b41e60(&DAT_145adce80);
}
}   // namespace f4m_142bf77b0

// @f4 0x142bf77c0
namespace f4m_142bf77c0 {
class BSFixedString;
extern BSFixedString DAT_145adcec8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf77c0 destroys the static string. The paired initializer constructs the "OnLooksMenuEvent" fixed string.
void DestroyOnLooksMenuEventString()
{
    FUN_141b41e60(&DAT_145adcec8);
}
}   // namespace f4m_142bf77c0

// @f4 0x142bf77d0
namespace f4m_142bf77d0 {
class BSFixedString;
extern BSFixedString DAT_145adcec0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf77d0 destroys the static string. The paired initializer constructs the "OnMenuOpenCloseEvent" fixed string.
void DestroyOnMenuOpenCloseEventString()
{
    FUN_141b41e60(&DAT_145adcec0);
}
}   // namespace f4m_142bf77d0

// @f4 0x142bf77e0
namespace f4m_142bf77e0 {
class BSFixedString;
extern BSFixedString DAT_145adced0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf77e0 destroys the static string. The paired initializer constructs the "OnTutorialEvent" fixed string.
void DestroyOnTutorialEventString()
{
    FUN_141b41e60(&DAT_145adced0);
}
}   // namespace f4m_142bf77e0

// @f4 0x142bf77f0
namespace f4m_142bf77f0 {
class BSFixedString;
extern BSFixedString DAT_145adce98;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf77f0.
void FUN_142bf77f0()
{
    FUN_141b41e60(&DAT_145adce98);
}
}   // namespace f4m_142bf77f0

// @f4 0x142bf7800
namespace f4m_142bf7800 {
class BSFixedString;
extern BSFixedString DAT_145adce90;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7800.
void FUN_142bf7800()
{
    FUN_141b41e60(&DAT_145adce90);
}
}   // namespace f4m_142bf7800

// @f4 0x142bf7810
namespace f4m_142bf7810 {
void FUN_141b41e60(void* object);
extern char DAT_145adce88;

void FUN_142bf7810()
{
    FUN_141b41e60(&DAT_145adce88);
}
}   // namespace f4m_142bf7810

// @f4 0x142bf7820
namespace f4m_142bf7820 {
class BSFixedString;
extern BSFixedString DAT_145adceb8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by FUN_142bf7820.
void FUN_142bf7820()
{
    FUN_141b41e60(&DAT_145adceb8);
}
}   // namespace f4m_142bf7820

// @f4 0x142bf7830
namespace f4m_142bf7830 {
class BSFixedString;
extern BSFixedString DAT_145adcf28;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7830.
void FUN_142bf7830()
{
    FUN_141b41e60(&DAT_145adcf28);
}
}   // namespace f4m_142bf7830

// @f4 0x142bf7840
namespace f4m_142bf7840 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf08;

void FUN_142bf7840()
{
    FUN_141b41e60(&DAT_145adcf08);
}
}   // namespace f4m_142bf7840

// @f4 0x142bf7850
namespace f4m_142bf7850 {
class BSFixedString;
extern BSFixedString DAT_145adcf20;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7850.
void FUN_142bf7850()
{
    FUN_141b41e60(&DAT_145adcf20);
}
}   // namespace f4m_142bf7850

// @f4 0x142bf7860
namespace f4m_142bf7860 {
class BSFixedString;
extern BSFixedString DAT_145adcf18;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7860.
void FUN_142bf7860()
{
    FUN_141b41e60(&DAT_145adcf18);
}
}   // namespace f4m_142bf7860

// @f4 0x142bf7870
namespace f4m_142bf7870 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf10;

void FUN_142bf7870()
{
    FUN_141b41e60(&DAT_145adcf10);
}
}   // namespace f4m_142bf7870

// @f4 0x142bf7880
namespace f4m_142bf7880 {
class BSFixedString;
extern BSFixedString DAT_145adcf58;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7880.
void FUN_142bf7880()
{
    FUN_141b41e60(&DAT_145adcf58);
}
}   // namespace f4m_142bf7880

// @f4 0x142bf7890
namespace f4m_142bf7890 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf38;

void FUN_142bf7890()
{
    FUN_141b41e60(&DAT_145adcf38);
}
}   // namespace f4m_142bf7890

// @f4 0x142bf78a0
namespace f4m_142bf78a0 {
class BSFixedString;
extern BSFixedString DAT_145adcf68;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "None" is the initial value of the static released by FUN_142bf78a0.
void FUN_142bf78a0()
{
    FUN_141b41e60(&DAT_145adcf68);
}
}   // namespace f4m_142bf78a0

// @f4 0x142bf78b0
namespace f4m_142bf78b0 {
class BSFixedString;
extern BSFixedString DAT_145adcf50;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf78b0.
void FUN_142bf78b0()
{
    FUN_141b41e60(&DAT_145adcf50);
}
}   // namespace f4m_142bf78b0

// @f4 0x142bf78c0
namespace f4m_142bf78c0 {
class BSFixedString;
extern BSFixedString DAT_145adcf48;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf78c0.
void FUN_142bf78c0()
{
    FUN_141b41e60(&DAT_145adcf48);
}
}   // namespace f4m_142bf78c0

// @f4 0x142bf78d0
namespace f4m_142bf78d0 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf40;

void FUN_142bf78d0()
{
    FUN_141b41e60(&DAT_145adcf40);
}
}   // namespace f4m_142bf78d0

// @f4 0x142bf78e0
namespace f4m_142bf78e0 {
class BSFixedString;
extern BSFixedString DAT_145adcf70;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "<uninitialized>" is the initial value of the static released by FUN_142bf78e0.
void DestroyUninitializedString()
{
    FUN_141b41e60(&DAT_145adcf70);
}
}   // namespace f4m_142bf78e0

// @f4 0x142bf78f0
namespace f4m_142bf78f0 {
class BSFixedString;
extern BSFixedString DAT_145adcf60;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "??" is the initial value of the static released by FUN_142bf78f0.
void FUN_142bf78f0()
{
    FUN_141b41e60(&DAT_145adcf60);
}
}   // namespace f4m_142bf78f0

// @f4 0x142bf7900
namespace f4m_142bf7900 {
// Does nothing (an empty override or callback).
void FUN_142bf7900()
{
}
}   // namespace f4m_142bf7900

// @f4 0x142bf7910
namespace f4m_142bf7910 {
// Does nothing (an empty override or callback).
void FUN_142bf7910()
{
}
}   // namespace f4m_142bf7910

// @f4 0x142bf7920
namespace f4m_142bf7920 {
class BSFixedString;
extern BSFixedString DAT_145adcfc0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7920 destroys the static string. The paired initializer constructs the "OnAliasShutdown" fixed string.
void DestroyOnAliasShutdownString()
{
    FUN_141b41e60(&DAT_145adcfc0);
}
}   // namespace f4m_142bf7920

// @f4 0x142bf7930
namespace f4m_142bf7930 {
class BSFixedString;
extern BSFixedString DAT_145adcfc8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7930 destroys the static string. The paired initializer constructs the "OnQuestShutdown" fixed string.
void DestroyOnQuestShutdownString()
{
    FUN_141b41e60(&DAT_145adcfc8);
}
}   // namespace f4m_142bf7930

// @f4 0x142bf7940
namespace f4m_142bf7940 {
class BSFixedString;
extern BSFixedString DAT_145adcfb0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7940.
void FUN_142bf7940()
{
    FUN_141b41e60(&DAT_145adcfb0);
}
}   // namespace f4m_142bf7940

// @f4 0x142bf7950
namespace f4m_142bf7950 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf90;

void FUN_142bf7950()
{
    FUN_141b41e60(&DAT_145adcf90);
}
}   // namespace f4m_142bf7950

// @f4 0x142bf7960
namespace f4m_142bf7960 {
class BSFixedString;
extern BSFixedString DAT_145adcfa8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7960.
void FUN_142bf7960()
{
    FUN_141b41e60(&DAT_145adcfa8);
}
}   // namespace f4m_142bf7960

// @f4 0x142bf7970
namespace f4m_142bf7970 {
class BSFixedString;
extern BSFixedString DAT_145adcfa0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7970.
void FUN_142bf7970()
{
    FUN_141b41e60(&DAT_145adcfa0);
}
}   // namespace f4m_142bf7970

// @f4 0x142bf7980
namespace f4m_142bf7980 {
void FUN_141b41e60(void* object);
extern char DAT_145adcf98;

void FUN_142bf7980()
{
    FUN_141b41e60(&DAT_145adcf98);
}
}   // namespace f4m_142bf7980

// @f4 0x142bf7990
namespace f4m_142bf7990 {
class BSFixedString;
extern BSFixedString DAT_145adcfb8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by FUN_142bf7990.
void FUN_142bf7990()
{
    FUN_141b41e60(&DAT_145adcfb8);
}
}   // namespace f4m_142bf7990

// @f4 0x142bf79a0
namespace f4m_142bf79a0 {
class BSFixedString;
extern BSFixedString DAT_145add018;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf79a0.
void FUN_142bf79a0()
{
    FUN_141b41e60(&DAT_145add018);
}
}   // namespace f4m_142bf79a0

// @f4 0x142bf79b0
namespace f4m_142bf79b0 {
void FUN_141b41e60(void* object);
extern char DAT_145adcff8;

void FUN_142bf79b0()
{
    FUN_141b41e60(&DAT_145adcff8);
}
}   // namespace f4m_142bf79b0

// @f4 0x142bf79c0
namespace f4m_142bf79c0 {
class BSFixedString;
extern BSFixedString DAT_145add010;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf79c0.
void FUN_142bf79c0()
{
    FUN_141b41e60(&DAT_145add010);
}
}   // namespace f4m_142bf79c0

// @f4 0x142bf79d0
namespace f4m_142bf79d0 {
class BSFixedString;
extern BSFixedString DAT_145add008;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf79d0.
void FUN_142bf79d0()
{
    FUN_141b41e60(&DAT_145add008);
}
}   // namespace f4m_142bf79d0

// @f4 0x142bf79e0
namespace f4m_142bf79e0 {
void FUN_141b41e60(void* object);
extern char DAT_145add000;

void FUN_142bf79e0()
{
    FUN_141b41e60(&DAT_145add000);
}
}   // namespace f4m_142bf79e0

// @f4 0x142bf79f0
namespace f4m_142bf79f0 {
// Does nothing (an empty override or callback).
void FUN_142bf79f0()
{
}
}   // namespace f4m_142bf79f0

// @f4 0x142bf7a00
namespace f4m_142bf7a00 {
// Does nothing (an empty override or callback).
void FUN_142bf7a00()
{
}
}   // namespace f4m_142bf7a00

// @f4 0x142bf7a10
namespace f4m_142bf7a10 {
class BSFixedString;
extern BSFixedString DAT_145add040;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7a10.
void FUN_142bf7a10()
{
    FUN_141b41e60(&DAT_145add040);
}
}   // namespace f4m_142bf7a10

// @f4 0x142bf7a20
namespace f4m_142bf7a20 {
void FUN_141b41e60(void* object);
extern char DAT_145add020;

void FUN_142bf7a20()
{
    FUN_141b41e60(&DAT_145add020);
}
}   // namespace f4m_142bf7a20

// @f4 0x142bf7a30
namespace f4m_142bf7a30 {
class BSFixedString;
extern BSFixedString DAT_145add058;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7a30 destroys the static string. The paired initializer constructs the "OnPlayerSleepStart" fixed string.
void DestroyOnPlayerSleepStartString()
{
    FUN_141b41e60(&DAT_145add058);
}
}   // namespace f4m_142bf7a30

// @f4 0x142bf7a40
namespace f4m_142bf7a40 {
class BSFixedString;
extern BSFixedString DAT_145add060;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7a40 destroys the static string. The paired initializer constructs the "OnPlayerSleepStop" fixed string.
void DestroyOnPlayerSleepStopString()
{
    FUN_141b41e60(&DAT_145add060);
}
}   // namespace f4m_142bf7a40

// @f4 0x142bf7a50
namespace f4m_142bf7a50 {
class BSFixedString;
extern BSFixedString DAT_145add038;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7a50.
void FUN_142bf7a50()
{
    FUN_141b41e60(&DAT_145add038);
}
}   // namespace f4m_142bf7a50

// @f4 0x142bf7a60
namespace f4m_142bf7a60 {
class BSFixedString;
extern BSFixedString DAT_145add030;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7a60.
void FUN_142bf7a60()
{
    FUN_141b41e60(&DAT_145add030);
}
}   // namespace f4m_142bf7a60

// @f4 0x142bf7a70
namespace f4m_142bf7a70 {
void FUN_141b41e60(void* object);
extern char DAT_145add028;

void FUN_142bf7a70()
{
    FUN_141b41e60(&DAT_145add028);
}
}   // namespace f4m_142bf7a70

// @f4 0x142bf7a80
namespace f4m_142bf7a80 {
class BSFixedString;
extern BSFixedString DAT_145add0b8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7a80.
void FUN_142bf7a80()
{
    FUN_141b41e60(&DAT_145add0b8);
}
}   // namespace f4m_142bf7a80

// @f4 0x142bf7a90
namespace f4m_142bf7a90 {
void FUN_141b41e60(void* object);
extern char DAT_145add098;

void FUN_142bf7a90()
{
    FUN_141b41e60(&DAT_145add098);
}
}   // namespace f4m_142bf7a90

// @f4 0x142bf7aa0
namespace f4m_142bf7aa0 {
class BSFixedString;
extern BSFixedString DAT_145add0b0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7aa0.
void FUN_142bf7aa0()
{
    FUN_141b41e60(&DAT_145add0b0);
}
}   // namespace f4m_142bf7aa0

// @f4 0x142bf7ab0
namespace f4m_142bf7ab0 {
class BSFixedString;
extern BSFixedString DAT_145add0a8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7ab0.
void FUN_142bf7ab0()
{
    FUN_141b41e60(&DAT_145add0a8);
}
}   // namespace f4m_142bf7ab0

// @f4 0x142bf7ac0
namespace f4m_142bf7ac0 {
void FUN_141b41e60(void* object);
extern char DAT_145add0a0;

void FUN_142bf7ac0()
{
    FUN_141b41e60(&DAT_145add0a0);
}
}   // namespace f4m_142bf7ac0

// @f4 0x142bf7ad0
namespace f4m_142bf7ad0 {
class BSFixedString;
extern BSFixedString DAT_145add0c0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by FUN_142bf7ad0.
void FUN_142bf7ad0()
{
    FUN_141b41e60(&DAT_145add0c0);
}
}   // namespace f4m_142bf7ad0

// @f4 0x142bf7ae0
namespace f4m_142bf7ae0 {
class BSFixedString;
extern BSFixedString DAT_145add0f0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by FUN_142bf7ae0.
void FUN_142bf7ae0()
{
    FUN_141b41e60(&DAT_145add0f0);
}
}   // namespace f4m_142bf7ae0

// @f4 0x142bf7af0
namespace f4m_142bf7af0 {
void FUN_141b41e60(void* object);
extern char DAT_145add0d0;

void FUN_142bf7af0()
{
    FUN_141b41e60(&DAT_145add0d0);
}
}   // namespace f4m_142bf7af0

// @f4 0x142bf7b00
namespace f4m_142bf7b00 {
class BSFixedString;
extern BSFixedString DAT_145add0e8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7b00.
void FUN_142bf7b00()
{
    FUN_141b41e60(&DAT_145add0e8);
}
}   // namespace f4m_142bf7b00

// @f4 0x142bf7b10
namespace f4m_142bf7b10 {
class BSFixedString;
extern BSFixedString DAT_145add0e0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7b10.
void FUN_142bf7b10()
{
    FUN_141b41e60(&DAT_145add0e0);
}
}   // namespace f4m_142bf7b10

// @f4 0x142bf7b20
namespace f4m_142bf7b20 {
void FUN_141b41e60(void* object);
extern char DAT_145add0d8;

void FUN_142bf7b20()
{
    FUN_141b41e60(&DAT_145add0d8);
}
}   // namespace f4m_142bf7b20

// @f4 0x142bf7b30
namespace f4m_142bf7b30 {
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
void FUN_142bf7b30()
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
}   // namespace f4m_142bf7b30

// @f4 0x142bf7bc0
namespace f4m_142bf7bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add138;
void FUN_141b41e60(void *object);

void FUN_142bf7bc0() { FUN_141b41e60(&DAT_145add138); }
}   // namespace f4m_142bf7bc0

// @f4 0x142bf7bd0
namespace f4m_142bf7bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add118;
void FUN_141b41e60(void *object);

void FUN_142bf7bd0() { FUN_141b41e60(&DAT_145add118); }
}   // namespace f4m_142bf7bd0

// @f4 0x142bf7be0
namespace f4m_142bf7be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add160;
void FUN_141b41e60(void *object);

void FUN_142bf7be0() { FUN_141b41e60(&DAT_145add160); }
}   // namespace f4m_142bf7be0

// @f4 0x142bf7bf0
namespace f4m_142bf7bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1a0;
void FUN_141b41e60(void *object);

void FUN_142bf7bf0() { FUN_141b41e60(&DAT_145add1a0); }
}   // namespace f4m_142bf7bf0

// @f4 0x142bf7c00
namespace f4m_142bf7c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add258;
void FUN_141b41e60(void *object);

void FUN_142bf7c00() { FUN_141b41e60(&DAT_145add258); }
}   // namespace f4m_142bf7c00

// @f4 0x142bf7c10
namespace f4m_142bf7c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1a8;
void FUN_141b41e60(void *object);

void FUN_142bf7c10() { FUN_141b41e60(&DAT_145add1a8); }
}   // namespace f4m_142bf7c10

// @f4 0x142bf7c20
namespace f4m_142bf7c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add248;
void FUN_141b41e60(void *object);

void FUN_142bf7c20() { FUN_141b41e60(&DAT_145add248); }
}   // namespace f4m_142bf7c20

// @f4 0x142bf7c30
namespace f4m_142bf7c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add170;
void FUN_141b41e60(void *object);

void FUN_142bf7c30() { FUN_141b41e60(&DAT_145add170); }
}   // namespace f4m_142bf7c30

// @f4 0x142bf7c40
namespace f4m_142bf7c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add268;
void FUN_141b41e60(void *object);

void FUN_142bf7c40() { FUN_141b41e60(&DAT_145add268); }
}   // namespace f4m_142bf7c40

// @f4 0x142bf7c50
namespace f4m_142bf7c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add200;
void FUN_141b41e60(void *object);

void FUN_142bf7c50() { FUN_141b41e60(&DAT_145add200); }
}   // namespace f4m_142bf7c50

// @f4 0x142bf7c60
namespace f4m_142bf7c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add250;
void FUN_141b41e60(void *object);

void FUN_142bf7c60() { FUN_141b41e60(&DAT_145add250); }
}   // namespace f4m_142bf7c60

// @f4 0x142bf7c70
namespace f4m_142bf7c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add178;
void FUN_141b41e60(void *object);

void FUN_142bf7c70() { FUN_141b41e60(&DAT_145add178); }
}   // namespace f4m_142bf7c70

// @f4 0x142bf7c80
namespace f4m_142bf7c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add180;
void FUN_141b41e60(void *object);

void FUN_142bf7c80() { FUN_141b41e60(&DAT_145add180); }
}   // namespace f4m_142bf7c80

// @f4 0x142bf7c90
namespace f4m_142bf7c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1b8;
void FUN_141b41e60(void *object);

void FUN_142bf7c90() { FUN_141b41e60(&DAT_145add1b8); }
}   // namespace f4m_142bf7c90

// @f4 0x142bf7ca0
namespace f4m_142bf7ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add240;
void FUN_141b41e60(void *object);

void FUN_142bf7ca0() { FUN_141b41e60(&DAT_145add240); }
}   // namespace f4m_142bf7ca0

// @f4 0x142bf7cb0
namespace f4m_142bf7cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1d0;
void FUN_141b41e60(void *object);

void FUN_142bf7cb0() { FUN_141b41e60(&DAT_145add1d0); }
}   // namespace f4m_142bf7cb0

// @f4 0x142bf7cc0
namespace f4m_142bf7cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add190;
void FUN_141b41e60(void *object);

void FUN_142bf7cc0() { FUN_141b41e60(&DAT_145add190); }
}   // namespace f4m_142bf7cc0

// @f4 0x142bf7cd0
namespace f4m_142bf7cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1e0;
void FUN_141b41e60(void *object);

void FUN_142bf7cd0() { FUN_141b41e60(&DAT_145add1e0); }
}   // namespace f4m_142bf7cd0

// @f4 0x142bf7ce0
namespace f4m_142bf7ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add230;
void FUN_141b41e60(void *object);

void FUN_142bf7ce0() { FUN_141b41e60(&DAT_145add230); }
}   // namespace f4m_142bf7ce0

// @f4 0x142bf7cf0
namespace f4m_142bf7cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add208;
void FUN_141b41e60(void *object);

void FUN_142bf7cf0() { FUN_141b41e60(&DAT_145add208); }
}   // namespace f4m_142bf7cf0

// @f4 0x142bf7d00
namespace f4m_142bf7d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add278;
void FUN_141b41e60(void *object);

void FUN_142bf7d00() { FUN_141b41e60(&DAT_145add278); }
}   // namespace f4m_142bf7d00

// @f4 0x142bf7d10
namespace f4m_142bf7d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add198;
void FUN_141b41e60(void *object);

void FUN_142bf7d10() { FUN_141b41e60(&DAT_145add198); }
}   // namespace f4m_142bf7d10

// @f4 0x142bf7d20
namespace f4m_142bf7d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145add1e8;
void FUN_141b41e60(void *object);

void FUN_142bf7d20() { FUN_141b41e60(&DAT_145add1e8); }
}   // namespace f4m_142bf7d20

// @f4 0x142bf7d30
namespace f4m_142bf7d30 {
class BSFixedString;
extern BSFixedString DAT_145add1f8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7d30 destroys the static string. The paired initializer constructs the "OnStoryIntimidateNPC" fixed string.
void DestroyOnStoryIntimidateNPCString()
{
    FUN_141b41e60(&DAT_145add1f8);
}
}   // namespace f4m_142bf7d30

// @f4 0x142bf7d40
namespace f4m_142bf7d40 {
class BSFixedString;
extern BSFixedString DAT_145add270;
void FUN_141b41e60(BSFixedString* string);

// src: STRING FUN_142bf7d40 destroys the static string. The paired initializer constructs the "OnStoryIronSights" fixed string.
void DestroyOnStoryIronSightsString()
{
    FUN_141b41e60(&DAT_145add270);
}
}   // namespace f4m_142bf7d40

// @f4 0x142bf7d50
namespace f4m_142bf7d50 {
class BSFixedString;
extern BSFixedString DAT_145add220;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryJail" identifies the static released by FUN_142bf7d50.
void DestroyOnStoryJailString()
{
    FUN_141b41e60(&DAT_145add220);
}
}   // namespace f4m_142bf7d50

// @f4 0x142bf7d60
namespace f4m_142bf7d60 {
class BSFixedString;
extern BSFixedString DAT_145add168;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryKillActor" identifies the static released by FUN_142bf7d60.
void DestroyOnStoryKillActorString()
{
    FUN_141b41e60(&DAT_145add168);
}
}   // namespace f4m_142bf7d60

// @f4 0x142bf7d70
namespace f4m_142bf7d70 {
class BSFixedString;
extern BSFixedString DAT_145add260;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryLocationLoaded" identifies the static released by FUN_142bf7d70.
void DestroyOnStoryLocationLoadedString()
{
    FUN_141b41e60(&DAT_145add260);
}
}   // namespace f4m_142bf7d70

// @f4 0x142bf7d80
namespace f4m_142bf7d80 {
class BSFixedString;
extern BSFixedString DAT_145add280;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryMineExplosion" identifies the static released by FUN_142bf7d80.
void DestroyOnStoryMineExplosionString()
{
    FUN_141b41e60(&DAT_145add280);
}
}   // namespace f4m_142bf7d80

// @f4 0x142bf7d90
namespace f4m_142bf7d90 {
class BSFixedString;
extern BSFixedString DAT_145add1d8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryNewVoicePower" identifies the static released by FUN_142bf7d90.
void DestroyOnStoryNewVoicePowerString()
{
    FUN_141b41e60(&DAT_145add1d8);
}
}   // namespace f4m_142bf7d90

// @f4 0x142bf7da0
namespace f4m_142bf7da0 {
class BSFixedString;
extern BSFixedString DAT_145add218;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryPayFine" identifies the static released by FUN_142bf7da0.
void DestroyOnStoryPayFineString()
{
    FUN_141b41e60(&DAT_145add218);
}
}   // namespace f4m_142bf7da0

// @f4 0x142bf7db0
namespace f4m_142bf7db0 {
class BSFixedString;
extern BSFixedString DAT_145add1c0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryPickLock" identifies the static released by FUN_142bf7db0.
void DestroyOnStoryPickLockString()
{
    FUN_141b41e60(&DAT_145add1c0);
}
}   // namespace f4m_142bf7db0

// @f4 0x142bf7dc0
namespace f4m_142bf7dc0 {
class BSFixedString;
extern BSFixedString DAT_145add288;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryPickpocket" identifies the static released by FUN_142bf7dc0.
void DestroyOnStoryPickpocketString()
{
    FUN_141b41e60(&DAT_145add288);
}
}   // namespace f4m_142bf7dc0

// @f4 0x142bf7dd0
namespace f4m_142bf7dd0 {
class BSFixedString;
extern BSFixedString DAT_145add210;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryPlayerGetsFavor" identifies the static released by FUN_142bf7dd0.
void DestroyOnStoryPlayerGetsFavorString()
{
    FUN_141b41e60(&DAT_145add210);
}
}   // namespace f4m_142bf7dd0

// @f4 0x142bf7de0
namespace f4m_142bf7de0 {
class BSFixedString;
extern BSFixedString DAT_145add1f0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryRelationshipChange" identifies the static released by FUN_142bf7de0.
void DestroyOnStoryRelationshipChangeString()
{
    FUN_141b41e60(&DAT_145add1f0);
}
}   // namespace f4m_142bf7de0

// @f4 0x142bf7df0
namespace f4m_142bf7df0 {
class BSFixedString;
extern BSFixedString DAT_145add1b0;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryRemoveFromPlayer" identifies the static released by FUN_142bf7df0.
void DestroyOnStoryRemoveFromPlayerString()
{
    FUN_141b41e60(&DAT_145add1b0);
}
}   // namespace f4m_142bf7df0

// @f4 0x142bf7e00
namespace f4m_142bf7e00 {
class BSFixedString;
extern BSFixedString DAT_145add188;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryScript" identifies the static released by FUN_142bf7e00.
void DestroyOnStoryScriptString()
{
    FUN_141b41e60(&DAT_145add188);
}
}   // namespace f4m_142bf7e00

// @f4 0x142bf7e10
namespace f4m_142bf7e10 {
class BSFixedString;
extern BSFixedString DAT_145add228;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryServedTime" identifies the static released by FUN_142bf7e10.
void DestroyOnStoryServedTimeString()
{
    FUN_141b41e60(&DAT_145add228);
}
}   // namespace f4m_142bf7e10

// @f4 0x142bf7e20
namespace f4m_142bf7e20 {
class BSFixedString;
extern BSFixedString DAT_145add238;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryTrespass" identifies the static released by FUN_142bf7e20.
void DestroyOnStoryTrespassString()
{
    FUN_141b41e60(&DAT_145add238);
}
}   // namespace f4m_142bf7e20

// @f4 0x142bf7e30
namespace f4m_142bf7e30 {
class BSFixedString;
extern BSFixedString DAT_145add130;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by FUN_142bf7e30.
void FUN_142bf7e30()
{
    FUN_141b41e60(&DAT_145add130);
}
}   // namespace f4m_142bf7e30

// @f4 0x142bf7e40
namespace f4m_142bf7e40 {
class BSFixedString;
extern BSFixedString DAT_145add128;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by FUN_142bf7e40.
void FUN_142bf7e40()
{
    FUN_141b41e60(&DAT_145add128);
}
}   // namespace f4m_142bf7e40

// @f4 0x142bf7e50
namespace f4m_142bf7e50 {
class BSFixedString;
extern BSFixedString DAT_145add1c8;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "OnStoryInfection" identifies the static released by FUN_142bf7e50.
void DestroyOnStoryInfectionString()
{
    FUN_141b41e60(&DAT_145add1c8);
}
}   // namespace f4m_142bf7e50

// @f4 0x142bf7e60
namespace f4m_142bf7e60 {
extern char DAT_145add120;
void FUN_141b41e60(void *object);

void FUN_142bf7e60()
{
    FUN_141b41e60(&DAT_145add120);
}
}   // namespace f4m_142bf7e60

// @f4 0x142bf7e70
namespace f4m_142bf7e70 {
class BSFixedString;
extern BSFixedString DAT_145add158;
void FUN_141b41e60(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by FUN_142bf7e70.
void FUN_142bf7e70()
{
    FUN_141b41e60(&DAT_145add158);
}
}   // namespace f4m_142bf7e70

// @f4 0x142bf7ec0
namespace f4m_142bf7ec0 {
// An entry of the slot array released by this routine.  src: reasoned name from the
// layout decoded at the call site (16-byte stride, leading object pointer).
struct LockSlot {
    struct Lockable* object;   // +0
    uint64_t reserved;         // +8
};

// An object whose reference/lock count is released.  src: reasoned name; the second
// virtual slot is invoked when the decremented count reaches a 0x400 boundary.
struct Lockable {
    virtual void notifyA() = 0;                  // vtable slot 0
    virtual void notifyB() = 0;                  // vtable slot 1
    volatile long lockCount;                     // +8
};

// One-past-the-end marker of the slot array walked backwards by the cleanup loop.
extern LockSlot DAT_1458cd038;

// src: reasoned name - releases the lock count held on every populated slot.
void ReleaseAllSlotLocks()
{
    int i = 0x1fffff;
    LockSlot* slot = &DAT_1458cd038;
    for (; i >= 0; --i) {
        LockSlot* cur = --slot;
        Lockable* obj = cur->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->lockCount) & 0x3ff) == 0)
                obj->notifyB();
        }
    }
}
}   // namespace f4m_142bf7ec0

// @f4 0x142bf7f20
namespace f4m_142bf7f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7f20()
{
}
}   // namespace f4m_142bf7f20

// @f4 0x142bf7f30
namespace f4m_142bf7f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7f30()
{
}
}   // namespace f4m_142bf7f30

// @f4 0x142bf7f40
namespace f4m_142bf7f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7f40()
{
}
}   // namespace f4m_142bf7f40

// @f4 0x142bf7f50
namespace f4m_142bf7f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7f50()
{
}
}   // namespace f4m_142bf7f50

// @f4 0x142bf7f60
namespace f4m_142bf7f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bf7f60()
{
}
}   // namespace f4m_142bf7f60
