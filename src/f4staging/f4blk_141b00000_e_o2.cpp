// src/f4staging/f4blk_141b00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <malloc.h>

// @f4 0x141b0e1e0
namespace f4m_141b0e1e0 {
// src: reasoned layout: a handler at +0x438
struct Owner_141b0e1e0 {
    char unk000[0x438];
    void* handler;  // 438
};

void FUN_141b17730(void* handler, void* a, void* b, void* value);

// src: reasoned; FUN_141b17730 on the handler (two null arguments, then the value) when there is one. Name unknown.
void FUN_141b0e1e0(const Owner_141b0e1e0* owner, void* value)
{
    void* handler = owner->handler;
    if (handler) {
        FUN_141b17730(handler, 0, 0, value);
    }
}
}   // namespace f4m_141b0e1e0

// @f4 0x141b0e210
namespace f4m_141b0e210 {
struct IMemoryHeap;
struct IMemoryTracker;
namespace CompactingStore
{
    struct Store;
}

extern void* FUN_141b17870(CompactingStore::Store* store, IMemoryTracker* tracker, bool allowSystemAlloc,
                           unsigned __int64 size, unsigned __int64 alignment);
extern unsigned int FUN_141b0eb00(class MemoryManager* manager, IMemoryHeap* heap, int flags, bool* allowSystemAlloc,
                                  unsigned __int64 size);

class MemoryManager
{
public:
    void* AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    uint8_t unk00[0x28];
    IMemoryHeap* unk28;
    uint8_t unk30[0x408];
    CompactingStore::Store* pCompactingStore;
};

// src: PC_PDB_2019 0x141b0e210
void* MemoryManager::AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
    void* result = nullptr;
    unsigned int hint = 0;
    if (pCompactingStore) {
        bool ballowSystemAlloc = false;
        result = FUN_141b17870(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        while (!result) {
            hint = FUN_141b0eb00(this, unk28, hint, &ballowSystemAlloc, auiSize);
            result = FUN_141b17870(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        }
    }
    return result;
}
}   // namespace f4m_141b0e210

// @f4 0x141b0e2f0
namespace f4m_141b0e2f0 {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void FUN_141b0e2f0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141b0e2f0

// @f4 0x141b0e300
namespace f4m_141b0e300 {
class Provider_141b0e300 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

// src: reasoned layout: a provider at +0x440
struct Owner_141b0e300 {
    char unk000[0x440];
    Provider_141b0e300* provider;  // 440
};

// src: reasoned; asks the provider (slot 2) for *result, or stores null without one. Name unknown.
void FUN_141b0e300(const Owner_141b0e300* owner, void** result)
{
    Provider_141b0e300* provider = owner->provider;
    if (provider) {
        provider->Slot02(result);
        return;
    }
    *result = 0;
}
}   // namespace f4m_141b0e300

// @f4 0x141b0e330
namespace f4m_141b0e330 {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void* FUN_141b0e330(Obj* self) { return self->m_value; }
}   // namespace f4m_141b0e330

// @f4 0x141b0e340
namespace f4m_141b0e340 {
struct Part;
void FUN_141b1c3a0(Part* part);

// An object with an optional part at +0x430.  src: reasoned name
struct Owner {
    char unknown000[0x430];
    Part* part;

    void FUN_141b0e340();
};

// Hands the part on when there is one.
void Owner::FUN_141b0e340()
{
    if (part)
        FUN_141b1c3a0(part);
}
}   // namespace f4m_141b0e340

// @f4 0x141b0e360
namespace f4m_141b0e360 {
extern __declspec(thread) bool DAT_146a8c8f9;  // per-thread flag

struct HeapImpl
{
	void FUN_141b17760();
	void FUN_141b179b0(bool a_flag);
};

// src: reasoned - forwards to the implementation at +0x438; the second step only on threads with the flag set.
struct HeapWrapper
{
	void FUN_141b0e360(bool a_flag);

	uint8_t   unk000[0x438];
	HeapImpl* impl;  // 438
};

void HeapWrapper::FUN_141b0e360(bool a_flag)
{
	if (impl) {
		impl->FUN_141b17760();
		if (DAT_146a8c8f9)
			impl->FUN_141b179b0(a_flag);
	}
}
}   // namespace f4m_141b0e360

// @f4 0x141b0e3d0
namespace f4m_141b0e3d0 {
void FUN_141b17760(void* session);
void FUN_141b17a50(void* session);

struct Owner_141b0e3d0 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; FUN_141b17760 then FUN_141b17a50 on the session when there is one. Name unknown.
void FUN_141b0e3d0(const Owner_141b0e3d0* owner)
{
    if (owner->session) {
        FUN_141b17760(owner->session);
        FUN_141b17a50(owner->session);
    }
}
}   // namespace f4m_141b0e3d0

// @f4 0x141b0e410
namespace f4m_141b0e410 {
void FUN_141b17760(void* session);
void FUN_141b17b70(void* session);

struct Owner_141b0e410 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; FUN_141b17760 then FUN_141b17b70 on the session when there is one. Name unknown.
void FUN_141b0e410(const Owner_141b0e410* owner)
{
    if (owner->session) {
        FUN_141b17760(owner->session);
        FUN_141b17b70(owner->session);
    }
}
}   // namespace f4m_141b0e410

// @f4 0x141b0e570
namespace f4m_141b0e570 {
class DispatchInterface141b0e570_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_141b0e570(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e570_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e570_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b0e570

// @f4 0x141b0e5c0
namespace f4m_141b0e5c0 {
class Handler {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Handle(void* data, void* extra);
};

struct HandlerStack {
    bool FUN_141b0e5c0(uint32_t index, void* extra, void* data);

    uint16_t unk00;
    uint16_t localCount;
    uint16_t globalCount;
    uint16_t pad06;
    Handler** local;
    uint8_t unk10[0x408];
    Handler** global;
};

// Dispatches data to the handler at index.
bool HandlerStack::FUN_141b0e5c0(uint32_t index, void* extra, void* data) {
    uint32_t base = localCount;
    uint32_t slot = base + index;
    Handler* handler;
    if (slot < base) {
        handler = local[slot];
    } else {
        slot -= base;
        if (slot >= globalCount) {
            return false;
        }
        handler = global[slot];
    }
    if (handler) {
        handler->Handle(data, extra);
        return true;
    }
    return false;
}
}   // namespace f4m_141b0e5c0

// @f4 0x141b0e610
namespace f4m_141b0e610 {
class DispatchInterface141b0e610_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t FUN_141b0e610(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e610_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e610_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b0e610

// @f4 0x141b0e660
namespace f4m_141b0e660 {
void FUN_141b17d30(void* session, void* value, bool flag);

struct Owner_141b0e660 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; FUN_141b17d30 on the session with the value and flag; true when there is a session. Name unknown.
bool FUN_141b0e660(const Owner_141b0e660* owner, bool flag, void* value)
{
    void* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        FUN_141b17d30(session, value, flag);
    }
    return ok;
}
}   // namespace f4m_141b0e660

// @f4 0x141b0e6a0
namespace f4m_141b0e6a0 {
class Session_141b0e6a0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

struct Owner_141b0e6a0 {
    char unk000[0x438];
    Session_141b0e6a0* session;  // 438
};

// src: reasoned; asks the session (slot 2) for *result, or stores null; true when there is a session. Name unknown.
bool FUN_141b0e6a0(const Owner_141b0e6a0* owner, void** result)
{
    Session_141b0e6a0* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        session->Slot02(result);
    } else {
        *result = 0;
    }
    return ok;
}
}   // namespace f4m_141b0e6a0

// @f4 0x141b0e700
namespace f4m_141b0e700 {
// An object with an optional array at +0x430.  src: reasoned name
struct Holder {
    char pad00[0x430];  // +0x000
    void* array;        // +0x430
};

// Returns the number of entries in the array.  src: reasoned name
extern "C" uint32_t FUN_141b1c370(void* array);

// Reports whether the index is inside the holder's array.  src: reasoned name
bool IsValidIndex(Holder* self, uint32_t index)
{
    void* array = self->array;
    if (array != NULL && index < FUN_141b1c370(array))
        return true;

    return false;
}
}   // namespace f4m_141b0e700

// @f4 0x141b0e7a0
namespace f4m_141b0e7a0 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

// src: reasoned; clears the 0x1fc-byte block and returns false. Name unknown.
bool FUN_141b0e7a0(void* unused0, void* unused1, void* block)
{
    memset(block, 0, 0x1fc);
    return false;
}
}   // namespace f4m_141b0e7a0

// @f4 0x141b0e7d0
namespace f4m_141b0e7d0 {
// src: PC_PDB_2019 (IMemoryHeap: the size query is its second virtual)
class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* apPtr) const;
};

// src: PC_PDB_2019 (BSSmallBlockAllocator: the size query is its second virtual)
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();
    virtual size_t Size(const void* apPtr) const;

    // src: BSSmallBlockAllocator::QBlockInStore
    bool FUN_141b1c380(const void* apPtr) const;
};

namespace CompactingStore {
// The compacting store: the pinned block range sits at 0x10..0x20.
class Store {
public:
    // src: CompactingStore::Store::QSizePinned
    size_t FUN_141b17c00(const void* apPtr) const;

    uint8_t unk00[0x10];
    const void* pPinnedBegin;   // 10
    uint8_t unk18[8];
    const void* pPinnedEnd;     // 20
};
}  // namespace CompactingStore

// Address handed out for zero-byte allocations; it flips between two values each time it is handed out.
extern void* DAT_145b59860;

inline void* NextZeroAddress()
{
    void* address = DAT_145b59860;
    DAT_145b59860 = (void*)((uintptr_t)DAT_145b59860 ^ 0x10);
    return address;
}

// src: PC_PDB_2019 (layout, 0x480 bytes)
class MemoryManager {
public:
    size_t Size(const void* apPtr) const;

    // src: MemoryManager::GetHeapForPointer
    IMemoryHeap* FUN_141b0e9a0(const void* apPtr) const;
    // src: MemoryManager::GetHeapForPhysicalPointer
    IMemoryHeap* FUN_141b0ea30(const void* apPtr) const;

    uint8_t unk000[0x430];
    BSSmallBlockAllocator* pSmallBlockAllocator;   // 430
    CompactingStore::Store* pCompactingStore;      // 438
    uint8_t unk440[0x40];
};

// Size of the block at apPtr: asks the small block allocator, the compacting store, then the heap or physical
// heap that owns the pointer; the zero-size addresses are 0 bytes and anything else came from the CRT.
// src: PC_PDB_2019 0x141b0e7d0
size_t MemoryManager::Size(const void* apPtr) const
{
    if (pSmallBlockAllocator && pSmallBlockAllocator->FUN_141b1c380(apPtr))
        return pSmallBlockAllocator->Size(apPtr);
    if (pCompactingStore && apPtr >= pCompactingStore->pPinnedBegin && apPtr <= pCompactingStore->pPinnedEnd)
        return pCompactingStore->FUN_141b17c00(apPtr);
    IMemoryHeap* heap = FUN_141b0e9a0(apPtr);
    if (heap)
        return heap->Size(apPtr);
    heap = FUN_141b0ea30(apPtr);
    if (heap)
        return heap->Size(apPtr);
    if (apPtr == NextZeroAddress() || apPtr == NextZeroAddress())
        return 0;
    return _msize((void*)apPtr);
}
}   // namespace f4m_141b0e7d0

// @f4 0x141b0e8e0
namespace f4m_141b0e8e0 {
// Stub that always reports zero.
int FUN_141b0e8e0() { return 0; }
}   // namespace f4m_141b0e8e0

// @f4 0x141b0e8f0
namespace f4m_141b0e8f0 {
int FUN_141b0e8f0()
{
    return 0;
}
}   // namespace f4m_141b0e8f0

// @f4 0x141b0e900
namespace f4m_141b0e900 {
extern __declspec(thread) uint8_t DAT_146a8c8fb;
extern __declspec(thread) uint32_t DAT_146a8c900;

void FUN_141b0e900(uint64_t arg1, uint64_t arg2)
{
    DAT_146a8c8fb = static_cast<uint8_t>(arg1);
    DAT_146a8c900 = static_cast<uint32_t>(arg2);
}
}   // namespace f4m_141b0e900

// @f4 0x141b0e930
namespace f4m_141b0e930 {
extern __declspec(thread) bool DAT_146a8c8f8;

// src: reasoned; sets the thread-local flag and returns its previous value. Name unknown.
bool FUN_141b0e930(bool value)
{
    bool previous = DAT_146a8c8f8;
    DAT_146a8c8f8 = value;
    return previous;
}
}   // namespace f4m_141b0e930

// @f4 0x141b0e960
namespace f4m_141b0e960 {
struct Table_141b0e960 {
    unsigned short unk00;     // 00
    unsigned short local;     // 02
    unsigned short remote;    // 04
    unsigned short unk06;     // 06
    void** localItems;        // 08
    char unk010[0x408];
    void** remoteItems;       // 418
};

// src: reasoned; item i from the first list, then from the second, or null past both. Name unknown.
void* FUN_141b0e960(const Table_141b0e960* table, unsigned int i)
{
    if (i < table->local) {
        return table->localItems[i];
    }
    i -= table->local;
    if (i < table->remote) {
        return table->remoteItems[i];
    }
    return 0;
}
}   // namespace f4m_141b0e960

// @f4 0x141b0e9a0
namespace f4m_141b0e9a0 {
// src: PC_PDB_2019 0x141b0e9a0
// Finds the heap that owns a pointer by asking each registered heap in turn.

class IMemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual bool PointerInHeap(const void* apMem) const;
};

class MemoryManager
{
public:
    IMemoryHeap* GetHeapForPointer(const void* apMem) const;

    bool bInitialized;
    uint8_t unk01;
    uint16_t usNumHeaps;
    uint32_t unk04;
    IMemoryHeap** ppHeaps;
};

IMemoryHeap* MemoryManager::GetHeapForPointer(const void* apMem) const
{
    IMemoryHeap* pHeap = 0;
    for (uint16_t i = 0; i < usNumHeaps && !pHeap; ++i)
    {
        IMemoryHeap* pCandidate = ppHeaps[i];
        if (pCandidate->PointerInHeap(apMem))
            pHeap = pCandidate;
    }
    return pHeap;
}
}   // namespace f4m_141b0e9a0

// @f4 0x141b0ea30
namespace f4m_141b0ea30 {
class Item_141b0ea30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Matches(void* key);    // 0x50
};

struct Container_141b0ea30
{
    char pad00[4];
    uint16_t count;                     // 0x04
    char pad06[0x412];
    Item_141b0ea30** items;             // 0x418
};

Item_141b0ea30* FUN_141b0ea30(Container_141b0ea30* self, void* key)
{
    Item_141b0ea30* result = 0;
    for (uint16_t i = 0; i < self->count; ++i)
    {
        if (result)
            break;
        if (self->items[i]->Matches(key))
            result = self->items[i];
    }
    return result;
}
}   // namespace f4m_141b0ea30

// @f4 0x141b0ec90
namespace f4m_141b0ec90 {
extern uintptr_t DAT_145b59860;

// A scrap buffer handle: the buffer it holds.  src: modding community (CommonLibF4 MemoryManager::AutoScrapBuffer)
class AutoScrapBuffer {
public:
    AutoScrapBuffer();

    void* ptr;
};

// Takes the current scrap buffer and flips the shared selector to the other one.  src: modding community (CommonLibF4 + Address Library, AutoScrapBuffer::Ctor)
AutoScrapBuffer::AutoScrapBuffer()
{
    void* current = reinterpret_cast<void*>(DAT_145b59860);
    DAT_145b59860 ^= 0x10;
    ptr = current;
}
}   // namespace f4m_141b0ec90

// @f4 0x141b0ecc0
namespace f4m_141b0ecc0 {
extern uintptr_t DAT_145b59860;
extern "C" void* FUN_1400048a0(void);
extern "C" void* FUN_141b0e470(void*);
extern "C" void* FUN_141b13f70(void*, uint64_t, uint64_t);

struct AutoScrapBuffer
{
    void* pPtr;
};

AutoScrapBuffer* FUN_141b0ecc0(AutoScrapBuffer* result, uint64_t auiSize, uint64_t auiAlignment)
{
    if (auiSize == 0)
    {
        uintptr_t newValue = DAT_145b59860 ^ 0x10;
        uintptr_t oldValue = DAT_145b59860;
        DAT_145b59860 = newValue;
        result->pPtr = (void*)oldValue;
        return result;
    }

    void* memoryManager = FUN_1400048a0();
    void* scrapHeap = FUN_141b0e470(memoryManager);
    result->pPtr = FUN_141b13f70(scrapHeap, auiSize, auiAlignment);
    return result;
}
}   // namespace f4m_141b0ecc0

// @f4 0x141b0ed40
namespace f4m_141b0ed40 {
extern uintptr_t DAT_145b59860;
void* FUN_1400048a0();
void* FUN_141b0e470(void* owner);
void FUN_141b14580(void* table, uintptr_t value);

// src: reasoned name (releases a non-sentinel entry through the global table)
void FUN_141b0ed40(uintptr_t* entry)
{
    uintptr_t value = *entry;
    bool isEmpty = value == (DAT_145b59860 ^ 0x10);
    bool isSentinel = value == DAT_145b59860;
    if (!(isEmpty | isSentinel))
        FUN_141b14580(FUN_141b0e470(FUN_1400048a0()), value);
}
}   // namespace f4m_141b0ed40

// @f4 0x141b0edb0
namespace f4m_141b0edb0 {
struct Object;

struct Object
{
	char pad00[0x430];
	unsigned __int64 u430;
};

extern char DAT_145b59900[];
unsigned __int64 FUN_141b1bec0(void*);

void FUN_141b0edb0(Object* apThis)
{
	unsigned __int64 r0 = FUN_141b1bec0(DAT_145b59900);
	unsigned __int64 v0 = r0;
	apThis->u430 = v0;
}
}   // namespace f4m_141b0edb0

// @f4 0x141b0ede0
namespace f4m_141b0ede0 {
extern char DAT_145b5ab80;

void* FUN_141b16e60(void* manager, unsigned long long a, unsigned long long b);

struct Owner_141b0ede0 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; creates the session through the global manager (FUN_141b16e60 with the two widened values). Name unknown.
void FUN_141b0ede0(Owner_141b0ede0* owner, unsigned int a, unsigned int b)
{
    owner->session = FUN_141b16e60(&DAT_145b5ab80, a, b);
}
}   // namespace f4m_141b0ede0

// @f4 0x141b0ef50
namespace f4m_141b0ef50 {
struct MemoryManager;

struct MemoryManager
{
    int8_t m0; // +0x0
    __forceinline MemoryManager& operator=(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; return *this; }
    ~MemoryManager() throw() {}
    __forceinline MemoryManager(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; }
    MemoryManager() {}
};

extern __declspec(thread) volatile uint32_t DAT_146a8c9c0;
void FUN_140d0b230(void*);
void FUN_140d0c160(void*);

void FUN_141b0ef50(MemoryManager* apThis)
{
    FUN_140d0c160(apThis);
    (&apThis->m0)[0] = 1;
    FUN_140d0b230(apThis);
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_141b0ef50
