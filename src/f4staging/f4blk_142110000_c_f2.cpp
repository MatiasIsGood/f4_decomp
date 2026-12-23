// src/f4staging/f4blk_142110000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14211c190
namespace f4m_14211c190 {
extern char DAT_142c4bb83[];

struct CallbackObject14211c190 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void notify(const char* id, uint64_t value);
};

struct MatchTarget14211c190 {
    float value0;
    float value1;
    int32_t value2;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CallbackObject14211c190* callback;
};

struct Source14211c190 {
    int32_t* value0;
    int32_t* value1;
    int32_t* value2;
    uint8_t* flag;
};

extern "C" void FUN_140044040(void* obj, const char* id, uint64_t value);

bool FUN_14211c190(Source14211c190* source, MatchTarget14211c190** targetPtr)
{
    MatchTarget14211c190* target = *targetPtr;
    if (target != 0 &&
        static_cast<float>(*source->value0) == target->value0 &&
        static_cast<float>(*source->value1) == target->value1 &&
        target->value2 == *source->value2)
    {
        if (target->callback != 0)
            target->callback->notify(DAT_142c4bb83, -1);

        FUN_140044040(&(*targetPtr)->unk18, DAT_142c4bb83, 0);
        *source->flag = 1;
    }

    return *source->flag == 0;
}
}   // namespace f4m_14211c190
