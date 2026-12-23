// src/f4staging/f4blk_1419d0000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419dfc00
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1419dfc00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS

class hkRadixSort {
  public:
    struct SortData64 {
        union {
            uint64_t m_key;
            uint8_t m_keys[8];
        };
        uint32_t m_userData;
    };
    static void sort64(SortData64 *, int32_t, SortData64 *);
};

// src: PC_PDB_2019 0x1419dfc00
void hkRadixSort::sort64(hkRadixSort::SortData64 *data, int32_t numObjects,
                         hkRadixSort::SortData64 *buffer) {
    int c0[256];
    hkString::memClear16(c0, 64);
    int c1[256];
    hkString::memClear16(c1, 64);
    int c2[256];
    hkString::memClear16(c2, 64);
    int c3[256];
    hkString::memClear16(c3, 64);
    int c4[256];
    hkString::memClear16(c4, 64);
    int c5[256];
    hkString::memClear16(c5, 64);
    int c6[256];
    hkString::memClear16(c6, 64);
    int c7[256];
    hkString::memClear16(c7, 64);

    const SortData64 *record = data;
    const SortData64 *bufferRecord = buffer;
    for (int32_t i = 0; i < numObjects; i += 4, record += 4, bufferRecord += 4) {
        {
            const int key0 = record[0].m_keys[0];
            const int key1 = record[0].m_keys[1];
            const int key2 = record[0].m_keys[2];
            const int key3 = record[0].m_keys[3];
            const int key4 = record[0].m_keys[4];
            const int key5 = record[0].m_keys[5];
            const int key6 = record[0].m_keys[6];
            const int key7 = record[0].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        hkMath::prefetch128(record + 64);
        {
            const int key0 = record[1].m_keys[0];
            const int key1 = record[1].m_keys[1];
            const int key2 = record[1].m_keys[2];
            const int key3 = record[1].m_keys[3];
            const int key4 = record[1].m_keys[4];
            const int key5 = record[1].m_keys[5];
            const int key6 = record[1].m_keys[6];
            const int key7 = record[1].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        hkMath::prefetch128(bufferRecord + 64);
        {
            const int key0 = record[2].m_keys[0];
            const int key1 = record[2].m_keys[1];
            const int key2 = record[2].m_keys[2];
            const int key3 = record[2].m_keys[3];
            const int key4 = record[2].m_keys[4];
            const int key5 = record[2].m_keys[5];
            const int key6 = record[2].m_keys[6];
            const int key7 = record[2].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
        {
            const int key0 = record[3].m_keys[0];
            const int key1 = record[3].m_keys[1];
            const int key2 = record[3].m_keys[2];
            const int key3 = record[3].m_keys[3];
            const int key4 = record[3].m_keys[4];
            const int key5 = record[3].m_keys[5];
            const int key6 = record[3].m_keys[6];
            const int key7 = record[3].m_keys[7];
            ++c0[key0];
            ++c1[key1];
            ++c2[key2];
            ++c3[key3];
            ++c4[key4];
            ++c5[key5];
            ++c6[key6];
            ++c7[key7];
        }
    }

    hkRadixSort::SortData64 *table0[256];
    hkRadixSort::SortData64 *table1[256];
    hkRadixSort::SortData64 *table2[256];
    hkRadixSort::SortData64 *table3[256];
    hkRadixSort::SortData64 *table4[256];
    hkRadixSort::SortData64 *table5[256];
    hkRadixSort::SortData64 *table6[256];
    hkRadixSort::SortData64 *table7[256];

    table0[0] = buffer;
    table1[0] = data;
    table2[0] = buffer;
    table3[0] = data;
    table4[0] = buffer;
    table5[0] = data;
    table6[0] = buffer;
    table7[0] = data;

    for (int32_t i = 1; i < 256; ++i) {
        table0[i] = table0[i - 1] + c0[i - 1];
        table1[i] = table1[i - 1] + c1[i - 1];
        table2[i] = table2[i - 1] + c2[i - 1];
        table3[i] = table3[i - 1] + c3[i - 1];
        table4[i] = table4[i - 1] + c4[i - 1];
        table5[i] = table5[i - 1] + c5[i - 1];
        table6[i] = table6[i - 1] + c6[i - 1];
        table7[i] = table7[i - 1] + c7[i - 1];
    }

    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[0];
        hkRadixSort::SortData64 *slot0 = table0[bucket0];
        *slot0 = data[i + 0];
        table0[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[0];
        hkRadixSort::SortData64 *slot1 = table0[bucket1];
        *slot1 = data[i + 1];
        table0[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[0];
        hkRadixSort::SortData64 *slot2 = table0[bucket2];
        *slot2 = data[i + 2];
        table0[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[0];
        hkRadixSort::SortData64 *slot3 = table0[bucket3];
        *slot3 = data[i + 3];
        table0[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[1];
        hkRadixSort::SortData64 *slot0 = table1[bucket0];
        *slot0 = buffer[i + 0];
        table1[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[1];
        hkRadixSort::SortData64 *slot1 = table1[bucket1];
        *slot1 = buffer[i + 1];
        table1[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[1];
        hkRadixSort::SortData64 *slot2 = table1[bucket2];
        *slot2 = buffer[i + 2];
        table1[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[1];
        hkRadixSort::SortData64 *slot3 = table1[bucket3];
        *slot3 = buffer[i + 3];
        table1[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[2];
        hkRadixSort::SortData64 *slot0 = table2[bucket0];
        *slot0 = data[i + 0];
        table2[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[2];
        hkRadixSort::SortData64 *slot1 = table2[bucket1];
        *slot1 = data[i + 1];
        table2[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[2];
        hkRadixSort::SortData64 *slot2 = table2[bucket2];
        *slot2 = data[i + 2];
        table2[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[2];
        hkRadixSort::SortData64 *slot3 = table2[bucket3];
        *slot3 = data[i + 3];
        table2[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[3];
        hkRadixSort::SortData64 *slot0 = table3[bucket0];
        *slot0 = buffer[i + 0];
        table3[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[3];
        hkRadixSort::SortData64 *slot1 = table3[bucket1];
        *slot1 = buffer[i + 1];
        table3[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[3];
        hkRadixSort::SortData64 *slot2 = table3[bucket2];
        *slot2 = buffer[i + 2];
        table3[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[3];
        hkRadixSort::SortData64 *slot3 = table3[bucket3];
        *slot3 = buffer[i + 3];
        table3[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[4];
        hkRadixSort::SortData64 *slot0 = table4[bucket0];
        *slot0 = data[i + 0];
        table4[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[4];
        hkRadixSort::SortData64 *slot1 = table4[bucket1];
        *slot1 = data[i + 1];
        table4[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[4];
        hkRadixSort::SortData64 *slot2 = table4[bucket2];
        *slot2 = data[i + 2];
        table4[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[4];
        hkRadixSort::SortData64 *slot3 = table4[bucket3];
        *slot3 = data[i + 3];
        table4[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[5];
        hkRadixSort::SortData64 *slot0 = table5[bucket0];
        *slot0 = buffer[i + 0];
        table5[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[5];
        hkRadixSort::SortData64 *slot1 = table5[bucket1];
        *slot1 = buffer[i + 1];
        table5[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[5];
        hkRadixSort::SortData64 *slot2 = table5[bucket2];
        *slot2 = buffer[i + 2];
        table5[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[5];
        hkRadixSort::SortData64 *slot3 = table5[bucket3];
        *slot3 = buffer[i + 3];
        table5[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = data[i + 0].m_keys[6];
        hkRadixSort::SortData64 *slot0 = table6[bucket0];
        *slot0 = data[i + 0];
        table6[bucket0] = slot0 + 1;
        uint8_t bucket1 = data[i + 1].m_keys[6];
        hkRadixSort::SortData64 *slot1 = table6[bucket1];
        *slot1 = data[i + 1];
        table6[bucket1] = slot1 + 1;
        uint8_t bucket2 = data[i + 2].m_keys[6];
        hkRadixSort::SortData64 *slot2 = table6[bucket2];
        *slot2 = data[i + 2];
        table6[bucket2] = slot2 + 1;
        uint8_t bucket3 = data[i + 3].m_keys[6];
        hkRadixSort::SortData64 *slot3 = table6[bucket3];
        *slot3 = data[i + 3];
        table6[bucket3] = slot3 + 1;
    }
    for (int32_t i = 0; i < numObjects; i += 4) {
        uint8_t bucket0 = buffer[i + 0].m_keys[7];
        hkRadixSort::SortData64 *slot0 = table7[bucket0];
        *slot0 = buffer[i + 0];
        table7[bucket0] = slot0 + 1;
        uint8_t bucket1 = buffer[i + 1].m_keys[7];
        hkRadixSort::SortData64 *slot1 = table7[bucket1];
        *slot1 = buffer[i + 1];
        table7[bucket1] = slot1 + 1;
        uint8_t bucket2 = buffer[i + 2].m_keys[7];
        hkRadixSort::SortData64 *slot2 = table7[bucket2];
        *slot2 = buffer[i + 2];
        table7[bucket2] = slot2 + 1;
        uint8_t bucket3 = buffer[i + 3].m_keys[7];
        hkRadixSort::SortData64 *slot3 = table7[bucket3];
        *slot3 = buffer[i + 3];
        table7[bucket3] = slot3 + 1;
    }
}
}   // namespace f4m_1419dfc00
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
