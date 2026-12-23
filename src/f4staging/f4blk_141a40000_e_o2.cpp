// src/f4staging/f4blk_141a40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <cstdint>

// @f4 0x141a4e0f0
namespace f4m_141a4e0f0 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4e0f0 {
    uint8_t data[0x158];
};

struct HksDynVec_141a4e0f0 {
    struct Block {
        Elem_141a4e0f0 items[4];
        Elem_141a4e0f0* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4e0f0* cur;
    Elem_141a4e0f0* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e0f0
void HksDynVec_141a4e0f0::decrement() {
    Block* blk = curBlock;
    Elem_141a4e0f0* p = cur;
    Elem_141a4e0f0* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4e0f0* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4e0f0

// @f4 0x141a4e260
namespace f4m_141a4e260 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4e260 {
    uint8_t data[0x1e10];
};

struct HksDynVec_141a4e260 {
    struct Block {
        Elem_141a4e260 items[4];
        Elem_141a4e260* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4e260* cur;
    Elem_141a4e260* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e260
void HksDynVec_141a4e260::decrement() {
    Block* blk = curBlock;
    Elem_141a4e260* p = cur;
    Elem_141a4e260* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4e260* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 4) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4e260

// @f4 0x141a4e3d0
namespace f4m_141a4e3d0 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4e3d0 {
    uint8_t data[0x18];
};

struct HksDynVec_141a4e3d0 {
    struct Block {
        Elem_141a4e3d0 items[4];
        Elem_141a4e3d0* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4e3d0* cur;
    Elem_141a4e3d0* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e3d0
void HksDynVec_141a4e3d0::decrement() {
    Block* blk = curBlock;
    Elem_141a4e3d0* p = cur;
    Elem_141a4e3d0* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4e3d0* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4e3d0

// @f4 0x141a4e510
namespace f4m_141a4e510 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem_141a4e510 {
    uint8_t data[0x18];
};

struct HksDynVec_141a4e510 {
    struct Block {
        Elem_141a4e510 items[4];
        Elem_141a4e510* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem_141a4e510* cur;
    Elem_141a4e510* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e510
void HksDynVec_141a4e510::decrement() {
    Block* blk = curBlock;
    Elem_141a4e510* p = cur;
    Elem_141a4e510* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem_141a4e510* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace f4m_141a4e510

// @f4 0x141a4e660
namespace f4m_141a4e660 {
// src: PC_PDB_2019 0x141a4e660

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its remaining steps to the visitor; only what this check touches is
// declared here.
class GarbageCollector
{
public:
    void decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList);

private:
    __declspec(noreturn) void yield(VisitData_Header* endOfVisitDataList);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

void GarbageCollector::decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList)
{
    int newValue = m_stepsLeft - amount;
    if (newValue < m_target)
        yield(endOfVisitDataList);

    m_stepsLeft = newValue;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a4e660

// @f4 0x141a4e6b0
namespace f4m_141a4e6b0 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct IProfiler {
    virtual ~IProfiler();
    virtual void destroy(lua_State* s) = 0;
};

struct FrequencyProfiler : IProfiler {
    virtual void destroy(lua_State* s);
};

// src: PC_PDB_2019 0x141a4e6b0
void FrequencyProfiler::destroy(lua_State* s) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a4e6b0

// @f4 0x141a4e6c0
namespace f4m_141a4e6c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct Allocator
    {
        void (*release)(void* context, void* object, uint32_t size, uint32_t flags);
        void* context;
    };

    struct lua_State
    {
        uint8_t unknown000[0x10];
        Allocator* allocator;
    };

    namespace hks
    {
        class GettableProfiler
        {
        public:
            virtual void destroy(lua_State* state);
            uint8_t unknown008[8];
            void* slots[14];
        };
    }
}

void FUN_141a4e6c0(hkbInternal::hks::GettableProfiler* object, hkbInternal::lua_State* state)
{
    for (uint64_t index = 0; index != 14; ++index)
    {
        void*& slot = object->slots[index];
        if (slot != nullptr)
        {
            hkbInternal::Allocator* allocator = state->allocator;
            allocator->release(allocator->context, slot, 0x70, 0);
            slot = nullptr;
        }
    }
}
}   // namespace f4m_141a4e6c0

// @f4 0x141a4e720
namespace f4m_141a4e720 {
struct Self_141a4e720 {
    uint64_t unk00;
    Self_141a4e720* first;
    Self_141a4e720* second;
};

struct Delegate_141a4e720 {
    void (*unk00)(void* obj, void* target, uint32_t size, uint32_t flags); 
    void* obj;                                                        
};

struct Arg_141a4e720 {
    uint64_t unk00;                                                   
    uint64_t unk08;                                                   
    Delegate_141a4e720* delegate;                                     
};

void FUN_141a4e720(Self_141a4e720* self, Arg_141a4e720* arg)
{
    if (self->first) {
        FUN_141a4e720(self->first, arg);
        self->first = 0;
    }
    if (self->second) {
        FUN_141a4e720(self->second, arg);
        self->second = 0;
    }
    Delegate_141a4e720* delegate = arg->delegate;
    delegate->unk00(delegate->obj, self, 0x18, 0);
}
}   // namespace f4m_141a4e720

// @f4 0x141a4e780
namespace f4m_141a4e780 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Deallocator
{
    void (*deallocate)(void* context, void* node, uint32_t size, uint32_t flags);
    void* context;
};

struct LuaState
{
    uint8_t unknown000[0x10];
    Deallocator* deallocator;
};

struct NodeB
{
    void* nodes[14];
};

void FUN_141a4e780(NodeB* object, LuaState* state)
{
    void** slot = object->nodes;
    uint64_t count = 14;
    do
    {
        void* node = *slot;
        if (node != NULL)
        {
            Deallocator* deallocator = state->deallocator;
            deallocator->deallocate(deallocator->context, node, 0x70, 0);
            *slot = NULL;
        }
        ++slot;
    } while (--count != 0);
}
}   // namespace f4m_141a4e780

// @f4 0x141a4e7e0
namespace f4m_141a4e7e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1990];
    void* m1990; // +0x1990
};

void FUN_141a4a1f0(void*);
void FUN_141a4d880(void*);

void FUN_141a4e7e0(Object* apArg1)
{
    FUN_141a4a1f0(apArg1->m1990);
    FUN_141a4d880(apArg1);
}
}   // namespace f4m_141a4e7e0

// @f4 0x141a4e840
namespace f4m_141a4e840 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a4e840(int64_t argument1,uint64_t argument2,Callback4V UNRECOVERED_JUMPTABLE)
{
                     (*UNRECOVERED_JUMPTABLE)((uint64_t)(argument2), (uint64_t)("[%10llu] %s\n"), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  return;
}
}   // namespace f4m_141a4e840

// @f4 0x141a4e860
namespace f4m_141a4e860 {
// src: PC_PDB_2019 0x141a4e860
// virtual void hkbInternal::hks::GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
// (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): logs the profiler's total and name, then every
// non-zero entry of the operand type frequency table (object type x key type) with its metatable count.

namespace hkbInternal
{
    typedef unsigned __int64 hkUint64;

    // src: PC_PDB_2019 (hkbInternal::lua_State, opaque here)
    struct lua_State;

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_typename)
    const char* hksi_lua_typename(lua_State* s, int t);

    namespace hks
    {
        // src: PC_PDB_2019 (hkbInternal::hks::IProfiler, reduced)
        class IProfiler
        {
        public:
            virtual ~IProfiler();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...)) = 0;
            // reasoned name: the count printed in front of the profiler's name
            virtual hkUint64 getCount() const;

            const char* m_name;     // 08
        };

        // src: PC_PDB_2019 (hkbInternal::hks::GettableProfiler)
        class GettableProfiler : public IProfiler
        {
        public:
            enum { NUM_TYPES = 14 };    // lua types from LUA_TNONE (-1)

            // src: PC_PDB_2019 (GettableProfiler::NodeA, reduced: counts per key type)
            struct NodeA
            {
                hkUint64 m_freq[NUM_TYPES];
            };

            // src: PC_PDB_2019 (GettableProfiler::NodeB: per object type, the key type table and the metatable count)
            struct NodeB
            {
                NodeA* m_children[NUM_TYPES];   // 00
                hkUint64 m_mtCount[NUM_TYPES];  // 70
            };

            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...));

            NodeB m_operandTypeFreq;    // 10
        };

        void GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
        {
            log(s, "[%10llu] %s\n", getCount(), m_name);
            for (unsigned int i = 0; (int)i < NUM_TYPES; ++i)
            {
                if (m_operandTypeFreq.m_children[i])
                {
                    for (int j = 0; j < NUM_TYPES; ++j)
                    {
                        hkUint64 freq = m_operandTypeFreq.m_children[i]->m_freq[j];
                        if (freq)
                        {
                            log(s, "\t\t%s(#mt = %llu)[%s] (%llu)\n", hksi_lua_typename(s, (int)i - 1),
                                m_operandTypeFreq.m_mtCount[i], hksi_lua_typename(s, j - 1), freq);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141a4e860

// @f4 0x141a4e940
namespace f4m_141a4e940 {
struct Inner_141a4e940 {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Sub_141a4e940 {
    uint8_t unk00[0x0c];
    uint32_t unk0c;
    uint8_t unk10[8];
    Inner_141a4e940* inner;
};

struct Context_141a4e940 {
    uint8_t unk00[0x18];
    Sub_141a4e940* sub;
    uint8_t unk20[8];
    void* cachedResult;
};

struct Target_141a4e940 {
    uint8_t unk00[0x60];
    uint32_t flag;
};

struct Holder_141a4e940 {
    uint8_t unk00[0x58];
    Target_141a4e940 target;
};

struct Arg2_141a4e940 {
    uint8_t unk00[0x10];
    Holder_141a4e940* holder;
};

struct Local_141a4e940 {
    uint32_t unk00;
    void* result;
};

extern uint8_t DAT_142df6b50;

void FUN_141a0f9f0(Arg2_141a4e940* arg2, void* data, uint32_t arg5, void* inner);
void* FUN_141a1b560(Arg2_141a4e940* arg2, uint32_t arg3, uint32_t arg4);
void FUN_141a0a4a0(Target_141a4e940* target, Context_141a4e940* context, Local_141a4e940* local);

void* FUN_141a4e940(Context_141a4e940* context, Arg2_141a4e940* arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
    void* result = context->cachedResult;
    if (result == 0) {
        Sub_141a4e940* sub = context->sub;
        if (sub->unk0c == 0)
            FUN_141a0f9f0(arg2, &DAT_142df6b50, arg5, &sub->inner->unk14);

        result = FUN_141a1b560(arg2, arg3, arg4);

        Local_141a4e940 local;
        local.unk00 = 5;
        context->cachedResult = result;
        Holder_141a4e940* holder = arg2->holder;
        local.result = result;

        Target_141a4e940* target = &holder->target;
        if (target->flag == 1)
            FUN_141a0a4a0(target, context, &local);
    }
    return result;
}
}   // namespace f4m_141a4e940

// @f4 0x141a4e9f0
namespace f4m_141a4e9f0 {
extern unsigned char DAT_142df6bf0[];
extern unsigned char DAT_14383b5e0[];
void FUN_141a0a4a0(__int64, __int64, __int64);
void FUN_141a0f9f0(__int64, __int64, __int64, __int64);
__int64 FUN_141a1b560(__int64, int, int);

__int64 FUN_141a4e9f0(__int64 obj, __int64 obj2, int value, int value2, __int64 obj3)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    __int64 result = *(__int64*)((char*)obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)((char*)obj + 0x18);
        if (*(int*)((char*)ptr + 0xc) == (int)(unsigned int)result) {
            FUN_141a0f9f0(obj2, (__int64)DAT_142df6bf0, *(__int64*)((char*)(__int64)DAT_14383b5e0 + (__int64)((unsigned int)*(int*)obj3 & 15) * 8), *(__int64*)((char*)ptr + 0x18) + 20);
        }
        result = FUN_141a1b560(obj2, (unsigned int)value, (unsigned int)value2);
        locals.first = 5;
        *(__int64*)((char*)obj + 0x28) = result;
        ptr2 = *(__int64*)((char*)obj2 + 0x10);
        locals.third = result;
        ptr3 = ptr2 + 88;
        value3 = result;
        if (*(int*)((char*)ptr3 + 0x60) == 1) {
            FUN_141a0a4a0(ptr3, obj, (__int64)&locals);
            result = value3;
        }
    }
    return result;
}
}   // namespace f4m_141a4e9f0

// @f4 0x141a4eab0
namespace f4m_141a4eab0 {
extern const char DAT_142df6c50[];

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad4;
    void* v;
};

struct lua_State;

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

class GenericChunkHeader {
public:
    uint8_t pad00[0x10];
};

struct ChunkHeader : public GenericChunkHeader {
};

struct GarbageCollector {
    uint8_t pad00[0x60];
    uint32_t m_gcState;
    void writeBarrier(const GenericChunkHeader* obj, const HksObject* val);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable : public ChunkHeader {
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    uint8_t pad10[72 - 16];
};

struct InternString {
    uint8_t pad00[0x14];
    char m_data[1];
};

struct StructDef {
    uint8_t pad00[0x0c];
    uint32_t m_flags;
    uint8_t pad10[0x18 - 0x10];
    InternString* m_name;
};

class StructInst : public ChunkHeader {
public:
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);

    uint8_t pad10[8];
    StructDef* m_def;
    uint8_t pad20[8];
    HashTable* m_backTable;
};

}

struct lua_State : public hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a4eab0
HashTable* StructInst::ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key) {
    HashTable* result = m_backTable;
    unsigned int tableHashSize = hashSize;
    unsigned int tableArraySize = arraySize;
    lua_State* state = s;
    StructInst* self = this;

    if (result == nullptr) {
        if (m_def->m_flags == 0) {
            hksi_luaL_error(state, DAT_142df6c50, (double)key, m_def->m_name->m_data);
        }
        HashTable* t = HashTable::Create(state, tableArraySize, tableHashSize);
        HksObject tk;
        tk.t = 5;
        self->m_backTable = t;
        tk.v = t;
        result = t;
        GarbageCollector* collector = &state->m_global->m_collector;
        if (collector->m_gcState == 1) {
            collector->writeBarrier(self, &tk);
        }
    }
    return result;
}

}
}
}   // namespace f4m_141a4eab0

// @f4 0x141a4eb60
namespace f4m_141a4eb60 {
extern unsigned char DAT_142df6bb0[];
void FUN_141a0a4a0(__int64, __int64, __int64);
void FUN_141a0f9f0(__int64, __int64, __int64, __int64);
__int64 FUN_141a1b560(__int64, int, int);

__int64 FUN_141a4eb60(__int64 obj, __int64 obj2, int value, int value2, __int64 value3)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 result = *(__int64*)((char*)obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)((char*)obj + 0x18);
        if (*(int*)((char*)ptr + 0xc) == (int)(unsigned int)result) {
            FUN_141a0f9f0(obj2, (__int64)DAT_142df6bb0, value3 + 20, *(__int64*)((char*)ptr + 0x18) + 20);
        }
        result = FUN_141a1b560(obj2, (unsigned int)value, (unsigned int)value2);
        locals.first = 5;
        *(__int64*)((char*)obj + 0x28) = result;
        ptr2 = *(__int64*)((char*)obj2 + 0x10);
        locals.third = result;
        ptr3 = ptr2 + 88;
        value4 = result;
        if (*(int*)((char*)ptr3 + 0x60) == 1) {
            FUN_141a0a4a0(ptr3, obj, (__int64)&locals);
            result = value4;
        }
    }
    return result;
}
}   // namespace f4m_141a4eb60

// @f4 0x141a4ec90
namespace f4m_141a4ec90 {
namespace hkbInternal {
namespace hks {

class InternString {
public:
    unsigned __int64 m_flags;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct HksGlobal {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    int m_gcState;
};

class StringPinner;

}

struct lua_State {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

private:
    InternString* findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash);
};

// src: PC_PDB_2019 0x141a4ec90
InternString* StringTable::findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash)
{
    unsigned int idx = hash;
    for (InternString* item = m_data[idx & m_mask]; item; item = m_data[++idx & m_mask]) {
        if (item->m_hash != hash || (item->m_lengthbits & 0x3fffffffffffffffULL) != length)
            continue;
        if (length != 0) {
            bool equal = true;
            unsigned __int64 i = 0;
            do {
                // Q14: loop-invariant m_hash check prevents IV strength reduction on the byte loop
                // and is folded away afterwards against the outer check.
                if (item->m_hash != hash || data[i] != item->m_data[i]) {
                    equal = false;
                    break;
                }
                ++i;
            } while (i < length);
            if (!equal)
                continue;
        }
        // Q14: taking the field address coalesces the GC state load into ecx instead of edx.
        int* gcState = &s->m_global->m_gcState;
        if (*gcState == 2 || *gcState == 3 || *gcState == 4) {
            if (!(item->m_lengthbits & 0x8000000000000000ULL))
                item->m_flags |= 1;
        }
        return item;
    }
    return 0;
}

}
}
}   // namespace f4m_141a4ec90

// @f4 0x141a4ed60
namespace f4m_141a4ed60 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct InternString { char unk00[0x38]; };
extern InternString DAT_14383b860[];
enum Metamethod { MM0 };
struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};
struct StructProto
{
    unsigned long long m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
    const StructSlot* FUN_141a4ed60(lua_State* s, Metamethod m) const;
};
// src: PC_PDB_2019 0x141a4ed60
const StructSlot* StructProto::FUN_141a4ed60(lua_State* s, Metamethod m) const
{
    const InternString* name = &DAT_14383b860[m];
    for (unsigned long long i = 0; i < m_slotsSize; ++i)
    {
        if (m_slots[i].m_name == name)
            return &m_slots[i];
    }
    return 0;
}
}}
}   // namespace f4m_141a4ed60

// @f4 0x141a4edb0
namespace f4m_141a4edb0 {
uint64_t * FUN_141a4edb0(uint64_t *argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = 0;
  if (*argument1 != 0) {
    value2 = argument1 + 4;
    do {
      if (*value2 == argument2) {
        return argument1 + value1 * 3 + 4;
      }
      value1 = value1 + 1;
      value2 = value2 + 3;
    } while (value1 < *argument1);
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_141a4edb0

// @f4 0x141a4edf0
namespace f4m_141a4edf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x30];
    unsigned char m48; // +0x48
};


void* FUN_141a4edf0(Object* apArg1)
{
    apArg1->m10 = &apArg1->m48;
    return &apArg1->m48;
}
}   // namespace f4m_141a4edf0

// @f4 0x141a4ee00
namespace f4m_141a4ee00 {
struct FUN_141a4ee00_Object
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint8_t unknown00c[0x34];
    uint64_t unknown040;
};

void FUN_141a4ee00(FUN_141a4ee00_Object* object)
{
    uint64_t offset = object->unknown008;
    offset += 0x12;
    object->unknown040 = (uint64_t)object + offset * 4;
}
}   // namespace f4m_141a4ee00

// @f4 0x141a4ee10
namespace f4m_141a4ee10 {
void FUN_141a4ee10(int64_t argument1)
{
  *(uint64_t *)(argument1 + 0x20) =
       argument1 + ((uint64_t)*(uint32_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x38) * 4 +
                 0x12) * 4;
  return;
}
}   // namespace f4m_141a4ee10

// @f4 0x141a4ee30
namespace f4m_141a4ee30 {
struct CallbackObject_141a4ee30
{
    void* unk00;
    void* unk08;
};

void FUN_141a4ee30(CallbackObject_141a4ee30* object, void* arg2, void* arg3)
{
    void (*fn)(void*, void*, void*, int) = (void (*)(void*, void*, void*, int))object->unk00;
    fn(object->unk08, arg2, arg3, 0);
}
}   // namespace f4m_141a4ee30

// @f4 0x141a4ee40
namespace f4m_141a4ee40 {
struct CallbackHolder_141a4ee40
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct CallbackTarget_141a4ee40
{
    void (*fn)(void* context, void* arg1, void* arg2, void* arg3);
    void* context;
};

void FUN_141a4ee40(CallbackHolder_141a4ee40* holder, void* arg1, void* arg2)
{
    CallbackTarget_141a4ee40* target = (CallbackTarget_141a4ee40*)holder->unk10;
    target->fn(target->context, arg1, arg2, 0);
}
}   // namespace f4m_141a4ee40

// @f4 0x141a4ee50
namespace f4m_141a4ee50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a064d0(void*);

void FUN_141a4ee50(Object* apArg1)
{
    FUN_141a064d0(apArg1->m10);
}
}   // namespace f4m_141a4ee50

// @f4 0x141a4ee60
namespace f4m_141a4ee60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a064d0(void*);

void FUN_141a4ee60(Object* apArg1)
{
    FUN_141a064d0(apArg1->m10);
}
}   // namespace f4m_141a4ee60

// @f4 0x141a4ee70
namespace f4m_141a4ee70 {
float FUN_141a4ee70(float _X, int * _Y)
{
    double result = frexp((double)_X, _Y);
    return (float)result;
}
}   // namespace f4m_141a4ee70

// @f4 0x141a4ee90
namespace f4m_141a4ee90 {
// src: PC_PDB_2019 0x141a4ee90

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00
    HksObject* m_base;   // +0x08
};

struct ActivationRecord {
    HksObject* m_result;  // +0x00
    int32_t    m_flags;   // +0x08
    int32_t    m_pad;     // +0x0c
    int16_t    m_type;    // +0x10
    int16_t    m_numArgs; // +0x12
    int32_t    m_numRet;  // +0x14
};                        // size 0x18

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    ActivationRecord* m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28

    HksObject* functionReturn(lua_State* s, int numReturnValues,
                              HksObject* results, bool restoreTop);
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct HksGlobal;

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48
};

} // namespace hkbInternal

hkbInternal::HksObject* hkbInternal::hks::CallStack::functionReturn(
        hkbInternal::lua_State* s, int numReturnValues,
        hkbInternal::HksObject* results, bool restoreTop) {

    hks::ActivationRecord* cur = this->m_current;

    uint32_t avail = (uint32_t)(s->m_apistack.m_top - results);
    uint32_t count = (uint32_t)numReturnValues;
    if (avail < count)
        count = avail;

    uint32_t numRet = (uint32_t)cur->m_numRet;
    uint32_t total = numRet;
    if (count < numRet)
        total = count;

    HksObject* dest = s->m_apistack.m_base - (cur->m_numArgs + 1);

    for (uint32_t i = 0; i < total; ++i)
        dest[i] = results[i];

    HksObject* resultPtr = cur->m_result;
    void* p = 0;
    if (restoreTop)
        p = *(void**)((char*)resultPtr - 8);

    HksObject* clearEnd;
    if ((int)numRet != -1) {
        if (restoreTop) {
            uint16_t off = *(uint16_t*)((char*)p + 0x31);
            clearEnd = resultPtr + ((long long)off + cur->m_numArgs);
        } else {
            clearEnd = dest + numRet;
        }
        HksObject* clearStart = dest + total;
        while (clearStart < clearEnd) {
            clearStart->t = 0;
            ++clearStart;
        }
    } else {
        clearEnd = dest + total;
    }

    s->m_apistack.m_top = clearEnd;
    s->m_apistack.m_base = resultPtr;
    this->m_current = cur - 1;

    return resultPtr;
}
}   // namespace f4m_141a4ee90

// @f4 0x141a4efa0
namespace f4m_141a4efa0 {
// 0x141a4efa0

struct Slot16 {
    uint64_t lo;
    uint64_t hi;
};

struct CallInfo {
    Slot16* base;
    void* savedPc;
    uint16_t pad10;
    int16_t extra;
    uint32_t nresults;
};

struct State {
    char pad00[0x10];
    CallInfo* ci;
};

struct Stack {
    char pad00[0x48];
    Slot16* top;
    Slot16* base;
};

#pragma pack(push, 1)
struct Closure {
    char pad00[0x31];
    uint16_t maxStack;
};
#pragma pack(pop)

extern "C" Slot16* FUN_141a4efa0(State* state, Stack* stack, uint32_t maxCount, Slot16* src, bool hasClosure, Closure** outClosure, void** outPc) {
    CallInfo* ci = state->ci;
    uint32_t nresults = ci->nresults;
    uint32_t avail = static_cast<uint32_t>(stack->top - src);
    uint32_t count = avail < maxCount ? avail : maxCount;
    uint32_t toCopy = count < nresults ? count : nresults;

    Slot16* dst = stack->base - (ci->extra + 1);
    for (uint32_t i = 0; i < toCopy; ++i) {
        dst[i] = src[i];
    }

    Slot16* oldBase = ci->base;
    Closure* cl = nullptr;
    if (hasClosure) {
        cl = *reinterpret_cast<Closure**>(reinterpret_cast<char*>(oldBase) - 8);
    }

    Slot16* newTop;
    if (nresults != 0xffffffffu) {
        if (hasClosure) {
            newTop = oldBase + (static_cast<uint64_t>(cl->maxStack) + static_cast<int64_t>(ci->extra));
        } else {
            newTop = dst + nresults;
        }
        for (Slot16* p = dst + toCopy; p < newTop; ++p) {
            *reinterpret_cast<uint32_t*>(p) = 0;
        }
    } else {
        newTop = dst + toCopy;
    }

    *outClosure = cl;
    *outPc = ci->savedPc;
    stack->base = oldBase;
    stack->top = newTop;
    state->ci = ci - 1;
    return oldBase;
}
}   // namespace f4m_141a4efa0
