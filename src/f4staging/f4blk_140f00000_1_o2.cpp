// src/f4staging/f4blk_140f00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f013a0
namespace f4m_140f013a0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x64];
	unsigned int u98;
};

struct Object
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_141025f90(Arg1*, unsigned __int64);

unsigned char FUN_140f013a0(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_141025f90(apArg1, DAT_145aa4388);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u30;
	apThis->u4 = apThis->u4 + v0;
	return apArg1->u98 <= 0;
	}
	return 0;
}
}   // namespace f4m_140f013a0

// @f4 0x140f01400
namespace f4m_140f01400 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern "C" uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void FUN_1402f7bf0(void* a1, const void* a2);

struct Functor_140f01400 {
    void* vftable;
    void* m_o8;
    Functor_140f01400(void* a) : vftable(&DAT_142c4a948), m_o8(a) {}
    ~Functor_140f01400() { vftable = &DAT_142c496c8; }
};

struct Ref_140f01400 {
    uint64_t m_o0;
    long m_o8;
};

struct Elem_140f01400 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint32_t m_o18;
    uint32_t m_o1c;
    Ref_140f01400* m_o20;
};

struct Obj_140f01400 {
    Elem_140f01400* m_o0;
    uint32_t m_o8;

    uint32_t FUN_140f01400(const Elem_140f01400* src);
};

uint32_t Obj_140f01400::FUN_140f01400(const Elem_140f01400* src) {
    uint32_t idx;
    {
        Functor_140f01400 f(this);
        idx = FUN_141b10d80(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x28);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_140f01400* dst = reinterpret_cast<Elem_140f01400*>(reinterpret_cast<char*>(m_o0) + static_cast<uint64_t>(idx) * 0x28);
        if (dst) {
            FUN_1402f7bf0(dst, src);
            dst->m_o10 = src->m_o10;
            dst->m_o18 = src->m_o18;
            dst->m_o20 = src->m_o20;
            Ref_140f01400* p = src->m_o20;
            if (p) {
                _InterlockedIncrement(&p->m_o8);
            }
            dst->m_o20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_140f01400

// @f4 0x140f014b0
namespace f4m_140f014b0 {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140f014b0

// @f4 0x140f01870
namespace f4m_140f01870 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f01870(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f01870

// @f4 0x140f018c0
namespace f4m_140f018c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f018c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f018c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f018c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f018c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f018c0(void* context, Entry140f018c0** item)
{
    EntryManager140f018c0* manager = DAT_1458cd0a0;
    Entry140f018c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f018c0

// @f4 0x140f01a00
namespace f4m_140f01a00 {
uint64_t FUN_140c9fed0(uint64_t, uint64_t);
uint64_t FUN_140656fb0(uint64_t);
uint64_t FUN_140c30000(uint64_t, uint64_t);

extern unsigned char DAT_142d46158[];
extern unsigned char DAT_142d46170[];
extern uint64_t DAT_1458cf080;
extern unsigned char DAT_142d33f18[];
extern uint64_t DAT_1458d3300;
extern unsigned char DAT_142d2a2a8[];

uint64_t FUN_140f01a00(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d46158);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d46170);
    const uint64_t value3 = DAT_1458cf080;
    FUN_140c9fed0(value3, arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (value5 == 0) {
        const uint64_t callResult2 = FUN_140656fb0(arg1 + 0x18);
        DAT_1458d3300 = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d33f18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
        return reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
    }
    const uint64_t callResult2 = FUN_140c30000(value5, arg1);
    FUN_140656fb0(arg1 + 0x18);
    DAT_1458d3300 = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d33f18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
    return reinterpret_cast<uintptr_t>(DAT_142d2a2a8);
}
}   // namespace f4m_140f01a00

// @f4 0x140f01c20
namespace f4m_140f01c20 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_140f02640(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x18 behind a reader/writer lock
// at +0x68 (the same shape as the locked entry list of the 0x140510000 block, other offsets).
class LockedEntryTable {
public:
    void FUN_140f01c20(TableVisitor& visitor);

    char unk00[0x18];
    TableEntryArray entries;  // 18
    char unk30[0x38];
    BSReadWriteLock lock;     // 68
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_140f01c20(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_140f02640(visitor);
}
}   // namespace f4m_140f01c20
