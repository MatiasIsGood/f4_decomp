// src/f4staging/f4blk_141740000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e000
namespace f4m_14174e000 {
uint8_t* FUN_14174e000(uint8_t* base, int32_t index)
{
    return base + (int64_t)index * 32;
}
}   // namespace f4m_14174e000

// @f4 0x14174e010
namespace f4m_14174e010 {
extern void* DAT_145b03138;

void* FUN_14174e010()
{
    return DAT_145b03138;
}
}   // namespace f4m_14174e010

// @f4 0x14174e020
namespace f4m_14174e020 {
struct Obj_14174e020
{
    double f;
};

double FUN_14174e020(Obj_14174e020* p)
{
    return p->f;
}
}   // namespace f4m_14174e020

// @f4 0x14174e030
namespace f4m_14174e030 {
// src: PC_PDB_2019 0x14174e030  hkRotationd const& hkTransformd::getRotation() const
struct FUN_14174e030
{
    FUN_14174e030();
};

FUN_14174e030::FUN_14174e030()
{
}
}   // namespace f4m_14174e030

// @f4 0x14174e040
namespace f4m_14174e040 {
// src: PC_PDB_2019 0x14174e040  int hkArrayBase<unsigned char*>::FUN_14174e040() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_14174e040() const;
};

int hkArrayBase::FUN_14174e040() const
{
    return size;
}
}   // namespace f4m_14174e040

// @f4 0x14174e050
namespace f4m_14174e050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkArray
{
    uint8_t unknown000[8];
    int unknown008;
    int unknown00c;
};

struct hkMemoryTrack
{
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray m_sectors;
};

int FUN_14174e050(const hkMemoryTrack* object)
{
    return (object->m_numSectorsUnloaded - 1 + object->m_sectors.unknown008) * object->m_numBytesPerSector + object->m_numBytesLastSector;
}
}   // namespace f4m_14174e050

// @f4 0x14174e060
namespace f4m_14174e060 {
// src: PC_PDB_2019 0x14174e060
class hkVector4d;
class hkTransformd {
public:
    class hkVector4d const & getTranslation() const;
};

class hkVector4d const & hkTransformd::getTranslation() const
{
    return *reinterpret_cast<class hkVector4d const*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace f4m_14174e060

// @f4 0x14174e070
namespace f4m_14174e070 {
unsigned char* FUN_14174e070(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e070

// @f4 0x14174e080
namespace f4m_14174e080 {
unsigned char* FUN_14174e080(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e080

// @f4 0x14174e090
namespace f4m_14174e090 {
struct HashSlot_141748b20;
struct HashTable_141748b20;

struct HashSlot_14174e090
{
    uint32_t value;                      
};

struct HashTable_14174e090
{
    uint8_t* data;                       
    int32_t size;                        
    uint32_t capacity;                   
};

struct Container_14174e090
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    HashTable_14174e090* table;                    
    void* key;                           
};
void FUN_1414d7140(HashSlot_141748b20*,void*,HashTable_141748b20*,int,int);

void FUN_14174e090(Container_14174e090* container)
{
    HashTable_14174e090* table = container->table;
    int needed = table->size + 1;
    const int capacity = table->capacity & 0x3FFFFFFF;

    if (capacity < needed)
    {
        HashSlot_14174e090 slot;
        const int doubled = capacity + capacity;
        if (needed < doubled)
            needed = doubled;
        FUN_1414d7140((HashSlot_141748b20*)&slot, container->key, (HashTable_141748b20*)table, needed, 1);
    }

    container->table->data[container->table->size] = 0;
}
}   // namespace f4m_14174e090

// @f4 0x14174e0f0
namespace f4m_14174e0f0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_14174e0f0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_14174e0f0

// @f4 0x14174e100
namespace f4m_14174e100 {
unsigned char* FUN_14174e100(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_14174e100

// @f4 0x14174e110
namespace f4m_14174e110 {
unsigned char* FUN_14174e110(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_14174e110

// @f4 0x14174e120
namespace f4m_14174e120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


void* FUN_14174e120(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m0 = 0;
    return value;
}
}   // namespace f4m_14174e120

// @f4 0x14174e130
namespace f4m_14174e130 {
// src: PC_PDB_2019 0x14174e130  
struct FUN_14174e130
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int FUN_14174e130::get() const
{
    return value;
}
}   // namespace f4m_14174e130

// @f4 0x14174e140
namespace f4m_14174e140 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TrackData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x4];
    uint32_t unknown00c;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

struct hkMemoryTrackStreamWriter
{
    uint8_t unknown000[0x10];
    TrackData* data;
};

int FUN_14174e140(const hkMemoryTrackStreamWriter* object)
{
    TrackData* data = object->data;
    uint32_t value = data->unknown00c - 1;
    value += data->unknown018;
    value *= data->unknown000;
    value += data->unknown004;
    return value;
}
}   // namespace f4m_14174e140

// @f4 0x14174e160
namespace f4m_14174e160 {
// src: PC_PDB_2019 0x14174e160  hkRefPtr<hkStreamWriter>::val
struct hkRefPtr
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkRefPtr::val() const
{
    return ptr;
}
}   // namespace f4m_14174e160

// @f4 0x14174e170
namespace f4m_14174e170 {
int FUN_141891a10();

CRITICAL_SECTION* FUN_14174e170(CRITICAL_SECTION* section, DWORD spinCount)
{
    DWORD count = spinCount;
    if (count == 0)
        count = FUN_141891a10() * 1000;
    InitializeCriticalSectionAndSpinCount(section, count);
    return section;
}
}   // namespace f4m_14174e170

// @f4 0x14174e1a0
namespace f4m_14174e1a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_14174e1a0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_14174e1a0

// @f4 0x14174e1c0
namespace f4m_14174e1c0 {
void FUN_14174e240();

void FUN_14174e1c0(void)
{
    FUN_14174e240();
    return;
}
}   // namespace f4m_14174e1c0

// @f4 0x14174e1d0
namespace f4m_14174e1d0 {
struct ThreadState_14174e1d0
{
    void* handle;           
    uint64_t threadId;      
};

struct ThreadStatus_14174e1d0
{
    int32_t code;           
};

ThreadStatus_14174e1d0* FUN_14174e1d0(ThreadState_14174e1d0* state, ThreadStatus_14174e1d0* status, LPTHREAD_START_ROUTINE startAddress, void* parameter, uint32_t reserved, int32_t stackSize)
{
    HANDLE handle = CreateThread(0, (SIZE_T)stackSize, startAddress, parameter, 0, (LPDWORD)&stackSize);
    state->handle = handle;
    if (handle == 0)
    {
        status->code = 1;
    }
    else
    {
        status->code = 0;
        state->threadId = (uint32_t)stackSize;
    }
    return status;
}
}   // namespace f4m_14174e1d0

// @f4 0x14174e240
namespace f4m_14174e240 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void *, uint32_t);

void FUN_14174e240(int64_t *argument1)
{
  if (*argument1 != 0) {
    WaitForSingleObject((void *)(*argument1), (uint32_t)(0xffffffff));
    CloseHandle((void *)(*argument1));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_14174e240

// @f4 0x14174e280
namespace f4m_14174e280 {
struct ThreadState_14174e280
{
    void* handle;                    
};

uint32_t FUN_14174e280(ThreadState_14174e280* state)
{
    void* handle = state->handle;
    if (handle == 0)
        return (uint32_t)handle + 2;

    DWORD exitCode;
    GetExitCodeThread(handle, &exitCode);

    return exitCode == 0x103;
}
}   // namespace f4m_14174e280

// @f4 0x14174e2e0
namespace f4m_14174e2e0 {
// src: PC_PDB_2019 0x14174e2e0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// Thread utilities of the engine.
class hkThread
{
public:
    static size_t getMyThreadId();
};

// src: PC_PDB_2019 0x14174e2e0
size_t hkThread::getMyThreadId()
{
    return static_cast<size_t>(GetCurrentThreadId());
}
}   // namespace f4m_14174e2e0

// @f4 0x14174e400
namespace f4m_14174e400 {
class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkMatrix3f
{
public:
    void setMulInverse(const hkMatrix3f& a, const class hkRotationf& b);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
public:
    void set(const hkQuaternionf& q);
};

struct hkMassProperties
{
    float m_volume;                 // 0x00
    float m_mass;                   // 0x04
    hkVector4f m_centerOfMass;      // 0x10
    hkMatrix3f m_inertiaTensor;     // 0x20
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* props) const;

    float m_volume;                 // 0x00
    float m_mass;                   // 0x04
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;      // 0x10
    hkVector4f m_inertiaTensor;     // 0x20
    hkQuaternionf m_majorAxisSpace; // 0x30
};

// src: PC_PDB_2019 0x14174e400
void hkDiagonalizedMassProperties::unpack(hkMassProperties* props) const
{
    hkRotationf r;
    r.set(m_majorAxisSpace);

    hkMatrix3f r2;
    const __m128 it = m_inertiaTensor.m_quad;
    r2.m_col0.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0x00), r.m_col0.m_quad);
    r2.m_col1.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0x55), r.m_col1.m_quad);
    r2.m_col2.m_quad = _mm_mul_ps(_mm_shuffle_ps(it, it, 0xaa), r.m_col2.m_quad);

    props->m_inertiaTensor.setMulInverse(r2, r);
    props->m_volume = m_volume;
    const float mass = m_mass;
    const __m128 com = m_centerOfMass.m_quad;
    props->m_mass = mass;
    props->m_centerOfMass.m_quad = com;
}
}   // namespace f4m_14174e400

// @f4 0x14174e830
namespace f4m_14174e830 {
// src: PC_PDB_2019 0x14174e830
// The helper has no name in the development build's symbols; it stores the
// fourth component of a four-float vector into every lane of another.

extern "C" void FUN_14174e830(__m128i* out, const __m128i* a)
{
    *out = _mm_shuffle_epi32(*a, 0xFF);
}
}   // namespace f4m_14174e830

// @f4 0x14174e840
namespace f4m_14174e840 {
extern __declspec(align(16)) const float DAT_142dc3ea0[4];
extern __declspec(align(16)) const float DAT_142dc3ec0[4];

void FUN_14174e840(const __m128* src, __m128* dst)
{
    __m128 v0 = src[0];
    dst[0] = v0;

    __m128 mask0 = _mm_load_ps(DAT_142dc3ea0);
    __m128 v1 = _mm_and_ps(src[1], mask0);
    mask0 = _mm_andnot_ps(mask0, v0);
    v1 = _mm_or_ps(v1, mask0);
    dst[0] = v1;

    __m128 mask1 = _mm_load_ps(DAT_142dc3ec0);
    __m128 v2 = _mm_and_ps(src[2], mask1);
    mask1 = _mm_andnot_ps(mask1, v1);
    v2 = _mm_or_ps(v2, mask1);
    dst[0] = v2;
}
}   // namespace f4m_14174e840

// @f4 0x14174e880
namespace f4m_14174e880 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkIntVector
{
    __m128i m_quad;

    void storeAsFloat32BitRepresentation(hkVector4f& out) const;
};

// src: PC_PDB_2019 0x14174e880
void hkIntVector::storeAsFloat32BitRepresentation(hkVector4f& out) const
{
    out.m_quad = *reinterpret_cast<__m128 const*>(&m_quad);
}
}   // namespace f4m_14174e880

// @f4 0x14174e890
namespace f4m_14174e890 {
void FUN_14174e890(const void* src, __m128* out)
{
    __m128i packed = _mm_castpd_si128(_mm_load_sd((const double*)src));
    __m128i widened = _mm_unpacklo_epi16(_mm_setzero_si128(), packed);
    __m128 floats = _mm_cvtepi32_ps(widened);
    __m128i last = _mm_shuffle_epi32(widened, 0xff);
    *out = _mm_mul_ps(_mm_castsi128_ps(last), floats);
}
}   // namespace f4m_14174e890

// @f4 0x14174e8b0
namespace f4m_14174e8b0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_14174e8b0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_14174e8b0

// @f4 0x14174e8d0
namespace f4m_14174e8d0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_14174e8d0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_14174e8d0

// @f4 0x14174eb20
namespace f4m_14174eb20 {
struct Matrix_14174eb20
{
    __m128 rows[3];                       
};

struct Source_14174eb20
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint16_t scale0;                      
    uint16_t scale1;                      
    uint16_t scale2;                      
    uint16_t scale3;                      
};

void FUN_1416a3850(void* matrix, const void* source);
void FUN_14169cad0(void* destination, const Matrix_14174eb20* scaled, const Matrix_14174eb20* matrix);

void FUN_14174eb20(Source_14174eb20* source, void* destination)
{
    Matrix_14174eb20 matrix;
    Matrix_14174eb20 scaled;

    FUN_1416a3850(&matrix, &source->unk10);

    __m128d raw = _mm_load_sd((const double*)&source->scale0);
    __m128 zero = _mm_setzero_ps();
    __m128 lanes = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_castps_si128(zero), _mm_castpd_si128(raw)));

    __m128 s0 = _mm_shuffle_ps(lanes, lanes, 0);
    __m128 s1 = _mm_shuffle_ps(lanes, lanes, 0x55);
    __m128 s2 = _mm_shuffle_ps(lanes, lanes, 0xaa);

    __m128 r0 = _mm_mul_ps(s0, matrix.rows[0]);
    __m128 r1 = _mm_mul_ps(s1, matrix.rows[1]);
    __m128 r2 = _mm_mul_ps(s2, matrix.rows[2]);

    scaled.rows[0] = r0;
    scaled.rows[1] = r1;
    scaled.rows[2] = r2;

    FUN_14169cad0(destination, &scaled, &matrix);
}
}   // namespace f4m_14174eb20

// @f4 0x14174ec70
namespace f4m_14174ec70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 DAT_143828570;

void FUN_14174ec70(const hknpMotion* object, hkVector4f& result)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, DAT_143828570);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    result.value = sum;
}
}   // namespace f4m_14174ec70
