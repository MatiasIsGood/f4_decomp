// src/f4staging/f4blk_142550000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x142556040
namespace f4m_142556040 {
extern "C" void FUN_1400203f0(void* ptr);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_142556040 {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void FUN_142556040(Cls_142556040* self)
{
    void* ptr = self->unk_a0;
    if (ptr == nullptr) {
        return;
    }
    FUN_1400203f0(ptr);
    void* p = self->unk_a0;
    if (p != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, true);
    }
    self->unk_a0 = nullptr;
}
}   // namespace f4m_142556040

// @f4 0x1425566a0
namespace f4m_1425566a0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

extern const hkQuadFloat32 DAT_142db9e90; // Packed 2.0f for reciprocal refinement.
extern const hkSimdFloat32 DAT_143828480; // Unit maximum fraction.
extern const NiPoint3 DAT_1438487c0; // Up axis.
extern float DAT_146594fe0;         // Game units to Havok units.

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end,
                      const hkSimdFloat32& maxFraction)
    {
        hkVector4f displacement;
        displacement.setSub(end, start);
        setDirection(displacement, maxFraction);
        m_origin = start;
    }

private:
    void setDirection(const hkVector4f& displacement, const hkSimdFloat32& maxFraction)
    {
        hkVector4f direction;
        direction.setXYZ_W(displacement, maxFraction);
        hkVector4f zero;
        zero.setZero();
        direction.zeroIfTrue(zero.equal(direction));
        hkVector4f inverse;
        SetSaturatedReciprocal(inverse.m_quad, direction);
        m_direction = direction;
        inverse.setInt24W(zero.lessEqual(direction).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_invDirection = inverse;
    }

    static hkQuadFloat32 RefineReciprocal(const hkQuadFloat32& direction)
    {
        const hkQuadFloat32 estimate = _mm_rcp_ps(direction);
        const hkQuadFloat32 product = _mm_mul_ps(direction, estimate);
        const hkQuadFloat32 two = DAT_142db9e90;
        const hkQuadFloat32 correction = _mm_sub_ps(two, product);
        return _mm_mul_ps(estimate, correction);
    }

    template <hkMathAccuracyMode Accuracy>
    static void SetReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        switch (Accuracy) {
        case HK_ACC_23_BIT:
            result = RefineReciprocal(direction.m_quad);
            break;
        case HK_ACC_12_BIT:
            result = _mm_rcp_ps(direction.m_quad);
            break;
        default:
            result = _mm_div_ps(_mm_set1_ps(1.0f), direction.m_quad);
            break;
        }
    }

    static void SetSaturatedReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(direction.m_quad, _mm_setzero_ps());
        hkQuadFloat32 reciprocal;
        SetReciprocal<HK_ACC_23_BIT>(reciprocal, direction);
        hkQuadFloat32 saturated = _mm_set_ps1(3.40282e+38f);
        const __m128i signs = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
        saturated = _mm_xor_ps(saturated, _mm_castsi128_ps(signs));
        result = _mm_or_ps(_mm_and_ps(equalsZero, saturated), _mm_andnot_ps(equalsZero, reciprocal));
    }
};

class bhkPickData {
public:
    void Reset();
    float GetHitFraction() const;

    void SetStartEnd(const NiPoint3& start, const NiPoint3& end)
    {
        hkVector4f havokEnd;
        ToHavokPoint(end, havokEnd);
        hkVector4f havokStart;
        ToHavokPoint(start, havokStart);
        SetStartEnd(havokStart, havokEnd);
    }

    void SetStartEnd(const hkVector4f& start, const hkVector4f& end)
    {
        m_ray.setEndPoints(start, end, DAT_143828480);
    }

private:
    static void ToHavokPoint(const NiPoint3& point, hkVector4f& result)
    {
        result(0) = point.x * DAT_146594fe0;
        result(1) = point.y * DAT_146594fe0;
        result(2) = point.z * DAT_146594fe0;
        result(3) = 0.0f;
    }

    unsigned char queryFilter[0x20];
    hkcdRay m_ray;
};

class bhkWorld {
public:
    bool PickObject(bhkPickData& pickData);
};

class BSPathingSearchRayCast {
public:
    bool RayCast(const NiPoint3& start, const NiPoint3& end, NiPoint3& hitPoint,
                 float heightOffset);

private:
    unsigned char searchState[0x98];
    bhkWorld* world;
    bhkPickData* pickData;
    int64_t startTime;
    int64_t timeout;
    float maxDropDistance;
};

// src: PC_PDB_2019 0x1425566a0
bool BSPathingSearchRayCast::RayCast(const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& hitPoint, float heightOffset)
{
    const NiPoint3 offset = DAT_1438487c0 * heightOffset;
    const NiPoint3 raisedStart = offset + start;
    const NiPoint3 raisedEnd = offset + end;

    pickData->Reset();
    bool found = false;
    pickData->SetStartEnd(raisedStart, raisedEnd);
    if (!world->PickObject(*pickData)) {
        const NiPoint3 lowerEnd = raisedEnd - DAT_1438487c0 * (heightOffset + maxDropDistance);
        pickData->Reset();
        pickData->SetStartEnd(raisedEnd, lowerEnd);
        if (world->PickObject(*pickData)) {
            hitPoint = raisedEnd + (lowerEnd - raisedEnd) * pickData->GetHitFraction();
            found = true;
        }
    }
    pickData->Reset();
    return found;
}
}   // namespace f4m_1425566a0

// @f4 0x142556a60
namespace f4m_142556a60 {
extern "C" void FUN_141d72be0(void* self);
extern "C" void FUN_1400266c0(void* self, void* a, void* b);
extern "C" bool FUN_141d70640(void* self, void* a);

struct Cls_142556a60 {
    uint8_t unk00[0x98];
    void* unk98;
    void* unka0;
};

extern "C" bool FUN_142556a60(Cls_142556a60* self, void* a, void* b)
{
    FUN_141d72be0(self->unka0);
    FUN_1400266c0(self->unka0, a, b);
    bool result = !FUN_141d70640(self->unk98, self->unka0);
    FUN_141d72be0(self->unka0);
    return result;
}
}   // namespace f4m_142556a60

// @f4 0x142556ca0
namespace f4m_142556ca0 {
extern "C" void* DAT_146594ff8;

struct Cls_142556ca0 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x1c];
    void* ptr28;
};

extern "C" void FUN_142556ca0()
{
    Cls_142556ca0* obj = static_cast<Cls_142556ca0*>(DAT_146594ff8);
    if (obj != nullptr) {
        void* p = obj->ptr28;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[0x1e8 / 8]);
            fn(p, obj);
            obj = static_cast<Cls_142556ca0*>(DAT_146594ff8);
        }
        if (obj != nullptr) {
            DAT_146594ff8 = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(obj);
                typedef void (*Dtor)(void*);
                Dtor dtor = reinterpret_cast<Dtor>(vt[1]);
                dtor(obj);
            }
        }
    }
}
}   // namespace f4m_142556ca0

// @f4 0x142556d00
namespace f4m_142556d00 {
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void* FUN_141b98920(void* self, uint32_t arg);
extern "C" void FUN_141b0f450(void* a, void* b);

extern "C" void* DAT_146594ff8;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_142556d00 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj_142556d00 {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void FUN_142556d00()
{
    void* rcx = DAT_146594ff8;
    if (rcx != nullptr) {
        void* r8 = reinterpret_cast<Obj_142556d00*>(rcx)->unk28;
        if (r8 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r8);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0x3d])(r8, rcx);
            rcx = DAT_146594ff8;
        }
        if (rcx != nullptr) {
            DAT_146594ff8 = nullptr;
            RefCounted_142556d00* rc = reinterpret_cast<RefCounted_142556d00*>(rcx);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }

    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x140ULL, 0x10U, 1);
    void* node = nullptr;
    if (mem != nullptr) {
        node = FUN_141b98920(mem, 0);
    }

    void* old = DAT_146594ff8;
    if (old != node) {
        if (node != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_142556d00*>(node)->refCount);
        }
        DAT_146594ff8 = node;
        if (old != nullptr) {
            RefCounted_142556d00* rc = reinterpret_cast<RefCounted_142556d00*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_142556d00

// @f4 0x142556de0
namespace f4m_142556de0 {
extern "C" void* DAT_146594ff8;
extern "C" void* DAT_146593dc8;
extern "C" void FUN_141ba3be0(void* a, void* b);

struct Cls_142556de0 {
    float x;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void FUN_142556de0()
{
    Cls_142556de0 local;
    local.x = 0.0f;
    local.unk08 = 0;
    local.unk10 = 0;
    local.unk18 = 0;
    FUN_141ba3be0(DAT_146594ff8, &local);
    void* obj = *reinterpret_cast<void**>(static_cast<uint8_t*>(DAT_146593dc8) + 8);
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*, uint8_t)>(vtbl[0x1d0 / 8])(obj, DAT_146594ff8, 1);
}
}   // namespace f4m_142556de0

// @f4 0x142556e90
namespace f4m_142556e90 {
struct PairRecord {
    uint64_t low;
    uint64_t high;
};

struct SourceRecord {
    void* owner;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t flags;
};

int FUN_1424aedf0(void* owner, uint16_t kind, uint32_t flags, PairRecord* first, PairRecord* second);

void FUN_142556e90(void* context, SourceRecord* record)
{
    PairRecord first;
    PairRecord second;
    FUN_1424aedf0(record->owner, record->kind, record->flags, &second, &first);
}
}   // namespace f4m_142556e90
