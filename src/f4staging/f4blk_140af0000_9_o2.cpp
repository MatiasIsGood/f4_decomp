// src/f4staging/f4blk_140af0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140af92d0
namespace f4m_140af92d0 {
extern uint8_t DAT_145a66cf0;
void* FUN_1405f3550(void*);

void* FUN_140af92d0(void) {
    return FUN_1405f3550(&DAT_145a66cf0);
}
}   // namespace f4m_140af92d0

// @f4 0x140af92f0
namespace f4m_140af92f0 {
void* FUN_140af92f0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140af92f0

// @f4 0x140af93e0
namespace f4m_140af93e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af93e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af93e0

// @f4 0x140af9460
namespace f4m_140af9460 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af9460(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af9460

// @f4 0x140af94f0
namespace f4m_140af94f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140af94f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140af94f0

// @f4 0x140af9510
namespace f4m_140af9510 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140af9510(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140af9510

// @f4 0x140af9560
namespace f4m_140af9560 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140af9560 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140af9560 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140af9560* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140af9560* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140af9560(void* context, Entry140af9560** item)
{
    EntryManager140af9560* manager = DAT_1438ccfd0;
    Entry140af9560* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140af9560

// @f4 0x140af95b0
namespace f4m_140af95b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140af95b0(ManagedObject* const& object)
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
}   // namespace f4m_140af95b0

// @f4 0x140af96f0
namespace f4m_140af96f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140af96f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140af96f0

// @f4 0x140af9740
namespace f4m_140af9740 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140af9740 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140af9740 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140af9740* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140af9740* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140af9740(void* context, Entry140af9740** item)
{
    EntryManager140af9740* manager = DAT_1458cd0a0;
    Entry140af9740* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140af9740

// @f4 0x140af9790
namespace f4m_140af9790 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern void* DAT_142d1a770[];
void FUN_1420502b0();
void FUN_140d89690(unsigned __int64, void*);

Object* FUN_140af9790(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1420502b0();
	apThis->pVtable = DAT_142d1a770;
	FUN_140d89690(auiArg1, &apThis->k18);
	return apThis;
}
}   // namespace f4m_140af9790

// @f4 0x140af97f0
namespace f4m_140af97f0 {
// src: reasoned name. What virtual slot 2 returns: the value read at +0x18.
struct ReportedRecord {
    char unk00[0x18];
    uint32_t value;  // 18
};

// src: reasoned name. An object whose virtual slot 2 returns its record.
class RecordSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual ReportedRecord* GetRecord();  // 02 (reasoned name)
};

// src: reasoned name. A 32-bit value handed back.
struct ReportedValue {
    uint32_t value;  // 00
};

// src: reasoned name (a getter returning a small struct). The value of the source's record.
ReportedValue* FUN_140af97f0(ReportedValue* result, RecordSource* source)
{
    result->value = source->GetRecord()->value;
    return result;
}
}   // namespace f4m_140af97f0

// @f4 0x140af9fc0
namespace f4m_140af9fc0 {
extern unsigned char g_142d1a928[]; // Message vtable
extern unsigned char g_1438cc980[]; // memory manager
extern unsigned char g_1438cce00[]; // int memory manager init state (2 = ready)
extern unsigned char g_1438cce04[]; // int default message type
extern unsigned char g_1458d0ac8[]; // __int64 message queue
extern unsigned char g_145aa4390[]; // int first message type
extern unsigned char g_145adc590[]; // bool flag cleared on reset

struct Item {
    __int64 f00;
    char body[0x08];    // +0x08
};
struct Slot {
    __int64 f00;        // +0x00
    Item* item;         // +0x08
    __int64 used;       // +0x10
};
struct MessageVtbl {
    void (*Destroy)(__int64 self, int flags); // +0x00
};
struct Message {
    MessageVtbl* vtbl;  // +0x00
    char pad08[0x10];
    int type;           // +0x18
    int pad1C;
    __int64 data;       // +0x20
};
struct Manager {
    char pad000[0x1A0];
    char listA[0x80];       // +0x1A0
    char listB[0x208];      // +0x220
    int secondType;         // +0x428
    char pad42C[0x10];
    unsigned int slotCount; // +0x43C
    unsigned int countA;    // +0x440
    unsigned int countB;    // +0x444
    char pad448[0x10];
    Slot* slots;            // +0x458
    char pad460[0x18];
    char mapA[0x80];        // +0x478
    char mapB[0x08];        // +0x4F8
};

void FUN_1401a3530(Slot* slot);
void FUN_140aed4c0(void* map);
void FUN_140aed510(void* list);
void FUN_140aff8e0(__int64 queue, __int64 sender, int kind, Message** message);
void FUN_140b02850(void* body);
void* FUN_141b0efd0(void* heap, int size, int align, int flags);
void FUN_141b0f2e0(void* heap, void* p, int flags);
void FUN_141b0f450(void* heap, void* state);
__int64 FUN_14204a830();
void FUN_1420502b0(Message* message);

inline void EnsureHeap()
{
    if (*(int*)g_1438cce00 != 2)
        FUN_141b0f450(g_1438cc980, g_1438cce00);
}

__forceinline Message* NewMessage() // Q14: cl will not inline it twice on its own
{
    EnsureHeap();
    void* mem = FUN_141b0efd0(g_1438cc980, 40, 0, 0);
    Message* m;
    if (mem) {
        m = (Message*)mem;
        FUN_1420502b0(m);
        m->vtbl = (MessageVtbl*)g_142d1a928;
        m->type = *(int*)g_1438cce04;
        m->data = 0;
    } else {
        m = 0;
    }
    return m;
}

void FUN_140af9fc0(Manager* selfArg)
{
    Manager* self = selfArg; // Q14: copying the parameter frees its home slot for the message locals

    Slot* slot = self->slots;
    if (slot) {
        unsigned int n = self->slotCount;
        while (n != 0) {
            --n;
            if (slot->used) {
                Item* item = slot->item;
                if (item) {
                    FUN_140b02850(item->body);
                    EnsureHeap();
                    FUN_141b0f2e0(g_1438cc980, item, 0);
                }
                slot->used = 0;
                FUN_1401a3530(slot);
            }
            ++slot;
        }
    } else {
        self->slotCount = 0;
    }

    unsigned int count = self->slotCount;
    self->countA = count;
    self->countB = count;
    FUN_140aed4c0(self->mapB);
    FUN_140aed4c0(self->mapA);
    FUN_140aed510(self->listA);
    FUN_140aed510(self->listB);
    *(unsigned char*)g_145adc590 = 0;

    Message* first = NewMessage();
    int firstType = *(int*)g_145aa4390;
    Message* toDestroy;
    {   // Q14: address-taken locals live in a block that ends before the final call
        Message* secondRef;
        Message* firstRef;
        firstRef = first;
        first->type = firstType;
        __int64 queue = *(__int64*)g_1458d0ac8;
        FUN_140aff8e0(queue, FUN_14204a830(), 7, &firstRef);

        Message* second = NewMessage();
        int secondType = self->secondType;
        secondRef = second;
        second->type = secondType;
        queue = *(__int64*)g_1458d0ac8;
        FUN_140aff8e0(queue, FUN_14204a830(), 7, &secondRef);
        if (secondRef)
            secondRef->vtbl->Destroy((__int64)secondRef, 1);
        toDestroy = firstRef;
    }
    if (toDestroy)
        toDestroy->vtbl->Destroy((__int64)toDestroy, 1); // Q14: tail call through a vtable function pointer with an integer argument
}
}   // namespace f4m_140af9fc0
