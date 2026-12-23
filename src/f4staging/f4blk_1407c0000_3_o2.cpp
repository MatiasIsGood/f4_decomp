// src/f4staging/f4blk_1407c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1407c3940
namespace f4m_1407c3940 {
// src: PC_PDB_2019 0x1407c3940
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b0efd0(void*, uint64_t, uint32_t, bool);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

struct Terrain {
    uint8_t pad[0x20];
    uint32_t capacity;   // +0x20
    uint32_t size;       // +0x24
    uint8_t pad2[0x8c];
    uint32_t countB4;    // +0xb4
    uint8_t* buffer;     // +0xb8
    uint8_t* fieldC0;    // +0xc0
    uint8_t* fieldC8;    // +0xc8
};

uint8_t* FUN_1407c3940(Terrain* self)
{
    uint32_t size = self->size;
    uint32_t cap = self->capacity;
    uint32_t d = 4;
    uint32_t n = d - 3;
    if (size > cap) {
        do {
            n += d;
            size >>= 1;
            d <<= 2;
        } while (size > cap);
    }
    self->countB4 = n;
    uint32_t bytes = n * 5 * 16;
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    uint8_t* p = (uint8_t*)FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
    self->buffer = p;
    self->fieldC0 = p + 0x50;
    self->fieldC8 = p + bytes;
    return p;
}
}   // namespace f4m_1407c3940

// @f4 0x1407c39e0
namespace f4m_1407c39e0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void FUN_1407c5010(void* entry);    // destructor of the 0x50-byte pool entry

// A 0x50-byte entry of the pool; its destructor is not bound yet.
struct PoolEntry {
    ~PoolEntry() { FUN_1407c5010(this); }
    char contents[0x50];
};

// The owner of the entry pool; only the pool fields are known.
struct PoolOwner {
    void FreeEntries();

    char unknown[0xb4];
    uint32_t entryCount;     // b4
    PoolEntry* entries;      // b8
    PoolEntry* entriesUsed;  // c0
    PoolEntry* entriesEnd;   // c8
};

// src: reasoned name. Destroys every entry of the block, gives the block back to the MemoryManager and clears the pool.
void PoolOwner::FreeEntries()
{
    if (entries) {
        PoolEntry* end = entriesEnd;
        PoolEntry* entry = entries;
        do {
            entry->~PoolEntry();
            ++entry;
        } while (entry < end);
        void* block = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        entriesUsed = 0;
        entriesEnd = 0;
        entries = 0;
        entryCount = 0;
    }
}
}   // namespace f4m_1407c39e0

// @f4 0x1407c3a80
namespace f4m_1407c3a80 {
struct Settings_1407c3a80 {
    uint8_t unk00[0x35];
    uint8_t flag35;
    uint8_t flag36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Dispatcher_1407c3a80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(uint8_t enabled);
    virtual void unk170();
};

struct State_1407c3a80 {
    uint8_t unk00[0x70];
    uint8_t flag70;
};

extern Dispatcher_1407c3a80* DAT_145a544c8;
extern Dispatcher_1407c3a80* DAT_145a544d0;
extern Dispatcher_1407c3a80* DAT_145a544d8;

State_1407c3a80* FUN_1401e09a0();

void FUN_1407c3a80(Settings_1407c3a80* settings)
{
    DAT_145a544c8->unk168(settings->flag35);
    DAT_145a544d0->unk168(settings->flag35 || settings->flag36);
    DAT_145a544d8->unk168(settings->flag35 || settings->flag38);
    bool flag = settings->flag39 == 0;
    FUN_1401e09a0()->flag70 = flag;
}
}   // namespace f4m_1407c3a80

// @f4 0x1407c3b00
namespace f4m_1407c3b00 {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}

    NiPoint3 operator-() const
    {
        NiPoint3 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        return result;
    }

    float x;
    float y;
    float z;
};

// What gives the point while there is a holder.
struct PointSource {
    NiPoint3 FUN_14009b830() const;
};

// Holds the point source.
struct SourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PointSource* source;
};

// What the fallback point is read from.
struct FallbackState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    NiPoint3 point;
};

// The object everything is reached through.
struct Owner {
    FallbackState* FUN_1400f7a80();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    SourceHolder* holder;
};

extern Owner* DAT_145aa4288;

// Something that asks for the point; nothing of it is used.
struct PointUser {
    NiPoint3 FUN_1407c3b00() const;
};

// The point from the owner's source when there is a holder, else the fallback point turned around.
NiPoint3 PointUser::FUN_1407c3b00() const
{
    Owner* owner = DAT_145aa4288;
    if (owner->holder) {
        return owner->holder->source->FUN_14009b830();
    }
    NiPoint3 point = owner->FUN_1400f7a80()->point;
    return -point;
}
}   // namespace f4m_1407c3b00

// @f4 0x1407c3b80
namespace f4m_1407c3b80 {
uint64_t FUN_1407c51b0(uint64_t, uint64_t, uint64_t, uint32_t);
class DispatchInterface1407c3b80_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407c3b80_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1407c3b80_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1407c3a80(uint64_t);

extern uint64_t DAT_145a40070;
extern uint64_t DAT_145a1cc18;
extern uint64_t DAT_145a077c8;

uint64_t FUN_1407c3b80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_1407c51b0(arg2, arg3, arg4, (static_cast<uint8_t>(arg5) != 0) ? 0xa7 : 0x87);
    const uint64_t value2 = DAT_145a40070;
    reinterpret_cast<DispatchInterface1407c3b80_42*>(value2)->Invoke();
    const uint64_t value5 = DAT_145a1cc18;
    reinterpret_cast<DispatchInterface1407c3b80_4f*>(value5)->Invoke();
    const uint64_t value8 = DAT_145a077c8;
    reinterpret_cast<DispatchInterface1407c3b80_5c*>(value8)->Invoke();
    const uint64_t callResult5 = FUN_1407c3a80(arg1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x40) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x40) & 0xffffefffu);
    return callResult5;
}
}   // namespace f4m_1407c3b80

// @f4 0x1407c3c00
namespace f4m_1407c3c00 {
uint64_t FUN_1407c51b0(uint64_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_1400feb60(uint64_t);

extern uint8_t DAT_145a54482;
extern uint64_t DAT_145aa4288;

uint64_t FUN_1407c3c00(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = DAT_145a54482;
    if (value1 != 0) {
        return arg4;
    }
    FUN_1407c51b0(arg2, arg3, arg4, 0xe2);
    const uint64_t value3 = DAT_145aa4288;
    return FUN_1400feb60(value3);
}
}   // namespace f4m_1407c3c00

// @f4 0x1407c3c50
namespace f4m_1407c3c50 {
uint64_t FUN_1407c5c20(uint64_t);

uint32_t FUN_1407c3c50(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1407c5c20(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace f4m_1407c3c50

// @f4 0x1407c3c90
namespace f4m_1407c3c90 {
uint64_t FUN_1407c5c20();

uint32_t FUN_1407c3c90(uint64_t arg1, uint64_t arg2)
{
    FUN_1407c5c20();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}
}   // namespace f4m_1407c3c90

// @f4 0x1407c3cf0
namespace f4m_1407c3cf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407c3cf0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c3cf0

// @f4 0x1407c3d70
namespace f4m_1407c3d70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407c3d70(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407c3d70

// @f4 0x1407c3e00
namespace f4m_1407c3e00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407c3e00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407c3e00

// @f4 0x1407c3e20
namespace f4m_1407c3e20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407c3e20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407c3e20

// @f4 0x1407c3eb0
namespace f4m_1407c3eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407c3eb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407c3eb0

// @f4 0x1407c3f00
namespace f4m_1407c3f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407c3f00(ManagedObject* const& object)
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
}   // namespace f4m_1407c3f00
