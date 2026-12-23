// src/f4staging/f4blk_142360000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <immintrin.h>
#include <stdint.h>

// @f4 0x14236d0a0
namespace f4m_14236d0a0 {
bool FUN_14236d0a0(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}
}   // namespace f4m_14236d0a0

// @f4 0x14236d0b0
namespace f4m_14236d0b0 {
// Same code as 0x142377440 (matched). Original name unknown.

struct FloatKey_14236d0b0
{
	void* unk00;
	float m_key;

	bool FUN_14236d0b0(const FloatKey_14236d0b0& a_other) const;
};

bool FloatKey_14236d0b0::FUN_14236d0b0(const FloatKey_14236d0b0& a_other) const
{
	return a_other.m_key > m_key;
}
}   // namespace f4m_14236d0b0

// @f4 0x14236d110
namespace f4m_14236d110 {
extern "C" {
void FUN_142368740(void* vertices, unsigned __int64 first, unsigned __int64 last, void (*compare)());
void FUN_14236d0b0();
}

namespace Scaleform {

template<class T, int StaticSize, int SID>
struct ArrayStaticBuffPOD
{
    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 Reserved;
    T Static[StaticSize];
    T* Data;

    const T& operator[](unsigned __int64 i) const { return Data[i]; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    const T& At(unsigned __int64 i) const { return Data[i]; }
    T& At(unsigned __int64 i) { return Data[i]; }
    T ValueAt(unsigned __int64 i) const { return Data[i]; }
    unsigned __int64 GetSize() const { return Size; }
    void CutAt(unsigned __int64 size) { if (size < Size) Size = size; }
    void PushBack(const T& val);
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
    const ArrayStaticBuffPOD<T, StaticSize, SID>& operator=(const ArrayStaticBuffPOD<T, StaticSize, SID>&);
};

namespace Render {

struct Image9GridVertex
{
    float x;
    float y;
    float u;
    float v;
};

namespace Math2D {

inline float SlopeRatio(float x1, float y1, float x2, float y2)
{
    float bx = x2 - x1;
    float by = y2 - y1;
    float den = ((float)(bx*bx + by*by) * 2);
    if (den == 0)
    {
        return 0;
    }
    float a = (bx*bx) / den;
    if (bx < 0) a = -a;
    if (by > 0) a = 1-a;
    return a - 0.5f;
}

}

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 72, 2> TmpVertices;

    Image9GridVertex Vertices[24];
    unsigned VerCount;
    ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
};

// Scale9GridTess::tessellateArea  // src: PC_PDB_2019 0x14236d110
void FUN_14236d110(Scale9GridTess *self, Scale9GridTess::TmpVertices& ver, unsigned i1, unsigned i2)
{
    if (i1+3 <= i2)
    {
        unsigned i;
        float cx = 0;
        float cy = 0;

        // Compute the center.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            cx += self->Vertices[v.VerIdx].x;
            cy += self->Vertices[v.VerIdx].y;
        }
        cx /= (i2-i1);
        cy /= (i2-i1);

        // Compute the slope ratios.
        for (i = i1; i < i2; ++i)
        {
            Scale9GridTess::TmpVertexType& v = ver[i];
            v.Slope = Math2D::SlopeRatio(cx, cy, self->Vertices[v.VerIdx].x, self->Vertices[v.VerIdx].y);
        }

        // Sort the vertices in the counter-clockwise direction.
        FUN_142368740(&ver, i1, i2, &FUN_14236d0b0);

        // Add indices so they form a triangle fan.
        for(i = i1+2; i < i2; ++i)
        {
            unsigned short index = (unsigned short)ver[i1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i-1].VerIdx;
            self->Indices.PushBack(index);
            index = (unsigned short)ver[i].VerIdx;
            self->Indices.PushBack(index);
        }
    }
}

}}
}   // namespace f4m_14236d110

// @f4 0x14236d610
namespace f4m_14236d610 {
// Which of the nine resizing matrices belongs to each clip code.
extern const unsigned char DAT_142f00438[16];

namespace Scaleform {
namespace Render {

template <typename T>
class Matrix2x4 {
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

template <typename T>
struct Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

// The data of a nine-slice scaled shape.
struct Scale9GridInfo {
    char unk00[0x70];
    Rect<float> ResizingRect;
    Matrix2F ShapeMatrix;
    Matrix2F ResizingMatrices[9];
};

struct Image9GridVertex {
    float x;
    float y;
};

class Scale9GridTess {
private:
    void transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const;
};

// src: PC_PDB_2019 0x14236d610
void Scale9GridTess::transformVertex(const Scale9GridInfo& s9g, Image9GridVertex& v) const
{
    unsigned code = ((v.y < s9g.ResizingRect.y1) << 3) | ((v.x < s9g.ResizingRect.x1) << 2) | ((v.y > s9g.ResizingRect.y2) << 1) |
                    (v.x > s9g.ResizingRect.x2);
    s9g.ResizingMatrices[DAT_142f00438[code]].Transform(&v.x, &v.y);
    s9g.ShapeMatrix.Transform(&v.x, &v.y);
}

}
}
}   // namespace f4m_14236d610

// @f4 0x14236d700
namespace f4m_14236d700 {
extern __declspec(align(16)) __m128 DAT_1438a0550;

__m128 FUN_14236d700()
{
	return DAT_1438a0550;
}
}   // namespace f4m_14236d700

// @f4 0x14236d710
namespace f4m_14236d710 {
extern const __m128 DAT_1438a0560;

// Returns the shared constant vector.
__m128 FUN_14236d710() {
    return DAT_1438a0560;
}
}   // namespace f4m_14236d710

// @f4 0x14236d720
namespace f4m_14236d720 {
// Constructs a record in the given memory (null stays null): clears its two pointers and count and sets its
// reference count to one.

struct CountedRecord
{
	CountedRecord() :
		first(0),
		second(0),
		count(0),
		refCount(1)
	{
	}

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	void* first;        // 10
	void* second;       // 18
	uint32_t count;     // 20
	uint32_t refCount;  // 24
};

CountedRecord* FUN_14236d720(void* a_memory)
{
	return new (a_memory) CountedRecord();
}
}   // namespace f4m_14236d720

// @f4 0x14236d740
namespace f4m_14236d740 {
struct Object {
    char unknown000[0x20];
    char unknown020[0x20];
    char unknown040[0x20];
    char unknown060[0x20];
    char unknown080[0x20];
};

void FUN_14236d740(Object* object)
{
    _mm_prefetch(object->unknown080, _MM_HINT_T1);
    _mm_prefetch(object->unknown060, _MM_HINT_T1);
    _mm_prefetch(object->unknown040, _MM_HINT_T1);
    _mm_prefetch(object->unknown020, _MM_HINT_T1);
    _mm_prefetch(object->unknown000, _MM_HINT_T1);
}
}   // namespace f4m_14236d740

// @f4 0x14236d760
namespace f4m_14236d760 {
// Prefetch the second cache line of an object, then its first, ahead of use.
void PrefetchObject(const char* data) // src: reasoned
{
    _mm_prefetch(data + 0x20, _MM_HINT_T1);
    _mm_prefetch(data, _MM_HINT_T1);
}
}   // namespace f4m_14236d760

// @f4 0x14236d770
namespace f4m_14236d770 {
// FUN_14236d770: 8 bytes.

__m128 FUN_14236d770(__m128* a, __m128* b)
{
    return _mm_shuffle_ps(*a, *b, 0xE1);
}
}   // namespace f4m_14236d770

// @f4 0x14236d780
namespace f4m_14236d780 {
// Builds (a.z, a.z, b.x, b.x) from two aligned four-float vectors.
__m128 FUN_14236d780(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x0A);
}
}   // namespace f4m_14236d780

// @f4 0x14236d790
namespace f4m_14236d790 {
// Builds (a.w, a.w, b.x, b.w) from two aligned four-float vectors.
__m128 FUN_14236d790(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), _MM_SHUFFLE(3, 0, 3, 3));
}
}   // namespace f4m_14236d790

// @f4 0x14236d7a0
namespace f4m_14236d7a0 {
// Builds a four-float vector from two inputs: x and z of the first,
// x and y of the second.
__m128 FUN_14236d7a0(const float* a, const float* b)
{
    return _mm_shuffle_ps(_mm_load_ps(a), _mm_load_ps(b), 0x48);
}
}   // namespace f4m_14236d7a0

// @f4 0x14236d7b0
namespace f4m_14236d7b0 {
struct Object_14236d7b0
{
    Object_14236d7b0* FUN_14236d7b0();

    Object_14236d7b0* next; // 0x00
    Object_14236d7b0* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object_14236d7b0* Object_14236d7b0::FUN_14236d7b0()
{
    next = this;
    prev = this;
    return this;
}
}   // namespace f4m_14236d7b0

// @f4 0x14236d7c0
namespace f4m_14236d7c0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14236d7c0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14236d7c0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14236d7c0

// @f4 0x14236d820
namespace f4m_14236d820 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142f00450[];
void FUN_14210ebf0(void*, void*, void*);

void* FUN_14236d820(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142f00450;
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2, apArg3);
    }
    (&apArg1->m18)[0] = apArg2;
    apArg1->m20 = apArg3;
    Object2* sub = (Object2*)&apArg1->m28;
    sub->m0 = &apArg1->m28;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace f4m_14236d820

// @f4 0x14236d880
namespace f4m_14236d880 {
uint64_t FUN_14236e190();
uint64_t FUN_14210ec90(uint64_t);

extern unsigned char DAT_142f00450[];
extern unsigned char DAT_142ec95f0[];

uint64_t FUN_14236d880(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f00450);
    FUN_14236e190();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ec95f0);
        return reinterpret_cast<uintptr_t>(DAT_142ec95f0);
    }
    FUN_14210ec90(value3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ec95f0);
    return reinterpret_cast<uintptr_t>(DAT_142ec95f0);
}
}   // namespace f4m_14236d880

// @f4 0x14236d900
namespace f4m_14236d900 {
struct Object;
class Type_146577eb0;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type_146577eb0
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
	virtual void V12(Object*);
};

extern char DAT_142f00450[];
extern char DAT_142ec95f0[];
extern Type_146577eb0* DAT_146577eb0;
void FUN_14236e190();
void FUN_14210ec90(unsigned __int64);

Object* FUN_14236d900(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f00450;
	FUN_14236e190();
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p0 = DAT_142ec95f0;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_14236d900

// @f4 0x14236d970
namespace f4m_14236d970 {
// src: PC_PDB_2019 0x14236d970
// Recovered from RetiredSDK/scaleform_sdk Src/Render/Render_MeshKey.cpp (SF_ENABLE_SIMD path).

extern "C" {
extern const __m128i DAT_146591a60;   // Constant<0,0,0,0>()   -> { 0, 0, 0, 0 }
extern const __m128  DAT_1438a0550;   // Constant<0x7fffffff x4> (Abs mask)
extern const __m128  DAT_1438a0560;   // Constant<0xffffffff,0,0,0>
extern const __m128  DAT_142f004c0;   // c0100 = { 0, 1.0f, 0, 0 }
}

namespace Scaleform {
namespace Render {

template <typename T> class Matrix2x4Data {
public:
    T M[2][4];
};

template <typename T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;
};

typedef Matrix2x4<float> Matrix2F;

// Scaleform::SIMD::SSE::InstructionSet helpers (Src/Kernel/SF_SIMD_SSE.h).
namespace IS {
typedef __m128 Vector4f;

inline Vector4f Shuffle0(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x00); }
inline Vector4f Shuffle55(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x55); }
inline Vector4f ShuffleA(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0a); }
inline Vector4f Shuffle04(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x04); }
inline Vector4f ShuffleCF(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xcf); }
inline Vector4f Shuffle48(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x48); }
inline Vector4f ShuffleE1(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0xe1); }
inline Vector4f Shuffle0E(Vector4f r0, Vector4f r1) { return _mm_shuffle_ps(r0, r1, 0x0e); }

inline Vector4f UnpackLo(Vector4f a, Vector4f b) { return _mm_unpacklo_ps(a, b); }
inline Vector4f Multiply(Vector4f a, Vector4f b) { return _mm_mul_ps(a, b); }
inline Vector4f Subtract(Vector4f a, Vector4f b) { return _mm_sub_ps(a, b); }
inline Vector4f Add(Vector4f a, Vector4f b) { return _mm_add_ps(a, b); }
inline Vector4f MultiplyAdd(Vector4f a, Vector4f b, Vector4f c) { return Add(Multiply(a, b), c); }
inline Vector4f And(Vector4f a, Vector4f b) { return _mm_and_ps(a, b); }
inline Vector4f ReciprocalSqrt(Vector4f a) { return _mm_rsqrt_ps(a); }
inline Vector4f Reciprocal(Vector4f a) { return _mm_rcp_ps(a); }
inline bool CompareEQ_Any(Vector4f a, Vector4f b)
{
    Vector4f result = _mm_cmpneq_ps(a, b);
    return (_mm_movemask_ps(result) & 0xF) != 0xF;
}
inline Vector4f CompareGE(Vector4f a, Vector4f b) { return _mm_cmpge_ps(a, b); }
inline Vector4f Zero() { return _mm_castsi128_ps(DAT_146591a60); }
inline Vector4f Select(Vector4f r0, Vector4f r1, Vector4f mask)
{
    return _mm_xor_ps(r0, _mm_and_ps(mask, _mm_xor_ps(r1, r0)));
}
} // namespace IS

class MeshKey {
public:
    static bool CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2);
    static bool CalcMatrixKey_NonOpt(const Matrix2F& m, float* key, Matrix2F* m2);
};

bool MeshKey::CalcMatrixKey(const Matrix2F& m, float* key, Matrix2F* m2)
{
    if (m2)
        return CalcMatrixKey_NonOpt(m, key, m2);

    IS::Vector4f vx = _mm_load_ps(m.M[0]);
    IS::Vector4f t0 = IS::Multiply(vx, vx);
    IS::Vector4f vy = _mm_load_ps(m.M[1]);
    IS::Vector4f x2x2y2y2 = IS::Shuffle0(vx, vy);
    IS::Vector4f x3x3y3y3 = IS::Shuffle55(vx, vy);
    IS::Vector4f y2y2x2x2 = IS::Shuffle0(vy, vx);

    IS::Vector4f dxdxdydy = IS::Subtract(x3x3y3y3, x2x2y2y2);
    IS::Vector4f pxpxpypy = IS::Multiply(x3x3y3y3, x2x2y2y2);
    IS::Vector4f d = IS::MultiplyAdd(vy, vy, t0);
    IS::Vector4f pypypxpx = IS::ShuffleA(pxpxpypy, pxpxpypy);

    IS::Vector4f dxy2_dxy2_dyx2_dyx2 = IS::Multiply(dxdxdydy, y2y2x2x2);
    IS::Vector4f rsqrt = IS::ReciprocalSqrt(d);
    IS::Vector4f dyx2_dyx2_dxy2_dxy2 = IS::ShuffleA(dxy2_dxy2_dyx2_dyx2, dxy2_dxy2_dyx2_dyx2);
    IS::Vector4f t1 = IS::And(IS::Subtract(dyx2_dyx2_dxy2_dxy2, dxy2_dxy2_dyx2_dyx2), DAT_1438a0550);
    IS::Vector4f t2 = IS::Add(pxpxpypy, pypypxpx);

    IS::Vector4f h_w_h_w = IS::Multiply(IS::UnpackLo(t1, t2), IS::Shuffle0(rsqrt, rsqrt));
    bool degenerate = IS::CompareEQ_Any(IS::Shuffle04(d, h_w_h_w), IS::Zero());
    IS::Vector4f w_w_h_w = IS::ShuffleCF(h_w_h_w, h_w_h_w);

    IS::Vector4f dhw_w_h_w = IS::Subtract(h_w_h_w, IS::And(w_w_h_w, DAT_1438a0560));
    IS::Vector4f dhw_h_d3_d2 = IS::Shuffle48(dhw_w_h_w, rsqrt);
    IS::Vector4f rsp_dhw_h_d3_d2 = IS::Reciprocal(dhw_h_d3_d2);

    IS::Vector4f key_2a_2b_1_0 = IS::MultiplyAdd(h_w_h_w, rsp_dhw_h_d3_d2, DAT_142f004c0);
    IS::Vector4f key_2b_2a_1_0 = IS::ShuffleE1(key_2a_2b_1_0, key_2a_2b_1_0);
    IS::Vector4f key_0 = IS::Select(key_2a_2b_1_0, key_2b_2a_1_0, IS::CompareGE(w_w_h_w, IS::Zero()));
    IS::Vector4f keydata = IS::Shuffle0E(rsp_dhw_h_d3_d2, key_0);

    _mm_store_ps(key, keydata);
    return !degenerate;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14236d970

// @f4 0x14236dd90
namespace f4m_14236dd90 {
extern "C" {
    void FUN_14210ec90(void* param);
}

void FUN_14236dd90(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        FUN_14210ec90(sub_ptr);
    }
    *param = nullptr;
}
}   // namespace f4m_14236dd90

// @f4 0x14236ddc0
namespace f4m_14236ddc0 {
// FUN_14236ddc0: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class Inner_14236ddc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_14236ddc0 {
    Inner_14236ddc0* object;  // 00

    void FUN_14236ddc0();
};

void Object_14236ddc0::FUN_14236ddc0()
{
    if (object) {
        object->Unk02();
    }
    object = 0;
}
}   // namespace f4m_14236ddc0

// @f4 0x14236ddf0
namespace f4m_14236ddf0 {
class DispatchInterface14236ddf0_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14236ddf0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14236ddf0_15*>(value1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    return;
}
}   // namespace f4m_14236ddf0

// @f4 0x14236de40
namespace f4m_14236de40 {
// memcpy_0  // src: PDB 1.10.155
extern "C" void* FUN_142936d44(void* dest, const void* src, __int64 count);

namespace Scaleform {
namespace Render {

struct MeshBase;
struct MeshKey;

// Scaleform::Ptr<T>  // src: PDB 1.10.155
template <class T>
struct Ptr {
    T* pObject;
};

// Scaleform::ListNode<T> / List<T>  // src: PDB 1.10.155
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    ListNode<T> Root;
};

// Scaleform::Render::MemoryHeap's vtable; Alloc_2 lives at offset 0x50.  // src: PDB 1.10.155
struct RenderHeapVtable {
    void* reserved[10];
    void* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct RenderHeap {
    RenderHeapVtable* vtable;
};

// Scaleform::Render::MeshKeyManager  // src: PDB 1.10.155
struct MeshKeyManager {
    unsigned char reserved[0x58];
    RenderHeap* pRenderHeap;
};

struct MeshKeySet;

// Scaleform::Render::MeshKey  // src: PDB 1.10.155
struct MeshKey {
    MeshKey* pPrev;        // 0x00
    MeshKey* pNext;        // 0x08
    MeshKeySet* pKeySet;   // 0x10
    Ptr<MeshBase> pMesh;   // 0x18
    unsigned short Size;   // 0x20
    unsigned short Flags;  // 0x22
    unsigned int UseCount; // 0x24
    float Data;            // 0x28

    MeshKey() : pMesh(), Size(0), Flags(0), UseCount(1) {}
};

// Scaleform::Render::MeshKeySet  // src: PDB 1.10.155
struct MeshKeySet {
    unsigned char reserved[0x18];  // 0x00
    Ptr<MeshKeyManager> pManager;  // 0x18
    void* pDelegate;               // 0x20
    List<MeshKey> Meshes;          // 0x28

    MeshKey* CreateKey(const float* keyData, unsigned int flags);
};

// Scaleform::Render::MeshKeySet::CreateKey  // src: PC_PDB_2019 0x14236de40
MeshKey* MeshKeySet::CreateKey(const float* keyData, unsigned int flags)
{
    int keyWords = 3;
    if ((flags & 0x10) != 0)
        keyWords = 13;
    unsigned int dataWords = keyWords + 1;

    RenderHeap* heap = pManager.pObject->pRenderHeap;
    void* mem = heap->vtable->Alloc_2(heap, 4LL * (dataWords - 1) + 48, 0);
    if (mem == nullptr)
        return nullptr;
    MeshKey* key = new (mem) MeshKey();
    key->pKeySet = this;
    key->Size = (unsigned short)dataWords;
    key->Flags = (unsigned short)flags;
    FUN_142936d44(&key->Data, keyData, 4LL * dataWords);
    key->pPrev = Meshes.Root.pPrev;
    key->pNext = (MeshKey*)&Meshes;
    Meshes.Root.pPrev->pNext = key;
    Meshes.Root.pPrev = key;
    return key;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14236de40

// @f4 0x14236df10
namespace f4m_14236df10 {
struct Result0;

struct Result0
{
	char pad00[0x24];
	unsigned int u24;
};

Result0* FUN_14236ed20(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned __int64);
void FUN_14236de40(unsigned __int64, unsigned __int64, unsigned int);

void FUN_14236df10(void*, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	Result0* r0 = FUN_14236ed20(auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4, auiArg5);
	Result0* v0 = r0;
	if (v0)
	{
	++v0->u24;
	return;
	}
	FUN_14236de40(auiArg1, auiArg4, (unsigned int)auiArg3);
}
}   // namespace f4m_14236df10
