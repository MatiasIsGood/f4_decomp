// src/f4staging/f4blk_140830000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140837030
namespace f4m_140837030 {
struct UnkTable_140837030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140837030
{
    uint64_t unk00;
    UnkTable_140837030 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140835d60(UnkTable_140837030* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140837030(UnkOwner_140837030* owner, uint64_t* key)
{
    UnkTable_140837030* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140835d60(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140837030

// @f4 0x140837080
namespace f4m_140837080 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140835d60(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140837080(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140835d60(table, entries, count, key, &removed);
}
}   // namespace f4m_140837080

// @f4 0x1408370a0
namespace f4m_1408370a0 {
struct HashMap_1408370a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140835d60(HashMap_1408370a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1408370a0(HashMap_1408370a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140835d60(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1408370a0

// @f4 0x1408370f0
namespace f4m_1408370f0 {
class Ref_1428dcc80 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack_1428dcc80 {
    Ref_1428dcc80** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void FUN_1408370f0(Stack_1428dcc80* stack)
{
    Ref_1428dcc80* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace f4m_1408370f0

// @f4 0x140837130
namespace f4m_140837130 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140837130(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140836d00(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140837130(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140836d00(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140837130

// @f4 0x140837280
namespace f4m_140837280 {
struct HashMap_140837280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140836030(HashMap_140837280* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140836f00(HashMap_140837280* map);

void FUN_140837280(HashMap_140837280* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140836030(map, map->entries, keyHash, key, value, &result))
        FUN_140836f00(map);
}
}   // namespace f4m_140837280

// @f4 0x140837310
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140837310 {
// hkMath::hkSse_floatTwo is the game's (2, 2, 2, 2) reciprocal constant; here it
// is bound under its address in the executable.
#define hkSse_floatTwo DAT_142db9e90

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
}; // src: PDB 1.10.155

class hknpRayCastQuery
{
public:
	hknpCollisionFilter* m_filter;
	unsigned int m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
	unsigned char m_levelOfDetail;
	unsigned char m_headerPad[7];
	hkcdRay m_ray;
}; // src: PDB 1.10.155

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd);
}; // src: PDB 1.10.155

// Sets the pick ray's origin and direction and the per-component reciprocal of
// the direction; the low 24 bits of the reciprocal's w lane carry the sign mask
// of the direction's components.
// src: PC_PDB_2019 0x140837310
void bhkPickData::SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
{
	hkVector4f dir;
	dir.setSub(arEnd, arStart);
	dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>()); // the (1, 1, 1, 1) constant
	dir.zeroIfTrue(dir.equalZero());

	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);

	const int signBits = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	invDir.setInt24W(signBits);

	npCastQuery.m_ray.m_direction = dir;
	npCastQuery.m_ray.m_invDirection = invDir;
	npCastQuery.m_ray.m_origin = arStart;
}
}   // namespace f4m_140837310
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140837480
namespace f4m_140837480 {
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
bool FUN_140837480(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140837480

// @f4 0x1408374d0
namespace f4m_1408374d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408374d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408374d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408374d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408374d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408374d0(void* context, Entry1408374d0** item)
{
    EntryManager1408374d0* manager = DAT_1458cd0a0;
    Entry1408374d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408374d0

// @f4 0x140837520
namespace f4m_140837520 {
// src: reasoned name. A best-so-far record: the smallest distance seen (starts at the largest float), a second float
// and a count.
struct NearestRecord {
    float distance;  // 00
    float second;    // 04
    uint32_t count;  // 08
};

// src: reasoned name (a constructor, written out). Starts the record empty; returns it.
NearestRecord* FUN_140837520(NearestRecord* record)
{
    record->distance = 3.402823466e+38f;
    record->second = 0.0f;
    record->count = 0;
    return record;
}
}   // namespace f4m_140837520

// @f4 0x140837540
namespace f4m_140837540 {
// src: reasoned name. A float and four 16-bit fields.
struct FloatAndWords {
    float value;     // 00
    uint16_t w4;     // 04
    uint16_t w6;     // 06
    uint16_t w8;     // 08
    uint16_t wA;     // 0A
};

// src: reasoned name. Sets the value and two words; with the flag also copies the last word into +8 and clears +4.
void FUN_140837540(FloatAndWords* fields, uint16_t w6, float value, uint16_t w, bool both)
{
    fields->value = value;
    fields->w6 = w6;
    fields->wA = w;
    if (both) {
        fields->w8 = w;
        fields->w4 = 0;
    }
}
}   // namespace f4m_140837540

// @f4 0x140837570
namespace f4m_140837570 {
// src: reasoned name. The fields this function touches.
struct Record_140837570 {
    char unk0[0x4];
    uint16_t used;  // 4
    char unk6[0x2];
    uint16_t current;  // 8
    uint16_t initial;  // a
};

// src: reasoned name. Clears the used count and resets the current value to the initial one.
void FUN_140837570(Record_140837570* record)
{
    record->used = 0;
    record->current = record->initial;
}
}   // namespace f4m_140837570

// @f4 0x140837590
namespace f4m_140837590 {
// src: reasoned name. A 16-bit use count at +8.
struct HalfWordCounter {
    char unk00[8];
    uint16_t count;  // 08
};

// src: reasoned name. Whether the count was already zero; otherwise takes one off it.
bool FUN_140837590(HalfWordCounter* counter)
{
    uint16_t count = counter->count;
    bool empty = count == 0;
    if (count) {
        counter->count = count - 1;
    }
    return empty;
}
}   // namespace f4m_140837590

// @f4 0x1408375b0
namespace f4m_1408375b0 {
struct Actor;
struct MovementContext;

struct MovementProbe
{
    uint32_t flags;
    uint16_t elapsedSamples;
    uint16_t sampleInterval;

    bool FUN_1408375b0(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate);
};

extern bool DAT_14374d0a8;
extern float DAT_14374d120;
bool FUN_14040f230(Actor* actor);
void FUN_140838ac0(__m128* direction, Actor* actor, float timeStep);
bool FUN_140837c90(MovementProbe* probe, MovementContext* context, Actor* actor,
                   const __m128* direction, bool allowUpdate);

bool MovementProbe::FUN_1408375b0(MovementContext* context, Actor* actor, float timeStep, bool allowUpdate)
{
    ++elapsedSamples;
    if (elapsedSamples >= sampleInterval && DAT_14374d0a8)
    {
        const float adjustedTime = FUN_14040f230(actor) ? DAT_14374d120 * timeStep : timeStep;
        __m128 direction;
        FUN_140838ac0(&direction, actor, adjustedTime);
        return FUN_140837c90(this, context, actor, &direction, allowUpdate);
    }
    return false;
}
}   // namespace f4m_1408375b0

// @f4 0x140837a00
namespace f4m_140837a00 {
extern "C" void* FUN_140dadbf0(void* self);
extern "C" void* DAT_1465948e0;

extern "C" float FUN_140837a00(void* self, void* obj)
{
    float result = 0.0f;
    void* p = FUN_140dadbf0(obj);
    if (*reinterpret_cast<void**>(p) != nullptr) {
        void* q = FUN_140dadbf0(obj);
        void* v = *reinterpret_cast<void**>(q);
        void** vtbl = *reinterpret_cast<void***>(v);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vtbl[3])(v, &DAT_1465948e0);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(r);
            typedef void (__fastcall *Fn48)(void*, float*);
            reinterpret_cast<Fn48>(vtbl2[9])(r, &result);
        }
    }
    return result;
}
}   // namespace f4m_140837a00

// @f4 0x140837a60
namespace f4m_140837a60 {
extern const __m128 DAT_142c4a520;
extern const float DAT_142c52e94;
extern BSFixedString DAT_1465948e0;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    float Distance(const NiPoint3A& other) const {
        __m128 v = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        __m128 squared = _mm_mul_ps(v, v);
        __m128 part = _mm_shuffle_ps(squared, squared, 0x66);
        squared = _mm_add_ss(squared, part);
        part = _mm_shuffle_ps(part, part, 0x55);
        squared = _mm_add_ss(squared, part);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, length), length));
    }
};
class IMovementQueryPathFollowing {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2; void* slot3; void* slot4;
        void* slot5; void* slot6; void* slot7; void* slot8;
        bool (*GetDistanceToCurrentGoal)(const IMovementQueryPathFollowing*, float&);
    };
    Interface* table;
    bool GetDistanceToCurrentGoal(float& value) const { return table->GetDistanceToCurrentGoal(this, value); }
};
class MovementControllerNPC {
public:
    struct Interface {
        void* slot0; void* slot1; void* slot2;
        const IMovementQueryPathFollowing* (*GetInterface)(const MovementControllerNPC*, const BSFixedString&);
    };
    Interface* table;
    const IMovementQueryPathFollowing* GetInterface(const BSFixedString& name) const { return table->GetInterface(this, name); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Ref> class BSTSmartPointer { public: T* pObject; };
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    const NiPoint3& GetLocationOnActor() const;
};
class CompanionWarpUtil {
public:
    float CalculatePathToStraightLineRatio(const Actor&, const NiPoint3A&, float*, float*);
};
float CompanionWarpUtil::CalculatePathToStraightLineRatio(const Actor& aActor, const NiPoint3A& aGoalPoint, float* apDistanceToGoal, float* apDirectDistanceToGoal) // src: PC_PDB_2019 0x140837a60
{
    float pathDistance = 0.0f;
    if (aActor.QMovementControllerNPC().pObject) {
        const IMovementQueryPathFollowing* follower = aActor.QMovementControllerNPC().pObject->GetInterface(DAT_1465948e0);
        if (follower)
            follower->GetDistanceToCurrentGoal(pathDistance);
    }
    const float distance = pathDistance;
    if (apDistanceToGoal) *apDistanceToGoal = distance;
    NiPoint3A subjectLocation(aActor.GetLocationOnActor());
    float directDistance = subjectLocation.Distance(aGoalPoint);
    if (!(directDistance > DAT_142c52e94)) directDistance = DAT_142c52e94;
    if (apDirectDistanceToGoal) *apDirectDistanceToGoal = directDistance;
    return distance > 0.0f ? distance / directDistance : 0.0f;
}
}   // namespace f4m_140837a60

// @f4 0x140837b90
namespace f4m_140837b90 {
uint64_t FUN_140da8ad0(uint64_t);

uint8_t FUN_140837b90(uint64_t argument1,int64_t argument2,int64_t argument3)

{
  char value1;
  uint32_t value2;
  
  value1 = (char)(FUN_140da8ad0((uint64_t)(argument3)));
  if (value1 == '\0') {
    value2 = *(uint32_t *)(argument3 + 0x130) >> 0xe & 7;
    if ((value2 == 0) || (value2 == 5)) {
      value1 = (char)(FUN_140da8ad0((uint64_t)(argument2)));
      if (value1 == '\0') {
        value2 = *(uint32_t *)(argument2 + 0x130) >> 0xe & 7;
        if ((value2 == 0) || (value2 == 5)) {
          return static_cast<uint8_t>(0);
        }
      }
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace f4m_140837b90

// @f4 0x140837c00
namespace f4m_140837c00 {
extern "C" bool FUN_140d77bf0(void* self);
extern "C" void* FUN_14040f290(void* self);
extern "C" bool FUN_1404931d0(void* self);
extern "C" bool FUN_1403b5780(void* self);
extern "C" void* DAT_1459d6fd0;

struct Cls_140837c00 {
    uint8_t unk00[4];
    uint16_t unk04;
    uint8_t unk06[2];
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" bool FUN_140837c00(Cls_140837c00* self, void* a2, void* a3)
{
    if (a3 == DAT_1459d6fd0) {
        if (!FUN_140d77bf0(a2)) {
            void* rax = FUN_14040f290(a3);
            void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a3) + 0xb8);
            bool ok = false;
            if (rax != nullptr) {
                if (FUN_1404931d0(rax)) {
                    ok = true;
                }
            }
            if (!ok) {
                if (rdi == nullptr) {
                    return true;
                }
                if (!FUN_1403b5780(rdi)) {
                    return true;
                }
            }
            self->unk04 = 0;
            self->unk08 = self->unk0a;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140837c00
