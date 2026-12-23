// src/f4staging/f4blk_142670000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1426771a0
namespace f4m_1426771a0 {
struct NoHeapPolicy
{
    void Resize(size_t) {}
    char* Data() { return 0; }
};

struct FixedHexString
{
    NoHeapPolicy heap;
    size_t length;
    char data[41];

    FixedHexString()
        : length(0)
    {
        data[0] = 0;
    }

    void Resize(size_t newLength)
    {
        if (newLength > 40)
        {
            heap.Resize(newLength + 1);
            memcpy(heap.Data(), data, length + 1);
        }
        else if (newLength > length)
        {
            memset(data + length, 0, newLength - length + 1);
        }
        else
        {
            data[newLength] = 0;
        }
        length = newLength;
    }
};

struct HeapCharVector
{
    char* first;
    char* last;
    char* end;

    HeapCharVector()
        : first(0)
        , last(0)
        , end(0)
    {
    }

    ~HeapCharVector();

    void Clear()
    {
        last = first;
    }
};

// bnet::_impl::FixedString<1500, 1, 1, StdAllocator<char>>, named after its destructor.
struct FUN_14260b8f0
{
    HeapCharVector heap;
    size_t length;
    char inlineBuf[0x5dc];

    FUN_14260b8f0()
        : heap()
        , length(0)
    {
        inlineBuf[0] = 0;
        heap.Clear();
    }

    ~FUN_14260b8f0();
};

typedef FUN_14260b8f0 EncodedDigestString;

extern uint64_t DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;

size_t FUN_14259b740(const char* str);
uint32_t FUN_1425fbaf0();
void FUN_142684a50(uint32_t algo, const char* key, uint32_t keyLen, const char* msg, uint32_t msgLen, uint8_t* outDigest, uint32_t* outLen);
bool FUN_14267fdd0(const uint8_t* digest, size_t digestLen, char* hexOut, size_t hexOutLen);
void FUN_1425ee650(int32_t level, const char* fmt, const char* text);
bool FUN_14267fd20(const char* input, size_t inputLen, EncodedDigestString* output);

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x1426771a0
EncodedDigestString GenerateSignature(const char* message, const char* key)
{
    uint8_t digest[0x80];
    uint32_t digestLen = 0x80;

    FUN_142684a50(
        FUN_1425fbaf0(),
        key,
        static_cast<uint32_t>(FUN_14259b740(key)),
        message,
        static_cast<uint32_t>(FUN_14259b740(message)),
        digest,
        &digestLen);

    FixedHexString hexDigest;
    size_t doubledLen = static_cast<uint32_t>(digestLen * 2);
    size_t maxLen = 40;
    size_t hexLen = std::min(doubledLen, maxLen);
    hexDigest.Resize(hexLen);

    FUN_14267fdd0(digest, digestLen, hexDigest.data, hexLen);

    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 1 && DAT_1438b09d8 >= 1)
    {
        FUN_1425ee650(1, "Hex digest: %s", hexDigest.data);
    }

    EncodedDigestString result;
    FUN_14267fd20(hexDigest.data, hexDigest.length, &result);
    return result;
}
}
}
}
}   // namespace f4m_1426771a0
