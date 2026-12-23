// src/f4staging/f4blk_142bd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x142bd2270
namespace f4m_142bd2270 {
struct SharedData;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern SharedData* DAT_145a69178;

void FUN_141b0f450(MemoryManager* manager, int* state);
int FUN_141b22460(SharedData* data);

// Static cleanup: drop the global's reference and free its block when it was the last one.
void FUN_142bd2270()
{
    SharedData* data = DAT_145a69178;
    if (data && FUN_141b22460(data) == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_142bd2270

// @f4 0x142bd22d0
namespace f4m_142bd22d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69160;
void FUN_141b41e60(void *object);

void FUN_142bd22d0() { FUN_141b41e60(&DAT_145a69160); }
}   // namespace f4m_142bd22d0

// @f4 0x142bd22e0
namespace f4m_142bd22e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69170;
void FUN_141b41e60(void *object);

void FUN_142bd22e0() { FUN_141b41e60(&DAT_145a69170); }
}   // namespace f4m_142bd22e0

// @f4 0x142bd22f0
namespace f4m_142bd22f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69158;
void FUN_141b41e60(void *object);

void FUN_142bd22f0() { FUN_141b41e60(&DAT_145a69158); }
}   // namespace f4m_142bd22f0

// @f4 0x142bd2300
namespace f4m_142bd2300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69168;
void FUN_141b41e60(void *object);

void FUN_142bd2300() { FUN_141b41e60(&DAT_145a69168); }
}   // namespace f4m_142bd2300

// @f4 0x142bd2310
namespace f4m_142bd2310 {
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
void FUN_142bd2310()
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
}   // namespace f4m_142bd2310

// @f4 0x142bd2370
namespace f4m_142bd2370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2370()
{
}
}   // namespace f4m_142bd2370

// @f4 0x142bd2380
namespace f4m_142bd2380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2380()
{
}
}   // namespace f4m_142bd2380

// @f4 0x142bd2390
namespace f4m_142bd2390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2390()
{
}
}   // namespace f4m_142bd2390

// @f4 0x142bd23a0
namespace f4m_142bd23a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd23a0()
{
}
}   // namespace f4m_142bd23a0

// @f4 0x142bd23b0
namespace f4m_142bd23b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd23b0()
{
}
}   // namespace f4m_142bd23b0

// @f4 0x142bd23c0
namespace f4m_142bd23c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69250;
void FUN_1426f0960(void *object);

void FUN_142bd23c0() { FUN_1426f0960(&DAT_145a69250); }
}   // namespace f4m_142bd23c0

// @f4 0x142bd23d0
namespace f4m_142bd23d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69200;
void FUN_141b41e60(void *object);

void FUN_142bd23d0() { FUN_141b41e60(&DAT_145a69200); }
}   // namespace f4m_142bd23d0

// @f4 0x142bd23e0
namespace f4m_142bd23e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691e0;
void FUN_141b41e60(void *object);

void FUN_142bd23e0() { FUN_141b41e60(&DAT_145a691e0); }
}   // namespace f4m_142bd23e0

// @f4 0x142bd23f0
namespace f4m_142bd23f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691f8;
void FUN_141b41e60(void *object);

void FUN_142bd23f0() { FUN_141b41e60(&DAT_145a691f8); }
}   // namespace f4m_142bd23f0

// @f4 0x142bd2400
namespace f4m_142bd2400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691f0;
void FUN_141b41e60(void *object);

void FUN_142bd2400() { FUN_141b41e60(&DAT_145a691f0); }
}   // namespace f4m_142bd2400

// @f4 0x142bd2410
namespace f4m_142bd2410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a691e8;
void FUN_141b41e60(void *object);

void FUN_142bd2410() { FUN_141b41e60(&DAT_145a691e8); }
}   // namespace f4m_142bd2410

// @f4 0x142bd2420
namespace f4m_142bd2420 {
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
void DestroyNiPtrArray_142bd2420() {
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
}   // namespace f4m_142bd2420

// @f4 0x142bd2480
namespace f4m_142bd2480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69290;
void FUN_141b41e60(void *object);

void FUN_142bd2480() { FUN_141b41e60(&DAT_145a69290); }
}   // namespace f4m_142bd2480

// @f4 0x142bd2490
namespace f4m_142bd2490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69298;
void FUN_141b41e60(void *object);

void FUN_142bd2490() { FUN_141b41e60(&DAT_145a69298); }
}   // namespace f4m_142bd2490

// @f4 0x142bd24d0
namespace f4m_142bd24d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692d0;
void FUN_141b41e60(void *object);

void FUN_142bd24d0() { FUN_141b41e60(&DAT_145a692d0); }
}   // namespace f4m_142bd24d0

// @f4 0x142bd24e0
namespace f4m_142bd24e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692b8;
void FUN_141b41e60(void *object);

void FUN_142bd24e0() { FUN_141b41e60(&DAT_145a692b8); }
}   // namespace f4m_142bd24e0

// @f4 0x142bd24f0
namespace f4m_142bd24f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692c0;
void FUN_141b41e60(void *object);

void FUN_142bd24f0() { FUN_141b41e60(&DAT_145a692c0); }
}   // namespace f4m_142bd24f0

// @f4 0x142bd2500
namespace f4m_142bd2500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692a8;
void FUN_141b41e60(void *object);

void FUN_142bd2500() { FUN_141b41e60(&DAT_145a692a8); }
}   // namespace f4m_142bd2500

// @f4 0x142bd2510
namespace f4m_142bd2510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692a0;
void FUN_141b41e60(void *object);

void FUN_142bd2510() { FUN_141b41e60(&DAT_145a692a0); }
}   // namespace f4m_142bd2510

// @f4 0x142bd2520
namespace f4m_142bd2520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692d8;
void FUN_141b41e60(void *object);

void FUN_142bd2520() { FUN_141b41e60(&DAT_145a692d8); }
}   // namespace f4m_142bd2520

// @f4 0x142bd2530
namespace f4m_142bd2530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692b0;
void FUN_141b41e60(void *object);

void FUN_142bd2530() { FUN_141b41e60(&DAT_145a692b0); }
}   // namespace f4m_142bd2530

// @f4 0x142bd2540
namespace f4m_142bd2540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692e0;
void FUN_141b41e60(void *object);

void FUN_142bd2540() { FUN_141b41e60(&DAT_145a692e0); }
}   // namespace f4m_142bd2540

// @f4 0x142bd2550
namespace f4m_142bd2550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a692c8;
void FUN_141b41e60(void *object);

void FUN_142bd2550() { FUN_141b41e60(&DAT_145a692c8); }
}   // namespace f4m_142bd2550

// @f4 0x142bd2560
namespace f4m_142bd2560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69368;
void FUN_141b41e60(void *object);

void FUN_142bd2560() { FUN_141b41e60(&DAT_145a69368); }
}   // namespace f4m_142bd2560

// @f4 0x142bd2570
namespace f4m_142bd2570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69370;
void FUN_141b41e60(void *object);

void FUN_142bd2570() { FUN_141b41e60(&DAT_145a69370); }
}   // namespace f4m_142bd2570

// @f4 0x142bd2580
namespace f4m_142bd2580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693d8;
void FUN_141b41e60(void *object);

void FUN_142bd2580() { FUN_141b41e60(&DAT_145a693d8); }
}   // namespace f4m_142bd2580

// @f4 0x142bd2590
namespace f4m_142bd2590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693d0;
void FUN_141b41e60(void *object);

void FUN_142bd2590() { FUN_141b41e60(&DAT_145a693d0); }
}   // namespace f4m_142bd2590

// @f4 0x142bd25a0
namespace f4m_142bd25a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69348;
void FUN_141b41e60(void *object);

void FUN_142bd25a0() { FUN_141b41e60(&DAT_145a69348); }
}   // namespace f4m_142bd25a0

// @f4 0x142bd25b0
namespace f4m_142bd25b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693c0;
void FUN_141b41e60(void *object);

void FUN_142bd25b0() { FUN_141b41e60(&DAT_145a693c0); }
}   // namespace f4m_142bd25b0

// @f4 0x142bd25c0
namespace f4m_142bd25c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69398;
void FUN_141b41e60(void *object);

void FUN_142bd25c0() { FUN_141b41e60(&DAT_145a69398); }
}   // namespace f4m_142bd25c0

// @f4 0x142bd25d0
namespace f4m_142bd25d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69390;
void FUN_141b41e60(void *object);

void FUN_142bd25d0() { FUN_141b41e60(&DAT_145a69390); }
}   // namespace f4m_142bd25d0

// @f4 0x142bd25e0
namespace f4m_142bd25e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693a0;
void FUN_141b41e60(void *object);

void FUN_142bd25e0() { FUN_141b41e60(&DAT_145a693a0); }
}   // namespace f4m_142bd25e0

// @f4 0x142bd25f0
namespace f4m_142bd25f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69350;
void FUN_141b41e60(void *object);

void FUN_142bd25f0() { FUN_141b41e60(&DAT_145a69350); }
}   // namespace f4m_142bd25f0

// @f4 0x142bd2600
namespace f4m_142bd2600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69480;
void FUN_141b41e60(void *object);

void FUN_142bd2600() { FUN_141b41e60(&DAT_145a69480); }
}   // namespace f4m_142bd2600

// @f4 0x142bd2610
namespace f4m_142bd2610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69358;
void FUN_141b41e60(void *object);

void FUN_142bd2610() { FUN_141b41e60(&DAT_145a69358); }
}   // namespace f4m_142bd2610

// @f4 0x142bd2620
namespace f4m_142bd2620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693c8;
void FUN_141b41e60(void *object);

void FUN_142bd2620() { FUN_141b41e60(&DAT_145a693c8); }
}   // namespace f4m_142bd2620

// @f4 0x142bd2630
namespace f4m_142bd2630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69340;
void FUN_141b41e60(void *object);

void FUN_142bd2630() { FUN_141b41e60(&DAT_145a69340); }
}   // namespace f4m_142bd2630

// @f4 0x142bd2640
namespace f4m_142bd2640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693b8;
void FUN_141b41e60(void *object);

void FUN_142bd2640() { FUN_141b41e60(&DAT_145a693b8); }
}   // namespace f4m_142bd2640

// @f4 0x142bd2650
namespace f4m_142bd2650 {
// One slot of the global table: an object pointer and its reserved companion word.
struct CountedTableEntry {
    void* object;
    uint64_t reserved08;
};

// A table object: vtable pointer, then an atomic reference count. Releasing the
// last reference in a block invokes the virtual cleanup hook (slot 1).
struct CountedTableObject {
    virtual void retain();
    virtual void release();
    volatile long refCount;
};

// Marks the end of the backwards-walked table.  src: table address in the executable
extern CountedTableEntry DAT_1458cd038;

void FUN_142bd2650()
{
    int index = 0x1fffff;
    CountedTableEntry* entry = &DAT_1458cd038;
    for (; index >= 0; --index) {
        CountedTableEntry* current = entry - 1;
        void* object = current->object;
        entry = current;
        if (object != nullptr) {
            CountedTableObject* counted = static_cast<CountedTableObject*>(object);
            long remaining = _InterlockedDecrement(&counted->refCount);
            if ((remaining & 0x3ff) == 0) {
                counted->release();
            }
        }
    }
}
}   // namespace f4m_142bd2650

// @f4 0x142bd26b0
namespace f4m_142bd26b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69378;
void FUN_141b41e60(void *object);

void FUN_142bd26b0() { FUN_141b41e60(&DAT_145a69378); }
}   // namespace f4m_142bd26b0

// @f4 0x142bd26c0
namespace f4m_142bd26c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69458;
void FUN_141b41e60(void *object);

void FUN_142bd26c0() { FUN_141b41e60(&DAT_145a69458); }
}   // namespace f4m_142bd26c0

// @f4 0x142bd26d0
namespace f4m_142bd26d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69450;
void FUN_141b41e60(void *object);

void FUN_142bd26d0() { FUN_141b41e60(&DAT_145a69450); }
}   // namespace f4m_142bd26d0

// @f4 0x142bd26e0
namespace f4m_142bd26e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69488;
void FUN_141b41e60(void *object);

void FUN_142bd26e0() { FUN_141b41e60(&DAT_145a69488); }
}   // namespace f4m_142bd26e0

// @f4 0x142bd26f0
namespace f4m_142bd26f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69490;
void FUN_141b41e60(void *object);

void FUN_142bd26f0() { FUN_141b41e60(&DAT_145a69490); }
}   // namespace f4m_142bd26f0

// @f4 0x142bd2700
namespace f4m_142bd2700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693f0;
void FUN_141b427e0(void *object);

void FUN_142bd2700() { FUN_141b427e0(&DAT_145a693f0); }
}   // namespace f4m_142bd2700

// @f4 0x142bd2710
namespace f4m_142bd2710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69400;
void FUN_141b427e0(void *object);

void FUN_142bd2710() { FUN_141b427e0(&DAT_145a69400); }
}   // namespace f4m_142bd2710

// @f4 0x142bd2720
namespace f4m_142bd2720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69438;
void FUN_141b427e0(void *object);

void FUN_142bd2720() { FUN_141b427e0(&DAT_145a69438); }
}   // namespace f4m_142bd2720

// @f4 0x142bd2730
namespace f4m_142bd2730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69410;
void FUN_141b427e0(void *object);

void FUN_142bd2730() { FUN_141b427e0(&DAT_145a69410); }
}   // namespace f4m_142bd2730

// @f4 0x142bd2740
namespace f4m_142bd2740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69430;
void FUN_141b427e0(void *object);

void FUN_142bd2740() { FUN_141b427e0(&DAT_145a69430); }
}   // namespace f4m_142bd2740

// @f4 0x142bd2750
namespace f4m_142bd2750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69428;
void FUN_141b427e0(void *object);

void FUN_142bd2750() { FUN_141b427e0(&DAT_145a69428); }
}   // namespace f4m_142bd2750

// @f4 0x142bd2760
namespace f4m_142bd2760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69420;
void FUN_141b427e0(void *object);

void FUN_142bd2760() { FUN_141b427e0(&DAT_145a69420); }
}   // namespace f4m_142bd2760

// @f4 0x142bd2770
namespace f4m_142bd2770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69388;
void FUN_141b41e60(void *object);

void FUN_142bd2770() { FUN_141b41e60(&DAT_145a69388); }
}   // namespace f4m_142bd2770

// @f4 0x142bd2780
namespace f4m_142bd2780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693f8;
void FUN_141b427e0(void *object);

void FUN_142bd2780() { FUN_141b427e0(&DAT_145a693f8); }
}   // namespace f4m_142bd2780

// @f4 0x142bd2790
namespace f4m_142bd2790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69418;
void FUN_141b427e0(void *object);

void FUN_142bd2790() { FUN_141b427e0(&DAT_145a69418); }
}   // namespace f4m_142bd2790

// @f4 0x142bd27a0
namespace f4m_142bd27a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69408;
void FUN_141b427e0(void *object);

void FUN_142bd27a0() { FUN_141b427e0(&DAT_145a69408); }
}   // namespace f4m_142bd27a0

// @f4 0x142bd27b0
namespace f4m_142bd27b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693e8;
void FUN_141b427e0(void *object);

void FUN_142bd27b0() { FUN_141b427e0(&DAT_145a693e8); }
}   // namespace f4m_142bd27b0

// @f4 0x142bd27c0
namespace f4m_142bd27c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693e0;
void FUN_141b427e0(void *object);

void FUN_142bd27c0() { FUN_141b427e0(&DAT_145a693e0); }
}   // namespace f4m_142bd27c0

// @f4 0x142bd2810
namespace f4m_142bd2810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69440;
void FUN_141b41e60(void *object);

void FUN_142bd2810() { FUN_141b41e60(&DAT_145a69440); }
}   // namespace f4m_142bd2810

// @f4 0x142bd2820
namespace f4m_142bd2820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693b0;
void FUN_141b41e60(void *object);

void FUN_142bd2820() { FUN_141b41e60(&DAT_145a693b0); }
}   // namespace f4m_142bd2820

// @f4 0x142bd2830
namespace f4m_142bd2830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694c0;
void FUN_141b41e60(void *object);

void FUN_142bd2830() { FUN_141b41e60(&DAT_145a694c0); }
}   // namespace f4m_142bd2830

// @f4 0x142bd2840
namespace f4m_142bd2840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694b0;
void FUN_141b41e60(void *object);

void FUN_142bd2840() { FUN_141b41e60(&DAT_145a694b0); }
}   // namespace f4m_142bd2840

// @f4 0x142bd2850
namespace f4m_142bd2850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69478;
void FUN_141b41e60(void *object);

void FUN_142bd2850() { FUN_141b41e60(&DAT_145a69478); }
}   // namespace f4m_142bd2850

// @f4 0x142bd2860
namespace f4m_142bd2860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69498;
void FUN_141b41e60(void *object);

void FUN_142bd2860() { FUN_141b41e60(&DAT_145a69498); }
}   // namespace f4m_142bd2860

// @f4 0x142bd2870
namespace f4m_142bd2870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69470;
void FUN_141b41e60(void *object);

void FUN_142bd2870() { FUN_141b41e60(&DAT_145a69470); }
}   // namespace f4m_142bd2870

// @f4 0x142bd2880
namespace f4m_142bd2880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694c8;
void FUN_141b41e60(void *object);

void FUN_142bd2880() { FUN_141b41e60(&DAT_145a694c8); }
}   // namespace f4m_142bd2880

// @f4 0x142bd2890
namespace f4m_142bd2890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69468;
void FUN_141b41e60(void *object);

void FUN_142bd2890() { FUN_141b41e60(&DAT_145a69468); }
}   // namespace f4m_142bd2890

// @f4 0x142bd28a0
namespace f4m_142bd28a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69380;
void FUN_141b41e60(void *object);

void FUN_142bd28a0() { FUN_141b41e60(&DAT_145a69380); }
}   // namespace f4m_142bd28a0

// @f4 0x142bd28b0
namespace f4m_142bd28b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694b8;
void FUN_141b41e60(void *object);

void FUN_142bd28b0() { FUN_141b41e60(&DAT_145a694b8); }
}   // namespace f4m_142bd28b0

// @f4 0x142bd28c0
namespace f4m_142bd28c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694a8;
void FUN_141b41e60(void *object);

void FUN_142bd28c0() { FUN_141b41e60(&DAT_145a694a8); }
}   // namespace f4m_142bd28c0

// @f4 0x142bd28d0
namespace f4m_142bd28d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69360;
void FUN_141b41e60(void *object);

void FUN_142bd28d0() { FUN_141b41e60(&DAT_145a69360); }
}   // namespace f4m_142bd28d0

// @f4 0x142bd28e0
namespace f4m_142bd28e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69338;
void FUN_141b41e60(void *object);

void FUN_142bd28e0() { FUN_141b41e60(&DAT_145a69338); }
}   // namespace f4m_142bd28e0

// @f4 0x142bd28f0
namespace f4m_142bd28f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69448;
void FUN_141b41e60(void *object);

void FUN_142bd28f0() { FUN_141b41e60(&DAT_145a69448); }
}   // namespace f4m_142bd28f0

// @f4 0x142bd2900
namespace f4m_142bd2900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a693a8;
void FUN_141b41e60(void *object);

void FUN_142bd2900() { FUN_141b41e60(&DAT_145a693a8); }
}   // namespace f4m_142bd2900

// @f4 0x142bd2910
namespace f4m_142bd2910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69460;
void FUN_141b41e60(void *object);

void FUN_142bd2910() { FUN_141b41e60(&DAT_145a69460); }
}   // namespace f4m_142bd2910

// @f4 0x142bd2920
namespace f4m_142bd2920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a694a0;
void FUN_141b41e60(void *object);

void FUN_142bd2920() { FUN_141b41e60(&DAT_145a694a0); }
}   // namespace f4m_142bd2920

// @f4 0x142bd2af0
namespace f4m_142bd2af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2af0()
{
}
}   // namespace f4m_142bd2af0

// @f4 0x142bd2b00
namespace f4m_142bd2b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2b00()
{
}
}   // namespace f4m_142bd2b00

// @f4 0x142bd2b10
namespace f4m_142bd2b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69508;
void FUN_141b41e60(void *object);

void FUN_142bd2b10() { FUN_141b41e60(&DAT_145a69508); }
}   // namespace f4m_142bd2b10

// @f4 0x142bd2b20
namespace f4m_142bd2b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69510;
void FUN_141b41e60(void *object);

void FUN_142bd2b20() { FUN_141b41e60(&DAT_145a69510); }
}   // namespace f4m_142bd2b20

// @f4 0x142bd2b30
namespace f4m_142bd2b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69518;
void FUN_141b41e60(void *object);

void FUN_142bd2b30() { FUN_141b41e60(&DAT_145a69518); }
}   // namespace f4m_142bd2b30

// @f4 0x142bd2b40
namespace f4m_142bd2b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69500;
void FUN_141b41e60(void *object);

void FUN_142bd2b40() { FUN_141b41e60(&DAT_145a69500); }
}   // namespace f4m_142bd2b40

// @f4 0x142bd2b50
namespace f4m_142bd2b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69520;
void FUN_141b41e60(void *object);

void FUN_142bd2b50() { FUN_141b41e60(&DAT_145a69520); }
}   // namespace f4m_142bd2b50

// @f4 0x142bd2b60
namespace f4m_142bd2b60 {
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
void DestroyNiPtrArray_142bd2b60() {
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
}   // namespace f4m_142bd2b60

// @f4 0x142bd2bc0
namespace f4m_142bd2bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2bc0()
{
}
}   // namespace f4m_142bd2bc0

// @f4 0x142bd2bd0
namespace f4m_142bd2bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2bd0()
{
}
}   // namespace f4m_142bd2bd0

// @f4 0x142bd2be0
namespace f4m_142bd2be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2be0()
{
}
}   // namespace f4m_142bd2be0

// @f4 0x142bd2bf0
namespace f4m_142bd2bf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2bf0()
{
}
}   // namespace f4m_142bd2bf0

// @f4 0x142bd2c00
namespace f4m_142bd2c00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2c00()
{
}
}   // namespace f4m_142bd2c00

// @f4 0x142bd2c10
namespace f4m_142bd2c10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bd2c10()
{
}
}   // namespace f4m_142bd2c10
