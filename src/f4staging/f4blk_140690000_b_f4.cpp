// src/f4staging/f4blk_140690000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14069b100
namespace f4m_14069b100 {
// src: reasoned - destructor: drops the two dynamic arrays and the shared state.


void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

extern "C" int DAT_145a01634;
extern "C" int DAT_145a01638;
extern "C" char DAT_145a01630;

struct Array
{
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;

    void Release()
    {
        if (m_alloc.data)
        {
            m_alloc.Deallocate();
            m_base.size = 0;
        }
    }

    ~Array()
    {
        Release();
        FUN_141b10fc0(&m_base);
        FUN_141b11250(&m_alloc);
    }
};

struct Obj
{
    char m_pad[0x420];
    Array m_first;
    Array m_second;

    ~Obj();
};

Obj::~Obj()
{
    m_first.Release();

    DAT_145a01634 = 0;
    DAT_145a01638 = 0;
    DAT_145a01630 = 0;
}
}   // namespace f4m_14069b100
