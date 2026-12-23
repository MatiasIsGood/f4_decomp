// src/f4staging/f4blk_141780000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141781f80
namespace f4m_141781f80 {
struct hkLifoAllocator_141781f80;
void FUN_141507190(hkLifoAllocator_141781f80* self, void* p, int numBytes);

struct hkLifoAllocator_141781f80 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

struct hkLifoAllocator_141781f80;
void FUN_141507190(hkLifoAllocator_141781f80* self, void* p, int numBytes);  // src: reasoned

extern DWORD DAT_145b02960;  // src: reasoned

struct hkbGeneratorOutput_141781f80 { char d[80]; };

// src: PC_PDB_2019 0x141781f80
void FUN_141781f80(hkbGeneratorOutput_141781f80* ptr, int n) {
    int bytes = (n * 80 + 127) & ~127;
    hkLifoAllocator_141781f80* stack = (hkLifoAllocator_141781f80*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141781f80
