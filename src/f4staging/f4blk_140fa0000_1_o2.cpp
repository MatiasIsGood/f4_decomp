// src/f4staging/f4blk_140fa0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fa1060
namespace f4m_140fa1060 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140fa1060(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fa1060

// @f4 0x140fa10b0
namespace f4m_140fa10b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fa10b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fa10b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fa10b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140fa10b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fa10b0(void* context, Entry140fa10b0** item)
{
    EntryManager140fa10b0* manager = DAT_1458cd0a0;
    Entry140fa10b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fa10b0

// @f4 0x140fa1670
namespace f4m_140fa1670 {
struct FUN_140fa1670_Point {
    float x;
    float y;
    float z;
};

struct FUN_140fa1670_Reference {
    char unknown0[0x300];
    uint32_t flags;
};

struct FUN_140fa1670_Object {
    char unknown0[0xd8];
    float height;

    void FUN_140fa1670(const FUN_140fa1670_Point* position);
};

FUN_140fa1670_Reference* FUN_140d73a00(FUN_140fa1670_Object* object);
void FUN_140807bf0(void* manager, FUN_140fa1670_Object* object, bool* result);
void FUN_14040c060(FUN_140fa1670_Object* object, FUN_140fa1670_Point* position);

extern void* DAT_1459d7600;

// Applies the position, replacing its height with the object's own unless the reference opts out.
void FUN_140fa1670_Object::FUN_140fa1670(const FUN_140fa1670_Point* position)
{
    FUN_140fa1670_Point point;
    point.x = position->x;
    point.y = position->y;
    point.z = position->z;
    FUN_140fa1670_Reference* reference = FUN_140d73a00(this);
    bool opted = reference ? ((reference->flags >> 0x11) & 1) != 0 : false;
    if (!opted) {
        bool found = false;
        FUN_140807bf0(DAT_1459d7600, this, &found);
        if (found) {
            point.z = height;
        }
    }
    FUN_14040c060(this, &point);
}
}   // namespace f4m_140fa1670

// @f4 0x140fa1710
namespace f4m_140fa1710 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa1710(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1710

// @f4 0x140fa1790
namespace f4m_140fa1790 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa1790(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1790

// @f4 0x140fa1820
namespace f4m_140fa1820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa1820(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa1820

// @f4 0x140fa1870
namespace f4m_140fa1870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa1870(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fa1870

// @f4 0x140fa18f0
namespace f4m_140fa18f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fa18f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fa18f0

// @f4 0x140fa1910
namespace f4m_140fa1910 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fa1910(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fa1910

// @f4 0x140fa1980
namespace f4m_140fa1980 {
// The interlocked intrinsics take a pointer to a volatile long.
typedef volatile long InterlockedLong;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();
void** FUN_1416269a0(void* entry) throw();
void FUN_140fa1b80(void* target, void* entry) throw();

extern void* DAT_145b02e50;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((InterlockedLong*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((InterlockedLong*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A one-slot small array of entry pointers (inline storage while the top capacity bit is set).
struct EntrySmallArray140fa1980 {
    uint32_t capacity;
    union {
        void** heapData;
        void* localData[1];
    };
    BSTArrayBase count;

    void** GetData() { return (capacity & 0x80000000) ? localData : heapData; }
};

struct EntryQueue140fa1980 {
    char pad00[0x40];
    EntrySmallArray140fa1980 entries;
    char pad58[0xc8 - 0x58];
    BSSpinLock lock;
    char padD0[0x8];
    uint32_t currentIndex;
};

// src: reasoned name (passes the current queue entry to the target when it is of the expected type)
void ProcessCurrentEntry_140fa1980(EntryQueue140fa1980* queue, void** target)
{
    ScopedThreadContext context(0x73);
    BSAutoLock guard(&queue->lock);
    uint32_t index = queue->currentIndex;
    if (index < queue->entries.count.size) {
        void** slot = &queue->entries.GetData()[index];
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            FUN_140fa1b80(*target, *slot);
    }
}
}   // namespace f4m_140fa1980

// @f4 0x140fa1b20
namespace f4m_140fa1b20 {
struct UnkTyped_140fa1b20
{
    void* type;  // 00
};

struct UnkOwner_140fa1b20
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140fa1b20* FUN_1416269a0(void* object);
int FUN_140fa1b80(void* handler, void* object, UnkTyped_140fa1b20* typed);
int FUN_140fa1b20(UnkOwner_140fa1b20* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140fa1b20* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140fa1b80(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140fa1b20

// @f4 0x140fa1f90
namespace f4m_140fa1f90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa1f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa1f90

// @f4 0x140fa1fe0
namespace f4m_140fa1fe0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fa1fe0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fa1fe0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fa1fe0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140fa1fe0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fa1fe0(void* context, Entry140fa1fe0** item)
{
    EntryManager140fa1fe0* manager = DAT_1458cd0a0;
    Entry140fa1fe0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fa1fe0
