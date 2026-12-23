// src/f4staging/f4blk_140b10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140b1a970
namespace f4m_140b1a970 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
extern uint64_t DAT_145a67180;
uint64_t FUN_140bea920();
uint64_t FUN_1409f5c00();
uint64_t FUN_1409f5c70();
uint64_t FUN_140b174e0();

char FUN_140b1a970(int64_t argument1,int64_t *argument2)

{
  int64_t *value1;
  int64_t *destination2;
  char value3;
  
  value3 = (char)(FUN_140bea920());
  if (((*(char *)(argument1 + 0x2e1) == '\0') && (*(char *)(argument1 + 0x2e2) == '\0')) &&
     (value3 == '\0')) {
    if (*(char *)(argument1 + 0x5dd) != '\0') {
      value1 = (int64_t *)FUN_1409f5c00();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2));
      if (*destination2 != *value1) {
        value1 = (int64_t *)FUN_1409f5c70();
        destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x10)))((uint64_t)(argument2));
        if (*destination2 != *value1) {
          value1 = (int64_t *)FUN_140b174e0();
          destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x10)))((uint64_t)(argument2));
          if (*destination2 != *value1) {
            return '\0';
          }
        }
      }
      return '\x01';
    }
    if (DAT_145a67180 != 0) {
      value1 = (int64_t *)FUN_140b174e0();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback4*>((*argument2 + 0x10)))((uint64_t)(argument2));
      value3 = *destination2 == *value1;
    }
  }
  return value3;
}
}   // namespace f4m_140b1a970
