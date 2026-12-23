// src/f4staging/f4blk_141a30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a3f050
namespace f4m_141a3f050 {
// src: PC_PDB_2019 0x141a3f050 hkbInternal::hks::serialize_unpersist
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x10]; void* m_memory; char pad18[0x30]; HksObject* m_top; HksObject* m_base; };
const char* FUN_141a0f680(lua_State* s, int narg, unsigned long long* len);                    // src: reasoned (luaL_checklstring)
extern "C" void FUN_141a03460(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int flags);  // src: reasoned (push closure)
extern "C" int FUN_141a033d0(lua_State* s, int nargs, int nresults, int errfunc);                          // src: reasoned (pcall)
int FUN_141a03320(lua_State* s);                                                                // src: reasoned (error)
namespace hks {
void* FUN_141a1b3a0(lua_State* s, unsigned long long size, int type);       // src: reasoned (getMemoryNoHeader)
void FUN_141a064d0(void* mm, void* p, unsigned long long size, int type);   // src: reasoned (MemoryManager::release)
int FUN_141a3efd0(lua_State* s);
struct MemoryReader {   // src: reasoned
  void* m_data;
  unsigned long long m_size;
  unsigned long long m_remaining;
  lua_State* m_L;
};
int FUN_141a3f050(lua_State* s)
{
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  int status;
  {
    MemoryReader reader;
    reader.m_L = s;
    const char* str = FUN_141a0f680(s, -1, &reader.m_size);
    reader.m_remaining = reader.m_size;
    reader.m_data = FUN_141a1b3a0(reader.m_L, reader.m_size, 0x16);
    memcpy(reader.m_data, str, reader.m_remaining);
    s->m_top--;
    FUN_141a03460(s, FUN_141a3efd0, 0, "unpersist_wrapper", 0);
    HksObject* top = s->m_top;
    HksObject saved = top[-1];
    long long n = (int)(top - s->m_base);
    for (long long i = 1; i < n; i++) top[-i] = top[-i - 1];
    top[-n] = saved;
    top->v = (unsigned long long)&reader;
    top->t = 2;
    s->m_top = top + 1;
    status = FUN_141a033d0(s, 2, 1, 0);
    FUN_141a064d0(reader.m_L->m_memory, reader.m_data, reader.m_size, 0x16);
  }
  if (status)
    return FUN_141a03320(s);
  return 1;
}
}
}
}   // namespace f4m_141a3f050

// @f4 0x141a3f8d0
namespace f4m_141a3f8d0 {
struct Searcher_141a3f8d0 {
    uint32_t unk00;
    uint8_t flags;      
};

int FUN_141a3fc80(Searcher_141a3f8d0* searcher, void* data, uint64_t start, uint64_t end, void* context);

int FUN_141a3f8d0(Searcher_141a3f8d0* searcher, void* data, uint64_t start, uint64_t end, uint64_t* outIndex, int64_t* outValue, void* context)
{
    uint64_t limit = 0x7fffffff;
    if (searcher->flags & 1)
        limit = start;

    for (uint64_t i = start; i <= end; ++i) {
        if (i > limit)
            break;
        int result = FUN_141a3fc80(searcher, data, i, end, context);
        int64_t value = result;
        if (result != -1) {
            *outIndex = i;
            *outValue = value;
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a3f8d0

// @f4 0x141a3f9a0
namespace f4m_141a3f9a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


int FUN_141a3f9a0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace f4m_141a3f9a0

// @f4 0x141a3f9c0
namespace f4m_141a3f9c0 {
void FUN_141a3f9c0(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument1 | *argument2;
  argument1[1] = argument1[1] | argument2[1];
  argument1[2] = argument1[2] | argument2[2];
  argument1[3] = argument1[3] | argument2[3];
  argument1[4] = argument1[4] | argument2[4];
  argument1[5] = argument1[5] | argument2[5];
  argument1[6] = argument1[6] | argument2[6];
  argument1[7] = argument1[7] | argument2[7];
  return;
}
}   // namespace f4m_141a3f9c0

// @f4 0x141a3fa00
namespace f4m_141a3fa00 {
void FUN_141a3fa00(uint32_t* bits, int32_t index)
{
    uint64_t word = static_cast<uint64_t>(index);
    uint32_t bit = static_cast<uint32_t>(index) & 0x1f;
    uint32_t mask = 1u << bit;
    bits[static_cast<int32_t>(word >> 5)] |= mask;
}
}   // namespace f4m_141a3fa00

// @f4 0x141a3fa30
namespace f4m_141a3fa30 {
static void FUN_141a3fa00(void* m, int bit, ...)
{
    ((unsigned int*)m)[bit >> 5] |= 1u << (bit & 31);
}

void FUN_141a3fa30(void* m, int from, int to)
{
    for (int i = from; i <= to; ++i)
        FUN_141a3fa00(m, i);
}
}   // namespace f4m_141a3fa30

// @f4 0x141a3fa60
namespace f4m_141a3fa60 {
void FUN_141a3fa60(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = ~*argument2;
  argument1[1] = ~argument2[1];
  argument1[2] = ~argument2[2];
  argument1[3] = ~argument2[3];
  argument1[4] = ~argument2[4];
  argument1[5] = ~argument2[5];
  argument1[6] = ~argument2[6];
  argument1[7] = ~argument2[7];
  return;
}
}   // namespace f4m_141a3fa60

// @f4 0x141a3fab0
namespace f4m_141a3fab0 {
// src: reasoned - bit array: returns bit 'index' (0 or 1) of the 32-bit words starting at this.
struct BitWords
{
	uint32_t FUN_141a3fab0(int index) const;

	uint32_t m_words[1];
};

uint32_t BitWords::FUN_141a3fab0(int index) const
{
	const int word = static_cast<int>(static_cast<uint64_t>(static_cast<int64_t>(index)) >> 5);
	return (m_words[word] >> (index & 31)) & 1;
}
}   // namespace f4m_141a3fab0

// @f4 0x141a3fad0
namespace f4m_141a3fad0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};


void* FUN_141a3fad0(void* apArg1, Object* apArg2, int apArg3, int apArg4)
{
    Object2* value = apArg2->m0;
    apArg2->m0 = (Object2*)&apArg2->m0->m28;
    value->m0 = apArg3;
    value->m8 = 0;
    value->m10 = 0;
    value->m18 = 0;
    value->m4 = apArg4;
    return value;
}
}   // namespace f4m_141a3fad0

// @f4 0x141a3fb00
namespace f4m_141a3fb00 {
extern uint8_t DAT_140000000;

int FUN_141a3fb00(uint8_t value)
{
    const uint8_t* table = &DAT_140000000 + 0x2df46b8;
    const int16_t* values = (const int16_t*)(&DAT_140000000 + 0x2df4a20);

    for (int i = 0; i < 0x14; ++i)
    {
        if (value == table[i])
            return values[i];
    }

    return (int8_t)value;
}
}   // namespace f4m_141a3fb00

// @f4 0x141a3fb40
namespace f4m_141a3fb40 {
struct LinkedNode_141a3fb40 {
    void* unk00;
    void* unk08;
    LinkedNode_141a3fb40* next; 
};

LinkedNode_141a3fb40* FUN_141a3fb40(LinkedNode_141a3fb40* node, LinkedNode_141a3fb40* target)
{
    LinkedNode_141a3fb40* current = node;
    for (;;) {
        LinkedNode_141a3fb40* next = current->next;
        if (next == target)
            return current;
        current = next;
    }
}
}   // namespace f4m_141a3fb40

// @f4 0x141a3fb70
namespace f4m_141a3fb70 {
int64_t FUN_141a3fb70(int64_t argument1,int64_t argument2)
{
  for (; (argument1 != 0 && (*(int64_t *)(argument1 + 0x18) != argument2));
      argument1 = *(int64_t *)(argument1 + 0x10)) {
  }
  return argument1;
}
}   // namespace f4m_141a3fb70

// @f4 0x141a3fb90
namespace f4m_141a3fb90 {
uint32_t FUN_141a3fb90(int *argument1,int argument2)
{
  uint32_t value1;
  uint32_t value2;

  value1 = 0;
  value2 = 0;
  do {
    if (argument1 == (int *)0x0) {
finish:
      return value2 & value1;
    }
    if ((*argument1 == 0x11e) && (argument1[1] == argument2)) {
      value1 = 1;
    }
    if ((*argument1 == 0x11f) && (argument1[1] == argument2)) {
      value2 = 1;
      goto finish;
    }
    argument1 = *(int **)(argument1 + 4);
  } while( true );
}
}   // namespace f4m_141a3fb90

// @f4 0x141a3fbe0
namespace f4m_141a3fbe0 {
void FUN_141a3fbe0(int64_t *argument1,uint64_t argument2,int64_t argument3,int64_t argument4)
{
  if ((uint64_t *)*argument1 != (uint64_t *)0x0) {
    *(uint64_t *)*argument1 = argument2;
  }
  if ((uint64_t *)argument1[1] != (uint64_t *)0x0) {
    *(uint64_t *)argument1[1] = argument2;
  }
  argument1[1] = argument4;
  *argument1 = argument3;
  return;
}
}   // namespace f4m_141a3fbe0
