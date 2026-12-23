// src/f4staging/f4blk_142640000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142645630
namespace f4m_142645630 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_142594e60(void* self, const char* src, size_t len) throw(...);   // FixedString<char,128>::Append
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_142645c90(void* self, size_t newLen) throw(...);   // the wide string's Resize
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringTmp_142645630 {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[128];

    FixedStringTmp_142645630(const char* s, size_t n) {
        heap = 0;
        cap = 0;
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_142594e60(this, s, n);
    }
    ~FixedStringTmp_142645630() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_142645630 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_142645630(const char* src, size_t srcLen);
};

// FUN_142645630: the 128-character-buffer instance of the FixedWString char assignment (sibling 0x14269ea90).
// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_142645630::AssignChar_142645630(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_142645630 tmp(src, srcLen);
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
        FUN_142645c90(this, req);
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
}   // namespace f4m_142645630
