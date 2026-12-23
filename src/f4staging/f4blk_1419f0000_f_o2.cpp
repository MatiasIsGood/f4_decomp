// src/f4staging/f4blk_1419f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419ff100
namespace f4m_1419ff100 {
extern const char DAT_142df2858[];
extern const char DAT_142df2888[];

void** FUN_141a0f8d0(void* object, int typeIndex, const char* typeName);
void FUN_141a0f440(void* object, uint32_t found, int typeIndex, const char* expectedName);

struct Quaternion_1419fe5d0;
Quaternion_1419fe5d0* FUN_1419ff100(void* object, int typeIndex)
{
    void** slot = FUN_141a0f8d0(object, typeIndex, DAT_142df2858);
    FUN_141a0f440(object, slot != 0, typeIndex, DAT_142df2888);
    return *reinterpret_cast<Quaternion_1419fe5d0**>(slot);
}
}   // namespace f4m_1419ff100

// @f4 0x1419ff160
namespace f4m_1419ff160 {
void FUN_1419fb070(void*, void*, const char*);

void FUN_1419ff160(void* apArg1, void* apArg2)
{
    FUN_1419fb070(apArg1, apArg2, "Havok.hkQuaternion");
}
}   // namespace f4m_1419ff160

// @f4 0x1419ff180
namespace f4m_1419ff180 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_1419ff100(uint64_t, uint64_t);

uint64_t FUN_1419ff180(uint64_t argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = FUN_1419ff100((uint64_t)(argument1), (uint64_t)(1));
  if (value1 != 0) {
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x10));
  }
  return 0;
}
}   // namespace f4m_1419ff180

// @f4 0x1419ff1d0
namespace f4m_1419ff1d0 {
namespace hkbInternal {
struct lua_State;
const char* lua_pushfstring(lua_State* L, const char* fmt, ...);
}

class hkQuaternionf {
public:
    float operator()(int i) const { return m_vec[i]; }

    float m_vec[4];
};

class hkbLuaBase {
public:
    static int hkQuaternion___tostring(hkbInternal::lua_State* L);

private:
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419ff1d0
int hkbLuaBase::hkQuaternion___tostring(hkbInternal::lua_State* L) {
    const hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkbInternal::lua_pushfstring(L, "%f %f %f %f", q(0), q(1), q(2), q(3));
    return 1;
}
}   // namespace f4m_1419ff1d0

// @f4 0x1419ff240
namespace f4m_1419ff240 {
struct lua_State;

extern const char DAT_142c9c16c[];
extern const char DAT_142df1e10[];

void FUN_1419fafb0(lua_State* L, int numArgs, const char* funcName);
float* FUN_1419ff100(lua_State* L, int index);
int FUN_141a56040(lua_State* L, int index);
int FUN_141a565d0(lua_State* L, int index);
int FUN_1419faf40(lua_State* L, bool condition, const char* fmt, ...);
void FUN_1419fbea0(lua_State* L, float value);
void FUN_141a55fa0(lua_State* L, int index);
void FUN_141a56530(lua_State* L, int index);
void FUN_141a55fb0(lua_State* L, int index);

int FUN_1419fe140(lua_State* L)
{
    FUN_1419fafb0(L, 2, DAT_142c9c16c);
    float* vec = FUN_1419ff100(L, 1);
    if (FUN_141a56040(L, 2))
    {
        int idx = FUN_141a565d0(L, 2);
        FUN_1419faf40(L, static_cast<uint32_t>(idx) <= 3, DAT_142df1e10, idx);
        FUN_1419fbea0(L, vec[idx]);
        return 1;
    }
    else
    {
        FUN_141a55fa0(L, 1);
        FUN_141a56530(L, 1);
        FUN_141a55fb0(L, 1);
        FUN_141a56530(L, 1);
        return 1;
    }
}
}   // namespace f4m_1419ff240

// @f4 0x1419ff320
namespace f4m_1419ff320 {
extern uint8_t DAT_142df2978[];
extern uint8_t DAT_142df29a0[];
extern void FUN_141a0fec0(uint64_t, uint64_t);
extern void FUN_141a10380(uint64_t, uint64_t, uint64_t);
extern void FUN_141a56400(uint64_t, uint64_t);
extern void FUN_141a56460(uint64_t, uint64_t);
extern void FUN_141a56570(uint64_t, uint64_t);

uint64_t FUN_1419ff320(uint64_t argument1)
{
  FUN_141a0fec0((uint64_t)(argument1), (uint64_t)("Havok.hkQuaternion"));
  FUN_141a56400((uint64_t)(argument1), (uint64_t)("__index"));
  FUN_141a56460((uint64_t)(argument1), (uint64_t)(0xfffffffe));
  FUN_141a56570((uint64_t)(argument1), (uint64_t)(0xfffffffd));
  FUN_141a10380((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(DAT_142df29a0));
  FUN_141a10380((uint64_t)(argument1), (uint64_t)("hkQuaternion"), (uint64_t)(DAT_142df2978));
  return 1;
}
}   // namespace f4m_1419ff320

// @f4 0x1419ff3a0
namespace f4m_1419ff3a0 {
namespace hkbInternal
{
    struct lua_State;
}

class hkbLuaBase
{
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* state, int index);
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* state, const hkQuaternionf& value);
    static int hkQuaternion___mul(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ff3a0
int hkbLuaBase::hkQuaternion___mul(hkbInternal::lua_State* L)
{
    const hkQuaternionf& right = hkQuaternion_check(L, 2);
    const hkQuaternionf& left = hkQuaternion_check(L, 1);
    hkQuaternionf tmp;
    tmp.setMul(left, right);
    hkQuaternion_push(L, tmp);
    return 1;
}
}   // namespace f4m_1419ff3a0

// @f4 0x1419ff470
namespace f4m_1419ff470 {
namespace hkbInternal {
struct lua_State;
}

struct hkQuaternionf
{
    __m128 m_quad;
};

hkQuaternionf* FUN_1419ff100(hkbInternal::lua_State* L, int index);
hkQuaternionf* FUN_1419fee90(hkbInternal::lua_State* L, const hkQuaternionf& value);

class hkbLuaBase_9ff470
{
public:
    static int hkQuaternion___div(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ff470
int hkbLuaBase_9ff470::hkQuaternion___div(hkbInternal::lua_State* L)
{
    hkQuaternionf* q2 = FUN_1419ff100(L, 2);
    hkQuaternionf* q1 = FUN_1419ff100(L, 1);

    __m128 xmm2 = q2->m_quad;
    __m128 xmm1 = q1->m_quad;

    __m128 xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0xc9);
    xmm0 = _mm_mul_ps(xmm0, xmm1);

    __m128 xmm3 = _mm_shuffle_ps(xmm1, xmm1, 0xc9);
    xmm3 = _mm_mul_ps(xmm3, xmm2);
    xmm3 = _mm_sub_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm1, xmm1, 0xff);
    xmm0 = _mm_mul_ps(xmm0, xmm2);
    xmm3 = _mm_shuffle_ps(xmm3, xmm3, 0xc9);
    xmm3 = _mm_sub_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0xff);
    xmm2 = _mm_mul_ps(xmm2, xmm1);
    xmm0 = _mm_mul_ps(xmm0, xmm1);
    xmm3 = _mm_add_ps(xmm3, xmm0);

    xmm0 = _mm_shuffle_ps(xmm2, xmm2, 0x4e);
    xmm0 = _mm_add_ps(xmm0, xmm2);
    xmm1 = _mm_shuffle_ps(xmm0, xmm0, 0xb1);
    xmm1 = _mm_add_ps(xmm1, xmm0);

    xmm0 = xmm3;
    xmm0 = _mm_unpackhi_ps(xmm0, xmm1);
    xmm3 = _mm_shuffle_ps(xmm3, xmm0, 0xc4);

    hkQuaternionf tmp;
    tmp.m_quad = xmm3;

    FUN_1419fee90(L, tmp);
    return 1;
}
}   // namespace f4m_1419ff470

// @f4 0x1419ff5c0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ff5c0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State*, int, const char*);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State*, int);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State*, int);
    static int hkQuaternion_setShortestRotation(hkbInternal::lua_State*);
};

// src: PC_PDB_2019 0x1419ff5c0
int hkbLuaBase::hkQuaternion_setShortestRotation(hkbInternal::lua_State* L) {
    checkNumArgs(L, 3, "hkQuaternion:\"setShortestRotation\"");
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f from = hkVector4_check(L, 2);
    hkQuaternionUtilImpl<float>::_computeShortestRotation(from, hkVector4_check(L, 3), q);
    return 0;
}
}   // namespace f4m_1419ff5c0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419ff820
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419ff820 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatTwo DAT_142db9e90

namespace hkbInternal { struct lua_State; }
extern float FUN_1419fbe90(hkbInternal::lua_State*, int);
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State*, int, const char*);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State*, int);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State*, int);
    static int hkQuaternion_setShortestRotationDamped(hkbInternal::lua_State*);
};

// src: PC_PDB_2019 0x1419ff820
int hkbLuaBase::hkQuaternion_setShortestRotationDamped(hkbInternal::lua_State* L) {
    checkNumArgs(L, 4, "hkQuaternion:\"setShortestRotationDamped\"");
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f from = hkVector4_check(L, 2);
    hkVector4f to = hkVector4_check(L, 3);
    hkSimdFloat32 gain = hkSimdFloat32::fromFloat(FUN_1419fbe90(L, 4));
    hkQuaternionUtilImpl<float>::_computeShortestRotationDamped(from, to, gain, q);
    return 0;
}
}   // namespace f4m_1419ff820
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419ffa70
namespace f4m_1419ffa70 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
};

class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
};

class __declspec(align(16)) hkQuaternionf
{
public:
    void decomposeRestAxis(const hkVector4f& restAxis, hkQuaternionf& restQuat, hkSimdFloat32& angle) const;
    hkVector4f m_vec;
};

void FUN_1419fbea0(hkbInternal::lua_State* L, float value);     // hkbLuaBase::hkReal_push

class hkbLuaBase
{
public:
    static int hkQuaternion_decomposeRestAxis(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419ffa70
int hkbLuaBase::hkQuaternion_decomposeRestAxis(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQuaternion:\"decomposeRestAxis\"");
    hkSimdFloat32 angle;
    hkQuaternionf restQuat;
    hkQuaternionf& q = hkQuaternion_check(L, 1);
    hkVector4f axis;
    axis.m_quad = hkVector4_check(L, 2).m_quad;
    q.decomposeRestAxis(axis, restQuat, angle);
    FUN_1419fbea0(L, _mm_cvtss_f32(angle.m_real));
    return 1;
}
}   // namespace f4m_1419ffa70

// @f4 0x1419ffaf0
namespace f4m_1419ffaf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    __m128 m0; // +0x0
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
};

struct Object3
{
    __m128 m0; // +0x0
};


void* FUN_1419fafb0(void*, int, const char*);
Object* FUN_1419fdf90(void*, int);
Object3* FUN_1419ff100(void*, int);
Object2* FUN_141a00f60(void*, int);

int FUN_1419ffaf0(void* apArg1)
{
    FUN_1419fafb0(apArg1, 4, "hkQsTransform:set");
    Object* result2 = (Object*)(FUN_1419fdf90(apArg1, 4));
    Object3* result3 = (Object3*)(FUN_1419ff100(apArg1, 3));
    Object* result4 = (Object*)(FUN_1419fdf90(apArg1, 2));
    Object2* result5 = (Object2*)(FUN_141a00f60(apArg1, 1));
    result5->m0 = result4->m0;
    result5->m10 = result3->m0;
    result5->m20 = result2->m0;
    return 0;
}
}   // namespace f4m_1419ffaf0

// @f4 0x1419ffb90
namespace f4m_1419ffb90 {
extern const __m128 DAT_143828650;   // g_vectorfConstants[HK_QUADREAL_0001]
extern const __m128 DAT_143828480;   // g_vectorfConstants[HK_QUADREAL_1]
class hkVector4f {
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
class hkQuaternionf { public: hkVector4f m_vec; };
class hkQsTransformf {
public:
    void setIdentity() {
        m_translation.setZero();
        m_rotation.m_vec = reinterpret_cast<const hkVector4f&>(DAT_143828650);
        m_scale = reinterpret_cast<const hkVector4f&>(DAT_143828480);
    }
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
namespace hkbInternal { struct lua_State; }
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setIdentity(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ffb90
int hkbLuaBase::hkQsTransform_setIdentity(hkbInternal::lua_State* L) {
    checkNumArgs(L, 1, "hkQsTransform:setIdentity");
    hkQsTransformf& t = hkQsTransform_check(L, 1);
    t.setIdentity();
    return 0;
}
}   // namespace f4m_1419ffb90

// @f4 0x1419ffbf0
namespace f4m_1419ffbf0 {
extern void FUN_1419fafb0(uint64_t, uint64_t, uint64_t);
extern void FUN_1419fdd80(uint64_t, uint64_t);
extern uint64_t FUN_141a00f60(uint64_t, uint64_t);

uint64_t FUN_1419ffbf0(uint64_t argument1)
{
  uint64_t value1;

  FUN_1419fafb0((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("hkQsTransform:getTranslation"));
  value1 = FUN_141a00f60((uint64_t)(argument1), (uint64_t)(1));
  FUN_1419fdd80((uint64_t)(argument1), (uint64_t)(value1));
  return 1;
}
}   // namespace f4m_1419ffbf0

// @f4 0x1419ffc40
namespace f4m_1419ffc40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f
{
    __m128 m_quad;
};

struct hkQsTransformf
{
    hkVector4f m_translation;
};

void* FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f* FUN_1419fdf90(hkbInternal::lua_State*, int);
hkQsTransformf* FUN_141a00f60(hkbInternal::lua_State*, int);

class hkbLuaBase
{
public:
    static int hkQsTransform_setTranslation(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419ffc40
int hkbLuaBase::hkQsTransform_setTranslation(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 2, "hkQsTransform:setTranslation");
    const hkVector4f* translation = FUN_1419fdf90(L, 2);
    hkQsTransformf* transform = FUN_141a00f60(L, 1);
    transform->m_translation.m_quad = translation->m_quad;
    return 0;
}
}   // namespace f4m_1419ffc40

// @f4 0x1419ffca0
namespace f4m_1419ffca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419fafb0(void*, int, const char*);
void FUN_1419fdd80(void*, void*);
Object* FUN_141a00f60(void*, int);

int FUN_1419ffca0(void* apArg1)
{
    FUN_1419fafb0(apArg1, 1, "hkQsTransform:getScale");
    FUN_1419fdd80(apArg1, &(FUN_141a00f60(apArg1, 1))->m20);
    return 1;
}
}   // namespace f4m_1419ffca0

// @f4 0x1419ffcf0
namespace f4m_1419ffcf0 {
extern const char DAT_142df2d20[];

struct Transform_1419ffcf0
{
    float scale[4];              
};
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void* FUN_141a00f60(void* self, int index);

int FUN_1419ffcf0(void* self)
{
    FUN_1419fafb0(self, 2, DAT_142df2d20);
    Transform_1419ffcf0* transform = reinterpret_cast<Transform_1419ffcf0*>(FUN_1419fdf90(self, 2));
    void* target = FUN_141a00f60(self, 1);

    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(target) + 0x20) =
        *reinterpret_cast<const __m128*>(transform->scale);

    return 0;
}
}   // namespace f4m_1419ffcf0

// @f4 0x1419ffd50
namespace f4m_1419ffd50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1419fafb0(void*, int, const char*);
void FUN_1419fee90(void*, void*);
Object* FUN_141a00f60(void*, int);

int FUN_1419ffd50(void* apArg1)
{
    FUN_1419fafb0(apArg1, 1, "hkQsTransform:getRotation");
    FUN_1419fee90(apArg1, &(FUN_141a00f60(apArg1, 1))->m10);
    return 1;
}
}   // namespace f4m_1419ffd50

// @f4 0x1419ffda0
namespace f4m_1419ffda0 {
struct Quaternion_1419fe5d0;

extern char DAT_142df2d58[];
void* FUN_1419fafb0(void*,int,const char*);
Quaternion_1419fe5d0* FUN_1419ff100(void*,int);
void* FUN_141a00f60(void* self, int type);

int FUN_1419ffda0(void* self)
{
    FUN_1419fafb0(self, 2, DAT_142df2d58);
    void* rotation = FUN_1419ff100(self, 2);
    void* target = FUN_141a00f60(self, 1);
    __m128 value = *(__m128*)rotation;
    *(__m128*)((char*)target + 0x10) = value;
    return 0;
}
}   // namespace f4m_1419ffda0

// @f4 0x1419ffe00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ffe00 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

namespace hkbInternal
{
struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* state, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* state, int index);
    static int hkQsTransform_setInterpolate4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419ffe00
int hkbLuaBase::hkQsTransform_setInterpolate4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 4, "hkQsTransform:setInterpolate4");
    const hkSimdFloat32 weight = hkSimdFloat32::convert(_mm_set1_ps(FUN_1419fbe90(state, 4)));
    const hkQsTransformf& end = hkQsTransform_check(state, 3);
    const hkQsTransformf& start = hkQsTransform_check(state, 2);
    hkQsTransformf& output = hkQsTransform_check(state, 1);
    output.setInterpolate4(start, end, weight);
    return 0;
}

}   // namespace f4m_1419ffe00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fff30
namespace f4m_1419fff30 {
namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static int hkQsTransform_setInverse(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fff30
int hkbLuaBase::hkQsTransform_setInverse(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkQsTransform:setInverse");
    const hkQsTransformf& source = hkQsTransform_check(L, 2);
    hkQsTransformf& destination = hkQsTransform_check(L, 1);
    destination.setInverse(source);
    return 0;
}
}   // namespace f4m_1419fff30

// @f4 0x1419ffff0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419ffff0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

namespace hkbInternal {
struct lua_State;
}

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* functionName);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& t);
    static hkQuaternionf& hkQuaternion_check(hkbInternal::lua_State* L, int index);
    static hkQuaternionf& hkQuaternion_push(hkbInternal::lua_State* L, const hkQuaternionf& q);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, const hkVector4f& v);
    static int hkQsTransform_setMul(hkbInternal::lua_State* L);
};

static __forceinline void quatMul(hkQuaternionf& out, const hkQuaternionf& q0, const hkQuaternionf& q1) {
    const hkSimdFloat32 q0Real = q0.getRealPart();
    const hkSimdFloat32 q1Real = q1.getRealPart();
    hkVector4f vec;
    vec.setCross(q0.getImag(), q1.getImag());
    vec.addMul(q0Real, q1.getImag());
    vec.addMul(q1Real, q0.getImag());
    const hkSimdFloat32 w = (q0Real * q1Real) - q0.getImag().dot<3>(q1.getImag());
    out.m_vec.setXYZ_W(vec, w);
}

static __forceinline void qsMul(hkQsTransformf& out, const hkQsTransformf& aTb, const hkQsTransformf& bTc) {
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    out.m_translation.setAdd(aTb.m_translation, extraTrans);
    quatMul(out.m_rotation, aTb.m_rotation, bTc.m_rotation);
    out.m_scale.setMul(aTb.m_scale, bTc.m_scale);
}

// src: PC_PDB_2019 0x1419ffff0
int hkbLuaBase::hkQsTransform_setMul(hkbInternal::lua_State* L) {
    checkNumArgs(L, 3, "hkQsTransform:setMul");
    const hkQsTransformf& b = hkQsTransform_check(L, 3);
    const hkQsTransformf& a = hkQsTransform_check(L, 2);
    qsMul(hkQsTransform_check(L, 1), a, b);
    return 0;
}
}   // namespace f4m_1419ffff0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
