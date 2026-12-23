// src/f4staging/f4blk_141a80000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a8b890
namespace f4m_141a8b890 {
struct Candidate_141a8b890 {
    uint8_t unk00[0x40];
};

struct CandidateList_141a8b890 {
    Candidate_141a8b890* data;
    int32_t count;
};

struct Context_141a8b890 {
    uint8_t unk00[0x28];
    int32_t limit;
};

float FUN_141a8b550(void* a, Context_141a8b890* context, Candidate_141a8b890* candidate);

int32_t FUN_141a8b890(void* a, Context_141a8b890* context, CandidateList_141a8b890* list, float threshold)
{
    int32_t best = -1;
    if (context->limit != 0x7fffffff)
    {
        float bestValue = threshold;
        int32_t i = 0;
        while (i < list->count)
        {
            Candidate_141a8b890* candidate = &list->data[i];
            float value = FUN_141a8b550(a, context, candidate);
            if (value < bestValue)
            {
                bestValue = value;
                best = i;
            }
            ++i;
        }
    }
    return best;
}
}   // namespace f4m_141a8b890
