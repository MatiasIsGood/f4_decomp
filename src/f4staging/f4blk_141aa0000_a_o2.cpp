// src/f4staging/f4blk_141aa0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141aaa050
namespace f4m_141aaa050 {
// src: PC_PDB_2019 0x141aaa050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e06610[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplaySemiCircle
{
public:
    hkDisplaySemiCircle();

    void* vtable00;
    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t unk60;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_normal;   // 70 hkVector4f
    struct { __m128 unk00; } m_perp;   // 80 hkVector4f
    struct { __m128 unk00; } m_center;   // 90 hkVector4f
    float m_thetaMin;   // A0
    float m_thetaMax;   // A4
    float m_radius;   // A8
    int m_numSegments;   // AC
};

hkDisplaySemiCircle::hkDisplaySemiCircle()
{
    unk08 = (uint32_t)0xffff0001;
    unk60 = (uint32_t)0x5;
    unk10 = 0;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_normal.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e06610;
    m_thetaMin = 0.0f;
    m_thetaMax = 0.0f;
    m_radius = 0.0f;
    m_numSegments = 0;
    m_center.unk00 = _mm_setzero_ps();
    m_perp.unk00 = _mm_setzero_ps();
}
}   // namespace f4m_141aaa050

// @f4 0x141aaa3b0
namespace f4m_141aaa3b0 {
// src: PC_PDB_2019 0x141aaa3b0
//
// Returns the semi-circle's normal vector.

class hkVector4f {
public:
    __m128 m_quad;   // +0x00
};

class hkDisplaySemiCircle {
public:
    unsigned char pad_0000[0x70];
    hkVector4f m_normal;   // +0x70

    hkVector4f getNormal() const;
};

hkVector4f hkDisplaySemiCircle::getNormal() const
{
    return m_normal;
}
}   // namespace f4m_141aaa3b0

// @f4 0x141aaa3d0
namespace f4m_141aaa3d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 values;
};

class hkDisplaySemiCircle
{
    uint8_t unknown000[0x70];
    uint8_t unknown070[0x20];
    hkVector4f center;
    uint8_t unknown0a0[0x10];
public:
    hkVector4f FUN_141aaa3d0();
};

hkVector4f hkDisplaySemiCircle::FUN_141aaa3d0()
{
    return center;
}
}   // namespace f4m_141aaa3d0

// @f4 0x141aaa3f0
namespace f4m_141aaa3f0 {
// A 16-byte vector, 16-byte aligned like the engine's SSE values.
struct Vec16
{
    __m128 Value;
};

// An object that keeps a vector in its tail.
class VecHolder
{
public:
    Vec16* FUN_141aaa3f0(Vec16* out);

private:
    unsigned char Header[0x80];     // 0x00
    Vec16 Value;                    // 0x80
};

// src: PC_PDB_2019 0x141aaa3f0
Vec16* VecHolder::FUN_141aaa3f0(Vec16* out)
{
    *out = Value;
    return out;
}
}   // namespace f4m_141aaa3f0

// @f4 0x141aaa410
namespace f4m_141aaa410 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    float ma0; // +0xa0
};


float FUN_141aaa410(Object* apArg1)
{
    return apArg1->ma0;
}
}   // namespace f4m_141aaa410

// @f4 0x141aaa420
namespace f4m_141aaa420 {
struct Object;

struct Object
{
    uint8_t pad0[0xa4];
    float ma4; // +0xa4
};


float FUN_141aaa420(Object* apArg1)
{
    return apArg1->ma4;
}
}   // namespace f4m_141aaa420

// @f4 0x141aaa430
namespace f4m_141aaa430 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    float ma8; // +0xa8
};


float FUN_141aaa430(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_141aaa430

// @f4 0x141aaa440
namespace f4m_141aaa440 {
struct Record_141aaa440
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned int unka8;
    int value;
};
int FUN_141aaa440(const Record_141aaa440* record)
{
    return record->value;
}
}   // namespace f4m_141aaa440

// @f4 0x141aaa450
namespace f4m_141aaa450 {
// src: PC_PDB_2019 0x141aaa450

extern "C" unsigned char DAT_14382a4d0[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hkContainerHeapAllocator {};

class hkVector4f {
public:
    __m128 m_quad;
    void setRotatedDir(const class hkMatrix3f& r, const hkVector4f& v);
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern "C" void FUN_1416a38f0(hkMatrix3f* mat, const hkVector4f& axis, float angle);

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDisplaySemiCircle {
protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut);

    unsigned char m_f00[0x70];
    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSteps;
};

void hkDisplaySemiCircle::generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& pointsOut) {
    float step = (m_thetaMax - m_thetaMin) / (float)m_numSteps;
    hkMatrix3f mat;
    FUN_1416a38f0(&mat, m_normal, m_thetaMin);

    hkVector4f cur;
    __m128 rad = _mm_set1_ps(m_radius);
    cur.m_quad = _mm_mul_ps(rad, m_perp.m_quad);
    cur.setRotatedDir(mat, cur);
    cur.m_quad = _mm_add_ps(cur.m_quad, m_center.m_quad);

    FUN_1416a38f0(&mat, m_normal, step);

    int n = m_numSteps + 2;
    int cap = pointsOut.m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int newCap = n;
        if (n < cap * 2) {
            newCap = cap * 2;
        }
        hkArrayUtil::_reserve(*(hkMemoryAllocator*)DAT_14382a4d0, &pointsOut, newCap, 0x10);
    }
    pointsOut.m_size = n;
    pointsOut.m_data[0].m_quad = cur.m_quad;

    for (int i = 0; i <= m_numSteps; ++i) {
        hkVector4f tmp;
        tmp.m_quad = _mm_sub_ps(cur.m_quad, m_center.m_quad);
        tmp.setRotatedDir(mat, tmp);
        tmp.m_quad = _mm_add_ps(tmp.m_quad, m_center.m_quad);
        pointsOut.m_data[i + 1].m_quad = tmp.m_quad;
        cur.m_quad = tmp.m_quad;
    }
}
}   // namespace f4m_141aaa450

// @f4 0x141aaa5d0
namespace f4m_141aaa5d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141aaa5d0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aaa5d0

// @f4 0x141aaa620
namespace f4m_141aaa620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_141aaa620(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aaa620

// @f4 0x141aaa790
namespace f4m_141aaa790 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x58];
    unsigned char m70; // +0x70
    uint8_t pad71[0xf];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    unsigned char ma0; // +0xa0
};

extern int DAT_145b02960;
extern unsigned char DAT_142c68178[];
void FUN_141833c70(void*, void*, void*, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_141aaa790(Object4* apArg1)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02960);
    Object3* result2 = (Object3*)result->m58->vf1(0x30);
    Object3* value3;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142c68178;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    }
    else
    {
        value3 = 0;
    }
    apArg1->m10 = value3;
    FUN_141833c70(&apArg1->m70, &apArg1->m90, &apArg1->m80, &apArg1->ma0, value3);
}
}   // namespace f4m_141aaa790

// @f4 0x141aaaa60
namespace f4m_141aaaa60 {
struct UnkContainer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* field70;
};

void** FUN_141aaaa60(UnkContainer* p) { return &p->field70; }
}   // namespace f4m_141aaaa60

// @f4 0x141aaaa70
namespace f4m_141aaaa70 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


void* FUN_141aaaa70(Object* apArg1)
{
    return &apArg1->m80;
}
}   // namespace f4m_141aaaa70

// @f4 0x141aaaa80
namespace f4m_141aaaa80 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* FUN_141aaaa80(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace f4m_141aaaa80

// @f4 0x141aaaa90
namespace f4m_141aaaa90 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};


void* FUN_141aaaa90(Object* apArg1)
{
    return &apArg1->ma0;
}
}   // namespace f4m_141aaaa90

// @f4 0x141aaaaa0
namespace f4m_141aaaaa0 {
void FUN_141927fd0();

void FUN_141aaaaa0(void)
{
    FUN_141927fd0();
    return;
}
}   // namespace f4m_141aaaaa0

// @f4 0x141aaaab0
namespace f4m_141aaaab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141aaaab0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aaaab0

// @f4 0x141aaab00
namespace f4m_141aaab00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141927fd0(void* self);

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

hkObj* target_141aaab00(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aaab00

// @f4 0x141aaabd0
namespace f4m_141aaabd0 {
extern "C" {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
}

typedef volatile long hkInterlockedLong;

struct hkVector4f {
    __m128 m;
};

class hkQuaternionf {
public:
    float x, y, z, w;
};

class hkMatrix4f {
public:
    hkVector4f m_col[4];
};

struct hkRotationf {
    hkVector4f m_col[3];
    void set(const hkQuaternionf& q);
};

template <class T>
struct hkMatrixDecompositionImpl {
    struct Decomposition {
        hkVector4f m_translation;
        hkQuaternionf m_rotation;
        hkVector4f m_scale;
    };
    static void decomposeMatrix(const hkMatrix4f& matrix, Decomposition& decomp);
};

struct hkTransformf {
    hkVector4f m_col[4];
};

struct hkReferencedObject {
    virtual void dummy();
    unsigned short m_count;
    unsigned short m_flags;
};

class hkMeshBody : public hkReferencedObject {
public:
    virtual void func0() = 0;
    virtual void func1() = 0;
    virtual void func2() = 0;
    virtual void func3() = 0;
    virtual void getTransform(hkMatrix4f& matrix) = 0;
};

template <class T>
struct hkRefPtr {
    hkRefPtr() : m_p(0) {}
    hkRefPtr(T* p) { assign(p); }
    void assign(T* p) {
        if (p && p->m_flags) {
            hkInterlockedLong* ref = reinterpret_cast<hkInterlockedLong*>(&p->m_count);
            for (;;) {
                long oldValue = *ref;
                long delta = (oldValue + 1L) ^ oldValue;
                long newValue = oldValue ^ (delta & 0xffffL);
                if (_InterlockedCompareExchange(ref, newValue, oldValue) == oldValue)
                    break;
            }
        }
        m_p = p;
    }
    T* m_p;
};

struct hkArrayChar {
    void* m_data;
    unsigned int m_size;
    unsigned int m_capacityAndFlags;
    hkArrayChar() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000u) {}
};

class hkDisplayGeometry {
public:
    hkDisplayGeometry() {
        m_field8 = 0xffff0001u;
        m_field60 = 0xb;
        m_field10 = 0;
        m_transform.m_col[0].m = DAT_143828620;
        m_transform.m_col[1].m = DAT_143828630;
        m_transform.m_col[2].m = DAT_143828640;
        m_transform.m_col[3].m = _mm_setzero_ps();
    }
    virtual void dummyGeo();

    unsigned int m_field8;
    char m_pad0c[4];
    void* m_field10;
    char m_pad18[8];
    hkTransformf m_transform;
    unsigned int m_field60;
    char m_pad64[12];
};

class hkDisplayMesh : public hkDisplayGeometry {
public:
    hkDisplayMesh(hkMeshBody* mesh);

    hkRefPtr<hkMeshBody> m_mesh;
    hkArrayChar m_meshAsTagfile;
};

struct LocalFrame {
    hkRotationf rotation;
    char pad1[0x10];
    hkMatrix4f matrix;
    hkMatrixDecompositionImpl<float>::Decomposition decomp;
    char padTail[0xc0];
};

// src: PC_PDB_2019 0x141aaabd0
hkDisplayMesh::hkDisplayMesh(hkMeshBody* mesh)
    : m_mesh(mesh)
{
    LocalFrame frame;
    mesh->getTransform(frame.matrix);

    hkMatrixDecompositionImpl<float>::decomposeMatrix(frame.matrix, frame.decomp);

    frame.rotation.set(frame.decomp.m_rotation);

    __m128 r0 = frame.rotation.m_col[0].m;
    __m128 r1 = frame.rotation.m_col[1].m;
    m_transform.m_col[0].m = r0;
    m_transform.m_col[1].m = r1;
    __m128 r2 = frame.rotation.m_col[2].m;
    __m128 t = frame.decomp.m_translation.m;
    m_transform.m_col[2].m = r2;
    m_transform.m_col[3].m = t;
}
}   // namespace f4m_141aaabd0

// @f4 0x141aaacf0
namespace f4m_141aaacf0 {
// Empty stub: returns immediately without touching any state.
void FUN_141aaacf0() {
}
}   // namespace f4m_141aaacf0

// @f4 0x141aaad00
namespace f4m_141aaad00 {
// Empty stub: returns immediately without touching any state.
void FUN_141aaad00() {
}
}   // namespace f4m_141aaad00

// @f4 0x141aaae70
namespace f4m_141aaae70 {
class Object_141aaae70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141aaae70 DAT_14382a4d0;

struct ByteBuffer_141aaae70 {
    uint8_t unk00[0x78];
    void* data;
    uint32_t field80;
    int32_t count;
};

void FUN_141aaae70(ByteBuffer_141aaae70* buffer)
{
    int32_t count = buffer->count;
    buffer->field80 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object_141aaae70* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141aaae70

// @f4 0x141aaaef0
namespace f4m_141aaaef0 {
struct Record_141aaaef0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    int value;
};
int FUN_141aaaef0(const Record_141aaaef0* record)
{
    return record->value;
}
}   // namespace f4m_141aaaef0

// @f4 0x141aaaf00
namespace f4m_141aaaf00 {
// Stand-in for the class that owns FUN_141aaaf00; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk142325120 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* FUN_141aaaf00();
};

// Returns the pointer stored at offset 0x78.
void* Unk142325120::FUN_141aaaf00()
{
    return unk78;
}
}   // namespace f4m_141aaaf00

// @f4 0x141aaaf10
namespace f4m_141aaaf10 {
class Object_141aaae70;

struct PtrArray_141aaaf10 {
    void** items;                       
    int32_t size;                       
    uint32_t sizeAndFlags;              
};

struct Intermediate_141aaaf10 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void* unk30(void* key);
};

struct Dispatcher_141aaaf10 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual Intermediate_141aaaf10* unk30(void* key);
};

struct FlagResult_141aaaf10 {
    uint8_t flag;                       
};

struct FactoryOwner_141aaaf10 {
    virtual void unk00();
    virtual void* unk08(int type);
};

struct ThreadContext_141aaaf10 {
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
    FactoryOwner_141aaaf10* factoryOwner; 
};

extern Dispatcher_141aaaf10* DAT_145b02b90;
extern uint8_t DAT_145b0ce90;
extern uint32_t DAT_145b02960;
extern Object_141aaae70 DAT_14382a4d0;

FlagResult_141aaaf10* FUN_1414ff470(void* config, void* out, void* result);
void* FUN_141aaabd0(void* factory, void* key);
void FUN_1414d7200(void*,void*,int);

void FUN_141aaaf10(void* unused, void* key, PtrArray_141aaaf10* array)
{
    FlagResult_141aaaf10 local;
    void* created;

    Dispatcher_141aaaf10* dispatcher = DAT_145b02b90;
    Intermediate_141aaaf10* intermediate = dispatcher->unk30(key);
    void* result = intermediate->unk30(key);
    FlagResult_141aaaf10* flagResult = FUN_1414ff470(&DAT_145b0ce90, &local, result);

    if (flagResult->flag)
    {
        ThreadContext_141aaaf10* context = (ThreadContext_141aaaf10*)TlsGetValue(DAT_145b02960);
        void* factory = context->factoryOwner->unk08(0x90);
        if (factory != 0)
            created = FUN_141aaabd0(factory, key);
        else
            created = 0;

        if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, (void*)array, 8);

        array->items[array->size] = created;
        ++array->size;
    }
}
}   // namespace f4m_141aaaf10
