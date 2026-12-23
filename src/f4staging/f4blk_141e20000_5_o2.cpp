// src/f4staging/f4blk_141e20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e25090
namespace f4m_141e25090 {
extern __m128 DAT_143828470;

struct RefCount_141e25090
{
    RefCount_141e25090() : value(0xffff0001) {}
    uint32_t value;
};

class ReferencedBase_141e25090
{
public:
    virtual void unk00() {}

    RefCount_141e25090 m_memSizeAndRefCount;
};

union ShapeHeader_141e25090
{
    uint64_t all;
    float values[2];
};

// src: RTTI
class hknpShape : public ReferencedBase_141e25090
{
public:
    hknpShape()
    {
        header.all = 0;
        properties = 0;
        userData = 0;
    }

    ShapeHeader_141e25090 header;
    uint64_t userData;
    uint64_t properties;
};

struct Bounds_141e25090
{
    __m128 m_min;
    __m128 m_max;
};

struct hknpShapeSignals_141e25090
{
    hknpShapeSignals_141e25090() : first(0), second(0) {}

    void* first;
    void* second;
};

// src: RTTI
class hknpDummyShape : public hknpShape
{
public:
    hknpDummyShape();

    Bounds_141e25090 m_aabb;
    hknpShapeSignals_141e25090 m_signals;
};

// src: PC_PDB_2019 0x141e25090
hknpDummyShape::hknpDummyShape()
{
    m_aabb.m_min = DAT_143828470;
    m_aabb.m_max = DAT_143828470;
    header.values[1] = 1.0f;
}
}   // namespace f4m_141e25090

// @f4 0x141e250e0
namespace f4m_141e250e0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* DAT_142e9b938[];
void FUN_1414d8550(Object* apThis);

Object* FUN_141e250e0(Object* apThis)
{
	FUN_1414d8550(apThis);
	apThis->pVtable = DAT_142e9b938;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141e250e0

// @f4 0x141e25120
namespace f4m_141e25120 {
extern uint8_t DAT_142e9b938[];

void FUN_14165bff0(void* member);
void FUN_1416a5580(void* member);
void FUN_1414d8570(void* self);

// The two-pointer tail of the shape, destroyed with the shape.
struct hknpDummyShapeTail {
    void* first;   // 0x50
    void* second;  // 0x58
};

struct hknpDummyShape {
    uint8_t unknown00[0x50];
    hknpDummyShapeTail tail;   // 0x50
};

// Destroys the shape's tail and then its base.  src: reasoned name (RTTI: hknpDummyShape)
void hknpDummyShape_dtor(hknpDummyShape* self)
{
    *(void**)self = DAT_142e9b938;
    FUN_14165bff0(&self->tail.second);
    FUN_1416a5580(&self->tail.second);
    FUN_1416a5580(&self->tail.first);
    FUN_1414d8570(self);
}
}   // namespace f4m_141e25120

// @f4 0x141e251c0
namespace f4m_141e251c0 {
struct hkVector4f { __m128 m_quad; };
struct hkAabb { hkVector4f m_min; hkVector4f m_max; };

extern "C" void FUN_141e25170(void* shape, const hkAabb& aabb);

class hknpDummyShape {
public:
    void setHalfExtents(const hkVector4f& halfExtents);
};

// src: PC_PDB_2019 0x141e251c0
void hknpDummyShape::setHalfExtents(const hkVector4f& halfExtents)
{
    hkAabb aabb;
    __m128 v = halfExtents.m_quad;
    aabb.m_max.m_quad = v;
    __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    aabb.m_min.m_quad = _mm_xor_ps(v, signs);
    FUN_141e25170(this, aabb);
}
}   // namespace f4m_141e251c0

// @f4 0x141e25250
namespace f4m_141e25250 {
void FUN_1417c3bd0(__int64, __int64);

float FUN_141e25250(__int64 obj, __int64 value, __int64 obj2)
{
    FUN_1417c3bd0(value, obj + 48);
    __m128 value2 = _mm_load_ss((float*)((char*)obj + 0x14));
    __m128 value3 = *(__m128*)obj2;
    __m128 value4 = _mm_shuffle_ps(value2, value2, 0);
    __m128 value5 = value4;
    __m128 value6 = _mm_sub_ps(value3, value4);
    __m128 value7 = _mm_add_ps(value5, *(__m128*)((char*)obj2 + 0x10));
    *(__m128*)obj2 = value6;
    *(__m128*)((char*)obj2 + 0x10) = value7;
    return (float)_mm_cvtss_f32(value7);
}
}   // namespace f4m_141e25250

// @f4 0x141e252a0
namespace f4m_141e252a0 {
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

void FUN_141e252a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e252a0

// @f4 0x141e252f0
namespace f4m_141e252f0 {
// src: PC_PDB_2019 0x141e252f0
// hknpDummyShape's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hknpDummyShape;

// The destructor, bound in the shared symbol map as a free function.
void hknpDummyShape_dtor(hknpDummyShape* apShape);

struct __declspec(novtable) hknpDummyShape : public hkReferencedObject
{
public:
    virtual ~hknpDummyShape();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpDummyShape) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141e252f0(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpDummyShape::FUN_141e252f0(unsigned int auiFlags)
{
    hknpDummyShape_dtor(this);
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141e252f0

// @f4 0x141e25350
namespace f4m_141e25350 {
// src: PC_PDB_2019 0x141e25350
// hknpDummyShape::getType - virtual slot 5; returns the hknpShapeType enum value 0x60.
int FUN_141e25350()
{
    return 0x60;
}
}   // namespace f4m_141e25350

// @f4 0x141e25360
namespace f4m_141e25360 {
// Empty stub: returns immediately without touching any state.
void FUN_141e25360() {
}
}   // namespace f4m_141e25360

// @f4 0x141e25370
namespace f4m_141e25370 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* FUN_141e25370(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141e25370

// @f4 0x141e25380
namespace f4m_141e25380 {
// hknpDummyShape::getType returns the shape type of a dummy shape.
// The type enumeration value for a dummy shape is 15.
extern "C" int FUN_141e25380(void* self)
{
    return 15;
}
}   // namespace f4m_141e25380

// @f4 0x141e25390
namespace f4m_141e25390 {
// Empty stub: returns immediately without touching any state.
void FUN_141e25390() {
}
}   // namespace f4m_141e25390

// @f4 0x141e253a0
namespace f4m_141e253a0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e253a0() {
}
}   // namespace f4m_141e253a0

// @f4 0x141e253b0
namespace f4m_141e253b0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e253b0() {
}
}   // namespace f4m_141e253b0

// @f4 0x141e253c0
namespace f4m_141e253c0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    // src: PC_PDB_2019 0x141e253c0
    void setFromPoint(const hkVector4f& x);
};

void hkAabb::setFromPoint(const hkVector4f& x) {
    m_min.m_quad = x.m_quad;
    m_max.m_quad = x.m_quad;
}
}   // namespace f4m_141e253c0

// @f4 0x141e253d0
namespace f4m_141e253d0 {
int FUN_141e253d0(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141e253d0

// @f4 0x141e25480
namespace f4m_141e25480 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e9bb38[];
void FUN_1414e2d40(void*, void*, void*);
void FUN_141e25980(void*, void*, void*);

void* FUN_141e25480(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1414e2d40(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142e9bb38;
    FUN_141e25980(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_141e25480

// @f4 0x141e254d0
namespace f4m_141e254d0 {
// src: PC_PDB_2019 0x141e254d0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    // +0x00 vtable, +0x08 padding, +0x10 the shape's flag word
    void* m_pad0;
    uint16_t m_flags;
    uint16_t m_pad1;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag)
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpExternMeshShape();
};

hknpExternMeshShape::hknpExternMeshShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace f4m_141e254d0

// @f4 0x141e25510
namespace f4m_141e25510 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpExternMeshShape;
struct Object2_141e25510;

struct hknpExternMeshShape
{
    ~hknpExternMeshShape();
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2_141e25510
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};


extern unsigned char DAT_142e9bb38[];
void FUN_14005e780(void*);
void FUN_1414d8570(void*);
void FUN_14165bff0(void*);
Object2_141e25510* FUN_14165ddb0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141e25510
hknpExternMeshShape::~hknpExternMeshShape()
{
    this->m0 = DAT_142e9bb38;
    if (FUN_14165ddb0(this) != 0)
    {
        FUN_14165bff0(&FUN_14165ddb0(this)->m8);
    }
    if (this->m60 != 0)
    {
        HkRemoveReference(this->m60);
        this->m60 = 0;
    }
    if (this->m68 != 0)
    {
        HkRemoveReference(this->m68);
        this->m68 = 0;
    }
    FUN_14005e780(&this->m30);
    FUN_1414d8570(this);
}
}   // namespace f4m_141e25510

// @f4 0x141e25600
namespace f4m_141e25600 {
class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

class hknpExternMeshShape {
protected:
    void getAabb(hkAabb* __restrict aabb) const;

public:
    bool isEmpty() const;
};

// src: PC_PDB_2019 0x141e25600
bool hknpExternMeshShape::isEmpty() const
{
    hkAabb aabb;
    getAabb(&aabb);
    __m128 cmp = _mm_cmplt_ps(aabb.m_max, aabb.m_min);
    return (_mm_movemask_ps(cmp) & 7) != 0;
}
}   // namespace f4m_141e25600

// @f4 0x141e25630
namespace f4m_141e25630 {
extern void FUN_14165ec10(uint64_t, uint64_t);
extern void FUN_1417c3bd0(uint64_t, uint64_t, uint64_t);

void FUN_141e25630(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint8_t buffer28 [32];

  FUN_14165ec10((uint64_t)(argument1), (uint64_t)(buffer28));
  FUN_1417c3bd0((uint64_t)(argument2), (uint64_t)(buffer28), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141e25630

// @f4 0x141e25670
namespace f4m_141e25670 {
// hknpExternMeshShape::calcSize returns the size of the shape object.  Only the
// target's declaration is needed here; the shared include/ has no definition.
class hknpExternMeshShape {
public:
    virtual int calcSize() const;
};

// src: PC_PDB_2019 0x141e25670
int hknpExternMeshShape::calcSize() const {
    return 0x70; // sizeof(hknpExternMeshShape) in the original build
}
}   // namespace f4m_141e25670

// @f4 0x141e25830
namespace f4m_141e25830 {
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual int getNumTriangles() const = 0;
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* vertices) const = 0;
    virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
    virtual bool isMutable() const;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

class hknpShape : public hkReferencedObject
{
public:
    struct BuildSurfaceGeometryConfig;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry) const;

protected:
    unsigned char m_shapeData[0x20];
};

class hknpCompositeShape : public hknpShape
{
protected:
    unsigned char m_compositeData[0x30];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometry) const;

private:
    const hknpExternMeshShapeGeometry* m_geometry;
};

// src: PC_PDB_2019 0x141e25830
hkResult hknpExternMeshShape::buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry* geometry) const
{
    const int triangleCount = m_geometry->getNumTriangles();
    int vertex = geometry->m_vertices.getSize();
    hkVector4f* vertices = geometry->m_vertices.expandBy(3 * triangleCount);
    hkGeometry::Triangle* triangles = geometry->m_triangles.expandBy(triangleCount);

    for (int i = 0; i < triangleCount; ++i) {
        m_geometry->getTriangleVertices(i, vertices);
        const int material = m_geometry->getTriangleShapeTag(i);
        triangles->set(vertex, vertex + 1, vertex + 2, material);
        vertices += 3;
        vertex += 3;
        ++triangles;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141e25830

// @f4 0x141e25980
namespace f4m_141e25980 {
// src: PC_PDB_2019 (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void unk08();
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    // Size of the object in the upper half; zero marks an object that is not reference counted.
    uint16_t getMemorySizeAndFlags() const { return static_cast<uint16_t>(m_memSizeAndRefCount >> 16); }

    void addReference() const
    {
        if (getMemorySizeAndFlags() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    mutable long m_memSizeAndRefCount;
};

// src: PC_PDB_2019 (class name)
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    // src: reasoned name
    virtual int getNumTriangles() const;
};

// src: PC_PDB_2019 (class name)
struct hknpExternMeshShapeData : public hkReferencedObject {
};

// src: PC_PDB_2019 (class name)
class hknpShape : public hkReferencedObject {
public:
    enum FlagsEnum {
        // src: reasoned name
        FLAGS_EXTERN_MESH_DEFAULTS = 0x600
    };

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 (class name)
class hknpCompositeShape : public hknpShape {
public:
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: PC_PDB_2019 (class name)
class hknpExternMeshShape : public hknpCompositeShape {
protected:
    void init(const hknpExternMeshShapeGeometry* geometry, const hknpExternMeshShapeData* data);

    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 0x141e25980
void hknpExternMeshShape::init(const hknpExternMeshShapeGeometry* geometry, const hknpExternMeshShapeData* data)
{
    m_geometry = geometry;
    geometry->addReference();
    m_boundingVolumeData = data;
    data->addReference();

    m_numShapeKeyBits = 0;
    for (int numTriangles = m_geometry->getNumTriangles(); numTriangles > 0; numTriangles >>= 1) {
        m_numShapeKeyBits++;
    }

    m_flags |= FLAGS_EXTERN_MESH_DEFAULTS;
}
}   // namespace f4m_141e25980

// @f4 0x141e25a20
namespace f4m_141e25a20 {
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

void FUN_141e25a20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e25a20

// @f4 0x141e25a70
namespace f4m_141e25a70 {
// src: PC_PDB_2019 0x141e25a70
// hknpExternMeshShape's scalar deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hknpExternMeshShape : public hkReferencedObject
{
public:
    virtual ~hknpExternMeshShape();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpExternMeshShape) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141e25a70(unsigned int auiFlags);

    uint8_t unk10[0x70 - 0x10];
};

// The compiler-generated scalar deleting destructor, written out under the placeholder name.
void* hknpExternMeshShape::FUN_141e25a70(unsigned int auiFlags)
{
    this->hknpExternMeshShape::~hknpExternMeshShape();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141e25a70

// @f4 0x141e25ad0
namespace f4m_141e25ad0 {
// hknpExternMeshShape::getType: reports the shape type enum value used by extern meshes.
// Source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Extern/hknpExternMeshShape.cpp
int FUN_141e25ad0()
{
    return 6;
}
}   // namespace f4m_141e25ad0

// @f4 0x141e25ce0
namespace f4m_141e25ce0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141e25ce0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141e25ce0

// @f4 0x141e25d50
namespace f4m_141e25d50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    uint8_t pad30[0x8];
    unsigned char m38; // +0x38
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e885b8[];
void FUN_1414b0120(void*, int);
void FUN_1414b01e0(void*, const char*);

void* FUN_141e25d50(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    FUN_1414b0120(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 2;
    apArg1->m0 = DAT_142e885b8;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    FUN_1414b01e0(&apArg1->m10, "Gather All Vertices");
    apArg1->m38 = 0;
    return apArg1;
}
}   // namespace f4m_141e25d50

// @f4 0x141e25dd0
namespace f4m_141e25dd0 {
class hclGatherAllVerticesOperator;

unsigned int FUN_141e25dd0(const hclGatherAllVerticesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e25dd0

// @f4 0x141e25de0
namespace f4m_141e25de0 {
// A one-byte result returned through memory.
struct Result_141e25de0
{
    Result_141e25de0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141e25de0
{
    Result_141e25de0 FUN_141e25de0();
};

// Always returns 1.
Result_141e25de0 Object_141e25de0::FUN_141e25de0()
{
    return Result_141e25de0(1);
}
}   // namespace f4m_141e25de0

// @f4 0x141e25df0
namespace f4m_141e25df0 {
extern "C" void FUN_141fb0650(void* self, int a, int b, int c);
extern "C" void FUN_141fb06c0(void* self, int a, int b, int c);

struct Cls_141e25df0 {
    uint8_t unk00[0x20];
    int16_t* unk20;
    int32_t unk28;
    uint8_t unk2c[4];
    int32_t unk30;
    int32_t unk34;
    uint8_t unk38;
};

extern "C" void FUN_141e25df0(Cls_141e25df0* self, void* arg)
{
    int32_t i = 0;
    if (self->unk28 <= 0) {
        return;
    }
    int32_t off = 0;
    do {
        int32_t val = self->unk20[off];
        if (val >= 0) {
            FUN_141fb0650(arg, self->unk30, val, 0);
            FUN_141fb06c0(arg, self->unk34, i, 0);
            if (self->unk38 != 0) {
                FUN_141fb0650(arg, self->unk30, val, 1);
                FUN_141fb06c0(arg, self->unk34, i, 1);
            }
        }
        ++i;
        off += 1;
    } while (i < self->unk28);
}
}   // namespace f4m_141e25df0

// @f4 0x141e25eb0
namespace f4m_141e25eb0 {
class hclGatherAllVerticesOperator;

// src: RTTI (slot 8 of hclGatherAllVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e25eb0(hclGatherAllVerticesOperator* object)
{
}
}   // namespace f4m_141e25eb0

// @f4 0x141e25ec0
namespace f4m_141e25ec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct hkMonitorStreamTimerEvent
{
    const char* m_commandAndMonitor;
    uint32_t m_time;

    void setTime() { m_time = static_cast<uint32_t>(__rdtsc()); }
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* pos) { m_end = pos; }

    static hkMonitorStream* getInstance()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void mark(const char* command)
    {
        if (memoryAvailable())
        {
            hkMonitorStreamTimerEvent* event = reinterpret_cast<hkMonitorStreamTimerEvent*>(getEnd());
            event->m_commandAndMonitor = command;
            event->setTime();
            setEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclVectorBuffer
{
    void* m_data;
    uint32_t m_numVectors;
    uint32_t m_stride;
    uint32_t m_flags;
    uint32_t m_pad14;
};

struct hclTriangleBuffer
{
    void* m_data;
    uint32_t m_numTriangles;
    uint32_t m_stride;
};

class hclBuffer
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    hclVectorBuffer m_positions;   // 0x10
    hclTriangleBuffer m_triangles; // 0x28
    hclVectorBuffer m_normals;     // 0x38
};

class hclGatherAllVerticesOperator
{
public:
    void* m_vtable;
    uint64_t m_refCountAndSize;
    uint64_t m_operatorName;
    uint64_t m_operatorId;
    void* m_vertexInputData;
    uint32_t m_vertexInputSize;
    uint32_t m_vertexInputCapacity;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    bool m_gatherNormals;          // 0x38
    bool m_partialGather;          // 0x39

    void executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const;

protected:
    void _execute_simd_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_simd_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
};

// src: PC_PDB_2019 0x141e25ec0
void hclGatherAllVerticesOperator::executeCpu(hclBuffer const& meshIn, hclBuffer const& meshOut) const
{
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->mark("TtGather All Vertices");

    if (m_gatherNormals && meshIn.m_normals.m_data && meshOut.m_normals.m_data)
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshIn.m_normals.m_flags & 1) &&
            (meshOut.m_positions.m_flags & 1) && (meshOut.m_normals.m_flags & 1))
        {
            _execute_simd_PN(meshIn, meshOut);
        }
        else
        {
            _execute_float_PN(meshIn, meshOut);
        }
    }
    else
    {
        if ((meshIn.m_positions.m_flags & 1) && (meshOut.m_positions.m_flags & 1))
        {
            _execute_simd_P(meshIn, meshOut);
        }
        else
        {
            _execute_float_P(meshIn, meshOut);
        }
    }

    monitor->mark(DAT_142c630d0);
}
}   // namespace f4m_141e25ec0

// @f4 0x141e25fd0
namespace f4m_141e25fd0 {
class hclVectorBuffer
{
public:
    hkVector4f* m_data;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint8_t m_flags;
    uint16_t m_offset;
    uint64_t m_bufferUsage;
};

class hclTriangleBuffer
{
public:
    void* m_triangles;
    uint64_t m_numTriangles;
};

class hclBuffer
{
public:
    virtual ~hclBuffer();

    uint64_t m_memSizeAndRefCount;
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

class hclOperator
{
public:
    virtual ~hclOperator();

    uint64_t m_memSizeAndRefCount;
    const char* m_name;
    uint32_t m_operatorID;
    uint32_t m_type;
};

class hclGatherAllVerticesOperator : public hclOperator
{
public:
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

    void _execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e25fd0
void hclGatherAllVerticesOperator::_execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const uint8_t* src = reinterpret_cast<const uint8_t*>(meshIn.m_positions.m_data);
    const uint8_t srcStride = meshIn.m_positions.m_stride;
    uint8_t* dst = reinterpret_cast<uint8_t*>(meshOut.m_positions.m_data);
    const uint8_t dstStride = meshOut.m_positions.m_stride;
    const unsigned int numVertices = m_vertexInputFromVertexOutput.getSize();

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    for (unsigned int i = 0; i < numVertices; i++)
    {
        const int idx = m_vertexInputFromVertexOutput[i];
        if (idx >= 0)
        {
            const hkVector4f& vIn = *reinterpret_cast<const hkVector4f*>(src + idx * srcStride);
            transform.transformPosition(vIn, *reinterpret_cast<hkVector4f*>(dst));
        }
        dst += dstStride;
    }
}
}   // namespace f4m_141e25fd0
