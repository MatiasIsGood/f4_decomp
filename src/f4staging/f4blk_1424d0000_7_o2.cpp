// src/f4staging/f4blk_1424d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424d7c40
namespace f4m_1424d7c40 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern uint64_t DAT_145b5b6d8;
extern const float DAT_142c4b194;

struct SavedContext
{
    uint32_t value;
};

struct FoundVisitor
{
    bool* found;
};

struct VisitList
{
    void FUN_1424e1d90(const FoundVisitor& visitor, bool recurse);
};

struct TimedOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    VisitList list;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    float time;
    bool timed;

    void FUN_1424d7c40();
};

// Visits the list and, when something was found, records the current time.
void TimedOwner::FUN_1424d7c40()
{
    SavedContext saved = {DAT_146a8c9c0};
    DAT_146a8c9c0 = 0x4a;
    bool found = false;
    FoundVisitor visitor = {&found};
    list.FUN_1424e1d90(visitor, true);
    if (found)
    {
        float now = static_cast<float>(DAT_145b5b6d8) * DAT_142c4b194;
        timed = true;
        time = now;
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_1424d7c40

// @f4 0x1424d7f40
namespace f4m_1424d7f40 {
void FUN_1424d7cf0(char* object);

// Sets the flag at offset 0x9C, clears the 32-bit value at offset 0x98 and continues in FUN_1424d7cf0.
void FUN_1424d7f40(char* object)
{
    object[0x9C] = 1;
    *reinterpret_cast<unsigned int*>(object + 0x98) = 0;
    FUN_1424d7cf0(object);
}
}   // namespace f4m_1424d7f40
