// src/f4staging/f4blk_140180000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <immintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14018a040
namespace f4m_14018a040 {
// DirectXMath: quaternion from the rotation part of a matrix (SSE path).

namespace DirectX
{
    struct XMMATRIX
    {
        __m128 r[4];
    };

    __m128 XMQuaternionRotationMatrix(const XMMATRIX& M);
}

extern const __m128 DAT_142c5af10;  // g_XMZero
extern const __m128 DAT_142c48f60;  // g_XMOne
extern const __m128 DAT_142c5af80;  // XMPMMP { +1, -1, -1, +1 }
extern const __m128 DAT_142c5af90;  // XMMPMP { -1, +1, -1, +1 }
extern const __m128 DAT_142c5afa0;  // XMMMPP { -1, -1, +1, +1 }

// src: PC_PDB_2019 0x14018a040
__m128 DirectX::XMQuaternionRotationMatrix(const XMMATRIX& M)
{
    __m128 r0 = M.r[0];  // (r00, r01, r02, 0)
    __m128 r1 = M.r[1];  // (r10, r11, r12, 0)
    __m128 r2 = M.r[2];  // (r20, r21, r22, 0)

    __m128 r00 = _mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r11 = _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 r22 = _mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2));

    // x^2 >= y^2 equivalent to r11 - r00 <= 0
    __m128 r11mr00 = _mm_sub_ps(r11, r00);
    __m128 x2gey2 = _mm_cmple_ps(r11mr00, DAT_142c5af10);

    // z^2 >= w^2 equivalent to r11 + r00 <= 0
    __m128 r11pr00 = _mm_add_ps(r11, r00);
    __m128 z2gew2 = _mm_cmple_ps(r11pr00, DAT_142c5af10);

    // x^2 + y^2 >= z^2 + w^2 equivalent to r22 <= 0
    __m128 x2py2gez2pw2 = _mm_cmple_ps(r22, DAT_142c5af10);

    // (+r00, -r00, -r00, +r00)
    __m128 t0 = _mm_mul_ps(DAT_142c5af80, r00);
    // (-r11, +r11, -r11, +r11)
    __m128 t1 = _mm_mul_ps(DAT_142c5af90, r11);
    // (-r22, -r22, +r22, +r22)
    __m128 t2 = _mm_mul_ps(DAT_142c5afa0, r22);

    // (4*x^2, 4*y^2, 4*z^2, 4*w^2)
    __m128 x2y2z2w2 = _mm_add_ps(t0, t1);
    x2y2z2w2 = _mm_add_ps(t2, x2y2z2w2);
    x2y2z2w2 = _mm_add_ps(x2y2z2w2, DAT_142c48f60);

    // (r01, r02, r12, r11)
    t0 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 2, 2, 1));
    // (r10, r10, r20, r21)
    t1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 0, 0));
    // (r10, r20, r21, r10)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*y, 4*x*z, 4*y*z, unused)
    __m128 xyxzyz = _mm_add_ps(t0, t1);

    // (r21, r20, r10, r10)
    t0 = _mm_shuffle_ps(r2, r1, _MM_SHUFFLE(0, 0, 0, 1));
    // (r12, r12, r02, r01)
    t1 = _mm_shuffle_ps(r1, r0, _MM_SHUFFLE(1, 2, 2, 2));
    // (r12, r02, r01, r12)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*w, 4*y*w, 4*z*w, unused)
    __m128 xwywzw = _mm_sub_ps(t0, t1);
    xwywzw = _mm_mul_ps(DAT_142c5af90, xwywzw);

    // (4*x^2, 4*y^2, 4*x*y, unused)
    t0 = _mm_shuffle_ps(x2y2z2w2, xyxzyz, _MM_SHUFFLE(0, 0, 1, 0));
    // (4*z^2, 4*w^2, 4*z*w, unused)
    t1 = _mm_shuffle_ps(x2y2z2w2, xwywzw, _MM_SHUFFLE(0, 2, 3, 2));
    // (4*x*z, 4*y*z, 4*x*w, 4*y*w)
    t2 = _mm_shuffle_ps(xyxzyz, xwywzw, _MM_SHUFFLE(1, 0, 2, 1));

    // (4*x*x, 4*x*y, 4*x*z, 4*x*w)
    __m128 tensor0 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(2, 0, 2, 0));
    // (4*y*x, 4*y*y, 4*y*z, 4*y*w)
    __m128 tensor1 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(3, 1, 1, 2));
    // (4*z*x, 4*z*y, 4*z*z, 4*z*w)
    __m128 tensor2 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(2, 0, 1, 0));
    // (4*w*x, 4*w*y, 4*w*z, 4*w*w)
    __m128 tensor3 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(1, 2, 3, 2));

    // Select the row of the tensor-product matrix that has the largest magnitude.
    t0 = _mm_and_ps(x2gey2, tensor0);
    t1 = _mm_andnot_ps(x2gey2, tensor1);
    t0 = _mm_or_ps(t0, t1);
    t1 = _mm_and_ps(z2gew2, tensor2);
    t2 = _mm_andnot_ps(z2gew2, tensor3);
    t1 = _mm_or_ps(t1, t2);
    t0 = _mm_and_ps(x2py2gez2pw2, t0);
    t1 = _mm_andnot_ps(x2py2gez2pw2, t1);
    t2 = _mm_or_ps(t0, t1);

    // Normalize the row (XMVector4Length). The row is a nonzero multiple of a unit quaternion.
    __m128 lengthSq = _mm_mul_ps(t2, t2);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(3, 2, 3, 2));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 0, 0, 0));
    temp = _mm_shuffle_ps(temp, lengthSq, _MM_SHUFFLE(3, 3, 0, 0));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 length = _mm_sqrt_ps(lengthSq);
    return _mm_div_ps(t2, length);
}
}   // namespace f4m_14018a040

// @f4 0x14018a2e0
namespace f4m_14018a2e0 {
struct __declspec(align(16)) Value
{
    uint32_t elements[12];
};

void FUN_14018a2e0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_14018a2e0

// @f4 0x14018a350
namespace f4m_14018a350 {
// Returns the dot product of two four-component float vectors.  src: reasoned name
float Dot(const __m128& a, const __m128& b)
{
    __m128 products = _mm_mul_ps(a, b);
    __m128 partial = _mm_shuffle_ps(b, products, _MM_SHUFFLE(1, 0, 0, 0));
    partial = _mm_add_ps(partial, products);
    __m128 total = _mm_shuffle_ps(products, partial, _MM_SHUFFLE(0, 3, 0, 0));
    total = _mm_add_ps(total, partial);
    return _mm_cvtss_f32(_mm_shuffle_ps(total, total, 0xAA));
}
}   // namespace f4m_14018a350

// @f4 0x14018a370
namespace f4m_14018a370 {
__m128 FUN_14018a370(__m128* object)
{
    __m128 value = _mm_load_ps((float*)object);
    value = _mm_mul_ps(value, value);
    __m128 swapped = _mm_shuffle_ps(value, value, 0xee);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0x40);
    swapped = _mm_shuffle_ps(swapped, value, 0xf0);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0xaa);
    return _mm_sqrt_ps(value);
}
}   // namespace f4m_14018a370

// @f4 0x14018a3a0
namespace f4m_14018a3a0 {
void FUN_14018a3a0(float* a1, const __m128* a2)
{
    __m128 v = *a2;
    *a1 = v.m128_f32[0];
}
}   // namespace f4m_14018a3a0

// @f4 0x14018a3b0
namespace f4m_14018a3b0 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float FUN_14018a3b0(C* self)
{
    return self->unk04;
}
}   // namespace f4m_14018a3b0

// @f4 0x14018a3c0
namespace f4m_14018a3c0 {
// Returns the float stored at offset 0x08 of the object.
float FUN_14018a3c0(float* self)
{
    return self[2];
}
}   // namespace f4m_14018a3c0

// @f4 0x14018a3d0
namespace f4m_14018a3d0 {
// Reasoned: a * b + c on four floats.
__m128 FUN_14018a3d0(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_add_ps(_mm_mul_ps(a, b), c);
}
}   // namespace f4m_14018a3d0

// @f4 0x14018a3e0
namespace f4m_14018a3e0 {
__m128 FUN_14018a3e0(const __m128* value) {
    return _mm_sub_ps(_mm_setzero_ps(), *value);
}
}   // namespace f4m_14018a3e0

// @f4 0x14018a3f0
namespace f4m_14018a3f0 {
// Reasoned: c - a * b on four floats.
__m128 FUN_14018a3f0(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_sub_ps(c, _mm_mul_ps(a, b));
}
}   // namespace f4m_14018a3f0

// @f4 0x14018a400
namespace f4m_14018a400 {
// Bitwise-ors two 128-bit values and returns the result.
// src: reasoned name

__m128i VectorOr_14018a400(const __m128i* left, const __m128i* right)
{
    return _mm_or_si128(_mm_load_si128(left), _mm_load_si128(right));
}
}   // namespace f4m_14018a400

// @f4 0x14018a410
namespace f4m_14018a410 {
// Lane select: the second value's bits where the mask is set, the first value's elsewhere.
__m128 FUN_14018a410(const __m128& a_first, const __m128& a_second, const __m128& a_mask)
{
	return _mm_or_ps(_mm_andnot_ps(a_mask, a_first), _mm_and_ps(a_second, a_mask));
}
}   // namespace f4m_14018a410

// @f4 0x14018a430
namespace f4m_14018a430 {
__m128 FUN_14018a430(const __m128* value)
{
    __m128 components = *value;
    return _mm_shuffle_ps(components, components, _MM_SHUFFLE(3, 3, 3, 3));
}
}   // namespace f4m_14018a430

// @f4 0x14018a440
namespace f4m_14018a440 {
// Returns the object itself.
void* FUN_14018a440(void* self) { return self; }
}   // namespace f4m_14018a440

// @f4 0x14018a450
namespace f4m_14018a450 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a450 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_14018a450(Owner_14018a450* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a450

// @f4 0x14018a470
namespace f4m_14018a470 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a470 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_14018a470(Owner_14018a470* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a470

// @f4 0x14018a490
namespace f4m_14018a490 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_14018a490(Owner_14018a490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a490

// @f4 0x14018a4b0
namespace f4m_14018a4b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14018a4b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_14018a4b0(Owner_14018a4b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14018a4b0

// @f4 0x14018a4d0
namespace f4m_14018a4d0 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* FUN_14018a4d0(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_14018a4d0

// @f4 0x14018a500
namespace f4m_14018a500 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14018a500(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a500

// @f4 0x14018a530
namespace f4m_14018a530 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14018a530(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a530

// @f4 0x14018a560
namespace f4m_14018a560 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14018a560(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14018a560

// @f4 0x14018a590
namespace f4m_14018a590 {
// FUN_14018a590: returns the 32-bit handle at +0x40 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14018a590 {
    Handle_14018a590(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14018a590 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t handle;  // 40

    Handle_14018a590 FUN_14018a590();
};

Handle_14018a590 Object_14018a590::FUN_14018a590()
{
    return Handle_14018a590(handle);
}
}   // namespace f4m_14018a590

// @f4 0x14018a5a0
namespace f4m_14018a5a0 {
// Returns the object itself.
void* FUN_14018a5a0(void* self) { return self; }
}   // namespace f4m_14018a5a0

// @f4 0x14018a5b0
namespace f4m_14018a5b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14018a5b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14018a5b0(Owner_14018a5b0* p) { return p->value; }
}   // namespace f4m_14018a5b0

// @f4 0x14018a5c0
namespace f4m_14018a5c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14018a5c0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14018a5c0

// @f4 0x14018a5d0
namespace f4m_14018a5d0 {
extern void* DAT_1458d4660;
void FUN_140181b10(void*, int, int);

void FUN_14018a5d0()
{
    FUN_140181b10(DAT_1458d4660, 0, 0);
}
}   // namespace f4m_14018a5d0

// @f4 0x14018a5f0
namespace f4m_14018a5f0 {
// Does nothing (an empty override or callback).
void FUN_14018a5f0()
{
}
}   // namespace f4m_14018a5f0

// @f4 0x14018a8e0
namespace f4m_14018a8e0 {
struct Obj
{
    void** m_pVt;
};

typedef void* (*VFunc)(Obj* self);

extern "C" void FUN_141b98a10(void* a1, void* a2, bool a3);

void FUN_14018a8e0(void* a1, Obj* a2, bool a3)
{
    FUN_141b98a10(a1, ((VFunc)a2->m_pVt[0x2c])(a2), a3);
}
}   // namespace f4m_14018a8e0

// @f4 0x14018a920
namespace f4m_14018a920 {
void FUN_14018af70(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct ObjectBlock
{
    uint8_t unknown000[0x140];
    uint64_t field140;
    uint8_t unknown148[0x10];
    uint64_t field158;
    uint8_t unknown160[0x10];
    uint8_t field170;
};

void FUN_14018a920(ObjectBlock* object, uint64_t value)
{
    uint64_t output = value;
    FUN_14018af70(&object->field140, &object->field158, &output, object->field170);
}
}   // namespace f4m_14018a920

// @f4 0x14018a960
namespace f4m_14018a960 {
void FUN_14018ae10(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct ObjectBlock
{
    uint8_t unknown000[0x140];
    uint64_t field140;
    uint8_t unknown148[0x10];
    uint64_t field158;
    uint8_t unknown160[0x10];
    uint8_t field170;
};

void FUN_14018a960(ObjectBlock* object, uint64_t value)
{
    uint64_t output = value;
    FUN_14018ae10(&object->field140, &object->field158, &output, object->field170);
}
}   // namespace f4m_14018a960

// @f4 0x14018a9a0
namespace f4m_14018a9a0 {
struct Object;
struct BGSDecalNode;
struct BSTempEffect;
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8;
    uint8_t padc[0xfc];
    __int64 m108;
};

struct BGSDecalNode
{
    uint8_t pad0[0x140];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
    uint8_t pad159[0x17];
    unsigned char m170;
};

struct BSTempEffect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void* vf44();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

void FUN_14018ae10(void*, void*, void*, int);
void FUN_141b98ba0(void*, void*, void*);
Object* FUN_1427d2570(void*, void*);

void FUN_14018a9a0(BGSDecalNode* apThis, BSTempEffect* apDecal)
{
    Object4* spobject;
    void* tmp2;
    spobject = 0;
    Object* result = FUN_1427d2570(apThis, apDecal);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m8);
        result->m108 &= -0x40000001;
    }
    int value2 = apThis->m170;
    tmp2 = apDecal;
    FUN_14018ae10(&apThis->m140, &apThis->m158, &tmp2, value2);
    void* result3 = apDecal->vf44();
    FUN_141b98ba0(apThis, result3, &spobject);
    if (result != 0)
    {
        long count0 = _InterlockedDecrement((long*)&result->m8);
        if (count0 == 0)
        {
            result->vf1();
        }
    }
    Object4* value5 = spobject;
    if (value5 != 0)
    {
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
}
}   // namespace f4m_14018a9a0

// @f4 0x14018aa50
namespace f4m_14018aa50 {
class Arg1;
struct Object;
class Result0;
struct Local8;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual unsigned __int64 V44();
};

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
	unsigned char u170;
};

class Result0
{

public:
	virtual void V0();
	virtual unsigned __int64 V1();
	volatile long u8;
	char pad0c[0xfc];
	unsigned __int64 u108;
};

struct Local8
{
	Arg1* p0;
};

Result0* FUN_1427d2570();
void FUN_14018ae10(void*, void*, void*, unsigned int);
unsigned __int64 FUN_141b98ba0(Object*, unsigned __int64, unsigned __int64);

void FUN_14018aa50(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Result0* r0 = FUN_1427d2570();
	if (r0)
	{
	_InterlockedIncrement(&r0->u8);
	r0->u108 = r0->u108 & 0xffffffffbfffffff;
	}
	unsigned char v0 = apThis->u170;
	kLocal8.p0 = apArg1;
	FUN_14018ae10(&apThis->k140, &apThis->k158, &kLocal8, v0);
	unsigned __int64 r2 = apArg1->V44();
	unsigned __int64 r3 = FUN_141b98ba0(apThis, r2, auiArg2);
	unsigned __int64 v2;
	v2 = r3;
	if (r0)
	{
	unsigned __int64 v1;
	v1 = r3;
	if (!_InterlockedDecrement(&r0->u8))
	{
	unsigned __int64 r4 = r0->V1();
	v1 = r4;
	}
	v2 = v1;
	}
}
}   // namespace f4m_14018aa50

// @f4 0x14018ab00
namespace f4m_14018ab00 {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14018ab00 (declaration types; members are read and written at byte offsets)

void FUN_141ba4740(uint8_t*, uint8_t*);

void FUN_14018ab00(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint32_t v1;
    uint32_t v2;
    uint64_t v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t v6;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    if ((*(uint32_t*)(self + 0xbc) != 0)) {
        v0 = (((*(uint32_t*)(self + 0x150) == 0)) ? (0) : ((*(uint64_t*)(self + 0x140) + ((uint64_t)(*(uint32_t*)(self + 0x150) + 0xffffffffu) * (uint64_t)8))));
        v1 = (((*(uint32_t*)(self + 0x150) == 0)) ? (0) : (*(uint32_t*)(self + 0x150)));
        if ((v1 != 0)) {
            v2 = v1;
            v3 = (*(uint64_t*)(self + 0x140) - (uint64_t)8);
        } else {
            v2 = 0;
            v3 = 0;
        }
        if ((v0 != v3)) {
            v4 = v0;
            v5 = a1;
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v4);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
                r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x160))(t0);
                if ((r2 != (uint64_t)0)) {
                    FUN_141ba4740((uint8_t*)r2, a1);
                }
                v4 = (v4 - (uint64_t)8);
            } while ((v4 != v3));
            v6 = v4;
        } else {
            v6 = v0;
        }
    }
}
}   // namespace f4m_14018ab00

// @f4 0x14018aba0
namespace f4m_14018aba0 {
// Does nothing (an empty override or callback).
void FUN_14018aba0()
{
}
}   // namespace f4m_14018aba0

// @f4 0x14018abb0
namespace f4m_14018abb0 {
// A reference-counted engine object (refCount at +8); the third virtual returns its type descriptor.
class RefObject {
public:
    virtual ~RefObject();
    virtual void DeleteThis();
    virtual void* GetRTTI();

    long refCount;
};

// A heap array of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// A heap array of 32-bit values.
struct ValueArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct CounterBlock {
    char pad0[0x10];
    uint32_t count;
};

// The owner of the two parallel arrays.
struct ObjectList {
    char pad0[0x140];
    PointerArray objects;
    ValueArray stamps;
    bool countType;
};

extern char DAT_145a05ea8;
extern CounterBlock* DAT_1458d4660;
extern uint32_t DAT_1436d8628;
extern uint32_t DAT_146721bb0;
void FUN_140181f60();

void FUN_14018abb0(ObjectList* list, RefObject* object)
{
    if (list->countType && object && object->GetRTTI() == &DAT_145a05ea8) {
        if (DAT_1458d4660->count >= DAT_1436d8628) {
            FUN_140181f60();
        }
        ++DAT_1458d4660->count;
    }

    PointerArray* objects = &list->objects;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> objectFunctor(objects);
    uint32_t index = objects->AddUninitialized(objectFunctor, objects->capacity, 8);
    if (index != (uint32_t)-1) {
        RefObject** slot = (RefObject**)objects->data + index;
        if (slot) {
            *slot = object;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
        }
    }

    uint32_t stamp = DAT_146721bb0;
    ValueArray* stamps = &list->stamps;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> stampFunctor(stamps);
    uint32_t stampIndex = stamps->AddUninitialized(stampFunctor, stamps->capacity, 4);
    uint32_t* stampSlot = (uint32_t*)stamps->data + stampIndex;
    if (stampSlot) {
        *stampSlot = stamp;
    }
}
}   // namespace f4m_14018abb0

// @f4 0x14018acc0
namespace f4m_14018acc0 {
struct NiRTTI
{
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern const NiRTTI DAT_145a05ea8;

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t padding08[0xCA - 0x08];
    bool bInterfaceEffect;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class NiNode
{
public:
    uint8_t padding00[0x140];
};

class BGSDecalNode : public NiNode
{
public:
    // src: PC_PDB_2019 0x14018acc0
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame);

    BSTArray<BSTempEffect*, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

unsigned int BGSDecalNode::GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame)
{
    unsigned int uiOldestIndex = 0;
    arCreationFrame = 0xFFFFFFFF;
    if (bSkinnedNode)
    {
        for (unsigned int i = 0; i < DecalA.size; ++i)
        {
            BSTempEffect* pDecal = DecalA[i];
            if (pDecal && pDecal->GetRTTI() == &DAT_145a05ea8 && !pDecal->bInterfaceEffect)
            {
                if (DecalCreationFrameA[i] < arCreationFrame)
                {
                    arCreationFrame = DecalCreationFrameA[i];
                    uiOldestIndex = i;
                }
            }
        }
    }
    return uiOldestIndex;
}
}   // namespace f4m_14018acc0

// @f4 0x14018ada0
namespace f4m_14018ada0 {
extern "C" void* DAT_145a05ea8;
extern "C" void FUN_140731fa0(void* self);

struct Cls_14018ada0 {
    uint8_t unk00[0x140];
    void** array140;
    uint8_t unk148[8];
    uint32_t count150;
    uint8_t unk154[0x1c];
    uint8_t flag170;
};

extern "C" void FUN_14018ada0(Cls_14018ada0* self, uint32_t index)
{
    if (self->flag170 == 0) {
        return;
    }
    if (self->count150 <= index) {
        return;
    }
    void** slot = &self->array140[index];
    void* obj = *slot;
    if (obj == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[2])(obj);
    if (result != &DAT_145a05ea8) {
        return;
    }
    FUN_140731fa0(*slot);
}
}   // namespace f4m_14018ada0

// @f4 0x14018ae10
namespace f4m_14018ae10 {
class NiRTTI;

// Reference count at +0x08; slot 1 of the vtable frees the object, slot 2 returns its run-time type.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTempEffect : public NiObject {};

extern const NiRTTI DAT_145a05ea8;   // BSTempEffectGeometryDecal::ms_RTTI

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t uiDecalsThisFrame;
    uint32_t uiSkinnedDecalsThisFrame;
    uint32_t uiDecalCount;
    uint32_t uiSkinnedDecalCount;
};

extern BGSDecalManager* DAT_1458d4660;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &DAT_145a05ea8;
}

namespace BSContainer
{
    enum ForEachResult { Stop, Continue };
}

namespace
{
    struct RemoveDecalFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (arEffect == pDecal)
            {
                eResult = BSContainer::Stop;
                abRemove = true;
            }
            else
                abRemove = false;
            return eResult;
        }

        BSTempEffect* pDecal;
    };
}

// src: PC_PDB_2019 0x14018ae10
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0 && eResult == BSContainer::Continue; --i)
    {
        bool bRemove = false;
        eResult = arFunctor(arDecalList[i], bRemove);
        if (bRemove)
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --DAT_1458d4660->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i, 1);
            arDecalCreationFrameList.RemoveFast(i, 1);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace f4m_14018ae10

// @f4 0x14018af70
namespace f4m_14018af70 {
// The class names and the RTTI test are from the symbols; the field at +0x48 and the manager's counter at +0x10
// are reasoned names (guesses).
class NiRTTI;

// Reference count at +0x08; slot 1 of the vtable frees the object, slot 2 returns its run-time type.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&refCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long refCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectCELL;

class BSTempEffect : public NiObject
{
    // Field names below are guesses (not used here).
public:
    float fLifetime;          // +0x10
    TESObjectCELL* pCell;     // +0x18
    float fAge;               // +0x20
    bool bInitialized;        // +0x24
    uint32_t uiEffectID;      // +0x28
};

class NiAVObject;
class NiNode;

class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    void DetachFromWorld();

    void* unk30;                // +0x30 unused placeholder
    void* unk38;                // +0x38 unused placeholder
    NiAVObject* pGeometry;      // +0x40 (guess: detached from pNode by DetachFromWorld)
    void* pTarget;              // +0x48 (guess: the object the decal was made for)
    void* unk50;                // +0x50 unused placeholder
    void* unk58;                // +0x58 unused placeholder
    NiNode* pNode;              // +0x60 (guess)
};

extern const NiRTTI DAT_145a05ea8;   // BSTempEffectGeometryDecal::ms_RTTI

// Only the count of skinned decals (+0x10) is changed here.
class BGSDecalManager
{
public:
    void* unk00;   // unused placeholder
    void* unk08;   // unused placeholder
    uint32_t uiSkinnedDecalCount;   // +0x10 (guess)
};

extern BGSDecalManager* DAT_1458d4660;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum = 1)
    {
        uint32_t uiCount = auiNum;
        uint32_t uiAfter = size - auiIndex - auiNum;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        for (uint32_t uiEntry = 0; uiEntry < auiNum; ++uiEntry)
            GetData()[auiIndex + uiEntry].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }
};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &DAT_145a05ea8;
}

namespace
{
    // Detaches every geometry decal, or only the ones made for the given target, and asks for its removal.
    struct RemoveTempDecalFunctor
    {
        bool operator()(NiPointer<BSTempEffect>& arspEffect) const
        {
            if (IsExactGeometryDecal(arspEffect))
            {
                BSTempEffectGeometryDecal* pDecal = static_cast<BSTempEffectGeometryDecal*>(static_cast<BSTempEffect*>(arspEffect));
                if (!pTarget || pTarget == pDecal->pTarget)
                {
                    pDecal->DetachFromWorld();
                    return true;
                }
            }
            return false;
        }

        void* pTarget;
    };
}

// src: PC_PDB_2019 0x14018af70
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0; --i)
    {
        if (arFunctor(arDecalList[i]))
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --DAT_1458d4660->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i);
            arDecalCreationFrameList.RemoveFast(i);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveTempDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveTempDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace f4m_14018af70
