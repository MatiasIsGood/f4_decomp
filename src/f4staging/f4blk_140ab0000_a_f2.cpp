// src/f4staging/f4blk_140ab0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140aba4b0
namespace f4m_140aba4b0 {
extern void* DAT_145aa4388;

void* FUN_140ac8840(void* arg);
void FUN_140560d00(int code, void* data, void* out, float* result);

struct Cache_140aba4b0 {
    float value;      
    bool valid;       
    uint8_t unk05[3];
    void* source;     
};

struct Holder_140aba4b0 {
    Cache_140aba4b0* cache;
};

bool FUN_140aba4b0(Holder_140aba4b0* holder)
{
    Cache_140aba4b0* cache = holder->cache;
    if (!cache->valid)
    {
        void* data = FUN_140ac8840(cache->source);
        float result = 0.0f;
        FUN_140560d00(0x4a, DAT_145aa4388, data, &result);
        cache->value = result;
        if (!cache->valid)
            cache->valid = true;
    }
    return 0.0f == cache->value;
}
}   // namespace f4m_140aba4b0
