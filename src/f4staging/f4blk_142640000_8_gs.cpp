// src/f4staging/f4blk_142640000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426482a0
namespace f4m_1426482a0 {
// bnet::Fingerprint  // src: PDB 1.10.155
struct Fingerprint;

void FUN_1425e6d40(Fingerprint* self);
void FUN_1426496c0(Fingerprint* self);
void FUN_142649970(Fingerprint* self);
void FUN_1426498d0(Fingerprint* self);
void FUN_1425e74a0(Fingerprint* self, char* text, uint32_t capacity);
uint64_t FUN_14259b740(const char* text);
void FUN_142648b60(void* dest, const char* text, uint64_t length);

struct HashString {
    volatile uint64_t value;
    ~HashString() { value = 0; }
};

struct HasherBase {
    uint64_t value;
    HasherBase() { FUN_1425e6d40(reinterpret_cast<Fingerprint*>(this)); }
    ~HasherBase() { }
};

struct Fingerprint : HasherBase {
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    HashString field20;
    volatile uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint16_t field40;

    Fingerprint();  // src: PDB 1.10.155
};

Fingerprint::Fingerprint()
{
    char hash[48];

    uint64_t zero = 0;
    this->field08 = zero;
    this->field10 = zero;
    this->field18 = static_cast<uint8_t>(zero);
    this->field20.value = zero;
    this->field28 = zero;
    this->field30 = zero;
    this->field38 = zero;
    this->field40 = static_cast<uint16_t>(zero);
    this->field28 = this->field20.value;

    FUN_1426496c0(this);
    FUN_142649970(this);
    FUN_1426498d0(this);

    FUN_1425e74a0(this, hash, 41);
    uint64_t length = FUN_14259b740(hash);
    FUN_142648b60(&this->field20, hash, length + 1);
}
}   // namespace f4m_1426482a0

// @f4 0x142648b60
namespace f4m_142648b60 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_1426485c0(void* self, const char* src, size_t len) throw(...);   // the 64-char temp string's Append
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_142649610(void* self, size_t newLen) throw(...);   // the wide string's Resize
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringTmp_142648b60 {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[64];

    FixedStringTmp_142648b60(const char* s, size_t n) {
        heap = 0;
        cap = 0;
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_1426485c0(this, s, n);
    }
    ~FixedStringTmp_142648b60() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_142648b60 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_142648b60(const char* src, size_t srcLen);
};

// FUN_142648b60: the 64-character-buffer instance of the FixedWString char assignment (sibling 0x14269ea90).
// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_142648b60::AssignChar_142648b60(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_142648b60 tmp(src, srcLen);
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
        FUN_142649610(this, req);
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
}   // namespace f4m_142648b60

// @f4 0x142648e10
namespace f4m_142648e10 {
extern uint64_t DAT_1438cc190;
extern uint64_t FUN_14259b740(uint64_t);
extern void FUN_1425e74a0(uint64_t, uint64_t, uint64_t);
extern void FUN_142648b60(uint64_t, uint64_t, uint64_t);

void FUN_142648e10(int64_t argument1)
{
  int64_t value1;
  uint8_t buffer68 [32];
  uint8_t buffer48 [48];
  uint64_t frame18;

  frame18 = DAT_1438cc190 ^ (uint64_t)buffer68;
  FUN_1425e74a0((uint64_t)(argument1), (uint64_t)(buffer48), (uint64_t)(0x29));
  value1 = FUN_14259b740((uint64_t)(buffer48));
  FUN_142648b60((uint64_t)(argument1 + 0x20), (uint64_t)(buffer48), (uint64_t)(value1 + 1));
  return;
}
}   // namespace f4m_142648e10
