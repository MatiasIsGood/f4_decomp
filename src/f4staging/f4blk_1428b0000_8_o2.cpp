// src/f4staging/f4blk_1428b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428b8000
namespace f4m_1428b8000 {
void UmbraMatrix4x4Transpose(float (*m)[4]);

struct Vector3_1428b8000
{
    float x, y, z;
};

struct Camera_1428b8000
{
    float matrix[4][4];             // 0x000
    char pad040[0x140 - 0x40];
    Vector3_1428b8000 position;     // 0x140
    char pad14c[0x150 - 0x14c];
    int projection;                 // 0x150
    char pad154[0x1b4 - 0x154];
    uint8_t dirty;                  // 0x1b4
};


void FUN_1428b8000(void* storage, const float* matrix, const Vector3_1428b8000* position, int projection,
                   int rowMajor)
{
    Camera_1428b8000* camera = !storage ? 0 : (Camera_1428b8000*)(((uintptr_t)storage + 3) & ~(uintptr_t)3);
    float* dst = &camera->matrix[0][0];
    for (int i = 0; i < 16; i++)
        dst[i] = matrix[i];
    if (rowMajor == 0)
        UmbraMatrix4x4Transpose(camera->matrix);
    if (projection == 1)
    {
        for (int i = 0; i < 4; i++)
            camera->matrix[2][i] = (camera->matrix[3][i] + camera->matrix[2][i]) * 0.5f;
    }
    camera->position = *position;
    camera->projection = projection;
    camera->dirty = 0;
}
}   // namespace f4m_1428b8000

// @f4 0x1428b8200
namespace f4m_1428b8200 {
// Initialises the transform block from its own contents.  src: reasoned name
extern "C" void FUN_1428f9e20(void* block, void* source);

// A 4x4 transform matrix.  src: reasoned name
struct Matrix {
    float m[16];
};

// The object built over an aligned memory block.  src: reasoned name
struct TransformObject {
    uint8_t pad000[0x154];
    Matrix matrix;        // 0x154
    uint8_t pad194[0x1c];
    uint32_t field1b0;    // 0x1b0
    uint8_t ready;        // 0x1b4
};

// Builds the transform object over the memory block from the source matrix.
// src: reasoned name
void TransformObject_Init(void* memory, const Matrix* source)
{
    TransformObject* self;
    if (memory == NULL)
        self = NULL;
    else
        self = (TransformObject*)(((uintptr_t)memory + 3) & ~(uintptr_t)3);

    float* dst = &self->matrix.m[0];
    const float* src = &source->m[0];
    for (int i = 0; i < 16; ++i)
        dst[i] = src[i];

    FUN_1428f9e20(&self->matrix, &self->matrix);
    self->ready = 1;
}
}   // namespace f4m_1428b8200

// @f4 0x1428b8330
namespace f4m_1428b8330 {
// FUN_1428b8330: rewrites the trailing pair of an 8-aligned record inside a raw block.
struct Pair_1428b8330 {
    Pair_1428b8330(int first, int second) : first(first), second(second) {}
    Pair_1428b8330(const Pair_1428b8330& o) : first(o.first), second(o.second) {}
    int first;
    int second;
};

struct Record_1428b8330 {
    Record_1428b8330(void* head, const Pair_1428b8330& limits) : head(head), limits(limits) {}
    void* head;                 // 0x00
    Pair_1428b8330 limits;      // 0x08
};

void FUN_1428b8330(void* block, int value)
{
    Record_1428b8330* record;
    if (!block) {
        record = 0;
    } else {
        record = (Record_1428b8330*)(((uintptr_t)block + 7) & ~(uintptr_t)7);
    }
    const int* smaller = &record->limits.first;
    if (record->limits.second <= record->limits.first) {
        smaller = &record->limits.second;
    }
    *record = Record_1428b8330(record->head, Pair_1428b8330(value, *smaller));
}
}   // namespace f4m_1428b8330

// @f4 0x1428b8380
namespace f4m_1428b8380 {
struct Record_1428b8380 {
    uint64_t key;
    uint32_t a;
    uint32_t b;
};

// Sets field a of the record stored (8-aligned) in the buffer.
void FUN_1428b8380(char* buffer, uint32_t a)
{
    Record_1428b8380* record;
    if (!buffer) {
        record = 0;
    } else {
        record = reinterpret_cast<Record_1428b8380*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Record_1428b8380 value = { record->key, a, record->b };
    *record = value;
}
}   // namespace f4m_1428b8380

// @f4 0x1428b84e0
namespace f4m_1428b84e0 {
namespace Umbra
{
class Frustum
{
 public:
    Frustum(float l, float r, float t, float b, float n, float f, int ty)
        : left(l), right(r), top(t), bottom(b), zNear(n), zFar(f), type(ty)
    {
    }

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

class ImpCameraTransform
{
 public:
    void setFrustum(const Frustum& frustum)
    {
        m_frustum = frustum;
        m_dirty = true;
    }

    unsigned char m_pad[0x194];
    Frustum m_frustum;
    int m_format;
    bool m_dirty;
};

class CameraTransform
{
 public:
    void setFrustum(float fovY, float aspect, float zNear, float zFar);

 private:
    ImpCameraTransform* getImp()
    {
        return this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428b84e0 (Umbra::CameraTransform::setFrustum)
void CameraTransform::setFrustum(float fovY, float aspect, float zNear, float zFar)
{
    float h = tanf(fovY * 0.5f * 3.1415927f / 180.0f) * zNear;
    float w = h * aspect;
    getImp()->setFrustum(Frustum(-w, w, h, -h, zNear, zFar, 0));
}
}
}   // namespace f4m_1428b84e0

// @f4 0x1428b85f0
namespace f4m_1428b85f0 {
struct FUN_1428b85f0_Block
{
    uint8_t unk00[0x18];
    void*   value; // 0x18
};

// Reasoned: sets the value of the block kept in 8-byte aligned storage.
void FUN_1428b85f0(void* storage, void* const* value)
{
    void* v = *value;
    FUN_1428b85f0_Block* block = storage == NULL ? NULL : (FUN_1428b85f0_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    block->value = v;
}
}   // namespace f4m_1428b85f0

// @f4 0x1428b8610
namespace f4m_1428b8610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1428b8610(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1428b8610

// @f4 0x1428b8620
namespace f4m_1428b8620 {
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void FUN_1428b8620(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}
}   // namespace f4m_1428b8620

// @f4 0x1428b8640
namespace f4m_1428b8640 {
// Writes value at +0x18 of the pointer rounded up to 8 bytes.
void FUN_1428b8640(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x18) = value;
}
}   // namespace f4m_1428b8640

// @f4 0x1428b8660
namespace f4m_1428b8660 {
// src: REASONED copies the observed fields in order.
void CopyDword0To86ACAnd4To86B0And8To86B4(uint32_t* dest, const uint32_t* src) {
    dest[8619] = src[0];
    dest[8620] = src[1];
    dest[8621] = src[2];
}
}   // namespace f4m_1428b8660

// @f4 0x1428b8680
namespace f4m_1428b8680 {
struct FUN_1428b8680_Block
{
    uint8_t unk00[0x1b0];
    int32_t value; // 0x1b0
};

// Reasoned: sets the value of the block kept in 4-byte aligned storage.
void FUN_1428b8680(void* storage, int32_t value)
{
    int32_t v = value;
    FUN_1428b8680_Block* block = storage == NULL ? NULL : (FUN_1428b8680_Block*)(((uintptr_t)storage + 3) & ~(uintptr_t)3);
    block->value = v;
}
}   // namespace f4m_1428b8680

// @f4 0x1428b86a0
namespace f4m_1428b86a0 {
inline float* AlignParameters(void* storage)
{
    if (!storage)
        return 0;
    const uintptr_t alignment = sizeof(float);
    const uintptr_t address = reinterpret_cast<uintptr_t>(storage);
    return reinterpret_cast<float*>((address + alignment - 1) & ~(alignment - 1));
}

void FUN_1428b86a0(void* storage, float value)
{
    AlignParameters(storage)[5] = value;
}
}   // namespace f4m_1428b86a0

// @f4 0x1428b86c0
namespace f4m_1428b86c0 {
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void FUN_1428b86c0(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}
}   // namespace f4m_1428b86c0

// @f4 0x1428b86e0
namespace f4m_1428b86e0 {
// Writes value at +0x10 of the pointer rounded up to 8 bytes.
void FUN_1428b86e0(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x10) = value;
}
}   // namespace f4m_1428b86e0

// @f4 0x1428b8700
namespace f4m_1428b8700 {
// Writes value at +0x8 of the pointer rounded up to 8 bytes.
void FUN_1428b8700(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x8) = value;
}
}   // namespace f4m_1428b8700

// @f4 0x1428b8720
namespace f4m_1428b8720 {
// Writes value at +0x38 of the pointer rounded up to 8 bytes.
void FUN_1428b8720(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x38) = value;
}
}   // namespace f4m_1428b8720

// @f4 0x1428b8740
namespace f4m_1428b8740 {
// Writes value at +0x28 of the pointer rounded up to 8 bytes.
void FUN_1428b8740(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x28) = value;
}
}   // namespace f4m_1428b8740

// @f4 0x1428b8760
namespace f4m_1428b8760 {
// Writes value at +0x30 of the pointer rounded up to 8 bytes.
void FUN_1428b8760(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x30) = value;
}
}   // namespace f4m_1428b8760

// @f4 0x1428b8780
namespace f4m_1428b8780 {
// Writes the 8-byte value at the pointer rounded up to 8 bytes.
void FUN_1428b8780(char* pointer, void* value)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *slot = value;
}
}   // namespace f4m_1428b8780

// @f4 0x1428b87a0
namespace f4m_1428b87a0 {
struct Range
{
    int lo;
    int hi;
};

struct Entry
{
    void* data;
    Range range;
};

// Rebuilds the entry stored at the next 8-byte boundary of mem: it takes the new data pointer, keeps the
// lower bound and clamps the upper bound so it never exceeds the lower one.
void FUN_1428b87a0(void* mem, void* data)
{
    Entry* entry = mem == 0 ? 0 : (Entry*)(((unsigned __int64)mem + 7) & ~(unsigned __int64)7);
    const int* upper = (entry->range.hi <= entry->range.lo) ? &entry->range.hi : &entry->range.lo;
    Entry updated;
    updated.data = data;
    updated.range.lo = entry->range.lo;
    updated.range.hi = *upper;
    *entry = updated;
}
}   // namespace f4m_1428b87a0

// @f4 0x1428b87f0
namespace f4m_1428b87f0 {
struct Range
{
    int lo;
    int hi;
};

struct Entry
{
    void* data;
    Range range;
};

// Rebuilds the entry stored at the next 8-byte boundary of mem: it takes the new data pointer, keeps the
// lower bound and clamps the upper bound so it never exceeds the lower one.
void FUN_1428b87f0(void* mem, void* data)
{
    Entry* entry = mem == 0 ? 0 : (Entry*)(((unsigned __int64)mem + 7) & ~(unsigned __int64)7);
    const int* upper = (entry->range.hi <= entry->range.lo) ? &entry->range.hi : &entry->range.lo;
    Entry updated;
    updated.data = data;
    updated.range.lo = entry->range.lo;
    updated.range.hi = *upper;
    *entry = updated;
}
}   // namespace f4m_1428b87f0

// @f4 0x1428b8870
namespace f4m_1428b8870 {
struct Record_1428b8870 {
    uint64_t key;
    uint32_t a;
    uint32_t b;
};

// Sets field b of the record stored (8-aligned) in the buffer.
void FUN_1428b8870(char* buffer, uint32_t b)
{
    Record_1428b8870* record;
    if (!buffer) {
        record = 0;
    } else {
        record = reinterpret_cast<Record_1428b8870*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Record_1428b8870 value = { record->key, record->a, b };
    *record = value;
}
}   // namespace f4m_1428b8870

// @f4 0x1428b88b0
namespace f4m_1428b88b0 {
struct PackedData {
    uint64_t first;
    uint32_t second;
    uint32_t third;
};

void FUN_1428b88b0(void* a1, uint32_t a2) {
    uintptr_t raw = (uintptr_t)a1;
    PackedData* p = !raw
        ? (PackedData*)0
        : (PackedData*)((raw + 7) & ~(uintptr_t)7);
    PackedData d;
    d.first = p->first;
    d.second = p->second;
    d.third = a2;
    memcpy(p, &d, sizeof(PackedData));
}
}   // namespace f4m_1428b88b0

// @f4 0x1428b8950
namespace f4m_1428b8950 {
namespace Umbra
{
class GateStateVector
{
 public:
    void setState(int index, bool open);

 private:
    static void setBit(unsigned int* bits, int index)
    {
        bits[index >> 5] |= 1 << (index & 31);
    }

    static void clearBit(unsigned int* bits, int index)
    {
        bits[index >> 5] &= ~(1 << (index & 31));
    }

    unsigned int* m_bits;
};

// src: PDB 1.10.155 0x1428b8950 (Umbra::GateStateVector::setState)
void GateStateVector::setState(int index, bool open)
{
    if (open)
        setBit(m_bits, index);
    else
        clearBit(m_bits, index);
}
}
}   // namespace f4m_1428b8950

// @f4 0x1428b8990
namespace f4m_1428b8990 {
// Writes value + 1 at +0xa8 of the pointer rounded up to 8 bytes.
void FUN_1428b8990(char* pointer, int32_t value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<int32_t*>(base + 0xA8) = value + 1;
}
}   // namespace f4m_1428b8990

// @f4 0x1428b89c0
namespace f4m_1428b89c0 {
void FUN_1428a9580();

void FUN_1428b89c0(void)
{
    FUN_1428a9580();
    return;
}
}   // namespace f4m_1428b89c0

// @f4 0x1428b89d0
namespace f4m_1428b89d0 {
namespace Umbra
{
class Vector4
{
 public:
    float x;
    float y;
    float z;
    float w;
};

class ImpCameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count)
    {
        for (int i = 0; i < count; i++)
            m_userPlanes[i] = planes[i];
        m_numUserPlanes = count;
    }

 private:
    unsigned char m_header[0x40];
    Vector4 m_userPlanes[16];
    unsigned char m_pad140[0xc];
    int m_numUserPlanes;
};

class CameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count);

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428b89d0 (Umbra::CameraTransform::setUserClipPlanes)
void CameraTransform::setUserClipPlanes(const Vector4* planes, int count)
{
    ImpCameraTransform* imp = this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    imp->setUserClipPlanes(planes, count);
}
}
}   // namespace f4m_1428b89d0

// @f4 0x1428b8a20
namespace f4m_1428b8a20 {
// Reasoned: records whether a value is at most 0xE580.
struct FUN_1428b8a20_Object
{
    void FUN_1428b8a20(int32_t value);

    uint8_t unk0000[0x86ba];
    bool    small; // 0x86ba
};

void FUN_1428b8a20_Object::FUN_1428b8a20(int32_t value)
{
    small = value <= 0xE580;
}
}   // namespace f4m_1428b8a20

// @f4 0x1428b8a30
namespace f4m_1428b8a30 {
struct Object_142905790;
void FUN_142905790(Object_142905790* object, char* buffer, size_t size);

// Sets up the object stored (8-aligned) in storage over the buffer; 3 when a buffer comes without a size, else 0.
int FUN_1428b8a30(char* storage, char* buffer, size_t size)
{
    if (buffer && !size) {
        return 3;
    }
    Object_142905790* object;
    if (!storage) {
        object = 0;
    } else {
        object = reinterpret_cast<Object_142905790*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
    }
    FUN_142905790(object, buffer, size);
    return 0;
}
}   // namespace f4m_1428b8a30

// @f4 0x1428b8ba0
namespace f4m_1428b8ba0 {
// Unknown library entry point (no symbol): runs two steps on a 16-byte aligned context with the SSE
// floating-point exceptions masked, and returns a status bit set.

struct AlignedContext
{
    char padding_0[0x598];
    bool bInitialized;
};

bool FUN_1429003c0(AlignedContext* apContext, void* apInput, void* apOutput, void* apUserData) throw();
bool FUN_142900000(AlignedContext* apContext, void* apInput, void* apOutput) throw();

unsigned int FUN_1428b8ba0(void* apHandle, void* apInput, void* apOutput, unsigned int auiFlags, void* apUserData)
{
    AlignedContext* pContext = !apHandle ? 0 : (AlignedContext*)(((uintptr_t)apHandle + 15) & ~(uintptr_t)15);
    if (!pContext->bInitialized)
        return ((auiFlags & 1) << 1) | 1;

    unsigned int uiSavedMask = _mm_getcsr() & _MM_MASK_MASK;
    _mm_setcsr(_mm_getcsr() | _MM_MASK_MASK);
    bool bOk = FUN_1429003c0(pContext, apInput, apOutput, apUserData);
    unsigned int uiResult = bOk ? 1 : 0;
    if (bOk && (auiFlags & 1))
    {
        if (FUN_142900000(pContext, apInput, apOutput))
            uiResult = 3;
    }
    _mm_setcsr((_mm_getcsr() & ~_MM_MASK_MASK) | uiSavedMask);
    return uiResult;
}
}   // namespace f4m_1428b8ba0

// @f4 0x1428b8c80
namespace f4m_1428b8c80 {
namespace Umbra {
struct ScreenRegion {
    __m128i rect;
    __m128i depth;

    ScreenRegion() {
        _mm_store_si128(&rect, _mm_setzero_si128());
        depth.m128i_i32[0] = 0;
    }
};

class ReceiverMask {
public:
    __m128 screenScale;
    __m128 screenLimit;
    __m128 depthScale;
    unsigned short depths[128][128];

    bool testAABB_SIMD(const __m128& minimum, const __m128& maximum) const;
};

// src: PC_PDB_2019 0x1428b8c80
bool ReceiverMask::testAABB_SIMD(const __m128& minimum, const __m128& maximum) const
{
    ScreenRegion region;
    __m128 bounds = _mm_movelh_ps(minimum, maximum);
    // Round the upper corner out to the exclusive pixel bounds.
    const __m128 upperBias = _mm_set_ps(1.0f, 1.0f, 0.0f, 0.0f);
    bounds = _mm_add_ps(_mm_add_ps(screenScale, upperBias), _mm_mul_ps(screenScale, bounds));
    bounds = _mm_min_ps(screenLimit, _mm_max_ps(_mm_setzero_ps(), bounds));
    _mm_store_si128(&region.rect, _mm_cvttps_epi32(bounds));

    __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, _MM_SHUFFLE(2, 2, 2, 2)), depthScale);
    z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&region.depth, _mm_cvttps_epi32(z));

    for (int y = region.rect.m128i_i32[1]; y < region.rect.m128i_i32[3]; ++y) {
        for (int x = region.rect.m128i_i32[0]; x < region.rect.m128i_i32[2]; ++x) {
            if (region.depth.m128i_i32[0] < depths[y][x])
                return true;
        }
    }
    return false;
}
}
}   // namespace f4m_1428b8c80

// @f4 0x1428b8d90
namespace f4m_1428b8d90 {
// Queries a 16-byte aligned middleware context with floating-point exceptions masked: runs the first test and,
// when asked by bit 0 of the flags, the second one. Returns 1 or 3 (both bits for a second hit) when the context
// is not ready, otherwise the bits of the tests that passed.

// src: reasoned (16-byte aligned context, ready flag at +0x598)
struct AlignedQueryContext
{
    char state[0x598];
    bool ready;   // 598
};

bool FUN_142900ce0(AlignedQueryContext* context, const void* from, const void* to, float radius);
bool FUN_142900c40(AlignedQueryContext* context, const void* from, const void* to, float radius);

unsigned int FUN_1428b8d90(void* memory, const void* from, const void* to, float radius, unsigned int flags)
{
    AlignedQueryContext* context = !memory ? 0 : (AlignedQueryContext*)(((uintptr_t)memory + 15) & ~(uintptr_t)15);
    if (!context->ready)
        return (flags & 1) * 2 | 1;

    unsigned int savedMask = _mm_getcsr() & 0x1f80;
    _mm_setcsr(_mm_getcsr() | 0x1f80);
    unsigned int result = FUN_142900ce0(context, from, to, radius) ? 1 : 0;
    if (result == 1 && (flags & result))
        result = FUN_142900c40(context, from, to, radius) ? 3 : result;
    _mm_setcsr((_mm_getcsr() & ~0x1f80) | savedMask);
    return result;
}
}   // namespace f4m_1428b8d90

// @f4 0x1428b8eb0
namespace f4m_1428b8eb0 {
// src: reasoned names from the packed depth lookup and projected depth comparison
struct DepthMapFace
{
    int paletteIndicesOffset;
    uint32_t paletteOffset;
};

struct DepthMap
{
    DepthMapFace faces[6];
    struct
    {
        float x;
        float y;
        float z;
        float w;
    } origin;
};

struct CompressedDepthMaps
{
    const DepthMap* maps;
    const uint32_t* paletteIndices;
    const uint16_t* palette;
    int pixelStride;
};

struct DepthMapSample
{
    int x;
    int y;
    int face;
};

struct DepthMapProjection
{
    float components[4];
};

bool FUN_1428b8eb0(const CompressedDepthMaps* depthMaps, int mapIndex, const DepthMapSample& sample,
                   const DepthMapProjection& projection)
{
    const ptrdiff_t face = sample.face;
    const DepthMap& map = depthMaps->maps[mapIndex];
    const float factors[3] = {_mm_cvtss_f32(_mm_load_ss(&projection.components[0])), map.origin.z, map.origin.y};
    const float x = factors[0] * map.origin.x;
    const float y = factors[2] * projection.components[1];
    const float z = factors[1] * projection.components[2];
    const float distance = y + x + z + projection.components[3];
    const int pixelIndex = sample.y * 16 + sample.x;
    const int bitIndex = (pixelIndex * depthMaps->pixelStride + map.faces[face].paletteIndicesOffset) * 4;
    const uint32_t* indices = depthMaps->paletteIndices;
    const uint32_t packedIndices = indices[static_cast<ptrdiff_t>(bitIndex) >> 5];
    const uint8_t paletteIndex = (packedIndices >> (bitIndex & 31)) % 16;
    const uint16_t* palette = depthMaps->palette + map.faces[face].paletteOffset;
    union
    {
        uint32_t bits;
        float depth;
    } threshold;
    threshold.bits = uint32_t(palette[paletteIndex]) << 16;
    const float projectedDepth = distance * projection.components[(face >> 1) & 3];
    return threshold.depth > static_cast<float>(fabs(static_cast<double>(projectedDepth)));
}
}   // namespace f4m_1428b8eb0

// @f4 0x1428b8f70
namespace f4m_1428b8f70 {
// FUN_1428b8f70


struct FaceEntry {
    int32_t offset;
    uint32_t base;
};

struct CubeNode {
    FaceEntry faces[6];
    NiPoint3 pos;
    float pad;
};

struct CubeData {
    CubeNode* nodes;
    uint32_t* nibbles;
    uint16_t* values;
    int32_t stride;
};

static inline int floatAbsBits(float f) {
    return *(int*)&f & 0x7FFFFFFF;
}

static inline void setAbs3(int out[3], int a, int b, int c) {
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

bool FUN_1428b8f70(CubeData* self, int idx, const NiPoint3* p, float eps) {
    CubeNode* node = &self->nodes[idx];

    float dx = p->x - node->pos.x;
    float dy = p->y - node->pos.y;
    float dz = p->z - node->pos.z;

    float diff[3] = { dx, dy, dz };
    int absDiff[3];
    setAbs3(absDiff, floatAbsBits(dx), floatAbsBits(dy), floatAbsBits(dz));

    int maxAxis;
    if (absDiff[0] >= absDiff[1]) {
        maxAxis = (absDiff[0] >= absDiff[2]) ? 0 : 2;
    } else {
        maxAxis = (absDiff[1] < absDiff[2]) ? 2 : 1;
    }

    int u, v, face;
    int axis1 = (1 << maxAxis) & 3;
    if (absDiff[maxAxis] == 0) {
        u = 0;
        v = 0;
        face = 0;
    } else {
        float inv = 8.0f / std::fabs(diff[maxAxis]);
        uint32_t sign = (*(uint32_t*)&diff[maxAxis] >> 31);
        face = (maxAxis * 2) | (~sign & 1);
        int axis2 = (1 << axis1) & 3;
        u = (int)(inv * diff[axis1] + 8.0f);
        v = (int)(inv * diff[axis2] + 8.0f);
    }

    int bitOffset = ((v * 16 + u) * self->stride + node->faces[face].offset) * 4;
    uint8_t nibble = (uint8_t)((self->nibbles[bitOffset >> 5] >> (bitOffset & 31)) & 0xF);
    const uint16_t* palette = self->values + node->faces[face].base;
    uint32_t raw = (uint32_t)palette[nibble] << 16;
    float val = *(float*)&raw;
    return std::fabs(diff[(face >> 1) & 3]) < (val + eps);
}
}   // namespace f4m_1428b8f70
