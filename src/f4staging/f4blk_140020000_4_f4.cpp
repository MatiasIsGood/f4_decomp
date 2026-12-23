// src/f4staging/f4blk_140020000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140024ef0
namespace f4m_140024ef0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140024ef0
{
    explicit ScopedMemoryContext_140024ef0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140024ef0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Item_140024ef0;

struct ListNode_140024ef0
{
    Item_140024ef0* item;
    ListNode_140024ef0* next;
};

class Collection_140024ef0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Validate(Item_140024ef0* item);

    bool FUN_140024ef0();

    char pad08[0x110 - 0x8];
    void* items;                // 0x110
    ListNode_140024ef0 list;    // 0x118
};

bool Collection_140024ef0::FUN_140024ef0()
{
    ScopedMemoryContext_140024ef0 scope(0x63);
    bool result = items != 0;
    if (result)
    {
        ListNode_140024ef0* node = &list;
        while (node)
        {
            if (node->item)
                result &= Validate(node->item);
            node = node->next;
        }
    }
    return result;
}
}   // namespace f4m_140024ef0
