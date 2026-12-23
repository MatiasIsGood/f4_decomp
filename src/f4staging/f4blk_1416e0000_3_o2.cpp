// src/f4staging/f4blk_1416e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1416e3060
namespace f4m_1416e3060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416e2b20(void* self);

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

hkObj* target_1416e3060(hkObj* self, uint32_t flags) {
    FUN_1416e2b20(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416e3060

// @f4 0x1416e30c0
namespace f4m_1416e30c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414d8570(void* self);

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

hkObj* target_1416e30c0(hkObj* self, uint32_t flags) {
    FUN_1414d8570(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416e30c0

// @f4 0x1416e3120
namespace f4m_1416e3120 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_1416e3120(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace f4m_1416e3120

// @f4 0x1416e3290
namespace f4m_1416e3290 {
class hkVector4f
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    template<int I>
    __forceinline void setBroadcast(const hkVector4f& v) { m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    __forceinline void mul(const hkVector4f& a) { m_quad = _mm_mul_ps(m_quad, a.m_quad); }
    __forceinline void setAbs(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1)); }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        mask = _mm_shuffle_epi32(mask, 0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return (&m_col0)[I]; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    template<int I>
    const hkVector4f& getColumn() const { return I < 3 ? m_rotation.getColumn<I>() : m_translation; }
    const hkVector4f& getTranslation() const { return m_translation; }

    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut);
}

// World AABB of a box with the given local center and half extents.
// src: PC_PDB_2019 0x1416e3290
void hkAabbUtil::calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents, const hkVector4f& center, hkAabb& aabbOut)
{
    hkVector4f he0; he0.setBroadcast<0>(halfExtents);
    hkVector4f he1; he1.setBroadcast<1>(halfExtents);
    hkVector4f he2; he2.setBroadcast<2>(halfExtents);
    he0.mul(localToWorld.m_rotation.getColumn<0>());
    he1.mul(localToWorld.m_rotation.getColumn<1>());
    he2.mul(localToWorld.m_rotation.getColumn<2>());
    he0.setAbs(he0);
    he1.setAbs(he1);
    he2.setAbs(he2);
    hkVector4f max; max.setAdd(he0, he1);
    max.add(he2);

    hkVector4f c0; c0.setBroadcast<0>(center);
    hkVector4f c1; c1.setBroadcast<1>(center);
    hkVector4f c2; c2.setBroadcast<2>(center);
    c0.mul(localToWorld.m_rotation.getColumn<0>());
    c1.mul(localToWorld.m_rotation.getColumn<1>());
    c2.mul(localToWorld.m_rotation.getColumn<2>());
    hkVector4f transformedCenter; transformedCenter.setAdd(c0, c1);
    transformedCenter.add(c2);
    transformedCenter.add(localToWorld.getTranslation());

    hkVector4f min; min.setNeg4(max);
    aabbOut.m_max.setAdd(transformedCenter, max);
    aabbOut.m_min.setAdd(min, transformedCenter);
}
}   // namespace f4m_1416e3290

// @f4 0x1416e33b0
namespace f4m_1416e33b0 {
struct hknpShapeKeyMask;

class hknpScaledConvexShapeBase
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
};

// src: PC_PDB_2019 0x1416e33b0
hknpShapeKeyMask* hknpScaledConvexShapeBase::createShapeKeyMask() const
{
    return 0;
}
}   // namespace f4m_1416e33b0

// @f4 0x1416e33c0
namespace f4m_1416e33c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_1416e33c0(Object* apArg1)
{
    apArg1->m58->vf6();
}
}   // namespace f4m_1416e33c0

// @f4 0x1416e33d0
namespace f4m_1416e33d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_1416e33d0(Object* apArg1)
{
    apArg1->m58->vf5();
}
}   // namespace f4m_1416e33d0

// @f4 0x1416e33e0
namespace f4m_1416e33e0 {
struct Obj_1416e33e0
{
    int FUN_1416e33e0();
};

int Obj_1416e33e0::FUN_1416e33e0()
{
    return 0xb;
}
}   // namespace f4m_1416e33e0

// @f4 0x1416e33f0
namespace f4m_1416e33f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_1416e33f0(Object* apArg1)
{
    apArg1->m58->vf4();
}
}   // namespace f4m_1416e33f0

// @f4 0x1416e3400
namespace f4m_1416e3400 {
struct hknpShapeType
{
    enum Enum : int
    {
        ENUM_PLACEHOLDER
    };
};

class hkcdVertex;

struct hknpShape
{
    enum ScaleMode : int
    {
        SCALE_MODE_PLACEHOLDER
    };

    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual hknpShapeType::Enum getType() const = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void* getMutationSignals() = 0;

    unsigned __int64 field08;
    unsigned short m_flags;
    unsigned short field12;
    float m_convexRadius;
    unsigned __int64 field18;
    unsigned __int64 field20;
    unsigned __int64 field28;
};

struct hknpRelArrayVertex
{
    unsigned short m_size;
    unsigned short m_offset;

    hkcdVertex const* begin() const
    {
        return reinterpret_cast<hkcdVertex const*>(reinterpret_cast<unsigned char const*>(this) + m_offset);
    }
};

struct hknpConvexShape : hknpShape
{
    hknpRelArrayVertex m_vertices;
};

struct hknpDecoratorShape : hknpShape
{
    hknpConvexShape* m_coreShape;
    unsigned int m_coreShapeSize;
};

struct hknpScaledConvexShapeBase : hknpDecoratorShape
{
    hkVector4f m_scale;
    hkVector4f m_translation;

protected:
    void init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode);
};

template <typename T>
struct hkSignal1
{
    void fire(T value);
};

struct hknpShapeUtil
{
    static void calcScalingParameters(hknpShapeType::Enum shapeType, hkcdVertex const* __restrict vertices,
        int vertexCount, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
        float* __restrict radiusInOut, hkVector4f* __restrict translationOut);
};

// src: PC_PDB_2019 0x1416e3400
void hknpScaledConvexShapeBase::init(hknpConvexShape const* childShape, hkVector4f const& scale, hknpShape::ScaleMode mode)
{
    this->m_coreShape = const_cast<hknpConvexShape*>(childShape);
    this->m_coreShapeSize = 0;

    this->m_flags = static_cast<unsigned short>(this->m_flags | (childShape->m_flags & 0x110));

    float* radiusInOut = &this->m_convexRadius;
    hkVector4f* scaleInOut = &this->m_scale;

    *scaleInOut = scale;
    *radiusInOut = childShape->m_convexRadius;

    hkcdVertex const* vertices = childShape->m_vertices.begin();
    int vertexCount = childShape->m_vertices.m_size;

    hknpShapeUtil::calcScalingParameters(childShape->getType(), vertices, vertexCount, mode, scaleInOut,
        radiusInOut, &this->m_translation);

    __m128 quad = scaleInOut->m_quad;
    __m128 broadcast = _mm_shuffle_ps(quad, quad, 0);
    __m128 equal = _mm_cmpeq_ps(broadcast, quad);
    int mask = _mm_movemask_ps(equal) & 7;
    unsigned int uniform = (mask == 7) ? 1u : 0u;
    this->m_scale.m_quad.m128_i32[3] = uniform | 0x3F000000u;

    if (this->getMutationSignals() != nullptr)
    {
        hkSignal1<unsigned char>* signals = static_cast<hkSignal1<unsigned char>*>(this->getMutationSignals());
        signals->fire(3);
    }
}
}   // namespace f4m_1416e3400

// @f4 0x1416e3510
namespace f4m_1416e3510 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_1416e3510(Object* apArg1)
{
    apArg1->m58->vf2();
}
}   // namespace f4m_1416e3510

// @f4 0x1416e35a0
namespace f4m_1416e35a0 {
struct ItemHeader
{
    uint16_t count;
    uint16_t offset;

    const void* GetItems() const { return reinterpret_cast<const uint8_t*>(this) + offset; }
};

class ShapeData
{
public:
    virtual ~ShapeData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int GetType();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ItemHeader header;
};

struct Body;

void FUN_1417bb470(int type, const void* data, uint32_t count, uint32_t mode, __m128* scale, float* radius, void* aabb);
void FUN_14165bf20(Body* body, uint8_t flags);

class ScaledShape
{
public:
    virtual ~ScaledShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual Body* GetBody();

    void* unk08;
    uint32_t unk10;
    float radius;
    void* unk18;
    void* unk20;
    void* unk28;
    ShapeData* data;
    void* unk38;
    __m128 scale;
    void* unk50;
    void* unk58;

    void FUN_1416e35a0(const __m128& newScale, uint32_t mode);
};

static inline bool AllEqualXYZ(const __m128& v)
{
    __m128 x = _mm_shuffle_ps(v, v, 0);
    return (_mm_movemask_ps(_mm_cmpeq_ps(x, v)) & 7) == 7;
}

// Sets the shape's scale, recomputes its radius and bounds, and marks a uniform scale in the scale's w.
void ScaledShape::FUN_1416e35a0(const __m128& newScale, uint32_t mode)
{
    ShapeData* source = data;
    scale = newScale;
    radius = source->radius;
    __m128* scaleOut = &scale;
    float* radiusOut = &radius;
    uint32_t count = source->header.count;
    const void* items = source->header.GetItems();
    FUN_1417bb470(source->GetType(), items, count, mode, scaleOut, radiusOut, &unk50);
    uint32_t uniform = AllEqualXYZ(scale) ? 1 : 0;
    reinterpret_cast<uint32_t*>(&scale)[3] = uniform | 0x3f000000;
    if (GetBody())
        FUN_14165bf20(GetBody(), 3);
}
}   // namespace f4m_1416e35a0

// @f4 0x1416e36f0
namespace f4m_1416e36f0 {
extern int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int) throw();
void FUN_1416550a0(void*, void*, int);
void FUN_1416550c0(void*, int, int);

void Help_1(int* rdx, int ebp, int a2)
{
    *(3 + rdx) = ebp | 0x80000000;
    rdx[4] = a2;
}

void* FUN_1416e36f0(int a1, int a2, void* a3)
{
    int ebp = (a2 + 0x1f) >> 5;
    int r13d = ebp * 4;
    int eax = r13d + 0x28;
    int edi = 0x10;
    {
        int t = eax & 0x8000000f;
        if (t < 0) { t = (t - 1) | 0xfffffff0; t++; }
        edi = (edi - t) & 0x8000000f;
        if (edi < 0) { edi = (edi - 0x1) | 0xfffffff0; edi++; }
    }
    int ebx = r13d + 0x28 + a1 * a2 + edi;
    void* rax = TlsGetValue(DAT_145b02960);
    void* rcx = *(void**)((uint8_t*)rax + 0x58);
    void* rsi = ((void*(*)(void*, int))(*(void***)rcx)[1])(rcx, ebx);
    FUN_1416550c0(rsi, 0, ebx);
    
    *(int*)rsi = ebx;
    
    *((int*)rsi + 1) = a1;
    int* rdx = (int*)((uint8_t*)rsi + 8);
    if (rdx != 0)
    {
        *(2 + rdx) = ebp;
        *(void**)rdx = (bool*)rsi + 0x28;
        Help_1(rdx, ebp, a2);
    }
    *(void**)((uint8_t*)rsi + 0x20) = (uint8_t*)rsi + (int64_t)edi + (int64_t)r13d + 0x28;
    if (a3 != 0)
    {
        uint32_t* pu6 = *(unsigned int**)((uint8_t*)a3 + 8);
        int count = (int)*(uint32_t*)((uint8_t*)a3 + 0x10);
        if (rdx[2] < count) count = rdx[2];
        {
          int* srcPtr = (int*)pu6;
          int* destPtr = *(int**)rdx;
          for (int i = 0; i < count; i++)
          {
              *destPtr = *srcPtr;
              destPtr++;
              srcPtr++;
          }
        }
        int i10 = *(int*)((uint8_t*)a3 + 0x18);
        if (*((int*)rsi + 6) < i10) i10 = *((uint32_t*)rsi + 6);
        FUN_1416550a0(*(void**)((uint8_t*)rsi + 0x20), *(void**)((uint8_t*)a3 + 0x20), i10 * a1);
    }
    return rsi;
}
}   // namespace f4m_1416e36f0

// @f4 0x1416e3840
namespace f4m_1416e3840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_1416e3840 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* block, unsigned int size);
};

struct ThreadContext_1416e3840 {
    char unk00[0x58];
    Allocator_1416e3840* allocator;  // 58
};

// src: reasoned; a block that starts with its own size
struct Block_1416e3840 {
    unsigned int size;  // 00
};

// src: Windows import (TlsGetValue); returns the block (with its recorded size) to this thread allocator (slot 2). Name unknown.
void FUN_1416e3840(Block_1416e3840* block)
{
    unsigned int size = block->size;
    ThreadContext_1416e3840* context = static_cast<ThreadContext_1416e3840*>(TlsGetValue(DAT_145b02960));
    context->allocator->Slot02(block, size);
}
}   // namespace f4m_1416e3840
