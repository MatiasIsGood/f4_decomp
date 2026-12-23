// src/f4staging/f4blk_141a60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141a6b510
namespace f4m_141a6b510 {
class hkbBlendCurveUtils
{
public:
    static float computeFractionOfRemaining(int curve, float lastBlendParam, float blendParam);
};

class hkbDockingDriver
{
protected:
    void getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
        float blendParam, float lastBlendParam, hkQsTransformf& error);
};

// src: PC_PDB_2019 0x141a6b510
void hkbDockingDriver::getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
    float blendParam, float lastBlendParam, hkQsTransformf& error)
{
    error.m_rotation.setMulInverse(transformB.m_rotation, transformA.m_rotation);
    error.m_translation.setSub(transformB.m_translation, transformA.m_translation);
    const float t = hkbBlendCurveUtils::computeFractionOfRemaining(0, lastBlendParam, blendParam);
    if (t > 0.0f)
    {
        if (t >= 1.0f)
        {
            return;
        }
        hkVector4f identityPart;
        const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32(t);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        error.m_translation.mul(hkSimdFloat32(t));
        identityPart.set(zero, zero, zero, oneMinusT);
        const float signedT = (error.m_rotation.getReal() < 0.0f) ? -t : t;
        hkSimdFloat32 signedTS; signedTS.setFromFloat(signedT);
        error.m_rotation.m_vec.setAddMul(identityPart, error.m_rotation.m_vec, signedTS);
        error.m_rotation.normalize();
    }
    else
    {
        error.m_rotation.setIdentity();
        error.m_translation.setZero();
    }
}
}   // namespace f4m_141a6b510

// @f4 0x141a6b6b0
namespace f4m_141a6b6b0 {
// Same code as 0x141de4830 (matched). Original name unknown.

extern uint8_t DAT_142dd0338[];

void FUN_141a6b6b0(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    *(uint32_t *)((int64_t)argument1 + 0x24) = 0x80000000;
    argument1[3] = 0;
    *(uint32_t *)(argument1 + 4) = 0;
    *argument1 = reinterpret_cast<uint64_t>(DAT_142dd0338);
  }
  return;
}
}   // namespace f4m_141a6b6b0

// @f4 0x141a6b6e0
namespace f4m_141a6b6e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141a6b6e0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a6b6e0

// @f4 0x141a6b6f0
namespace f4m_141a6b6f0 {
extern unsigned char DAT_142dd0338[];

void* FUN_141a6b6f0()
{
    return DAT_142dd0338;
}
}   // namespace f4m_141a6b6f0

// @f4 0x141a6b700
namespace f4m_141a6b700 {
// src: PC_PDB_2019 0x141a6b700  
struct FUN_141a6b700
{
    FUN_141a6b700();
};

FUN_141a6b700::FUN_141a6b700()
{
}
}   // namespace f4m_141a6b700

// @f4 0x141a6b710
namespace f4m_141a6b710 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
};

extern unsigned char DAT_142dd0338[];

Object* FUN_141a6b710(Object* apArg1)
{
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m0 = DAT_142dd0338;
    return apArg1;
}
}   // namespace f4m_141a6b710

// @f4 0x141a6b730
namespace f4m_141a6b730 {
// src: PC_PDB_2019 0x141a6b730  static void* hkbBlenderGeneratorChild::operator new(unsigned __int64, void* p)
void* FUN_141a6b730(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6b730

// @f4 0x141a6b740
namespace f4m_141a6b740 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141a6b740(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141a6b740

// @f4 0x141a6b760
namespace f4m_141a6b760 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

__m128 FUN_141a6b760(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(DAT_142db9ea0, he);
    __m128 scaledE = _mm_mul_ps(DAT_142db9eb0, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141a6b760

// @f4 0x141a6b790
namespace f4m_141a6b790 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 FUN_141a6b790(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_141a6b790

// @f4 0x141a6b7b0
namespace f4m_141a6b7b0 {
bool FUN_141a6b7b0(float value)
{
    unsigned int bits;
    unsigned int* p = (unsigned int*)&value;
    bits = *p;
    return (bits & 0x7f800000) != 0x7f800000;
}
}   // namespace f4m_141a6b7b0

// @f4 0x141a6b7d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a6b7d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141a6b7d0 (symbol map: hkbnpCharacterController::hkbnpCharacterController(hkbnpPhysicsInterface const&);
//      m_surfaceInfo at +0x20 is the hknpCharacterSurfaceInfo passed to hknpCharacterProxy::checkSupportWithCollector)

class hkbnpPhysicsInterface;

struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hknpCharacterSurfaceInfo()
        : m_isSurfaceDynamic(false)
        , m_supportedState(SUPPORTED)
        , m_surfaceDistanceExcess(0.0f)
    {
        m_surfaceNormal = hkVector4::getConstant<HK_QUADREAL_0010>();
        m_surfaceVelocity.setZero();
    }

    hkBool m_isSurfaceDynamic;                          // 00
    hkEnum<SupportedState, hkUint8> m_supportedState;   // 01
    hkReal m_surfaceDistanceExcess;                     // 04
    hkVector4 m_surfaceNormal;                          // 10
    hkVector4 m_surfaceVelocity;                        // 20
};

class hkbCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbCharacterController() {}
};

class hkbnpCharacterController : public hkbCharacterController
{
public:
    hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface);
    virtual ~hkbnpCharacterController();

protected:
    const hkbnpPhysicsInterface* m_physicsInterface;   // 10
    hknpCharacterSurfaceInfo m_surfaceInfo;            // 20
};

hkbnpCharacterController::hkbnpCharacterController(const hkbnpPhysicsInterface& physicsInterface)
    : m_physicsInterface(&physicsInterface)
{
    m_surfaceInfo.m_surfaceNormal.setAll(5.0f);
}
}   // namespace f4m_141a6b7d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a6b810
namespace f4m_141a6b810 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141a6b810(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a6b810

// @f4 0x141a6bcc0
namespace f4m_141a6bcc0 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_1414b4b10(uint64_t, uint32_t, uint32_t, uint64_t);

void FUN_141a6bcc0(int64_t *argument1,uint32_t argument2)
{
  uint64_t value1;
  uint32_t buffer8 [2];

  ((Callback2V)(*(uint64_t *)(*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(buffer8));
  value1 = ((Callback1R)(*(uint64_t *)(*argument1 + 0x60)))((uint64_t)(argument1));
  FUN_1414b4b10((uint64_t)(value1), (uint32_t)(buffer8[0]), (uint32_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a6bcc0

// @f4 0x141a6be90
namespace f4m_141a6be90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a6be90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a6be90

// @f4 0x141a6bee0
namespace f4m_141a6bee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a6bee0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a6bee0

// @f4 0x141a6bf60
namespace f4m_141a6bf60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a6bf60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a6bf60

// @f4 0x141a6bfc0
namespace f4m_141a6bfc0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a6b810(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a6bfc0(hkObj* self, uint32_t flags) {
    FUN_141a6b810(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a6bfc0
