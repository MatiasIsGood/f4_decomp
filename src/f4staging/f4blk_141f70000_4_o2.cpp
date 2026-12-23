// src/f4staging/f4blk_141f70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x141f74090
namespace f4m_141f74090 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f73c50(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f74090(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x100);
    return mem ? FUN_141f73c50(mem, arg) : 0;
}
}   // namespace f4m_141f74090

// @f4 0x141f742e0
namespace f4m_141f742e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void FUN_141f742e0(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141f742e0

// @f4 0x141f742f0
namespace f4m_141f742f0 {
// Minimal stand-ins for the Havok types this constructor touches.
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void activate();

private:
    char m_beforeFlags[0x43 - 8];

protected:
    unsigned char m_nodeFlags;

private:
    char m_afterFlags[0xd0 - 0x44];
};

extern char* FUN_141f73a20(char* springState);

class BSReverseSpineTwistModifier : public hkbNode {
public:
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag);

private:
    char m_springZ[0x18];
    short* m_parentOfBone0ToCOMIndicesData;
    int m_parentOfBone0ToCOMIndicesSize;
    int m_parentOfBone0ToCOMIndicesCapacity;
    char m_trailing[8];
};

// src: PC_PDB_2019 0x141f742f0
BSReverseSpineTwistModifier::BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    FUN_141f73a20(m_springZ);
    m_parentOfBone0ToCOMIndicesCapacity = static_cast<int>(0x80000000u);
    m_parentOfBone0ToCOMIndicesData = nullptr;
    m_parentOfBone0ToCOMIndicesSize = 0;
    if (flag.m_finishing)
        m_nodeFlags = 0x78;
}
}   // namespace f4m_141f742f0

// @f4 0x141f74370
namespace f4m_141f74370 {
class Allocator_141f74370 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141f74370 DAT_14382a4d0;

void FUN_14171ccb0(void* object);

struct ShortBuffer_141f74370 {
    uint8_t field00[0xe8];
    void* data;
    uint32_t unkF0;
    int32_t count;
};

void FUN_141f74370(ShortBuffer_141f74370* object)
{
    int32_t count = object->count;
    object->unkF0 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator_141f74370* allocator = &DAT_14382a4d0;
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    FUN_14171ccb0(object);
}
}   // namespace f4m_141f74370

// @f4 0x141f743e0
namespace f4m_141f743e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f743e0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f743e0

// @f4 0x141f74410
namespace f4m_141f74410 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f74410(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f74410

// @f4 0x141f74460
namespace f4m_141f74460 {
// Reference: saved FNV hkawaveletcompressedanimationclass.cpp ClearAndNotify; sibling task-0850 TLS/callback binding reviewed read-only.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Array {unsigned short* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->ReturnMemory(data,(cap&0x3fffffff)*2);data=0;capacity=0x80000000;}};
extern unsigned DAT_145b02960;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void slot0();virtual void slot1();virtual void Notify(void*,unsigned);};
struct ThreadData{
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
Callback* callback;};
struct Owner {void* vtable;unsigned short field8,size;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
Array array;void FUN_14171ccb0();Owner* FUN_141f74460(unsigned);};
Owner* Owner::FUN_141f74460(unsigned flags){array.Clear(&DAT_14382a4d0);FUN_14171ccb0();if(flags&1){unsigned bytes=size==0xffff?0x100:size;ThreadData* thread=(ThreadData*)TlsGetValue(DAT_145b02960);thread->callback->Notify(this,bytes);}return this;}
}   // namespace f4m_141f74460

// @f4 0x141f745a0
namespace f4m_141f745a0 {
extern __m128 DAT_143828630;

struct hkCounts_141f745a0 {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts_141f745a0() throw() : size(0), capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
};
struct hkArrayEmpty_141f745a0 {
    void* data;
    hkCounts_141f745a0 counts;
    hkArrayEmpty_141f745a0() throw() : data(0) {}
};

struct Flag_141f745a0 { uint8_t v; Flag_141f745a0() throw() : v(0) {} };

struct Header_141f745a0 {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    char pad0c[4];
    float smoothingFactor;      // 0x10
    Header_141f745a0() throw() : memSize(1), refCount(0xffff), smoothingFactor(0.01f) {}
};

// src: RTTI.
class hkpLinearParametricCurve : public Header_141f745a0 {
public:
    hkpLinearParametricCurve() throw();
    virtual void v0();
private:
    Flag_141f745a0 closedLoop;         // 0x14
    char pad15[0xb];
    __m128 dirNotParallelToTangentAlongWholePath;   // 0x20
    hkArrayEmpty_141f745a0 points;      // 0x30
    hkArrayEmpty_141f745a0 distance;    // 0x40
};

hkpLinearParametricCurve::hkpLinearParametricCurve() throw()
{
    dirNotParallelToTangentAlongWholePath = DAT_143828630;
}
}   // namespace f4m_141f745a0

// @f4 0x141f745f0
namespace f4m_141f745f0 {
class hkpParametricCurve : public hkReferencedObject {};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    virtual void getPoint(float t, hkVector4f& pointOnCurve) const;

private:
    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// src: PC_PDB_2019 0x141f745f0
void hkpLinearParametricCurve::getPoint(float t, hkVector4f& pointOnCurve) const
{
    const int index = hkMath::max2(0, hkMath::hkFloatToInt(t));
    const int nextIndex = index + 1;
    const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(t) -
        hkSimdFloat32::fromInt32(index);

    if (nextIndex < m_points.getSize())
    {
        pointOnCurve.setInterpolate(m_points[index], m_points[nextIndex], fraction);
    }
    else
    {
        pointOnCurve = m_points[index];
    }
}
}   // namespace f4m_141f745f0

// @f4 0x141f74a20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141f74a20 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkpLinearParametricCurve : public hkReferencedObject {
public:
    virtual void getTangent(float t, hkVector4f& tangent) const;
    float m_smoothingFactor;
    hkVector4f m_dirNotParallelToTangent;
    hkArray<hkVector4f> m_points;
};

// src: PC_PDB_2019 0x141f74a20
void hkpLinearParametricCurve::getTangent(float t, hkVector4f& tangent) const
{
    hkSimdFloat32 position = hkSimdFloat32::fromFloat(t);
    hkSimdFloat32 smoothing = hkSimdFloat32::fromFloat(m_smoothingFactor);
    hkSimdFloat32 inverse;
    inverse.setReciprocal(smoothing);
    int start;
    position.storeSaturateInt32(&start);
    if (start < 0) start = 0;
    int end = start + 1;
    if (end >= m_points.getSize()) {
        end = m_points.getSize() - 1;
        start = end - 1;
    }
    tangent.setSub(m_points[end], m_points[start]);
    tangent.normalize<3>();
    hkSimdFloat32 distance = position - hkSimdFloat32::fromInt32(start);
    if (distance.isLess(smoothing) && start > 0) {
        --start;
        --end;
        hkVector4f previous;
        previous.setSub(m_points[end], m_points[start]);
        previous.normalize<3>();
        tangent.setInterpolate(tangent, previous, (smoothing - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * inverse);
        tangent.normalize<3>();
    }
    distance = hkSimdFloat32::fromInt32(end) - position;
    if (distance.isLess(smoothing) && end < m_points.getSize() - 1) {
        hkVector4f next;
        next.setSub(m_points[end + 1], m_points[start + 1]);
        next.normalize<3>();
        tangent.setInterpolate(tangent, next, (smoothing - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * inverse);
        tangent.normalize<3>();
    }
}
}   // namespace f4m_141f74a20
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f74d50
namespace f4m_141f74d50 {
// src: PC_PDB_2019 0x141f74d50
class hkpLinearParametricCurve {
public:
    virtual float getStart() const;
};

float hkpLinearParametricCurve::getStart() const
{
    return 0.0f;
}
}   // namespace f4m_141f74d50

// @f4 0x141f74d60
namespace f4m_141f74d60 {
struct CountHolder_141f74d60
{
    uint8_t unk00[0x38];
    int count;   
};

float FUN_141f74d60(CountHolder_141f74d60* holder)
{
    return (float)(holder->count - 1);
}
}   // namespace f4m_141f74d60

// @f4 0x141f74d80
namespace f4m_141f74d80 {
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkBool
{
public:
    char m_bool;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}

class hkpParametricCurve : public hkReferencedObject
{
public:
    virtual float getLengthFromStart(float t) const = 0;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    virtual float getLengthFromStart(float t) const;

    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// Distance along the curve at parameter t (integer part picks the segment, the fraction interpolates it).
// src: PC_PDB_2019 0x141f74d80
float hkpLinearParametricCurve::getLengthFromStart(float t) const
{
    int i = hkMath::hkFloatToInt(t);
    if (i < 0)
        i = 0;
    float segmentLength;
    if (i >= m_points.getSize() - 1)
    {
        i = m_points.getSize() - 1;
        segmentLength = m_distance[i] - m_distance[i - 1];
    }
    else
    {
        segmentLength = m_distance[i + 1] - m_distance[i];
    }
    return m_distance[i] + (t - float(i)) * segmentLength;
}
}   // namespace f4m_141f74d80

// @f4 0x141f74e00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f74e00 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const __m128 DAT_143828630;
extern float DAT_142ea6a10;
extern const __declspec(align(16)) int DAT_142db9ea0[4];
extern const __declspec(align(16)) int DAT_142db9eb0[4];

class hkpParametricCurve : public hkReferencedObject
{
public:
	virtual void getPoint(float t, hkVector4f& pointOnCurve) const;
	virtual float getNearestPoint(float t, const hkVector4f& nearPoint, hkVector4f& pointOnPath) const;
	virtual void getTangent(float t, hkVector4f& tangent) const;
	virtual float getStart() const;
	virtual float getEnd() const;
	virtual float getLengthFromStart(float t) const;
	virtual void getBinormal(float t, hkVector4f& up) const = 0;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
	void getBinormal(float t, hkVector4f& up) const;  // src: PC_PDB_2019 0x141f74e00

	float m_smoothingFactor;
	bool m_closedLoop;
	hkVector4f m_dirNotParallelToTangentAlongWholePath;
};

void hkpLinearParametricCurve::getBinormal(float t, hkVector4f& up) const
{
	hkVector4f tangent;
	getTangent(t, tangent);

	__m128 scaled = _mm_mul_ps(DAT_143828630, tangent.m_quad);
	__m128 projection = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55), _mm_shuffle_ps(scaled, scaled, 0x00));
	projection = _mm_add_ps(projection, _mm_shuffle_ps(scaled, scaled, 0xaa));

	if (!(_mm_cvtss_f32(projection) >= DAT_142ea6a10))
	{

		__m128 dir = m_dirNotParallelToTangentAlongWholePath.m_quad;
		__m128 dirSwizzled = _mm_mul_ps(_mm_shuffle_ps(dir, dir, 0xC9), tangent.m_quad);
		__m128 tangentSwizzled = _mm_mul_ps(_mm_shuffle_ps(tangent.m_quad, tangent.m_quad, 0xC9), dir);
		__m128 cross = _mm_sub_ps(dirSwizzled, tangentSwizzled);
		up.m_quad = _mm_shuffle_ps(cross, cross, 0xC9);
	}
	else
	{

		__m128 withoutX = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(tangent.m_quad), 4), 4));
		__m128 tangentSquared = _mm_mul_ps(tangent.m_quad, tangent.m_quad);
		__m128 permuted0 = _mm_shuffle_ps(withoutX, withoutX, 0xF1);
		__m128 permuted1 = _mm_shuffle_ps(withoutX, withoutX, 0xCE);

		__m128 len0 = _mm_add_ps(_mm_shuffle_ps(tangentSquared, tangentSquared, 0x55),
		                         _mm_shuffle_ps(tangentSquared, tangentSquared, 0x00));
		__m128 permuted1Squared = _mm_mul_ps(permuted1, permuted1);
		__m128 len1 = _mm_add_ps(_mm_shuffle_ps(permuted1Squared, permuted1Squared, 0x4E), permuted1Squared);
		len1 = _mm_add_ps(_mm_shuffle_ps(len1, len1, 0xB1), len1);

		__m128 useSecond = _mm_cmplt_ps(len0, len1);
		__m128 signFlip = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
		__m128 first = _mm_xor_ps(permuted0, signFlip);
		__m128 second = _mm_xor_ps(signFlip, permuted1);
		up.m_quad = _mm_or_ps(_mm_andnot_ps(useSecond, first), _mm_and_ps(second, useSecond));
	}

	up.normalize<3, HK_ACC_MID, HK_SQRT_SET_ZERO>();
}
}   // namespace f4m_141f74e00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f74f40
namespace f4m_141f74f40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141f74f40(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}
}   // namespace f4m_141f74f40
