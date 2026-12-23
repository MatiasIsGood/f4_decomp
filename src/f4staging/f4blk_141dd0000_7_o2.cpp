// src/f4staging/f4blk_141dd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141dd7070
namespace f4m_141dd7070 {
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
void FUN_141dd7070(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dd7070

// @f4 0x141dd70c0
namespace f4m_141dd70c0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSClothParameterizedWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSClothParameterizedWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dd70c0

// @f4 0x141dd7120
namespace f4m_141dd7120 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x58];
	unsigned char u58;
};

struct Arg1
{
	unsigned char u0;
};



Arg1* FUN_141dd7120(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = (unsigned char)apThis->u58;
	return apArg1;
}
}   // namespace f4m_141dd7120

// @f4 0x141dd7130
namespace f4m_141dd7130 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141dd7130(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141dd7130

// @f4 0x141dd7160
namespace f4m_141dd7160 {
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i FUN_141dd7160(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}
}   // namespace f4m_141dd7160

// @f4 0x141dd7180
namespace f4m_141dd7180 {
extern "C" void FUN_1416540a0(void* out, void* a, void* b);

extern "C" void* FUN_141dd7180(void* out, void* a, void* b, void* c)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(a) + 0x40;
    uint16_t off = *reinterpret_cast<uint16_t*>(p + 2);
    void* src = p + off;
    __m128 tmp;
    FUN_1416540a0(&tmp, b, src);
    __m128 v = _mm_mul_ps(*reinterpret_cast<__m128*>(c), tmp);
    __m128 x = _mm_shuffle_ps(v, v, 0x00);
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 z = _mm_shuffle_ps(v, v, 0xAA);
    __m128 r = _mm_add_ps(_mm_add_ps(y, x), z);
    *reinterpret_cast<__m128*>(out) = r;
    return out;
}
}   // namespace f4m_141dd7180

// @f4 0x141dd75f0
namespace f4m_141dd75f0 {
// src: PC_PDB_2019 0x141dd75f0

class hknpModifier
{
public:
    virtual ~hknpModifier() {}
};

class hknpBackfaceCollisionModifier : public hknpModifier
{
public:
    virtual int getEnabledFunctions();
};

int hknpBackfaceCollisionModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace f4m_141dd75f0

// @f4 0x141dd7600
namespace f4m_141dd7600 {
extern __m128 DAT_142dba620;
uint32_t FUN_141dd71f0(uint8_t *, uint8_t *, bool);

void FUN_141dd7600(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    uint32_t *v1;
    int64_t v2;
    uint32_t v3;
    int v4;
    __m128 v5;
    __m128 v6;

    if (((*(int64_t *)(a3 + 0x20) == 0) || (*(char *)(*(int64_t *)(a3 + 0x20) + 0x10) == '\0')) && ((*(int64_t *)(a4 + 0x20) == 0 || (*(char *)(*(int64_t *)(a4 + 0x20) + 0x10) == '\0')))) {
        v3 = FUN_141dd71f0(a3,(uint8_t *)(a5 + 0x10),true);
        if ((v3 == 0) && (v3 = FUN_141dd71f0(a4,(uint8_t *)(a5 + 0x10),false), v3 == 0)) {
            *(uint32_t *)(*(int64_t *)(a5 + 0xa8) + 0x24) = *(uint32_t *)(*(int64_t *)(a5 + 0xa8) + 0x24) & 0xfffffdff;
        }
        else {
            v2 = *(int64_t *)(a5 + 0xa8);
            v6 = _mm_shuffle_ps(_mm_load_ss((float *)(a5 + 4)), _mm_load_ss((float *)(a5 + 4)), 0);
            v1 = (uint32_t *)(v2 + 0x24);
            *v1 = *v1 | 0x200;
            v5 = _mm_cmplt_ps(_mm_setzero_ps(), v6);
            v4 = _mm_movemask_ps(v5);
            if (v4 != 0) {
                v5 = _mm_mul_ps(*(__m128 *)(*(int64_t *)(a2 + 0x18) + 0x60), v6);
                v5 = _mm_max_ps(v5, _mm_setzero_ps());
                v5 = _mm_min_ps(v5, DAT_142dba620);
                v5 = _mm_castsi128_ps(_mm_cvttps_epi32(v5));
                *(short *)(v2 + 0xc) = v5.m128_u16[0];
            }
        }
    }
    return;
}
}   // namespace f4m_141dd7600

// @f4 0x141dd76e0
namespace f4m_141dd76e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x44];
    int m44; // +0x44
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object6
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

Object4* FUN_1414d7700(void*, int, void*, void*);

void FUN_141dd76e0(void* apArg1, unsigned short apArg2, void* apArg3, Object2* apArg4, void* apArg5, Object* apArg6, void* apArg7, Object6* apArg8, Object3* apArg9)
{
    Object4* value2;
    if (apArg6->m20 == 0)
    {
        value2 = 0;
    }
    else
    {
        Object4* result = (Object4*)(FUN_1414d7700(apArg6->m20, 0xf601, apArg3, apArg4));
        value2 = result;
    }
    if (apArg4 != 0)
    {
        apArg9->m4 = apArg4->m44;
    }
    if ((value2 != 0 && value2->m18 > 0) && apArg2 != 0xffff)
    {
        Object5* value4 = (Object5*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)apArg2) * 3) * 8);
        apArg9->m8 = (void*)(unsigned __int64)(unsigned int)(*(int*)((uint8_t*)value2->m10 + (((unsigned __int64)(unsigned int)apArg2) * 3) * 8 + 0x14));
        if ((apArg9->m4 & 0x7f) != 0x1e)
        {
            return;
        }
        apArg9->m4 = value4->m10;
        return;
    }
    if (apArg8 != 0)
    {
        apArg9->m8 = apArg8->m18;
    }
}
}   // namespace f4m_141dd76e0
