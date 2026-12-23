// src/f4staging/f4blk_1427c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427c1fc0
namespace f4m_1427c1fc0 {
struct TempA_1427c1fc0
{
    char data[0x30];
};

struct TempB_1427c1fc0
{
    char data[0xc0];
};

TempA_1427c1fc0* FUN_141489d80(TempA_1427c1fc0* self, void* arg) throw();
void FUN_14148a8b0(TempA_1427c1fc0* self) throw();
TempB_1427c1fc0* FUN_141489630(TempB_1427c1fc0* self) throw();
void FUN_1401d1640(TempB_1427c1fc0* self) throw();
bool FUN_141499e40(TempB_1427c1fc0* b, const char* s, const char* t, TempA_1427c1fc0* a, bool flag) throw();
bool FUN_1427c2080(void* self, TempA_1427c1fc0* a, uint32_t n) throw();

extern char* (*DAT_142c17920)(const char*, int);

bool FUN_1427c1fc0(void* self, const char* path, uint32_t n)
{
    bool result = false;
    TempA_1427c1fc0 a;
    FUN_141489d80(&a, 0);
    TempB_1427c1fc0 b;
    FUN_141489630(&b);
    const char* p = DAT_142c17920(path, 0x7d);
    if (p) {
        if (FUN_141499e40(&b, path, p + 1, &a, result)) {
            result = FUN_1427c2080(self, &a, n);
        }
    }
    FUN_1401d1640(&b);
    FUN_14148a8b0(&a);
    return result;
}
}   // namespace f4m_1427c1fc0
