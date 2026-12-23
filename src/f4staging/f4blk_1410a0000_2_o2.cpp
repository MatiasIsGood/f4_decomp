// src/f4staging/f4blk_1410a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1410a2030
namespace f4m_1410a2030 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1410a2030(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1410a2030(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1410a2030

// @f4 0x1410a2080
namespace f4m_1410a2080 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14109edb0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410a2080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14109edb0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1410a2080

// @f4 0x1410a21d0
namespace f4m_1410a21d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1410a21d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1410984d0(HashMap_1410a21d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1410a1030(HashMap_1410a21d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1410a21d0(HashMap_1410a21d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1410984d0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1410a1030(map);
    }
}
}   // namespace f4m_1410a21d0

// @f4 0x1410a22d0
namespace f4m_1410a22d0 {
struct CombatTargetLocationData;  // CombatTargetLocationData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetLocationDataArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 32  /* sizeof(CombatTargetLocationData) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 32  /* sizeof(CombatTargetLocationData) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1410a22d0

// @f4 0x1410a2360
namespace f4m_1410a2360 {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetArcArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 24  /* sizeof(CombatTargetArc) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 24  /* sizeof(CombatTargetArc) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1410a2360

// @f4 0x1410a23f0
namespace f4m_1410a23f0 {
struct CombatTargetArc;  // CombatTargetArc
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool CombatTargetArcArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(CombatTargetArc) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(CombatTargetArc) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1410a23f0

// @f4 0x1410a24c0
namespace f4m_1410a24c0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1410a24c0(char* rcx)
{
    return FUN_1411de2f0(rcx + 208, rcx);
}
}   // namespace f4m_1410a24c0

// @f4 0x1410a24d0
namespace f4m_1410a24d0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1410a24d0(char* rcx)
{
    return FUN_1411de2f0(rcx + 152, rcx);
}
}   // namespace f4m_1410a24d0

// @f4 0x1410a24e0
namespace f4m_1410a24e0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1410a24e0(char* rcx)
{
    return FUN_1411de2f0(rcx + 120, rcx);
}
}   // namespace f4m_1410a24e0

// @f4 0x1410a24f0
namespace f4m_1410a24f0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1410a24f0(char* rcx)
{
    return FUN_1411de2f0(rcx + 64, rcx);
}
}   // namespace f4m_1410a24f0

// @f4 0x1410a2500
namespace f4m_1410a2500 {
// Does nothing (an empty override or callback).
void FUN_1410a2500()
{
}
}   // namespace f4m_1410a2500

// @f4 0x1410a2510
namespace f4m_1410a2510 {
// Does nothing (an empty override or callback).
void FUN_1410a2510()
{
}
}   // namespace f4m_1410a2510

// @f4 0x1410a2520
namespace f4m_1410a2520 {
// Does nothing (an empty override or callback).
void FUN_1410a2520()
{
}
}   // namespace f4m_1410a2520

// @f4 0x1410a2530
namespace f4m_1410a2530 {
// Does nothing (an empty override or callback).
void FUN_1410a2530()
{
}
}   // namespace f4m_1410a2530

// @f4 0x1410a2540
namespace f4m_1410a2540 {
// Does nothing (an empty override or callback).
void FUN_1410a2540()
{
}
}   // namespace f4m_1410a2540

// @f4 0x1410a2550
namespace f4m_1410a2550 {
struct Vec3_1410a2550 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Owner_1410a2550 {
    uint8_t unk000[0x168];
    uint8_t unk168[0x30];
    Vec3_1410a2550 unk198;
};

bool FUN_1411eda30(Owner_1410a2550* owner, void* target);
void* FUN_141098250(void* target);
void FUN_140864230(void* object, void* data);
Vec3_1410a2550* FUN_141016240(void* target);

bool FUN_1410a2550(Owner_1410a2550* owner, void* target)
{
    bool result = FUN_1411eda30(owner, target);
    if (result)
    {
        void* object = FUN_141098250(target);
        if (object)
            FUN_140864230(object, owner->unk168);
        Vec3_1410a2550* destination = FUN_141016240(target);
        if (destination)
            *destination = owner->unk198;
    }
    return result;
}
}   // namespace f4m_1410a2550

// @f4 0x1410a26b0
namespace f4m_1410a26b0 {
// src: reasoned name

void* FUN_1410a25d0(void*, void*);

void* FUN_1410a26b0(char* rcx)
{
    return FUN_1410a25d0(rcx + 272, rcx);
}
}   // namespace f4m_1410a26b0

// @f4 0x1410a26c0
namespace f4m_1410a26c0 {
// src: reasoned name

void* FUN_1410a25d0(void*, void*);

void* FUN_1410a26c0(char* rcx)
{
    return FUN_1410a25d0(rcx + 216, rcx);
}
}   // namespace f4m_1410a26c0

// @f4 0x1410a26d0
namespace f4m_1410a26d0 {
// src: reasoned name

void* FUN_1410a25d0(void*, void*);

void* FUN_1410a26d0(char* rcx)
{
    return FUN_1410a25d0(rcx + 184, rcx);
}
}   // namespace f4m_1410a26d0

// @f4 0x1410a26e0
namespace f4m_1410a26e0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_1410a26e0();
};

void FUN_1410a25d0(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_1410a26e0()
{
    FUN_1410a25d0(&member, this);
}
}   // namespace f4m_1410a26e0

// @f4 0x1410a26f0
namespace f4m_1410a26f0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_1410a26f0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1410a26f0

// @f4 0x1410a2740
namespace f4m_1410a2740 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_1410a2740(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1410a2740

// @f4 0x1410a2790
namespace f4m_1410a2790 {
class CombatPath_1410a2790;

int FUN_1411dda00(void* state, CombatPath_1410a2790* path);
void FUN_1411d9940(CombatPath_1410a2790* path);
void FUN_1411dc520(CombatPath_1410a2790* path, int mode);

class CombatPath_1410a2790
{
public:
    char pad[0xd0];
    char state[0x10];

    void FUN_1410a2790();
};

void CombatPath_1410a2790::FUN_1410a2790()
{
    switch (FUN_1411dda00(state, this))
    {
    case 1:
        FUN_1411dc520(this, 6);
        break;
    case 2:
        FUN_1411d9940(this);
        break;
    }
}
}   // namespace f4m_1410a2790

// @f4 0x1410a27e0
namespace f4m_1410a27e0 {
// FUN_1410a27e0: asks the part at +0x98 about the object (FUN_1411dda00); on answer 1 runs FUN_1411dc520 with 6, on
// answer 2 runs FUN_1411d9940.
// src: reasoned (name unknown)

struct Object_1410a27e0;

struct Part_1410a27e0 {
    uint64_t unk00;  // 00

    int32_t FUN_1411dda00(Object_1410a27e0* a_owner);
};

struct Object_1410a27e0 {
    void FUN_1411dc520(uint32_t a_value);
    void FUN_1411d9940();
    void FUN_1410a27e0();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part_1410a27e0 part;   // 98
};

void Object_1410a27e0::FUN_1410a27e0()
{
    switch (part.FUN_1411dda00(this)) {
    case 1:
        FUN_1411dc520(6);
        break;
    case 2:
        FUN_1411d9940();
        break;
    }
}
}   // namespace f4m_1410a27e0

// @f4 0x1410a2830
namespace f4m_1410a2830 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void FUN_1410a2830(Object* object)
{
    int status = FUN_1411dda00(&object->unknown078, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_1410a2830

// @f4 0x1410a2880
namespace f4m_1410a2880 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_1410a2880(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_1410a2880

// @f4 0x1410a29e0
namespace f4m_1410a29e0 {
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
bool FUN_1410a29e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410a29e0

// @f4 0x1410a2a30
namespace f4m_1410a2a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410a2a30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410a2a30

// @f4 0x1410a2a80
namespace f4m_1410a2a80 {
// CombatTargetSelector constructor: an NiRefObject base construction followed by the derived setup.
// src: RTTI (vtable symbols ??_7NiRefObject@@6B@ and ??_7CombatTargetSelector@@6B@)

extern "C" void FUN_14089e960(void* owner, void* value);
extern "C" long DAT_145c08e70;
extern "C" char DAT_142c4cc38;
extern "C" char DAT_142d64f18;

// Install a vtable pointer for an object and keep its address for the registration that follows.
inline void SetVTable(void* volatile* slot, void* vt, void* self) {
    *slot = vt;
    (void)self;
}

struct CombatTargetSelector {
    void* volatile vtable;
    long refCount;
    void* volatile field10;
    volatile int field18;
    volatile int field1C;
    volatile int field20;

    CombatTargetSelector(void* arg, int value);
};

CombatTargetSelector::CombatTargetSelector(void* arg, int value) {
    vtable = (void*)&DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    field10 = arg;
    SetVTable(&vtable, (void*)&DAT_142d64f18, this);
    field18 = 0;
    field1C = value;
    field20 = 1;
    FUN_14089e960(field10, this);
}
}   // namespace f4m_1410a2a80

// @f4 0x1410a2ae0
namespace f4m_1410a2ae0 {
extern unsigned char DAT_142d64f18[];

void FUN_14089e9d0(void* object, void* selector);
void FUN_14108a530(void* object);

struct SelectorData
{
    void* unknown000;
    uint8_t unknown008[0x8];
    void* unknown010;
};

void FUN_1410a2ae0(SelectorData* object)
{
    object->unknown000 = DAT_142d64f18;
    void* source = object->unknown010;
    if (source != NULL)
        FUN_14089e9d0(source, object);
    FUN_14108a530(object);
}
}   // namespace f4m_1410a2ae0

// @f4 0x1410a2b20
namespace f4m_1410a2b20 {
// Does nothing (an empty override or callback).
void FUN_1410a2b20()
{
}
}   // namespace f4m_1410a2b20

// @f4 0x1410a2b30
namespace f4m_1410a2b30 {
// Stand-in types for the objects this check walks.  Field offsets mirror their use in the game.
struct SourceInner {
    char pad00[0x40];
    void* unk40;
};

struct Source {
    char pad00[0x2d0];
    uint32_t flags2d0;
    char pad_d4[0x328 - 0x2d4];
    SourceInner* unk328;
};

struct TargetVTable {
    char pad00[0x3f0];
    bool (*canMatch)(struct Target*);
};

struct Target {
    TargetVTable* vtable;
};

extern bool DAT_1437cbf98;

bool FUN_14102b330(void* p);
void* FUN_14040f1d0(void* p);
void* FUN_14047f500(Target* p);
bool FUN_1410b7960(Source* s, void* p);

bool FUN_1410a2b30(Source* src, Target* target)
{
    if (target) {
        SourceInner* inner = src->unk328;
        void* arg = inner->unk40;
        if (FUN_14102b330(arg)) {
            if (DAT_1437cbf98) {
                void* left = FUN_14040f1d0(src);
                void* right = FUN_14040f1d0(target);
                if (left != right && !FUN_1410b7960(src, FUN_14047f500(target)))
                    return false;
            }
            unsigned char bit = (unsigned char)(src->flags2d0 >> 26);
            if ((bit & 1) && target->vtable->canMatch(target))
                return false;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410a2b30

// @f4 0x1410a2be0
namespace f4m_1410a2be0 {
// src: PC_PDB_2019 0x1410a2be0

class Actor;
class TESForm;
class HandleManager;
class CombatController;
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

class NiRefObject {
public:
    virtual void ReleaseRef() throw();
    virtual void DecRef() throw();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiUnk) throw();
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiFlags) throw();
};

template <class T1, class T2, class T3, class T4>
class CombatObjectT {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatTargetSelector : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    char m_pad00[8];
    CombatController* pCombatController;
    ActorPtrHandle hTarget;
    enum PRIORITY { PRIORITY_None = 0 } ePriority;
    CombatFlagsT<int> Flags;

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x1410a2be0
void CombatTargetSelector::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);

    {
        ActorPtrHandle hc = hTarget;
        NiPointer<Actor> sp;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, sp);
        struct ActorRef { Actor* p; };
        ActorRef ar = { sp };
        apSaveGameBuffer->SaveFormID((const TESForm*)ar.p, 0);
        if (ar.p)
            releaseRefr(ar.p);
    }

    apSaveGameBuffer->SaveDataEndian(&ePriority, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1410a2be0

// @f4 0x1410a2c90
namespace f4m_1410a2c90 {
class BGSLoadFormBuffer;

struct SavedTargetData {
    uint8_t unknown00[0x10];
    void* cachedTarget;
    uint32_t targetFormID;
    uint32_t value1C;
    uint8_t value20[8];
};

void FUN_14108b4c0(SavedTargetData* data, BGSLoadFormBuffer* buffer);
void FUN_14001de60(BGSLoadFormBuffer* buffer, uint32_t* formID);
void FUN_140d06e20(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void FUN_1408ab020(void* field, BGSLoadFormBuffer* buffer);

// src: reasoned name (loads the saved fields after the base data: clears the cached target, reads its form id, a
// 32-bit value and the trailing member)
void FUN_1410a2c90(SavedTargetData* data, BGSLoadFormBuffer* buffer)
{
    FUN_14108b4c0(data, buffer);
    data->cachedTarget = nullptr;
    FUN_14001de60(buffer, &data->targetFormID);
    FUN_140d06e20(buffer, &data->value1C, 4, 4);
    FUN_1408ab020(data->value20, buffer);
}
}   // namespace f4m_1410a2c90

// @f4 0x1410a2cf0
namespace f4m_1410a2cf0 {
// Does nothing (an empty override or callback).
void FUN_1410a2cf0()
{
}
}   // namespace f4m_1410a2cf0

// @f4 0x1410a2d00
namespace f4m_1410a2d00 {
extern uint32_t DAT_145ad8714, DAT_145ad8710;
extern const char DAT_142d64f60[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelector; caches the registered type ID.
uint32_t FUN_1410a2d00() {
    if (!(DAT_145ad8714 & 1)) {
        DAT_145ad8714 |= 1;
        return DAT_145ad8710 = FUN_14108a550(DAT_142d64f60);
    }
    return DAT_145ad8710;
}
}   // namespace f4m_1410a2d00

// @f4 0x1410a2d40
namespace f4m_1410a2d40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int DAT_145ad85a4;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d64f18[];
extern unsigned char DAT_142d64f88[];
void FUN_14087a350(void*, int, void*);
void FUN_14089e960(void*, void*, int);
void FUN_1409b3be0(void*, void*);
void FUN_1410a48f0();

void* FUN_1410a2d40(Object* apArg1, void* apArg2, int apArg3)
{
    StackObj20 tmp;
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m10 = apArg2;
    (&apArg1->m0)[0] = DAT_142d64f18;
    apArg1->m18 = 0;
    apArg1->m1c = apArg3;
    apArg1->m20 = 1;
    FUN_14089e960((&apArg1->m10)[0], apArg1, apArg3);
    (&apArg1->m0)[0] = DAT_142d64f88;
    apArg1->m28 = 0xff7fffff;
    apArg1->m2c = 0xff7fffff;
    FUN_1409b3be0(&tmp, apArg1);
    void* value = apArg1->m10;
    tmp.m10 = (void*)FUN_1410a48f0;
    FUN_14087a350(value, DAT_145ad85a4, &tmp);
    return apArg1;
}
}   // namespace f4m_1410a2d40

// @f4 0x1410a2de0
namespace f4m_1410a2de0 {
extern "C" void* DAT_142d64f88;
extern "C" void* DAT_142d64f18;
extern "C" int DAT_145ad85a4;
extern "C" void FUN_1409b3be0(void* self, void* obj);
extern "C" void FUN_14087ecd0(void* self, int a, void* b);
extern "C" void FUN_14089e9d0(void* self, void* obj);
extern "C" void FUN_14108a530(void* self);

struct CombatTargetSelectorStandard_1410a2de0 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_1410a2de0(CombatTargetSelectorStandard_1410a2de0* self)
{
    self->vtable = &DAT_142d64f88;
    if (self->unk10 != nullptr) {
        uint8_t local[16];
        FUN_1409b3be0(local, self);
        FUN_14087ecd0(self->unk10, DAT_145ad85a4, local);
    }
    void* p = self->unk10;
    self->vtable = &DAT_142d64f18;
    if (p != nullptr) {
        FUN_14089e9d0(p, self);
    }
    FUN_14108a530(self);
}
}   // namespace f4m_1410a2de0

// @f4 0x1410a2fc0
namespace f4m_1410a2fc0 {
struct Object;
struct Localm18;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm18
{
	char pad00[0x10];
};

extern unsigned int DAT_145ad85a4;
void FUN_1409b3be0(void*, Object*);
void FUN_14087ecd0(unsigned __int64, unsigned int, void*);

void FUN_1410a2fc0(Object* apThis)
{
	Localm18 kLocalm18;
	if (apThis->u10)
	{
	FUN_1409b3be0(&kLocalm18, apThis);
	FUN_14087ecd0(apThis->u10, DAT_145ad85a4, &kLocalm18);
	apThis->u10 = 0;
	return;
	}
	apThis->u10 = 0;
}
}   // namespace f4m_1410a2fc0
