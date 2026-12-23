// src/f4staging/f4blk_142690000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142690e70
namespace f4m_142690e70 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142690e70 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142690e70() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142690e70 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142690e70() : ptr(0), len(0) {}
    ~NetStringBase_142690e70() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142690e70 : NetStringBase_142690e70 {
    wchar_t buf[48];

    NetString48_142690e70(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142690e70() {}
};

NetString2000_142690e70 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142690e70& name, const NetString2000_142690e70& val);

struct HttpRequest_142690e70 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142690e70::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142690e70(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142690e70
