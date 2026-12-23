// src/f4staging/f4blk_140a50000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a53010
namespace f4m_140a53010 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a53010(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a53010

// @f4 0x140a53060
namespace f4m_140a53060 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a53060(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a53060

// @f4 0x140a530c0
namespace f4m_140a530c0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_140a3c150(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_140a530c0(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_140a3c150(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140a530c0

// @f4 0x140a53160
namespace f4m_140a53160 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x630 and the part worked on under it at +0x7f8.
struct LockedWorkOwner_630_7f8 {
    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x1c0];
    char part[8];  // 7F8
};

void FUN_140a530c0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a530c0 on the part at +0x7f8 with the argument while
// holding the object's lock.
void FUN_140a53160(LockedWorkOwner_630_7f8* owner, void* argument)
{
    BSAutoSpinLock locker(&owner->lock);
    FUN_140a530c0(owner->part, argument);
}
}   // namespace f4m_140a53160

// @f4 0x140a531e0
namespace f4m_140a531e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a56d50(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a644e0;   // the static object
extern LazyResult* DAT_145a64308;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a531e0(LazyArgument* argument)
{
    if (!DAT_145a64308) {
        DAT_145a64308 = FUN_140a56d50(&DAT_145a644e0, argument);
    }
}
}   // namespace f4m_140a531e0

// @f4 0x140a53210
namespace f4m_140a53210 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a56e00(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64400;   // the static object
extern LazyResult* DAT_145a642f8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53210(LazyArgument* argument)
{
    if (!DAT_145a642f8) {
        DAT_145a642f8 = FUN_140a56e00(&DAT_145a64400, argument);
    }
}
}   // namespace f4m_140a53210

// @f4 0x140a53240
namespace f4m_140a53240 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a56eb0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64550;   // the static object
extern LazyResult* DAT_145a64310;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53240(LazyArgument* argument)
{
    if (!DAT_145a64310) {
        DAT_145a64310 = FUN_140a56eb0(&DAT_145a64550, argument);
    }
}
}   // namespace f4m_140a53240

// @f4 0x140a53270
namespace f4m_140a53270 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a56f60(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64470;   // the static object
extern LazyResult* DAT_145a64300;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53270(LazyArgument* argument)
{
    if (!DAT_145a64300) {
        DAT_145a64300 = FUN_140a56f60(&DAT_145a64470, argument);
    }
}
}   // namespace f4m_140a53270

// @f4 0x140a532a0
namespace f4m_140a532a0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57010(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64a90;   // the static object
extern LazyResult* DAT_145a64370;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a532a0(LazyArgument* argument)
{
    if (!DAT_145a64370) {
        DAT_145a64370 = FUN_140a57010(&DAT_145a64a90, argument);
    }
}
}   // namespace f4m_140a532a0

// @f4 0x140a532d0
namespace f4m_140a532d0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a570c0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64940;   // the static object
extern LazyResult* DAT_145a64358;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a532d0(LazyArgument* argument)
{
    if (!DAT_145a64358) {
        DAT_145a64358 = FUN_140a570c0(&DAT_145a64940, argument);
    }
}
}   // namespace f4m_140a532d0

// @f4 0x140a53300
namespace f4m_140a53300 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57170(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a647f0;   // the static object
extern LazyResult* DAT_145a64340;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53300(LazyArgument* argument)
{
    if (!DAT_145a64340) {
        DAT_145a64340 = FUN_140a57170(&DAT_145a647f0, argument);
    }
}
}   // namespace f4m_140a53300

// @f4 0x140a53330
namespace f4m_140a53330 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57220(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a645c0;   // the static object
extern LazyResult* DAT_145a64318;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53330(LazyArgument* argument)
{
    if (!DAT_145a64318) {
        DAT_145a64318 = FUN_140a57220(&DAT_145a645c0, argument);
    }
}
}   // namespace f4m_140a53330

// @f4 0x140a53360
namespace f4m_140a53360 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a572d0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a649b0;   // the static object
extern LazyResult* DAT_145a64360;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53360(LazyArgument* argument)
{
    if (!DAT_145a64360) {
        DAT_145a64360 = FUN_140a572d0(&DAT_145a649b0, argument);
    }
}
}   // namespace f4m_140a53360

// @f4 0x140a53390
namespace f4m_140a53390 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57380(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a646a0;   // the static object
extern LazyResult* DAT_145a64328;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53390(LazyArgument* argument)
{
    if (!DAT_145a64328) {
        DAT_145a64328 = FUN_140a57380(&DAT_145a646a0, argument);
    }
}
}   // namespace f4m_140a53390

// @f4 0x140a533c0
namespace f4m_140a533c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57430(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a648d0;   // the static object
extern LazyResult* DAT_145a64350;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a533c0(LazyArgument* argument)
{
    if (!DAT_145a64350) {
        DAT_145a64350 = FUN_140a57430(&DAT_145a648d0, argument);
    }
}
}   // namespace f4m_140a533c0

// @f4 0x140a533f0
namespace f4m_140a533f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a574e0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64b00;   // the static object
extern LazyResult* DAT_145a64378;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a533f0(LazyArgument* argument)
{
    if (!DAT_145a64378) {
        DAT_145a64378 = FUN_140a574e0(&DAT_145a64b00, argument);
    }
}
}   // namespace f4m_140a533f0

// @f4 0x140a53420
namespace f4m_140a53420 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57590(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64a20;   // the static object
extern LazyResult* DAT_145a64368;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53420(LazyArgument* argument)
{
    if (!DAT_145a64368) {
        DAT_145a64368 = FUN_140a57590(&DAT_145a64a20, argument);
    }
}
}   // namespace f4m_140a53420

// @f4 0x140a53450
namespace f4m_140a53450 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57640(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64780;   // the static object
extern LazyResult* DAT_145a64338;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53450(LazyArgument* argument)
{
    if (!DAT_145a64338) {
        DAT_145a64338 = FUN_140a57640(&DAT_145a64780, argument);
    }
}
}   // namespace f4m_140a53450

// @f4 0x140a53480
namespace f4m_140a53480 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a576f0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64710;   // the static object
extern LazyResult* DAT_145a64330;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53480(LazyArgument* argument)
{
    if (!DAT_145a64330) {
        DAT_145a64330 = FUN_140a576f0(&DAT_145a64710, argument);
    }
}
}   // namespace f4m_140a53480

// @f4 0x140a534b0
namespace f4m_140a534b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a577a0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64b70;   // the static object
extern LazyResult* DAT_145a64380;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a534b0(LazyArgument* argument)
{
    if (!DAT_145a64380) {
        DAT_145a64380 = FUN_140a577a0(&DAT_145a64b70, argument);
    }
}
}   // namespace f4m_140a534b0

// @f4 0x140a534e0
namespace f4m_140a534e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57850(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64390;   // the static object
extern LazyResult* DAT_145a642f0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a534e0(LazyArgument* argument)
{
    if (!DAT_145a642f0) {
        DAT_145a642f0 = FUN_140a57850(&DAT_145a64390, argument);
    }
}
}   // namespace f4m_140a534e0

// @f4 0x140a53510
namespace f4m_140a53510 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a57900(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a64630;   // the static object
extern LazyResult* DAT_145a64320;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a53510(LazyArgument* argument)
{
    if (!DAT_145a64320) {
        DAT_145a64320 = FUN_140a57900(&DAT_145a64630, argument);
    }
}
}   // namespace f4m_140a53510

// @f4 0x140a53540
namespace f4m_140a53540 {
extern unsigned char DAT_145a64860[];
extern void* DAT_145a64348;
void* FUN_140a579b0(void*, void*);

void FUN_140a53540(void* apArg1)
{
    if (DAT_145a64348 == 0)
    {
        DAT_145a64348 = FUN_140a579b0(DAT_145a64860, apArg1);
    }
}
}   // namespace f4m_140a53540

// @f4 0x140a53570
namespace f4m_140a53570 {
extern unsigned char DAT_145a644e0[];
extern void* DAT_145a64308;
void* FUN_140a56d50(void*, void*);

void FUN_140a53570(void* apArg1)
{
    if (DAT_145a64308 == 0)
    {
        DAT_145a64308 = FUN_140a56d50(DAT_145a644e0, apArg1);
    }
}
}   // namespace f4m_140a53570

// @f4 0x140a535a0
namespace f4m_140a535a0 {
extern unsigned char DAT_145a64400[];
extern void* DAT_145a642f8;
void* FUN_140a56e00(void*, void*);

void FUN_140a535a0(void* apArg1)
{
    if (DAT_145a642f8 == 0)
    {
        DAT_145a642f8 = FUN_140a56e00(DAT_145a64400, apArg1);
    }
}
}   // namespace f4m_140a535a0

// @f4 0x140a535d0
namespace f4m_140a535d0 {
extern unsigned char DAT_145a64550[];
extern void* DAT_145a64310;
void* FUN_140a56eb0(void*, void*);

void FUN_140a535d0(void* apArg1)
{
    if (DAT_145a64310 == 0)
    {
        DAT_145a64310 = FUN_140a56eb0(DAT_145a64550, apArg1);
    }
}
}   // namespace f4m_140a535d0

// @f4 0x140a53600
namespace f4m_140a53600 {
extern unsigned char DAT_145a64470[];
extern void* DAT_145a64300;
void* FUN_140a56f60(void*, void*);

void FUN_140a53600(void* apArg1)
{
    if (DAT_145a64300 == 0)
    {
        DAT_145a64300 = FUN_140a56f60(DAT_145a64470, apArg1);
    }
}
}   // namespace f4m_140a53600

// @f4 0x140a53630
namespace f4m_140a53630 {
extern unsigned char DAT_145a64a90[];
extern void* DAT_145a64370;
void* FUN_140a57010(void*, void*);

void FUN_140a53630(void* apArg1)
{
    if (DAT_145a64370 == 0)
    {
        DAT_145a64370 = FUN_140a57010(DAT_145a64a90, apArg1);
    }
}
}   // namespace f4m_140a53630

// @f4 0x140a53660
namespace f4m_140a53660 {
extern unsigned char DAT_145a64940[];
extern void* DAT_145a64358;
void* FUN_140a570c0(void*, void*);

void FUN_140a53660(void* apArg1)
{
    if (DAT_145a64358 == 0)
    {
        DAT_145a64358 = FUN_140a570c0(DAT_145a64940, apArg1);
    }
}
}   // namespace f4m_140a53660

// @f4 0x140a53690
namespace f4m_140a53690 {
extern unsigned char DAT_145a647f0[];
extern void* DAT_145a64340;
void* FUN_140a57170(void*, void*);

void FUN_140a53690(void* apArg1)
{
    if (DAT_145a64340 == 0)
    {
        DAT_145a64340 = FUN_140a57170(DAT_145a647f0, apArg1);
    }
}
}   // namespace f4m_140a53690

// @f4 0x140a536c0
namespace f4m_140a536c0 {
extern unsigned char DAT_145a645c0[];
extern void* DAT_145a64318;
void* FUN_140a57220(void*, void*);

void FUN_140a536c0(void* apArg1)
{
    if (DAT_145a64318 == 0)
    {
        DAT_145a64318 = FUN_140a57220(DAT_145a645c0, apArg1);
    }
}
}   // namespace f4m_140a536c0

// @f4 0x140a536f0
namespace f4m_140a536f0 {
extern unsigned char DAT_145a649b0[];
extern void* DAT_145a64360;
void* FUN_140a572d0(void*, void*);

void FUN_140a536f0(void* apArg1)
{
    if (DAT_145a64360 == 0)
    {
        DAT_145a64360 = FUN_140a572d0(DAT_145a649b0, apArg1);
    }
}
}   // namespace f4m_140a536f0

// @f4 0x140a53720
namespace f4m_140a53720 {
extern unsigned char DAT_145a646a0[];
extern void* DAT_145a64328;
void* FUN_140a57380(void*, void*);

void FUN_140a53720(void* apArg1)
{
    if (DAT_145a64328 == 0)
    {
        DAT_145a64328 = FUN_140a57380(DAT_145a646a0, apArg1);
    }
}
}   // namespace f4m_140a53720

// @f4 0x140a53750
namespace f4m_140a53750 {
extern unsigned char DAT_145a648d0[];
extern void* DAT_145a64350;
void* FUN_140a57430(void*, void*);

void FUN_140a53750(void* apArg1)
{
    if (DAT_145a64350 == 0)
    {
        DAT_145a64350 = FUN_140a57430(DAT_145a648d0, apArg1);
    }
}
}   // namespace f4m_140a53750

// @f4 0x140a53780
namespace f4m_140a53780 {
extern unsigned char DAT_145a64b00[];
extern void* DAT_145a64378;
void* FUN_140a574e0(void*, void*);

void FUN_140a53780(void* apArg1)
{
    if (DAT_145a64378 == 0)
    {
        DAT_145a64378 = FUN_140a574e0(DAT_145a64b00, apArg1);
    }
}
}   // namespace f4m_140a53780

// @f4 0x140a537b0
namespace f4m_140a537b0 {
extern unsigned char DAT_145a64a20[];
extern void* DAT_145a64368;
void* FUN_140a57590(void*, void*);

void FUN_140a537b0(void* apArg1)
{
    if (DAT_145a64368 == 0)
    {
        DAT_145a64368 = FUN_140a57590(DAT_145a64a20, apArg1);
    }
}
}   // namespace f4m_140a537b0

// @f4 0x140a537e0
namespace f4m_140a537e0 {
extern unsigned char DAT_145a64780[];
extern void* DAT_145a64338;
void* FUN_140a57640(void*, void*);

void FUN_140a537e0(void* apArg1)
{
    if (DAT_145a64338 == 0)
    {
        DAT_145a64338 = FUN_140a57640(DAT_145a64780, apArg1);
    }
}
}   // namespace f4m_140a537e0

// @f4 0x140a53810
namespace f4m_140a53810 {
extern unsigned char DAT_145a64710[];
extern void* DAT_145a64330;
void* FUN_140a576f0(void*, void*);

void FUN_140a53810(void* apArg1)
{
    if (DAT_145a64330 == 0)
    {
        DAT_145a64330 = FUN_140a576f0(DAT_145a64710, apArg1);
    }
}
}   // namespace f4m_140a53810

// @f4 0x140a53840
namespace f4m_140a53840 {
extern unsigned char DAT_145a64b70[];
extern void* DAT_145a64380;
void* FUN_140a577a0(void*, void*);

void FUN_140a53840(void* apArg1)
{
    if (DAT_145a64380 == 0)
    {
        DAT_145a64380 = FUN_140a577a0(DAT_145a64b70, apArg1);
    }
}
}   // namespace f4m_140a53840

// @f4 0x140a53870
namespace f4m_140a53870 {
extern unsigned char DAT_145a64390[];
extern void* DAT_145a642f0;
void* FUN_140a57850(void*, void*);

void FUN_140a53870(void* apArg1)
{
    if (DAT_145a642f0 == 0)
    {
        DAT_145a642f0 = FUN_140a57850(DAT_145a64390, apArg1);
    }
}
}   // namespace f4m_140a53870

// @f4 0x140a538a0
namespace f4m_140a538a0 {
extern unsigned char DAT_145a64630[];
extern void* DAT_145a64320;
void* FUN_140a57900(void*, void*);

void FUN_140a538a0(void* apArg1)
{
    if (DAT_145a64320 == 0)
    {
        DAT_145a64320 = FUN_140a57900(DAT_145a64630, apArg1);
    }
}
}   // namespace f4m_140a538a0

// @f4 0x140a538d0
namespace f4m_140a538d0 {
extern unsigned char DAT_145a64860[];
extern void* DAT_145a64348;
void* FUN_140a579b0(void*, void*);

void FUN_140a538d0(void* apArg1)
{
    if (DAT_145a64348 == 0)
    {
        DAT_145a64348 = FUN_140a579b0(DAT_145a64860, apArg1);
    }
}
}   // namespace f4m_140a538d0

// @f4 0x140a53900
namespace f4m_140a53900 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53900(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53900

// @f4 0x140a53960
namespace f4m_140a53960 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53960(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53960

// @f4 0x140a539c0
namespace f4m_140a539c0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a539c0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a539c0

// @f4 0x140a53a20
namespace f4m_140a53a20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53a20(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53a20

// @f4 0x140a53a80
namespace f4m_140a53a80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53a80(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53a80

// @f4 0x140a53ae0
namespace f4m_140a53ae0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53ae0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53ae0

// @f4 0x140a53b40
namespace f4m_140a53b40 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53b40(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53b40

// @f4 0x140a53ba0
namespace f4m_140a53ba0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53ba0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53ba0

// @f4 0x140a53c00
namespace f4m_140a53c00 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53c00(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53c00

// @f4 0x140a53c60
namespace f4m_140a53c60 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53c60(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53c60

// @f4 0x140a53cc0
namespace f4m_140a53cc0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53cc0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53cc0

// @f4 0x140a53d20
namespace f4m_140a53d20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53d20(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53d20

// @f4 0x140a53d80
namespace f4m_140a53d80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53d80(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53d80

// @f4 0x140a53de0
namespace f4m_140a53de0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53de0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53de0

// @f4 0x140a53e40
namespace f4m_140a53e40 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53e40(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53e40

// @f4 0x140a53ea0
namespace f4m_140a53ea0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53ea0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53ea0

// @f4 0x140a53f00
namespace f4m_140a53f00 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53f00(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53f00

// @f4 0x140a53f60
namespace f4m_140a53f60 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53f60(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53f60

// @f4 0x140a53fc0
namespace f4m_140a53fc0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a53fc0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a53fc0
