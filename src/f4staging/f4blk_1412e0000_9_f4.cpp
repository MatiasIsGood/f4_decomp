// src/f4staging/f4blk_1412e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412e9710
namespace f4m_1412e9710 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1412e9710
{
    explicit ScopedMemoryContext_1412e9710(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1412e9710() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Element_1412e9710
{
    void* value;
};

class Handler_1412e9710
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Process(Element_1412e9710* element, void* a, void* b, void* c);   // 0x168
};

struct Context_1412e9710
{
    Handler_1412e9710* handler;     // 0x00
    void* a;                        // 0x08
    void* b;                        // 0x10
    void* c;                        // 0x18
};

struct List_1412e9710
{
    Element_1412e9710* data;        // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10

    Element_1412e9710* begin() { return size == 0 ? 0 : data; }
    Element_1412e9710* end() { return size == 0 ? 0 : data + size; }

    int FUN_1412e9710(Context_1412e9710* ctx);
};

int List_1412e9710::FUN_1412e9710(Context_1412e9710* ctx)
{
    for (Element_1412e9710* it = begin(), *last = end(); it != last; ++it)
    {
        ScopedMemoryContext_1412e9710 scope(0x12);
        ctx->handler->Process(it, ctx->a, ctx->b, ctx->c);
    }
    return 1;
}
}   // namespace f4m_1412e9710
