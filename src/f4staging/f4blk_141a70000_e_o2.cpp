// src/f4staging/f4blk_141a70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7e0a0
namespace f4m_141a7e0a0 {
void FUN_1419ed790(void*, void*, void*);

void* FUN_141a7e0a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1419ed790(apArg2, apArg3, apArg1);
    return apArg2;
}
}   // namespace f4m_141a7e0a0

// @f4 0x141a7e160
namespace f4m_141a7e160 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    void add(const hkVector4d& a)
    {
        m_quad.xy = _mm_add_pd(m_quad.xy, a.m_quad.xy);
        m_quad.zw = _mm_add_pd(m_quad.zw, a.m_quad.zw);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    void add(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e160
void hkMatrix4d::add(const hkMatrix4d& a)
{
    m_col0.add(a.m_col0);
    m_col1.add(a.m_col1);
    m_col2.add(a.m_col2);
    m_col3.add(a.m_col3);
}
}   // namespace f4m_141a7e160

// @f4 0x141a7e1e0
namespace f4m_141a7e1e0 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    void sub(const hkVector4d& a)
    {
        m_quad.xy = _mm_sub_pd(m_quad.xy, a.m_quad.xy);
        m_quad.zw = _mm_sub_pd(m_quad.zw, a.m_quad.zw);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    void sub(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e1e0
void hkMatrix4d::sub(const hkMatrix4d& a)
{
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
}   // namespace f4m_141a7e1e0

// @f4 0x141a7e260
namespace f4m_141a7e260 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    // True when no component is NaN.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkBool32 isOk4() const
    {
        return (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) == 3);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    bool isOk() const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// True when no element of the four columns is NaN.
// src: PC_PDB_2019 0x141a7e260
bool hkMatrix4d::isOk() const
{
    const bool col0Ok = m_col0.isOk4() != 0;
    const bool col1Ok = m_col1.isOk4() != 0;
    const bool col2Ok = m_col2.isOk4() != 0;
    const bool col3Ok = m_col3.isOk4() != 0;
    return col0Ok && col1Ok && col2Ok && col3Ok;
}
}   // namespace f4m_141a7e260

// @f4 0x141a7e900
namespace f4m_141a7e900 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkQuaterniond;

class hkRotationd
{
public:
    void set(const hkQuaterniond& quaternion);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void set(const hkQuaterniond& q, const hkVector4d& t);

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

// src: PC_PDB_2019 0x141a7e900
void hkTransformd::set(const hkQuaterniond& q, const hkVector4d& t)
{
    m_rotation.set(q);
    m_translation = t;
}
}   // namespace f4m_141a7e900

// @f4 0x141a7e980
namespace f4m_141a7e980 {
void FUN_1419ed790(void*);

void* FUN_141a7e980(void* apArg1)
{
    FUN_1419ed790(apArg1);
    return apArg1;
}
}   // namespace f4m_141a7e980

// @f4 0x141a7ea00
namespace f4m_141a7ea00 {
unsigned int* FUN_141a7ea00(unsigned int* destination, unsigned int value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141a7ea00

// @f4 0x141a7ea10
namespace f4m_141a7ea10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e00988[];

void* FUN_141a7ea10(Object* apArg1)
{
    apArg1->m0 = DAT_142e00988;
    return DAT_142e00988;
}
}   // namespace f4m_141a7ea10

// @f4 0x141a7ea30
namespace f4m_141a7ea30 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a7ea30(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7ea30

// @f4 0x141a7ea40
namespace f4m_141a7ea40 {
// src: PC_PDB_2019 0x141a7ea40  virtual int hkMemorySystem::getHeapSoftLimit() const
int FUN_141a7ea40()
{
    return -1;
}
}   // namespace f4m_141a7ea40

// @f4 0x141a7ea50
namespace f4m_141a7ea50 {
bool FUN_141a7ea50()
{
    return true;
}
}   // namespace f4m_141a7ea50

// @f4 0x141a7ea60
namespace f4m_141a7ea60 {
struct Obj_141a7ea60
{
    bool FUN_141a7ea60();
};

bool Obj_141a7ea60::FUN_141a7ea60()
{
    return true;
}
}   // namespace f4m_141a7ea60

// @f4 0x141a7ea70
namespace f4m_141a7ea70 {
// hkMemorySystem is the owning class (virtual function slot 12). Only the
// vtable pointer is needed here, so no fields are declared.
class hkMemorySystem {
public:
    virtual void garbageCollectShared();
};

// src: PC_PDB_2019 0x141a7ea70
void hkMemorySystem::garbageCollectShared()
{
}
}   // namespace f4m_141a7ea70

// @f4 0x141a7ea80
namespace f4m_141a7ea80 {
struct Obj_141a7ea80
{
    void FUN_141a7ea80();
};

void Obj_141a7ea80::FUN_141a7ea80()
{
}
}   // namespace f4m_141a7ea80

// @f4 0x141a7ea90
namespace f4m_141a7ea90 {
// addr: 0x141a7ea90
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct DispatchObject_141a7ea90
{
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0a() = 0;
    virtual void vf0b() = 0;
    virtual void first(void* value) = 0;
    virtual void second() = 0;
};

void FUN_141a7ea90(DispatchObject_141a7ea90* self)
{
    void* value = TlsGetValue(DAT_145b02960);
    self->first(value);
    self->second();
}
}   // namespace f4m_141a7ea90

// @f4 0x141a7ead0
namespace f4m_141a7ead0 {
extern void* DAT_145b0b280;

void FUN_141a7ead0(void* apArg1)
{
    DAT_145b0b280 = apArg1;
}
}   // namespace f4m_141a7ead0

// @f4 0x141a7eae0
namespace f4m_141a7eae0 {
extern void* DAT_145b0b280;

void* FUN_141a7eae0()
{
    return DAT_145b0b280;
}
}   // namespace f4m_141a7eae0

// @f4 0x141a7eaf0
namespace f4m_141a7eaf0 {
extern void* DAT_145b0b280;

void* FUN_141a7eaf0()
{
    return DAT_145b0b280;
}
}   // namespace f4m_141a7eaf0

// @f4 0x141a7eb00
namespace f4m_141a7eb00 {
struct Obj_141a7eb00
{
    void FUN_141a7eb00();
};

void Obj_141a7eb00::FUN_141a7eb00()
{
}
}   // namespace f4m_141a7eb00

// @f4 0x141a7eb10
namespace f4m_141a7eb10 {
void FUN_141a7ea10(void*);

void* FUN_141a7eb10(void* apArg1)
{
    FUN_141a7ea10(apArg1);
    return apArg1;
}
}   // namespace f4m_141a7eb10

// @f4 0x141a7eb30
namespace f4m_141a7eb30 {
void FUN_141a7eb30()
{
}
}   // namespace f4m_141a7eb30

// @f4 0x141a7eb40
namespace f4m_141a7eb40 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a7eb40(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb40

// @f4 0x141a7eb50
namespace f4m_141a7eb50 {
// hkMemorySystem virtual function 16.
int FUN_141a7eb50()
{
    return 0;
}
}   // namespace f4m_141a7eb50

// @f4 0x141a7eb60
namespace f4m_141a7eb60 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a7eb60(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141a7eb60

// @f4 0x141a7eb70
namespace f4m_141a7eb70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_141a7eb70()
{
    return 1;
}
}   // namespace f4m_141a7eb70

// @f4 0x141a7eb80
namespace f4m_141a7eb80 {
struct Obj_141a7eb80
{
    void FUN_141a7eb80();
};

void Obj_141a7eb80::FUN_141a7eb80()
{
}
}   // namespace f4m_141a7eb80

// @f4 0x141a7eb90
namespace f4m_141a7eb90 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141a7eb90(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141a7eb90

// @f4 0x141a7ebb0
namespace f4m_141a7ebb0 {
void FUN_1419f89b0(void*, const char*, void (*)());
void FUN_141a7ebd0();

void FUN_141a7ebb0(void* apArg1)
{
    FUN_1419f89b0(apArg1, "hkbGetRagdollBalanceErrorModelSpace", FUN_141a7ebd0);
}
}   // namespace f4m_141a7ebb0
