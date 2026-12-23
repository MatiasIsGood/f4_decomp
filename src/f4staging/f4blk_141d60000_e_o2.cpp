// src/f4staging/f4blk_141d60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>

// @f4 0x141d6e000
namespace f4m_141d6e000 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint32_t m_state;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint {
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    uint64_t m_data[6];
};

template <typename KEY>
struct hkMultiMapOperations {
    static __forceinline unsigned int hash(KEY key, unsigned int mod) { return ((unsigned int)key >> 4) * 2654435761u & mod; }
    static __forceinline hkBool32 isValid(KEY key) { return key != KEY(-1); }
    static __forceinline hkBool32 equal(KEY key0, KEY key1) { return key0 == key1; }
};

class Dummy;

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    typedef Dummy* Iterator;

    struct KeyValuePair {
        KEY key;
        VAL val;
    };

    void remove(Iterator it);

    __forceinline Iterator findKeyValue(KEY key, VAL val) const
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
            const KeyValuePair& pair = m_elem[i];
            if (OPS::equal(pair.key, key) && pair.val == val) {
                return (Iterator)(uint64_t)i;
            }
        }
        return (Iterator)(int64_t)(m_hashMod + 1);
    }

    __forceinline bool isValid(Iterator it) const { return (int)(int64_t)it <= m_hashMod; }

    __forceinline void removeKeyValue(KEY key, VAL val)
    {
        Iterator it = findKeyValue(key, val);
        if (isValid(it)) {
            remove(it);
        }
    }

    KeyValuePair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpWorld;

class hknpBSWorld {
public:
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId aConstraintId);

    const hknpConstraint& getConstraint(const hknpConstraintId& id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        const hknpConstraint& constraint = m_constraints[id.value()];
        m_threadSafetyCheck.releaseReadAccess();
        return constraint;
    }

    uint64_t m_header[37];
    hknpConstraint* m_constraints;
    uint64_t m_managers[172];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t m_world[16];
    hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator> ConstrainedBodyFromBody;
};

// src: PC_PDB_2019 0x141d6e000
void hknpBSWorld::removeConstraintBodyMapEntry(hknpWorld*, hknpConstraintId aConstraintId)
{
    const hknpConstraint& constraint = getConstraint(aConstraintId);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdA, constraint.m_bodyIdB);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdB, constraint.m_bodyIdA);
}
}   // namespace f4m_141d6e000

// @f4 0x141d6e130
namespace f4m_141d6e130 {
// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

// A counted Havok pointer.  src: modding community (hkRefPtr)
struct hkRefPtr {
    ~hkRefPtr() { object->removeReference(); }

    hkReferencedObject* object;
};

struct ShapeEntry {
    uint8_t unk00[0x20];
    hkRefPtr shape;
    uint8_t unk28[0x18];
};

// A Havok array.  src: modding community (hkArray)
struct ShapeEntryArray {
    ShapeEntry* data;
    int32_t size;
    int32_t capacityAndFlags;
};

extern ShapeEntryArray DAT_143851fa0;

// Releases every cached shape and empties the cache.
void FUN_141d6e130() {
    ShapeEntry* entry = DAT_143851fa0.data;
    ShapeEntry* last = DAT_143851fa0.data + DAT_143851fa0.size;
    for (; entry != last; ++entry) {
        entry->~ShapeEntry();
    }
    DAT_143851fa0.size = 0;
}
}   // namespace f4m_141d6e130

// @f4 0x141d6e6a0
namespace f4m_141d6e6a0 {
extern "C" float DAT_146542c50;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern "C" void FUN_141d6e780(void* object, Vector4* value);

void FUN_141d6e6a0(void* object, Vector4* source)
{
    float scale = DAT_146542c50;
    Vector4 result;
    result.x = scale * source->x;
    result.y = scale * source->y;
    result.z = scale * source->z;
    result.w = 0.0f;
    FUN_141d6e780(object, &result);
}
}   // namespace f4m_141d6e6a0

// @f4 0x141d6e6f0
namespace f4m_141d6e6f0 {
extern __declspec(align(16)) unsigned char DAT_142e3d180[];
extern __declspec(align(16)) unsigned char DAT_142e3d190[];
extern __declspec(align(16)) unsigned char DAT_142e3d1b0[];
extern unsigned char DAT_143851f00[];

void FUN_141d6e6f0(__int64 a0, __int64 a1)
{
    __m128 v1001;
    float v1002;
    __m128 v1003;
    __m128 v1004;
    __m128 v1005;
    __m128 v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 t5002;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 t5003;
    __m128 v1028;
    v1001 = (__m128)((__m128)(*(__m128*)DAT_142e3d180));
    v1002 = (float)((float)(*(float*)DAT_143851f00));
    v1003 = _mm_and_ps(v1001, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1004 = (__m128)(v1003);
    v1005 = _mm_shuffle_ps(v1004, v1003, (int)78);
    v1006 = _mm_or_ps(v1005, v1003);
    v1007 = (__m128)(v1006);
    v1008 = _mm_shuffle_ps(v1007, v1006, (int)177);
    v1009 = _mm_or_ps(v1008, v1006);
    t5001 = _mm_set_ss(v1002);
    v1010 = _mm_mul_ss(v1009, t5001);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)))), v1010);
    v1011 = (__m128)((__m128)(*(__m128*)DAT_142e3d190));
    v1012 = _mm_and_ps(v1011, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1013 = (__m128)(v1012);
    v1014 = _mm_shuffle_ps(v1013, v1012, (int)78);
    v1015 = _mm_or_ps(v1014, v1012);
    v1016 = (__m128)(v1015);
    v1017 = _mm_shuffle_ps(v1016, v1015, (int)177);
    v1018 = _mm_or_ps(v1017, v1015);
    t5002 = _mm_set_ss(v1002);
    v1019 = _mm_mul_ss(v1018, t5002);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 4)), v1019);
    v1020 = (__m128)((__m128)(*(__m128*)DAT_142e3d1b0));
    std::atomic_signal_fence(std::memory_order_seq_cst); v1021 = _mm_and_ps(v1020, *(__m128*)((char*)((__int64)(a0)) + 80));
    v1022 = (__m128)(v1021);
    v1023 = _mm_shuffle_ps(v1022, v1021, (int)78);
    v1024 = _mm_or_ps(v1023, v1021);
    v1025 = (__m128)(v1024);
    v1026 = _mm_shuffle_ps(v1025, v1024, (int)177);
    v1027 = _mm_or_ps(v1026, v1024);
    t5003 = _mm_set_ss(v1002);
    v1028 = _mm_mul_ss(v1027, t5003);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(a1)) + 8)), v1028);
    return;
}
}   // namespace f4m_141d6e6f0

// @f4 0x141d6e780
namespace f4m_141d6e780 {
extern __declspec(thread) unsigned char DAT_146a8d539;
void FUN_1414c1d00(__int64, __int64, __int64, int);
void FUN_141b109b0(__int64);
void FUN_141b10bf0(__int64);
void FUN_141b10c00(__int64);

__declspec(align(16)) struct Frame
{
    __int64 q[2];
};

float FUN_141d6e780(__int64 a0, __int64 a1)
{
    Frame lframe;
    __int64 v1007;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1044;
    __m128 v1071;
    float t5001;
    v1007 = (__int64)((__int64)(a0));
    v1009 = (unsigned int)((int)5433);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned int)((int)1);
    if (DAT_146a8d539 == 0) {
        if (v1007 == (__int64)0) goto L141d6e7df;
        v1012 = (__int64)(*(__int64*)((char*)(v1007) + 96));
        if (v1012 == (__int64)0) goto L141d6e7e1;
        v1013 = (__int64)(v1012 + (__int64)1752);
        FUN_141b109b0((__int64)(v1013));
        goto L141d6e7e1;
    }
    v1011 = (unsigned int)((int)2);
    L141d6e7df:;
    v1012 = (unsigned int)((unsigned int)0);
    L141d6e7e1:;
    v1027 = (__int64)(*(__int64*)((char*)(v1007) + 96));
    v1028 = (__int64)((__int64)&lframe);
    v1029 = (unsigned int)((unsigned int)0);
    v1030 = (__int64)(v1010);
    FUN_1414c1d00((__int64)(v1027), (__int64)(v1030), (__int64)(v1028), (int)((int)(v1029)));
    if (v1012 != (__int64)0) {
        v1044 = (__int64)(v1012 + (__int64)1752);
        if (v1011 == (unsigned int)0) {
            FUN_141b10bf0((__int64)(v1044));
            goto L141d6e811;
        }
        FUN_141b10c00((__int64)(v1044));
    }
    L141d6e811:;
    v1071 = (__m128)(*(__m128*)((char*)((__int64)&lframe)));
    *(__m128*)((char*)(v1007) + 80) = (__m128)(v1071);
    t5001 = _mm_cvtss_f32(v1071);
    return (float)(t5001);
}
}   // namespace f4m_141d6e780
