// src/f4staging/f4blk_141fc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca0c0
namespace f4m_141fca0c0 {
// src: PC_PDB_2019 0x141fca0c0 hkbCombineTransformsModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbCombineTransformsModifierInternalState {
public:
  virtual ~hkbCombineTransformsModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbCombineTransformsModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbCombineTransformsModifierInternalState* FUN_141fca0c0()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbCombineTransformsModifierInternalState* r = 0;
  if (p) r = new (p) hkbCombineTransformsModifierInternalState();
  return r;
}
}   // namespace f4m_141fca0c0

// @f4 0x141fca110
namespace f4m_141fca110 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 translationOut;
    __m128 rotationOut;
};

struct hkReferencedObject
{
    uint8_t unknown000[0x10];
    __m128 translationOut;
    __m128 rotationOut;
};

void FUN_141fca110(const hkbCombineTransformsModifier *object, hkReferencedObject &internalStateOut)
{
    internalStateOut.translationOut = object->translationOut;
    internalStateOut.rotationOut = object->rotationOut;
}
}   // namespace f4m_141fca110

// @f4 0x141fca130
namespace f4m_141fca130 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkReferencedObject
{
public:
    uint8_t unknown000[0x10];
};

class hkbCombineTransformsModifier
{
public:
    uint8_t unknown000[0x60];
    __m128 m_translationOut;
    __m128 m_rotationOut;
};

void FUN_141fca130(hkbCombineTransformsModifier *object, const hkReferencedObject &internalStateIn)
{
    object->m_translationOut = *(__m128 *)((const uint8_t *)&internalStateIn + 0x10);
    object->m_rotationOut = *(__m128 *)((const uint8_t *)&internalStateIn + 0x20);
}
}   // namespace f4m_141fca130

// @f4 0x141fca150
namespace f4m_141fca150 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4ba18[];

Object* FUN_141fca150(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4ba18;
    return apArg1;
}
}   // namespace f4m_141fca150

// @f4 0x141fca170
namespace f4m_141fca170 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fca170(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fca170

// @f4 0x141fca1a0
namespace f4m_141fca1a0 {
class hkBool {
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    template <int N> void setNeg(const hkVector4f& v);
    __m128 m_quad;
};
template <>
inline void hkVector4f::setNeg<4>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}
template <>
inline void hkVector4f::setNeg<3>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(1, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}

class hkQuaternionf {
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }
    void setInverse(const hkQuaternionf& q) { m_vec.setNeg<3>(q.m_vec); }
    hkVector4f m_vec;
};

class hkbCombineTransformsModifier {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_translationOut;      // 60
    hkQuaternionf m_rotationOut;      // 70
    hkVector4f m_leftTranslation;     // 80
    hkQuaternionf m_leftRotation;     // 90
    hkVector4f m_rightTranslation;    // a0
    hkQuaternionf m_rightRotation;    // b0
    hkBool m_invertLeftTransform;     // c0
    hkBool m_invertRightTransform;    // c1
    hkBool m_invertResult;            // c2
};

class hkbCombineTransformsModifierUtils {
public:
    static void modifyInternal(hkbCombineTransformsModifier& mod);
private:
    static void multiply(const hkVector4f& t1, const hkQuaternionf& r1, const hkVector4f& t2, const hkQuaternionf& r2, hkVector4f& tOut, hkQuaternionf& rOut);
};

// src: PC_PDB_2019 0x141fca1a0
void hkbCombineTransformsModifierUtils::modifyInternal(hkbCombineTransformsModifier& mod) {
    const int invertResult = mod.m_invertResult ? 1 : 0;
    hkVector4f leftTranslation;
    hkQuaternionf leftRotation;
    if ((mod.m_invertLeftTransform ? 1 : 0) != invertResult) {
        leftTranslation.setNeg<4>(mod.m_leftTranslation);
        leftRotation.setInverse(mod.m_leftRotation);
    } else {
        leftTranslation = mod.m_leftTranslation;
        leftRotation = mod.m_leftRotation;
    }
    hkVector4f rightTranslation;
    hkQuaternionf rightRotation;
    if ((mod.m_invertRightTransform ? 1 : 0) != invertResult) {
        rightTranslation.setNeg<4>(mod.m_rightTranslation);
        rightRotation.setInverse(mod.m_rightRotation);
    } else {
        rightTranslation = mod.m_rightTranslation;
        rightRotation = mod.m_rightRotation;
    }
    if (mod.m_invertResult)
        multiply(rightTranslation, rightRotation, leftTranslation, leftRotation, mod.m_translationOut, mod.m_rotationOut);
    else
        multiply(leftTranslation, leftRotation, rightTranslation, rightRotation, mod.m_translationOut, mod.m_rotationOut);
}
}   // namespace f4m_141fca1a0

// @f4 0x141fca2b0
namespace f4m_141fca2b0 {
// stand-in: hkbCombineTransformsModifierUtils
class hkbCombineTransformsModifierUtils {
public:
  static void multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut);
};

// src: PC_PDB_2019 0x141fca2b0
void hkbCombineTransformsModifierUtils::multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut)
{
  hkVector4f rotated;
  rotated.setRotatedDir(qa, tb);
  tOut.setAdd(ta, rotated);
  qOut.setMul(qa, qb);
}
}   // namespace f4m_141fca2b0

// @f4 0x141fca370
namespace f4m_141fca370 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    unsigned int m_memSizeAndRefCount;
};

class hkbComputeDirectionModifierInternalState : public hkReferencedObject
{
public:
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    char pad[0x30 - 0x1c];
};

class hkbModifier : public hkReferencedObject
{
public:
    virtual hkReferencedObject* createInternalState();
    char pad[0x60 - 0x10];
};

class hkbComputeDirectionModifier : public hkbModifier
{
public:
    virtual hkReferencedObject* createInternalState();
    char data[0xa0 - 0x60];
};

// src: PC_PDB_2019 0x141fca370
hkReferencedObject* hkbComputeDirectionModifier::createInternalState()
{
    return new hkbComputeDirectionModifierInternalState();
}
}   // namespace f4m_141fca370

// @f4 0x141fca3c0
namespace f4m_141fca3c0 {
struct Source
{
    uint8_t unknown000[0x70];
    __m128 unknown070;
    uint32_t unknown080;
    uint32_t unknown084;
    uint8_t unknown088[0x9];
    uint8_t unknown091;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    uint32_t unknown020;
    uint32_t unknown024;
    uint8_t unknown028;
};

void FUN_141fca3c0(const Source* source, Destination* destination)
{
    destination->unknown010 = source->unknown070;
    destination->unknown020 = source->unknown080;
    destination->unknown024 = source->unknown084;
    destination->unknown028 = source->unknown091;
}
}   // namespace f4m_141fca3c0

// @f4 0x141fca3f0
namespace f4m_141fca3f0 {
struct Source_141fca3f0
{
    uint8_t unk00[0x10];   
    uint8_t vec10[0x10];   
    uint32_t unk20;        
    uint32_t unk24;        
    uint8_t unk28;         
};

struct Dest_141fca3f0
{
    uint8_t unk00[0x70];   
    uint8_t vec70[0x10];   
    uint32_t unk80;        
    uint32_t unk84;        
    uint8_t unk88[9];      
    uint8_t unk91;         
};

void FUN_141fca3f0(Dest_141fca3f0* dest, Source_141fca3f0* src)
{
    __m128 vec = _mm_load_ps((const float*)&src->vec10[0]);
    _mm_store_ps((float*)&dest->vec70[0], vec);
    dest->unk80 = src->unk20;
    dest->unk84 = src->unk24;
    dest->unk91 = src->unk28;
}
}   // namespace f4m_141fca3f0

// @f4 0x141fca420
namespace f4m_141fca420 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4d008[];

Object* FUN_141fca420(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4d008;
    return apArg1;
}
}   // namespace f4m_141fca420

// @f4 0x141fca440
namespace f4m_141fca440 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fca440(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fca440

// @f4 0x141fca4a0
namespace f4m_141fca4a0 {
// src: PC_PDB_2019 0x141fca4a0 (hkMath::quadAsin, a copy inlined into hkbComputeDirectionModifierUtils.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 DAT_142db9e00;   // sign mask (0x80000000)
extern const __m128 DAT_142db9e30;   // pi / 2
extern const __m128 DAT_142db9e80;   // 1.0f
extern const __m128 DAT_142db9eb0;   // 0.5f
extern const __m128 DAT_142eab520;   // linearLimit
extern const __m128 DAT_142eab530;   // coeff4
extern const __m128 DAT_142eab540;   // coeff3
extern const __m128 DAT_142eab550;   // coeff2
extern const __m128 DAT_142eab560;   // coeff1
extern const __m128 DAT_142eab570;   // coeff0

namespace hkMath
{
    __m128 quadAsin_141fca4a0(__m128 xx);
}

__m128 hkMath::quadAsin_141fca4a0(__m128 xx)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, xx);
    const __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    x = _mm_min_ps(DAT_142db9e80, x);

    const __m128 linearMask = _mm_cmplt_ps(x, DAT_142eab520);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, x), DAT_142db9eb0);
    const __m128 bigMask = _mm_cmplt_ps(DAT_142db9eb0, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(DAT_142eab530, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab540), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab550), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab560), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142eab570), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_141fca4a0

// @f4 0x141fca5a0
namespace f4m_141fca5a0 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142eab520;
extern const __m128 DAT_142eab530;
extern const __m128 DAT_142eab540;
extern const __m128 DAT_142eab550;
extern const __m128 DAT_142eab560;
extern const __m128 DAT_142eab570;

// src: PC_PDB_2019 0x141fca5a0
float FUN_141fca5a0(float r)
{
    __m128 x = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(DAT_142db9e00, x);
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, x);
    __m128 a = _mm_min_ps(DAT_142db9e80, absx);
    __m128 t = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, a), DAT_142db9eb0);
    __m128 small = _mm_cmplt_ps(a, DAT_142eab520);
    __m128 big = _mm_cmplt_ps(DAT_142db9eb0, a);
    __m128 root = _mm_sqrt_ps(t);
    __m128 v = _mm_or_ps(_mm_and_ps(big, root), _mm_andnot_ps(big, a));
    __m128 aa = _mm_mul_ps(a, a);
    __m128 w = _mm_or_ps(_mm_and_ps(big, t), _mm_andnot_ps(big, aa));
    __m128 p = _mm_mul_ps(DAT_142eab530, w);
    p = _mm_add_ps(p, DAT_142eab540);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, DAT_142eab550);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, DAT_142eab560);
    p = _mm_mul_ps(p, w);
    p = _mm_add_ps(p, DAT_142eab570);
    p = _mm_mul_ps(p, w);
    p = _mm_mul_ps(p, v);
    p = _mm_add_ps(p, v);
    __m128 q = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(big, q), _mm_andnot_ps(big, p));
    res = _mm_or_ps(_mm_and_ps(small, a), _mm_andnot_ps(small, res));
    return _mm_cvtss_f32(_mm_xor_ps(res, sign));
}
}   // namespace f4m_141fca5a0

// @f4 0x141fcaa90
namespace f4m_141fcaa90 {
extern "C" unsigned long DAT_145b02960;
extern "C" void* (__stdcall *DAT_142c175d0)(unsigned long);
extern "C" char DAT_142e4d308;

struct Allocator
{
    virtual void* vf0();
    virtual void* allocate(unsigned int size);
};

struct ThreadData
{
    char m_padding[0x58];
    Allocator* m_allocator;
};

struct InternalState
{
    void* m_vtable;
    unsigned int m_flags;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
    virtual void* createInternalState();
};

// src: PC_PDB_2019 0x141fcaa90
void* hkbComputeRotationFromAxisAngleModifier::createInternalState()
{
    ThreadData* data = (ThreadData*)DAT_142c175d0(DAT_145b02960);
    void* state = data->m_allocator->allocate(0x20);
    if (state)
    {
        ((InternalState*)state)->m_flags = 0xffff0001;
        ((InternalState*)state)->m_vtable = &DAT_142e4d308;
        return state;
    }
    return state;
}
}   // namespace f4m_141fcaa90

// @f4 0x141fcaae0
namespace f4m_141fcaae0 {
struct Source_141fcaae0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

struct Dest_141fcaae0
{
    uint8_t unk00[0x10];   
    __m128 value;          
};

void FUN_141fcaae0(Source_141fcaae0* src, Dest_141fcaae0* dst)
{
    dst->value = src->value;
}
}   // namespace f4m_141fcaae0

// @f4 0x141fcaaf0
namespace f4m_141fcaaf0 {
struct Target_141fcaaf0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

void FUN_141fcaaf0(Target_141fcaaf0* target, const uint8_t* source)
{
    target->value = *reinterpret_cast<const __m128*>(source + 0x10);
}
}   // namespace f4m_141fcaaf0

// @f4 0x141fcab00
namespace f4m_141fcab00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4d308[];

Object* FUN_141fcab00(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4d308;
    return apArg1;
}
}   // namespace f4m_141fcab00

// @f4 0x141fcab20
namespace f4m_141fcab20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fcab20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcab20

// @f4 0x141fcab50
namespace f4m_141fcab50 {
// src: PC_PDB_2019 0x141fcab50 hkbComputeRotationToTargetModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbComputeRotationToTargetModifierInternalState {
public:
  virtual ~hkbComputeRotationToTargetModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbComputeRotationToTargetModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbComputeRotationToTargetModifierInternalState* FUN_141fcab50()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbComputeRotationToTargetModifierInternalState* r = 0;
  if (p) r = new (p) hkbComputeRotationToTargetModifierInternalState();
  return r;
}
}   // namespace f4m_141fcab50

// @f4 0x141fcaba0
namespace f4m_141fcaba0 {
struct Source_141fcaba0
{
    uint8_t unk00[0x60];   
    __m128 value;          
};

struct Dest_141fcaba0
{
    uint8_t unk00[0x10];   
    __m128 value;          
};

void FUN_141fcaba0(Source_141fcaba0* src, Dest_141fcaba0* dst)
{
    dst->value = src->value;
}
}   // namespace f4m_141fcaba0

// @f4 0x141fcabb0
namespace f4m_141fcabb0 {
// A quaternion: the four floats as one 16-byte, 16-byte-aligned unit, the way the runtime holds it.
struct __declspec(align(16)) hkQuaternionf {
    __m128 m_quad;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;   // +0x08
};

// The internal state of the rotation-to-target modifier: the reference-counted base, then the
// rotation the modifier publishes.
class hkbComputeRotationToTargetModifierInternalState : public hkReferencedObject {
public:
    hkQuaternionf m_rotationOut;   // +0x10
};

class hkbComputeRotationToTargetModifier {
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

private:
    unsigned char m_modifierState[0x58];
    hkQuaternionf m_rotationOut;   // +0x60
};

// src: PC_PDB_2019 0x141fcabb0
void hkbComputeRotationToTargetModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    const hkbComputeRotationToTargetModifierInternalState& state =
        static_cast<const hkbComputeRotationToTargetModifierInternalState&>(internalStateIn);
    *(__m128*)&m_rotationOut = *(__m128*)&state.m_rotationOut;
}
}   // namespace f4m_141fcabb0

// @f4 0x141fcabc0
namespace f4m_141fcabc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4d8e8[];

Object* FUN_141fcabc0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4d8e8;
    return apArg1;
}
}   // namespace f4m_141fcabc0

// @f4 0x141fcabe0
namespace f4m_141fcabe0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fcabe0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fcabe0

// @f4 0x141fcac40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141fcac40 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkbComputeRotationToTargetModifier {
public:
  char m_modifierData[0x60];
  hkQuaternionf m_rotationOut;
  hkVector4f m_targetPosition;
  hkVector4f m_currentPosition;
  hkQuaternionf m_currentRotation;
  hkVector4f m_localAxisOfRotation;
  hkVector4f m_localFacingDirection;
  hkBool m_resultIsDelta;
};

class hkbComputeRotationToTargetModifierUtils {
public:
  static void modifyInternal(hkbComputeRotationToTargetModifier &mod);
};

// src: PC_PDB_2019 0x141fcac40
void hkbComputeRotationToTargetModifierUtils::modifyInternal(hkbComputeRotationToTargetModifier &mod) {
  hkVector4f toTarget;
  toTarget.setSub(mod.m_targetPosition, mod.m_currentPosition);
  hkVector4f targetLocal;
  targetLocal.setRotatedInverseDir(mod.m_currentRotation, toTarget);
  const hkVector4f axis = mod.m_localAxisOfRotation;
  targetLocal.subMul(axis.dot<3>(targetLocal), axis);
  targetLocal.normalize<3>();
  if (targetLocal.isOk<3>()) {
    hkVector4f facing = mod.m_localFacingDirection;
    facing.subMul(facing.dot<3>(axis), axis);
    facing.normalize<3>();
    if (facing.isOk<3>()) {
      hkQuaternionf rotation;
      if (targetLocal.dot<3>(facing).getReal() >= -0.9999f) {
        hkQuaternionUtil::_computeShortestRotation(facing, targetLocal, rotation);
      } else {
        mod.m_localAxisOfRotation.normalize<3>();
        rotation.m_vec = mod.m_localAxisOfRotation;
      }
      if (mod.m_resultIsDelta != nullptr) {
        mod.m_rotationOut = rotation;
      } else {
        auto t1 = mod.m_currentRotation;
        mod.m_rotationOut.setMul(t1, rotation);
      }
    }
  }
}
}   // namespace f4m_141fcac40
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
