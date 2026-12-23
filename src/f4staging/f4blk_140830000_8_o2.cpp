// src/f4staging/f4blk_140830000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x140838980
namespace f4m_140838980 {
// src: reasoned name. The object measured, with its part at +0xd0.
struct MeasuredWithPart {
    char unk00[0xd0];
    char part[1];  // D0
};

float FUN_140d864d0(MeasuredWithPart* object);  // the measured value
void FUN_1408389c0(void* owner, void* part, float value);  // the call

// src: reasoned name (one instance of a template). Measures the object and passes its part and the value on.
void FUN_140838980(void* owner, MeasuredWithPart* object)
{
    float value = FUN_140d864d0(object);
    FUN_1408389c0(owner, object->part, value);
}
}   // namespace f4m_140838980

// @f4 0x1408389c0
namespace f4m_1408389c0 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;
extern const float DAT_142c89518;
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& other) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound() {}
};

class NiCamera {
public:
    void ScreenSpaceBoundBoundNoClip(const NiBound& bound, NiPoint3& outMin, NiPoint3& outMax, float epsilon) const;
};

NiCamera* FUN_140d3c6b0();

class CompanionWarpUtil {
private:
    bool CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius);
};

// src: PC_PDB_2019 0x1408389c0
bool CompanionWarpUtil::CheckSphereOutOfLos(const NiPoint3A& arPoint, float aRadius)
{
    NiBound warpToBound;
    warpToBound.m_fRadius = aRadius;
    NiPoint3A warpToBoundCenter = arPoint;
    warpToBoundCenter.z += aRadius;
    warpToBound.m_kCenter.x = warpToBoundCenter.x;
    warpToBound.m_kCenter.y = warpToBoundCenter.y;
    warpToBound.m_kCenter.z = warpToBoundCenter.z;

    NiPoint3 screenSpaceBoundMin;
    NiPoint3 screenSpaceBoundMax;

    NiCamera* camera = FUN_140d3c6b0();
    camera->ScreenSpaceBoundBoundNoClip(warpToBound, screenSpaceBoundMin, screenSpaceBoundMax, DAT_142c89518);

    if (screenSpaceBoundMin.x >= DAT_142c48d60 ||
        screenSpaceBoundMin.y >= DAT_142c48d60 ||
        screenSpaceBoundMin.z >= DAT_142c48d60 ||
        !(screenSpaceBoundMax.x > DAT_142c4b1f0) ||
        !(screenSpaceBoundMax.y > DAT_142c4b1f0) ||
        !(screenSpaceBoundMax.y > 0.0f)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408389c0

// @f4 0x140838ac0
namespace f4m_140838ac0 {
struct Object
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_14374d070;
extern float DAT_14374d074;
extern float DAT_14374d078;
extern __m128 DAT_142c4a520;

void FUN_140ca67a0(const StackObj20*, Object*);
void* FUN_140d70650(void*, StackObj20*);

void* FUN_140838ac0(Object* ret, void* aWarpToTarget, float aDistanceBehind)
{
    StackObj20 actorRot;
    actorRot.m0 = DAT_145c08da0;
    (&actorRot.m4)[0] = DAT_145c08da4;
    (&actorRot.m8)[0] = DAT_145c08da8;
    FUN_140d70650(aWarpToTarget, &actorRot);
    ret->m0 = DAT_14374d070;
    (&ret->m4)[0] = DAT_14374d074;
    ret->m8 = DAT_14374d078;
    FUN_140ca67a0(&actorRot, ret);
    (*(uint32_t*)&ret->m8) = 0;
    __m128 v = _mm_load_ps(&ret->m0);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 zero = _mm_setzero_ps();
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    __m128 inv = _mm_div_ps(v, len);
    __m128 nz1 = _mm_cmpneq_ps(len, zero);
    __m128 nz2 = _mm_cmpneq_ps(DAT_142c4a520, len);
    __m128 result = _mm_and_ps(_mm_and_ps(inv, nz1), nz2);
    _mm_store_ps(&ret->m0, result);
    float dist = aDistanceBehind > 4e+02f ? aDistanceBehind : 4e+02f;
    dist = -dist;
    __m128 cur = _mm_load_ps(&ret->m0);
    __m128 factor = _mm_set1_ps(dist);
    _mm_store_ps(&ret->m0, _mm_mul_ps(cur, factor));
    return ret;
}
}   // namespace f4m_140838ac0

// @f4 0x140838be0
namespace f4m_140838be0 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140838be0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838be0

// @f4 0x140838c60
namespace f4m_140838c60 {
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

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140838c60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838c60

// @f4 0x140838cf0
namespace f4m_140838cf0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140838cf0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140838cf0

// @f4 0x140838d10
namespace f4m_140838d10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140838d10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140838d10

// @f4 0x140838d60
namespace f4m_140838d60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140838d60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140838d60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140838d60* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140838d60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140838d60(void* context, Entry140838d60** item)
{
    EntryManager140838d60* manager = DAT_1438ccfd0;
    Entry140838d60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140838d60

// @f4 0x140838db0
namespace f4m_140838db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140838db0(ManagedObject* const& object)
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
}   // namespace f4m_140838db0

// @f4 0x140838e50
namespace f4m_140838e50 {
extern "C" bool FUN_14076cb60(void* self, uint32_t* value);

struct Cls_140838e50 {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void FUN_140838e50(Cls_140838e50* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = FUN_14076cb60(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140838e50

// @f4 0x140838f30
namespace f4m_140838f30 {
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
bool FUN_140838f30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140838f30

// @f4 0x140838f80
namespace f4m_140838f80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140838f80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140838f80

// @f4 0x140838fd0
namespace f4m_140838fd0 {
extern uint8_t DAT_142d07af8;
extern uint8_t DAT_14374d370;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
uint8_t FUN_141250ab0(uint8_t *, uint8_t *, uint32_t);

uint8_t * FUN_140838fd0(uint8_t *self,uint8_t *a1,uint32_t a2)
{
    uint8_t DVar1;

    FUN_141250ab0((uint8_t *)self,a1,a2);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142d07af8);
    *(uint64_t *)(self + 0x138) = 0;
    *(uint64_t *)(self + 0x140) = 0;
    *(uint64_t *)(self + 0x148) = 0;
    *(uint64_t *)(self + 0x170) = 0;
    *(uint64_t *)(self + 0x178) = 0;
    *(uint64_t *)(self + 0x180) = 0;
    *(uint64_t *)(self + 0x188) = 0;
    *(uint64_t *)(self + 400) = 0;
    *(uint64_t *)(self + 0x198) = 0;
    *(uint64_t *)(self + 0x1a0) = 0;
    *(uint64_t *)(self + 0x1a8) = 0;
    *(uint64_t *)(self + 0x1b0) = 0;
    *(uint64_t *)(self + 0x1b8) = 0;
    *(uint64_t *)(self + 0x1c0) = 0;
    *(uint64_t *)(self + 0x1c8) = 0;
    *(uint64_t *)(self + 0x1d0) = 0;
    *(uint32_t *)(self + 0x1d8) = 0;
    *(uint64_t *)(self + 0x1e0) = 0;
    *(uint64_t *)(self + 0x1ec) = 0;
    *(float *)(self + 500) = DAT_145c08da0;
    *(float *)(self + 0x1f8) = DAT_145c08da4;
    *(float *)(self + 0x1fc) = DAT_145c08da8;
    *(float *)(self + 0x200) = DAT_145c08da0;
    *(float *)(self + 0x204) = DAT_145c08da4;
    *(float *)(self + 0x208) = DAT_145c08da8;
    *(float *)(self + 0x20c) = DAT_145c08da0;
    *(float *)(self + 0x210) = DAT_145c08da4;
    *(float *)(self + 0x214) = DAT_145c08da8;
    self[0x218] = (uint8_t)0x0;
    DVar1 = DAT_14374d370;
    *(uint32_t *)(self + 0x21a) = 0x10000;
    self[0x219] = DVar1;
    return self;
}
}   // namespace f4m_140838fd0
