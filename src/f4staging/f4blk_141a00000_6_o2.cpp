// src/f4staging/f4blk_141a00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x141a06020
namespace f4m_141a06020 {
struct Node_141a06020
{
    uint64_t unk00;
    Node_141a06020* next;
};

struct Container_141a06020
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Node_141a06020* listA;
    uint64_t unk38;
    Node_141a06020* listB;
    uint64_t unk48;
    uint64_t unk50;
};

void FUN_141a06300(Container_141a06020* self, Node_141a06020* node);

void FUN_141a06020(Container_141a06020* self)
{
    self->unk50 = 0;

    Node_141a06020* node = self->listA;
    while (node != 0)
    {
        Node_141a06020* current = node;
        node = node->next;
        FUN_141a06300(self, current);
    }

    node = self->listB;
    while (node != 0)
    {
        Node_141a06020* current = node;
        node = node->next;
        FUN_141a06300(self, current);
    }

    self->listA = 0;
    self->listB = 0;
    self->unk48 = 0;
}
}   // namespace f4m_141a06020

// @f4 0x141a060b0
namespace f4m_141a060b0 {
// src: PC_PDB_2019 0x141a060b0
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_None };
struct ChunkHeader { unsigned long long m_bits; ChunkHeader* m_next; };
struct ChunkList { ChunkHeader* m_first; ChunkHeader* m_last; };
class MemoryManager {
public:
  void* m_allocator; void* m_allocatorUd; int m_chunkColor; unsigned long long m_used; unsigned long long m_high;
  ChunkList m_allocationList;
  void* allocateNoHeader(unsigned long long size, AllocTypes t);
  void* allocate(unsigned long long new_size, AllocTypes allocType);
};
void* MemoryManager::allocate(unsigned long long new_size, AllocTypes allocType)
{
  ChunkHeader* h = (ChunkHeader*)allocateNoHeader(new_size, allocType);
  if (h) {
    h->m_bits = (((new_size << 8) | (unsigned long long)(long long)allocType) << 2) | (unsigned long long)(long long)m_chunkColor;
    h->m_next = m_allocationList.m_last;
    m_allocationList.m_last = h;
    return h;
  }
  return 0;
}
}
}
}   // namespace f4m_141a060b0

// @f4 0x141a06130
namespace f4m_141a06130 {
extern uint64_t FUN_141a06180(uint64_t, uint64_t, uint32_t);

void FUN_141a06130(int64_t argument1,int64_t argument2,int argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)FUN_141a06180((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  if (value1 != (uint64_t *)0x0) {
    *value1 = (((argument2 << 8) | (int64_t)argument3) << 2) | (int64_t)*(int *)(argument1 + 0x10);
  }
  return;
}
}   // namespace f4m_141a06130

// @f4 0x141a06180
namespace f4m_141a06180 {
struct Stream_141a06180
{
    void* (*read)(void* context, uint64_t offset, uint32_t flags, uint64_t size);  
    void* context;                                                                 
    uint64_t unk10;                                                                
    uint64_t position;                                                             
    uint64_t maxPosition;                                                          
};

void FUN_141a06180(Stream_141a06180* stream, uint64_t size)
{
    void* result = stream->read(stream->context, 0, 0, size);
    if (result != nullptr)
    {
        stream->position += size;
        uint64_t pos = stream->position;
        if (stream->maxPosition > pos)
            pos = stream->maxPosition;
        stream->maxPosition = pos;
    }
}
}   // namespace f4m_141a06180

// @f4 0x141a061d0
namespace f4m_141a061d0 {
// src: PC_PDB_2019 0x141a061d0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141a061d0(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    int32_t t3;
    t0 = *(uint64_t*)(self + 0x8);
    r1 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t, uint32_t))*(uint8_t**)(self))(t0, 0, 0, 0xe8);
    t2 = *(uint8_t**)(self);
    if ((r1 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x18) = (*(uint64_t*)(self + 0x18) + (uint64_t)0xe8);
        *(uint64_t*)(self + 0x20) = (*(uint64_t*)(self + 0x20) + (uint64_t)0xe8);
        t3 = *(int32_t*)(self + 0x10);
        *(uint64_t*)(self + 0x50) = r1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r1) = ((uint64_t)(int64_t)t3 | (uint64_t)0x3a038);
        *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x8) = ((uint64_t*)(self + 0x30))[0];
        *(uint64_t*)(self + 0x30) = r1;
        return (uint8_t*)r1;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}
}   // namespace f4m_141a061d0

// @f4 0x141a06230
namespace f4m_141a06230 {
// src: PC_PDB_2019 0x141a06230
void FUN_141a06230(void* self) {
    void** head = (void**)((char*)self + 0x30);
    void* first = *head;
    *(void**)((char*)self + 0x40) = first;
    char* selfPtr = (char*)self + 0x38;
    *head = 0;
    *(void**)((char*)self + 0x48) = selfPtr;
}
}   // namespace f4m_141a06230

// @f4 0x141a06250
namespace f4m_141a06250 {
namespace hkbInternal { namespace hks {

class ChunkHeader { public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct ChunkList {
    ChunkHeader* m_head;
    ChunkHeader* m_tail;
};

class MemoryManager {
public:
    void* m_allocator;
    void* m_allocatorUd;
    unsigned __int64 m_chunkColor;
    unsigned __int64 m_used;
    unsigned __int64 m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    void* m_state;

    int sweep(int workToDo, int freeChunkCost, int traverseCost, int target);
    void SweepChunk(ChunkHeader* chunk);
};

// src: PC_PDB_2019 0x141a06250
int MemoryManager::sweep(int workToDo, int freeChunkCost, int traverseCost, int target)
{
    ChunkHeader* chunk = m_lastKeptChunk->m_next;
    while (chunk) {
        ChunkHeader* next = chunk->m_next;
        if (!(chunk->m_flags & 1)) {
            m_lastKeptChunk->m_next = next;
            workToDo -= freeChunkCost;
            SweepChunk(chunk);
        } else {
            workToDo -= traverseCost;
            m_lastKeptChunk = chunk;
            chunk->m_flags &= ~1ULL;
        }
        chunk = next;
        if (workToDo < target)
            return workToDo;
    }
    m_lastKeptChunk->m_next = m_allocationList.m_tail;
    m_allocationList.m_tail = m_sweepList.m_tail;
    m_sweepList.m_tail = 0;
    m_lastKeptChunk = 0;
    return workToDo;
}

}}
}   // namespace f4m_141a06250

// @f4 0x141a06300
namespace f4m_141a06300 {
namespace hkbInternal
{
struct hksInstruction { unsigned word; };

struct HksObject
{
    unsigned type;
    union { void* pointer; float number; int boolean; } value;
};

namespace hks
{
// Field names without symbol information are inferred.
class GenericChunkHeader
{
public:
    size_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

enum AllocTypes
{
    Table, HashNodes, TableArray, MethodChunk = 5, Constants, DebugData,
    Instructions = 10, ChildMethods, Thread = 14, StackValues, StackRecords
};

struct Metatable;
struct HashTable : ChunkHeader
{
    class Node;
    Metatable* metatable;
    unsigned tableFlags;
    unsigned hashMask;
    Node* nodes;
    HksObject* array;
    unsigned arrayCount;

    static size_t getHashPartBytes(unsigned count);
    static void* hashNodesToAllocation(Node* nodes, unsigned count);
};

class InternString;
struct Method : ChunkHeader
{
    template<class T> struct Array
    {
        unsigned count;
        T* data;
    };
    struct LocalInfo
    {
        InternString* name;
        int firstInstruction;
        int lastInstruction;
    };
    struct DebugInfo
    {
        int firstLine;
        int lastLine;
        Array<unsigned> lines;
        Array<InternString*> upvalueNames;
        InternString* source;
        InternString* name;
        Array<LocalInfo> locals;
    };
    static size_t sizeofDebugInfo(DebugInfo* debug)
    {
        return sizeof(*debug) + debug->lines.count * sizeof(unsigned) +
               debug->upvalueNames.count * sizeof(InternString*) +
               debug->locals.count * sizeof(LocalInfo);
    }

    unsigned short uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned char uiUnknown14; // meaning unknown
    unsigned char flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* debug;
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        const hksInstruction* returnAddress;
        int tailCalls;
        int resultCount;
    };
    ActivationRecord* records;
    ActivationRecord* end;
    size_t capacity() const { return end - records; }
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
    const hksInstruction* hookReturn;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* allocation;
    size_t size() const { return limit - allocation; }
};

inline unsigned ApiStackBytes(const ApiStack& stack)
{
    if (!stack.allocation)
        return 0;
    return static_cast<unsigned>((stack.size() + 5) * sizeof(HksObject));
}
struct HksGlobal;
class MemoryManager
{
public:
    void release(void*, size_t, AllocTypes);
    void SweepChunk(ChunkHeader* objPtr);
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a06300
void MemoryManager::SweepChunk(ChunkHeader* objPtr)
{
    const AllocTypes type = static_cast<AllocTypes>((objPtr->flags >> 2) & 255);
    const size_t size = objPtr->flags >> 10;
    switch (type)
    {
    case Table:
    {
        HashTable* table = static_cast<HashTable*>(objPtr);
        if (table->nodes)
        {
            const unsigned count = table->hashMask + 1;
            release(HashTable::hashNodesToAllocation(table->nodes, count),
                    HashTable::getHashPartBytes(count), HashNodes);
        }
        if (table->array)
            release(table->array, table->arrayCount * sizeof(HksObject), TableArray);
        break;
    }
    case MethodChunk:
    {
        Method* method = static_cast<Method*>(objPtr);
        if (method->instructions.data && !(method->flags & 8))
            release(const_cast<hksInstruction*>(method->instructions.data),
                    method->instructions.count * sizeof(hksInstruction), Instructions);
        if (method->constants.data)
            release(method->constants.data, method->constants.count * sizeof(HksObject), Constants);
        if (method->children.data)
            release(method->children.data, method->children.count * sizeof(Method*), ChildMethods);
        if (method->debug)
            release(method->debug, Method::sizeofDebugInfo(method->debug), DebugData);
        break;
    }
    case Thread:
    {
        lua_State* state = static_cast<lua_State*>(objPtr);
        if (state->m_apistack.allocation)
        {
            release(state->m_apistack.allocation, ApiStackBytes(state->m_apistack), StackValues);
        }
        if (state->m_callStack.records)
            release(state->m_callStack.records, state->m_callStack.capacity() * sizeof(CallStack::ActivationRecord), StackRecords);
        break;
    }
    }
    release(objPtr, size, type);
}
}
}
}   // namespace f4m_141a06300

// @f4 0x141a064d0
namespace f4m_141a064d0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a064d0(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  argument1[3] = argument1[3] - argument3;
                     ((Callback4V)(*argument1))((uint64_t)(argument1[1]), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a064d0

// @f4 0x141a064f0
namespace f4m_141a064f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b];
    unsigned char m1b; // +0x1b
};

void FUN_141a1b3b0(void*, void*, int);

void FUN_141a064f0(void* apArg1, Object* apArg2)
{
    FUN_141a1b3b0(apArg1, &apArg2->m1b, 0x1c);
}
}   // namespace f4m_141a064f0

// @f4 0x141a06510
namespace f4m_141a06510 {
namespace hkbInternal {

namespace hks {

struct InternString {
    unsigned __int64 m_flags;
    unsigned __int64 m_sizeAndFlags;
};

enum AllocTypes { ALLOC_STRING = 0x1c };

class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};

struct HksGlobal {
    MemoryManager m_memoryManager;
};

}

struct lua_State {
    char header[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;

    unsigned int removeItem(lua_State* s, unsigned int index);

private:
    int naturalPosition(unsigned int index) const;
};

// src: PC_PDB_2019 0x141a06510
unsigned int StringTable::removeItem(lua_State* s, unsigned int index)
{
    m_count--;
    InternString* removed = m_data[index];
    s->m_global->m_memoryManager.release(removed, (removed->m_sizeAndFlags & 0x3fffffffffffffffULL) + 0x1b, ALLOC_STRING);
    m_data[index] = 0;

    if (m_data[(index + 1) & m_mask] == 0)
        return index;

    unsigned int hole = index;
    unsigned int end = index + 2;
    while (m_data[end & m_mask] != 0)
        end++;

    unsigned int cur = end - 1;
    unsigned int low = index;
    while (cur > hole) {
        unsigned int natural = naturalPosition(cur);
        unsigned int mask = m_mask;
        bool wrapped = end >= mask + 1 || natural > cur;
        unsigned int endSlot = end & mask;
        bool direct = !wrapped && natural <= hole;
        bool before = wrapped && natural <= hole && natural > endSlot;
        bool across = wrapped && natural >= index && hole < endSlot;
        if (direct || before || across) {
            unsigned int dst = hole & mask;
            unsigned int src = cur & mask;
            m_data[dst] = m_data[src];
            m_data[src] = 0;
            hole = cur;
            cur = end;
            if (dst < low) {
                if (src >= low) {
                    for (unsigned int j = dst + 1; j < low; j++) {
                        InternString* str = m_data[j];
                        if (str && !(str->m_sizeAndFlags & 0x8000000000000000ULL))
                            str->m_flags |= 1;
                    }
                    low = dst;
                }
            } else if (src < low) {
                InternString* str = m_data[dst];
                if (!(str->m_sizeAndFlags & 0x8000000000000000ULL))
                    str->m_flags |= 1;
            }
        }
        cur--;
    }
    return low;
}

}

}
}   // namespace f4m_141a06510

// @f4 0x141a06710
namespace f4m_141a06710 {
uint32_t FUN_141a06710(int64_t *argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)
                    (*argument1 + (uint64_t)(*(uint32_t *)((int64_t)argument1 + 0xc) & argument2) * 8) +
                  0x10) & *(uint32_t *)((int64_t)argument1 + 0xc);
}
}   // namespace f4m_141a06710

// @f4 0x141a06740
namespace f4m_141a06740 {
void FUN_141a06f10(void* a, void* b, void* c, void* d, void* e, uint32_t f);

void FUN_141a06740(void* a, void* b, void* c, void* d, uint32_t stackArg)
{
    FUN_141a06f10(a, b, 0, c, d, stackArg);
}
}   // namespace f4m_141a06740

// @f4 0x141a06770
namespace f4m_141a06770 {
struct Arg_141a06770
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint32_t unk10;   
    uint32_t unk14;   
};
void FUN_141a06f10(void*,void*,void*,void*,void*,uint32_t);

void FUN_141a06770(void* arg0, void* arg1, Arg_141a06770* arg2, void* arg3)
{
    uint32_t value = arg2->unk10;
    FUN_141a06f10(arg0, arg1, (void*)arg2, (void*)&arg2->unk14, arg3, value);
}
}   // namespace f4m_141a06770

// @f4 0x141a067a0
namespace f4m_141a067a0 {
namespace hkbInternal {
namespace hks {

struct InternString_141a067a0 {
    uint8_t pad00[8];
    size_t length;
    uint32_t hash;
    char data[1];
};

struct StringTable_141a067a0 {
    InternString_141a067a0* intern_inplace(void* s, InternString_141a067a0* istr, size_t len);
};

extern "C" {
InternString_141a067a0* __fastcall FUN_141a06f10(
    StringTable_141a067a0* self, void* s, InternString_141a067a0* istr, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Computes the hash of an in-place InternString buffer and inserts it into the string table.
// src: PC_PDB_2019 0x141a067a0
InternString_141a067a0* StringTable_141a067a0::intern_inplace(void* s, InternString_141a067a0* istr, size_t len) {
    const char* str = istr->data;
    uint32_t h = stringHash_inline(str, len);
    istr->length = len;
    istr->hash = h;
    return FUN_141a06f10(this, s, istr, str, len, h);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a067a0

// @f4 0x141a06a10
namespace f4m_141a06a10 {
namespace hkbInternal {
namespace hks {

struct InternString_141a06a10 {
    uint8_t pad00[8];
    uint64_t lenAndFlags;
};

struct StringTable_141a06a10 {
    uint8_t pad00[0x10];
    void* pinnedList;

    InternString_141a06a10* internPinned(void* s, const char* str, size_t len);
};

extern "C" {
InternString_141a06a10* __fastcall FUN_141a06740(StringTable_141a06a10* self, void* s, const char* str, size_t len, uint32_t hash);
void __fastcall FUN_141a5b4a0(void* list, InternString_141a06a10* istr);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Interns a string and pins it in the string table if not already pinned.
// src: PC_PDB_2019 0x141a06a10
InternString_141a06a10* StringTable_141a06a10::internPinned(void* s, const char* str, size_t len) {
    uint32_t h = stringHash_inline(str, len);
    InternString_141a06a10* istr = FUN_141a06740(this, s, str, len, h);
    if ((istr->lenAndFlags & 0x8000000000000000ULL) == 0) {
        FUN_141a5b4a0(this->pinnedList, istr);
    }
    return istr;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a06a10

// @f4 0x141a06c90
namespace f4m_141a06c90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{

enum AllocTypes
{
    ALLOC_TYPE_29 = 0x1d
};

class MemoryManager
{
public:
    void* allocateNoHeader(uint64_t size, AllocTypes type);
};

struct StringTable
{
    void* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

}

struct lua_State
{
    uint8_t unknown000[0x10];
    hks::MemoryManager* memoryManager;
};

}

void FUN_141a06c90(hkbInternal::hks::StringTable* object, hkbInternal::lua_State* state, unsigned int count)
{
    object->unknown008 = 0;
    object->unknown00c = count - 1;
    hkbInternal::hks::MemoryManager* manager = state->memoryManager;
    uint64_t size = (uint64_t)count * 8;
    void* entries = manager->allocateNoHeader(size, hkbInternal::hks::ALLOC_TYPE_29);
    object->entries = entries;
    memset(entries, 0, size);
    object->unknown010 = 0;
}
}   // namespace f4m_141a06c90

// @f4 0x141a06cf0
namespace f4m_141a06cf0 {
namespace hkbInternal {
struct lua_State;
namespace hks {

class InternString;

class StringPinner
{
public:
    struct Node
    {
        InternString* m_strings[0x20];
        Node* m_next;
    };

    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
};

void* FUN_141a1b3c0(lua_State* s, unsigned __int64 size, unsigned int tag);

class StringTable
{
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

    StringPinner* pushPinnedStack(lua_State* s);
};

// src: PC_PDB_2019 0x141a06cf0
StringPinner* StringTable::pushPinnedStack(lua_State* s)
{
    StringPinner* pinner = (StringPinner*)FUN_141a1b3c0(s, sizeof(StringPinner), 0x1e);
    if (pinner)
    {
        StringPinner* prev = m_pinnedStrings;
        pinner->m_state = s;
        pinner->m_firstNode.m_next = 0;
        pinner->m_prev = prev;
        pinner->m_currentNode = &pinner->m_firstNode;
        pinner->m_nextStringsPlace = pinner->m_firstNode.m_strings;
        m_pinnedStrings = pinner;
    }
    return pinner;
}

}
}
}   // namespace f4m_141a06cf0

// @f4 0x141a06d60
namespace f4m_141a06d60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a064d0(void*, void*, int, int);
void FUN_141a4aba0(void*, void*);

void FUN_141a06d60(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m10->m8;
    FUN_141a4aba0(apArg1->m10, apArg2);
    FUN_141a064d0(apArg2->m10, apArg1->m10, 0x128, 0x1e);
    apArg1->m10 = (Object2*)value;
}
}   // namespace f4m_141a06d60

// @f4 0x141a06dc0
namespace f4m_141a06dc0 {
void FUN_141a064d0(__int64, __int64, __int64, int);

void FUN_141a06dc0(__int64 obj, __int64 obj2)
{
    __int64 cursor;
    __int64 count;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    unsigned int value = (unsigned int)*(int*)((char*)obj + 0xc) + 1;
    if (value != 0) {
        cursor = 0;
        count = value;
        value2 = -9223372036854775807 - 1;
        do {
            ptr = *(__int64*)((char*)cursor + *(__int64*)obj);
            if (ptr != 0) {
                value3 = *(__int64*)((char*)ptr + 8);
                if ((value2 & value3) == 0) {
                    FUN_141a064d0(*(__int64*)((char*)obj2 + 0x10), ptr, (value3 & 4611686018427387903) + 27, 28);
                }
            }
            cursor += 8;
            --count;
        } while (count != 0);
    }
    FUN_141a064d0(*(__int64*)((char*)obj2 + 0x10), *(__int64*)obj, (__int64)((unsigned int)*(int*)((char*)obj + 0xc) + 1) << 3, 29);
}
}   // namespace f4m_141a06dc0

// @f4 0x141a06e80
namespace f4m_141a06e80 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profileDumpAllocations@StringTable@hks@hkbInternal@@QEBA_KPEAUlua_State@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		unsigned __int64 profileDumpAllocations(hkbInternal::lua_State * s) const;
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
    unsigned __int64 StringTable::profileDumpAllocations(hkbInternal::lua_State* s) const
    {
        unsigned __int64 total = (unsigned __int64)(m_mask + 1) * 8;
        for (unsigned int i = 0; i < m_mask + 1; ++i) {
            InternString* str = m_data[i & m_mask];
            if (str) {
                unsigned __int64 bits = str->m_lengthbits;
                if ((bits & 0x8000000000000000ULL) == 0) {
                    total = total + 0x1b + (bits & 0x3fffffffffffffffULL);
                }
            }
        }
        return total;
    }
}}
}   // namespace f4m_141a06e80

// @f4 0x141a06f10
namespace f4m_141a06f10 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
class InternString : public GenericChunkHeader {
public:
  static InternString *getStringMemory(lua_State *, size_t);
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
  bool equals(const char *bytes, size_t length, unsigned hash) const {
    if (m_hash != hash || (m_lengthbits & ~(STATIC_BIT_MASK | COMPILER_BIT_MASK)) != length)
      return false;
    if (!length)
      return true;
    size_t i = 0;
    do {
      if (m_hash != hash || bytes[i] != m_data[i])
        return false;
      ++i;
    } while (i < length);
    return true;
  }
};
enum AllocTypes { StringPinnerNode = 31 };
class MemoryManager {
  void *(*m_allocator)(void *, void *, size_t, size_t);
  void *m_allocatorUd;
  int m_chunkColor;
  size_t m_used, m_highwatermark;
  ChunkHeader m_allocationList, m_sweepList;
  ChunkHeader *m_lastKeptChunk;
  lua_State *m_state;

public:
  void release(void *, size_t, AllocTypes);
};
struct GarbageCollector {
  char collectionState[0x60];
  unsigned m_phase;
  bool isSweeping() const { return m_phase >= 2 && m_phase <= 4; }
};
struct HksGlobal {
  MemoryManager m_memory;
  GarbageCollector m_collector;
};
} // namespace hks
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal *m_global;
};

namespace hks {
class StringTable {
  InternString **m_data;
  unsigned m_count, m_mask;
  void grow(lua_State *s);
  InternString *real_intern_inplace(lua_State *s, InternString *new_str, const char *data,
                                    size_t length, unsigned hash);
  size_t index(unsigned hash) const { return size_t(hash) & size_t(m_mask); }
};

// src: PC_PDB_2019 0x141a06f10
InternString *StringTable::real_intern_inplace(lua_State *s, InternString *new_str,
                                               const char *data, size_t length, unsigned hash) {
  for (unsigned probe = hash; InternString *entry = m_data[index(probe)]; ++probe) {
    if (entry->equals(data, length, hash)) {
      if (s->m_global->m_collector.isSweeping() &&
          !(entry->m_lengthbits & InternString::STATIC_BIT_MASK))
        entry->m_flags |= 1;
      return entry;
    }
  }
  if (m_count + 1 > (m_mask + 1) / 2)
    grow(s);
  if (!new_str) {
    new_str = InternString::getStringMemory(s, length);
    new_str->m_lengthbits = length;
    new_str->m_hash = hash;
    memcpy(new_str->m_data, data, length);
    new_str->m_data[length] = 0;
  }
  ++m_count;
  unsigned probe = new_str->m_hash;
  while (m_data[index(probe)])
    ++probe;
  m_data[index(probe)] = new_str;
  return new_str;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a06f10
