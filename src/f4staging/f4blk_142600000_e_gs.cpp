// src/f4staging/f4blk_142600000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x14260e620
namespace f4m_14260e620 {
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
namespace CollectErrorDataFile
{
// src: PDB 1.10.155 0x14260e620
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
}   // namespace f4m_14260e620

// @f4 0x14260edc0
namespace f4m_14260edc0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_1425ffab0(void* self, const char* src, size_t len) throw(...);
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_1426109e0(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringBase_14260edc0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_14260edc0() : heap(0), cap(0) {}
    ~FixedStringBase_14260edc0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_14260edc0 : FixedStringBase_14260edc0 {
    size_t len;
    char inlineBuf[2000];
    FixedStringTmp_14260edc0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_1425ffab0(this, s, n);
    }
    ~FixedStringTmp_14260edc0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_14260edc0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_14260edc0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_14260edc0::AssignChar_14260edc0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_14260edc0 tmp(src, srcLen);
    size_t req = FUN_14259b6f0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        FUN_1426109e0(this, req);
        if (FUN_14259b6f0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_14260edc0

// @f4 0x14260efa0
namespace f4m_14260efa0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_14260cd50(void* self, const char* src, size_t len) throw(...);
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_142610a90(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringBase_14260efa0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_14260efa0() : heap(0), cap(0) {}
    ~FixedStringBase_14260efa0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_14260efa0 : FixedStringBase_14260efa0 {
    size_t len;
    char inlineBuf[160];
    FixedStringTmp_14260efa0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_14260cd50(this, s, n);
    }
    ~FixedStringTmp_14260efa0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_14260efa0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_14260efa0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_14260efa0::AssignChar_14260efa0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_14260efa0 tmp(src, srcLen);
    size_t req = FUN_14259b6f0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        FUN_142610a90(this, req);
        if (FUN_14259b6f0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_14260efa0
