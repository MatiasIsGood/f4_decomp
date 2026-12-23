// src/f4staging/f4blk_1428a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a80a0
namespace f4m_1428a80a0 {
void FUN_1428a9210(void* apThis);

void* FUN_1428a80a0(void* apThis)
{
	FUN_1428a9210(apThis);
	return apThis;
}
}   // namespace f4m_1428a80a0

// @f4 0x1428a8120
namespace f4m_1428a8120 {
namespace Umbra
{
class QueryState
{
 private:
    __m128 m_data[0xe];
};

class Query
{
 public:
    Query(const Query& other);

 private:
    unsigned char m_mem[0x19000];
};

// src: PDB 1.10.155 0x1428a8120 (Umbra::Query::Query(const Query&))
Query::Query(const Query& other)
{
    const QueryState* source = !&other ? 0 : (const QueryState*)(((uintptr_t)&other + 7) & ~(uintptr_t)7);
    QueryState* state = this ? (QueryState*)(((uintptr_t)this + 7) & ~(uintptr_t)7) : 0;
    memcpy(state, source, sizeof(QueryState));
}
}
}   // namespace f4m_1428a8120

// @f4 0x1428a8200
namespace f4m_1428a8200 {
namespace FUN_142902a40
{
struct Arena
{
    Arena(uintptr_t payloadStart, size_t payloadSize);
    static void* operator new(size_t, void* storage) { return storage; }
    // Placement construction does not own the caller's storage.
    static void operator delete(void*, void*) {}
};
}

void FUN_1429055a0(FUN_142902a40::Arena* arena, void* context, uint64_t options);

void* FUN_1428a8200(void* buffer, void* context)
{
    const uintptr_t start = reinterpret_cast<uintptr_t>(buffer);
    const uintptr_t aligned = !start ? 0 : ((start + 7) & ~7ull);
    const uintptr_t payloadStart = (aligned + 0xef) & ~0xfull;
    const size_t payloadSize = start - payloadStart + 0x19000;
    FUN_142902a40::Arena* arena =
        new (reinterpret_cast<void*>(aligned)) FUN_142902a40::Arena(payloadStart, payloadSize);
    FUN_1429055a0(arena, context, 0);
    return buffer;
}
}   // namespace f4m_1428a8200

// @f4 0x1428a8280
namespace f4m_1428a8280 {
void FUN_1428af450(void* apThis);

void* FUN_1428a8280(void* apThis)
{
	FUN_1428af450(apThis);
	return apThis;
}
}   // namespace f4m_1428a8280

// @f4 0x1428a82a0
namespace f4m_1428a82a0 {
namespace Umbra
{
class ImpTome;
struct ImpTomeCollection;

class QueryState
{
public:
    void setTome(const ImpTome* tome, const ImpTomeCollection* collection);
};
}

namespace FUN_142902a40
{
// the query state placed at the start of the caller's buffer, with the work area after it
struct Arena : public Umbra::QueryState
{
    Arena(uintptr_t payloadStart, size_t payloadSize);
    static void* operator new(size_t, void* storage) { return storage; }
    static void operator delete(void*, void*) {}
};
}

// src: PC_PDB_2019 0x1428a82a0
void* FUN_1428a82a0(void* buffer)
{
    const uintptr_t start = reinterpret_cast<uintptr_t>(buffer);
    const uintptr_t aligned = !start ? 0 : ((start + 7) & ~7ull);
    const uintptr_t payloadStart = (aligned + 0xef) & ~0xfull;
    const size_t payloadSize = start - payloadStart + 0x19000;
    FUN_142902a40::Arena* arena =
        new (reinterpret_cast<void*>(aligned)) FUN_142902a40::Arena(payloadStart, payloadSize);
    arena->setTome(0, 0);
    return buffer;
}
}   // namespace f4m_1428a82a0

// @f4 0x1428a8310
namespace f4m_1428a8310 {
void FUN_1428a8200(void* apThis);

void* FUN_1428a8310(void* apThis)
{
	FUN_1428a8200(apThis);
	return apThis;
}
}   // namespace f4m_1428a8310

// @f4 0x1428a8330
namespace f4m_1428a8330 {
void FUN_1428af450(void* apThis);

void* FUN_1428a8330(void* apThis)
{
	FUN_1428af450(apThis);
	return apThis;
}
}   // namespace f4m_1428a8330

// @f4 0x1428a8350
namespace f4m_1428a8350 {
void FUN_1428a82a0(void* apThis);

void* FUN_1428a8350(void* apThis)
{
	FUN_1428a82a0(apThis);
	return apThis;
}
}   // namespace f4m_1428a8350

// @f4 0x1428a8370
namespace f4m_1428a8370 {
extern "C" void* FUN_1429034c0(void* self, uint32_t size, uint32_t align);

struct Cls_1428a8370 {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x18];
    void* unk28;
    uint32_t unk30;
};

extern "C" Cls_1428a8370* FUN_1428a8370(Cls_1428a8370* self, uint8_t* arg)
{
    uint8_t* rdi = arg + 8;
    self->unk00 = arg;
    void* rax = FUN_1429034c0(rdi, 0x94, 0);
    void* r8 = rax;
    void* rdx;
    if (rax == nullptr) {
        rdx = nullptr;
    } else {
        rdx = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(rax) + 0x13) & ~static_cast<uintptr_t>(0xf));
        uint32_t eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rdx));
        eax -= static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r8));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdx) - 4) = eax;
    }
    self->unk08 = rdx;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rdi + 0x10);
    edx -= *reinterpret_cast<uint32_t*>(rdi + 0x18);
    edx -= 0x10;
    edx &= 0xfffffff0U;
    self->unk30 = edx;
    void* rax2 = FUN_1429034c0(rdi, edx, 0);
    self->unk28 = rax2;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x20) = 0;
    return self;
}
}   // namespace f4m_1428a8370

// @f4 0x1428a8410
namespace f4m_1428a8410 {
struct Grid_1428a8410
{
    Grid_1428a8410* FUN_1428a8410();

    __m128  unk00; // 0x00
    __m128  unk10;        // 0x10
    __m128  unk20;   // 0x20
    uint8_t cells[0x8000];   // 0x30
};

// Constructor: clears the cells and sets the cell constants.
Grid_1428a8410* Grid_1428a8410::FUN_1428a8410()
{
    memset(cells, 0, sizeof(cells));
    unk00 = _mm_set1_ps(64.0f);
    unk10 = _mm_set1_ps(128.0f);
    unk20 = _mm_set1_ps(65534.0f);
    return this;
}
}   // namespace f4m_1428a8410

// @f4 0x1428a8460
namespace f4m_1428a8460 {
extern "C" void FUN_1428a8e60(uint64_t a, uint64_t b);

extern "C" uint64_t FUN_1428a8460(uint64_t self, uint64_t param)
{
    uint64_t a = 0;
    uint64_t b;
    if (param == 0) {
        b = 0;
    } else {
        b = (param + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    if (self != 0) {
        a = (self + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    FUN_1428a8e60(a, b);
    return self;
}
}   // namespace f4m_1428a8460

// @f4 0x1428a84a0
namespace f4m_1428a84a0 {
void FUN_142936d38(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_1428a84a0(char* arg0)
{
    FUN_142936d38(arg0, 0, 0x8800);
    return arg0;
}
}   // namespace f4m_1428a84a0

// @f4 0x1428a84c0
namespace f4m_1428a84c0 {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

struct ReceiverMaskData
{
    ReceiverMaskData()
    {
        memset(m_mask, 0, sizeof(m_mask));
        m_bounds[0] = _mm_set1_ps(64.0f);
        m_bounds[1] = _mm_set1_ps(128.0f);
        m_bounds[2] = _mm_set1_ps(65534.0f);
    }

    __m128 m_bounds[3];
    unsigned short m_mask[0x4000];
};

class ReceiverMaskCuller
{
 public:
    ReceiverMaskCuller();

 private:
    Matrix4x4 m_worldToLight;
    Matrix4x4 m_lightToWorld;
    Matrix4x4 m_worldToMask;
    ReceiverMaskData m_data;
};

// src: PDB 1.10.155 0x1428a84c0 (Umbra::ReceiverMaskCuller::ReceiverMaskCuller)
ReceiverMaskCuller::ReceiverMaskCuller()
{
}
}
}   // namespace f4m_1428a84c0

// @f4 0x1428a8560
namespace f4m_1428a8560 {
namespace Umbra {

class QueryContext;
class IndexList;

// src: reasoned
class Vector3 {
public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

// src: reasoned
class AABB {
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    Vector3 m_min;
    Vector3 m_max;
};

// src: PDB 1.10.155
class SceneBounds {
public:
    SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    void FUN_1428b0330(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    AABB m_bounds;  // src: reasoned
};

SceneBounds::SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count)
{
    FUN_1428b0330(ctx, list, points, count);
}

}
}   // namespace f4m_1428a8560

// @f4 0x1428a85b0
namespace f4m_1428a85b0 {
void FUN_1428a8ee0(char* a, char* b);

// Runs FUN_1428a8ee0 on the 16-aligned buffers.
char* FUN_1428a85b0(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428a8ee0(a, b);
    return first;
}
}   // namespace f4m_1428a85b0

// @f4 0x1428a85f0
namespace f4m_1428a85f0 {
namespace Umbra
{
class ImpShadowCullerExt;
void FUN_1428a79b0(ImpShadowCullerExt* imp);

class ImpShadowCullerExt
{
public:
    ImpShadowCullerExt()
    {
        FUN_1428a79b0(this);
    }
};

class ShadowCullerExt
{
public:
    ShadowCullerExt();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a85f0 (Umbra::ShadowCullerExt::ShadowCullerExt)
ShadowCullerExt::ShadowCullerExt()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpShadowCullerExt;
}
}
}   // namespace f4m_1428a85f0

// @f4 0x1428a8660
namespace f4m_1428a8660 {
void UmbraMatrix4x4SetIdentity(float* matrix);

struct UmbraVector3
{
    float x;
    float y;
    float z;
};

struct SlotPair
{
    void* first;
    void* second;
};

struct UmbraTransformState
{
    float worldToCamera[16];
    float cameraToClip[16];
    SlotPair slots[22];
    uint8_t unk1E0[0x2c0];
    void* unk4A0;
    uint32_t unk4A8;
    uint8_t unk4AC[0xc4];
    void* unk570;
    void* unk578;

    void FUN_1428fc930(void* source, const UmbraVector3& scale, int a, int b, int c);
    UmbraTransformState* FUN_1428a8660(void* source, float scale, int a, int b, int c);
};

UmbraTransformState* UmbraTransformState::FUN_1428a8660(void* source, float scale, int a, int b, int c)
{
    UmbraMatrix4x4SetIdentity(worldToCamera);
    UmbraMatrix4x4SetIdentity(cameraToClip);
    int remaining = 21;
    int i = 0;
    do
    {
        slots[i].first = 0;
        slots[i].second = 0;
        ++i;
    } while (--remaining >= 0);
    unk4A0 = 0;
    unk4A8 = 0;
    unk570 = 0;
    unk578 = 0;
    UmbraVector3 extent;
    extent.x = scale;
    extent.y = scale;
    extent.z = scale;
    FUN_1428fc930(source, extent, a, b, c);
    return this;
}
}   // namespace f4m_1428a8660

// @f4 0x1428a8720
namespace f4m_1428a8720 {
// src: PC_PDB_2019 0x1428a8720 (declaration types; members are read and written at byte offsets)

void FUN_1428f98f0(uint8_t*);

uint64_t FUN_1428a8720(uint64_t a0)
{
    uint64_t v0;
    uint32_t v1;
    FUN_1428f98f0((uint8_t*)a0);
    FUN_1428f98f0((uint8_t*)(a0 + (uint64_t)0x40));
    v1 = 0x15;
    v0 = (a0 + (uint64_t)0x88);
    do {
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 - 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)v0) = (uint64_t)0;
        v0 = (v0 + (uint64_t)0x10);
        v1 = (v1 - 1);
    } while (((int32_t)v1 >= 0));
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x4a0) = (uint64_t)0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x4a8))[0] = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x570) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x578) = (uint64_t)0;
    return a0;
}
}   // namespace f4m_1428a8720

// @f4 0x1428a8850
namespace f4m_1428a8850 {
// Same code as 0x140185cb0 (matched). Original name unknown.

struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1428a8850(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_1428a8850

// @f4 0x1428a8930
namespace f4m_1428a8930 {
void* FUN_1428a8930(void* ptr)
{
    if (ptr != 0)
    {
        uint64_t* aligned = (uint64_t*)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
        if (aligned != 0)
        {
            aligned[0] = 0;
            aligned[1] = 0;
            aligned[2] = 0;
            aligned[3] = 0;
            aligned[4] = 0;
            aligned[5] = 0;
            aligned[6] = 0;
            aligned[7] = 0;
        }
    }
    return ptr;
}
}   // namespace f4m_1428a8930

// @f4 0x1428a8970
namespace f4m_1428a8970 {
// Does nothing (an empty override or callback).
void FUN_1428a8970()
{
}
}   // namespace f4m_1428a8970

// @f4 0x1428a8980
namespace f4m_1428a8980 {
// Does nothing (an empty override or callback).
void FUN_1428a8980()
{
}
}   // namespace f4m_1428a8980

// @f4 0x1428a8990
namespace f4m_1428a8990 {
// Does nothing (an empty override or callback).
void FUN_1428a8990()
{
}
}   // namespace f4m_1428a8990

// @f4 0x1428a89a0
namespace f4m_1428a89a0 {
// Does nothing (an empty override or callback).
void FUN_1428a89a0()
{
}
}   // namespace f4m_1428a89a0

// @f4 0x1428a89b0
namespace f4m_1428a89b0 {
// Does nothing (an empty override or callback).
void FUN_1428a89b0()
{
}
}   // namespace f4m_1428a89b0

// @f4 0x1428a89c0
namespace f4m_1428a89c0 {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class DepthFirstRegionFinder
{
 public:
    ~DepthFirstRegionFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[8];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad80[0x13938 - 0x80];
    int* m_stack;
};

// src: PDB 1.10.155 0x1428a89c0 (Umbra::DepthFirstRegionFinder::~DepthFirstRegionFinder)
DepthFirstRegionFinder::~DepthFirstRegionFinder()
{
    if (m_stack)
        m_query->getAllocator()->deallocate((char*)m_stack - 16);
}
}
}   // namespace f4m_1428a89c0

// @f4 0x1428a8a10
namespace f4m_1428a8a10 {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder
{
 public:
    ~LineSegmentFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x1428a8a10 (Umbra::LineSegmentFinder::~LineSegmentFinder)
LineSegmentFinder::~LineSegmentFinder()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace f4m_1428a8a10

// @f4 0x1428a8a70
namespace f4m_1428a8a70 {
// Does nothing (an empty override or callback).
void FUN_1428a8a70()
{
}
}   // namespace f4m_1428a8a70

// @f4 0x1428a8a80
namespace f4m_1428a8a80 {
extern "C" void FUN_1429036e0(void* self, void* ptr);

struct FUN_1428a8a80_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void FUN_1428a8a80(FUN_1428a8a80_Struct* self)
{
    void* p28 = self->unk28;
    if (p28 != nullptr) {
        FUN_1429036e0(reinterpret_cast<uint8_t*>(self->unk00) + 8, p28);
    }
    void* p08 = self->unk08;
    if (p08 != nullptr) {
        uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p08) - 4);
        void* adjusted = reinterpret_cast<uint8_t*>(p08) - offset;
        FUN_1429036e0(reinterpret_cast<uint8_t*>(self->unk00) + 8, adjusted);
    }
}
}   // namespace f4m_1428a8a80

// @f4 0x1428a8ad0
namespace f4m_1428a8ad0 {
// The object whose 32-bit value at +4 is written back.
struct Target_1428a8ad0
{
	unsigned int m_first;  // 00
	unsigned int m_value;  // 04
};

// A pending write: the target and the value to give it.
struct PendingValue_1428a8ad0
{
	Target_1428a8ad0* m_target;  // 00
	unsigned int m_value;        // 08

	void FUN_1428a8ad0();
};

// Writes the value into the target, when there is one.
void PendingValue_1428a8ad0::FUN_1428a8ad0()
{
	if (m_target)
		m_target->m_value = m_value;
}
}   // namespace f4m_1428a8ad0

// @f4 0x1428a8ae0
namespace f4m_1428a8ae0 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* FUN_1428a8ae0(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_1428a8ae0

// @f4 0x1428a8b10
namespace f4m_1428a8b10 {
extern "C" void FUN_1428a8b90(void* dst, void* src);

extern "C" void* FUN_1428a8b10(void* self, void* src)
{
    void* dst = self;
    void* alignedSrc;
    if (src == nullptr) {
        alignedSrc = nullptr;
    } else {
        alignedSrc = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(src) + 3) & ~static_cast<uintptr_t>(3));
    }
    void* alignedDst = nullptr;
    if (dst != nullptr) {
        alignedDst = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(dst) + 3) & ~static_cast<uintptr_t>(3));
    }
    FUN_1428a8b90(alignedDst, alignedSrc);
    return dst;
}
}   // namespace f4m_1428a8b10

// @f4 0x1428a8b90
namespace f4m_1428a8b90 {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = (float*)m;
        const float* s = (const float*)o.m;
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other);

 private:
    Matrix4x4 m_cameraToClip;
    Vector4 m_userPlanes[16];
    Vector3 m_position;
    int m_numUserPlanes;
    int m_depthRange;
    Matrix4x4 m_worldToCamera;
    Vector3 m_dof;
    Vector3 m_up;
    float m_near;
    float m_far;
    bool m_valid;
};

// src: PDB 1.10.155 0x1428a8b90 (Umbra::ImpCameraTransform::operator=)
ImpCameraTransform& ImpCameraTransform::operator=(const ImpCameraTransform& other)
{
    m_cameraToClip = other.m_cameraToClip;
    for (int i = 0; i < 16; i++)
        m_userPlanes[i] = other.m_userPlanes[i];
    m_position = other.m_position;
    m_numUserPlanes = other.m_numUserPlanes;
    m_depthRange = other.m_depthRange;
    m_worldToCamera = other.m_worldToCamera;
    m_dof = other.m_dof;
    m_up = other.m_up;
    m_near = other.m_near;
    m_far = other.m_far;
    m_valid = other.m_valid;
    return *this;
}
}
}   // namespace f4m_1428a8b90

// @f4 0x1428a8d70
namespace f4m_1428a8d70 {
struct RenderStateBlock
{
    RenderStateBlock& operator=(const RenderStateBlock& other);

    unsigned char m_data[0x590];
};

namespace Umbra
{
class ImpOcclusionBuffer
{
 public:
    ImpOcclusionBuffer& operator=(const ImpOcclusionBuffer& other);

 private:
    RenderStateBlock m_transformer;
    void* m_buffer;
    bool m_valid;
    int m_depth;
    __m128 m_storage[0x400];
};

// src: PDB 1.10.155 0x1428a8d70 (Umbra::ImpOcclusionBuffer::operator=); the Transformer copy at +0 is the folded
// function the shared map names RenderStateBlock::operator=
ImpOcclusionBuffer& ImpOcclusionBuffer::operator=(const ImpOcclusionBuffer& other)
{
    m_valid = other.m_valid;
    m_transformer = other.m_transformer;
    m_buffer = 0;
    m_depth = other.m_depth;
    if (other.m_buffer)
    {
        m_buffer = m_storage;
        memcpy(m_buffer, other.m_buffer, sizeof(m_storage));
    }
    return *this;
}
}
}   // namespace f4m_1428a8d70

// @f4 0x1428a8e60
namespace f4m_1428a8e60 {
namespace Umbra
{
class ImpCameraTransform
{
 public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other)
    {
        return FUN_1428a8b90(other);
    }

    ImpCameraTransform& FUN_1428a8b90(const ImpCameraTransform& other);
};

class CameraTransform
{
 public:
    CameraTransform& operator=(const CameraTransform& other)
    {
        const ImpCameraTransform* source = !&other ? 0 : (const ImpCameraTransform*)(((uintptr_t)&other + 3) & ~(uintptr_t)3);
        ImpCameraTransform* imp = !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
        *imp = *source;
        return *this;
    }

 private:
    unsigned char m_mem[0x1d0];
};

class ImpReceiverMaskBuffer
{
 public:
    ImpReceiverMaskBuffer& operator=(const ImpReceiverMaskBuffer& other);

 private:
    unsigned short m_mask[0x4000];
    CameraTransform m_camera;
};

// src: PDB 1.10.155 0x1428a8e60 (Umbra::ImpReceiverMaskBuffer::operator=)
ImpReceiverMaskBuffer& ImpReceiverMaskBuffer::operator=(const ImpReceiverMaskBuffer& other)
{
    for (int i = 0; i < 0x4000; i++)
        m_mask[i] = other.m_mask[i];
    m_camera = other.m_camera;
    return *this;
}
}
}   // namespace f4m_1428a8e60

// @f4 0x1428a8ee0
namespace f4m_1428a8ee0 {
extern "C" void FUN_1428a9360(void* self, void* other);
extern "C" void* FUN_1428a9580(void* self, const void* other);

struct Cls_1428a8ee0 {
    uint8_t unk00[0x80f0];
    uint8_t unk80f0[0x10];
    uint8_t unk8100[0x10];
    uint8_t unk8110[0x590];
    uint8_t unk86a0[0x10];
    uint8_t unk86b0[0x8];
    uint8_t unk86b8[0x4];
    uint8_t unk86bc[0x4];
    uint8_t unk86c0[0x10];
    uint8_t unk86d0[0x2c80];
    uint32_t unk_b350;
};

extern "C" Cls_1428a8ee0* FUN_1428a8ee0(Cls_1428a8ee0* self, Cls_1428a8ee0* other)
{
    FUN_1428a9360(self, other);
    *reinterpret_cast<__m128*>(self->unk80f0) = *reinterpret_cast<__m128*>(other->unk80f0);
    *reinterpret_cast<__m128*>(self->unk8100) = *reinterpret_cast<__m128*>(other->unk8100);
    FUN_1428a9580(self->unk8110, other->unk8110);
    *reinterpret_cast<uint32_t*>(self->unk86a0) = *reinterpret_cast<uint32_t*>(other->unk86a0);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 4) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 4);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 8) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 8);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 0xc) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 0xc);
    *reinterpret_cast<uint32_t*>(self->unk86b0) = *reinterpret_cast<uint32_t*>(other->unk86b0);
    *reinterpret_cast<uint32_t*>(self->unk86b0 + 4) = *reinterpret_cast<uint32_t*>(other->unk86b0 + 4);
    self->unk86b8[0] = other->unk86b8[0];
    self->unk86b8[1] = other->unk86b8[1];
    self->unk86b8[2] = other->unk86b8[2];
    *reinterpret_cast<uint32_t*>(self->unk86bc) = *reinterpret_cast<uint32_t*>(other->unk86bc);
    *reinterpret_cast<uint32_t*>(self->unk86c0) = *reinterpret_cast<uint32_t*>(other->unk86c0);
    uint8_t* dst = self->unk86d0;
    ptrdiff_t delta = reinterpret_cast<uint8_t*>(other) - reinterpret_cast<uint8_t*>(self);
    for (int i = 0; i < 8; ++i) {
        FUN_1428a9580(dst, dst + delta);
        dst += 0x590;
    }
    self->unk_b350 = other->unk_b350;
    return self;
}
}   // namespace f4m_1428a8ee0
