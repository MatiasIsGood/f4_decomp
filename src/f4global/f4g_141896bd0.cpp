#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
typedef uint64_t vfunc_t(...);

class hkStdioStreamReader;
class hkStdioStreamReader {
public:
    static ::hkStdioStreamReader * open(char const * nameIn);
};

extern uint8_t * DAT_14382a4c8;
extern uint32_t DAT_145b02960;
uint64_t FUN_141896670(uint8_t *, char *);
uint64_t FUN_141896c80(uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) uint8_t * __stdcall TlsGetValue(uint32_t);

// src: PC_PDB_2019 0x141896bd0
::hkStdioStreamReader * hkStdioStreamReader::open(char const * nameIn)
{
    char * a1 = (char *)nameIn;
    uint64_t *v1;
    uint8_t *v2;
    uint8_t * v3;
    uint8_t *self;
    uint8_t *v4;
    struct { uint64_t f0; uint32_t f1; uint32_t f2; } m_s18;

    v1 = (uint64_t *)FUN_141896670((uint8_t *)&m_s18.f0,a1);
    v2 = (uint8_t *)(_wfopen((wchar_t *)*v1,L"rb"));
    v4 = (uint8_t *)0x0;
    m_s18.f1 = 0;
    if ((int)m_s18.f2 >= 0) {
        (**(vfunc_t **)(DAT_14382a4c8 + 0x20)) (&DAT_14382a4c8,m_s18.f0,(m_s18.f2 & 0x3fffffff) * 2);
    }
    if (v2 != (uint8_t *)0x0) {
        v3 = TlsGetValue(DAT_145b02960);
        self = (uint8_t *)(**(vfunc_t **)(**(int64_t **)((int64_t)v3 + 0x58) + 8)) (*(int64_t **)((int64_t)v3 + 0x58),0x20);
        if (self != (uint8_t *)0x0) {
            v4 = (uint8_t *)FUN_141896c80(self,v2);
        }
        return (::hkStdioStreamReader *)(v4);
    }
    return (::hkStdioStreamReader *)((uint8_t *)0x0);
}
