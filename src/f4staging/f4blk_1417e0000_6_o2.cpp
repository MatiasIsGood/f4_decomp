// src/f4staging/f4blk_1417e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1417e63b0
namespace f4m_1417e63b0 {
struct HkArrU8 {
    uint8_t* data;
    int32_t size;
    uint32_t capAndFlags;
};

struct HkResult_17E63B0 {
    int32_t e;
};

struct BitStream_17E63B0 {
    uint8_t unk0[8];
    uint8_t reader8;
};

extern "C" {
    extern uint8_t DAT_14382a4d0;
    void FUN_1414d7140(HkResult_17E63B0* res, void* alloc, HkArrU8* arr, int32_t newCap, int32_t elemSize);
    void FUN_1419413e0(void* reader, uint8_t* buf, int32_t elemSize, int32_t count);
}

// src: PC_PDB_2019 0x1417e63b0
void ReadBits17E63B0(BitStream_17E63B0* bs, int32_t numBits, HkArrU8* out) {
    int32_t aligned = (numBits + 7) & ~7;
    int32_t numBytes = aligned / 8;
    int32_t cap = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap < aligned) {
        int32_t doubled = cap * 2;
        int32_t req = (aligned < doubled) ? doubled : aligned;
        HkResult_17E63B0 res;
        FUN_1414d7140(&res, &DAT_14382a4d0, out, req, 1);
    }
    uint8_t buf[64];
    out->size = aligned;
    FUN_1419413e0(&bs->reader8, buf, 1, numBytes);
    for (int64_t i = 0; i < numBytes; ++i) {
        uint32_t b = buf[i];
        out->data[i * 8 + 0] = b & 1;
        b >>= 1;
        out->data[i * 8 + 1] = b & 1;
        b >>= 1;
        out->data[i * 8 + 2] = b & 1;
        b >>= 1;
        out->data[i * 8 + 3] = b & 1;
        b >>= 1;
        out->data[i * 8 + 4] = b & 1;
        b >>= 1;
        out->data[i * 8 + 5] = b & 1;
        b >>= 1;
        out->data[i * 8 + 6] = b & 1;
        b >>= 1;
        out->data[i * 8 + 7] = b & 1;
    }
    int32_t cap2 = (int32_t)(out->capAndFlags & 0x3fffffffU);
    if (cap2 < numBits) {
        int32_t doubled2 = cap2 * 2;
        int32_t req2 = (numBits < doubled2) ? doubled2 : numBits;
        HkResult_17E63B0 res2;
        FUN_1414d7140(&res2, &DAT_14382a4d0, out, req2, 1);
    }
    out->size = numBits;
}
}   // namespace f4m_1417e63b0

// @f4 0x1417e6930
namespace f4m_1417e6930 {
void FUN_1419413e0(void* owner, float* out, int count, int flags);

float FUN_1417e6930(void* owner)
{
    float value;
    FUN_1419413e0(owner, &value, 4, 1);
    return value;
}
}   // namespace f4m_1417e6930

// @f4 0x1417e6960
namespace f4m_1417e6960 {
void FUN_1419413e0(void* owner, float* out, int count, int stride);

float FUN_1417e6960(void* owner)
{
    float value;
    FUN_1419413e0((char*)owner + 8, &value, 4, 1);
    return value;
}
}   // namespace f4m_1417e6960

// @f4 0x1417e6df0
namespace f4m_1417e6df0 {
class hkIArchive {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void* m_streamReader;
};

namespace {
class Reader {
public:
    uint8_t read8u() {
        uint8_t b;
        m_archive.readArrayGeneric(&b, 1, 1);
        return b;
    }
    uint64_t readInt64();
    void* m_unk00;
    hkIArchive m_archive;   // 08
};

// src: PC_PDB_2019 0x1417e6df0
uint64_t Reader::readInt64() {
    uint8_t b = read8u();
    uint64_t value = (static_cast<uint64_t>(b) & ~0x80ull) >> 1;
    int negative = b & 1;
    int shift = 6;
    while (b & 0x80) {
        b = read8u();
        value |= (static_cast<uint64_t>(b) & ~0x80ull) << shift;
        shift += 7;
    }
    if (negative)
        value = 0 - value;
    return value;
}
}

uint64_t (Reader::*ForceEmit)() = &Reader::readInt64;
}   // namespace f4m_1417e6df0

// @f4 0x1417e6ea0
namespace f4m_1417e6ea0 {
// src: PC_PDB_2019 0x1417e6ea0
// int `anonymous namespace'::IntReader::readInt() (Havok/Common/Serialize/Tagfile/Binary/hkBinaryTagfileReader.cpp):
// reads one variable-length integer (sign in bit 0, 6 bits in the first byte, 7 per continuation byte) from a
// buffered archive.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;

// src: Havok (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    T* begin() { return m_data; }
    T* end() { return m_data + m_size; }
    void setSizeUnchecked(int n) { m_size = n; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 (hkIArchive, reduced)
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
};

namespace
{
    // src: PC_PDB_2019
    struct IntReader
    {
        int readInt();

        hkUint8 readByte()
        {
            if (m_cur < m_end)
                return *m_cur++;
            m_buffer.setSizeUnchecked(m_numLeft);
            m_archive->readArrayGeneric(m_buffer.begin(), 1, m_numLeft);
            m_cur = m_buffer.begin();
            m_end = m_buffer.end();
            return *m_cur++;
        }

        int m_numLeft;              // 00: integers still to read; each takes at least one byte
        hkIArchive* m_archive;      // 08
        hkUint8* m_cur;             // 10
        hkUint8* m_end;             // 18
        hkArray<hkUint8> m_buffer;  // 20
    };

    int IntReader::readInt()
    {
        hkUint32 b = readByte();
        int neg = b & 1;
        hkUint32 u = (b & ~0x80) >> 1;
        int shift = 6;
        while (b & 0x80) {
            b = readByte();
            u |= (b & ~0x80) << shift;
            shift += 7;
        }
        m_numLeft -= 1;
        return neg ? -int(u) : int(u);
    }
}
}   // namespace f4m_1417e6ea0
