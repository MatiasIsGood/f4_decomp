// src/f4staging/f4blk_140ca0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x140caa470
namespace f4m_140caa470 {
extern "C" float DAT_142c4b1f0;
extern "C" float DAT_142c48d60;
extern "C" float DAT_143788b74;
extern "C" __m128 DAT_142c49190;
extern "C" float FUN_142936e64(float x);

extern "C" float FUN_140caa470(float x)
{
    if (x > DAT_142c4b1f0)
    {
        if (x < DAT_142c48d60)
        {
            return FUN_142936e64(x);
        }
        return DAT_143788b74;
    }

    float val = DAT_143788b74;
    __m128 mask = DAT_142c49190;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    return -DAT_143788b74; 
}
}   // namespace f4m_140caa470
