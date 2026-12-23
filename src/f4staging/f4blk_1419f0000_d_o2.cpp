// src/f4staging/f4blk_1419f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1419fd020
namespace f4m_1419fd020 {
extern char DAT_142df1aa0[];

void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbea0(void*, float);

int FUN_1419fd020(void* L)
{
    FUN_1419fafb0(L, 1, DAT_142df1aa0);
    __m128 v = *(__m128*)FUN_1419fdf90(L, 1);
    __m128 x1 = v;
    __m128 x0 = v;
    x1 = _mm_shuffle_ps(x1, v, 0x55);
    x0 = _mm_shuffle_ps(x0, v, 0x00);
    v = _mm_shuffle_ps(v, v, 0xaa);
    x1 = _mm_add_ps(x1, x0);
    x1 = _mm_add_ps(x1, v);
    x1 = x1;
    FUN_1419fbea0(L, _mm_cvtss_f32(x1));
    return 1;
}
}   // namespace f4m_1419fd020

// @f4 0x1419fd080
namespace f4m_1419fd080 {
namespace hkbInternal {
struct lua_State;
}

void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f* FUN_1419fdf90(hkbInternal::lua_State*, int);
void FUN_1419fbea0(hkbInternal::lua_State*, float);

class hkbLuaBase_9fd080
{
public:
    static int hkVector4_horizontalAdd4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd080
int hkbLuaBase_9fd080::hkVector4_horizontalAdd4(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 1, "hkVector4:horizontalAdd4");
    const hkVector4f* vec = FUN_1419fdf90(L, 1);
    __m128 value = vec->m_quad;
    __m128 swapped = _mm_shuffle_ps(value, value, 0x4e);
    swapped = _mm_add_ps(swapped, value);
    __m128 paired = _mm_shuffle_ps(swapped, swapped, 0xb1);
    swapped = _mm_add_ps(swapped, paired);
    FUN_1419fbea0(L, _mm_cvtss_f32(swapped));
    return 1;
}
}   // namespace f4m_1419fd080

// @f4 0x1419fd0e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd0e0 {
// This unit has its own copy of the reciprocal square root constants.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

namespace hkbInternal
{
    struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int count, const char* function);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd0e0
int hkbLuaBase::hkVector4_length3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:length3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.length<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    FUN_1419fbea0(L, length.getReal());
    return 1;
}


}   // namespace f4m_1419fd0e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd180
namespace f4m_1419fd180 {
// src: PC_PDB_2019 0x1419fd180

namespace hkbInternal {
struct lua_State;
}

struct hkVector4f {
    __m128 m_quad;
};

extern void FUN_1419fafb0(hkbInternal::lua_State* L, int32_t numArgs, const char* funcName);
extern hkVector4f& FUN_1419fdf90(hkbInternal::lua_State* L, int32_t index);
extern void FUN_1419fbea0(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
public:
    static int hkVector4_lengthSquared3(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_lengthSquared3(hkbInternal::lua_State* L) {
    FUN_1419fafb0(L, 1, "hkVector4:lengthSquared3");
    hkVector4f& v = FUN_1419fdf90(L, 1);
    __m128 sq = _mm_mul_ps(v.m_quad, v.m_quad);
    __m128 y = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 x = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 z = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 dot = _mm_add_ps(_mm_add_ps(y, x), z);
    FUN_1419fbea0(L, _mm_cvtss_f32(dot));
    return 1;
}
}   // namespace f4m_1419fd180

// @f4 0x1419fd1f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd1f0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd1f0
int hkbLuaBase::hkVector4_lengthInverse3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse3");
    const hkVector4f& vector = hkVector4_check(L, 1);
    FUN_1419fbea0(L, vector.lengthInverse<3>().getReal());
    return 1;
}
}   // namespace f4m_1419fd1f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd280
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd280 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

namespace hkbInternal
{
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_length4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd280
int hkbLuaBase::hkVector4_length4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:length4");
    const hkVector4f& vector = hkVector4_check(state, 1);
    FUN_1419fbea0(state, vector.length<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd280
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd310
namespace f4m_1419fd310 {
namespace hkbInternal
{
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* L, hkReal value);

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthSquared4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd310
int hkbLuaBase::hkVector4_lengthSquared4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthSquared4");
    const hkVector4f& v = hkVector4_check(L, 1);
    FUN_1419fbea0(L, v.lengthSquared<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd310

// @f4 0x1419fd370
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd370 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* L, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_lengthInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd370
int hkbLuaBase::hkVector4_lengthInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:lengthInverse4");
    const hkVector4f& vector = hkVector4_check(L, 1);
    FUN_1419fbea0(L, vector.lengthInverse<4>().getReal());
    return 1;
}
}   // namespace f4m_1419fd370
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd400
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd400 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalize3(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd400
int hkbLuaBase::hkVector4_normalize3(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalize3");
    hkVector4_check(state, 1).normalize<3>();
    return 0;
}
}   // namespace f4m_1419fd400
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd490
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd490 {
// The Havok SSE constants this unit reads live in the executable's read-only data. The linker names of those copies
// are not recorded, so they are referred to by address here, as the rest of the unit's external data is.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0


namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
public:
    static int hkVector4_normalizeWithLength3(hkbInternal::lua_State* L);
};

void FUN_1419fafb0(hkbInternal::lua_State* L, int count, const char* name);
hkVector4f& FUN_1419fdf90(hkbInternal::lua_State* L, int index);
void FUN_1419fbea0(hkbInternal::lua_State* L, float length);

extern const char DAT_142df1ba8[];

// src: PC_PDB_2019 0x1419fd490
int hkbLuaBase::hkVector4_normalizeWithLength3(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 1, DAT_142df1ba8);
    hkVector4f& vec = FUN_1419fdf90(L, 1);
    hkSimdFloat32 len = vec.normalizeWithLength3();
    FUN_1419fbea0(L, len);
    return 1;
}
}   // namespace f4m_1419fd490
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd530
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd530 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

namespace hkbInternal
{
struct lua_State;
}

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_normalize4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd530
int hkbLuaBase::hkVector4_normalize4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:normalize4");
    hkVector4_check(L, 1).normalize<4>();
    return 0;
}
}   // namespace f4m_1419fd530
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd5c0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419fd5c0 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

namespace hkbInternal
{
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* state, float value);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* state, int expected, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
    static int hkVector4_normalizeWithLength4(hkbInternal::lua_State* state);
};

// src: PC_PDB_2019 0x1419fd5c0
int hkbLuaBase::hkVector4_normalizeWithLength4(hkbInternal::lua_State* state)
{
    checkNumArgs(state, 1, "hkVector4:normalizeWithLength4");
    hkVector4f& vector = hkVector4_check(state, 1);
    const hkSimdFloat32 length = vector.normalizeWithLength<4>();
    FUN_1419fbea0(state, length.getReal());
    return 1;
}
}   // namespace f4m_1419fd5c0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419fd660
namespace f4m_1419fd660 {
namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void fastNormalize3()
    {
        __m128 p = _mm_mul_ps(m_quad, m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 s = _mm_add_ps(_mm_add_ps(y, x), z);

        __m128 mask = _mm_cmple_ps(s, _mm_setzero_ps());
        __m128& s_ref = s;
        s_ref = _mm_rsqrt_ps(s_ref);
        m_quad = _mm_mul_ps(_mm_andnot_ps(mask, s), m_quad);
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalize3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd660
int hkbLuaBase::hkVector4_fastNormalize3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalize3");
    hkVector4f& v = hkVector4_check(L, 1);
    v.fastNormalize3();
    return 0;
}
}   // namespace f4m_1419fd660

// @f4 0x1419fd6d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419fd6d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkbInternal {
struct lua_State;
}

void FUN_1419fbea0(hkbInternal::lua_State* L, float value);

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd6d0
int hkbLuaBase::hkVector4_fastNormalizeWithLength3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "hkVector4:fastNormalizeWithLength3");
    hkVector4f& vector = hkVector4_check(L, 1);
    const hkSimdFloat32 length = vector.fastNormalizeWithLength3();
    FUN_1419fbea0(L, length.getReal());
    return 1;
}
}   // namespace f4m_1419fd6d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419fd750
namespace f4m_1419fd750 {
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fd750(void* object)
{
    FUN_1419fafb0(object, 1, "hkVector4:fastNormalize3NonZero");
    float* data = reinterpret_cast<float*>(FUN_1419fdf90(object, 1));

    __m128 regs[4];
    regs[3] = _mm_load_ps(data);
    regs[2] = _mm_mul_ps(regs[3], regs[3]);
    regs[1] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(1, 1, 1, 1));
    regs[0] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(0, 0, 0, 0));
    regs[2] = _mm_shuffle_ps(regs[2], regs[2], _MM_SHUFFLE(2, 2, 2, 2));
    regs[1] = _mm_add_ps(regs[1], regs[0]);
    regs[1] = _mm_add_ps(regs[1], regs[2]);
    regs[0] = _mm_rsqrt_ps(regs[1]);
    regs[3] = _mm_mul_ps(regs[3], regs[0]);
    _mm_store_ps(data, regs[3]);

    return 0;
}
}   // namespace f4m_1419fd750

// @f4 0x1419fd7b0
namespace f4m_1419fd7b0 {
namespace hkbInternal
{
	struct lua_State;
}

// Stand-in for the 16-byte SIMD vector used by hkVector4f.
class hkVector4f
{
public:
	union
	{
		__m128 m_quad;
		struct
		{
			float x;
			float y;
			float z;
			float w;
		};
	};
};

class hkbLuaBase
{
private:
	static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
	static int hkVector4_setXYZW(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd7b0
int hkbLuaBase::hkVector4_setXYZW(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 3, "hkVector4:setXYZW");
	const hkVector4f& w = hkVector4_check(L, 3);
	const hkVector4f& xyz = hkVector4_check(L, 2);
	hkVector4f& result = hkVector4_check(L, 1);
	result.m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), 0xC4);
	return 0;
}
}   // namespace f4m_1419fd7b0

// @f4 0x1419fd830
namespace f4m_1419fd830 {
struct Object_1419fd830 {
    __m128 values;                     
};

extern char DAT_142df1c80[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fd830(void* context)
{
    FUN_1419fafb0(context, 2, DAT_142df1c80);
    Object_1419fd830* wSource = reinterpret_cast<Object_1419fd830*>(FUN_1419fdf90(context, 2));
    Object_1419fd830* target = reinterpret_cast<Object_1419fd830*>(FUN_1419fdf90(context, 1));

    __m128 targetVec = target->values;
    __m128 combined = _mm_unpackhi_ps(targetVec, wSource->values);
    target->values = _mm_shuffle_ps(targetVec, combined, 0xc4);

    return 0;
}
}   // namespace f4m_1419fd830

// @f4 0x1419fd890
namespace f4m_1419fd890 {
void* FUN_1419fafb0(void*,int,const char*);
void* FUN_1419fdf90(void* self, int index);

int FUN_1419fd890(void* self)
{
    FUN_1419fafb0(self, 2, "hkVector4:setXYZ");

    void* a = FUN_1419fdf90(self, 2);
    void* b = FUN_1419fdf90(self, 1);

    __m128 va = *(__m128*)a;
    __m128 vb = *(__m128*)b;

    __m128 hi = _mm_unpackhi_ps(va, vb);
    __m128 result = _mm_shuffle_ps(va, hi, 0xC4);
    *(__m128*)b = result;

    return 0;
}
}   // namespace f4m_1419fd890

// @f4 0x1419fd8f0
namespace f4m_1419fd8f0 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setXYZ_0(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }
};

class hkbLuaBase
{
public:
    static int hkVector4_setXYZ0(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fd8f0
int hkbLuaBase::hkVector4_setXYZ0(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setXYZ0");
    const hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setXYZ_0(v);
    return 0;
}
}   // namespace f4m_1419fd8f0

// @f4 0x1419fd950
namespace f4m_1419fd950 {
class hkbLuaBase;
namespace hkbInternal {
struct lua_State;
}
class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State *, int, char const *);
    static int hkVector4_setReciprocal4(hkbInternal::lua_State * L);
};

extern __m128 DAT_142db9e90;

uint8_t * FUN_1419fdf90(uint8_t *, int);

// src: PC_PDB_2019 0x1419fd950
int hkbLuaBase::hkVector4_setReciprocal4(hkbInternal::lua_State * L)
{
    uint8_t * a1 = (uint8_t *)L;
    uint8_t *v1;
    uint8_t *v2;
    __m128 v3;
    __m128 v4;

    hkbLuaBase::checkNumArgs((hkbInternal::lua_State *)(a1), 2, (char const *)("hkVector4:setReciprocal4"));
    v1 = FUN_1419fdf90(a1,2);
    v2 = FUN_1419fdf90(a1,1);
    v4 = _mm_rcp_ps(*(__m128 *)v1);
    v3 = _mm_mul_ps(*(__m128 *)v1, v4);
    v3 = _mm_sub_ps(DAT_142db9e90, v3);
    v3 = _mm_mul_ps(v3, v4);
    *(__m128 *)v2 = v3;
    return 0;
}
}   // namespace f4m_1419fd950

// @f4 0x1419fd9c0
namespace f4m_1419fd9c0 {
namespace hkbInternal { struct lua_State; }
extern const __m128 DAT_142db9e90;   // hkQuadReal 2
extern const __m128 DAT_143828480;   // g_vectorfConstants[HK_QUADREAL_1]
class hkVector4f {
public:
    void setReciprocal(const hkVector4f& a) {
        const __m128 r = _mm_rcp_ps(a.m_quad);
        m_quad = _mm_mul_ps(_mm_sub_ps(DAT_142db9e90, _mm_mul_ps(a.m_quad, r)), r);
    }
    void setW(const __m128 w) { m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w), _MM_SHUFFLE(3, 0, 1, 0)); }
    __m128 m_quad;
};
class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int i);
    static int hkVector4_setReciprocal3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fd9c0
int hkbLuaBase::hkVector4_setReciprocal3(hkbInternal::lua_State* L) {
    checkNumArgs(L, 2, "hkVector4:setReciprocal3");
    hkVector4f& v = hkVector4_check(L, 2);
    hkVector4f& self = hkVector4_check(L, 1);
    self.setReciprocal(v);
    self.setW(DAT_143828480);
    return 0;
}
}   // namespace f4m_1419fd9c0

// @f4 0x1419fda40
namespace f4m_1419fda40 {
extern const __m128 DAT_142db9ea0;
extern const __m128 DAT_142db9eb0;

namespace hkbInternal {
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline void setSqrtInverse4(const hkVector4f& vec)
    {
        const __m128 approx = _mm_rsqrt_ps(vec.m_quad);
        const __m128 refined = _mm_mul_ps(
            _mm_sub_ps(DAT_142db9ea0, _mm_mul_ps(_mm_mul_ps(vec.m_quad, approx), approx)),
            _mm_mul_ps(DAT_142db9eb0, approx));
        m_quad = refined;
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, char const* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_setSqrtInverse4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fda40
int hkbLuaBase::hkVector4_setSqrtInverse4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setSqrtInverse4");
    hkVector4f& v2 = hkVector4_check(L, 2);
    hkVector4f& v1 = hkVector4_check(L, 1);
    v1.setSqrtInverse4(v2);
    return 0;
}
}   // namespace f4m_1419fda40

// @f4 0x1419fdac0
namespace f4m_1419fdac0 {
struct Vector4_1419fdac0 {
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1d20[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbde0(void* self, bool ok);

int FUN_1419fdac0(void* self)
{
    FUN_1419fafb0(self, 1, DAT_142df1d20);

    Vector4_1419fdac0* v = reinterpret_cast<Vector4_1419fdac0*>(FUN_1419fdf90(self, 1));

    __m128 vec = _mm_load_ps(&v->x);
    __m128 cmp = _mm_cmpord_ps(vec, vec);
    int mask = _mm_movemask_ps(cmp) & 7;
    bool ok = (mask == 7);

    FUN_1419fbde0(self, ok);

    return 1;
}
}   // namespace f4m_1419fdac0

// @f4 0x1419fdb20
namespace f4m_1419fdb20 {
extern char DAT_142df1d30[];

struct Vector4_1419fdb20 {
    float x;
    float y;
    float z;
    float w;
};

struct Object_1419fdb20;

extern "C" void FUN_1419fafb0(Object_1419fdb20* self, int a2, const char* name);
extern "C" Vector4_1419fdb20* FUN_1419fdf90(Object_1419fdb20* self, int a2);
extern "C" void FUN_1419fbde0(Object_1419fdb20* self, bool ok);

int FUN_1419fdb20(Object_1419fdb20* self)
{
    Object_1419fdb20* saved = self;
    FUN_1419fafb0(self, 1, DAT_142df1d30);
    Vector4_1419fdb20* value = FUN_1419fdf90(self, 1);
    __m128 v = _mm_load_ps(reinterpret_cast<const float*>(value));
    int mask = _mm_movemask_ps(_mm_cmpord_ps(v, v));
    bool ok = (mask == 0xf);
    FUN_1419fbde0(saved, ok);
    return 1;
}
}   // namespace f4m_1419fdb20

// @f4 0x1419fdb70
namespace f4m_1419fdb70 {
namespace hkbInternal
{
struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdb70
int hkbLuaBase::hkVector4_isNormalized3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized3");
    const float epsilon = FUN_1419fbe90(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<3>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace f4m_1419fdb70

// @f4 0x1419fdc30
namespace f4m_1419fdc30 {
namespace hkbInternal
{
struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void bool_push(hkbInternal::lua_State* L, bool value);
    static int hkVector4_isNormalized4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fdc30
int hkbLuaBase::hkVector4_isNormalized4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:isNormalized4");
    const float epsilon = FUN_1419fbe90(L, 2);
    const hkVector4f& vector = hkVector4_check(L, 1);
    const hkBool normalized = vector.isNormalized<4>(epsilon);
    bool_push(L, normalized);
    return 1;
}
}   // namespace f4m_1419fdc30

// @f4 0x1419fdcf0
namespace f4m_1419fdcf0 {
namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* signature);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static void int_push(hkbInternal::lua_State* L, int value);
    static int hkVector4_getMajorAxis3(hkbInternal::lua_State* L);
};

extern const char DAT_142df1d70[];
extern const __m128 DAT_142df16d0;
extern const unsigned char DAT_142dcab90[];

// src: PC_PDB_2019 0x1419fdcf0
int hkbLuaBase::hkVector4_getMajorAxis3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, DAT_142df1d70);
    __m128i raw = _mm_load_si128(reinterpret_cast<const __m128i*>(&hkVector4_check(L, 1)));
    __m128 absValues = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(raw, 1), 1));
    __m128 axes[3] = {
        _mm_shuffle_ps(absValues, absValues, 0x55),
        _mm_shuffle_ps(absValues, absValues, 0x00),
        _mm_shuffle_ps(absValues, absValues, 0xaa)
    };
    __m128 largest = _mm_max_ps(axes[0], axes[1]);
    largest = _mm_max_ps(axes[2], largest);
    __m128 major = _mm_and_ps(_mm_cmple_ps(largest, absValues), DAT_142df16d0);
    int index = _mm_movemask_ps(major);
    int_push(L, DAT_142dcab90[index]);
    return 1;
}
}   // namespace f4m_1419fdcf0

// @f4 0x1419fdd80
namespace f4m_1419fdd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object4* vf1(int);
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};


extern int DAT_145b02960;
Object5* FUN_141a033c0(void*, int);
void* FUN_141a0fb10(void*, const char*);
void* FUN_141a56560(void*, unsigned int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* FUN_1419fdd80(void* L, Object3* vv)
{
    Object5* result = (Object5*)(FUN_141a033c0(L, 8));
    Object* result2 = (Object*)TlsGetValue(DAT_145b02960);
    Object4* result3 = (Object4*)result2->m58->vf1(0x10);
    if (result3 != 0)
    {
        result3->m0 = vv->m0;
    }
    result->m0 = result3;
    FUN_141a0fb10(L, "Havok.hkVector4");
    FUN_141a56560(L, 0xfffffffe);
    return result->m0;
}
}   // namespace f4m_1419fdd80

// @f4 0x1419fde10
namespace f4m_1419fde10 {
// src: PC_PDB_2019 0x1419fde10

namespace hkbInternal
{
    struct lua_State;
    int lua_gettop(lua_State* L);
    float luaL_checknumber(lua_State* L, int idx);
    int luaL_error(lua_State* L, const char* fmt, ...);
}

class hkbLuaBase
{
    static int hkVector4_new(hkbInternal::lua_State* L);
    static hkVector4f& hkVector4_push(hkbInternal::lua_State* L, hkVector4f const& value);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int idx);
};

extern hkVector4f DAT_143828470;

int hkbLuaBase::hkVector4_new(hkbInternal::lua_State* L)
{
    switch (hkbInternal::lua_gettop(L))
    {
    case 0:
        hkVector4_push(L, DAT_143828470);
        return 1;
    case 1:
        hkVector4_push(L, hkVector4_check(L, 1));
        return 1;
    case 3:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            hkVector4f value(a, b, c);
            hkVector4_push(L, value);
            return 1;
        }
    case 4:
        {
            float a = hkbInternal::luaL_checknumber(L, 1);
            float b = hkbInternal::luaL_checknumber(L, 2);
            float c = hkbInternal::luaL_checknumber(L, 3);
            float d = hkbInternal::luaL_checknumber(L, 4);
            hkVector4f value(a, b, c, d);
            hkVector4_push(L, value);
            return 1;
        }
    default:
        hkbInternal::luaL_error(L, "Error: %s expected %s arguments, found %d.",
                                "hkVector4.new", "0, 1, 2 or 4", hkbInternal::lua_gettop(L));
        return 1;
    }
}
}   // namespace f4m_1419fde10

// @f4 0x1419fdf90
namespace f4m_1419fdf90 {
struct FloatQuad_1419fdf90
{
    __m128 data;
};

extern uint32_t DAT_145b0a490;
extern uint8_t DAT_145b0a480;

bool FUN_1419fe060(void* object, uint32_t type);
void** FUN_141a56630(void* object, uint32_t type);
uint32_t FUN_141a56040(void* object, uint32_t type);
float FUN_141a565f0(void* object, uint32_t type);
void* FUN_1419fdd80(void* object, FloatQuad_1419fdf90* value);
void FUN_141a56530(void* object, uint32_t type);
void FUN_141a0f440(void* object, int code, uint32_t type, const char* message);

void* FUN_1419fdf90(void* object, uint32_t type)
{
    if (FUN_1419fe060(object, type))
        return *FUN_141a56630(object, type);

    if (FUN_141a56040(object, type))
    {
        float value = FUN_141a565f0(object, type);
        FloatQuad_1419fdf90 quad;
        quad.data = _mm_set_ps(value, value, value, value);
        void* result = FUN_1419fdd80(object, &quad);
        FUN_141a56530(object, type);
        return result;
    }

    FUN_141a0f440(object, 0, type, "Unexpected type found");
    if ((DAT_145b0a490 & 1) == 0)
        DAT_145b0a490 |= 1;
    return &DAT_145b0a480;
}
}   // namespace f4m_1419fdf90
