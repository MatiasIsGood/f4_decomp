// src/f4staging/f4blk_141710000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14171c160
namespace f4m_14171c160 {
extern float FUN_1416e6ee0();

class EnableTarget14171c160 {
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
    virtual void SetEnabled(bool enabled);

    char data[0x100];
    bool enabled : 1;
};

struct EnableOwner14171c160 {
    char header[0x10];
    EnableTarget14171c160* target;
};

// src: reasoned name (enables the target when the current value is zero, only when its state bit differs)
void EnableOwner14171c160_Sync(EnableOwner14171c160* owner)
{
    EnableTarget14171c160* target = owner->target;
    if (target) {
        float value = FUN_1416e6ee0();
        bool enabled = target->enabled;
        bool enable = value == 0.0f;
        if (enabled != enable) {
            target->SetEnabled(enable);
        }
    }
}
}   // namespace f4m_14171c160
