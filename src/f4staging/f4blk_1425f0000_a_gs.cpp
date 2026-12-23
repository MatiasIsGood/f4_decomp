// src/f4staging/f4blk_1425f0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425faf40
namespace f4m_1425faf40 {
struct Object
{
    uint8_t pad0[0x1b088];
    void*       m1b088;
    uint8_t pad1b090[0x8c];
    unsigned char m1b11c;

    void FUN_1425faf40();
};

void* FUN_1425f8e50(void*, void*);
void  FUN_142607ca0(void*, int, void*);
void  FUN_142597100(void*);

// FUN_1425faf40: the member twin of 0x1425f5090 (reads the flags from this instead of the global).
void Object::FUN_1425faf40()
{
    uint64_t tmp;
    if (m1b11c != 0 && m1b088 != 0)
    {
        unsigned char buf[1104];
        void* p = FUN_1425f8e50(buf, &tmp);
        try
        {
            unsigned char o[24];
            FUN_142607ca0(o, 1, p);
            FUN_142597100(o);
        }
        catch (...)
        {
            throw;
        }
    }
}
}   // namespace f4m_1425faf40
