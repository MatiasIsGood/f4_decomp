// src/f4staging/f4blk_140890000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14089fe70
namespace f4m_14089fe70 {
// Element type of the four listener arrays; only the slots called here are named.
class Listener {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07(void* arg);
    virtual void Slot08(void* arg);
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14(void* arg);
    virtual void Slot15();
    virtual void Slot16(void* arg);
};

// Pointer array laid out as data, capacity, size.
struct ListenerArray {
    Listener** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

class ListenerOwner {
public:
    void FUN_14089ea60(void* arg);
    void FUN_14089fe70(void* arg);

    uint8_t pad00[0x98];
    ListenerArray first;   // 98
    uint8_t padb0[0x10];
    ListenerArray second;  // c0
    uint8_t padd8[0x8];
    ListenerArray third;   // e0
    uint8_t padf8[0x8];
    ListenerArray fourth;  // 100
};

// Runs the base step, then passes arg to every entry of the four arrays in turn.
void ListenerOwner::FUN_14089fe70(void* arg)
{
    FUN_14089ea60(arg);
    uint32_t count = first.size;
    for (uint32_t i = 0; i < count; ++i) {
        first.data[i]->Slot16(arg);
    }
    count = second.size;
    for (uint32_t i = 0; i < count; ++i) {
        second.data[i]->Slot07(arg);
    }
    count = third.size;
    for (uint32_t i = 0; i < count; ++i) {
        third.data[i]->Slot14(arg);
    }
    count = fourth.size;
    for (uint32_t i = 0; i < count; ++i) {
        fourth.data[i]->Slot08(arg);
    }
}
}   // namespace f4m_14089fe70

// @f4 0x14089ff80
namespace f4m_14089ff80 {
// src: reasoned name. The fields this function touches.
struct Record_14089ff80 {
    char unk0[0x60];
    void* part;  // 60
    char unk68[0x123];
    bool flag;  // 18b
};

void FUN_1410bfa50(void* part);  // tears the part down
void FUN_14089ed70(Record_14089ff80* record);  // the follow-up

// src: reasoned name. Sets the flag at +0x18b, tears the object at +0x60 down and runs 0x14089ed70.
void FUN_14089ff80(Record_14089ff80* record)
{
    record->flag = true;
    FUN_1410bfa50(record->part);
    FUN_14089ed70(record);
}
}   // namespace f4m_14089ff80

// @f4 0x14089ffb0
namespace f4m_14089ffb0 {
// src: reasoned name. The fields this function touches.
struct Record_14089ffb0 {
    char unk0[0x18b];
    bool flag;  // 18b
};

void FUN_1408a2680(Record_14089ffb0* record);  // the follow-up

// src: reasoned name. Clears the flag at +0x18b, then runs 0x1408a2680.
void FUN_14089ffb0(Record_14089ffb0* record)
{
    record->flag = false;
    FUN_1408a2680(record);
}
}   // namespace f4m_14089ffb0

// @f4 0x14089ffd0
namespace f4m_14089ffd0 {
// src: reasoned name. The fields this function touches.
struct Record_14089ffd0 {
    char unk0[0x60];
    void* part;  // 60
};

void FUN_1410bfa50(void* part);  // tears the part down
void FUN_1408a2680(Record_14089ffd0* record);  // the follow-up

// src: reasoned name. Tears the object at +0x60 down, then runs 0x1408a2680.
void FUN_14089ffd0(Record_14089ffd0* record)
{
    FUN_1410bfa50(record->part);
    FUN_1408a2680(record);
}
}   // namespace f4m_14089ffd0
