// src/f4staging/f4blk_1428a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1428af050
namespace f4m_1428af050 {
void* FUN_1428af050(void* self) {
    return self;
}
}   // namespace f4m_1428af050

// @f4 0x1428af060
namespace f4m_1428af060 {
void* FUN_1428af060(void* self) {
    return self;
}
}   // namespace f4m_1428af060

// @f4 0x1428af070
namespace f4m_1428af070 {
struct Obj {
    char m_pad_0x0[0x588];
    int m_value;
};

int FUN_1428af070(Obj* self) { return self->m_value; }
}   // namespace f4m_1428af070

// @f4 0x1428af080
namespace f4m_1428af080 {
template<class T> __forceinline const T& MinOf(const T& left, const T& right) {
    return left <= right ? left : right;
}

template<class T> __forceinline const T& MaxOf(const T& left, const T& right) {
    return left >= right ? left : right;
}

struct NiPoint3 {
    __forceinline NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    __forceinline void SetMin(const NiPoint3& point) {
        *this = NiPoint3(MinOf(x, point.x), MinOf(y, point.y), MinOf(z, point.z));
    }
    __forceinline void SetMax(const NiPoint3& point) {
        *this = NiPoint3(MaxOf(x, point.x), MaxOf(y, point.y), MaxOf(z, point.z));
    }

    float x;
    float y;
    float z;
};

struct NiBound3 {
    void FUN_1428af080(const NiPoint3& point);

    NiPoint3 minimum;
    NiPoint3 maximum;
};

// Grows the box to contain point.
void NiBound3::FUN_1428af080(const NiPoint3& point) {
    minimum.SetMin(point);
    maximum.SetMax(point);
}
}   // namespace f4m_1428af080

// @f4 0x1428af2b0
namespace f4m_1428af2b0 {
namespace Umbra
{
    struct Matrix4x4 { float m[16]; };
    struct Vector3 { float x, y, z; };
    struct Vector4 { float x, y, z, w; };
    struct Frustum
    {
        float left, right, top, bottom, nearPlane, farPlane; // order from setFrustum
        int uiUnknown18; // meaning unknown
    };

    // Member names inferred from the camera constructors and setters.
    struct ImpCameraTransform
    {
        Matrix4x4 worldToClip;
        Vector4 clipPlanes[16];
        Vector3 position;
        int clipPlaneCount;
        int depthRange;
        Matrix4x4 worldToCamera;
        Frustum frustum;
        int matrixFormat;
        bool hasFrustum;
    };
}

// src: reasoned; copies a buffer and initializes its camera from a world-to-clip matrix.
void CopyBufferAndSetCameraMatrix(unsigned char* destination, const void* source, const Umbra::Matrix4x4& matrix)
{
    const size_t bufferSize = 0x8000;
    memcpy(destination, source, bufferSize);

    const Umbra::Vector3 origin = { 0.0f, 0.0f, 0.0f };
    unsigned char* storage = destination + bufferSize;
    Umbra::ImpCameraTransform* camera = storage ?
        reinterpret_cast<Umbra::ImpCameraTransform*>((uintptr_t(storage) + 3) & ~uintptr_t(3)) : 0;
    for (int i = 0; i < 16; ++i)
        camera->worldToClip.m[i] = matrix.m[i];
    camera->position = origin;
    camera->hasFrustum = false;
    camera->depthRange = 0;
}
}   // namespace f4m_1428af2b0

// @f4 0x1428af3e0
namespace f4m_1428af3e0 {
class _FUN_142902a40 {public:_FUN_142902a40(void*,size_t);};
extern void* FUN_1429055a0(_FUN_142902a40*,void*,unsigned);
// src: aligned arena construction and setup, 0x1428af3e0
void* FUN_1428af3e0(void* memory,void* state){void* aligned=!memory?0:reinterpret_cast<void*>((reinterpret_cast<size_t>(memory)+7)&~size_t(7));void* data=reinterpret_cast<void*>((reinterpret_cast<size_t>(aligned)+0xef)&~size_t(15));size_t capacity=reinterpret_cast<size_t>(memory)-reinterpret_cast<size_t>(data)+0x19000;_FUN_142902a40* arena=new(aligned) _FUN_142902a40(data,capacity);return FUN_1429055a0(arena,state,0);}
}   // namespace f4m_1428af3e0

// @f4 0x1428af450
namespace f4m_1428af450 {
// src: reasoned name / Umbra 0x1428af450

struct _FUN_142902a40 {
    _FUN_142902a40(void* mem, size_t memSize);
};

extern "C" void FUN_1429055a0(void* ctx, void* p1, void* p2);

void FUN_1428af450(void* buffer, void* collection)
{
    if (!collection)
        return;

    void* aligned;
    if (!buffer) {
        aligned = (void*)0;
    } else {
        aligned = (void*)(((uintptr_t)buffer + 7) & ~7);
    }

    void* mem = (void*)(((uintptr_t)aligned + 0xef) & ~0xf);
    size_t memSize = ((uintptr_t)buffer - (uintptr_t)mem) + 0x19000;

    _FUN_142902a40* ctx = new (aligned) _FUN_142902a40(mem, memSize);
    FUN_1429055a0(ctx, nullptr, collection);
}
}   // namespace f4m_1428af450
