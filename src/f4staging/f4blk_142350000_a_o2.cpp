// src/f4staging/f4blk_142350000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14235a2a0
namespace f4m_14235a2a0 {
// src: expat 2.1.0 xmlparse.c (the version string "expat_2.1.0" is in the executable)

struct BLOCK;
struct ENCODING;
struct XML_Memory_Handling_Suite;

struct STRING_POOL {
  BLOCK *blocks;
  BLOCK *freeBlocks;
  const char *end;
  char *ptr;
  char *start;
  const XML_Memory_Handling_Suite *mem;
};

enum XML_Error {
  XML_ERROR_NONE = 0,
  XML_ERROR_NO_MEMORY = 1
};

unsigned int FUN_142358c20(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool);
unsigned char FUN_1423570d0(STRING_POOL *pool);

int storeAttributeValue(void *parser, const ENCODING *enc, unsigned char isCdata, const char *ptr, const char *end, STRING_POOL *pool)
{
  XML_Error result = (XML_Error)FUN_142358c20(parser, enc, isCdata, ptr, end, pool);
  if (result)
    return result;
  if (!isCdata && pool->ptr - pool->start != 0 && pool->ptr[-1] == 0x20)
    --pool->ptr;
  if (pool->ptr == pool->end && !FUN_1423570d0(pool))
    return XML_ERROR_NO_MEMORY;
  *pool->ptr++ = 0;
  return XML_ERROR_NONE;
}
}   // namespace f4m_14235a2a0

// @f4 0x14235a8e0
namespace f4m_14235a8e0 {
struct ResolveHost;
typedef int (*ResolveHandler)(ResolveHost* host, uint64_t key, uint64_t expected, uint64_t* out);

struct ResolveOps;
typedef int (*ResolveCall)(ResolveOps* ops, uint64_t key, uint64_t expected, uint64_t* value);
struct ResolveOps {
    void* reserved;
    ResolveCall resolve;       // +8
};

struct ResolveHost {
    uint8_t pad0[0x120];
    ResolveOps* ops;           // +0x120
    uint8_t pad1[0xf0];
    ResolveHandler handler;    // +0x218
    uint8_t pad2[0x8];
    uint64_t lastKey;          // +0x228
    uint8_t pad3[0x154];
    uint8_t locked;            // +0x384
};

extern int FUN_142359ed0(ResolveHost* host, uint64_t key, uint64_t expected, uint64_t* out);

int FUN_14235a8e0(ResolveHost* self, uint64_t key, uint64_t expected, uint64_t* out)
{
    uint64_t value = key;
    int status = self->ops->resolve(self->ops, key, expected, &value);
    switch (status) {
    case 14:
        key = value;
        if (key == expected) {
            if (!self->locked) {
                *out = key;
                return 0;
            }
        }
        break;
    case -1:
        if (!self->locked) {
            *out = key;
            return 0;
        }
        self->lastKey = key;
        return 5;
    case -2:
        if (!self->locked) {
            *out = key;
            return 0;
        }
        self->lastKey = key;
        return 6;
    }
    self->handler = FUN_142359ed0;
    return FUN_142359ed0(self, key, expected, out);
}
}   // namespace f4m_14235a8e0
