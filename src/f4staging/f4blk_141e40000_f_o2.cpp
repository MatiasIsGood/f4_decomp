// src/f4staging/f4blk_141e40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141e4f230
namespace f4m_141e4f230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* FUN_141e4f230(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141e4f230

// @f4 0x141e4f280
namespace f4m_141e4f280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

struct Stack_141e4f280
{
    char pad00[0x10];
    int limit;                  // 0x10
    int pad14;
    char* top;                  // 0x18
    char pad20[0x08];
    char* base;                 // 0x28
};

void FUN_141507190(Stack_141e4f280* stack, void* block, int size);

void FUN_141e4f280(char* block, int count)
{
    int size = (count * 32 + 0x7f) & 0xffffff80;
    Stack_141e4f280* stack = (Stack_141e4f280*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size <= stack->limit && block + aligned == stack->top && stack->base != block)
    {
        stack->top = block;
        return;
    }
    FUN_141507190(stack, block, aligned);
}
}   // namespace f4m_141e4f280
