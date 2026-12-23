// src/f4staging/f4blk_142620000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142620720
namespace f4m_142620720 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_14261f610(void* self, const wchar_t* src, size_t len) throw(...);
size_t FUN_14259bae0(char* dst, size_t dstCap, const wchar_t* src, size_t srcLen) throw(...);
void FUN_142620b30(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedWStringTmp_142620720 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[256];

    FixedWStringTmp_142620720(const wchar_t* s, size_t n) {
        heap = 0;
        cap = 0;
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_14261f610(this, s, n);
    }
    ~FixedWStringTmp_142620720() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
    const wchar_t* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedString_142620720 {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[1];

    char* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignWChar_142620720(const wchar_t* src, size_t srcLen);
};

// Converts a wide-character string to UTF-8 and assigns it into this fixed-buffer string.
// src: reasoned name
void FixedString_142620720::AssignWChar_142620720(const wchar_t* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedWStringTmp_142620720 tmp(src, srcLen);
    size_t req = FUN_14259bae0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() count failed");
            }
        }
    } else {
        FUN_142620b30(this, req);
        if (FUN_14259bae0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_142620720
