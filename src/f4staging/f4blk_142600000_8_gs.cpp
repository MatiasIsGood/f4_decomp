// src/f4staging/f4blk_142600000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426088d0
namespace f4m_1426088d0 {
// The bnet allocator's release function.
extern void (*DAT_1465a34c0)(void* apMemory);

// Lengths of narrow and wide C strings.
size_t FUN_14259b740(const char* apText);
size_t FUN_14259b760(const wchar_t* apText);

// Heap part of a bnet fixed string; used once the text outgrows the inline storage.
template <class Char>
struct FixedStringBuffer {
    Char* pFirst;
    Char* pLast;
    Char* pEnd;

    FixedStringBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void clear() { pLast = pFirst; }
    ~FixedStringBuffer()
    {
        if (pFirst) {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

// Wide string with 152 characters of inline storage.
struct FixedWString_14260efa0 {
    FixedStringBuffer<wchar_t> kBuffer;
    uint64_t uiSize;
    wchar_t aStorage[152];  // inline text, used while the heap buffer is empty

    FixedWString_14260efa0() : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
    }
    explicit FixedWString_14260efa0(const char* apText) : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
        AssignChar_14260efa0(apText, FUN_14259b740(apText) + 1);
    }
    void AssignChar_14260efa0(const char* apText, size_t auiLength);
    size_t capacity() const { return kBuffer.pEnd - kBuffer.pFirst; }
    const wchar_t* c_str() const { return capacity() > 0 ? kBuffer.pFirst : aStorage; }

    void FUN_14260d1c0(const wchar_t* apText);
    void FUN_14260d230(const wchar_t* apText, size_t auiLength);
    void Append(const wchar_t* apText) { FUN_14260d230(apText, FUN_14259b760(apText)); }
};

namespace bnet
{
enum Platform
{
    PLATFORM_UNKNOWN = 0
};

const char* PlatformEnumToString(Platform aePlatform);
}

// The identity strings of a signed-in account.
struct AccountIdentity
{
    char m_userName[0x80];
    char m_accountId[0x80];
};

class Session;

const AccountIdentity* FUN_14264bc40(const Session* apSession);
const char* FUN_1425b0280();
const char* FUN_1425b0290();
bnet::Platform FUN_1425de000();

// Builds the semicolon-separated identity line: user, account, the two build strings and the platform.
FixedWString_14260efa0 FUN_1426088d0(const Session* apSession)
{
    FixedWString_14260efa0 result;
    result.FUN_14260d1c0(FixedWString_14260efa0(FUN_14264bc40(apSession)->m_userName).c_str());
    result.Append(L";");
    result.FUN_14260d1c0(FixedWString_14260efa0(FUN_14264bc40(apSession)->m_accountId).c_str());
    result.Append(L";");
    result.FUN_14260d1c0(FixedWString_14260efa0(FUN_1425b0280()).c_str());
    result.Append(L";");
    result.FUN_14260d1c0(FixedWString_14260efa0(FUN_1425b0290()).c_str());
    result.Append(L";");
    result.FUN_14260d1c0(FixedWString_14260efa0(bnet::PlatformEnumToString(FUN_1425de000())).c_str());
    return result;
}
}   // namespace f4m_1426088d0
