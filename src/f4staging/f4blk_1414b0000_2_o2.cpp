// src/f4staging/f4blk_1414b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1414b2020
namespace f4m_1414b2020 {
struct Arg_1414b2020 { uint16_t v; };

struct SignalSlot_1414b2020 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b2020() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_1414b2020 arg) = 0;
};

struct Signal_1414b2020 {
    uintptr_t slots;

    void Fire(Arg_1414b2020 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b2020
void Signal_1414b2020::Fire(Arg_1414b2020 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b2020* cur = reinterpret_cast<SignalSlot_1414b2020*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b2020* next = reinterpret_cast<SignalSlot_1414b2020*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b2020

// @f4 0x1414b2250
namespace f4m_1414b2250 {
// Havok/Physics/Physics/Dynamics/Material/hknpMaterialLibrary.cpp

class hknpSurfaceVelocity;

int FUN_141655100(const void* buf1, const void* buf2, int n); // hkString::memCmp

class hknpMaterial
{
public:
	hkStringPtr m_name;                                                     // 0x00
	unsigned int m_isExclusive;                                             // 0x08
	unsigned int m_flags;                                                   // 0x0c
	unsigned char m_triggerType;                                            // 0x10
	unsigned char m_triggerManifoldTolerance;                                // 0x11
	unsigned short m_dynamicFriction;                                        // 0x12
	unsigned short m_staticFriction;                                         // 0x14
	unsigned short m_restitution;                                            // 0x16
	unsigned char m_frictionCombinePolicy;                                   // 0x18
	unsigned char m_restitutionCombinePolicy;                                // 0x19
	unsigned short m_weldingTolerance;                                       // 0x1a
	float m_maxContactImpulse;                                               // 0x1c
	float m_fractionOfClippedImpulseToApply;                                 // 0x20
	unsigned char m_massChangerCategory;                                     // 0x24
	unsigned short m_massChangerHeavyObjectFactor;                           // 0x26
	unsigned short m_softContactForceFactor;                                 // 0x28
	unsigned short m_softContactDampFactor;                                  // 0x2a
	unsigned char m_softContactSeperationVelocity;                           // 0x2c
	hknpSurfaceVelocity* m_surfaceVelocity;                                  // 0x30
	unsigned short m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance; // 0x38
	unsigned __int64 m_userData;                                             // 0x40
	bool m_isShared;                                                        // 0x48

	hkBool operator==(const hknpMaterial& other) const
	{
		return m_name == other.m_name
			&& FUN_141655100(&m_isExclusive, &other.m_isExclusive, sizeof(hknpMaterial) - 16) == 0;
	}
};

// hkArrayBase<hknpMaterial>::indexOf  // src: PC_PDB_2019 0x1414b2250
// The counter is reached through a reference, so the loop is not rebuilt
// around a strength-reduced element pointer.
int FUN_1414b2250(const hkArrayBase<hknpMaterial>& arr, const hknpMaterial& t, int startIdx, int endIdx)
{
	if (endIdx < 0)
	{
		endIdx = arr.getSize();
	}
	int& i = startIdx;
	for (; i < endIdx; ++i)
	{
		if (arr[i] == t)
		{
			return i;
		}
	}
	return -1;
}
}   // namespace f4m_1414b2250

// @f4 0x1414b2340
namespace f4m_1414b2340 {
struct hknpMaterialId
{
    uint16_t m_value;
};

struct hkStringPtr
{
    void* m_ptr;
};

struct hknpMaterial
{
    hkStringPtr m0;
    uint32_t m_nextFree;
    uint8_t pad0c[0x10];
    float m1c;
    uint8_t pad20[0x2c];
};

struct hkFreeListArrayElement_hknpMaterial
{
    hknpMaterial m_value;
};

struct hknpMaterial_FreeListArrayOperations;

template <typename T, typename Id, int N, typename Ops>
struct hkFreeListArray;

template <>
struct hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>
{
    hkFreeListArrayElement_hknpMaterial* m_elements;
    uint64_t pad08;
    int m_firstFree;

    void release(hknpMaterialId index);
};

extern "C" void FUN_1414b01c0(hkStringPtr* ptr);
extern "C" void FUN_1414b0880(hknpMaterial* material);

// src: PC_PDB_2019 0x1414b2340
void hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial_FreeListArrayOperations>::release(hknpMaterialId index)
{
    hknpMaterial* element = &this->m_elements[index.m_value].m_value;
    FUN_1414b01c0(&element->m0);
    int previous = this->m_firstFree;
    if (element != 0)
        FUN_1414b0880(element);
    element->m_nextFree = previous;
    element->m1c = -1.0f;
    this->m_firstFree = index.m_value;
}
}   // namespace f4m_1414b2340

// @f4 0x1414b23a0
namespace f4m_1414b23a0 {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct FormatContext_1414b23a0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;             
};

extern char DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

void* FUN_1414b23a0(FormatContext_1414b23a0* context, int* result, uint32_t limit)
{
    int value = (int)(context->flags & 0x3fffffff);
    if (value < (int)limit)
    {
        FUN_1414d7140((HashSlot_1414b1e40*)result, (void*)&DAT_14382a4d0, (HashTable_1414b1e40*)context, limit, 0x50);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_1414b23a0

// @f4 0x1414b23f0
namespace f4m_1414b23f0 {
struct FloatFieldObject_1414b23f0
{
    uint64_t unk00;              
    uint32_t value;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t floatBits;          
};

void FUN_1414b0880(FloatFieldObject_1414b23f0* object);

void FUN_1414b23f0(FloatFieldObject_1414b23f0* object, uint32_t value)
{
    if (object != NULL)
        FUN_1414b0880(object);
    object->floatBits = 0xbf800000;
    object->value = value;
}
}   // namespace f4m_1414b23f0

// @f4 0x1414b2500
namespace f4m_1414b2500 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    unsigned int m_state;
    unsigned char pad04[0x4];
    CRITICAL_SECTION m_criticalSection;
    unsigned char m_enabled;
    unsigned char pad31[0x7];
};

extern char DAT_142dba240[];
extern char DAT_142dba280[];
extern char DAT_142dba2c8[];
extern void* DAT_142c17538;
unsigned int FUN_14174e2e0();
void FUN_1416de070(void* context, void* buffer, unsigned int size);
void FUN_14174d030(void* context, const char* message);
int FUN_1416de030(unsigned int code, void* buffer, const void* tag, unsigned int line);
void FUN_1416de130(void* context);

// src: PC_PDB_2019 0x1414b2500
void hknpThreadSafetyCheck::acquireReadAccess()
{
    unsigned char buffer2[0x200];
    unsigned char buffer1[0x200];
    unsigned char context1[0x18];
    unsigned char context2[0x18];

    if (m_enabled == 0)
        return;
    EnterCriticalSection(&m_criticalSection);

    struct StateVal { unsigned int v; } oldState = { m_state };
    unsigned int shifted = oldState.v >> 8;
    if (shifted != 0xffffff && shifted != (FUN_14174e2e0() & 0xffffff))
    {
        FUN_1416de070(context1, buffer1, 0x200);
        FUN_14174d030(context1, DAT_142dba280);
        if (FUN_1416de030(0x7dfc5de7, buffer1, DAT_142dba240, 0x2e) != 0)
            __debugbreak();
        FUN_1416de130(context1);
    }

    m_state = (m_state & ~0x1fu) | ((m_state + 1) & 0x1fu);
    if ((m_state & 0x1fu) <= (oldState.v & 0x1fu))
    {
        FUN_1416de070(context2, buffer2, 0x200);
        FUN_14174d030(context2, DAT_142dba2c8);
        if (FUN_1416de030(0x5aa5c7a4, buffer2, DAT_142dba240, 0x34) != 0)
            __debugbreak();
        FUN_1416de130(context2);
    }

    LeaveCriticalSection(&m_criticalSection);
}
}   // namespace f4m_1414b2500

// @f4 0x1414b2700
namespace f4m_1414b2700 {
// src: PC_PDB_2019 0x1414b2700
class hknpThreadSafetyCheck
{
public:
    class State
    {
    public:
        State() {}
        explicit State(unsigned int v) : m_all(v) {}
        operator unsigned int() const { return m_all; }
        unsigned int getNumReaders() const { return m_numReaders; }
        unsigned int getNumWriters() const { return m_numWriters; }
        unsigned int getWriterThreadId() const { return m_writerThreadId; }
        void incNumWriters() { ++m_numWriters; }
    private:
        union
        {
            unsigned int m_all;
            struct
            {
                unsigned int m_numReaders : 5;
                unsigned int m_numWriters : 3;
                unsigned int m_writerThreadId : 24;
            };
        };
    };

    void acquireWriteAccess();

private:
    State m_state;                    // 00
    __declspec(align(8)) unsigned char m_criticalSection[40];   // 08: hkCriticalSection
    hkBool m_enabled;                 // 30
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern char DAT_142dba348[];
extern char DAT_142dba240[];
extern char DAT_142dba390[];

extern "C" void FUN_1416de070(hkErrStream*, void*, int);
extern "C" void FUN_1416de130(hkErrStream*);
extern "C" hkErrStream& FUN_14174d030(hkErrStream&, const char*);
extern "C" uint64_t FUN_14174e2e0(void);
extern "C" int FUN_1416de030(int, const char*, const char*, int);

void hknpThreadSafetyCheck::acquireWriteAccess()
{
    if (!m_enabled)
        return;

    EnterCriticalSection(m_criticalSection);

    char b1[0x200];
    char b2[0x200];
    char b3[0x200];
    unsigned char os1[0x18];
    unsigned char os2[0x18];
    unsigned char os3[0x18];

    State state = m_state;
    if (state.getNumReaders() != 0)
    {
        hkErrStream* ostr = (hkErrStream*)os3;
        FUN_1416de070(ostr, b1, 0x200);
        FUN_14174d030(*ostr, DAT_142dba348);
        if (FUN_1416de030(0x34bea5d5, b1, DAT_142dba240, 0x60))
            __debugbreak();
        FUN_1416de130(ostr);
    }

    unsigned int writer = state.getWriterThreadId();
    if (writer != 0xffffff)
    {
        if (writer != ((unsigned int)FUN_14174e2e0() & 0xffffff))
        {
            hkErrStream* ostr = (hkErrStream*)os2;
            FUN_1416de070(ostr, b2, 0x200);
            FUN_14174d030(*ostr, DAT_142dba390);
            if (FUN_1416de030(0x1ef3f6c, b2, DAT_142dba240, 0x64))
                __debugbreak();
            FUN_1416de130(ostr);
        }
    }

    unsigned int oldNumWriters = state.getNumWriters();
    m_state.incNumWriters();
    if (!(m_state.getNumWriters() > oldNumWriters))
    {
        hkErrStream* ostr = (hkErrStream*)os1;
        FUN_1416de070(ostr, b3, 0x200);
        FUN_14174d030(*ostr, "Writer overflow. Too many recursive writes?");
        if (FUN_1416de030(0x189408ef, b3, DAT_142dba240, 0x6a))
            __debugbreak();
        FUN_1416de130(ostr);
    }

    unsigned int threadId = (unsigned int)FUN_14174e2e0();
    m_state = State((threadId << 8) | (unsigned char)m_state);
    LeaveCriticalSection(m_criticalSection);
}
}   // namespace f4m_1414b2700

// @f4 0x1414b28c0
namespace f4m_1414b28c0 {
extern const char DAT_142dba240[];
extern const char DAT_142dba410[];
extern const char DAT_142dba460[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

uint64_t FUN_14174e2e0();
extern "C" void FUN_1416de070(void*, void*, int);
void FUN_14174d030(void*, const char*);
extern "C" int FUN_1416de030(int, void*, const char*, int);
extern "C" void FUN_1416de130(void*);

struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};

class hknpThreadSafetyCheck
{
public:
    void FUN_1414b28c0();

private:
    struct State
    {
        uint32_t readers : 5;
        uint32_t writers : 3;
        uint32_t threadId : 24;
    };

    State m_state;
    CriticalSection m_criticalSection;
    uint8_t m_enabled;
};

void hknpThreadSafetyCheck::FUN_1414b28c0()
{
    unsigned char assertBuf[512];
    unsigned char ostr[24];
    unsigned char countAssertBuf[512];
    unsigned char countOstr[24];

    if (m_enabled != 0)
    {
        EnterCriticalSection(&m_criticalSection);
        const State oldState = m_state;
        const uint32_t threadId = static_cast<uint32_t>(FUN_14174e2e0()) & 0xffffffu;
        if (oldState.threadId != threadId)
        {
            FUN_1416de070(ostr, assertBuf, 0x200);
            FUN_14174d030(ostr, DAT_142dba410);
            if (FUN_1416de030(0x4d7aa6c0, assertBuf, DAT_142dba240, 0x80) != 0)
                __debugbreak();
            FUN_1416de130(ostr);
        }

        --m_state.writers;
        if (m_state.writers >= oldState.writers)
        {
            FUN_1416de070(countOstr, countAssertBuf, 0x200);
            FUN_14174d030(countOstr, DAT_142dba460);
            if (FUN_1416de030(0x263a518c, countAssertBuf, DAT_142dba240, 0x86) != 0)
                __debugbreak();
            FUN_1416de130(countOstr);
        }

        if (m_state.writers == 0)
            m_state.threadId = 0xffffffu;
        LeaveCriticalSection(&m_criticalSection);
    }
}
}   // namespace f4m_1414b28c0

// @f4 0x1414b2a10
namespace f4m_1414b2a10 {
// src: PC_PDB_2019 0x1414b2a10  hknpThreadSafetyCheck::setEnabled
struct hknpThreadSafetyCheck
{
    uint8_t pad0[0x30];      // 0x00
    uint8_t enabled;          // 0x30
    void setEnabled(bool enabled);
};

void hknpThreadSafetyCheck::setEnabled(bool enabled)
{
    this->enabled = enabled;
}
}   // namespace f4m_1414b2a10

// @f4 0x1414b2a20
namespace f4m_1414b2a20 {
extern void (*DAT_142c17318)(void);

void FUN_1414b2a20(void)
{
    DAT_142c17318();
    return;
}
}   // namespace f4m_1414b2a20

// @f4 0x1414b2a30
namespace f4m_1414b2a30 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_1414b2a30(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1414b2a30

// @f4 0x1414b2a40
namespace f4m_1414b2a40 {
namespace BSHavokErrorStuff {
bool BSHavokErrorIsTrue();

// src: PC_PDB_2019 0x1414b2a40
bool BSHavokErrorIsTrue()
{
    return true;
}
}
}   // namespace f4m_1414b2a40

// @f4 0x1414b2a50
namespace f4m_1414b2a50 {
extern void (*DAT_142c17538)(void);

void FUN_1414b2a50(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_1414b2a50

// @f4 0x1414b2a60
namespace f4m_1414b2a60 {
extern uint64_t FUN_14174e2e0(void);

uint32_t FUN_1414b2a60(void)
{
  uint32_t value1;

  value1 = (uint32_t)FUN_14174e2e0();
  return value1 & 0xffffff;
}
}   // namespace f4m_1414b2a60

// @f4 0x1414b2b20
namespace f4m_1414b2b20 {
// src: PC_PDB_2019 0x1414b2b20 (hkMath::quadAsin, a copy inlined into hknpWorldBodyCommands.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 DAT_142db9e00;   // sign mask (0x80000000)
extern const __m128 DAT_142db9e30;   // pi / 2
extern const __m128 DAT_142db9e80;   // 1.0f
extern const __m128 DAT_142db9eb0;   // 0.5f
extern const __m128 DAT_142dba5b0;   // linearLimit
extern const __m128 DAT_142dba5c0;   // coeff4
extern const __m128 DAT_142dba5d0;   // coeff3
extern const __m128 DAT_142dba5e0;   // coeff2
extern const __m128 DAT_142dba5f0;   // coeff1
extern const __m128 DAT_142dba600;   // coeff0

namespace hkMath
{
    __m128 quadAsin_1414b2b20(__m128 xx);
}

__m128 hkMath::quadAsin_1414b2b20(__m128 xx)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, xx);
    const __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    x = _mm_min_ps(DAT_142db9e80, x);

    const __m128 linearMask = _mm_cmplt_ps(x, DAT_142dba5b0);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, x), DAT_142db9eb0);
    const __m128 bigMask = _mm_cmplt_ps(DAT_142db9eb0, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(DAT_142dba5c0, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dba5d0), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dba5e0), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dba5f0), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dba600), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_1414b2b20

// @f4 0x1414b2c20
namespace f4m_1414b2c20 {
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142dba5b0;
extern const __m128 DAT_142dba5c0;
extern const __m128 DAT_142dba5d0;
extern const __m128 DAT_142dba5e0;
extern const __m128 DAT_142dba5f0;
extern const __m128 DAT_142dba600;

// hkMath::asin  // src: PC_PDB_2019 0x1414b2c20
float FUN_1414b2c20(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(DAT_142db9e00, rr);
    a = _mm_min_ps(DAT_142db9e80, a);
    __m128 sign = _mm_and_ps(DAT_142db9e00, rr);

    __m128 lessLimit = _mm_cmplt_ps(a, DAT_142dba5b0);

    __m128 zGT = _mm_mul_ps(DAT_142db9eb0, _mm_sub_ps(DAT_142db9e80, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, DAT_142db9eb0);

    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(DAT_142dba5c0, z);
    zz = _mm_add_ps(DAT_142dba5d0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dba5e0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dba5f0, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(DAT_142dba600, zz);
    zz = _mm_mul_ps(zz, z);

    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(DAT_142db9e30, zzGT);

    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_cvtss_f32(_mm_xor_ps(zz, sign));
}
}   // namespace f4m_1414b2c20

// @f4 0x1414b2d30
namespace f4m_1414b2d30 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint64_t unk00;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

struct hknpBody {
    hkVector4 unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    hkVector4 unk30;
    hkVector4 unk40;
    hkAabb16 m_aabb;
    __m128 unk60;
    __m128 unk70;
    __m128 unk80;
};

struct hknpBodyManager {
    uint64_t unk00; uint64_t unk08;
    hknpBody* m_bodies;
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.value()]; }
};

class hkIntSpaceUtil {
public:
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
    void restoreAabb(const hkAabb16& aabbIn, hkAabb& aabbOut) const {
        hkIntVector zero; zero.setZero();
        hkIntVector iv; iv.load<4>((const hkUint32*)&aabbIn);
        hkIntVector lo; lo.setCombineHead16To32(zero, iv);
        hkIntVector hi; hi.setCombineTail16To32(zero, iv);
        hkVector4 fmin; lo.convertS32ToF32(fmin);
        hkVector4 fmax; hi.convertS32ToF32(fmax);
        fmin.mul(m_bitScaleInv);
        fmax.mul(m_bitScaleInv);
        fmin.sub(m_bitOffsetLow);
        fmax.sub(m_bitOffsetLow);
        aabbOut.m_min = fmin;
        aabbOut.m_max = fmax;
    }
};

struct hknpReadAccessScope {
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    void* vtbl00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0;
    uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120;
    uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178;
    hkIntSpaceUtil m_intSpaceUtil;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8;
    uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398;
    uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8;
    uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458;
    uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498;
    uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8;
    uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518;
    uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558;
    uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8;
    uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618;
    uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658;
    uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x1414b2d30
void hknpWorld::getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const {
    hknpReadAccessScope scope(m_threadSafetyCheck);
    const hknpBody& body = m_bodyManager.getBody(bodyId);
    m_intSpaceUtil.restoreAabb(body.m_aabb, aabbOut);
}
}   // namespace f4m_1414b2d30
