// src/f4staging/f4blk_140d50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d54060
namespace f4m_140d54060 {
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
bool FUN_140d54060(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d54060

// @f4 0x140d540d0
namespace f4m_140d540d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d540d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d540d0

// @f4 0x140d54140
namespace f4m_140d54140 {
// The four default values.  src: reasoned name
extern "C" unsigned int DAT_143790220;
extern "C" unsigned int DAT_143790238;
extern "C" unsigned int DAT_143790250;
extern "C" unsigned int DAT_143790268;

// The record being initialised.  src: reasoned name
struct Self
{
    unsigned int m_u0;    // 0x00
    unsigned int m_u4;    // 0x04
    unsigned int m_u8;    // 0x08
    unsigned int m_uc;    // 0x0c
    unsigned char m_b10;  // 0x10
    unsigned char m_b11;  // 0x11
    unsigned char m_b12;  // 0x12
};

// Initialises the record with the defaults.
// src: reasoned name
Self* FUN_140d54140(Self* self)
{
    self->m_u0 = DAT_143790220;
    self->m_u4 = DAT_143790238;
    self->m_u8 = DAT_143790250;
    self->m_uc = DAT_143790268;
    self->m_b10 = 0;
    self->m_b11 = 0;
    self->m_b12 = 0;
    return self;
}
}   // namespace f4m_140d54140

// @f4 0x140d54180
namespace f4m_140d54180 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern uint32_t DAT_1438ccdd8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d54180(char* arg0)
{
    int value1 = DAT_1438cce00;
    if (value1 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint32_t value3 = DAT_1438ccdd8;
    bool value4 = value3 > 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x12)) = value4;
    int value5 = DAT_1438cce00;
    if (value5 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438ccdd8 = 0;
}
}   // namespace f4m_140d54180

// @f4 0x140d541f0
namespace f4m_140d541f0 {
struct WaterArray
{
    void** data;
    uint32_t capacity;
    uint32_t padc;
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? 0 : data; }
    void** end() { return empty() ? 0 : data + count; }
};

struct Object
{
    uint8_t pad0[0x890];
    WaterArray waters;
};

extern void* DAT_1458cf080;
extern void* DAT_1458cee90;
extern void* DAT_145a40070;
extern void* DAT_145a077c8;
extern void* DAT_145a1cc18;
extern void* DAT_1458d0880;
extern void* DAT_1458d0790;
extern void* DAT_145a545b8;
extern void* DAT_145975e20;
extern void* DAT_1458cf070;
extern void* DAT_1458d0800;
extern void* DAT_146721b70;

void FUN_140d245d0();
void FUN_1414a6f00(bool);
void FUN_1404b1f30();
void FUN_1428103c0(void*);
void FUN_14048b0d0(void*);
void FUN_141ba5b50(uint8_t);
void FUN_1400e5580(void*, uint8_t) throw();
void FUN_140d54f20(void*, void**);
void FUN_140d54a70(void*, void**);
void FUN_140d54c50(void*, void**);
void FUN_140678a70(void*);
void FUN_140d54b60(void*, void**);
void FUN_140d54d40(void*, void**);
void FUN_140d54e30(void*, void**);
void FUN_140cbf270(void*, void**) throw();
void FUN_140545700(void*, void**);

void FUN_140d541f0(int unusedArg1)
{
    void* __restrict base;
    void* current;
    uint64_t count;
    Object* waterForms;

    FUN_140d245d0();
    FUN_1414a6f00(true);
    FUN_1404b1f30();
    FUN_1428103c0(DAT_146721b70);

    waterForms = (Object*)DAT_1458cf080;
    for (void** waterPtr = waterForms->waters.begin(), **waterEnd = waterForms->waters.end(); waterPtr != waterEnd; ++waterPtr)
    {
        if (*waterPtr != 0)
        {
            FUN_14048b0d0(*waterPtr);
        }
    }

    FUN_141ba5b50(0);
    FUN_1400e5580(DAT_1458cee90, 1);

    count = 0x80;
    auto t3 = (uint8_t*)DAT_145a40070;
    base = t3 + 0x100;
    current = (uint8_t*)base + 0x13600;
    do
    {
        FUN_140d54f20(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    auto t4 = (uint8_t*)DAT_145a077c8;
    base = t4 + 0x100;
    current = (uint8_t*)base + 0x14600;
    do
    {
        FUN_140d54a70(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)DAT_145a1cc18 + 0x100;
    current = (uint8_t*)base + 0x22600;
    do
    {
        FUN_140d54c50(current, &base);
        --count;
    } while (count);

    FUN_140678a70(DAT_1458d0880);

    count = 2;
    auto t1 = (int8_t*)DAT_1458d0790;
    base = t1 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        FUN_140d54b60(current, &base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)DAT_145a545b8 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        FUN_140d54d40(current, &base);
        --count;
    } while (count != 0);

    count = 0x20;
    base = (uint8_t*)DAT_145975e20 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        FUN_140d54e30(current, &base);
        --count;
    } while (count != 0);

    count = 0x20;
    auto t2 = (uint8_t*)DAT_1458cf070;
    base = t2 + 0x100;
    current = (bool*)base + 0x100600;
    do
    {
        --count;
        FUN_140cbf270(current, &base);
    } while (count != 0);

    count = 0x40;
    base = 0x100 + (uint8_t*)DAT_1458d0800;
    current = (uint8_t*)base + 0x22600;
    do
    {
        --count;
        FUN_140545700(current, &base);
    } while (0 != count);
}
}   // namespace f4m_140d541f0

// @f4 0x140d54420
namespace f4m_140d54420 {
class MemoryLevelManager {
public:
    bool HasMemoryToFree(bool abInIdle) const;
};

extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458cee90;

extern "C" uint32_t FUN_141ba5df0();
extern "C" bool FUN_141ba5dd0();
extern "C" bool FUN_140d24610();
extern "C" bool FUN_1400f6e80(void* obj);

struct MemoryGlobalState140d54420 {
    char pad[0x1308];
    bool flag;
};

// src: PC_PDB_2019 0x140d54420
bool MemoryLevelManager::HasMemoryToFree(bool abInIdle) const
{
    bool result = false;
    if (abInIdle) {
        if (FUN_141ba5df0() > 0xA)
            return true;
    }
    else if (!FUN_141ba5dd0()) {
        return true;
    }

    if (FUN_140d24610())
        return true;
    if (FUN_1400f6e80(DAT_145aa4288))
        return true;

    MemoryGlobalState140d54420* state = (MemoryGlobalState140d54420*)DAT_1458cee90;
    if (state->flag)
        result = true;
    return result;
}
}   // namespace f4m_140d54420

// @f4 0x140d54490
namespace f4m_140d54490 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438ccdd8;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_145fff088;
extern uint8_t DAT_1461e0900[];
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141ca40a0(uint64_t);
void FUN_141d0b390(uint64_t);

void FUN_140d54490(int64_t argument1,char *argument2,char argument3,char argument4)

{
  if ((argument4 != '\0') && (*(char *)(argument1 + 0x12) == '\0')) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    if (DAT_1438ccdd8 == 0) {
      FUN_141ca40a0((uint64_t)(DAT_145fff088));
      argument2[1] = '\x01';
      goto finish;
    }
  }
  argument2[1] = '\0';
finish:
  if (argument3 != '\0') {
    FUN_141d0b390((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1461e0900)));
  }
  *argument2 = argument3;
  return;
}
}   // namespace f4m_140d54490

// @f4 0x140d54510
namespace f4m_140d54510 {
// Two flag bytes that select which globals get refreshed.  src: reasoned name
struct RefreshFlags {
    uint8_t refreshFirst;   // +0x00
    uint8_t refreshSecond;  // +0x01
};

// The first registration table.  src: reasoned name
extern "C" char DAT_1461e0900[];

// The second registration table pointer.  src: reasoned name
extern "C" void* DAT_145fff088;

extern "C" void FUN_141d0b3b0(void* table);
extern "C" void FUN_141ca4100(void* table);

// Applies the requested registration refreshes.  src: reasoned name
void RefreshRegistrations(void* unused, RefreshFlags* flags)
{
    if (flags->refreshFirst != 0)
        FUN_141d0b3b0(DAT_1461e0900);

    if (flags->refreshSecond != 0)
        FUN_141ca4100(DAT_145fff088);
}
}   // namespace f4m_140d54510

// @f4 0x140d54550
namespace f4m_140d54550 {
void FUN_14048b0d0(void*, void*);

int FUN_140d54550(void* apArg1, void* apArg2)
{
    FUN_14048b0d0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140d54550

// @f4 0x140d54570
namespace f4m_140d54570 {
void FUN_14048b0d0();

int FUN_140d54570()
{
    FUN_14048b0d0();
    return 1;
}
}   // namespace f4m_140d54570

// @f4 0x140d545b0
namespace f4m_140d545b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d545b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d545b0

// @f4 0x140d54630
namespace f4m_140d54630 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140d54630(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140d54630

// @f4 0x140d546b0
namespace f4m_140d546b0 {
extern unsigned char* DAT_1458d08a8;
void FUN_1400f2bb0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d546b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2bb0(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d546b0

// @f4 0x140d54740
namespace f4m_140d54740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d54740(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d54740

// @f4 0x140d54790
namespace f4m_140d54790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d54790(ManagedObject* const& object)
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
}   // namespace f4m_140d54790

// @f4 0x140d54830
namespace f4m_140d54830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d54830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d54830

// @f4 0x140d54850
namespace f4m_140d54850 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d54850(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d54850

// @f4 0x140d54920
namespace f4m_140d54920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d54920(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d54920

// @f4 0x140d54970
namespace f4m_140d54970 {
// FUN_140d54970: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void FUN_1400ee8d0(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* DAT_1458d08a8;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.FUN_1400ee8d0(a_object);
        state = a_object->stateFlags;
    }
}

bool FUN_140d54970(StatefulObject** a_object)
{
    QueueIfPending(*a_object, DAT_1458d08a8);
    return true;
}
}   // namespace f4m_140d54970

// @f4 0x140d54a10
namespace f4m_140d54a10 {
class TESForm;

void FUN_14048b0d0(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void FUN_140d54a10(int32_t formType);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::FUN_140d54a10(int32_t formType)
{
    BSTFormArray& forms = formArrays[formType];
    for (TESForm* form : forms) {
        if (form) {
            FUN_14048b0d0(form);
        }
    }
}
}   // namespace f4m_140d54a10

// @f4 0x140d54a70
namespace f4m_140d54a70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c210(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d54a70(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c210(owner->context, node, index);
    }
}
}   // namespace f4m_140d54a70

// @f4 0x140d54b60
namespace f4m_140d54b60 {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock_140d54b60
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct Entry_140d54b60
{
    uint8_t pad00[0x18];
    Entry_140d54b60* pNext;
};

// BSResource::EntryDBBase
class EntryDBBase_140d54b60
{
public:
    // ReleaseEntry
    void FUN_1400124f0(Entry_140d54b60* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor_140d54b60
{
    EntryDBBase_140d54b60* pDB;

    void operator()(Entry_140d54b60* apEntry, uint32_t auiBucket) const
    {
        pDB->FUN_1400124f0(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct EntryQueue_140d54b60
{
    BSNonReentrantSpinLock_140d54b60 kLock;
    Entry_140d54b60* pHead;
    Entry_140d54b60** ppTail;

    bool Pop(Entry_140d54b60*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        Entry_140d54b60* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class EntryBucketQueue_140d54b60
{
public:
    void FUN_140d54b60(const Functor_140d54b60& aFunctor);

    EntryQueue_140d54b60 kQueues[2];
    volatile long uiCurrent;
};

void EntryBucketQueue_140d54b60::FUN_140d54b60(const Functor_140d54b60& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    EntryQueue_140d54b60& kQueue = kQueues[uiBucket];
    Entry_140d54b60* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace f4m_140d54b60

// @f4 0x140d54c50
namespace f4m_140d54c50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c510(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d54c50(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c510(owner->context, node, index);
    }
}
}   // namespace f4m_140d54c50

// @f4 0x140d54d40
namespace f4m_140d54d40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_140005ae0(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_140d54d40(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_140005ae0(owner->context, node, index);
    }
}
}   // namespace f4m_140d54d40

// @f4 0x140d54e30
namespace f4m_140d54e30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140005de0(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_140d54e30(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140005de0(sink->target, node, index);
    }
}
}   // namespace f4m_140d54e30

// @f4 0x140d54f20
namespace f4m_140d54f20 {
// A resource name is three dwords.  src: PDB 1.10.155
struct ResourceID {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// Common part of every resource entry.  src: PDB 1.10.155
struct EntryBase {
    ResourceID nameId;
    unsigned int ctrl;
    void* stream;
};

// An entry waiting to be released.  src: PDB 1.10.155
struct ReleaseEntry {
    EntryBase base;
    ReleaseEntry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    unsigned int reserved;
    ReleaseEntry* pHead;
    ReleaseEntry** ppTail;
};

// 128 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue buckets[128];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall FUN_14010c390(void* database, ReleaseEntry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall FUN_140d54f20(EntryBucketQueue* queue, void** database)
{
    unsigned int step;
    for (;;)
    {
        step = queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x7F), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->buckets[step];
    ReleaseEntry* entry = nullptr;
    ReleaseEntry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        ReleaseEntry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0L);

        if (tookEntry == 0)
            break;

        FUN_14010c390(*database, entry, step);
    }
}
}   // namespace f4m_140d54f20
