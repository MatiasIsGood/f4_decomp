// src/f4staging/f4blk_1419f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419fc050
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419fc050 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkbInternal {
struct lua_State;
}

float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

class hkbLuaBase {
    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_setAll3(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc050
int hkbLuaBase::hkVector4_setAll3(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:setAll3");
    const float value = FUN_1419fbe90(L, 2);
    hkVector4f& vector = hkVector4_check(L, 1);
    vector.setAll3(value);
    return 0;
}
}   // namespace f4m_1419fc050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419fc0c0
namespace f4m_1419fc0c0 {
extern const char DAT_142df17a0[];

void* FUN_1419fafb0(void* self, int index, const char* name);
void* FUN_1419fdf90(void* self, int index);

struct VectorResult1419fc0c0_1419fc0c0 {
    float x;
    float y;
    float z;
    float w;
};

int FUN_1419fc0c0(void* self)
{
    void* saved = self;
    FUN_1419fafb0(self, 1, DAT_142df17a0);
    VectorResult1419fc0c0_1419fc0c0* result = (VectorResult1419fc0c0_1419fc0c0*)FUN_1419fdf90(saved, 1);
    __m128 zero = _mm_setzero_ps();
    *(__m128*)result = zero;
    return 0;
}
}   // namespace f4m_1419fc0c0

// @f4 0x1419fc100
namespace f4m_1419fc100 {
namespace hkbInternal { struct lua_State; }
void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f& FUN_1419fdf90(hkbInternal::lua_State*, int);
extern const char DAT_142df17b8[];

// src: PC_PDB_2019 0x1419fc100
int hkVector4_add4(hkbInternal::lua_State* state)
{
    FUN_1419fafb0(state, 2, DAT_142df17b8);
    const hkVector4f& increment = FUN_1419fdf90(state, 2);
    hkVector4f& vector = FUN_1419fdf90(state, 1);
    vector.m_quad = _mm_add_ps(_mm_load_ps(&increment(0)), vector.m_quad);
    return 0;
}
}   // namespace f4m_1419fc100

// @f4 0x1419fc160
namespace f4m_1419fc160 {
namespace hkbInternal { struct lua_State; }
void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f& FUN_1419fdf90(hkbInternal::lua_State*, int);
extern const char DAT_142df17c8[];

// src: PC_PDB_2019 0x1419fc160
int hkVector4_add3clobberW(hkbInternal::lua_State* state)
{
    FUN_1419fafb0(state, 2, DAT_142df17c8);
    const hkVector4f& increment = FUN_1419fdf90(state, 2);
    hkVector4f& vector = FUN_1419fdf90(state, 1);
    vector.m_quad = _mm_add_ps(_mm_load_ps(&increment(0)), vector.m_quad);
    return 0;
}
}   // namespace f4m_1419fc160

// @f4 0x1419fc1c0
namespace f4m_1419fc1c0 {
// src: PC_PDB_2019 0x1419fc1c0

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
	static void checkNumArgs(hkbInternal::lua_State* state, int numArgs, const char* functionName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* state, int index);
	static int hkVector4_setAdd4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_setAdd4(hkbInternal::lua_State* L)
{
	hkbLuaBase::checkNumArgs(L, 3, "hkVector4:setAdd4");
	hkVector4f& v3 = hkbLuaBase::hkVector4_check(L, 3);
	hkVector4f& v2 = hkbLuaBase::hkVector4_check(L, 2);
	hkVector4f& v1 = hkbLuaBase::hkVector4_check(L, 1);
	v1.m_quad = _mm_add_ps(v2.m_quad, v3.m_quad);
	return 0;
}
}   // namespace f4m_1419fc1c0

// @f4 0x1419fc240
namespace f4m_1419fc240 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
};

class hkbLuaBase
{
public:
    static int hkVector4_sub4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc240
int hkbLuaBase::hkVector4_sub4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:sub4");
    const hkVector4f& b = hkVector4_check(L, 2);
    hkVector4f& a = hkVector4_check(L, 1);
    a.sub(b);
    return 0;
}
}   // namespace f4m_1419fc240

// @f4 0x1419fc2a0
namespace f4m_1419fc2a0 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
};

class hkbLuaBase
{
public:
    static int hkVector4_sub3clobberW(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc2a0
int hkbLuaBase::hkVector4_sub3clobberW(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:sub3clobberW");
    const hkVector4f& b = hkVector4_check(L, 2);
    hkVector4f& a = hkVector4_check(L, 1);
    a.sub(b);
    return 0;
}
}   // namespace f4m_1419fc2a0

// @f4 0x1419fc300
namespace f4m_1419fc300 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fc300
{
    __m128 m_quad;
};

void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fc300* FUN_1419fdf90(hkbInternal::lua_State*, int);

class hkbLuaBase_9fc300
{
public:
    static int hkVector4_setSub4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc300
int hkbLuaBase_9fc300::hkVector4_setSub4(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 3, "hkVector4:setSub4");
    hkVector4f_9fc300* value = FUN_1419fdf90(L, 3);
    hkVector4f_9fc300* minuend = FUN_1419fdf90(L, 2);
    hkVector4f_9fc300* result = FUN_1419fdf90(L, 1);
    result->m_quad = _mm_sub_ps(minuend->m_quad, value->m_quad);
    return 0;
}
}   // namespace f4m_1419fc300

// @f4 0x1419fc380
namespace f4m_1419fc380 {
// src: PC_PDB_2019 0x1419fc380
// Lua binding for hkVector4:mul4: multiplies arg 1 component-wise by arg 2 in place.

namespace hkbInternal
{
    struct lua_State;
}

class hkVector4f
{
public:
    __m128 m_quad;

    void mul(const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(b.m_quad, m_quad);
    }
};

class hkbLuaBase
{
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_mul4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_mul4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "hkVector4:mul4");
    hkVector4_check(L, 1).mul(hkVector4_check(L, 2));
    return 0;
}
}   // namespace f4m_1419fc380

// @f4 0x1419fc3e0
namespace f4m_1419fc3e0 {
struct Vec4_1419fc3e0
{
    float x;  
    float y;  
    float z;  
    float w;  
};

extern const char DAT_142df1848[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fc3e0(void* self)
{
    FUN_1419fafb0(self, 3, DAT_142df1848);
    Vec4_1419fc3e0* a = reinterpret_cast<Vec4_1419fc3e0*>(FUN_1419fdf90(self, 3));
    Vec4_1419fc3e0* b = reinterpret_cast<Vec4_1419fc3e0*>(FUN_1419fdf90(self, 2));
    Vec4_1419fc3e0* dst = reinterpret_cast<Vec4_1419fc3e0*>(FUN_1419fdf90(self, 1));
    __m128 va = *(__m128*)a;
    __m128 vb = *(__m128*)b;
    *(__m128*)dst = _mm_mul_ps(vb, va);
    return 0;
}
}   // namespace f4m_1419fc3e0

// @f4 0x1419fc460
namespace f4m_1419fc460 {
// src: PC_PDB_2019 0x1419fc460

namespace hkbInternal {
struct lua_State;
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkbLuaBase {
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
    static int hkVector4_addMul4(hkbInternal::lua_State* L);
};

int hkbLuaBase::hkVector4_addMul4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkVector4:addMul4");
    hkVector4f& mul = hkVector4_check(L, 3);
    hkVector4f& rhs = hkVector4_check(L, 2);
    hkVector4f& dst = hkVector4_check(L, 1);
    dst.m_quad = _mm_add_ps(_mm_mul_ps(rhs.m_quad, mul.m_quad), dst.m_quad);
    return 0;
}
}   // namespace f4m_1419fc460

// @f4 0x1419fc4e0
namespace f4m_1419fc4e0 {
namespace hkbInternal { struct lua_State; }

class hkVector4f
{
public:
	void subMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad)); }
	__m128 m_quad;
};

class hkbLuaBase
{
public:
	static int hkVector4_subMul4(hkbInternal::lua_State* L);

private:
	static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
	static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc4e0
int hkbLuaBase::hkVector4_subMul4(hkbInternal::lua_State* L)
{
	checkNumArgs(L, 3, "hkVector4:subMul4");
	const hkVector4f& c = hkVector4_check(L, 3);
	const hkVector4f& b = hkVector4_check(L, 2);
	hkVector4f& a = hkVector4_check(L, 1);
	a.subMul(b, c);
	return 0;
}
}   // namespace f4m_1419fc4e0

// @f4 0x1419fc560
namespace f4m_1419fc560 {
struct Vector4_1419fc560
{
    __m128 data;                      
};
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fc560(void* context)
{
    FUN_1419fafb0(context, 4, "hkVector4:setAddMul4");

    Vector4_1419fc560* c = reinterpret_cast<Vector4_1419fc560*>(FUN_1419fdf90(context, 4));
    Vector4_1419fc560* b = reinterpret_cast<Vector4_1419fc560*>(FUN_1419fdf90(context, 3));
    Vector4_1419fc560* a = reinterpret_cast<Vector4_1419fc560*>(FUN_1419fdf90(context, 2));
    Vector4_1419fc560* result = reinterpret_cast<Vector4_1419fc560*>(FUN_1419fdf90(context, 1));

    result->data = _mm_add_ps(_mm_mul_ps(b->data, c->data), a->data);

    return 0;
}
}   // namespace f4m_1419fc560

// @f4 0x1419fc5f0
namespace f4m_1419fc5f0 {
struct Vector4_1419fc5f0 {
    float x;    
    float y;    
    float z;    
    float w;    
};

extern const char DAT_142df18a8[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fc5f0(void* context)
{
    FUN_1419fafb0(context, 3, DAT_142df18a8);

    Vector4_1419fc5f0* operandB;
    Vector4_1419fc5f0* operandA = reinterpret_cast<Vector4_1419fc5f0*>(FUN_1419fdf90(context, 3));
    operandB = reinterpret_cast<Vector4_1419fc5f0*>(FUN_1419fdf90(context, 2));
    Vector4_1419fc5f0* result = reinterpret_cast<Vector4_1419fc5f0*>(FUN_1419fdf90(context, 1));

    __m128 b = _mm_load_ps(&operandB->x);
    __m128 a = _mm_load_ps(&operandA->x);

    __m128 t0 = _mm_shuffle_ps(a, a, 0xc9);
    t0 = _mm_mul_ps(t0, b);
    __m128 t1 = _mm_shuffle_ps(b, b, 0xc9);
    t1 = _mm_mul_ps(t1, a);
    t0 = _mm_sub_ps(t0, t1);
    t0 = _mm_shuffle_ps(t0, t0, 0xc9);

    _mm_store_ps(&result->x, t0);
    return 0;
}
}   // namespace f4m_1419fc5f0

// @f4 0x1419fc680
namespace f4m_1419fc680 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setInterpolate4(const hkVector4f& a, const hkVector4f& b, float t)
    {
        m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b.m_quad, a.m_quad), _mm_set1_ps(t)), a.m_quad);
    }
};

float FUN_1419fbe90(hkbInternal::lua_State* L, int index);

class hkbLuaBase
{
public:
    static int hkVector4_setInterpolate4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fc680
int hkbLuaBase::hkVector4_setInterpolate4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 4, "hkVector4:setInterpolate4");
    hkVector4_check(L, 1).setInterpolate4(hkVector4_check(L, 2), hkVector4_check(L, 3), FUN_1419fbe90(L, 4));
    return 0;
}
}   // namespace f4m_1419fc680

// @f4 0x1419fc720
namespace f4m_1419fc720 {
struct Quaternion_1419feae0;

extern const char DAT_142df18e0[];

struct Vector4_1419fc720 {
    float x;                     
    float y;                     
    float z;                     
    float w;                     
};

void* FUN_1419fafb0(void*, int, const char*);
float FUN_1419fbe90(Quaternion_1419feae0*, int);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbe60(void*, int);

int FUN_1419fc720(void* context)
{
    FUN_1419fafb0(context, 3, DAT_142df18e0);
    float tolerance = FUN_1419fbe90(reinterpret_cast<Quaternion_1419feae0*>(context), 3);
    Vector4_1419fc720* rhs = reinterpret_cast<Vector4_1419fc720*>(FUN_1419fdf90(context, 2));
    Vector4_1419fc720* lhs = reinterpret_cast<Vector4_1419fc720*>(FUN_1419fdf90(context, 1));

    __m128 toleranceVector = _mm_set1_ps(tolerance);
    __m128 difference = _mm_sub_ps(_mm_load_ps((const float*)lhs), _mm_load_ps((const float*)rhs));
    __m128i bits = _mm_castps_si128(difference);
    bits = _mm_srli_epi32(_mm_slli_epi32(bits, 1), 1);
    difference = _mm_castsi128_ps(bits);

    __m128 within = _mm_cmple_ps(difference, toleranceVector);
    bool allWithin = (_mm_movemask_ps(within) & 7) == 7;

    FUN_1419fbe60(context, allWithin);
    return 1;
}
}   // namespace f4m_1419fc720

// @f4 0x1419fc7c0
namespace f4m_1419fc7c0 {
struct Quaternion_1419feae0;

struct CallFrame_1419fc7c0;

extern const char DAT_142df18f8[];
void* FUN_1419fafb0(void*, int, const char*);
float FUN_1419fbe90(Quaternion_1419feae0*, int);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbe60(void*, int);

int FUN_1419fc7c0(CallFrame_1419fc7c0* frame)
{
    FUN_1419fafb0(frame, 3, DAT_142df18f8);

    float tolerance = FUN_1419fbe90(reinterpret_cast<Quaternion_1419feae0*>(frame), 3);
    const float* reference = reinterpret_cast<const float*>(FUN_1419fdf90(frame, 2));
    const float* candidate = reinterpret_cast<const float*>(FUN_1419fdf90(frame, 1));

    __m128 difference = _mm_sub_ps(_mm_load_ps(candidate), _mm_load_ps(reference));
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(difference), 1), 1));
    __m128 within = _mm_cmple_ps(absolute, _mm_set1_ps(tolerance));

    FUN_1419fbe60(frame, _mm_movemask_ps(within) == 0xF);

    return 1;
}
}   // namespace f4m_1419fc7c0

// @f4 0x1419fc860
namespace f4m_1419fc860 {
struct Vector4_1419fc860 {
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1910[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbe60(void* self, int result);

int FUN_1419fc860(void* self)
{
    FUN_1419fafb0(self, 2, DAT_142df1910);
    Vector4_1419fc860* b = reinterpret_cast<Vector4_1419fc860*>(FUN_1419fdf90(self, 2));
    Vector4_1419fc860* a = reinterpret_cast<Vector4_1419fc860*>(FUN_1419fdf90(self, 1));
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 cmp = _mm_cmplt_ps(va, vb);
    int mask = _mm_movemask_ps(cmp) & 7;
    FUN_1419fbe60(self, mask == 7);
    return 1;
}
}   // namespace f4m_1419fc860

// @f4 0x1419fc8d0
namespace f4m_1419fc8d0 {
void* FUN_1419fafb0(void*,int,const char*);
void* FUN_1419fdf90(void* self, int index);
void FUN_1419fbe60(void* self, int result);

int FUN_1419fc8d0(void* self)
{
    FUN_1419fafb0(self, 2, "hkVector4:allLessThan4");
    void* a = FUN_1419fdf90(self, 2);
    void* b = FUN_1419fdf90(self, 1);
    __m128 vb = _mm_load_ps((const float*)b);
    __m128 va = _mm_load_ps((const float*)a);
    __m128 cmp = _mm_cmplt_ps(vb, va);
    int mask = _mm_movemask_ps(cmp);
    FUN_1419fbe60(self, mask == 0xf);
    return 1;
}
}   // namespace f4m_1419fc8d0

// @f4 0x1419fc940
namespace f4m_1419fc940 {
struct Vector4__1419fc940
{
    float x;    
    float y;    
    float z;    
    float w;    
};

extern char DAT_142df1940;
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fc940(void* context)
{
    FUN_1419fafb0(context, 2, &DAT_142df1940);
    Vector4__1419fc940* src = reinterpret_cast<Vector4__1419fc940*>(FUN_1419fdf90(context, 2));
    Vector4__1419fc940* dst = reinterpret_cast<Vector4__1419fc940*>(FUN_1419fdf90(context, 1));

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    sign = _mm_shuffle_epi32(sign, 0x40);
    __m128 value = _mm_xor_ps(_mm_castsi128_ps(sign), *(__m128*)src);
    *(__m128*)dst = value;

    return 0;
}
}   // namespace f4m_1419fc940

// @f4 0x1419fc9b0
namespace f4m_1419fc9b0 {
namespace hkbInternal {
struct lua_State;
}

struct hkVector4f_9fc9b0
{
    __m128 m_quad;
};

void FUN_1419fafb0(hkbInternal::lua_State*, int, const char*);
hkVector4f_9fc9b0* FUN_1419fdf90(hkbInternal::lua_State*, int);

class hkbLuaBase_9fc9b0
{
public:
    static int hkVector4_setNeg4(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419fc9b0
int hkbLuaBase_9fc9b0::hkVector4_setNeg4(hkbInternal::lua_State* L)
{
    FUN_1419fafb0(L, 2, "hkVector4:setNeg4");
    hkVector4f_9fc9b0* value = FUN_1419fdf90(L, 2);
    hkVector4f_9fc9b0* result = FUN_1419fdf90(L, 1);
    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), 0));
    result->m_quad = _mm_xor_ps(signMask, value->m_quad);
    return 0;
}
}   // namespace f4m_1419fc9b0

// @f4 0x1419fca20
namespace f4m_1419fca20 {
void* FUN_1419fafb0(void*,int,const char*);
void* FUN_1419fdf90(void* self, int index);

struct Vector4_1419fca20 {
    __m128 value;
};

int FUN_1419fca20(void* self)
{
    FUN_1419fafb0(self, 2, "hkVector4:setAbs4");

    Vector4_1419fca20* source = (Vector4_1419fca20*)FUN_1419fdf90(self, 2);
    Vector4_1419fca20* dest = (Vector4_1419fca20*)FUN_1419fdf90(self, 1);

    __m128i v = _mm_castps_si128(source->value);
    v = _mm_slli_epi32(v, 1);
    v = _mm_srli_epi32(v, 1);
    dest->value = _mm_castsi128_ps(v);

    return 0;
}
}   // namespace f4m_1419fca20

// @f4 0x1419fca80
namespace f4m_1419fca80 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern const char DAT_142df1988[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fca80(void* self)
{
    FUN_1419fafb0(self, 3, DAT_142df1988);
    Vector4* a = reinterpret_cast<Vector4*>(FUN_1419fdf90(self, 3));
    Vector4* b = reinterpret_cast<Vector4*>(FUN_1419fdf90(self, 2));
    Vector4* c = reinterpret_cast<Vector4*>(FUN_1419fdf90(self, 1));
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 result = _mm_min_ps(vb, va);
    _mm_store_ps(&c->x, result);
    return 0;
}
}   // namespace f4m_1419fca80

// @f4 0x1419fcb00
namespace f4m_1419fcb00 {
struct Vector4_1419fcb00
{
    float x;  
    float y;  
    float z;  
    float w;  
};

extern const char DAT_142df19a0[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fcb00(void* self)
{
    FUN_1419fafb0(self, 3, DAT_142df19a0);
    Vector4_1419fcb00* a = reinterpret_cast<Vector4_1419fcb00*>(FUN_1419fdf90(self, 3));
    Vector4_1419fcb00* b = reinterpret_cast<Vector4_1419fcb00*>(FUN_1419fdf90(self, 2));
    Vector4_1419fcb00* c = reinterpret_cast<Vector4_1419fcb00*>(FUN_1419fdf90(self, 1));

    __m128 va = _mm_load_ps(&b->x);
    va = _mm_max_ps(va, _mm_load_ps(&a->x));
    _mm_store_ps(&c->x, va);

    return 0;
}
}   // namespace f4m_1419fcb00

// @f4 0x1419fcb80
namespace f4m_1419fcb80 {
void FUN_1416541e0(void*, void*, void*);
void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void* FUN_1419ff100(void*, int);

int FUN_1419fcb80(void* apArg1)
{
    FUN_1419fafb0(apArg1, 3, "hkVector4:setRotatedDir");
    void* result2 = FUN_1419fdf90(apArg1, 3);
    void* result3 = FUN_1419ff100(apArg1, 2);
    void* result4 = FUN_1419fdf90(apArg1, 1);
    FUN_1416541e0(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcb80

// @f4 0x1419fcc00
namespace f4m_1419fcc00 {
void FUN_141654260(void*, void*, void*);
void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void* FUN_1419ff100(void*, int);

int FUN_1419fcc00(void* apArg1)
{
    FUN_1419fafb0(apArg1, 3, "hkVector4:setRotatedInverseDir");
    void* result2 = FUN_1419fdf90(apArg1, 3);
    void* result3 = FUN_1419ff100(apArg1, 2);
    void* result4 = FUN_1419fdf90(apArg1, 1);
    FUN_141654260(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcc00

// @f4 0x1419fcc80
namespace f4m_1419fcc80 {
void FUN_1416542e0(void*, void*, void*);
void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void* FUN_141a00f60(void*, int);

int FUN_1419fcc80(void* apArg1)
{
    FUN_1419fafb0(apArg1, 3, "hkVector4:setTransformedPos");
    void* result2 = FUN_1419fdf90(apArg1, 3);
    void* result3 = FUN_141a00f60(apArg1, 2);
    void* result4 = FUN_1419fdf90(apArg1, 1);
    FUN_1416542e0(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcc80

// @f4 0x1419fcd00
namespace f4m_1419fcd00 {
void FUN_141654370(void*, void*, void*);
void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void* FUN_141a00f60(void*, int);

int FUN_1419fcd00(void* apArg1)
{
    FUN_1419fafb0(apArg1, 3, "hkVector4:setTransformedInversePos");
    void* result2 = FUN_1419fdf90(apArg1, 3);
    void* result3 = FUN_141a00f60(apArg1, 2);
    void* result4 = FUN_1419fdf90(apArg1, 1);
    FUN_141654370(result4, result3, result2);
    return 0;
}
}   // namespace f4m_1419fcd00

// @f4 0x1419fcd80
namespace f4m_1419fcd80 {
struct Object
{
    __m128 m0;
};

extern char DAT_142df1a38[];

void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbea0(void*, float);

static inline void Help_1(__m128& y, __m128 v)
{
    y = _mm_add_ps(y, (_mm_shuffle_ps(v, v, 0xaa)));
    y = y;
}

static __forceinline void Help_2(__m128& v, void*& L)
{
    {
      __m128 y = _mm_shuffle_ps(v, v, 0x55);
      y = _mm_add_ps(y, (_mm_shuffle_ps(v, v, 0x00)));
      Help_1(y, v);
      FUN_1419fbea0(L, _mm_cvtss_f32(y));
    }
}

int FUN_1419fcd80(void* __restrict L)
{
    FUN_1419fafb0(L, 2, DAT_142df1a38);
    Object* a = (Object*)FUN_1419fdf90(L, 2);
    Help_2((_mm_mul_ps((&a->m0)[0], ((Object*)FUN_1419fdf90(L, 1))->m0)), L);
    return 1;
}
}   // namespace f4m_1419fcd80

// @f4 0x1419fce00
namespace f4m_1419fce00 {
struct Vector4_1419fce00 {
    float x;
    float y;
    float z;
    float w;
};

struct Context_1419fce00 {
    uint8_t unk00[0x100];
};

extern const char DAT_142df1a48[];
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);

int FUN_1419fce00(Context_1419fce00* context)
{
    FUN_1419fafb0(context, 3, DAT_142df1a48);
    Vector4_1419fce00* first = reinterpret_cast<Vector4_1419fce00*>(FUN_1419fdf90(context, 3));
    Vector4_1419fce00* second = reinterpret_cast<Vector4_1419fce00*>(FUN_1419fdf90(context, 2));
    Vector4_1419fce00* result = reinterpret_cast<Vector4_1419fce00*>(FUN_1419fdf90(context, 1));

    __m128 product = _mm_mul_ps(_mm_load_ps((const float*)second),
                                _mm_load_ps((const float*)first));
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product, product, 0x55),
                                       _mm_shuffle_ps(product, product, 0x00)),
                            _mm_shuffle_ps(product, product, 0xaa));
    _mm_store_ps((float*)result, sum);
    return 0;
}
}   // namespace f4m_1419fce00

// @f4 0x1419fce90
namespace f4m_1419fce90 {
struct Vec4_1419fce90
{
    float x;
    float y;
    float z;
    float w;
};
void* FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbea0(void* context, float value);

int FUN_1419fce90(void* context)
{
    FUN_1419fafb0(context, 2, "hkVector4:dot3fpu");

    Vec4_1419fce90* a = reinterpret_cast<Vec4_1419fce90*>(FUN_1419fdf90(context, 2));
    Vec4_1419fce90* b = reinterpret_cast<Vec4_1419fce90*>(FUN_1419fdf90(context, 1));

    float dot = a->x * b->x + a->y * b->y + a->z * b->z;

    FUN_1419fbea0(context, dot);
    return 1;
}
}   // namespace f4m_1419fce90

// @f4 0x1419fcf10
namespace f4m_1419fcf10 {
struct Object
{
    __m128 m0;
};

void FUN_1419fafb0(void*, int, const char*);
void* FUN_1419fdf90(void*, int);
void FUN_1419fbea0(void*, float);

int FUN_1419fcf10(void* L)
{
    FUN_1419fafb0(L, 2, "hkVector4:dot4");
    __m128 value4 = _mm_mul_ps(((Object*)(FUN_1419fdf90(L, 2)))->m0, ((Object*)(FUN_1419fdf90(L, 1)))->m0);
    __m128 value5 = _mm_shuffle_ps(value4, value4, 0x4e);
    __m128 value6 = _mm_add_ps(value5, value4);
    __m128 value7 = _mm_shuffle_ps(value6, value6, 0xb1);
    {
      __m128 value8 = _mm_add_ps(value6, value7);
      FUN_1419fbea0(L, _mm_cvtss_f32(value8));
    }
    return 1;
}
}   // namespace f4m_1419fcf10

// @f4 0x1419fcf90
namespace f4m_1419fcf90 {
namespace hkbInternal { struct lua_State; }

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void setDot4(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 m = _mm_mul_ps(a.m_quad, b.m_quad);
        __m128 s = _mm_add_ps(_mm_shuffle_ps(m, m, 0x4e), m);
        m_quad = _mm_add_ps(_mm_shuffle_ps(s, s, 0xb1), s);
    }
};

class hkbLuaBase
{
public:
    static int hkVector4_setDot4(hkbInternal::lua_State* L);
private:
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static hkVector4f& hkVector4_check(hkbInternal::lua_State* L, int index);
};

// src: PC_PDB_2019 0x1419fcf90
int hkbLuaBase::hkVector4_setDot4(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 3, "hkVector4:setDot4");
    hkVector4_check(L, 1).setDot4(hkVector4_check(L, 2), hkVector4_check(L, 3));
    return 0;
}
}   // namespace f4m_1419fcf90
