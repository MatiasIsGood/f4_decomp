// src/f4staging/f4blk_141f90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f92110
namespace f4m_141f92110 {
// A 3x4 affine transform held as four SIMD rows: three axes and a translation.
struct SimdTransform
{
	__m128 axisX;        // 0x00
	__m128 axisY;        // 0x10
	__m128 axisZ;        // 0x20
	__m128 translation;  // 0x30
};

// Four SIMD points (x, y, z in the low lanes).
struct SimdPoints4
{
	__m128 point[4];
};

// Applies an affine transform to four packed points.
// src: reasoned name (applies an affine transform to four packed points)
void FUN_141f92110(const SimdTransform* transform, const SimdPoints4* in, SimdPoints4* out)
{
	__m128 axisX = transform->axisX;
	__m128 translation = transform->translation;
	__m128 axisY = transform->axisY;
	__m128 axisZ = transform->axisZ;
	__m128 p0 = in->point[0];
	__m128 p1 = in->point[1];
	__m128 p2 = in->point[2];
	__m128 p3 = in->point[3];
	__m128 x3 = _mm_shuffle_ps(p3, p3, 0x00);
	out->point[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0xaa), axisZ));
	out->point[1] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0xaa), axisZ));
	out->point[2] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0xaa), axisZ));
	out->point[3] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(x3, axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p3, p3, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p3, p3, 0xaa), axisZ));
}
}   // namespace f4m_141f92110

// @f4 0x141f92360
namespace f4m_141f92360 {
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
void* FUN_141f92360(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f92360

// @f4 0x141f92390
namespace f4m_141f92390 {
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
void FUN_141f92390(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f92390

// @f4 0x141f923e0
namespace f4m_141f923e0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraintMxInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraintMxInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f923e0

// @f4 0x141f927b0
namespace f4m_141f927b0 {
struct DispatchObject141f927b0 { const void* dispatch; };
extern const char DAT_142ea96b8[];

DispatchObject141f927b0* FUN_141f927b0(DispatchObject141f927b0* self)
{
    self->dispatch = DAT_142ea96b8;
    return self;
}
}   // namespace f4m_141f927b0

// @f4 0x141f927d0
namespace f4m_141f927d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141f927d0(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141f927d0

// @f4 0x141f927e0
namespace f4m_141f927e0 {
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
void FUN_141f927e0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f927e0

// @f4 0x141f92830
namespace f4m_141f92830 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f927d0(void* self);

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

hkObj* target_141f92830(hkObj* self, uint32_t flags) {
    FUN_141f927d0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f92830

// @f4 0x141f92890
namespace f4m_141f92890 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e902c8[];

Object* FUN_141f92890(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142e902c8;
    return apArg1;
}
}   // namespace f4m_141f92890

// @f4 0x141f928b0
namespace f4m_141f928b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f928b0();
};

int BGSActionData::FUN_141f928b0() {
    return 0;
}
}   // namespace f4m_141f928b0

// @f4 0x141f928c0
namespace f4m_141f928c0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141f928c0()
{
    return false;
}
}   // namespace f4m_141f928c0

// @f4 0x141f928d0
namespace f4m_141f928d0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141f928d0()
{
    return false;
}
}   // namespace f4m_141f928d0

// @f4 0x141f928e0
namespace f4m_141f928e0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141f928e0()
{
    return false;
}
}   // namespace f4m_141f928e0

// @f4 0x141f928f0
namespace f4m_141f928f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_141f928f0()
{
    return false;
}
}   // namespace f4m_141f928f0

// @f4 0x141f92900
namespace f4m_141f92900 {
extern unsigned char DAT_1465773c8[];

void* FUN_141f92900()
{
    return DAT_1465773c8;
}
}   // namespace f4m_141f92900

// @f4 0x141f92910
namespace f4m_141f92910 {
extern "C" const volatile __m128i DAT_142dbc0f0;
extern "C" const volatile __m128i DAT_142dbc100;
extern "C" const volatile __m128i DAT_142dbc110;

int FUN_141f92910(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&DAT_142dbc110);
    __m128i m33 = _mm_load_si128((const __m128i*)&DAT_142dbc100);
    __m128i m0f = _mm_load_si128((const __m128i*)&DAT_142dbc0f0);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace f4m_141f92910

// @f4 0x141f92980
namespace f4m_141f92980 {
int FUN_141f92980(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141f92980

// @f4 0x141f92b10
namespace f4m_141f92b10 {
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

    unsigned char m_padding08_10[0x10 - 0x08];
    unsigned short m_flags;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompositeShape();
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 4;
}

class hknpLodShape : public hknpCompositeShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f92b10
hknpLodShape::hknpLodShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace f4m_141f92b10

// @f4 0x141f92b50
namespace f4m_141f92b50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    int m60; // +0x60
    uint8_t pad64[0x44];
    unsigned char ma8; // +0xa8
};

extern unsigned char DAT_142ea97e8[];
void FUN_14005e780(void*);
void FUN_1414ba040(void*, int, int);
void FUN_1414d8570(void*);

void FUN_141f92b50(Object* apArg1)
{
    int value = apArg1->m60;
    apArg1->m0 = DAT_142ea97e8;
    FUN_1414ba040(&apArg1->ma8, value, 8);
    FUN_14005e780(&apArg1->m30);
    FUN_1414d8570(apArg1);
}
}   // namespace f4m_141f92b50

// @f4 0x141f92ba0
namespace f4m_141f92ba0 {
class hknpLodShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141f92ba0
int hknpLodShape::calcSize() const { return 14; }
}   // namespace f4m_141f92ba0

// @f4 0x141f92bb0
namespace f4m_141f92bb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void FUN_1417c3bd0(void*, void*);

void FUN_141f92bb0(Object* apArg1, void* apArg2)
{
    FUN_1417c3bd0(apArg2, &apArg1->m120);
}
}   // namespace f4m_141f92bb0

// @f4 0x141f92bd0
namespace f4m_141f92bd0 {
class hknpLodShape
{
public:
    virtual ~hknpLodShape();
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual int FUN_141f92bd0() const;
};

// src: PC_PDB_2019 0x141f92bd0
// FUN_141f92bd0 returns the size of the shape in bytes.
int hknpLodShape::FUN_141f92bd0() const
{
    return 320;
}
}   // namespace f4m_141f92bd0

// @f4 0x141f92be0
namespace f4m_141f92be0 {
// src: PC_PDB_2019 0x141f92be0
extern const __m128 DAT_143828570;

struct hknpSolverInfo {
    char pad[320];
};

struct hknpBody {
    char pad[0x76];
    unsigned short m_tim;
};

struct hknpCdBodyBase {
    const hknpBody* m_body;
    char pad[40];
};

struct hknpCdBody : public hknpCdBodyBase {
    char pad[16];
};

class hknpCompositeShape {
public:
    virtual ~hknpCompositeShape() {}
    char pad[88];
};

class hknpLodShape : public hknpCompositeShape {
public:
    struct LevelOfDetailInfo {
        float m_maxDistance;
        float m_pad;
    };

    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];

    virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
};

int hknpLodShape::selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const
{
    __m128 st = _mm_cvtsi32_ss(_mm_setzero_ps(), partner.m_body->m_tim);
    __m128 v_tim = _mm_shuffle_ps(st, st, 0);

    float f = 0.3f;
    __m128 s = _mm_load_ss(&f);
    __m128 v_factor = _mm_shuffle_ps(s, s, 0);

    __m128 v_target = _mm_mul_ps(v_factor, v_tim);

    for (int i = m_numLevelsOfDetail - 1; i > 0; --i)
    {
        __m128 v_thresh = _mm_load_ss(&m_infos[i].m_maxDistance);
        v_thresh = _mm_shuffle_ps(v_thresh, v_thresh, 0);
        if (i == previousLevelOfDetail)
        {
            v_thresh = _mm_mul_ps(v_thresh, DAT_143828570);
        }
        if (_mm_ucomilt_ss(v_thresh, v_target))
        {
            return i;
        }
    }
    return 0;
}
}   // namespace f4m_141f92be0

// @f4 0x141f92c50
namespace f4m_141f92c50 {
// hknpLodShape::getShapeKeys: a level-of-detail composite hands the shape key query to the child shape that the
// config's level of detail selects (capped at the last level). The child's key path gets that level appended
// (m_size grows by the shape's key bits, m_key receives the level index in those bits with every lower bit set),
// the previous key is offset by the same bits, and the child's getShapeKeys is called with a copy of the config.

// hknpShapeKeyPath::getMask's table: entry n (0..32) has the top n bits set.
extern const hkUint32 DAT_142dbe8c0[33];

class hknpShapeKeyMask;
class hkRefCountedProperties;
class hknpShapeSignals;
class hknpCdBody;
class hkcdVertex;
struct hkcdGsk;
template <typename T> class hkBlockStream;

// The next-physics shape types the shared headers do not carry yet. Virtuals are listed in vftable order, after
// hkReferencedObject's four slots (00 destructor, 08, 10 getClassType, 18).
struct hknpShapeType
{
    enum Enum : int;
};

struct hkcdGsk
{
    struct Cache;
};

template <typename T> class hkBlockStream
{
public:
    struct Writer;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;   // 00: the path, unused low bits set
    int m_size;       // 04: bits of the path in use

    // Appends aSubKey in aNumBits bits to the path, with every lower bit set (a wildcard for the levels below).
    void push(hkUint32 aSubKey, int aNumBits)
    {
        // Q14: the update of m_size through a reference stays an add in memory; the shift count is the separately
        // computed new size, taken as 64 bits so cl keeps the sum in a register and subtracts it in 8 bits.
        int& sizeRef = m_size;
        const int oldSize = m_size;
        sizeRef += aNumBits;
        m_key = (((aSubKey + 1) << (32 - (hkUint64)(oldSize + aNumBits))) - 1) | (m_key & DAT_142dbe8c0[oldSize]);
    }
};

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;

    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;   // 00
        const hknpShapeKeyMask* m_mask;          // 08
        int m_levelOfDetail;                     // 10
    };

    virtual int calcSize() const;                                                                              // 20
    virtual hknpShapeType::Enum getType() const;                                                               // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;                               // 30
    virtual hknpShapeSignals* getMutationSignals();                                                            // 38
    virtual int getNumberOfSupportVertices() const;                                                            // 40
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* verticesOut, int numVertices) const;             // 48
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* supportingVertexOut) const;     // 50
    virtual void convertVertexIdsToVertices(const int* vertexIds, hkcdVertex* verticesOut) const;             // 58
    virtual int getNumberOfFaces() const;                                                                      // 60
    virtual void getFaceInfo(int faceIndex, hkVector4f& faceNormalOut, int& numVerticesOut) const;            // 68
    virtual int getFaceVertices(int faceIndex, hkVector4f& faceNormalOut, hkcdVertex* const verticesOut) const;   // 70
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& up, const hkcdGsk::Cache* cache,
                                  bool useCache, unsigned int numCacheVertices, hkVector4f& faceNormalOut,
                                  int& numVerticesOut) const;                                                  // 78
    virtual float calcMinAngleBetweenFaces() const;                                                            // 80
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactPointsOut) const;           // 88
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float distance, int shapeFlags,
                                          hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;        // 90
    virtual hknpShapeKeyMask* createShapeKeyMask() const;                                                      // 98
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;                                          // A0

    hkUint16 m_flags;                       // 10
    hkUint8 m_numShapeKeyBits;              // 12
    hkUint8 m_dispatchType;                 // 13
    float unk14;                            // 14: not touched by the constructor
    hkUint64 m_userData;                    // 18
    hkRefCountedProperties* m_properties;   // 20
    hkUint64 unk28;                         // 28: not touched by the constructor
};

class hknpCompositeShape : public hknpShape
{
public:
    virtual const hkClass* getClassType() const;   // 10

    // 30..58: a sparse map the constructor builds in place (0x28 bytes); the last dword is -1 afterwards.
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    int unk58;
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;                // 00
        int m_shapeIndex;                   // 04
    };

    virtual int calcSize() const;                                                               // 20
    virtual hknpShapeType::Enum getType() const;                                                // 28
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;               // 30
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;                           // A0

    int m_numLevelsOfDetail;                        // 60
    LevelOfDetailInfo m_infos[8];                   // 64
    const hknpShape* m_shapes[8];                   // A8
    hkUint32 m_shapesMemorySizes[8];                // E8
    int m_indexCurrentShapeOnSpu;                   // 108
    const hknpShape* m_currentShapePpuAddress;      // 110
    hkAabb m_maximumAabb;                           // 120
};

// src: PC_PDB_2019 0x141f92c50
int hknpLodShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const
{
    const int lod = hkMath::min2(config.m_levelOfDetail, m_numLevelsOfDetail - 1);
    GetShapeKeysConfig childConfig = config;
    childConfig.m_parentShapeKeyPath.push(lod, m_numShapeKeyBits);
    const hkUint32 childPreviousKey = ((previousKey + 1) << m_numShapeKeyBits) - 1;
    return m_shapes[lod]->getShapeKeys(shapeKeysOut, capacity, childPreviousKey, childConfig);
}
}   // namespace f4m_141f92c50

// @f4 0x141f92d20
namespace f4m_141f92d20 {
struct hknpShapeCollector;

class hknpShape {
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void vfunc58();
    virtual void vfunc60();
    virtual void vfunc68();
    virtual void vfunc70();
    virtual void vfunc78();
    virtual void vfunc80();
    virtual void vfunc88();
    virtual void vfunc90();
    virtual void vfunc98();
    virtual void vfuncA0();
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    uint64_t unk08;
    uint16_t unk10;
    uint8_t m_numShapeKeyBits;
    uint8_t unk13;
    uint32_t unk14;
};

class hknpCompositeShape : public hknpShape {
public:
    uint64_t pad18[9];
};

class hknpLodShape : public hknpCompositeShape {
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;

    int m_numLevelsOfDetail;
    uint32_t m_infos[16];
    uint32_t padA4;
    const hknpShape* m_shapes[8];
};

template <class T, int N>
struct hkFixedInplaceArray {
    hkFixedInplaceArray() : m_size(0) {}

    T& expandOne() {
        return m_data[m_size++];
    }

    T m_data[N];
    int m_size;
};

// src: PC_PDB_2019 0x141f92d20
int hknpLodShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const {
    hkFixedInplaceArray<unsigned int, 10> strippedKeys;
    int count = numKeys < 10 ? numKeys : 10;
    for (int i = 0; i < count; ++i) {
        strippedKeys.expandOne() = ((keys[i] + 1) << m_numShapeKeyBits) - 1;
    }
    uint8_t shift = static_cast<uint8_t>(32 - m_numShapeKeyBits);
    int lodIndex = static_cast<int>(keys[0] >> shift);
    return m_shapes[lodIndex]->getLeafShapes(strippedKeys.m_data, count, collector);
}
}   // namespace f4m_141f92d20

// @f4 0x141f92dd0
namespace f4m_141f92dd0 {
// Used-bits mask of a shape key for each key size in bits.
extern const hkUint32 DAT_142dbe8c0[];

struct hknpCollisionQueryContext;
struct hknpCollisionFilter;
struct hknpBody;
struct hknpShapeKeyMask;
class hkTransformf;
class hknpShape;

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;           // 0x4: number of key bits used

    void appendSubKey(unsigned int subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & DAT_142dbe8c0[m_size]);
        m_size += numBits;
    }
};

// src: PDB 1.10.155
struct hknpQueryFilterData
{
    unsigned short m_materialId;                     // 0x0
    unsigned short m_materialIdPadding;              // 0x2
    hkPadSpu<unsigned int> m_collisionFilterInfo;    // 0x4
    hkPadSpu<unsigned __int64> m_userData;           // 0x8
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;          // 0x8
    unsigned __int8 m_levelOfDetail;           // 0x18
};

// src: PDB 1.10.155
struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;   // 0x20
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const*> m_body;                        // 0x0
    hkPadSpu<hknpShape const*> m_rootShape;                  // 0x8
    hkPadSpu<hknpShape const*> m_parentShape;                // 0x10
    hknpShapeKeyPath m_shapeKeyPath;                         // 0x18
    hkPadSpu<hkTransformf const*> m_shapeToWorld;            // 0x20
    hkPadSpu<hknpShapeKeyMask const*> m_shapeKeyMask;        // 0x28
    hkPadSpu<float> m_shapeConvexRadius;                     // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;                  // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;                 // 0x38
    hkVector4f m_shapeScale;                                 // 0x40
    hkVector4f m_shapeScaleOffset;                           // 0x50
};

// src: PDB 1.10.155
class hknpShape
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                               hknpShapeQueryInfo const& queryShapeInfo,
                               hknpQueryFilterData const& targetShapeFilterData,
                               hknpShapeQueryInfo const& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

protected:
    char m_shapePadding[0x12 - sizeof(void*)];   // 0x8
    unsigned __int8 m_numShapeKeyBits;           // 0x12
};

// src: PDB 1.10.155
class hknpLodShape : public hknpShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;
        float m_maxShrink;
    };

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                               hknpShapeQueryInfo const& queryShapeInfo,
                               hknpQueryFilterData const& targetShapeFilterData,
                               hknpShapeQueryInfo const& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    char m_lodPadding[0x60 - 0x18];         // 0x18
    int m_numLevelsOfDetail;                // 0x60
    LevelOfDetailInfo m_infos[8];           // 0x64
    const hknpShape* m_shapes[8];           // 0xa8
};

// src: PC_PDB_2019 0x141f92dd0
void hknpLodShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, hknpAabbQuery const& query,
                                 hknpShapeQueryInfo const& queryShapeInfo,
                                 hknpQueryFilterData const& targetShapeFilterData,
                                 hknpShapeQueryInfo const& targetShapeInfo,
                                 hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.m_levelOfDetail < lod)
        lod = query.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetLodShapeInfo, hits, nmpInOut);
}
}   // namespace f4m_141f92dd0

// @f4 0x141f92f30
namespace f4m_141f92f30 {
extern const hkUint32 DAT_142dbe8c0[256];

struct hknpShapeKeyPath {
    hkUint32 m_key;
    int m_size;

    void appendSubKey(hkUint32 subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & DAT_142dbe8c0[m_size]);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    hkUint32 m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
class hknpCollisionQueryCollector;

struct hknpCollisionQuery {
    uint8_t pad[0x18];
    hkUint8 m_levelOfDetail;
    uint8_t pad2[0x30];
};


struct hknpQueryFilterData;

struct hknpAabbQuery : public hknpCollisionQuery {
};

class hkAabb;

struct hknpShape {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
};

struct hknpLodShape {
    uint8_t pad[0x12];
    hkUint8 m_numShapeKeyBits;
    uint8_t pad1[0x60 - 0x13];
    int m_numLevelsOfDetail;
    uint8_t pad2[168 - 100];
    const hknpShape* m_shapes[8];

    // src: PC_PDB_2019 0x141f92f30
    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;
};

void hknpLodShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.m_levelOfDetail < lod)
        lod = query.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetLodShapeInfo, collector, nmpInOut);
}
}   // namespace f4m_141f92f30
