// src/f4staging/f4blk_140c70000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140c7a1f0
namespace f4m_140c7a1f0 {
void* FUN_140c4eb80(void*);
float FUN_140c4eb90(void*);
uint32_t FUN_140c79e10(uint64_t a1,int64_t a2);

static inline bool Cond_1(int64_t * a2)
{
    return (void *)*a2 == (void *)0x0;
  }
__forceinline uint8_t Cond_2(uint8_t c1)
{
    return c1 != '\0';
}

static inline bool Cond_3(int64_t * a2)
{
    return Cond_1(a2);
}

static inline char Cond_4(int bits)
{
    return (bits & 1) != 0;
}

static inline bool Cond_5(int64_t * a2)
{
    return Cond_3(a2);
}

static inline bool Cond_6(int64_t * a2)
{
    return Cond_5(a2);
}

uint64_t FUN_140c7a1f0(int64_t * a1,int64_t *a2)
{
  
  void * __restrict pv2;
  
  
  

  if (!(Cond_6(a2))) {
  pv2 = FUN_140c4eb80((void *)*a2);
  if (*(int *)((int64_t)pv2 + 0xd0) == 0x22) {
    pv2 = (void *)*a2;
  }
  else {
    pv2 = (void *)0x0;
  }
  {
        
          uint8_t c1;
        
          c1 = (int8_t)(FUN_140c79e10(*a1,(uint64_t)(pv2)));
        
          if (Cond_2(c1)) {
            unsigned int bits;
            {
              float f3;
              {
                float f4;
    f3 = FUN_140c4eb90(pv2);
    f4 = FUN_140c4eb90((void *)*a1);
    if ((fabsf(f3) > fabsf(f4)) && ((*(void **)a1[1] == (void *)0x0 || (f4 = FUN_140c4eb90(*(void **)a1[1]), fabsf(f3) < fabsf(f4))))) {
      *(void **)a1[1] = pv2;
    }
    }
              bits = *(unsigned int *)((uint64_t)pv2 + 0x84);
    bits >>= 10;
    }
            if (Cond_4(bits)) {
      *(void **)a1[2] = pv2;
    }
    return 1;
  }
        }
  return 1;
}
  else {
    return 1;
  }
}
}   // namespace f4m_140c7a1f0
