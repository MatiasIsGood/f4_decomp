// src/f4staging/f4blk_141000000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141005930
namespace f4m_141005930 {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

// A moving body: where it started, two working vectors and the direction it travels in.
struct MovingBody
{
    void* vtable;
    void* owner;
    void* data;
    NiPoint3 origin;
    NiPoint3 velocity;
    NiPoint3 extent;
    NiPoint3 direction;

    uint32_t FUN_141005930(const MovingBody* other, float t) const;
};

// Returns 1 when other's direction point lies ahead of (or level with) this body at time t, measured along its direction. (0 otherwise)
uint32_t MovingBody::FUN_141005930(const MovingBody* other, float t) const
{
    NiPoint3 position = direction * t + origin;
    return direction.Dot(other->direction - position) >= 0.0f;
}
}   // namespace f4m_141005930

// @f4 0x1410059c0
namespace f4m_1410059c0 {
extern void* DAT_142d19240;

extern void FUN_14100da70(float*, uint32_t, uint8_t);
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

struct Functor_1410059c0 {
    void* vftable;
    void* allocator;
};

struct Obj_1410059c0 {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint8_t m_o10[0x78];
    uint8_t m_o88[1];
};

void FUN_1410059c0(Obj_1410059c0* self, float arg2, uint32_t arg3, uint8_t arg4) {
    FUN_14100da70(&arg2, arg3, arg4);
    Functor_1410059c0 functor;
    functor.vftable = &DAT_142d19240;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(self->m_o88, &functor, self->m_o0 & 0x7FFFFFFF, 4);
    if (idx != 0xFFFFFFFF) {
        float* base = (self->m_o0 & 0x80000000) ? (float*)&self->m_o8 : (float*)self->m_o8;
        float* elem = base + idx;
        if (elem) {
            *elem = arg2;
        }
    }
}
}   // namespace f4m_1410059c0

// @f4 0x141005a60
namespace f4m_141005a60 {
struct CombatCoverSegment;

__int64 __fastcall FUN_141005a60(CombatCoverSegment *arCoverSegment, __int64 *a2)
{
    __int64 v2 = *a2;
    if (*a2 != 0)
    {
        __int64 pCoverLocation = *(__int64 *)arCoverSegment;
        *(__int64 *)(v2 + 0x10) = *(__int64 *)pCoverLocation;
        *(uint16_t *)(v2 + 0x18) = *(uint16_t *)(pCoverLocation + 8);
        *(uint32_t *)(v2 + 0x20) = *(uint32_t *)(pCoverLocation + 0x10);
        *(uint32_t *)(v2 + 0x28) = *(uint32_t *)(pCoverLocation + 0x18);
        *(uint32_t *)(v2 + 0x2C) = *(uint32_t *)(pCoverLocation + 0x1C);
        *(uint32_t *)(v2 + 0x30) = *(uint32_t *)(pCoverLocation + 0x20);
        *(uint32_t *)(v2 + 0x34) = *(uint32_t *)(pCoverLocation + 0x24);
        *(uint32_t *)(v2 + 0x38) = *(uint32_t *)(pCoverLocation + 0x28);
        *(uint32_t *)(v2 + 0x3C) = *(uint32_t *)(pCoverLocation + 0x2C);
        *(uint32_t *)(v2 + 0x40) = *(uint32_t *)(pCoverLocation + 0x30);
        *(uint32_t *)(v2 + 0x44) = *(uint32_t *)(pCoverLocation + 0x34);
        *(uint32_t *)(v2 + 0x48) = *(uint32_t *)(pCoverLocation + 0x38);
        *(uint32_t *)(v2 + 0x4C) = *(uint32_t *)(pCoverLocation + 0x3C);
        *(uint32_t *)(v2 + 0x50) = *(uint32_t *)(pCoverLocation + 0x40);
        *(uint32_t *)(v2 + 0x54) = *(uint32_t *)(pCoverLocation + 0x44);
        *(uint32_t *)(v2 + 0x58) = *(uint32_t *)(pCoverLocation + 0x48);
        *(uint32_t *)(v2 + 0x5C) = *(uint32_t *)(pCoverLocation + 0x4C);
        *(uint16_t *)(v2 + 0x60) = *(uint16_t *)(pCoverLocation + 0x50);
        *(uint16_t *)(v2 + 0x62) = *(uint16_t *)(pCoverLocation + 0x52);
    }
    return 1;
}
}   // namespace f4m_141005a60

// @f4 0x141005b10
namespace f4m_141005b10 {
struct TargetStruct
{
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int32_t FUN_141005b10(void* rcx, TargetStruct** rdx)
{
    TargetStruct* obj = rdx[0];

    if (obj != nullptr)
    {
        obj->flags |= 0x8000;
    }

    return 1;
}
}   // namespace f4m_141005b10

// @f4 0x141005b30
namespace f4m_141005b30 {
struct FUN_141005b30_Struct {
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int FUN_141005b30(FUN_141005b30_Struct* self)
{
    FUN_141005b30_Struct* target = *reinterpret_cast<FUN_141005b30_Struct**>(self);
    if (target != nullptr) {
        target->flags |= 0x8000;
    }
    return 1;
}
}   // namespace f4m_141005b30

// @f4 0x141005b50
namespace f4m_141005b50 {
// FUN_141005b50: returns the address of FUN_141005b30.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void FUN_141005b30();
void* FUN_141005b50(void* self) { return (void*)&FUN_141005b30; }
}   // namespace f4m_141005b50

// @f4 0x141005b60
namespace f4m_141005b60 {
void* FUN_141005b60(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141005b60

// @f4 0x141005b70
namespace f4m_141005b70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x4c];
    uint32_t m4c;
};

extern "C" void FUN_141b107a0(void*, int, int);
extern "C" unsigned char FUN_1410063d0(Object3*, void*, uint32_t, void*, void*, void*);
extern "C" void FUN_141007800(Object3*);

int FUN_141005b70(Object* apArg1, Object4* apArg2)
{
    uint32_t key = apArg2->m4c;
    uint32_t hash;
    char prev;
    Object3* table = (Object3*)((uint8_t*)apArg1->m0 + 0x10);

    FUN_141b107a0(&hash, key, 0);
    uint32_t hashValue = hash;

    if (FUN_1410063d0(table, table->m20, hashValue, &key, &apArg2, &prev) == 0)
    {
        do
        {
            FUN_141007800(table);
        } while (FUN_1410063d0(table, table->m20, hashValue, &key, &apArg2, &prev) == 0);
    }

    return 1;
}
}   // namespace f4m_141005b70

// @f4 0x141005c20
namespace f4m_141005c20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141005c20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141005c20

// @f4 0x141005ca0
namespace f4m_141005ca0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141005ca0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141005ca0

// @f4 0x141005d30
namespace f4m_141005d30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141005d30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141005d30

// @f4 0x141005d50
namespace f4m_141005d50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141005d50(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141005d50

// @f4 0x141005da0
namespace f4m_141005da0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141005da0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141005da0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141005da0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141005da0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141005da0(void* context, Entry141005da0** item)
{
    EntryManager141005da0* manager = DAT_1438ccfd0;
    Entry141005da0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141005da0

// @f4 0x141005df0
namespace f4m_141005df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141005df0(ManagedObject* const& object)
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
}   // namespace f4m_141005df0

// @f4 0x141005ec0
namespace f4m_141005ec0 {
struct ScatterTableEntry141005ec0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141005ec0* next;
};

struct ScatterTable141005ec0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141005ec0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141005ec0(ScatterTable141005ec0* table, ScatterTableEntry141005ec0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141005ec0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141005ec0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141005ec0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141005ec0
