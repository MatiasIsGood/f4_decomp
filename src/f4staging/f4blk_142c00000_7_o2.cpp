// src/f4staging/f4blk_142c00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x142c07170
namespace f4m_142c07170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e570;
void FUN_141b41e60(void *object);

void FUN_142c07170() { FUN_141b41e60(&DAT_14671e570); }
}   // namespace f4m_142c07170

// @f4 0x142c07180
namespace f4m_142c07180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e550;
void FUN_141b41e60(void *object);

void FUN_142c07180() { FUN_141b41e60(&DAT_14671e550); }
}   // namespace f4m_142c07180

// @f4 0x142c07190
namespace f4m_142c07190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e568;
void FUN_141b41e60(void *object);

void FUN_142c07190() { FUN_141b41e60(&DAT_14671e568); }
}   // namespace f4m_142c07190

// @f4 0x142c071a0
namespace f4m_142c071a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e560;
void FUN_141b41e60(void *object);

void FUN_142c071a0() { FUN_141b41e60(&DAT_14671e560); }
}   // namespace f4m_142c071a0

// @f4 0x142c071b0
namespace f4m_142c071b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e558;
void FUN_141b41e60(void *object);

void FUN_142c071b0() { FUN_141b41e60(&DAT_14671e558); }
}   // namespace f4m_142c071b0

// @f4 0x142c071c0
namespace f4m_142c071c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5a0;
void FUN_141b41e60(void *object);

void FUN_142c071c0() { FUN_141b41e60(&DAT_14671e5a0); }
}   // namespace f4m_142c071c0

// @f4 0x142c071d0
namespace f4m_142c071d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e580;
void FUN_141b41e60(void *object);

void FUN_142c071d0() { FUN_141b41e60(&DAT_14671e580); }
}   // namespace f4m_142c071d0

// @f4 0x142c071e0
namespace f4m_142c071e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e598;
void FUN_141b41e60(void *object);

void FUN_142c071e0() { FUN_141b41e60(&DAT_14671e598); }
}   // namespace f4m_142c071e0

// @f4 0x142c071f0
namespace f4m_142c071f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e590;
void FUN_141b41e60(void *object);

void FUN_142c071f0() { FUN_141b41e60(&DAT_14671e590); }
}   // namespace f4m_142c071f0

// @f4 0x142c07200
namespace f4m_142c07200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e588;
void FUN_141b41e60(void *object);

void FUN_142c07200() { FUN_141b41e60(&DAT_14671e588); }
}   // namespace f4m_142c07200

// @f4 0x142c07210
namespace f4m_142c07210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5f8;
void FUN_1426f0960(void *object);

void FUN_142c07210() { FUN_1426f0960(&DAT_14671e5f8); }
}   // namespace f4m_142c07210

// @f4 0x142c07220
namespace f4m_142c07220 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Shared_FUN_142718050
{
public:
    ~Shared_FUN_142718050() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;     // 0x00
};

extern Shared_FUN_142718050* DAT_14671e5f0;

void FUN_142c07220()
{
    Shared_FUN_142718050* p = DAT_14671e5f0;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
}
}   // namespace f4m_142c07220

// @f4 0x142c07280
namespace f4m_142c07280 {
struct ScriptObject;
struct MemoryManager;

extern ScriptObject* DAT_14671e5e0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

uint32_t FUN_1426ed210(ScriptObject* object);
void FUN_1426ebfa0(ScriptObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

void FUN_142c07280()
{
    ScriptObject* object = DAT_14671e5e0;
    if (object && FUN_1426ed210(object) == 0)
    {
        FUN_1426ebfa0(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_142c07280

// @f4 0x142c072e0
namespace f4m_142c072e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
struct Shared_142c072e0 {
    long references;  // 00
};
extern Shared_142c072e0* DAT_14671e5e8;
void FUN_14271b7e0(Shared_142c072e0* object);

// Drops the reference held at 0x14671e5e8; on the last one destroys the object (FUN_14271b7e0) and frees it on the engine heap.
void FUN_142c072e0()
{
    Shared_142c072e0* object = DAT_14671e5e8;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        FUN_14271b7e0(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142c072e0

// @f4 0x142c07340
namespace f4m_142c07340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5d0;
void FUN_141b41e60(void *object);

void FUN_142c07340() { FUN_141b41e60(&DAT_14671e5d0); }
}   // namespace f4m_142c07340

// @f4 0x142c07350
namespace f4m_142c07350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5b0;
void FUN_141b41e60(void *object);

void FUN_142c07350() { FUN_141b41e60(&DAT_14671e5b0); }
}   // namespace f4m_142c07350

// @f4 0x142c07360
namespace f4m_142c07360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5d8;
void FUN_141b41e60(void *object);

void FUN_142c07360() { FUN_141b41e60(&DAT_14671e5d8); }
}   // namespace f4m_142c07360

// @f4 0x142c07370
namespace f4m_142c07370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5c8;
void FUN_141b41e60(void *object);

void FUN_142c07370() { FUN_141b41e60(&DAT_14671e5c8); }
}   // namespace f4m_142c07370

// @f4 0x142c07380
namespace f4m_142c07380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5c0;
void FUN_141b41e60(void *object);

void FUN_142c07380() { FUN_141b41e60(&DAT_14671e5c0); }
}   // namespace f4m_142c07380

// @f4 0x142c07390
namespace f4m_142c07390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e5b8;
void FUN_141b41e60(void *object);

void FUN_142c07390() { FUN_141b41e60(&DAT_14671e5b8); }
}   // namespace f4m_142c07390

// @f4 0x142c073a0
namespace f4m_142c073a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e628;
void FUN_141b41e60(void *object);

void FUN_142c073a0() { FUN_141b41e60(&DAT_14671e628); }
}   // namespace f4m_142c073a0

// @f4 0x142c073b0
namespace f4m_142c073b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e608;
void FUN_141b41e60(void *object);

void FUN_142c073b0() { FUN_141b41e60(&DAT_14671e608); }
}   // namespace f4m_142c073b0

// @f4 0x142c073c0
namespace f4m_142c073c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e620;
void FUN_141b41e60(void *object);

void FUN_142c073c0() { FUN_141b41e60(&DAT_14671e620); }
}   // namespace f4m_142c073c0

// @f4 0x142c073d0
namespace f4m_142c073d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e618;
void FUN_141b41e60(void *object);

void FUN_142c073d0() { FUN_141b41e60(&DAT_14671e618); }
}   // namespace f4m_142c073d0

// @f4 0x142c073e0
namespace f4m_142c073e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e610;
void FUN_141b41e60(void *object);

void FUN_142c073e0() { FUN_141b41e60(&DAT_14671e610); }
}   // namespace f4m_142c073e0

// @f4 0x142c073f0
namespace f4m_142c073f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e650;
void FUN_141b41e60(void *object);

void FUN_142c073f0() { FUN_141b41e60(&DAT_14671e650); }
}   // namespace f4m_142c073f0

// @f4 0x142c07400
namespace f4m_142c07400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e630;
void FUN_141b41e60(void *object);

void FUN_142c07400() { FUN_141b41e60(&DAT_14671e630); }
}   // namespace f4m_142c07400

// @f4 0x142c07410
namespace f4m_142c07410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e648;
void FUN_141b41e60(void *object);

void FUN_142c07410() { FUN_141b41e60(&DAT_14671e648); }
}   // namespace f4m_142c07410

// @f4 0x142c07420
namespace f4m_142c07420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e640;
void FUN_141b41e60(void *object);

void FUN_142c07420() { FUN_141b41e60(&DAT_14671e640); }
}   // namespace f4m_142c07420

// @f4 0x142c07430
namespace f4m_142c07430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e638;
void FUN_141b41e60(void *object);

void FUN_142c07430() { FUN_141b41e60(&DAT_14671e638); }
}   // namespace f4m_142c07430

// @f4 0x142c07440
namespace f4m_142c07440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e678;
void FUN_141b41e60(void *object);

void FUN_142c07440() { FUN_141b41e60(&DAT_14671e678); }
}   // namespace f4m_142c07440

// @f4 0x142c07450
namespace f4m_142c07450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e658;
void FUN_141b41e60(void *object);

void FUN_142c07450() { FUN_141b41e60(&DAT_14671e658); }
}   // namespace f4m_142c07450

// @f4 0x142c07460
namespace f4m_142c07460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e670;
void FUN_141b41e60(void *object);

void FUN_142c07460() { FUN_141b41e60(&DAT_14671e670); }
}   // namespace f4m_142c07460

// @f4 0x142c07470
namespace f4m_142c07470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e668;
void FUN_141b41e60(void *object);

void FUN_142c07470() { FUN_141b41e60(&DAT_14671e668); }
}   // namespace f4m_142c07470

// @f4 0x142c07480
namespace f4m_142c07480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e660;
void FUN_141b41e60(void *object);

void FUN_142c07480() { FUN_141b41e60(&DAT_14671e660); }
}   // namespace f4m_142c07480

// @f4 0x142c07490
namespace f4m_142c07490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6a0;
void FUN_141b41e60(void *object);

void FUN_142c07490() { FUN_141b41e60(&DAT_14671e6a0); }
}   // namespace f4m_142c07490

// @f4 0x142c074a0
namespace f4m_142c074a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e680;
void FUN_141b41e60(void *object);

void FUN_142c074a0() { FUN_141b41e60(&DAT_14671e680); }
}   // namespace f4m_142c074a0

// @f4 0x142c074b0
namespace f4m_142c074b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e698;
void FUN_141b41e60(void *object);

void FUN_142c074b0() { FUN_141b41e60(&DAT_14671e698); }
}   // namespace f4m_142c074b0

// @f4 0x142c074c0
namespace f4m_142c074c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e690;
void FUN_141b41e60(void *object);

void FUN_142c074c0() { FUN_141b41e60(&DAT_14671e690); }
}   // namespace f4m_142c074c0

// @f4 0x142c074d0
namespace f4m_142c074d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e688;
void FUN_141b41e60(void *object);

void FUN_142c074d0() { FUN_141b41e60(&DAT_14671e688); }
}   // namespace f4m_142c074d0

// @f4 0x142c074e0
namespace f4m_142c074e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6e8;
void FUN_141b41e60(void *object);

void FUN_142c074e0() { FUN_141b41e60(&DAT_14671e6e8); }
}   // namespace f4m_142c074e0

// @f4 0x142c074f0
namespace f4m_142c074f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6c8;
void FUN_141b41e60(void *object);

void FUN_142c074f0() { FUN_141b41e60(&DAT_14671e6c8); }
}   // namespace f4m_142c074f0

// @f4 0x142c07500
namespace f4m_142c07500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6d0;
void FUN_141b41e60(void *object);

void FUN_142c07500() { FUN_141b41e60(&DAT_14671e6d0); }
}   // namespace f4m_142c07500

// @f4 0x142c07510
namespace f4m_142c07510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6a8;
void FUN_141b41e60(void *object);

void FUN_142c07510() { FUN_141b41e60(&DAT_14671e6a8); }
}   // namespace f4m_142c07510

// @f4 0x142c07520
namespace f4m_142c07520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6d8;
void FUN_141b41e60(void *object);

void FUN_142c07520() { FUN_141b41e60(&DAT_14671e6d8); }
}   // namespace f4m_142c07520

// @f4 0x142c07530
namespace f4m_142c07530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6c0;
void FUN_141b41e60(void *object);

void FUN_142c07530() { FUN_141b41e60(&DAT_14671e6c0); }
}   // namespace f4m_142c07530

// @f4 0x142c07540
namespace f4m_142c07540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6b8;
void FUN_141b41e60(void *object);

void FUN_142c07540() { FUN_141b41e60(&DAT_14671e6b8); }
}   // namespace f4m_142c07540

// @f4 0x142c07550
namespace f4m_142c07550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e6b0;
void FUN_141b41e60(void *object);

void FUN_142c07550() { FUN_141b41e60(&DAT_14671e6b0); }
}   // namespace f4m_142c07550

// @f4 0x142c07560
namespace f4m_142c07560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e720;
void FUN_141b41e60(void *object);

void FUN_142c07560() { FUN_141b41e60(&DAT_14671e720); }
}   // namespace f4m_142c07560

// @f4 0x142c07570
namespace f4m_142c07570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e728;
void FUN_141b41e60(void *object);

void FUN_142c07570() { FUN_141b41e60(&DAT_14671e728); }
}   // namespace f4m_142c07570

// @f4 0x142c07580
namespace f4m_142c07580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e700;
void FUN_141b41e60(void *object);

void FUN_142c07580() { FUN_141b41e60(&DAT_14671e700); }
}   // namespace f4m_142c07580

// @f4 0x142c07590
namespace f4m_142c07590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e738;
void FUN_141b41e60(void *object);

void FUN_142c07590() { FUN_141b41e60(&DAT_14671e738); }
}   // namespace f4m_142c07590

// @f4 0x142c075a0
namespace f4m_142c075a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e748;
void FUN_141b41e60(void *object);

void FUN_142c075a0() { FUN_141b41e60(&DAT_14671e748); }
}   // namespace f4m_142c075a0

// @f4 0x142c075b0
namespace f4m_142c075b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e730;
void FUN_141b41e60(void *object);

void FUN_142c075b0() { FUN_141b41e60(&DAT_14671e730); }
}   // namespace f4m_142c075b0

// @f4 0x142c075c0
namespace f4m_142c075c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e750;
void FUN_141b41e60(void *object);

void FUN_142c075c0() { FUN_141b41e60(&DAT_14671e750); }
}   // namespace f4m_142c075c0

// @f4 0x142c075d0
namespace f4m_142c075d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e718;
void FUN_141b41e60(void *object);

void FUN_142c075d0() { FUN_141b41e60(&DAT_14671e718); }
}   // namespace f4m_142c075d0

// @f4 0x142c075e0
namespace f4m_142c075e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e710;
void FUN_141b41e60(void *object);

void FUN_142c075e0() { FUN_141b41e60(&DAT_14671e710); }
}   // namespace f4m_142c075e0

// @f4 0x142c075f0
namespace f4m_142c075f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e708;
void FUN_141b41e60(void *object);

void FUN_142c075f0() { FUN_141b41e60(&DAT_14671e708); }
}   // namespace f4m_142c075f0

// @f4 0x142c07600
namespace f4m_142c07600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e740;
void FUN_141b41e60(void *object);

void FUN_142c07600() { FUN_141b41e60(&DAT_14671e740); }
}   // namespace f4m_142c07600

// @f4 0x142c07610
namespace f4m_142c07610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e798;
void FUN_141b41e60(void *object);

void FUN_142c07610() { FUN_141b41e60(&DAT_14671e798); }
}   // namespace f4m_142c07610

// @f4 0x142c07620
namespace f4m_142c07620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e778;
void FUN_141b41e60(void *object);

void FUN_142c07620() { FUN_141b41e60(&DAT_14671e778); }
}   // namespace f4m_142c07620

// @f4 0x142c07630
namespace f4m_142c07630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7f8;
void FUN_141b41e60(void *object);

void FUN_142c07630() { FUN_141b41e60(&DAT_14671e7f8); }
}   // namespace f4m_142c07630

// @f4 0x142c07640
namespace f4m_142c07640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7e8;
void FUN_141b41e60(void *object);

void FUN_142c07640() { FUN_141b41e60(&DAT_14671e7e8); }
}   // namespace f4m_142c07640

// @f4 0x142c07650
namespace f4m_142c07650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7f0;
void FUN_141b41e60(void *object);

void FUN_142c07650() { FUN_141b41e60(&DAT_14671e7f0); }
}   // namespace f4m_142c07650

// @f4 0x142c07660
namespace f4m_142c07660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7a0;
void FUN_141b41e60(void *object);

void FUN_142c07660() { FUN_141b41e60(&DAT_14671e7a0); }
}   // namespace f4m_142c07660

// @f4 0x142c07670
namespace f4m_142c07670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7a8;
void FUN_141b41e60(void *object);

void FUN_142c07670() { FUN_141b41e60(&DAT_14671e7a8); }
}   // namespace f4m_142c07670

// @f4 0x142c07680
namespace f4m_142c07680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7b0;
void FUN_141b41e60(void *object);

void FUN_142c07680() { FUN_141b41e60(&DAT_14671e7b0); }
}   // namespace f4m_142c07680

// @f4 0x142c07690
namespace f4m_142c07690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7b8;
void FUN_141b41e60(void *object);

void FUN_142c07690() { FUN_141b41e60(&DAT_14671e7b8); }
}   // namespace f4m_142c07690

// @f4 0x142c076a0
namespace f4m_142c076a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7c0;
void FUN_141b41e60(void *object);

void FUN_142c076a0() { FUN_141b41e60(&DAT_14671e7c0); }
}   // namespace f4m_142c076a0

// @f4 0x142c076b0
namespace f4m_142c076b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7c8;
void FUN_141b41e60(void *object);

void FUN_142c076b0() { FUN_141b41e60(&DAT_14671e7c8); }
}   // namespace f4m_142c076b0

// @f4 0x142c076c0
namespace f4m_142c076c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7d0;
void FUN_141b41e60(void *object);

void FUN_142c076c0() { FUN_141b41e60(&DAT_14671e7d0); }
}   // namespace f4m_142c076c0

// @f4 0x142c076d0
namespace f4m_142c076d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7d8;
void FUN_141b41e60(void *object);

void FUN_142c076d0() { FUN_141b41e60(&DAT_14671e7d8); }
}   // namespace f4m_142c076d0

// @f4 0x142c076e0
namespace f4m_142c076e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e7e0;
void FUN_141b41e60(void *object);

void FUN_142c076e0() { FUN_141b41e60(&DAT_14671e7e0); }
}   // namespace f4m_142c076e0

// @f4 0x142c076f0
namespace f4m_142c076f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e790;
void FUN_141b41e60(void *object);

void FUN_142c076f0() { FUN_141b41e60(&DAT_14671e790); }
}   // namespace f4m_142c076f0

// @f4 0x142c07700
namespace f4m_142c07700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e788;
void FUN_141b41e60(void *object);

void FUN_142c07700() { FUN_141b41e60(&DAT_14671e788); }
}   // namespace f4m_142c07700

// @f4 0x142c07710
namespace f4m_142c07710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e780;
void FUN_141b41e60(void *object);

void FUN_142c07710() { FUN_141b41e60(&DAT_14671e780); }
}   // namespace f4m_142c07710

// @f4 0x142c07720
namespace f4m_142c07720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e830;
void FUN_141b41e60(void *object);

void FUN_142c07720() { FUN_141b41e60(&DAT_14671e830); }
}   // namespace f4m_142c07720

// @f4 0x142c07730
namespace f4m_142c07730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e820;
void FUN_141b41e60(void *object);

void FUN_142c07730() { FUN_141b41e60(&DAT_14671e820); }
}   // namespace f4m_142c07730

// @f4 0x142c07740
namespace f4m_142c07740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e878;
void FUN_141b41e60(void *object);

void FUN_142c07740() { FUN_141b41e60(&DAT_14671e878); }
}   // namespace f4m_142c07740

// @f4 0x142c07750
namespace f4m_142c07750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e870;
void FUN_141b41e60(void *object);

void FUN_142c07750() { FUN_141b41e60(&DAT_14671e870); }
}   // namespace f4m_142c07750

// @f4 0x142c07760
namespace f4m_142c07760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e800;
void FUN_141b41e60(void *object);

void FUN_142c07760() { FUN_141b41e60(&DAT_14671e800); }
}   // namespace f4m_142c07760

// @f4 0x142c07770
namespace f4m_142c07770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e868;
void FUN_141b41e60(void *object);

void FUN_142c07770() { FUN_141b41e60(&DAT_14671e868); }
}   // namespace f4m_142c07770

// @f4 0x142c07780
namespace f4m_142c07780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e860;
void FUN_141b41e60(void *object);

void FUN_142c07780() { FUN_141b41e60(&DAT_14671e860); }
}   // namespace f4m_142c07780

// @f4 0x142c07790
namespace f4m_142c07790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e858;
void FUN_141b41e60(void *object);

void FUN_142c07790() { FUN_141b41e60(&DAT_14671e858); }
}   // namespace f4m_142c07790

// @f4 0x142c077a0
namespace f4m_142c077a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e850;
void FUN_141b41e60(void *object);

void FUN_142c077a0() { FUN_141b41e60(&DAT_14671e850); }
}   // namespace f4m_142c077a0

// @f4 0x142c077b0
namespace f4m_142c077b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e828;
void FUN_141b41e60(void *object);

void FUN_142c077b0() { FUN_141b41e60(&DAT_14671e828); }
}   // namespace f4m_142c077b0

// @f4 0x142c077c0
namespace f4m_142c077c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e838;
void FUN_141b41e60(void *object);

void FUN_142c077c0() { FUN_141b41e60(&DAT_14671e838); }
}   // namespace f4m_142c077c0

// @f4 0x142c077d0
namespace f4m_142c077d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e818;
void FUN_141b41e60(void *object);

void FUN_142c077d0() { FUN_141b41e60(&DAT_14671e818); }
}   // namespace f4m_142c077d0

// @f4 0x142c077e0
namespace f4m_142c077e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e810;
void FUN_141b41e60(void *object);

void FUN_142c077e0() { FUN_141b41e60(&DAT_14671e810); }
}   // namespace f4m_142c077e0

// @f4 0x142c077f0
namespace f4m_142c077f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e848;
void FUN_141b41e60(void *object);

void FUN_142c077f0() { FUN_141b41e60(&DAT_14671e848); }
}   // namespace f4m_142c077f0

// @f4 0x142c07800
namespace f4m_142c07800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e840;
void FUN_141b41e60(void *object);

void FUN_142c07800() { FUN_141b41e60(&DAT_14671e840); }
}   // namespace f4m_142c07800

// @f4 0x142c07810
namespace f4m_142c07810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e808;
void FUN_141b41e60(void *object);

void FUN_142c07810() { FUN_141b41e60(&DAT_14671e808); }
}   // namespace f4m_142c07810

// @f4 0x142c07820
namespace f4m_142c07820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e888;
void FUN_141b41e60(void *object);

void FUN_142c07820() { FUN_141b41e60(&DAT_14671e888); }
}   // namespace f4m_142c07820

// @f4 0x142c07830
namespace f4m_142c07830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e880;
void FUN_141b41e60(void *object);

void FUN_142c07830() { FUN_141b41e60(&DAT_14671e880); }
}   // namespace f4m_142c07830

// @f4 0x142c07840
namespace f4m_142c07840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8b0;
void FUN_141b41e60(void *object);

void FUN_142c07840() { FUN_141b41e60(&DAT_14671e8b0); }
}   // namespace f4m_142c07840

// @f4 0x142c07850
namespace f4m_142c07850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e890;
void FUN_141b41e60(void *object);

void FUN_142c07850() { FUN_141b41e60(&DAT_14671e890); }
}   // namespace f4m_142c07850

// @f4 0x142c07860
namespace f4m_142c07860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8a8;
void FUN_141b41e60(void *object);

void FUN_142c07860() { FUN_141b41e60(&DAT_14671e8a8); }
}   // namespace f4m_142c07860

// @f4 0x142c07870
namespace f4m_142c07870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8a0;
void FUN_141b41e60(void *object);

void FUN_142c07870() { FUN_141b41e60(&DAT_14671e8a0); }
}   // namespace f4m_142c07870

// @f4 0x142c07880
namespace f4m_142c07880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e898;
void FUN_141b41e60(void *object);

void FUN_142c07880() { FUN_141b41e60(&DAT_14671e898); }
}   // namespace f4m_142c07880

// @f4 0x142c07890
namespace f4m_142c07890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8e0;
void FUN_141b41e60(void *object);

void FUN_142c07890() { FUN_141b41e60(&DAT_14671e8e0); }
}   // namespace f4m_142c07890

// @f4 0x142c078a0
namespace f4m_142c078a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8c0;
void FUN_141b41e60(void *object);

void FUN_142c078a0() { FUN_141b41e60(&DAT_14671e8c0); }
}   // namespace f4m_142c078a0

// @f4 0x142c078b0
namespace f4m_142c078b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8d8;
void FUN_141b41e60(void *object);

void FUN_142c078b0() { FUN_141b41e60(&DAT_14671e8d8); }
}   // namespace f4m_142c078b0

// @f4 0x142c078c0
namespace f4m_142c078c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8d0;
void FUN_141b41e60(void *object);

void FUN_142c078c0() { FUN_141b41e60(&DAT_14671e8d0); }
}   // namespace f4m_142c078c0

// @f4 0x142c078d0
namespace f4m_142c078d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8c8;
void FUN_141b41e60(void *object);

void FUN_142c078d0() { FUN_141b41e60(&DAT_14671e8c8); }
}   // namespace f4m_142c078d0

// @f4 0x142c078e0
namespace f4m_142c078e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e908;
void FUN_141b41e60(void *object);

void FUN_142c078e0() { FUN_141b41e60(&DAT_14671e908); }
}   // namespace f4m_142c078e0

// @f4 0x142c078f0
namespace f4m_142c078f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8e8;
void FUN_141b41e60(void *object);

void FUN_142c078f0() { FUN_141b41e60(&DAT_14671e8e8); }
}   // namespace f4m_142c078f0

// @f4 0x142c07900
namespace f4m_142c07900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e900;
void FUN_141b41e60(void *object);

void FUN_142c07900() { FUN_141b41e60(&DAT_14671e900); }
}   // namespace f4m_142c07900

// @f4 0x142c07910
namespace f4m_142c07910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8f8;
void FUN_141b41e60(void *object);

void FUN_142c07910() { FUN_141b41e60(&DAT_14671e8f8); }
}   // namespace f4m_142c07910

// @f4 0x142c07920
namespace f4m_142c07920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e8f0;
void FUN_141b41e60(void *object);

void FUN_142c07920() { FUN_141b41e60(&DAT_14671e8f0); }
}   // namespace f4m_142c07920

// @f4 0x142c07930
namespace f4m_142c07930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e940;
void FUN_141b41e60(void *object);

void FUN_142c07930() { FUN_141b41e60(&DAT_14671e940); }
}   // namespace f4m_142c07930

// @f4 0x142c07940
namespace f4m_142c07940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e920;
void FUN_141b41e60(void *object);

void FUN_142c07940() { FUN_141b41e60(&DAT_14671e920); }
}   // namespace f4m_142c07940

// @f4 0x142c07950
namespace f4m_142c07950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e938;
void FUN_141b41e60(void *object);

void FUN_142c07950() { FUN_141b41e60(&DAT_14671e938); }
}   // namespace f4m_142c07950

// @f4 0x142c07960
namespace f4m_142c07960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e930;
void FUN_141b41e60(void *object);

void FUN_142c07960() { FUN_141b41e60(&DAT_14671e930); }
}   // namespace f4m_142c07960

// @f4 0x142c07970
namespace f4m_142c07970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e928;
void FUN_141b41e60(void *object);

void FUN_142c07970() { FUN_141b41e60(&DAT_14671e928); }
}   // namespace f4m_142c07970

// @f4 0x142c07980
namespace f4m_142c07980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e968;
void FUN_141b41e60(void *object);

void FUN_142c07980() { FUN_141b41e60(&DAT_14671e968); }
}   // namespace f4m_142c07980

// @f4 0x142c07990
namespace f4m_142c07990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e948;
void FUN_141b41e60(void *object);

void FUN_142c07990() { FUN_141b41e60(&DAT_14671e948); }
}   // namespace f4m_142c07990

// @f4 0x142c079a0
namespace f4m_142c079a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e970;
void FUN_141b41e60(void *object);

void FUN_142c079a0() { FUN_141b41e60(&DAT_14671e970); }
}   // namespace f4m_142c079a0

// @f4 0x142c079b0
namespace f4m_142c079b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e960;
void FUN_141b41e60(void *object);

void FUN_142c079b0() { FUN_141b41e60(&DAT_14671e960); }
}   // namespace f4m_142c079b0

// @f4 0x142c079c0
namespace f4m_142c079c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e958;
void FUN_141b41e60(void *object);

void FUN_142c079c0() { FUN_141b41e60(&DAT_14671e958); }
}   // namespace f4m_142c079c0

// @f4 0x142c079d0
namespace f4m_142c079d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e950;
void FUN_141b41e60(void *object);

void FUN_142c079d0() { FUN_141b41e60(&DAT_14671e950); }
}   // namespace f4m_142c079d0

// @f4 0x142c079e0
namespace f4m_142c079e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e988;
void FUN_141b41e60(void *object);

void FUN_142c079e0() { FUN_141b41e60(&DAT_14671e988); }
}   // namespace f4m_142c079e0

// @f4 0x142c079f0
namespace f4m_142c079f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e978;
void FUN_141b41e60(void *object);

void FUN_142c079f0() { FUN_141b41e60(&DAT_14671e978); }
}   // namespace f4m_142c079f0

// @f4 0x142c07a00
namespace f4m_142c07a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e980;
void FUN_141b41e60(void *object);

void FUN_142c07a00() { FUN_141b41e60(&DAT_14671e980); }
}   // namespace f4m_142c07a00

// @f4 0x142c07a40
namespace f4m_142c07a40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea18;
void FUN_141b41e60(void *object);

void FUN_142c07a40() { FUN_141b41e60(&DAT_14671ea18); }
}   // namespace f4m_142c07a40

// @f4 0x142c07a50
namespace f4m_142c07a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671e9f8;
void FUN_141b41e60(void *object);

void FUN_142c07a50() { FUN_141b41e60(&DAT_14671e9f8); }
}   // namespace f4m_142c07a50

// @f4 0x142c07a60
namespace f4m_142c07a60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea20;
void FUN_141b41e60(void *object);

void FUN_142c07a60() { FUN_141b41e60(&DAT_14671ea20); }
}   // namespace f4m_142c07a60

// @f4 0x142c07a70
namespace f4m_142c07a70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea10;
void FUN_141b41e60(void *object);

void FUN_142c07a70() { FUN_141b41e60(&DAT_14671ea10); }
}   // namespace f4m_142c07a70

// @f4 0x142c07a80
namespace f4m_142c07a80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea08;
void FUN_141b41e60(void *object);

void FUN_142c07a80() { FUN_141b41e60(&DAT_14671ea08); }
}   // namespace f4m_142c07a80

// @f4 0x142c07a90
namespace f4m_142c07a90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea00;
void FUN_141b41e60(void *object);

void FUN_142c07a90() { FUN_141b41e60(&DAT_14671ea00); }
}   // namespace f4m_142c07a90

// @f4 0x142c07aa0
namespace f4m_142c07aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea70;
void FUN_141b41e60(void *object);

void FUN_142c07aa0() { FUN_141b41e60(&DAT_14671ea70); }
}   // namespace f4m_142c07aa0

// @f4 0x142c07ab0
namespace f4m_142c07ab0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea80;
void FUN_141b41e60(void *object);

void FUN_142c07ab0() { FUN_141b41e60(&DAT_14671ea80); }
}   // namespace f4m_142c07ab0

// @f4 0x142c07ac0
namespace f4m_142c07ac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea50;
void FUN_141b41e60(void *object);

void FUN_142c07ac0() { FUN_141b41e60(&DAT_14671ea50); }
}   // namespace f4m_142c07ac0

// @f4 0x142c07ad0
namespace f4m_142c07ad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea78;
void FUN_141b41e60(void *object);

void FUN_142c07ad0() { FUN_141b41e60(&DAT_14671ea78); }
}   // namespace f4m_142c07ad0

// @f4 0x142c07ae0
namespace f4m_142c07ae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea68;
void FUN_141b41e60(void *object);

void FUN_142c07ae0() { FUN_141b41e60(&DAT_14671ea68); }
}   // namespace f4m_142c07ae0

// @f4 0x142c07af0
namespace f4m_142c07af0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea60;
void FUN_141b41e60(void *object);

void FUN_142c07af0() { FUN_141b41e60(&DAT_14671ea60); }
}   // namespace f4m_142c07af0

// @f4 0x142c07b00
namespace f4m_142c07b00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea58;
void FUN_141b41e60(void *object);

void FUN_142c07b00() { FUN_141b41e60(&DAT_14671ea58); }
}   // namespace f4m_142c07b00

// @f4 0x142c07b10
namespace f4m_142c07b10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eaa8;
void FUN_141b41e60(void *object);

void FUN_142c07b10() { FUN_141b41e60(&DAT_14671eaa8); }
}   // namespace f4m_142c07b10

// @f4 0x142c07b20
namespace f4m_142c07b20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea88;
void FUN_141b41e60(void *object);

void FUN_142c07b20() { FUN_141b41e60(&DAT_14671ea88); }
}   // namespace f4m_142c07b20

// @f4 0x142c07b30
namespace f4m_142c07b30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eaa0;
void FUN_141b41e60(void *object);

void FUN_142c07b30() { FUN_141b41e60(&DAT_14671eaa0); }
}   // namespace f4m_142c07b30

// @f4 0x142c07b40
namespace f4m_142c07b40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea98;
void FUN_141b41e60(void *object);

void FUN_142c07b40() { FUN_141b41e60(&DAT_14671ea98); }
}   // namespace f4m_142c07b40

// @f4 0x142c07b50
namespace f4m_142c07b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ea90;
void FUN_141b41e60(void *object);

void FUN_142c07b50() { FUN_141b41e60(&DAT_14671ea90); }
}   // namespace f4m_142c07b50

// @f4 0x142c07b90
namespace f4m_142c07b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ead8;
void FUN_141b41e60(void *object);

void FUN_142c07b90() { FUN_141b41e60(&DAT_14671ead8); }
}   // namespace f4m_142c07b90

// @f4 0x142c07ba0
namespace f4m_142c07ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eab8;
void FUN_141b41e60(void *object);

void FUN_142c07ba0() { FUN_141b41e60(&DAT_14671eab8); }
}   // namespace f4m_142c07ba0

// @f4 0x142c07bb0
namespace f4m_142c07bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ead0;
void FUN_141b41e60(void *object);

void FUN_142c07bb0() { FUN_141b41e60(&DAT_14671ead0); }
}   // namespace f4m_142c07bb0

// @f4 0x142c07bc0
namespace f4m_142c07bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eac8;
void FUN_141b41e60(void *object);

void FUN_142c07bc0() { FUN_141b41e60(&DAT_14671eac8); }
}   // namespace f4m_142c07bc0

// @f4 0x142c07bd0
namespace f4m_142c07bd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eac0;
void FUN_141b41e60(void *object);

void FUN_142c07bd0() { FUN_141b41e60(&DAT_14671eac0); }
}   // namespace f4m_142c07bd0

// @f4 0x142c07be0
namespace f4m_142c07be0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb10;
void FUN_141b41e60(void *object);

void FUN_142c07be0() { FUN_141b41e60(&DAT_14671eb10); }
}   // namespace f4m_142c07be0

// @f4 0x142c07bf0
namespace f4m_142c07bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eaf0;
void FUN_141b41e60(void *object);

void FUN_142c07bf0() { FUN_141b41e60(&DAT_14671eaf0); }
}   // namespace f4m_142c07bf0

// @f4 0x142c07c00
namespace f4m_142c07c00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb08;
void FUN_141b41e60(void *object);

void FUN_142c07c00() { FUN_141b41e60(&DAT_14671eb08); }
}   // namespace f4m_142c07c00

// @f4 0x142c07c10
namespace f4m_142c07c10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb00;
void FUN_141b41e60(void *object);

void FUN_142c07c10() { FUN_141b41e60(&DAT_14671eb00); }
}   // namespace f4m_142c07c10

// @f4 0x142c07c20
namespace f4m_142c07c20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eaf8;
void FUN_141b41e60(void *object);

void FUN_142c07c20() { FUN_141b41e60(&DAT_14671eaf8); }
}   // namespace f4m_142c07c20

// @f4 0x142c07c30
namespace f4m_142c07c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb38;
void FUN_141b41e60(void *object);

void FUN_142c07c30() { FUN_141b41e60(&DAT_14671eb38); }
}   // namespace f4m_142c07c30

// @f4 0x142c07c40
namespace f4m_142c07c40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb18;
void FUN_141b41e60(void *object);

void FUN_142c07c40() { FUN_141b41e60(&DAT_14671eb18); }
}   // namespace f4m_142c07c40

// @f4 0x142c07c50
namespace f4m_142c07c50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb30;
void FUN_141b41e60(void *object);

void FUN_142c07c50() { FUN_141b41e60(&DAT_14671eb30); }
}   // namespace f4m_142c07c50

// @f4 0x142c07c60
namespace f4m_142c07c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb28;
void FUN_141b41e60(void *object);

void FUN_142c07c60() { FUN_141b41e60(&DAT_14671eb28); }
}   // namespace f4m_142c07c60

// @f4 0x142c07c70
namespace f4m_142c07c70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb20;
void FUN_141b41e60(void *object);

void FUN_142c07c70() { FUN_141b41e60(&DAT_14671eb20); }
}   // namespace f4m_142c07c70

// @f4 0x142c07c80
namespace f4m_142c07c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb60;
void FUN_141b41e60(void *object);

void FUN_142c07c80() { FUN_141b41e60(&DAT_14671eb60); }
}   // namespace f4m_142c07c80

// @f4 0x142c07c90
namespace f4m_142c07c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb40;
void FUN_141b41e60(void *object);

void FUN_142c07c90() { FUN_141b41e60(&DAT_14671eb40); }
}   // namespace f4m_142c07c90

// @f4 0x142c07ca0
namespace f4m_142c07ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb58;
void FUN_141b41e60(void *object);

void FUN_142c07ca0() { FUN_141b41e60(&DAT_14671eb58); }
}   // namespace f4m_142c07ca0

// @f4 0x142c07cb0
namespace f4m_142c07cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb50;
void FUN_141b41e60(void *object);

void FUN_142c07cb0() { FUN_141b41e60(&DAT_14671eb50); }
}   // namespace f4m_142c07cb0

// @f4 0x142c07cc0
namespace f4m_142c07cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb48;
void FUN_141b41e60(void *object);

void FUN_142c07cc0() { FUN_141b41e60(&DAT_14671eb48); }
}   // namespace f4m_142c07cc0

// @f4 0x142c07cd0
namespace f4m_142c07cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb88;
void FUN_141b41e60(void *object);

void FUN_142c07cd0() { FUN_141b41e60(&DAT_14671eb88); }
}   // namespace f4m_142c07cd0

// @f4 0x142c07ce0
namespace f4m_142c07ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb68;
void FUN_141b41e60(void *object);

void FUN_142c07ce0() { FUN_141b41e60(&DAT_14671eb68); }
}   // namespace f4m_142c07ce0

// @f4 0x142c07cf0
namespace f4m_142c07cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb80;
void FUN_141b41e60(void *object);

void FUN_142c07cf0() { FUN_141b41e60(&DAT_14671eb80); }
}   // namespace f4m_142c07cf0

// @f4 0x142c07d00
namespace f4m_142c07d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb78;
void FUN_141b41e60(void *object);

void FUN_142c07d00() { FUN_141b41e60(&DAT_14671eb78); }
}   // namespace f4m_142c07d00

// @f4 0x142c07d10
namespace f4m_142c07d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb70;
void FUN_141b41e60(void *object);

void FUN_142c07d10() { FUN_141b41e60(&DAT_14671eb70); }
}   // namespace f4m_142c07d10

// @f4 0x142c07d20
namespace f4m_142c07d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebb8;
void FUN_141b41e60(void *object);

void FUN_142c07d20() { FUN_141b41e60(&DAT_14671ebb8); }
}   // namespace f4m_142c07d20

// @f4 0x142c07d30
namespace f4m_142c07d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebe0;
void FUN_141b41e60(void *object);

void FUN_142c07d30() { FUN_141b41e60(&DAT_14671ebe0); }
}   // namespace f4m_142c07d30

// @f4 0x142c07d40
namespace f4m_142c07d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eb98;
void FUN_141b41e60(void *object);

void FUN_142c07d40() { FUN_141b41e60(&DAT_14671eb98); }
}   // namespace f4m_142c07d40

// @f4 0x142c07d50
namespace f4m_142c07d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebd8;
void FUN_141b41e60(void *object);

void FUN_142c07d50() { FUN_141b41e60(&DAT_14671ebd8); }
}   // namespace f4m_142c07d50

// @f4 0x142c07d60
namespace f4m_142c07d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebd0;
void FUN_141b41e60(void *object);

void FUN_142c07d60() { FUN_141b41e60(&DAT_14671ebd0); }
}   // namespace f4m_142c07d60

// @f4 0x142c07d70
namespace f4m_142c07d70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebc0;
void FUN_141b41e60(void *object);

void FUN_142c07d70() { FUN_141b41e60(&DAT_14671ebc0); }
}   // namespace f4m_142c07d70

// @f4 0x142c07d80
namespace f4m_142c07d80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebf0;
void FUN_141b41e60(void *object);

void FUN_142c07d80() { FUN_141b41e60(&DAT_14671ebf0); }
}   // namespace f4m_142c07d80

// @f4 0x142c07d90
namespace f4m_142c07d90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebb0;
void FUN_141b41e60(void *object);

void FUN_142c07d90() { FUN_141b41e60(&DAT_14671ebb0); }
}   // namespace f4m_142c07d90

// @f4 0x142c07da0
namespace f4m_142c07da0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eba8;
void FUN_141b41e60(void *object);

void FUN_142c07da0() { FUN_141b41e60(&DAT_14671eba8); }
}   // namespace f4m_142c07da0

// @f4 0x142c07db0
namespace f4m_142c07db0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebc8;
void FUN_141b41e60(void *object);

void FUN_142c07db0() { FUN_141b41e60(&DAT_14671ebc8); }
}   // namespace f4m_142c07db0

// @f4 0x142c07dc0
namespace f4m_142c07dc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671eba0;
void FUN_141b41e60(void *object);

void FUN_142c07dc0() { FUN_141b41e60(&DAT_14671eba0); }
}   // namespace f4m_142c07dc0

// @f4 0x142c07dd0
namespace f4m_142c07dd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ebe8;
void FUN_141b41e60(void *object);

void FUN_142c07dd0() { FUN_141b41e60(&DAT_14671ebe8); }
}   // namespace f4m_142c07dd0

// @f4 0x142c07de0
namespace f4m_142c07de0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec20;
void FUN_141b41e60(void *object);

void FUN_142c07de0() { FUN_141b41e60(&DAT_14671ec20); }
}   // namespace f4m_142c07de0

// @f4 0x142c07df0
namespace f4m_142c07df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec00;
void FUN_141b41e60(void *object);

void FUN_142c07df0() { FUN_141b41e60(&DAT_14671ec00); }
}   // namespace f4m_142c07df0

// @f4 0x142c07e00
namespace f4m_142c07e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec18;
void FUN_141b41e60(void *object);

void FUN_142c07e00() { FUN_141b41e60(&DAT_14671ec18); }
}   // namespace f4m_142c07e00

// @f4 0x142c07e10
namespace f4m_142c07e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec10;
void FUN_141b41e60(void *object);

void FUN_142c07e10() { FUN_141b41e60(&DAT_14671ec10); }
}   // namespace f4m_142c07e10

// @f4 0x142c07e20
namespace f4m_142c07e20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec08;
void FUN_141b41e60(void *object);

void FUN_142c07e20() { FUN_141b41e60(&DAT_14671ec08); }
}   // namespace f4m_142c07e20

// @f4 0x142c07e30
namespace f4m_142c07e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14671ec28;
void FUN_141b41e60(void *object);

void FUN_142c07e30() { FUN_141b41e60(&DAT_14671ec28); }
}   // namespace f4m_142c07e30

// @f4 0x142c07e50
namespace f4m_142c07e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c4200;
void FUN_1400ab2d0(void *object);

void FUN_142c07e50() { FUN_1400ab2d0(&DAT_1438c4200); }
}   // namespace f4m_142c07e50

// @f4 0x142c07e60
namespace f4m_142c07e60 {
struct Setting
{
    const void* const* vtable;
};

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern const void* DAT_142c4a930[];
extern Setting DAT_1438c41c8;
extern INISettingCollection* DAT_145edb528;
void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// Unregisters the static INI setting from the collection and destroys it.
void FUN_142c07e60()
{
    DAT_1438c41c8.vtable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->RemoveSetting(&DAT_1438c41c8);
    FUN_141c91ef0(&DAT_1438c41c8);
}
}   // namespace f4m_142c07e60

// @f4 0x142c07ea0
namespace f4m_142c07ea0 {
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
extern void* DAT_1438c4180;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "bPreCulledObjectsEnabled:General" (the key of the setting at DAT_1438c4180)
void DestroyINISetting_bPreCulledObjectsEnabled_General()
{
	DAT_1438c4180 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4180));
	FUN_141c91ef0(&DAT_1438c4180);
}
}   // namespace f4m_142c07ea0

// @f4 0x142c07ee0
namespace f4m_142c07ee0 {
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
extern void* DAT_1438c41e0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fAccurateOcclusionThreshold:General" (the key of the setting at DAT_1438c41e0)
void DestroyINISetting_fAccurateOcclusionThreshold_General()
{
	DAT_1438c41e0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c41e0));
	FUN_141c91ef0(&DAT_1438c41e0);
}
}   // namespace f4m_142c07ee0

// @f4 0x142c07f20
namespace f4m_142c07f20 {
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
extern void* DAT_1438c4198;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPreVisCameraBufferNear:General" (the key of the setting at DAT_1438c4198)
void DestroyINISetting_fPreVisCameraBufferNear_General()
{
	DAT_1438c4198 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c4198));
	FUN_141c91ef0(&DAT_1438c4198);
}
}   // namespace f4m_142c07f20

// @f4 0x142c07f60
namespace f4m_142c07f60 {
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
extern void* DAT_1438c41b0;
extern unsigned char DAT_142c4a930[];
void FUN_140024120();
void FUN_141c91ef0(void* apSetting);

// src: STRING "fPreVisCameraZShift:General" (the key of the setting at DAT_1438c41b0)
void DestroyINISetting_fPreVisCameraZShift_General()
{
	DAT_1438c41b0 = DAT_142c4a930;
	FUN_140024120();
	DAT_145edb528->Remove(reinterpret_cast<Setting*>(&DAT_1438c41b0));
	FUN_141c91ef0(&DAT_1438c41b0);
}
}   // namespace f4m_142c07f60

// @f4 0x142c07fb0
namespace f4m_142c07fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c07fb0()
{
}
}   // namespace f4m_142c07fb0

// @f4 0x142c07fc0
namespace f4m_142c07fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1467218a0;
void FUN_141b41e60(void *object);

void FUN_142c07fc0() { FUN_141b41e60(&DAT_1467218a0); }
}   // namespace f4m_142c07fc0

// @f4 0x142c07fd0
namespace f4m_142c07fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c07fd0()
{
}
}   // namespace f4m_142c07fd0

// @f4 0x142c07fe0
namespace f4m_142c07fe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c07fe0()
{
}
}   // namespace f4m_142c07fe0

// @f4 0x142c07ff0
namespace f4m_142c07ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142c07ff0()
{
}
}   // namespace f4m_142c07ff0
