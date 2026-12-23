// src/f4staging/f4blk_140040000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400414d0
namespace f4m_1400414d0 {
struct ValueOwner
{
    virtual ~ValueOwner();
    virtual float Unk01(void* info);
};

struct Subject
{
    uint8_t unk00[0x58];
    ValueOwner values;
};

struct SlotItem
{
    uint8_t unk000[0x100];
    void* info;
};

struct ResultList
{
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

void FUN_14003eae0(ResultList* list, void* source, SlotItem* item, float value);

struct SlotVisitor
{
    Subject** subject;
    bool* force;
    ResultList* list;
    void** source;
};

struct SlotOwner
{
    uint8_t unk00[0x58];
    SlotItem* slots[26];

    void FUN_1400414d0(SlotVisitor& visitor);
};

void SlotOwner::FUN_1400414d0(SlotVisitor& visitor)
{
    for (int i = 0; i < 26; ++i)
    {
        SlotItem* item = slots[i];
        if (item && item->info)
        {
            float value = (*visitor.subject)->values.Unk01(item->info);
            if (value < 100.0f || *visitor.force)
            {
                FUN_14003eae0(visitor.list, *visitor.source, item, value);
                if (visitor.list->unk08)
                    visitor.list->unk18 = 0;
            }
        }
    }
}
}   // namespace f4m_1400414d0
