// src/f4staging/f4blk_141930000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419310e0
namespace f4m_1419310e0 {
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void getPoint(float, hkVector4f&) const;
    virtual float getNearestPoint(float, const hkVector4f&, hkVector4f&) const;
    virtual void getTangent(float, hkVector4f&) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f&) const;
};
class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct __declspec(align(16)) hkpBridgeAtoms {
    char m_bridgeAtom[32];
};
class hkpPointToPathConstraintData : public hkpConstraintData {
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    hkTransformf m_transform_OS_KS[2];
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, hkpParametricCurve*, const hkTransformf&);
};

// src: PC_PDB_2019 0x1419310e0
void hkpPointToPathConstraintData::setInWorldSpace(const hkTransformf& ws_T_Aos, const hkTransformf& ws_T_Ros,
    const hkVector4f& pivotWs, hkpParametricCurve* path, const hkTransformf& os_T_Rks) {
    if (path) path->addReference();
    if (m_path) m_path->removeReference();
    m_path = path;
    m_transform_OS_KS[1] = os_T_Rks;
    hkTransformf ws_T_Rks;
    ws_T_Rks.setMul(ws_T_Ros, os_T_Rks);
    hkVector4f pathPoint;
    pathPoint._setTransformedInversePos(ws_T_Rks, pivotWs);
    float t = m_path->getNearestPoint(0, pathPoint, pathPoint);
    hkVector4f tangent, rightR;
    m_path->getTangent(t, tangent);
    m_path->getBinormal(t, rightR);
    hkTransformf ks_T_Rks;
    hkVector4f normal;
    normal.setCross(tangent, rightR);
    ks_T_Rks.getRotation().setCols(tangent, rightR, normal);
    ks_T_Rks.getTranslation() = pathPoint;
    hkTransformf os_T_RAks, ws_T_Aks, os_T_Aks;
    os_T_RAks.setMul(os_T_Rks, ks_T_Rks);
    ws_T_Aks.setMul(ws_T_Ros, os_T_RAks);
    os_T_Aks.setMulInverseMul(ws_T_Aos, ws_T_Aks);
    m_transform_OS_KS[0] = os_T_Aks;
}
}   // namespace f4m_1419310e0

// @f4 0x141931320
namespace f4m_141931320 {
// src: PC_PDB_2019 0x141931320
// src: Havok Content Tools 2012.1.0
// The point-to-path constraint keeps a path and two body-space transforms.
// Replacing the path retains the new one and releases the old one; the
// transforms are reset to the identity rotation with the pivots as origins.

typedef unsigned short hkUint16;

class PointPathVector {
public:
    __m128 m_quad;
};

class PointPathTransform {
public:
    __m128 m_rotation[3];
    __m128 m_translation;
};

class hkpBridgeAtoms {
public:
    char m_storage[32];
};

// The reference count is the low half of the word at +8; the high half holds
// the object's memory size and flags.
class hkpParametricCurve {
public:
    void* m_vtable;
    hkUint16 m_refCount;
    hkUint16 m_flags;

    __forceinline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old + 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
    }

    __forceinline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
        if ((hkUint16)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkpParametricCurve*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

class hkpConstraintData {
public:
    void* m_vtable;
    char m_storage[0x18];
};

extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;

class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    char m_reserved[3];
    PointPathTransform m_transform_OS_KS[2];

    void setInBodySpace(const PointPathVector& pivotA, const PointPathVector& pivotB, hkpParametricCurve* path);
};


__forceinline void putTranslations(PointPathTransform* transforms, const __m128& first, const __m128& second)
{
    transforms[0].m_translation = first;
    transforms[1].m_translation = second;
}

void hkpPointToPathConstraintData::setInBodySpace(const PointPathVector& pivotA, const PointPathVector& pivotB, hkpParametricCurve* path)
{
    if (path) path->addReference();

    hkpParametricCurve* oldPath = m_path;
    if (oldPath) oldPath->removeReference();

    m_path = path;

    m_transform_OS_KS[0].m_rotation[0] = DAT_143828620;
    m_transform_OS_KS[0].m_rotation[1] = DAT_143828630;
    m_transform_OS_KS[0].m_rotation[2] = DAT_143828640;
    m_transform_OS_KS[0].m_translation = _mm_setzero_ps();
    m_transform_OS_KS[1].m_rotation[0] = DAT_143828620;
    m_transform_OS_KS[1].m_rotation[1] = DAT_143828630;
    m_transform_OS_KS[1].m_rotation[2] = DAT_143828640;
    m_transform_OS_KS[1].m_translation = _mm_setzero_ps();

    putTranslations(m_transform_OS_KS, pivotA.m_quad, pivotB.m_quad);
}
}   // namespace f4m_141931320

// @f4 0x141931440
namespace f4m_141931440 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141931440(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m40 != 0)
    {
        HkRemoveReference(apArg1->m40);
    }
    apArg1->m40 = apArg2;
}
}   // namespace f4m_141931440

// @f4 0x1419314f0
namespace f4m_1419314f0 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_1419314f0()
{
    return 3;
}
}   // namespace f4m_1419314f0

// @f4 0x141931500
namespace f4m_141931500 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x4];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141931500(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m40 != 0)
    {
        if (apArg1->m4c != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141931500

// @f4 0x141931530
namespace f4m_141931530 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
};


void* FUN_141931530(Object* apArg1, Object2* apArg2)
{
    apArg2->m18 = 0x20;
    apArg2->m0 = 0;
    apArg2->m4 = 0x190;
    apArg2->m8 = 8;
    apArg2->mc = 8;
    apArg2->m10 = &apArg1->m20;
    return &apArg1->m20;
}
}   // namespace f4m_141931530

// @f4 0x141931570
namespace f4m_141931570 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_141931570(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 8;
    apArg3->m0 = 0x44;
}
}   // namespace f4m_141931570

// @f4 0x141931a90
namespace f4m_141931a90 {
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

void FUN_141931a90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141931a90

// @f4 0x141931b30
namespace f4m_141931b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141931060(void* self);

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

hkObj* target_141931b30(hkObj* self, uint32_t flags) {
    FUN_141931060(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141931b30

// @f4 0x141931c40
namespace f4m_141931c40 {
// hkMath SSE constants (not in the symbol map; bound by address).
extern __declspec(align(16)) const int DAT_142db9e00[4];  // hkSse_signMask
extern __declspec(align(16)) const int DAT_142db9e30[4];  // hkSse_piOver2
extern __declspec(align(16)) const int DAT_142db9e80[4];  // hkSse_floatOne
extern __declspec(align(16)) const int DAT_142db9e90[4];  // hkSse_floatTwo

// quadAtan's polynomial coefficients (function-local statics a1..e0 in the SDK).
extern __declspec(align(16)) const int DAT_142dd7220[4];  // a1
extern __declspec(align(16)) const int DAT_142dd7230[4];  // a0
extern __declspec(align(16)) const int DAT_142dd7240[4];  // b1
extern __declspec(align(16)) const int DAT_142dd7250[4];  // b0
extern __declspec(align(16)) const int DAT_142dd7260[4];  // d1
extern __declspec(align(16)) const int DAT_142dd7270[4];  // d0
extern __declspec(align(16)) const int DAT_142dd7280[4];  // e1
extern __declspec(align(16)) const int DAT_142dd7290[4];  // e0

namespace hkMath {
    __forceinline __m128 __cdecl quadReciprocal(const __m128& r)
    {
        const __m128 rb = _mm_rcp_ps(r);
        const __m128 rbr = _mm_mul_ps(r, rb);
        const __m128 d = _mm_sub_ps(*(__m128*)DAT_142db9e90, rbr);
        return _mm_mul_ps(rb, d);
    }

    // Another out-of-line copy of quadAtan (the shared map gives that name to 0x141803180).
    __m128 __cdecl quadAtan_141931c40(const __m128& inX);
}

// src: PC_PDB_2019 0x141931c40
__m128 __cdecl hkMath::quadAtan_141931c40(const __m128& inX)
{
    __m128 x = inX;

    __m128 sign = _mm_and_ps(*(__m128*)DAT_142db9e00, x);
    __m128 xabs = _mm_andnot_ps(*(__m128*)DAT_142db9e00, x);

    __m128 inv_x = hkMath::quadReciprocal(x);
    inv_x = _mm_xor_ps(inv_x, *(__m128*)DAT_142db9e00);

    __m128 select = _mm_cmpgt_ps(xabs, *(__m128*)DAT_142db9e80);

    sign = _mm_or_ps(sign, *(__m128*)DAT_142db9e30);
    __m128 bias = _mm_and_ps(sign, select);

    x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

    __m128 z = _mm_mul_ps(x, x);
    __m128 zm = _mm_mul_ps(z, x);
    bias = _mm_add_ps(bias, x);

    __m128 y = _mm_add_ps(_mm_mul_ps(z, *(__m128*)DAT_142dd7220), *(__m128*)DAT_142dd7230);
    __m128 z0 = _mm_add_ps(z, *(__m128*)DAT_142dd7240);
    __m128 z1 = _mm_add_ps(z, *(__m128*)DAT_142dd7260);
    __m128 z2 = _mm_add_ps(z, *(__m128*)DAT_142dd7280);
    __m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), *(__m128*)DAT_142dd7250);
    __m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), *(__m128*)DAT_142dd7270);
    __m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), *(__m128*)DAT_142dd7290);
    y = _mm_mul_ps(zm, y);
    y0 = _mm_mul_ps(y1, y0);
    y2 = _mm_mul_ps(y, y2);
    y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

    return y0;
}
}   // namespace f4m_141931c40

// @f4 0x141931e90
namespace f4m_141931e90 {
// src: PC_PDB_2019 coefficient tables for the arctangent approximation
extern "C" {
extern const hkQuadFloat32 DAT_142dd7220;  // a1
extern const hkQuadFloat32 DAT_142dd7230;  // a0
extern const hkQuadFloat32 DAT_142dd7240;  // b1
extern const hkQuadFloat32 DAT_142dd7250;  // b0
extern const hkQuadFloat32 DAT_142dd7260;  // d1
extern const hkQuadFloat32 DAT_142dd7270;  // d0
extern const hkQuadFloat32 DAT_142dd7280;  // e1
extern const hkQuadFloat32 DAT_142dd7290;  // e0
}

namespace
{
// src: shared quadAtan implementation and the constraint solver coefficient tables
// Q14: Keep the two quadratic factors in their original evaluation order.
static __forceinline __m128 __cdecl quadAtan(const __m128& input)
{
    __m128 x = input;

    __m128 ratioSign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), x);
    __m128 absoluteRatio = _mm_andnot_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), x);

    __m128 negativeReciprocal = hkMath::quadReciprocal(x);
    negativeReciprocal = _mm_xor_ps(negativeReciprocal, *reinterpret_cast<const __m128*>(hkMath::hkSse_signMask));

    __m128 useReciprocal = _mm_cmpgt_ps(absoluteRatio, *reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne));

    ratioSign = _mm_or_ps(ratioSign, *reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2));
    __m128 linearTerm = _mm_and_ps(ratioSign, useReciprocal);

    x = _mm_or_ps(_mm_andnot_ps(useReciprocal, x), _mm_and_ps(useReciprocal, negativeReciprocal));

    __m128 squaredRatio = _mm_mul_ps(x, x);
    __m128 cubedRatio = _mm_mul_ps(squaredRatio, x);
    linearTerm = _mm_add_ps(linearTerm, x);

    __m128 correction = _mm_add_ps(_mm_mul_ps(squaredRatio, DAT_142dd7220), DAT_142dd7230);
    __m128 bLinear = _mm_add_ps(squaredRatio, DAT_142dd7240);
    __m128 dLinear = _mm_add_ps(squaredRatio, DAT_142dd7260);
    __m128 eLinear = _mm_add_ps(squaredRatio, DAT_142dd7280);
    __m128 bQuadratic = _mm_add_ps(_mm_mul_ps(bLinear, squaredRatio), DAT_142dd7250);
    __m128 dQuadratic = _mm_add_ps(_mm_mul_ps(dLinear, squaredRatio), DAT_142dd7270);
    __m128 eQuadratic = _mm_add_ps(_mm_mul_ps(eLinear, squaredRatio), DAT_142dd7290);
    correction = _mm_mul_ps(cubedRatio, correction);
    bQuadratic = _mm_mul_ps(dQuadratic, bQuadratic);
    eQuadratic = _mm_mul_ps(correction, eQuadratic);
    bQuadratic = _mm_add_ps(_mm_mul_ps(bQuadratic, eQuadratic), linearTerm);

    return bQuadratic;
}

static __forceinline __m128 __cdecl quadAtan2(const __m128& y, const __m128& x)
{
    __m128 xIsZero = _mm_cmpeq_ps(x, _mm_setzero_ps());
    __m128 yIsZero = _mm_cmpeq_ps(y, _mm_setzero_ps());
    __m128 xIsNegative = _mm_cmplt_ps(x, _mm_setzero_ps());
    __m128 ySign = _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), y);

    __m128 ratio = _mm_div_ps(y, x);
    __m128 angle = quadAtan(ratio);
    angle = _mm_andnot_ps(_mm_or_ps(xIsZero, yIsZero), angle);

    __m128 xQuadrant = _mm_and_ps(xIsNegative, *reinterpret_cast<const __m128*>(hkMath::hkSse_pi));
    xQuadrant = _mm_xor_ps(xQuadrant, ySign);

    __m128 yQuadrant = _mm_xor_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2), ySign);
    yQuadrant = _mm_andnot_ps(yIsZero, yQuadrant);

    __m128 quadrant = _mm_or_ps(_mm_and_ps(xIsZero, yQuadrant), _mm_andnot_ps(xIsZero, xQuadrant));

    __m128 result = _mm_add_ps(quadrant, angle);

    return result;
}

__forceinline hkSimdFloat32 constraintAtan2(hkSimdFloat32Parameter y, hkSimdFloat32Parameter x)
{
    hkSimdFloat32 result;
    result.m_real = quadAtan2(y.m_real, x.m_real);
    return result;
}
}  // namespace

// src: PC_PDB_2019 0x141931e90
extern "C" void __cdecl hkInternalConstraintUtils_calcRelativeAngle(
    const hkVector4f& twistAxisAinWorld,
    const hkVector4f& twistAxisBinWorld,
    const hkVector4f& planeAxisAinWorld,
    const hkVector4f& planeAxisBinWorld,
    hkVector4f& axisOut,
    hkReal& angleOut)
{
    hkPadSpu<hkReal> maxTau;
    hkVector4f axis = twistAxisAinWorld;
    axis.add(twistAxisBinWorld);

    const hkSimdFloat32 axisLength = axis.length<3>();
    if (axisLength.isGreater(hkSimdFloat32::fromFloat(1e-16f)))
    {
        (axisLength * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).store<1>(&maxTau.ref());
        axis.mul(axisLength.reciprocal());
    }
    else
    {
        axis = twistAxisBinWorld;
    }

    hkRotationf twistFrame;
    {
        hkVector4f& frameAxis = twistFrame.getColumn(0);
        hkVector4f& frameTangent = twistFrame.getColumn(1);
        hkVector4f& framePlaneAxis = twistFrame.getColumn(2);
        frameAxis = axis;
        frameTangent.setCross(axis, planeAxisBinWorld);
        framePlaneAxis.setCross(frameTangent, frameAxis);
    }
    const hkSimdFloat32 sinAngle = twistFrame.getColumn<1>().dot<3>(planeAxisAinWorld);
    const hkSimdFloat32 cosAngle = twistFrame.getColumn<2>().dot<3>(planeAxisAinWorld);
    const hkSimdFloat32 angle = constraintAtan2(sinAngle, cosAngle);
    angle.store<1>(&angleOut);
    axisOut = axis;
}
}   // namespace f4m_141931e90
