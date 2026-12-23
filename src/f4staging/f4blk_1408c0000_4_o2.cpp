// src/f4staging/f4blk_1408c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1408c40b0
namespace f4m_1408c40b0 {
struct UnkTable_1408c40b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1408c40b0
{
    uint64_t unk00;
    UnkTable_1408c40b0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1408c2780(UnkTable_1408c40b0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1408c40b0(UnkOwner_1408c40b0* owner, uint64_t* key)
{
    UnkTable_1408c40b0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1408c2780(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1408c40b0

// @f4 0x1408c4100
namespace f4m_1408c4100 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1408c2780(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1408c4100(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1408c2780(table, entries, count, key, &removed);
}
}   // namespace f4m_1408c4100

// @f4 0x1408c4120
namespace f4m_1408c4120 {
struct HashMap_1408c4120
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1408c2780(HashMap_1408c4120* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1408c4120(HashMap_1408c4120* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1408c2780(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1408c4120

// @f4 0x1408c4190
namespace f4m_1408c4190 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1408c4190(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1408c4190

// @f4 0x1408c4330
namespace f4m_1408c4330 {
struct HashMap_1408c4330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1408c2b90(HashMap_1408c4330* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1408c3fa0(HashMap_1408c4330* map);

void FUN_1408c4330(HashMap_1408c4330* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1408c2b90(map, map->entries, keyHash, key, value, &result))
        FUN_1408c3fa0(map);
}
}   // namespace f4m_1408c4330

// @f4 0x1408c4480
namespace f4m_1408c4480 {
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
bool FUN_1408c4480(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c4480

// @f4 0x1408c44d0
namespace f4m_1408c44d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408c44d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408c44d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408c44d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408c44d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408c44d0(void* context, Entry1408c44d0** item)
{
    EntryManager1408c44d0* manager = DAT_1458cd0a0;
    Entry1408c44d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408c44d0

// @f4 0x1408c4520
namespace f4m_1408c4520 {
namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern const __m128 DAT_142c5aed0;  // DirectX::g_XMIdentityR2 { 0, 0, 1, 0 }
extern const __m128 DAT_142c5af30;  // DirectX::g_XMNegateX { -1, 1, 1, 1 }

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

// 3x3 rotation stored as three 16-byte rows (x, y, z, pad).
class NiMatrix3 {
public:
    __m128 entry[3];  // row storage; name inferred

    // Inline copy of NiMatrix3::MakeZRotation (0x140187f70): DirectX::XMMatrixRotationZ(-angle), first three rows.
    void MakeZRotation(float angle) {
        float sinAngle;
        float cosAngle;
        DirectX::XMScalarSinCos(&sinAngle, &cosAngle, -angle);

        // x = cos, y = sin, z = 0, w = 0
        const __m128 row0 = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
        // x = sin, y = cos, z = 0, w = 0, then x = -sin
        __m128 row1 = _mm_shuffle_ps(row0, row0, _MM_SHUFFLE(3, 2, 0, 1));
        row1 = _mm_mul_ps(row1, DAT_142c5af30);
        const __m128 row2 = DAT_142c5aed0;

        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), row0);
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), row1);
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), row2);
    }
};

class BSUtilities {
public:
    static void RotateVector(const NiPoint3&, float, NiPoint3&, unsigned int);
};

extern "C" unsigned int DAT_145a5cfcc;

namespace CombatMathUtilities {
    template<class T>
    class ShapeT {
    protected:
        unsigned short uiUnknown00; // meaning unknown
        unsigned char uiUnknown02; // meaning unknown
        unsigned char uiUnknown03; // meaning unknown
    public:
        ShapeT() {
            const unsigned int type = DAT_145a5cfcc;
            uiUnknown00 = 0;
            uiUnknown02 = static_cast<unsigned char>(type);
            uiUnknown03 = 0;
        }
    };

    class Box : public ShapeT<Box> {
    public:
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;

        Box(const NiPoint3&, const NiPoint3&, const NiPoint3&, float);
    };
}

// src: PC_PDB_2019 0x1408c4520
CombatMathUtilities::Box::Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset,
                              const NiPoint3& arMaxOffset, float afRotation)
    : HalfExtents((arMaxOffset - arMinOffset) * 0.5f)
{
    const NiPoint3 midpoint = (arMinOffset + arMaxOffset) * 0.5f;
    BSUtilities::RotateVector(midpoint, -afRotation, Center, 2);
    Center.x += arPoint.x;
    Center.y += arPoint.y;
    Center.z += arPoint.z;

    Orientation.MakeZRotation(afRotation);
}
}   // namespace f4m_1408c4520

// @f4 0x1408c4bb0
namespace f4m_1408c4bb0 {
// src: PC_PDB_2019 0x1408c4bb0
// CombatMathUtilities::ShapeCollection::RemoveShapes removes every shape whose ID matches.

// The removal helper's predicate: bool (const GenericShape&, unsigned short).
// src: PC_PDB_2019 0x140987ec0
typedef bool (*ShapePredicate)(const void* shape, unsigned short shapeID);
extern "C" bool DAT_1408cd250(const void* shape, unsigned short shapeID);

// src: PC_PDB_2019 0x140987ec0
extern "C" void FUN_140987ec0(void* shapes, const unsigned short* value, const ShapePredicate* predicate);

void FUN_1408c4bb0(void* self, unsigned short ausShapeID)
{
    ShapePredicate predicate = &DAT_1408cd250;
    void* selfcopy = self;
    FUN_140987ec0(selfcopy, &ausShapeID, &predicate);
}
}   // namespace f4m_1408c4bb0

// @f4 0x1408c4be0
namespace f4m_1408c4be0 {
template <class T>
class CombatFlagsT {
public:
    bool IsBitSet(T aBit) const { return (Flags & aBit) != 0; }

    T Flags;
};

namespace CombatMathUtilities {

class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// A shape of any type; 0xA0 bytes, of which this function reads only the Shape header.
class GenericShape : public Shape {
public:
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
};

} // namespace CombatMathUtilities

// Inline storage for N elements; the high bit of the capacity word says the elements are local.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }
    const T* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }

    unsigned int uiCapacityAndFlag;
    union {
        T* pHeap;
        T Local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N> {
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int i) const { return this->GetData()[i]; }

    unsigned int uiSize;
};

namespace CombatMathUtilities {

typedef bool (*ShapeIntersectionFunc)(const GenericShape& arShapeA, const Shape& arShapeB);

} // namespace CombatMathUtilities

// The intersection test table, indexed by the two shape types; filled in at runtime (.data bss).
extern CombatMathUtilities::ShapeIntersectionFunc** DAT_145a5cf50;

namespace CombatMathUtilities {

class ShapeCollection {
public:
    bool CheckIntersection(const Shape& arShape) const;

    BSTSmallArray<GenericShape, 2> ShapeArray;
};

// src: PC_PDB_2019 0x1408c4be0
bool ShapeCollection::CheckIntersection(const Shape& arShape) const {
    bool bResult = true;
    for (unsigned int i = 0; i < ShapeArray.GetSize() && bResult; ++i) {
        const GenericShape& shape = ShapeArray[i];
        const bool bIntersects = DAT_145a5cf50[shape.ucType][arShape.ucType](shape, arShape);
        bResult = bIntersects != ShapeArray[i].Flags.IsBitSet(1);
    }
    return bResult;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408c4be0

// @f4 0x1408c4ca0
namespace f4m_1408c4ca0 {
struct ConditionQuery {
    uint8_t unk00[2];
    uint8_t type;
};

struct ConditionEntry {
    uint8_t unk00[2];
    uint8_t type;
    uint8_t negate : 1;
    uint8_t unkBits : 7;
    uint8_t unk04[0x9c];
};

typedef bool (*ConditionTest)(ConditionEntry* entry, ConditionQuery* query);
extern ConditionTest** DAT_145a5cf50;

struct ConditionList {
    bool FUN_1408c4ca0(ConditionQuery* query);

    ConditionEntry* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    ConditionEntry* heap;
    uint8_t unk10[0x138];
    uint32_t count;
};

// Whether any condition (respecting its negate bit) passes for the query.
bool ConditionList::FUN_1408c4ca0(ConditionQuery* query) {
    bool result = false;
    for (uint32_t i = 0; i < count; ++i) {
        if (result) {
            break;
        }
        ConditionEntry* entry = &((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i];
        bool passed = DAT_145a5cf50[entry->type][query->type](entry, query);
        result = passed != ((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i].negate;
    }
    return result;
}
}   // namespace f4m_1408c4ca0

// @f4 0x1408c4f40
namespace f4m_1408c4f40 {
void FUN_1408c7920(void* self, void* arg, float* a, float* b);
void QueryPair_1408c4f40(void* self, void* arg) { float a = 0.0f; float b = 0.0f; FUN_1408c7920(self, arg, &a, &b); }
}   // namespace f4m_1408c4f40

// @f4 0x1408c4fe0
namespace f4m_1408c4fe0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere's centre lies within its radius of the segment.
bool FUN_1408c4fe0(const float* segment, SphereShape* sphere)
{
    float radius = sphere->radius;
    return FUN_1408c5e00(segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c4fe0
