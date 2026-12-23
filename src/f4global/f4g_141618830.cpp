#include "f4_common.h"
#pragma pack(push,1)


struct Obj;
struct Sub
{
    int m_i0;
    unsigned char m_u4;
};

struct Obj
{
    char pad000[8];
    Sub m_sub;
};

extern "C" void FUN_141b41ed0(void* a1, void* a2);

void FUN_141618830(void* self, Obj** a2, void* a3, Sub* a4)
{
    if (*a2 == NULL)
        return;
    FUN_141b41ed0(a3, *a2);
    if (&(*a2)->m_sub == a4)
        return;
    *a4 = (*a2)->m_sub;
}
