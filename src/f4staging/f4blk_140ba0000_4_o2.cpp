// src/f4staging/f4blk_140ba0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140ba4ab0
namespace f4m_140ba4ab0 {
struct Handle {
    void* value;
};

void FUN_140ba70d0(void* owner, Handle* handle);

// FUN_140ba4ab0: passes a copy of a handle to the owner and reports success.  src: reasoned name (placeholder kept)
int FUN_140ba4ab0(const Handle* handle, void* owner)
{
    Handle copy = *handle;
    FUN_140ba70d0(owner, &copy);
    return 1;
}
}   // namespace f4m_140ba4ab0

// @f4 0x140ba4c40
namespace f4m_140ba4c40 {
struct Target;
void FUN_140ba5ea0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ba4c40(Target** slot)
{
    FUN_140ba5ea0(*slot);
    return 1;
}
}   // namespace f4m_140ba4c40

// @f4 0x140ba4c80
namespace f4m_140ba4c80 {
void FUN_1402e80e0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140ba4c80(uint64_t *argument1,int64_t argument2)



{

  if (*(int64_t *)(argument2 + 0x60) == **(int64_t **)*argument1) {

    *(int64_t *)(argument1[1] + 0x818) = argument2;

    FUN_1402e80e0((uint64_t)(argument2),(uint64_t)(argument1[1] + 0x820),(uint64_t)(0));

    return 0;

  }

  return 1;

}
}   // namespace f4m_140ba4c80

// @f4 0x140ba4fb0
namespace f4m_140ba4fb0 {
struct Form_140ba4fb0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* field158;             // 0x158
};

struct ListNode_140ba4fb0
{
    char pad00[0x10];
    ListNode_140ba4fb0* next;   // 0x10
    char pad18[8];
    int value;                  // 0x20
};

struct Args_140ba4fb0
{
    Form_140ba4fb0* form;       // 0x00
    ListNode_140ba4fb0* list;   // 0x08
};

struct Source_140ba4fb0
{
    Form_140ba4fb0* form;       // 0x00
};

int FUN_140154f60(void* a, Form_140ba4fb0* b);

template <class F>
inline int VisitList_140ba4fb0(ListNode_140ba4fb0* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->next;
    } while (result == 1);
    return result;
}

struct SumValues_140ba4fb0
{
    int* total;
    int operator()(ListNode_140ba4fb0* node) { *total += node->value; return 1; }
};

struct Owner_140ba4fb0
{
    Source_140ba4fb0* source;   // 0x00
    int* dest;                  // 0x08
    int FUN_140ba4fb0(Args_140ba4fb0* args);
};

int Owner_140ba4fb0::FUN_140ba4fb0(Args_140ba4fb0* args)
{
    Form_140ba4fb0* a = args->form;
    int result = 0;
    Form_140ba4fb0* first = (a && a->type == 0x23) ? a : 0;
    Form_140ba4fb0* b = source->form;
    Form_140ba4fb0* second = (b && b->type == 8) ? b : 0;
    if (first && second)
    {
        result = FUN_140154f60(first->field158, second);
        if (result)
        {
            int sum = 0;
            SumValues_140ba4fb0 f = { &sum };
            VisitList_140ba4fb0(args->list, f);
            result *= sum;
        }
    }
    else if (a == b)
    {
        SumValues_140ba4fb0 f = { &result };
        VisitList_140ba4fb0(args->list, f);
    }
    *dest += result;
    return 1;
}
}   // namespace f4m_140ba4fb0
