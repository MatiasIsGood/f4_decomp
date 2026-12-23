// src/f4staging/f4blk_141ca0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141ca90c0
namespace f4m_141ca90c0 {
namespace BSCurrent {

struct Velocities {
    __m128 Linear;
    __m128 Angular;
};

struct Point {
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;
};

struct Action : Velocities {
    __m128 ParamA[1];

    char TestAndApply(const Point* arPoint, Velocities* arAccum);
};

} // namespace BSCurrent

using namespace BSCurrent;

// BSCurrent::Action::Apply  // src: PDB 1.10.155
void FUN_141ca91f0(Action*, Velocities*, __m128*);
// BSCurrent::Action::SphereVsPoint  // src: PDB 1.10.155
char FUN_141ca9300(Action*, const Point*, __m128*);
// BSCurrent::Action::CapsuleVsPoint  // src: PDB 1.10.155
char FUN_141ca9400(Action*, const Point*, __m128*);
// BSCurrent::Action::PlaneVsPoint  // src: PDB 1.10.155
char FUN_141ca9600(Action*, const Point*, __m128*);

// BSCurrent::Action::TestAndApply  // src: PDB 1.10.155
char Action::TestAndApply(const Point* arPoint, Velocities* arAccum)
{
    Action* thisAction = this;
    __m128 res;
    union ShapeBits {
        float asFloat;
        int asInt;
    };
    ShapeBits shapeBits;
    shapeBits.asFloat = thisAction->ParamA[0].m128_f32[3];
    int shape = shapeBits.asInt;
    char hit;
    switch (shape)
    {
    case 1:
        hit = FUN_141ca9300(thisAction, arPoint, &res);
        break;
    case 2:
        hit = FUN_141ca9400(thisAction, arPoint, &res);
        break;
    case 3:
        hit = FUN_141ca9600(thisAction, arPoint, &res);
        break;
    default:
    {
        __m128 angular = _mm_add_ps(thisAction->Angular, arAccum->Angular);
        arAccum->Linear = _mm_add_ps(arAccum->Linear, thisAction->Linear);
        arAccum->Angular = angular;
        return 1;
    }
    }
    char result = hit;
    if (hit)
        FUN_141ca91f0(thisAction, arAccum, &res);
    return result;
}
}   // namespace f4m_141ca90c0

// @f4 0x141ca91b0
namespace f4m_141ca91b0 {
namespace BSCurrent {
class Velocities {
    __m128 Linear, Angular;
};
class Action : public Velocities {
    enum TYPE : int;
    __m128 ParamA[1];
    void SetType(TYPE aeType);
};

// src: PC_PDB_2019 0x141ca91b0
void Action::SetType(TYPE aeType)
{
    ParamA[0] = DirectX::XMVectorPermute(ParamA[0], DirectX::XMLoadInt(reinterpret_cast<const uint32_t*>(&aeType)), 0, 1, 2, 4);
}
}
}   // namespace f4m_141ca91b0

// @f4 0x141ca91f0
namespace f4m_141ca91f0 {
extern const __m128 DAT_142e2e6d0;
extern const __m128 DAT_142e2e6f0;
extern const __m128 DAT_142e2e700;
extern const __m128 DAT_142e2e710;
extern const __m128i DAT_142e2e740;

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

inline XMVECTOR XMVectorSwizzle(FXMVECTOR V, uint32_t E0, uint32_t E1, uint32_t E2, uint32_t E3)
{
    const uint32_t* aPtr = reinterpret_cast<const uint32_t*>(&V);
    XMVECTOR Result;
    uint32_t* pWork = reinterpret_cast<uint32_t*>(&Result);
    pWork[0] = aPtr[E0];
    pWork[1] = aPtr[E1];
    pWork[2] = aPtr[E2];
    pWork[3] = aPtr[E3];
    return Result;
}

inline XMVECTOR XMVectorSelect(FXMVECTOR V1, FXMVECTOR V2, FXMVECTOR Control)
{
    XMVECTOR vTemp1 = _mm_andnot_ps(Control, V1);
    XMVECTOR vTemp2 = _mm_and_ps(V2, Control);
    return _mm_or_ps(vTemp1, vTemp2);
}

inline XMVECTOR XMVectorLerpV(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR T)
{
    XMVECTOR Length = _mm_sub_ps(V1, V0);
    XMVECTOR Result = _mm_mul_ps(Length, T);
    return _mm_add_ps(Result, V0);
}

} // namespace DirectX

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities {
public:
    __m128 ParamA;

private:
    void Apply(Velocities& arDest, const __m128& arRes) const;
};

} // namespace BSCurrent

// src: PC_PDB_2019 0x141ca91f0
void BSCurrent::Action::Apply(Velocities& arDest, const __m128& arRes) const
{
    using namespace DirectX;

    XMVECTOR ang = Angular;
    XMVECTOR lin = Linear;
    XMVECTOR xy = _mm_and_ps(arRes, DAT_142e2e710);
    XMVECTOR weight = _mm_shuffle_ps(ang, ang, 0xff);
    XMVECTOR swapped = XMVectorSwizzle(xy, 1, 0, 2, 3);

    XMVECTOR t = XMVectorLerpV(weight, DAT_142e2e6f0, arRes);
    t = _mm_shuffle_ps(t, t, 0xaa);
    XMVECTOR rest = _mm_sub_ps(DAT_142e2e6f0, t);

    XMVECTOR zeroW;
    _mm_store_ps(zeroW.m128_f32, _mm_cmpeq_ps(_mm_shuffle_ps(lin, lin, 0xff), DAT_142e2e700));
    XMVECTOR keep = _mm_castsi128_ps(_mm_or_si128(DAT_142e2e740, _mm_castps_si128(zeroW)));
    lin = _mm_mul_ps(lin, t);

    XMVECTOR rotated = _mm_mul_ps(swapped, DAT_142e2e6d0);
    XMVECTOR sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(lin, lin, 0), rotated),
                              _mm_mul_ps(_mm_shuffle_ps(lin, lin, 0x55), xy));
    XMVECTOR selected = XMVectorSelect(sum, lin, keep);
    arDest.Linear = _mm_add_ps(selected, _mm_mul_ps(arDest.Linear, rest));
    arDest.Angular = _mm_add_ps(_mm_mul_ps(arDest.Angular, rest), _mm_mul_ps(t, ang));
}
}   // namespace f4m_141ca91f0

// @f4 0x141ca9300
namespace f4m_141ca9300 {
extern "C" {
extern const __m128 DAT_142e2e700;   // DirectX::XMVECTORI32 ZeroC
extern const __m128 DAT_142e2e710;   // DirectX::XMVECTORI32 x1y1z0w0C
extern const __m128 DAT_142e2e740;   // DirectX::XMVECTORI32 x0y0z1w0C
extern const __m128 DAT_142c4a520;   // infinity
extern const __m128 DAT_142c48f60;   // one
extern const __m128 DAT_142c5af20;   // quiet NaN
}

namespace BSCurrent {
class Point { public: __m128 Position, FinalLinear, FinalAngular; };
class Velocities { public: __m128 Linear, Angular; };   // field names are guesses: the symbols give only the 32-byte size
class Action : public Velocities {
public:
    __m128 ParamA;
private:
    bool SphereVsPoint(const Point& arPoint, __m128& arResult) const;
};
}

static __forceinline __m128 Vector2Dot(__m128 a, __m128 b)
{
    __m128 t = _mm_mul_ps(a, b);
    __m128 s = _mm_shuffle_ps(t, t, 0x55);
    t = _mm_add_ss(t, s);
    return _mm_shuffle_ps(t, t, 0);
}

static __forceinline uint32_t Vector4GreaterOrEqualR(__m128 a, __m128 b)
{
    int m = _mm_movemask_ps(_mm_cmpge_ps(a, b));
    uint32_t cr = 0;
    if (m == 0xf) cr = 0x80u;
    else if (!m) cr = 0x20u;
    return cr;
}

union VectorU32 { __m128 v; uint32_t u[4]; };

static __forceinline uint32_t GetIntZ(__m128 v) { return (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(v), 8)); }
static __forceinline __m128 SetIntW(const VectorU32& v, uint32_t w)
{
    VectorU32 r;
    r.u[0] = v.u[0];
    r.u[1] = v.u[1];
    r.u[2] = v.u[2];
    r.u[3] = w;
    return r.v;
}

static __forceinline __m128 Vector2Normalize(__m128 v)
{
    __m128 lenSq = Vector2Dot(v, v);
    __m128 len = _mm_sqrt_ps(lenSq);
    __m128 zero = _mm_setzero_ps();
    zero = _mm_cmpneq_ps(zero, len);
    __m128 infMask = _mm_cmpneq_ps(lenSq, DAT_142c4a520);
    __m128 r = _mm_div_ps(v, len);
    r = _mm_and_ps(r, zero);
    __m128 a = _mm_andnot_ps(infMask, DAT_142c5af20);
    r = _mm_and_ps(r, infMask);
    return _mm_or_ps(r, a);
}

// ?SphereVsPoint@Action@BSCurrent@@AEBA_NAEBVPoint@2@AEAT__m128@@@Z
// src: PC_PDB_2019 0x141ca9300
bool BSCurrent::Action::SphereVsPoint(const Point& arPoint, __m128& arResult) const
{
    __m128 delta = _mm_and_ps(_mm_sub_ps(arPoint.Position, ParamA), DAT_142e2e710);
    VectorU32 normal;
    normal.v = Vector2Normalize(delta);
    __m128 len = _mm_sqrt_ps(Vector2Dot(delta, delta));
    __m128 recip = _mm_div_ps(DAT_142c48f60, ParamA);
    __m128 diff = _mm_sub_ps(ParamA, len);
    diff = _mm_shuffle_ps(diff, diff, 0xaa);
    uint32_t cr = Vector4GreaterOrEqualR(diff, DAT_142e2e700);
    __m128 mask = _mm_cmpge_ps(diff, DAT_142e2e700);
    __m128 scaled = _mm_mul_ps(diff, recip);
    __m128 sel = _mm_or_ps(_mm_and_ps(mask, scaled), _mm_andnot_ps(mask, DAT_142e2e700));
    __m128 res = SetIntW(normal, GetIntZ(mask));
    arResult = _mm_or_ps(_mm_and_ps(sel, DAT_142e2e740), _mm_andnot_ps(DAT_142e2e740, res));
    return (cr & 0x80u) == 0x80u;
}
}   // namespace f4m_141ca9300

// @f4 0x141ca9600
namespace f4m_141ca9600 {
using namespace DirectX;

namespace BSCurrent
{
class Velocities
{
public:
    __m128 Linear;
    __m128 Angular;
};

class Point
{
public:
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;
};

class Action : Velocities
{
public:
    __m128 ParamA[2];

private:
    bool PlaneVsPoint(const Point& arPoint, __m128& arResult) const;
};

extern const XMVECTORF32 DAT_142e2e700;   // g_XMZero (folded)
extern const XMVECTORI32 DAT_142c4a520;   // g_XMInfinity
extern const XMVECTORI32 DAT_142c5af20;   // g_XMQNaN

// XMVector2Normalize (DirectXMath, SSE) with the game's copies of g_XMInfinity and g_XMQNaN (Q14: kept for the bytes)
static inline XMVECTOR Normalize2_141ca9600(const XMVECTOR V)
{
    XMVECTOR vLengthSq = _mm_mul_ps(V, V);
    XMVECTOR vTemp = XM_PERMUTE_PS(vLengthSq, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = XM_PERMUTE_PS(vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq, DAT_142c4a520.v);
    vResult = _mm_div_ps(V, vResult);
    vResult = _mm_and_ps(vResult, vZeroMask);
    XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DAT_142c5af20.v);
    XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
    return _mm_or_ps(vTemp1, vTemp2);
}
}

// src: PC_PDB_2019 0x141ca9600
bool BSCurrent::Action::PlaneVsPoint(const Point& arPoint, __m128& arResult) const
{
    const __m128 plane = ParamA[1];
    const __m128 delta = _mm_sub_ps(arPoint.Position, ParamA[0]);
    const __m128 zero = DAT_142e2e700;   // Q14: one named zero for both compares and the select, kept for the bytes
    uint32_t uiSideCR;
    DirectX::XMVectorGreaterR(&uiSideCR, DirectX::XMVector3Dot(delta, plane), zero);
    const bool bSide = !DirectX::XMComparisonAllTrue(uiSideCR);
    if (bSide)
    {
        const __m128 normal = Normalize2_141ca9600(delta);
        const __m128 falloffLength = DirectX::XMVector2Length(delta);
        const __m128 invPlane = DirectX::XMVectorReciprocal(plane);
        const __m128 falloffNum = DirectX::XMVectorSplatW(DirectX::XMVectorSubtract(plane, falloffLength));
        uint32_t uiRangeCR;
        const __m128 inside = DirectX::XMVectorGreaterOrEqualR(&uiRangeCR, falloffNum, zero);
        const __m128 product = DirectX::XMVectorMultiply(falloffNum, invPlane);
        const __m128 result = DirectX::XMVectorPermute(normal, inside, DirectX::XM_PERMUTE_0X, DirectX::XM_PERMUTE_0Y, DirectX::XM_PERMUTE_0Z, DirectX::XM_PERMUTE_1Z);
        const __m128 falloff = DirectX::XMVectorSelect(zero, product, inside);
        arResult = product;   // Q14: overwritten by the permute below; the store is kept for the bytes
        arResult = DirectX::XMVectorPermute(result, falloff, DirectX::XM_PERMUTE_0X, DirectX::XM_PERMUTE_0Y, DirectX::XM_PERMUTE_1W, DirectX::XM_PERMUTE_0W);
        return DirectX::XMComparisonAllTrue(uiRangeCR);
    }
    return false;
}
}   // namespace f4m_141ca9600

// @f4 0x141ca9780
namespace f4m_141ca9780 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_14384de60;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141ca9780 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls_141ca9780* FUN_141ca9780(Cls_141ca9780* self, uint32_t count)
{
    self->data = nullptr;
    uint32_t total = DAT_14384de60 + count;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0xc) = 0;
    self->unk08 = total;
    uint32_t size = total << 4;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->data = FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    return self;
}
}   // namespace f4m_141ca9780

// @f4 0x141ca97f0
namespace f4m_141ca97f0 {
using namespace DirectX;
extern unsigned DAT_14384de60[];

namespace BSCurrent {
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    ActionArray(XMVECTOR* apBuffer, unsigned auiEffectiveSize, unsigned auiSize);
};

// src: PC_PDB_2019 0x141ca97f0
ActionArray::ActionArray(XMVECTOR* apBuffer, unsigned auiEffectiveSize, unsigned auiSize)
    : pBuffer(nullptr), uiBufferSize(auiSize + DAT_14384de60[0]), uiEffectiveSize(auiEffectiveSize), uiCount(0)
{
    unsigned capacityBytes = uiBufferSize * unsigned(sizeof(XMVECTOR));
    unsigned usedBytes = uiEffectiveSize * unsigned(sizeof(XMVECTOR));
    pBuffer = static_cast<XMVECTOR*>(MemoryManager::Instance().Allocate(capacityBytes, __alignof(XMVECTOR), true));
    memset(pBuffer, 0, capacityBytes);
    memcpy_s(pBuffer, capacityBytes, apBuffer, usedBytes);
    for (XMVECTOR* action = pBuffer; action;) {
        ++uiCount;
        int type;
        XMVectorGetWPtr(reinterpret_cast<float*>(&type), action[2]);
        XMVECTOR* next = action + DAT_14384de60[type];
        action = next < pBuffer + uiEffectiveSize ? next : nullptr;
    }
}
}
}   // namespace f4m_141ca97f0

// @f4 0x141ca9a00
namespace f4m_141ca9a00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct AlignedBuffer
{
    void* allocation;

    void FUN_141ca9a00();
};

void AlignedBuffer::FUN_141ca9a00()
{
    void* buffer = allocation;
    if (buffer)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, buffer, true);
    }
}
}   // namespace f4m_141ca9a00

// @f4 0x141ca9a90
namespace f4m_141ca9a90 {
using namespace DirectX;
extern XMVECTORI32 DAT_142e2e700; // ZeroC
extern unsigned DAT_14384de60[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
    XMVECTOR ParamA[1];
    enum TYPE { kDefault };
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    explicit Action(const Velocities& velocities) : Velocities(velocities) {
        ParamA[0] = DAT_142e2e700;
        SetType(kDefault);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular);
};

// src: PC_PDB_2019 0x141ca9a90
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular)
{
    Action* result = nullptr;
    unsigned step = DAT_14384de60[0];
    unsigned end = uiEffectiveSize + step;
    if (end <= uiBufferSize + step) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize = end;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular));
    }
    return result;
}
}
}   // namespace f4m_141ca9a90

// @f4 0x141ca9b40
namespace f4m_141ca9b40 {
using namespace DirectX;
extern unsigned DAT_14384de60[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
    XMVECTOR ParamA[1];
    enum TYPE { kDefault, kSphere };
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    Action(const Velocities& velocities, const XMVECTOR& sphere) : Velocities(velocities) {
        ParamA[0] = sphere;
        SetType(kSphere);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arSphere);
};

// src: PC_PDB_2019 0x141ca9b40
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arSphere)
{
    Action* result = nullptr;
    unsigned end = uiEffectiveSize + DAT_14384de60[1];
    if (end <= uiBufferSize + DAT_14384de60[0]) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize = end;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular), arSphere);
    }
    return result;
}
}
}   // namespace f4m_141ca9b40

// @f4 0x141ca9c00
namespace f4m_141ca9c00 {
using namespace DirectX;
extern XMVECTORI32 DAT_142e2e700; // ZeroC
extern unsigned DAT_14384de60[]; // buffer slots per action type

namespace BSCurrent {
class Velocities {
public:
    XMVECTOR Linear, Angular;
    Velocities(const XMVECTOR& linear, const XMVECTOR& angular) : Linear(linear), Angular(angular) {}
};
class Action : public Velocities {
public:
    enum TYPE : int { kDefault, kSphere, kTwoValues, kTwoValuesAlt };
private:
    XMVECTOR ParamA[1];
    void SetType(TYPE type) {
        ParamA[0] = XMVectorPermute(ParamA[0], XMLoadInt(reinterpret_cast<const uint32_t*>(&type)), 0, 1, 2, 4);
    }
public:
    Action(const Velocities& velocities, const XMVECTOR& value0, const XMVECTOR& value1, TYPE type) : Velocities(velocities) {
        switch (type) {
        case kDefault: ParamA[0] = DAT_142e2e700; break;
        case kSphere: ParamA[0] = value0; break;
        case kTwoValues:
            ParamA[0] = value0;
            ParamA[1] = value1;
            break;
        case kTwoValuesAlt:
            ParamA[0] = value0;
            ParamA[1] = value1;
            break;
        }
        SetType(type);
    }
};
class ActionArray {
    XMVECTOR* pBuffer;
    unsigned uiBufferSize, uiEffectiveSize, uiCount;
public:
    Action* Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arValue0, const XMVECTOR& arValue1, Action::TYPE aeType);
};

// src: PC_PDB_2019 0x141ca9c00
Action* ActionArray::Add(const XMVECTOR& arLinear, const XMVECTOR& arAngular, const XMVECTOR& arValue0, const XMVECTOR& arValue1, Action::TYPE aeType)
{
    Action* result = nullptr;
    unsigned step = DAT_14384de60[aeType];
    if (uiEffectiveSize + step <= uiBufferSize + DAT_14384de60[0]) {
        result = reinterpret_cast<Action*>(pBuffer + uiEffectiveSize);
        uiEffectiveSize += step;
        ++uiCount;
        new (result) Action(Velocities(arLinear, arAngular), arValue0, arValue1, aeType);
    }
    return result;
}
}
}   // namespace f4m_141ca9c00

// @f4 0x141ca9d00
namespace f4m_141ca9d00 {
extern "C" unsigned int DAT_14384de60[];

namespace BSCurrent
{
class Velocities
{
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities
{
public:
    enum TYPE
    {
        kDefault = 0,
        kSphere = 1,
        kCapsule = 2,
        kPlane = 3
    };

    __m128 ParamA;

    TYPE GetType() const
    {
        int iType;
        _mm_store_ss(reinterpret_cast<float*>(&iType), _mm_load_ss(&ParamA.m128_f32[3]));
        return static_cast<TYPE>(iType);
    }

    unsigned int GetSize() const
    {
        return DAT_14384de60[GetType()];
    }
};

class ActionArray
{
public:
    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;

    Action* GetFirst() const
    {
        return uiEffectiveSize ? reinterpret_cast<Action*>(pBuffer) : nullptr;
    }

    Action* GetNext(Action* apAction) const
    {
        __m128* pNext = reinterpret_cast<__m128*>(apAction) + apAction->GetSize();
        __m128* pEnd = pBuffer + uiEffectiveSize;
        return (pNext < pEnd) ? reinterpret_cast<Action*>(pNext) : nullptr;
    }

    unsigned int GetIndex(Action* apAction) const;
};
}

// src: PC_PDB_2019 0x141ca9d00
unsigned int BSCurrent::ActionArray::GetIndex(BSCurrent::Action* apAction) const
{
    unsigned int uiIndex = 0;
    unsigned int uiResult = static_cast<unsigned int>(-1);
    Action* pCurr = GetFirst();
    while (pCurr != nullptr)
    {
        if (pCurr == apAction)
        {
            uiResult = uiIndex;
            break;
        }
        ++uiIndex;
        pCurr = GetNext(pCurr);
    }
    return uiResult;
}
}   // namespace f4m_141ca9d00

// @f4 0x141ca9d80
namespace f4m_141ca9d80 {
// Size of each BSCurrent::Action::TYPE in __m128 units (initialized data: { 3, 3, 4, 4 }).
extern unsigned int DAT_14384de60[4];

namespace BSCurrent {

class Velocities {
public:
    __m128 vUnknown00;
    __m128 vUnknown10;
};

class Action : public Velocities {
public:
    enum TYPE {
    };

    TYPE GetType() const {
        float fW = ParamA.m128_f32[3];
        return *reinterpret_cast<const TYPE*>(&fW);
    }

    unsigned int GetSize() const {
        union {
            float f;
            TYPE e;
        } kW;
        kW.f = ParamA.m128_f32[3];
        return DAT_14384de60[kW.e];
    }

    __m128 ParamA;
};

class ActionArray {
public:
    Action* GetFirstActionOfType(Action::TYPE aeType, Action* apStartAt) const;

    Action* GetNext(Action* apAction) const {
        __m128* pNext = reinterpret_cast<__m128*>(apAction) + apAction->GetSize();
        return pNext < pBuffer + uiEffectiveSize ? reinterpret_cast<Action*>(pNext) : nullptr;
    }

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};

// src: PC_PDB_2019 0x141ca9d80
Action* ActionArray::GetFirstActionOfType(Action::TYPE aeType, Action* apStartAt) const {
    Action* pFound = nullptr;
    Action* pAction = uiEffectiveSize ? (apStartAt ? apStartAt : reinterpret_cast<Action*>(pBuffer)) : nullptr;
    while (!pFound && pAction) {
        if (pAction->GetType() == aeType) {
            pFound = pAction;
        }
        pAction = GetNext(pAction);
    }
    return pFound;
}

} // namespace BSCurrent
}   // namespace f4m_141ca9d80

// @f4 0x141ca9e10
namespace f4m_141ca9e10 {
extern const __m128 DAT_142e2e700; // zero vector
extern unsigned int DAT_14384de60[]; // record length in 16-byte units, indexed by kind in ParamA.w

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities {
public:
    __m128 ParamA;

    unsigned int Length() const
    {
        int iKind;
        _mm_store_ss(reinterpret_cast<float*>(&iKind), _mm_shuffle_ps(ParamA, ParamA, 0xff));
        return DAT_14384de60[iKind];
    }
};

class ActionArray {
public:
    void Remove(Action* apAction);

    __m128* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;

private:
    Action* Next(Action* apAction)
    {
        __m128* p = reinterpret_cast<__m128*>(apAction) + apAction->Length();
        return p < pBuffer + uiEffectiveSize ? reinterpret_cast<Action*>(p) : 0;
    }
};

} // namespace BSCurrent

// src: PC_PDB_2019 0x141ca9e10
void BSCurrent::ActionArray::Remove(Action* apAction)
{
    unsigned int uiLength = apAction->Length();
    Action* pNext = Next(apAction);
    while (pNext) {
        __m128* pEnd = pBuffer + uiEffectiveSize;
        __m128* pRaw = reinterpret_cast<__m128*>(pNext) + pNext->Length();
        *apAction = *pNext;
        apAction = Next(apAction);
        pNext = pRaw < pEnd ? reinterpret_cast<Action*>(pRaw) : 0;
    }
    apAction->Linear = DAT_142e2e700;
    apAction->Angular = DAT_142e2e700;
    apAction->ParamA = DAT_142e2e700;
    uiEffectiveSize -= uiLength;
    --uiCount;
}
}   // namespace f4m_141ca9e10

// @f4 0x141ca9f20
namespace f4m_141ca9f20 {
extern unsigned DAT_14384de60[4];

extern const __m128 DAT_142e2e6d0;
extern const __m128 DAT_142e2e6f0;
extern const __m128 DAT_142e2e700;
extern const __m128 DAT_142e2e710;
extern const __m128i DAT_142e2e740;

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

inline XMVECTOR XMVectorSwizzle(FXMVECTOR V, uint32_t E0, uint32_t E1, uint32_t E2, uint32_t E3)
{
    const uint32_t* aPtr = reinterpret_cast<const uint32_t*>(&V);
    XMVECTOR Result;
    uint32_t* pWork = reinterpret_cast<uint32_t*>(&Result);
    pWork[0] = aPtr[E0];
    pWork[1] = aPtr[E1];
    pWork[2] = aPtr[E2];
    pWork[3] = aPtr[E3];
    return Result;
}

inline XMVECTOR XMVectorSelect(FXMVECTOR V1, FXMVECTOR V2, FXMVECTOR Control)
{
    XMVECTOR vTemp1 = _mm_andnot_ps(Control, V1);
    XMVECTOR vTemp2 = _mm_and_ps(V2, Control);
    return _mm_or_ps(vTemp1, vTemp2);
}

inline XMVECTOR XMVectorLerpV(FXMVECTOR V0, FXMVECTOR V1, FXMVECTOR T)
{
    XMVECTOR Length = _mm_sub_ps(V1, V0);
    XMVECTOR Result = _mm_mul_ps(Length, T);
    return _mm_add_ps(Result, V0);
}

}

namespace BSCurrent {

class Velocities {
public:
    __m128 Linear;
    __m128 Angular;
};

class Point {
public:
    __m128 Position;
    __m128 FinalLinear;
    __m128 FinalAngular;

    __forceinline void Finalize(bool abApplied, const Velocities& arVels) {
        using namespace DirectX;
        if (abApplied) {
            XMVECTOR rate = _mm_shuffle_ps(FinalLinear, FinalLinear, 255);
            XMVECTOR linearZero = _mm_cmpeq_ps(arVels.Linear, DAT_142e2e700);
            XMVECTOR angular;
            _mm_store_ps(angular.m128_f32, arVels.Angular);
            XMVECTOR angularZero = _mm_cmpeq_ps(angular, DAT_142e2e700);
            XMVECTOR linearDelta = _mm_mul_ps(_mm_sub_ps(arVels.Linear, FinalLinear), rate);
            _mm_store_ps(FinalLinear.m128_f32, XMVectorSelect(linearDelta, DAT_142e2e700, linearZero));
            XMVECTOR angularDelta = _mm_mul_ps(_mm_sub_ps(angular, FinalAngular), rate);
            _mm_store_ps(FinalAngular.m128_f32, XMVectorSelect(angularDelta, DAT_142e2e700, angularZero));
        } else {
            FinalLinear = DAT_142e2e700;
            FinalAngular = DAT_142e2e700;
        }
    }
};

class Action : public Velocities {
    __m128 ParamA[1];

    bool SphereVsPoint(const Point& arPoint, __m128& arResult) const;
    bool CapsuleVsPoint(const Point& arPoint, __m128& arResult) const;
    bool PlaneVsPoint(const Point& arPoint, __m128& arResult) const;

    __forceinline void Apply(Velocities& arDest, const __m128& arRes) const
    {
        using namespace DirectX;

        XMVECTOR ang = Angular;
        XMVECTOR lin = Linear;
        XMVECTOR xy = _mm_and_ps(arRes, DAT_142e2e710);
        XMVECTOR weight = _mm_shuffle_ps(ang, ang, 0xff);
        XMVECTOR swapped = XMVectorSwizzle(xy, 1, 0, 2, 3);

        XMVECTOR t = XMVectorLerpV(weight, DAT_142e2e6f0, arRes);
        t = _mm_shuffle_ps(t, t, 0xaa);
        XMVECTOR rest = _mm_sub_ps(DAT_142e2e6f0, t);

        XMVECTOR zeroW = _mm_cmpeq_ps(_mm_shuffle_ps(lin, lin, 0xff), DAT_142e2e700);
        XMVECTOR keep = _mm_castsi128_ps(_mm_or_si128(DAT_142e2e740, _mm_castps_si128(zeroW)));
        lin = _mm_mul_ps(lin, t);

        XMVECTOR rotated = _mm_mul_ps(swapped, DAT_142e2e6d0);
        XMVECTOR sum = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(lin, lin, 0), rotated),
                                  _mm_mul_ps(_mm_shuffle_ps(lin, lin, 0x55), xy));
        XMVECTOR priorAngular;
        _mm_store_ps(priorAngular.m128_f32, arDest.Angular);
        XMVECTOR selected = XMVectorSelect(sum, lin, keep);
        arDest.Linear = _mm_add_ps(selected, _mm_mul_ps(arDest.Linear, rest));
        arDest.Angular = _mm_add_ps(_mm_mul_ps(priorAngular, rest), _mm_mul_ps(t, ang));
    }

public:
    int GetType() const {
        union {
            float component;
            int type;
        } value;
        value.component = ParamA[0].m128_f32[3];
        return value.type;
    }

    __forceinline bool TestAndApply(const Point& arPoint, Velocities& arAccum) const {
        __m128 res;
        bool applied;
        switch (GetType()) {
        case 1:
            applied = SphereVsPoint(arPoint, res);
            break;
        case 2:
            applied = CapsuleVsPoint(arPoint, res);
            break;
        case 3:
            applied = PlaneVsPoint(arPoint, res);
            break;
        default:
            arAccum.Linear = _mm_add_ps(arAccum.Linear, Linear);
            arAccum.Angular = _mm_add_ps(arAccum.Angular, Angular);
            return true;
        }
        if (applied)
            Apply(arAccum, res);
        return applied;
    }
};

class ActionArray {
    __m128* pBuffer;
    unsigned uiBufferSize;
    unsigned uiEffectiveSize;
    unsigned uiCount;

    const Action* Next(const Action* action) const {
        const __m128* next = reinterpret_cast<const __m128*>(action) + DAT_14384de60[action->GetType()];
        return next < pBuffer + uiEffectiveSize ? reinterpret_cast<const Action*>(next) : 0;
    }
public:
    bool Do(Point& arPoint) const;
};

// src: PC_PDB_2019 0x141ca9f20
bool ActionArray::Do(Point& arPoint) const
{
    Velocities accum;
    accum.Linear = DAT_142e2e700;
    accum.Angular = DAT_142e2e700;
    bool applied = false;
    const Action* action = reinterpret_cast<const Action*>(pBuffer);
    for (unsigned remaining = uiCount; remaining-- && action; action = Next(action))
        applied |= action->TestAndApply(arPoint, accum);
    arPoint.Finalize(applied, accum);
    return applied;
}
}
}   // namespace f4m_141ca9f20
