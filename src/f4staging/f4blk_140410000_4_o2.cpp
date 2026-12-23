// src/f4staging/f4blk_140410000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140414320
namespace f4m_140414320 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void FUN_140424560(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void FUN_140413fe0(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void FUN_140414320(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        FUN_140424560(object, source, count, context, value, index, flags, mode, data);
    else
        FUN_140413fe0(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_140414320

// @f4 0x140414f70
namespace f4m_140414f70 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140414f70(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140414f70

// @f4 0x140414fa0
namespace f4m_140414fa0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140414fa0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140414fa0

// @f4 0x140414fc0
namespace f4m_140414fc0 {
// src: PC_PDB_2019 0x140414fc0

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct WorldBoundData
{
    uint8_t pad00[0xd0];
    NiPoint3 m_kCenter;
    uint8_t padDC[0x460];
    float m_fRadius;
};

struct NiAVObject
{
    uint8_t pad00[0xb0];
    NiBound m_kWorldBound;
};

struct TESObjectREFR
{
    void** vtbl;
};

typedef WorldBoundData* (*GetWorldBoundFn)(const TESObjectREFR* self);
typedef NiAVObject* (*Get3DFn)(const TESObjectREFR* self);

// src: PC_PDB_2019 0x140414fc0
void GetWorldAABB(const TESObjectREFR* apRef, NiPoint3& arOutWorldAABBMin, NiPoint3& arOutWorldAABBMax)
{
    if (!apRef)
        return;

    WorldBoundData* pBound = ((GetWorldBoundFn)apRef->vtbl[0xb3])(apRef);
    if (pBound)
    {
        float r = pBound->m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = pBound->m_kCenter - kExt;
        arOutWorldAABBMax = pBound->m_kCenter + kExt;
    }
    else if (((Get3DFn)apRef->vtbl[0x8c])(apRef))
    {
        const NiBound& rBound = ((Get3DFn)apRef->vtbl[0x8c])(apRef)->m_kWorldBound;
        float r = rBound.m_fRadius;
        NiPoint3 kExt(r, r, r);
        arOutWorldAABBMin = rBound.m_kCenter - kExt;
        arOutWorldAABBMax = rBound.m_kCenter + kExt;
    }
}
}   // namespace f4m_140414fc0
