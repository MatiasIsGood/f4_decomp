// src/f4staging/f4blk_141e10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e122e0
namespace f4m_141e122e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141e122e0() {
}
}   // namespace f4m_141e122e0

// @f4 0x141e122f0
namespace f4m_141e122f0 {
void FUN_14186f520(void* object);

void FUN_141e122f0(void* object)
{
    if (object != 0)
        FUN_14186f520(object);
}
}   // namespace f4m_141e122f0

// @f4 0x141e12310
namespace f4m_141e12310 {
void FUN_1415d81f0();

void FUN_141e12310(void)
{
    FUN_1415d81f0();
    return;
}
}   // namespace f4m_141e12310

// @f4 0x141e12320
namespace f4m_141e12320 {
// src: PC_PDB_2019 0x141e12320

class hkVector4f_141e12320 {
public:
    __m128 m_quad;
    hkVector4f_141e12320() {}
    hkVector4f_141e12320(const hkVector4f_141e12320& o) : m_quad(o.m_quad) {}
    hkVector4f_141e12320& operator=(const hkVector4f_141e12320& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_141e12320 {
public:
    __m128 m_real;
    hkSimdFloat32_141e12320() {}
    hkSimdFloat32_141e12320(const hkSimdFloat32_141e12320& o) : m_real(o.m_real) {}
    hkSimdFloat32_141e12320& operator=(const hkSimdFloat32_141e12320& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_141e12320 {
public:
    hkVector4f_141e12320 m_col0;
    hkVector4f_141e12320 m_col1;
    hkVector4f_141e12320 m_col2;
};

class hkTransformf_141e12320 {
public:
    hkMatrix3f_141e12320 m_rotation;
    hkVector4f_141e12320 m_translation;

    void setInverse(const hkTransformf_141e12320& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_141e12320 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_141e12320 {
    void* m_filter;
    hknpQueryFilterData_141e12320 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_141e12320;
class hknpBody_141e12320;
class hknpTriangleShape_141e12320;

struct hknpClosestPointsQuery_141e12320 : public hknpCollisionQuery_141e12320 {
    const hknpShape_141e12320* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_141e12320* m_body;
};

struct hknpShapeQueryInfo_141e12320 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_141e12320 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_141e12320* m_queryTriangle;
    hknpTriangleShape_141e12320* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_141e12320 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_141e12320 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void FUN_141e11360(
    hknpCollisionQueryContext_141e12320* queryContext,
    const hknpClosestPointsQuery_141e12320& query,
    const hknpShapeQueryInfo_141e12320& queryShapeInfo,
    const hknpShape_141e12320* targetShape,
    const hknpQueryFilterData_141e12320& targetShapeFilterData,
    const hknpShapeQueryInfo_141e12320& targetShapeInfo,
    const hkTransformf_141e12320& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_141e12320(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_141e12320(
    hknpCollisionQueryContext_141e12320* queryContext,
    const hknpClosestPointsQuery_141e12320& query,
    const hknpShapeQueryInfo_141e12320& queryShapeInfo,
    const hknpShape_141e12320* targetShape,
    const hknpQueryFilterData_141e12320& targetShapeFilterData,
    const hknpShapeQueryInfo_141e12320& targetShapeInfo,
    const hkTransformf_141e12320& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_141e12320 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_141e12320 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_141e12320* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141e11360(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_141e12320(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_141e12320

// @f4 0x141e124b0
namespace f4m_141e124b0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141e124b0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return;
}
}   // namespace f4m_141e124b0

// @f4 0x141e124f0
namespace f4m_141e124f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1415d81f0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141e124f0(void* self, uint32_t flags) {
    FUN_1415d81f0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0xa0);
    }
    return self;
}
}   // namespace f4m_141e124f0

// @f4 0x141e12540
namespace f4m_141e12540 {
extern uint8_t DAT_142e425a8[];

void FUN_141e12540(int64_t argument1)
{
  int value1;
  uint64_t *value2;
  int64_t value3;

  value1 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value3 = 0;
    do {
      value2 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value3);
      if (value2 != (uint64_t *)0x0) {
        *value2 = reinterpret_cast<uint64_t>(DAT_142e425a8);
      }
      value1 = value1 + 1;
      value3 = value3 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x18));
  }
  return;
}
}   // namespace f4m_141e12540

// @f4 0x141e12570
namespace f4m_141e12570 {
extern unsigned char DAT_1465769e0[];

void* FUN_141e12570()
{
    return DAT_1465769e0;
}
}   // namespace f4m_141e12570

// @f4 0x141e12580
namespace f4m_141e12580 {
extern unsigned char DAT_146576a60[];

void* FUN_141e12580()
{
    return DAT_146576a60;
}
}   // namespace f4m_141e12580

// @f4 0x141e12590
namespace f4m_141e12590 {
extern uint8_t DAT_142e425a8;

void FUN_141e12590(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e425a8;
    }
}
}   // namespace f4m_141e12590

// @f4 0x141e125b0
namespace f4m_141e125b0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e125b0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e125b0

// @f4 0x141e125c0
namespace f4m_141e125c0 {
extern unsigned char DAT_142e425a8[];

void* FUN_141e125c0()
{
    return DAT_142e425a8;
}
}   // namespace f4m_141e125c0

// @f4 0x141e125d0
namespace f4m_141e125d0 {
extern uint8_t DAT_142c86148;

void FUN_141e125d0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142c86148;
    }
}
}   // namespace f4m_141e125d0

// @f4 0x141e125f0
namespace f4m_141e125f0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e125f0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e125f0

// @f4 0x141e12600
namespace f4m_141e12600 {
extern unsigned char DAT_142c86148[];

void* FUN_141e12600()
{
    return DAT_142c86148;
}
}   // namespace f4m_141e12600

// @f4 0x141e12610
namespace f4m_141e12610 {
struct Obj_141e12610
{
    void* FUN_141e12610();
};

void* Obj_141e12610::FUN_141e12610()
{
    return this;
}
}   // namespace f4m_141e12610

// @f4 0x141e12620
namespace f4m_141e12620 {
struct Obj_141e12620
{
    void* FUN_141e12620();
};

void* Obj_141e12620::FUN_141e12620()
{
    return this;
}
}   // namespace f4m_141e12620

// @f4 0x141e12630
namespace f4m_141e12630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e425a8[];

Object* FUN_141e12630(Object* apArg1)
{
    apArg1->m0 = DAT_142e425a8;
    return apArg1;
}
}   // namespace f4m_141e12630

// @f4 0x141e12640
namespace f4m_141e12640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c86148[];

Object* FUN_141e12640(Object* apArg1)
{
    apArg1->m0 = DAT_142c86148;
    return apArg1;
}
}   // namespace f4m_141e12640

// @f4 0x141e12650
namespace f4m_141e12650 {
// src: PC_PDB_2019 0x141e12650
class hknpBSMaterialProperties {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpBSMaterialProperties::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e12650

// @f4 0x141e12660
namespace f4m_141e12660 {
void* FUN_141e12660(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e12660

// @f4 0x141e12670
namespace f4m_141e12670 {
extern unsigned char DAT_146576ae0[];

void* FUN_141e12670()
{
    return DAT_146576ae0;
}
}   // namespace f4m_141e12670

// @f4 0x141e12680
namespace f4m_141e12680 {
extern unsigned char DAT_146576b30[];

void* FUN_141e12680()
{
    return DAT_146576b30;
}
}   // namespace f4m_141e12680

// @f4 0x141e12690
namespace f4m_141e12690 {
extern unsigned char DAT_146576b80[];

void* FUN_141e12690()
{
    return DAT_146576b80;
}
}   // namespace f4m_141e12690

// @f4 0x141e126a0
namespace f4m_141e126a0 {
void FUN_141f9dd00(void* object);

void FUN_141e126a0(void* object)
{
    if (object != 0)
        FUN_141f9dd00(object);
}
}   // namespace f4m_141e126a0

// @f4 0x141e126c0
namespace f4m_141e126c0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141e126c0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e126c0

// @f4 0x141e126d0
namespace f4m_141e126d0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkaAngularReferenceFrame {
public:
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag flag);
    char m_pad[0x70];
};

// src: PC_PDB_2019 0x141e126d0
const void* getVtablehkaAngularReferenceFrame() {
    hkFinishLoadedObjectFlag flag;
    hkaAngularReferenceFrame u(flag);
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141e126d0

// @f4 0x141e12710
namespace f4m_141e12710 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98300;

void FUN_141e12710(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98300;
    }
}
}   // namespace f4m_141e12710

// @f4 0x141e12730
namespace f4m_141e12730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e12730(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12730

// @f4 0x141e12740
namespace f4m_141e12740 {
extern unsigned char DAT_142e98300[];

void* FUN_141e12740()
{
    return DAT_142e98300;
}
}   // namespace f4m_141e12740

// @f4 0x141e12750
namespace f4m_141e12750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e98300[];

Object* FUN_141e12750(Object* apArg1)
{
    apArg1->m0 = DAT_142e98300;
    return apArg1;
}
}   // namespace f4m_141e12750

// @f4 0x141e12760
namespace f4m_141e12760 {
// src: PC_PDB_2019 0x141e12760
class hkaAnimationPreviewColorContainer {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaAnimationPreviewColorContainer::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e12760

// @f4 0x141e12770
namespace f4m_141e12770 {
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

void FUN_141e12770(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12770

// @f4 0x141e127c0
namespace f4m_141e127c0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_141f9e460(hkReferencedObject* self);

void* FUN_141e127c0(hkReferencedObject* self, unsigned int flags)
{
    FUN_141f9e460(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e127c0

// @f4 0x141e12830
namespace f4m_141e12830 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141e12830;

struct Object_141e12830
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e98458[];

void FUN_141e12830(Object_141e12830* apArg1)
{
    if (apArg1 != 0)
    {
        apArg1->m10 = 1;
        apArg1->m0 = DAT_142e98458;
    }
}
}   // namespace f4m_141e12830

// @f4 0x141e12850
namespace f4m_141e12850 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e12850(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12850

// @f4 0x141e12860
namespace f4m_141e12860 {
extern unsigned char DAT_142e98458[];

void* FUN_141e12860()
{
    return DAT_142e98458;
}
}   // namespace f4m_141e12860

// @f4 0x141e12870
namespace f4m_141e12870 {
unsigned char* FUN_141e12870(unsigned char* destination, unsigned char value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141e12870

// @f4 0x141e12880
namespace f4m_141e12880 {
typedef signed char hkInt8;

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};

class hkBaseObject
{
public:
    hkBaseObject(hkFinishLoadedObjectFlag flag) {}
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject(hkFinishLoadedObjectFlag flag) : hkBaseObject(flag) {}
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_UNKNOWN,
        REFERENCE_FRAME_DEFAULT,
        REFERENCE_FRAME_PARAMETRIC
    };

    hkaAnimatedReferenceFrame(hkFinishLoadedObjectFlag flag, hkaReferenceFrameTypeEnum type);
    virtual ~hkaAnimatedReferenceFrame();

    hkEnum<hkaReferenceFrameTypeEnum, hkInt8> m_frameType;    // 0x10
};

hkaAnimatedReferenceFrame::hkaAnimatedReferenceFrame(hkFinishLoadedObjectFlag flag, hkaReferenceFrameTypeEnum type)
    : hkReferencedObject(flag), m_frameType(type)
{
}
}   // namespace f4m_141e12880

// @f4 0x141e128a0
namespace f4m_141e128a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e98458[];

Object* FUN_141e128a0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    apArg1->m10 = apArg3;
    apArg1->m0 = DAT_142e98458;
    return apArg1;
}
}   // namespace f4m_141e128a0

// @f4 0x141e128c0
namespace f4m_141e128c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141e128c0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141e128c0

// @f4 0x141e128d0
namespace f4m_141e128d0 {
class Allocator;

class Allocator_141e128d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;
extern const void* const DAT_142c4a7c0[];

struct Object_141e128d0 {
    const void* const* vtable;       
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    void* items;                     
    uint32_t unk50;                  
    int32_t count;                   
};

void FUN_141e128d0(Object_141e128d0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk50 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        Allocator_141e128d0* allocator = reinterpret_cast<Allocator_141e128d0*>(&DAT_14382a4d0);
        allocator->unk20(buffer->items, bytes);
    }
    buffer->items = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141e128d0

// @f4 0x141e12940
namespace f4m_141e12940 {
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

void FUN_141e12940(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12940

// @f4 0x141e12990
namespace f4m_141e12990 {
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

void FUN_141e12990(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12990

// @f4 0x141e129e0
namespace f4m_141e129e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_141e129e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e129e0

// @f4 0x141e12af0
namespace f4m_141e12af0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141f9f7b0(void* apThis);

void FUN_141e12af0(void* apThis)
{
	if (apThis)
		FUN_141f9f7b0(apThis);
}
}   // namespace f4m_141e12af0

// @f4 0x141e12b10
namespace f4m_141e12b10 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e12b10(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12b10

// @f4 0x141e12b20
namespace f4m_141e12b20 {
// src: REASONED 0x141e12b20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkaDirectionalReferenceFrame
{
public:
	hkaDirectionalReferenceFrame(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehkaDirectionalReferenceFrame()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkaDirectionalReferenceFrame obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141e12b20

// @f4 0x141e12b70
namespace f4m_141e12b70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_141fa0220(void* apThis);

void FUN_141e12b70(void* apThis)
{
	if (apThis)
		FUN_141fa0220(apThis);
}
}   // namespace f4m_141e12b70

// @f4 0x141e12b90
namespace f4m_141e12b90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e12b90(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12b90

// @f4 0x141e12ba0
namespace f4m_141e12ba0 {
// src: PC_PDB_2019 0x141e12ba0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkaFootstepAnalysisInfo
{
public:
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0xc8];
};

const void* getVtablehkaFootstepAnalysisInfo()
{
    hkaFootstepAnalysisInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141e12ba0

// @f4 0x141e12bd0
namespace f4m_141e12bd0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98830;

void FUN_141e12bd0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98830;
    }
}
}   // namespace f4m_141e12bd0

// @f4 0x141e12bf0
namespace f4m_141e12bf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141e12bf0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12bf0

// @f4 0x141e12c00
namespace f4m_141e12c00 {
extern unsigned char DAT_142e98830[];

void* FUN_141e12c00()
{
    return DAT_142e98830;
}
}   // namespace f4m_141e12c00

// @f4 0x141e12c10
namespace f4m_141e12c10 {
// FUN_141e12c10: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141e12c10(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141e12c10<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141e12c10

// @f4 0x141e12cc0
namespace f4m_141e12cc0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141e12cc0
template <>
hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141e12cc0

// @f4 0x141e12da0
namespace f4m_141e12da0 {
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

struct hkRefPtr_141e12da0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141e12da0();
};

hkRefPtr_141e12da0::~hkRefPtr_141e12da0() {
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
}   // namespace f4m_141e12da0

// @f4 0x141e12e30
namespace f4m_141e12e30 {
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

void FUN_141e12e30(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12e30

// @f4 0x141e12e80
namespace f4m_141e12e80 {
// src: PC_PDB_2019 0x141e12e80

struct hkRefObj_141e12e80 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141e12e80 {
    hkRefObj_141e12e80* m_pntr;
};

hkRefPtr_141e12e80* target_141e12e80(hkRefPtr_141e12e80* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141e12e80

// @f4 0x141e12ef0
namespace f4m_141e12ef0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void FUN_141fa0770(hkReferencedObject* self);

void* FUN_141e12ef0(hkReferencedObject* self, unsigned int flags)
{
    FUN_141fa0770(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e12ef0

// @f4 0x141e12f50
namespace f4m_141e12f50 {
struct hkReferencedObject_141e12f50 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141e12f50 {
    const hkReferencedObject_141e12f50* m_pntr;
    ~hkRefPtr_141e12f50() {
        const hkReferencedObject_141e12f50* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141e12f50 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141e12f50 {
    hkRefPtr_141e12f50* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e12f50& alloc);
};

// src: PC_PDB_2019 0x141e12f50
void hkArrayBase_141e12f50::_clearAndDeallocate(hkMemoryAllocator_141e12f50& alloc) {
    hkRefPtr_141e12f50* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141e12f50();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141e12f50));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141e12f50
