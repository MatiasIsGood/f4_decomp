// src/f4staging/f4blk_140de0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <algorithm>
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140de2200
namespace f4m_140de2200 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140de2200(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = value6;
    uint32_t value7 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value7;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x1C)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((arg0 + 0x24)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((arg0 + 0x28)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x2C)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = value13;
    uint32_t value14 = *reinterpret_cast<uint32_t*>((arg1 + 0x34));
    *reinterpret_cast<uint32_t*>((arg0 + 0x34)) = value14;
    uint32_t value15 = *reinterpret_cast<uint32_t*>((arg1 + 0x38));
    *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = value15;
    uint32_t value16 = *reinterpret_cast<uint32_t*>((arg1 + 0x3C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x3C)) = value16;
    uint32_t value17 = *reinterpret_cast<uint32_t*>((arg1 + 0x40));
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = value17;
    uint32_t value18 = *reinterpret_cast<uint32_t*>((arg1 + 0x44));
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = value18;
    uint32_t value19 = *reinterpret_cast<uint32_t*>((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>((arg0 + 0x48)) = value19;
    uint32_t value20 = *reinterpret_cast<uint32_t*>((arg1 + 0x4C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x4C)) = value20;
    uint32_t value21 = *reinterpret_cast<uint32_t*>((arg1 + 0x50));
    *reinterpret_cast<uint32_t*>((arg0 + 0x50)) = value21;
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg1 + 0x54));
    *reinterpret_cast<uint32_t*>((arg0 + 0x54)) = value22;
    uint32_t value23 = *reinterpret_cast<uint32_t*>((arg1 + 0x58));
    *reinterpret_cast<uint32_t*>((arg0 + 0x58)) = value23;
    uint32_t value24 = *reinterpret_cast<uint32_t*>((arg1 + 0x5C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x5C)) = value24;
    uint32_t value25 = *reinterpret_cast<uint32_t*>((arg1 + 0x60));
    *reinterpret_cast<uint32_t*>((arg0 + 0x60)) = value25;
    uint32_t value26 = *reinterpret_cast<uint32_t*>((arg1 + 0x64));
    *reinterpret_cast<uint32_t*>((arg0 + 0x64)) = value26;
    uint32_t value27 = *reinterpret_cast<uint32_t*>((arg1 + 0x68));
    *reinterpret_cast<uint32_t*>((arg0 + 0x68)) = value27;
    uint32_t value28 = *reinterpret_cast<uint32_t*>((arg1 + 0x6C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x6C)) = value28;
    uint32_t value29 = *reinterpret_cast<uint32_t*>((arg1 + 0x70));
    *reinterpret_cast<uint32_t*>((arg0 + 0x70)) = value29;
    uint32_t value30 = *reinterpret_cast<uint32_t*>((arg1 + 0x74));
    *reinterpret_cast<uint32_t*>((arg0 + 0x74)) = value30;
    uint32_t value31 = *reinterpret_cast<uint32_t*>((arg1 + 0x78));
    *reinterpret_cast<uint32_t*>((arg0 + 0x78)) = value31;
    uint32_t value32 = *reinterpret_cast<uint32_t*>((arg1 + 0x7C));
    *reinterpret_cast<uint32_t*>((arg0 + 0x7C)) = value32;
    uint32_t value33 = *reinterpret_cast<uint32_t*>((arg1 + 0x80));
    *reinterpret_cast<uint32_t*>((arg0 + 0x80)) = value33;
    uint32_t value34 = *reinterpret_cast<uint32_t*>((arg1 + 0x84));
    *reinterpret_cast<uint32_t*>((arg0 + 0x84)) = value34;
    return arg0;
}
}   // namespace f4m_140de2200

// @f4 0x140de22e0
namespace f4m_140de22e0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de22e0(char* p0, uint16_t p1, uint16_t p2)
{
    *reinterpret_cast<uint16_t*>(p0) = p1;
    *reinterpret_cast<uint16_t*>((p0 + 0x2)) = p2;
    return p0;
}
}   // namespace f4m_140de22e0

// @f4 0x140de22f0
namespace f4m_140de22f0 {
extern const void* const DAT_142d41040[];

// src: REASONED sets the initial flag and the dispatch table identified by RTTI.
uint8_t* InitializeEnsureAliasCanBePickpocketedFuncAndSetFlagAt8(uint8_t* fields) {
    fields[8] = 1;
    *reinterpret_cast<const void* const**>(fields) = DAT_142d41040;
    return fields;
}
}   // namespace f4m_140de22f0

// @f4 0x140de2310
namespace f4m_140de2310 {
extern "C" void FUN_140425cd0(void* self);
extern "C" void* DAT_142d40d80;

struct EquipActorOutfitItemsFunctor_140de2310 {
    void* vtable;
    uint8_t unk08[0x38];
    uint8_t unk40;
};

extern "C" EquipActorOutfitItemsFunctor_140de2310* FUN_140de2310(EquipActorOutfitItemsFunctor_140de2310* self, uint32_t a2, uint32_t a3, uint8_t a4)
{
    uint8_t flag = a4;
    EquipActorOutfitItemsFunctor_140de2310* obj = self;
    FUN_140425cd0(obj);
    obj->vtable = &DAT_142d40d80;
    obj->unk40 = flag;
    return obj;
}
}   // namespace f4m_140de2310

// @f4 0x140de2390
namespace f4m_140de2390 {
void FUN_14000ac90(uint32_t*, char*);
void FUN_140023870(uint32_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de2390(char* p0, char* p1, char* p2)
{
    uint32_t l30;
    *reinterpret_cast<char**>(p0) = p1;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p2 + 0xC));
    l30 = v1;
    *reinterpret_cast<char**>((p0 + 0x8)) = 0;
    FUN_140023870(&l30, (p0 + 0x8));
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p2 + 0x8));
    l30 = v3;
    *reinterpret_cast<char**>((p0 + 0x10)) = 0;
    FUN_14000ac90(&l30, (p0 + 0x10));
    return p0;
}
}   // namespace f4m_140de2390

// @f4 0x140de24b0
namespace f4m_140de24b0 {
void FUN_1401a3560(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140de24b0(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1 = value1;
    FUN_1401a3560(arg0, &out1);
    return arg0;
}
}   // namespace f4m_140de24b0

// @f4 0x140de2540
namespace f4m_140de2540 {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// A point padded to 16 bytes.  src: PC_PDB_2019 (class name NiPoint3A); layout src: reasoned
class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A& operator=(const NiPoint3& pt)
    {
        NiPoint3::operator=(pt);
        return *this;
    }
    float fPad;
};
// NiPoint3::ZERO.  src: modding community (Gamebryo)
extern const NiPoint3 DAT_145c08da0;

// The movement an idle animation makes.  src: PC_PDB_2019 (struct name, field names and types)
struct IdleMovementData {
    // src: PC_PDB_2019 (bound name)
    IdleMovementData();

    NiPoint3A Translation;                     // +00
    NiPoint3A Rotation;                        // +10
    NiPoint3A StartVelocity;                   // +20
    NiPoint3A EndVelocity;                     // +30
    NiPoint3A StartRotSpeed;                   // +40
    NiPoint3A EndRotSpeed;                     // +50
    NiPoint3A AverageRotSpeed;                 // +60
    NiPoint3A TranslationUntilAllowRotation;   // +70
    NiPoint3A VelocityAtAllowRotation;         // +80
    NiPoint3A RotSpeedAtAllowRotation;         // +90
    float fDuration;                         // +A0
    float fTweenStart;                       // +A4
    float fTweenEnd;                         // +A8
    float fRotationTweenStart;               // +AC
    float fRotationTweenEnd;                 // +B0
    float SyncAnimTimes[4];                  // +B4
    bool bUsesAllowRotation;                 // +C4
};

// Builds empty movement data: every vector zero, no tweens, and the sync times unset.
// src: PC_PDB_2019 0x140de2540
IdleMovementData::IdleMovementData()
{
    Translation = DAT_145c08da0;
    Rotation = DAT_145c08da0;
    StartVelocity = DAT_145c08da0;
    EndVelocity = DAT_145c08da0;
    StartRotSpeed = DAT_145c08da0;
    EndRotSpeed = DAT_145c08da0;
    AverageRotSpeed = DAT_145c08da0;
    TranslationUntilAllowRotation = DAT_145c08da0;
    VelocityAtAllowRotation = DAT_145c08da0;
    RotSpeedAtAllowRotation = DAT_145c08da0;
    fDuration = 0;
    fTweenStart = 0;
    fTweenEnd = 0;
    fRotationTweenStart = 0;
    fRotationTweenEnd = 0;
    bUsesAllowRotation = false;
    float* pTimes = SyncAnimTimes;
    std::fill(pTimes, pTimes + 4, -FLT_MAX);
}
}   // namespace f4m_140de2540

// @f4 0x140de2730
namespace f4m_140de2730 {
void FUN_140de2540(char*);
void FUN_141b41ca0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140de2730(char* p0)
{
    FUN_140de2540(p0);
    FUN_141b41ca0((p0 + 0xD0));
    *reinterpret_cast<uint32_t*>((p0 + 0xD8)) = 0x0;
    return p0;
}
}   // namespace f4m_140de2730

// @f4 0x140de27c0
namespace f4m_140de27c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140de27c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140de27c0

// @f4 0x140de28f0
namespace f4m_140de28f0 {
void FUN_140de2930(void* apThis);

void* FUN_140de28f0(void* apThis)
{
	FUN_140de2930(apThis);
	return apThis;
}
}   // namespace f4m_140de28f0

// @f4 0x140de2910
namespace f4m_140de2910 {
void FUN_140de2930(void* apThis);

void* FUN_140de2910(void* apThis)
{
	FUN_140de2930(apThis);
	return apThis;
}
}   // namespace f4m_140de2910

// @f4 0x140de2930
namespace f4m_140de2930 {
uint64_t FUN_141b10d00(uint64_t);

extern __declspec(thread) uint64_t DAT_146a8c8d8;

uint64_t FUN_140de2930(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    FUN_141b10d00((arg1 + 0x18));
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    FUN_141b10d00(arg1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    FUN_141b10d00(arg1 + 0x58);
    DAT_146a8c8d8 = arg1;
    return arg1;
}
}   // namespace f4m_140de2930

// @f4 0x140de2b30
namespace f4m_140de2b30 {
uint64_t FUN_141b41d70();

uint64_t FUN_140de2b30(uint64_t arg1, uint64_t arg2, float arg3)
{
    FUN_141b41d70();
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 1;
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_140de2b30

// @f4 0x140de2bc0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140de2bc0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class CFilter {
public:
    unsigned uiFilter;
};
extern __declspec(align(16)) const __m128 DAT_145ac67d0;
extern __declspec(align(16)) const __m128 DAT_142c49380;
class NiPoint3A {
public:
    __m128 point;
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(point, DAT_145ac67d0), DAT_142c49380);
        return result;
    }
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo);
};

// src: PC_PDB_2019 0x140de2bc0
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3A& arFrom, const NiPoint3A& arTo) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom.ToHavok(), arTo.ToHavok());
    }
}   // namespace f4m_140de2bc0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140de2d80
namespace f4m_140de2d80 {
void FUN_140de44f0(char*);
extern char DAT_142d40f10[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140de2d80(char* p0)
{
    FUN_140de44f0((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = DAT_142d40f10;
}
}   // namespace f4m_140de2d80

// @f4 0x140de2db0
namespace f4m_140de2db0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140de2db0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140de2db0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140de2db0

// @f4 0x140de2de0
namespace f4m_140de2de0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140de2de0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140de2de0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140de2de0

// @f4 0x140de2f50
namespace f4m_140de2f50 {
extern "C" {
    void FUN_140f63730(void* param);
    void FUN_141b41e60(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void FUN_140de2f50(void* param) {
    FUN_140f63730((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    FUN_141b41e60((uint8_t*)param + 0x10);
}
}   // namespace f4m_140de2f50

// @f4 0x140de2fc0
namespace f4m_140de2fc0 {
extern "C" {
    void FUN_140f638f0(void* param);
    void FUN_141b41e60(void* param);
}

extern "C" {
    const void* DAT_142d2d850[];
}

void FUN_140de2fc0(void* param) {
    FUN_140f638f0((uint8_t*)param + 0x20);
    *(const void**)param = DAT_142d2d850;
    FUN_141b41e60((uint8_t*)param + 0x10);
}
}   // namespace f4m_140de2fc0
