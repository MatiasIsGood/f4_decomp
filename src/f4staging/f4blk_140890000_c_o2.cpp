// src/f4staging/f4blk_140890000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14089c120
namespace f4m_14089c120 {
void FUN_14086c050(void*, int);

void FUN_14089c120(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14089c120

// @f4 0x14089c150
namespace f4m_14089c150 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_14089c270(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_14089c150(void* arg2);
};

void Context140886780::FUN_14089c150(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_14089c270(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_14089c150

// @f4 0x14089c270
namespace f4m_14089c270 {
// The static blackboard member array: a BSTArray of member pointers plus its size.
// src: PDB 1.10.155 CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >
struct CombatStaticBlackboardMemberArray {
    BSTArrayHeapAllocator memberArrayAllocator;  // src: PDB 1.10.155 BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>
    BSTArrayBase memberArrayBase;                // src: PDB 1.10.155 BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>
    unsigned int uiMemberSize;                   // src: PDB 1.10.155
};

extern "C" {
    // src: PDB 1.10.155 BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void __fastcall FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
    // src: PDB 1.10.155 BSTArrayBase::BSTArrayBase
    void __fastcall FUN_141b10d00(BSTArrayBase* base);
    // Register a cleanup callback to run at process exit.
    int __cdecl FUN_142936bcc(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl FUN_142bc5630();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long DAT_145a5cc30;                     // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int DAT_145a5cc58;                               // local static guard
extern "C" CombatStaticBlackboardMemberArray DAT_145a5cc38; // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> > >::QInstance
extern "C" CombatStaticBlackboardMemberArray* FUN_14089c270()
{
    long state = DAT_145a5cc30;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&DAT_145a5cc30, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = DAT_145a5cc30;
            } while (state == 1);
        }
    }

    int guard = DAT_145a5cc58;
    if ((guard & 1) == 0)
    {
        DAT_145a5cc58 = guard | 1;
        FUN_141b10fd0(&DAT_145a5cc38.memberArrayAllocator);
        FUN_141b10d00(&DAT_145a5cc38.memberArrayBase);
        FUN_142936bcc(FUN_142bc5630);
    }

    CombatStaticBlackboardMemberArray* instance = &DAT_145a5cc38;
    if (state == 0)
    {
        _mm_mfence();
        DAT_145a5cc30 = 2;
    }
    return instance;
}
}   // namespace f4m_14089c270

// @f4 0x14089c370
namespace f4m_14089c370 {
extern "C" void FUN_14089c3e0(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);
extern "C" void FUN_1402f80c0(void* self, void* arg);
extern "C" void FUN_1402abb20(void* self, void* arg);
extern "C" void FUN_140e8f180(void* self, void* arg);

struct Cls_14089c370 {
    void* base;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void FUN_14089c370(Cls_14089c370* self, Cls_14089c370* arg, void* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(arg->base) + arg->offset120;
    FUN_14089c3e0(base, out);
    FUN_14108bbf0(out, *reinterpret_cast<void**>(base));
    FUN_1402f80c0(base + 8, out);
    FUN_1402abb20(base + 0x18, out);
    FUN_140e8f180(base + 0x1c, out);
}
}   // namespace f4m_14089c370

// @f4 0x14089c3d0
namespace f4m_14089c3d0 {
// Does nothing (an empty override or callback).
void FUN_14089c3d0()
{
}
}   // namespace f4m_14089c3d0

// @f4 0x14089c3e0
namespace f4m_14089c3e0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_14089c270(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_14089c3e0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_14089c270(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14089c3e0

// @f4 0x14089c4b0
namespace f4m_14089c4b0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14089c4b0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14089a190(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14089c4b0 {
    void FUN_14089c4b0(BehaviorThread14089c4b0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14089c4b0::FUN_14089c4b0(BehaviorThread14089c4b0* thread)
{
    FUN_14089a190(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14089c4b0

// @f4 0x14089c4c0
namespace f4m_14089c4c0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Throw_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14089c4c0

// @f4 0x14089c4f0
namespace f4m_14089c4f0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_14089c4f0(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_14089c4f0(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14089c4f0

// @f4 0x14089c500
namespace f4m_14089c500 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_14089c500(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_14089c500(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_14089c500

// @f4 0x14089c510
namespace f4m_14089c510 {
extern void FUN_1410bf220(void* value);

void FUN_14089c510(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_14089c510

// @f4 0x14089c520
namespace f4m_14089c520 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14089c520(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14089c520

// @f4 0x14089c540
namespace f4m_14089c540 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14089c540(void **item);
};

bool HolderStub::FUN_14089c540(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14089c540

// @f4 0x14089c580
namespace f4m_14089c580 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_14089c580(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_14089c580(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14089c580

// @f4 0x14089c590
namespace f4m_14089c590 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14089c590(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14089c590

// @f4 0x14089c5e0
namespace f4m_14089c5e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14089c5e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14089c5e0
