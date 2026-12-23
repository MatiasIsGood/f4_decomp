// src/f4staging/f4blk_1419d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1419df1e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419df1e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkpDeformableLinSchema {
public:
    void setPivots(const hkVector4f& pivotA, const hkVector4f& pivotB);

private:
    hkVector4f m_constraintData[4];
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
};

// src: PC_PDB_2019 0x1419df1e0
void hkpDeformableLinSchema::setPivots(const hkVector4f& pivotA, const hkVector4f& pivotB)
{
    m_pivotA.setXYZ_W(pivotA, pivotA.length<3>());
    m_pivotB.setXYZ_W(pivotB, pivotB.length<3>());
}
}   // namespace f4m_1419df1e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419df3d0
namespace f4m_1419df3d0 {
// src: PC_PDB_2019 0x1419df3d0

extern "C" __m128 DAT_143828470;

class hkRadixSort {
public:
    struct SortData16 {
        union {
            unsigned short m_key;
            unsigned char m_keys[2];
        };
        unsigned short m_userData;
    };

    static void sort16(SortData16* data, int numObjects, SortData16* buffer);
};

void hkRadixSort::sort16(SortData16* data, int numObjects, SortData16* buffer)
{
    int countsB[256];
    int countsA[256];
    SortData16* ptrsA[256];
    SortData16* ptrsB[256];

    const __m128 zero = DAT_143828470;
    __m128* a = reinterpret_cast<__m128*>(countsA);
    for (int i = 63; i >= 0; --i)
        _mm_store_ps(reinterpret_cast<float*>(a++), zero);
    __m128* b = reinterpret_cast<__m128*>(countsB);
    for (int i = 63; i >= 0; --i)
        _mm_store_ps(reinterpret_cast<float*>(b++), zero);

    {
        SortData16* p = data;
        for (int i = 0; i < numObjects; i += 4, p += 4) {
            { unsigned int k0 = p[0].m_keys[0]; unsigned int k1 = p[0].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            _mm_prefetch(reinterpret_cast<const char*>(p) + 0x400, _MM_HINT_NTA);
            { unsigned int k0 = p[1].m_keys[0]; unsigned int k1 = p[1].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            _mm_prefetch(reinterpret_cast<const char*>(buffer) + (reinterpret_cast<const char*>(p) - reinterpret_cast<const char*>(data)) + 0x400, _MM_HINT_NTA);
            { unsigned int k0 = p[2].m_keys[0]; unsigned int k1 = p[2].m_keys[1]; countsA[k0]++; countsB[k1]++; }
            { unsigned int k0 = p[3].m_keys[0]; unsigned int k1 = p[3].m_keys[1]; countsA[k0]++; countsB[k1]++; }
        }
    }
    ptrsA[0] = buffer;
    ptrsB[0] = data;
    for (int j = 1; j < 256; ++j) {
        ptrsA[j] = ptrsA[j - 1] + countsA[j - 1];
        ptrsB[j] = ptrsB[j - 1] + countsB[j - 1];
    }

    __int64 n = numObjects;
    {
        SortData16* p = data;
        for (__int64 i = 0; i < n; i += 4, p += 4) {
            { SortData16** pp = &ptrsA[p[0].m_keys[0]]; SortData16* d = *pp; *d = p[0]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[1].m_keys[0]]; SortData16* d = *pp; *d = p[1]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[2].m_keys[0]]; SortData16* d = *pp; *d = p[2]; *pp = d + 1; }
            { SortData16** pp = &ptrsA[p[3].m_keys[0]]; SortData16* d = *pp; *d = p[3]; *pp = d + 1; }
        }
    }
    {
        SortData16* q = buffer;
        const unsigned char* kp = &buffer->m_keys[1];
        for (__int64 i = 0; i < n; i += 4, q += 4, kp += 16) {
            { SortData16** pp = &ptrsB[kp[0 * 4]]; SortData16* d = *pp; *d = q[0]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[1 * 4]]; SortData16* d = *pp; *d = q[1]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[2 * 4]]; SortData16* d = *pp; *d = q[2]; *pp = d + 1; }
            { SortData16** pp = &ptrsB[kp[3 * 4]]; SortData16* d = *pp; *d = q[3]; *pp = d + 1; }
        }
    }
}
}   // namespace f4m_1419df3d0

// @f4 0x1419df6b0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419df6b0 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

// src: PC_PDB_2019 hkRadixSort, hkRadixSort::SortData32
class hkRadixSort
{
  public:
    struct SortData32
    {
        union {
            unsigned int m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
    static void sort32(SortData32 *data, int numObjects, SortData32 *buffer);
};
static_assert(sizeof(hkRadixSort::SortData32) == 8, "sort record size");

// src: PC_PDB_2019 0x1419df6b0
void hkRadixSort::sort32(SortData32 *data, int numObjects, SortData32 *buffer)
{
    __declspec(align(16)) int c0[256];
    __declspec(align(16)) int c1[256];
    __declspec(align(16)) int c2[256];
    __declspec(align(16)) int c3[256];
    SortData32 *table0[256];
    SortData32 *table1[256];
    SortData32 *table2[256];
    SortData32 *table3[256];
    hkString::memClear16(c0, 64);
    hkString::memClear16(c1, 64);
    hkString::memClear16(c2, 64);
    hkString::memClear16(c3, 64);
    // The input and scratch arrays contain complete groups of four records.
    SortData32 *countingData = data;
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            const int key0 = countingData[0].m_keys[0];
            const int key1 = countingData[0].m_keys[1];
            const int key2 = countingData[0].m_keys[2];
            const int key3 = countingData[0].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        hkMath::prefetch128(countingData + 128);
        {
            const int key0 = countingData[1].m_keys[0];
            const int key1 = countingData[1].m_keys[1];
            const int key2 = countingData[1].m_keys[2];
            const int key3 = countingData[1].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        hkMath::prefetch128(hkAddByteOffset(countingData, hkGetByteOffset(data, buffer)) + 128);
        {
            const int key0 = countingData[2].m_keys[0];
            const int key1 = countingData[2].m_keys[1];
            const int key2 = countingData[2].m_keys[2];
            const int key3 = countingData[2].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        {
            const int key0 = countingData[3].m_keys[0];
            const int key1 = countingData[3].m_keys[1];
            const int key2 = countingData[3].m_keys[2];
            const int key3 = countingData[3].m_keys[3];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
        }
        countingData += 4;
    }
    table0[0] = buffer;
    table1[0] = data;
    table2[0] = buffer;
    table3[0] = data;
    for (int i = 1; i < 256; ++i)
    {
        table0[i] = table0[i - 1] + c0[i - 1];
        table1[i] = table1[i - 1] + c1[i - 1];
        table2[i] = table2[i - 1] + c2[i - 1];
        table3[i] = table3[i - 1] + c3[i - 1];
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table0[data[i + 0].m_keys[0]];
            *bucket++ = data[i + 0];
        }
        {
            SortData32 *&bucket = table0[data[i + 1].m_keys[0]];
            *bucket++ = data[i + 1];
        }
        {
            SortData32 *&bucket = table0[data[i + 2].m_keys[0]];
            *bucket++ = data[i + 2];
        }
        {
            SortData32 *&bucket = table0[data[i + 3].m_keys[0]];
            *bucket++ = data[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table1[buffer[i + 0].m_keys[1]];
            *bucket++ = buffer[i + 0];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 1].m_keys[1]];
            *bucket++ = buffer[i + 1];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 2].m_keys[1]];
            *bucket++ = buffer[i + 2];
        }
        {
            SortData32 *&bucket = table1[buffer[i + 3].m_keys[1]];
            *bucket++ = buffer[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table2[data[i + 0].m_keys[2]];
            *bucket++ = data[i + 0];
        }
        {
            SortData32 *&bucket = table2[data[i + 1].m_keys[2]];
            *bucket++ = data[i + 1];
        }
        {
            SortData32 *&bucket = table2[data[i + 2].m_keys[2]];
            *bucket++ = data[i + 2];
        }
        {
            SortData32 *&bucket = table2[data[i + 3].m_keys[2]];
            *bucket++ = data[i + 3];
        }
    }
    for (int i = 0; i < numObjects; i += 4)
    {
        {
            SortData32 *&bucket = table3[buffer[i + 0].m_keys[3]];
            *bucket++ = buffer[i + 0];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 1].m_keys[3]];
            *bucket++ = buffer[i + 1];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 2].m_keys[3]];
            *bucket++ = buffer[i + 2];
        }
        {
            SortData32 *&bucket = table3[buffer[i + 3].m_keys[3]];
            *bucket++ = buffer[i + 3];
        }
    }
}
}   // namespace f4m_1419df6b0
#pragma pop_macro("g_vectorfConstants")
