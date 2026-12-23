// src/f4staging/f4blk_141c20000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c29f70
namespace f4m_141c29f70 {
class NiObject_141c29f70
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual bool IsEqual(NiObject_141c29f70* other);    // slot 31
};

struct Item_141c29f70 { char data[0x20]; };

bool FUN_141c2bd10(void* self, void* other);
bool FUN_141c2b090(Item_141c29f70* a, Item_141c29f70* b);

struct Blend_141c29f70
{
    char pad00[0x18];
    uint8_t b18;                    // 0x18
    uint8_t count;                  // 0x19
    uint8_t b1a;                    // 0x1a
    uint8_t b1b;                    // 0x1b
    uint8_t b1c;                    // 0x1c
    uint8_t b1d;                    // 0x1d
    char pad1e[2];
    Item_141c29f70* items;          // 0x20
    NiObject_141c29f70* object;     // 0x28
    float f30;                      // 0x30
    float f34;                      // 0x34

    bool FUN_141c29f70(Blend_141c29f70* other);
};

bool Blend_141c29f70::FUN_141c29f70(Blend_141c29f70* other)
{
    if (!FUN_141c2bd10(this, other))
        return false;
    if (count != other->count)
        return false;
    for (uint8_t i = 0; i < count; ++i)
    {
        if (!FUN_141c2b090(&items[i], &other->items[i]))
            return false;
    }
    if (b18 == other->b18 && f30 == other->f30 && b1a == other->b1a && b1b == other->b1b
        && (!object || object->IsEqual(other->object)) && object == other->object
        && f34 == other->f34 && b1c == other->b1c && b1d == other->b1d)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141c29f70
