// src/f4staging/f4blk_142600000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14260ca10
namespace f4m_14260ca10 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    void* FUN_1426088d0(void* out, const void* globalInfo);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);
void FUN_142607f90(void* req, void* name, void* val);

struct NetString2000_14260ca10 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14260ca10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14260ca10 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    wchar_t buf[48];

    NetString48_14260ca10(const wchar_t* s) {
        ptr = 0;
        len = 0;
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14260ca10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct HttpRequest_14260ca10 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14260ca10::AddUserAgentHeader(const void* globalInfo) {
    NetString2000_14260ca10 ua;
    void* ua_ptr = FUN_1426088d0(&ua, globalInfo);
    NetString48_14260ca10 hdr(DAT_143050698);
    FUN_142607f90(this, &hdr, ua_ptr);
}
}   // namespace f4m_14260ca10
