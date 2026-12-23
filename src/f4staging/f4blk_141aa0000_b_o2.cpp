// src/f4staging/f4blk_141aa0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141aab010
namespace f4m_141aab010 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141aab010 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141aab010();
};

hkRefPtr_141aab010::~hkRefPtr_141aab010() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141aab010

// @f4 0x141aab110
namespace f4m_141aab110 {
extern uint32_t DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkDisplayMesh : public hkReferencedObject {
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141aab110
void hkDisplayMesh::operator delete(void* p, unsigned __int64 nbytes) {
    hkDisplayMesh* obj = static_cast<hkDisplayMesh*>(p);
    uint16_t memSize = obj->m_memSizeAndFlags;
    unsigned __int64 size = nbytes;
    if (memSize != 0xffff) {
        size = memSize;
    }
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    router->m_heap->blockFree(obj, static_cast<int>(size));
}
}   // namespace f4m_141aab110

// @f4 0x141aab170
namespace f4m_141aab170 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141aab070(void* self);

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

hkObj* target_141aab170(hkObj* self, uint32_t flags) {
    FUN_141aab070(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aab170

// @f4 0x141aab1e0
namespace f4m_141aab1e0 {
extern unsigned char DAT_145b0c800[];

void* FUN_141aab1e0()
{
    return DAT_145b0c800;
}
}   // namespace f4m_141aab1e0

// @f4 0x141aab1f0
namespace f4m_141aab1f0 {
void FUN_141ac25c0(void* object);

void FUN_141aab1f0(void* object)
{
    if (object != 0)
        FUN_141ac25c0(object);
}
}   // namespace f4m_141aab1f0

// @f4 0x141aab210
namespace f4m_141aab210 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141aab210(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141aab210

// @f4 0x141aab220
namespace f4m_141aab220 {
// src: REASONED 0x141aab220
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshBody
{
public:
	hkMemoryMeshBody(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshBody()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshBody obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141aab220

// @f4 0x141aab250
namespace f4m_141aab250 {
extern void* DAT_142dd50d8;
extern void* DAT_142e068d0;
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

union VtableSlot_141aab250
{
    void* base;
    void* derived;
};

struct DisplayBox_141aab250
{
    VtableSlot_141aab250 vtbl;
    uint32_t flags;
    uint8_t unk0c[4];
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec20;
    __m128 vec30;
    __m128 vec40;
    __m128 vec50;
    uint32_t kind;
    uint8_t unk64[0xc];
    float extents[4];
};

DisplayBox_141aab250* FUN_141aab250(DisplayBox_141aab250* self, const float* extents)
{
    self->flags = 0xffff0001u;
    self->unk10 = 0;
    self->kind = 2;
    self->vtbl.base = &DAT_142dd50d8;
    void* derivedVtable = &DAT_142e068d0;
    self->vec20 = DAT_143828620;
    self->vec30 = DAT_143828630;
    (&self->vec40)[0] = DAT_143828640;
    self->vec50 = _mm_setzero_ps();
    self->vtbl.derived = derivedVtable;
    DisplayBox_141aab250* result = self;
    _mm_storeu_ps(self->extents, _mm_load_ps(extents));
    _mm_store_ps(self->extents, _mm_load_ps(extents));
    return result;
}
}   // namespace f4m_141aab250

// @f4 0x141aab2c0
namespace f4m_141aab2c0 {
// src: PC_PDB_2019 0x141aab2c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142dd50d8[];
extern char DAT_142e068d0[];

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

class hkDisplayBox
{
public:
    hkDisplayBox();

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
    struct { __m128 unk00; } m_halfExtents;   // 70 hkVector4f
};

hkDisplayBox::hkDisplayBox()
{
    unk08 = (uint32_t)0xffff0001;
    unk10 = 0;
    unk60 = (uint32_t)0x2;
    ((void**)this)[0] = (void*)DAT_142dd50d8;
    unk20 = DAT_143828620;
    unk30 = DAT_143828630;
    unk40 = DAT_143828640;
    unk50 = _mm_setzero_ps();
    m_halfExtents.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = (void*)DAT_142e068d0;
}
}   // namespace f4m_141aab2c0

// @f4 0x141aab320
namespace f4m_141aab320 {
struct Matrix4_141aab320 {
    __m128 row0;   
    __m128 row1;   
    __m128 row2;   
    __m128 row3;   
};

struct Target_141aab320 {
    uint8_t unk00[0x20];       
    __m128 field20;            
    __m128 field30;            
    __m128 field40;            
    __m128 field50;            
    uint8_t unk60[0x10];       
    __m128 field70;            
};

void FUN_141aab320(Target_141aab320* target, const __m128* value, const Matrix4_141aab320* matrix)
{
    target->field70 = *value;
    target->field20 = matrix->row0;
    target->field30 = matrix->row1;
    target->field40 = matrix->row2;
    target->field50 = matrix->row3;
}
}   // namespace f4m_141aab320

// @f4 0x141aabc50
namespace f4m_141aabc50 {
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

void FUN_141aabc50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aabc50

// @f4 0x141aabca0
namespace f4m_141aabca0 {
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

hkObj* target_141aabca0(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aabca0

// @f4 0x141aabd00
namespace f4m_141aabd00 {
struct hkDisplayCylinder;
struct Object2;
struct Object3;

struct hkDisplayCylinder
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m60; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern unsigned char DAT_142dd50d8[];
extern unsigned char DAT_142e06a08[];

hkDisplayCylinder* FUN_141aabd00(hkDisplayCylinder* apThis, Object2* top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m8 = 0xffff0001;
    apThis->m10 = 0;
    apThis->m60 = 9;
    (&apThis->m0)[0] = DAT_142dd50d8;
    apThis->m20 = DAT_143828620;
    apThis->m30 = DAT_143828630;
    apThis->m40 = DAT_143828640;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = DAT_142e06a08;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top->m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace f4m_141aabd00

// @f4 0x141aabd90
namespace f4m_141aabd90 {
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
    float m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
};

extern int DAT_145b02960;
extern unsigned char DAT_142c68178[];
void FUN_1418335c0(void*, void*, float, int, int, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_141aabd90(Object4* apArg1)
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
    int value4 = apArg1->m94;
    float value5 = apArg1->m90;
    apArg1->m10 = value3;
    FUN_1418335c0(&apArg1->m70, &apArg1->m80, value5, value4, apArg1->m98, value3);
}
}   // namespace f4m_141aabd90

// @f4 0x141aabe30
namespace f4m_141aabe30 {
// Empty stub: returns immediately without touching any state.
void FUN_141aabe30() {
}
}   // namespace f4m_141aabe30

// @f4 0x141aabe40
namespace f4m_141aabe40 {
void FUN_141927fd0();

void FUN_141aabe40(void)
{
    FUN_141927fd0();
    return;
}
}   // namespace f4m_141aabe40

// @f4 0x141aabe50
namespace f4m_141aabe50 {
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

void FUN_141aabe50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141aabe50

// @f4 0x141aabea0
namespace f4m_141aabea0 {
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

hkObj* target_141aabea0(hkObj* self, uint32_t flags) {
    FUN_141927fd0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141aabea0

// @f4 0x141aabf00
namespace f4m_141aabf00 {
// src: PC_PDB_2019 0x141aabf00
class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void setZero() { m_quad = _mm_setzero_ps(); }
};

extern hkVector4f DAT_143828620; // (1,0,0,0)
extern hkVector4f DAT_143828630; // (0,1,0,0)
extern hkVector4f DAT_143828640; // (0,0,1,0)

class hkRotationf
{
public:
    hkVector4f m_col0, m_col1, m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    void setIdentity()
    {
        m_rotation.m_col0 = DAT_143828620;
        m_rotation.m_col1 = DAT_143828630;
        m_rotation.m_col2 = DAT_143828640;
        m_translation.setZero();
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_header = 0xFFFF0001; }
    unsigned int m_header; // m_memSizeAndFlags / m_referenceCount
};

class hkGeometry;
enum hkDisplayGeometryType { HK_DISPLAY_TAPERED_CAPSULE = 10 };

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry(hkDisplayGeometryType type) : m_geometry(0), m_type(type) { m_transform.setIdentity(); }
    virtual ~hkDisplayGeometry();
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};

class hkDisplayTaperedCapsule : public hkDisplayGeometry
{
public:
    hkDisplayTaperedCapsule(const hkVector4f& top, const hkVector4f& bottom, float topRadius, float bottomRadius, int numSides, int numHeightSegments);
    virtual ~hkDisplayTaperedCapsule();
    hkVector4f m_top;
    hkVector4f m_bottom;
    float m_topRadius;
    float m_bottomRadius;
    int m_numSides;
    int m_numHeightSegments;
};

hkDisplayTaperedCapsule::hkDisplayTaperedCapsule(const hkVector4f& top, const hkVector4f& bottom, float topRadius, float bottomRadius, int numSides, int numHeightSegments)
    : hkDisplayGeometry(HK_DISPLAY_TAPERED_CAPSULE), m_numSides(numSides), m_numHeightSegments(numHeightSegments)
{
    m_top = top;
    m_bottom = bottom;
    m_topRadius = topRadius;
    m_bottomRadius = bottomRadius;
}
}   // namespace f4m_141aabf00

// @f4 0x141aabfa0
namespace f4m_141aabfa0 {
class hkDisplayTaperedCapsule;
class hkDisplayTaperedCapsule {
public:
    virtual void buildGeometry();
};

extern uint8_t DAT_142c68178;
extern uint8_t DAT_143828620;
extern uint32_t DAT_145b02960;
void FUN_141832690(uint8_t *, uint8_t *, float, float, int, int, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

struct ArrA_FUN_141aabfa0 {
    void *data;
    uint32_t size;
    uint32_t capacity;
    ArrA_FUN_141aabfa0() { data = 0; size = 0; capacity = 0x80000000; }
};

struct Base_FUN_141aabfa0 {
    const void *vtbl;
    uint32_t refs;
    Base_FUN_141aabfa0() { refs = 0xffff0001; vtbl = &DAT_142c68178; }
};

struct Obj_FUN_141aabfa0 : Base_FUN_141aabfa0 {
    ArrA_FUN_141aabfa0 a;
    ArrA_FUN_141aabfa0 b;
};

// src: PC_PDB_2019 0x141aabfa0
void hkDisplayTaperedCapsule::buildGeometry()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * v1;
    uint8_t *v2;

    v1 = TlsGetValue(DAT_145b02960);
    v2 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t))(**(int64_t **)((int64_t)v1 + 0x58) + 8))(*(int64_t **)((int64_t)v1 + 0x58),0x30);
    if (v2 != (uint8_t *)0x0) {
        new (v2) Obj_FUN_141aabfa0();
    }
    else {
        v2 = (uint8_t *)0x0;
    }
    *(uint8_t **)(self + 0x10) = v2;
    FUN_141832690 ((uint8_t *)(self + 0x70),(uint8_t *)(self + 0x80),*(float *)(self + 0x90), *(float *)(self + 0x94),*(int *)(self + 0x9c),*(int *)(self + 0x98), (uint8_t *)&DAT_143828620,v2);
    return;
}
}   // namespace f4m_141aabfa0
