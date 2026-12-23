// src/f4staging/f4blk_141a00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <setjmp.h>
#include <string.h>
#include <stdlib.h>

// @f4 0x141a0a040
namespace f4m_141a0a040 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct UserData
        {
            void* field0;
            UserData* field8;
        };

        enum AllocTypes : unsigned int
        {
            ALLOC_USERDATA = 0x1b
        };

        struct HksGlobal
        {
            int field0;
            float field4;
            float field8;
        };

        class GarbageCollector
        {
        public:
            void finalizeALLUserdataWorker(lua_State* callingState);

        private:
            uint8_t pad0[0xb8];
            int m_finalizing;
            uint8_t padBC[0x8c];
            void* m_memory;
            uint8_t pad148[8];
            UserData* m_activeUD;
        };
    }

    struct lua_State
    {
        uint8_t pad0[0x48];
        hks::HksGlobal* m_global;
    };
}

extern "C" int FUN_141a081b0(hkbInternal::hks::GarbageCollector* collector, hkbInternal::lua_State* state, hkbInternal::hks::UserData* userData);
extern "C" void FUN_141a064d0(void* memory, void* ptr, uint64_t size, unsigned int type);

// src: PC_PDB_2019 0x141a0a040
void hkbInternal::hks::GarbageCollector::finalizeALLUserdataWorker(hkbInternal::lua_State* callingState)
{
    UserData* current = *(UserData**)((uint8_t*)this + 0x148);
    hkbInternal::lua_State* state = callingState;
    GarbageCollector* collector = this;
    m_finalizing = 1;
    while (current != 0)
    {
        UserData* next = current->field8;
        *(UserData**)((uint8_t*)this + 0x148) = current;
        FUN_141a081b0(collector, state, current);
        void* memory = *(void**)((uint8_t*)this + 0x48);
        void* manager = *(void**)((uint8_t*)memory + 0x10);
        uint64_t size = (uint64_t)current->field0 >> 10;
        FUN_141a064d0(manager, current, size, 0x1b);
        current = next;
    }
    m_finalizing = 0;
    HksGlobal* global = state->m_global;
    global->field8 = 1.0f;
    global->field0 = 3;
    state->m_global = (HksGlobal*)((uint8_t*)global + 0x10);
}
}   // namespace f4m_141a0a040

// @f4 0x141a0a0f0
namespace f4m_141a0a0f0 {
struct Stream_141a06180;

void* FUN_141a06180(Stream_141a06180* allocator, uint64_t size, uint32_t type);
int FUN_141a1b330(void* state, uint64_t size);

struct Allocator_141a0a0f0
{
    uint8_t unk00[0x48];
    void* unk48;
    uint8_t unk50[0x8];
    Stream_141a06180* unk58;
    uint8_t unk60[0x8];
    void* buffer;
    uint32_t unk70;
    uint32_t unk74;
};

// src: PC_PDB_2019 0x141a0a0f0
void FUN_141a0a0f0(Allocator_141a0a0f0* self)
{
    void* buffer;
    for (;;)
    {
        buffer = FUN_141a06180(self->unk58, 0x400, 0x17);
        self->buffer = buffer;
        if (buffer != 0)
            break;
        FUN_141a1b330(self->unk48, 0x400);
    }
    memset(self->buffer, 0, 0x400);
    self->unk70 = 0;
    self->unk74 = 0x20;
}
}   // namespace f4m_141a0a0f0

// @f4 0x141a0a180
namespace f4m_141a0a180 {
// src: PC_PDB_2019 0x141a0a180 (declaration types; members are read and written at byte offsets)

int32_t FUN_141a1b330(uint8_t*, uint64_t);
uint8_t* FUN_141a06180(uint8_t*, uint64_t, int32_t);
void FUN_142936d38(uint64_t, uint32_t, uint64_t);

void FUN_141a0a180(uint8_t* self, int32_t a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint8_t* r3;
    t0 = *(uint64_t*)(self + 0x58);
    r1 = FUN_141a06180((uint8_t*)t0, ((uint64_t)(int64_t)a1 << (uint8_t)0x4), 0x18);
    *(uint64_t*)(self + 0xa8) = (uint64_t)r1;
    if (((uint64_t)r1 == (uint64_t)0)) {
        do {
            FUN_141a1b330((uint8_t*)*(uint64_t*)(self + 0x48), ((uint64_t)(int64_t)a1 << (uint8_t)0x4));
            t2 = *(uint64_t*)(self + 0x58);
            r3 = FUN_141a06180((uint8_t*)t2, ((uint64_t)(int64_t)a1 << (uint8_t)0x4), 0x18);
            *(uint64_t*)(self + 0xa8) = (uint64_t)r3;
        } while (((uint64_t)r3 == (uint64_t)0));
        v0 = r3;
    } else {
        v0 = r1;
    }
    FUN_142936d38(*(uint64_t*)(self + 0xa8), 0, ((uint64_t)(int64_t)a1 << (uint8_t)0x4));
    *(uint32_t*)(self + 0xb4) = (uint32_t)a1;
    *(uint32_t*)(self + 0xb0) = 0;
}
}   // namespace f4m_141a0a180

// @f4 0x141a0a230
namespace f4m_141a0a230 {
// src: PC_PDB_2019 0x141a0a230

extern "C" void FUN_141a064d0(void* memory, void* data, unsigned __int64 size, int allocType);
extern "C" void FUN_141a09d50(void* collector, void* state);

namespace hkbInternal {

struct GlobalState;
struct _SETJMP_FLOAT128;

// One tracked user data block: its allocated size and the next block of the list.
struct UserData
{
    unsigned __int64 m_size;  // 0x00
    UserData*        m_next;  // 0x08
};

struct lua_State
{
    lua_State*   m_nextState;    // 0x00
    lua_State*   m_prevState;    // 0x08
    GlobalState* m_globalState;  // 0x10
};

// The shared state of a script context; the list of live user data blocks
// starts with a sentinel object at its end.
struct GlobalState
{
    unsigned char m_shared[0x1F0];  // 0x000
    UserData      m_udHead;         // 0x1F0
};

struct HksObject
{
    void* m_object;  // 0x00
    int   m_type;    // 0x08
    int   m_meta;    // 0x0C
};

namespace hks {

// Allocation categories of the collector's work lists.
enum AllocTypes
{
    ALLOC_RESUME_STACK = 23,
    ALLOC_WEAK_STACK   = 24,
    ALLOC_GREY_STACK   = 25,
    ALLOC_REMARK_STACK = 26
};

struct HksGcWeights
{
    unsigned int m_weight[12];  // 0x00
};

struct ResumeEntry
{
    lua_State* m_state;        // 0x00
    HksObject  m_value;        // 0x08
    int        m_stepCount;    // 0x18
    int        m_resumeCount;  // 0x1C
};

struct WeakEntry
{
    UserData* m_userData;  // 0x00
    int       m_kind;      // 0x08
    int       m_flags;     // 0x0C
};

struct GreyEntry
{
    UserData* m_userData;  // 0x00
    int       m_state;     // 0x08
    int       m_flags;     // 0x0C
};

struct ResumeStack
{
    ResumeEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct WeakStack
{
    WeakEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct GreyStack
{
    GreyEntry*        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

struct RemarkStack
{
    UserData**        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

class GarbageCollector
{
public:
    void shutdown();

private:
    int          m_target;                        // 0x000
    int          m_stepsLeft;                     // 0x004
    int          m_stepLimit;                     // 0x008
    HksGcWeights m_costs;                         // 0x00C
    int          m_unit;                          // 0x03C
    _SETJMP_FLOAT128* m_jumpPoint;                // 0x040
    lua_State*   m_mainState;                     // 0x048
    lua_State*   m_finalizerState;                // 0x050
    void*        m_memory;                        // 0x058
    int          m_phase;                         // 0x060
    ResumeStack  m_resumeStack;                   // 0x068
    GreyStack    m_greyStack;                     // 0x078
    RemarkStack  m_remarkStack;                   // 0x090
    WeakStack    m_weakStack;                     // 0x0A8
    int          m_finalizing;                    // 0x0B8
    HksObject    m_safeTableValue;                // 0x0C0
    lua_State*   m_startOfStateStackList;         // 0x0D0
    lua_State*   m_endOfStateStackList;           // 0x0D8
    lua_State*   m_currentState;                  // 0x0E0
    HksObject    m_safeValue;                     // 0x0E8
    void*        m_compiler;                      // 0x0F8
    void*        m_bytecodeReader;                // 0x100
    void*        m_bytecodeWriter;                // 0x108
    int          m_pauseMultiplier;               // 0x110
    int          m_stepMultiplier;                // 0x114
    bool         m_stopped;                       // 0x118
    void*        m_gcPolicy;                      // 0x120
    unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
    int          m_stepTriggerCountdown;          // 0x130
    unsigned int m_stringTableIndex;              // 0x134
    unsigned int m_stringTableSize;               // 0x138
    UserData*    m_lastBlackUD;                   // 0x140
    UserData*    m_activeUD;                      // 0x148
};

void GarbageCollector::shutdown()
{
    m_jumpPoint = (_SETJMP_FLOAT128*)-1;
    m_stepsLeft = 1;
    m_target = (int)0x80000000u;

    m_lastBlackUD = &m_mainState->m_globalState->m_udHead;
    m_activeUD = m_mainState->m_globalState->m_udHead.m_next;

    FUN_141a09d50(this, m_mainState);

    m_mainState->m_globalState->m_udHead.m_next = 0;
    m_finalizerState = 0;

    if (m_greyStack.m_data)
        FUN_141a064d0(m_mainState->m_globalState, m_greyStack.m_data,
                      m_greyStack.m_capacity * sizeof(GreyEntry), ALLOC_GREY_STACK);

    if (m_remarkStack.m_data)
        FUN_141a064d0(m_mainState->m_globalState, m_remarkStack.m_data,
                      m_remarkStack.m_size * sizeof(UserData*), ALLOC_REMARK_STACK);

    if (m_resumeStack.m_data)
        FUN_141a064d0(m_mainState->m_globalState, m_resumeStack.m_data,
                      m_resumeStack.m_capacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);

    if (m_weakStack.m_data)
        FUN_141a064d0(m_mainState->m_globalState, m_weakStack.m_data,
                      m_weakStack.m_capacity * sizeof(WeakEntry), ALLOC_WEAK_STACK);
}

}}
}   // namespace f4m_141a0a230

// @f4 0x141a0a340
namespace f4m_141a0a340 {
void FUN_141a0a340(int64_t argument1,uint64_t *argument2)
{
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *(uint64_t *)(argument1 + 0xc0) = *argument2;
    *(uint64_t *)(argument1 + 200) = argument2[1];
  }
  return;
}
}   // namespace f4m_141a0a340

// @f4 0x141a0a370
namespace f4m_141a0a370 {
int64_t FUN_141a0a370(int64_t argument1)
{
  return (*(int64_t *)(argument1 + 0x98) +
         ((uint64_t)*(uint32_t *)(argument1 + 0xb4) + (uint64_t)*(uint32_t *)(argument1 + 0x74) * 2 +
         *(int64_t *)(argument1 + 0x88)) * 2) * 8;
}
}   // namespace f4m_141a0a370

// @f4 0x141a0a3a0
namespace f4m_141a0a3a0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    void profileDumpAllocations() const;
};

}
}

// Allocation profiling is not compiled in.
// src: PC_PDB_2019 0x141a0a3a0
void hkbInternal::hks::GarbageCollector::profileDumpAllocations() const
{
}
}   // namespace f4m_141a0a3a0

// @f4 0x141a0a3b0
namespace f4m_141a0a3b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
namespace hks
{
struct GarbageCollector
{
    uint8_t unknown000[0x40];
    void* jumpPoint;
    uint8_t unknown048[0x78];
    uint32_t safeTableValue;
};
}
}

void FUN_141a0a3b0(hkbInternal::hks::GarbageCollector* object)
{
    if (object->jumpPoint == 0)
        object->safeTableValue = 0;
}
}   // namespace f4m_141a0a3b0

// @f4 0x141a0a3d0
namespace f4m_141a0a3d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct HashTable;

class GarbageCollector
{
public:
    uint8_t unknown000[0xe8];
    uint32_t unknown0e8;
    uint8_t unknown0ec[0x4];
    const HashTable* unknown0f0;
};

class HksObject
{
public:
    uint32_t type;
    uint8_t unknown004[0x4];
    void* value;
};

}
}

void FUN_141a0a3d0(hkbInternal::hks::GarbageCollector* object, const hkbInternal::hks::HashTable* value)
{
    object->unknown0f0 = value;
    object->unknown0e8 = 5;
}
}   // namespace f4m_141a0a3d0

// @f4 0x141a0a3f0
namespace f4m_141a0a3f0 {
struct Object_141a0a3f0
{
    uint8_t unk000[0xe8];   
    uint32_t unk0e8;        
};

void FUN_141a0a3f0(Object_141a0a3f0* object)
{
    object->unk0e8 = 0;
}
}   // namespace f4m_141a0a3f0

// @f4 0x141a0a410
namespace f4m_141a0a410 {
struct Object_141a0a570;

struct Stream_141a0a410 {
    uint8_t unk00[4];
    uint32_t unk04;              
    uint8_t unk08[0x34];
    uint32_t unk3c;              
    uint8_t unk40[8];
    void* unk48;                 
    uint8_t unk50[8];
    struct Object_141a0a410* unk58;  
    uint8_t unk60[0xb4];
    uint32_t unk114;             
    uint8_t unk118;              
    uint8_t unk119[7];
    int (__fastcall* unk120)(void*);  
    uint64_t unk128;             
    int32_t unk130;              
};

struct Object_141a0a410 {
    uint8_t unk00[0x18];
    uint64_t unk18;
};
int FUN_141a09780(Object_141a0a570*,void*,int,int);

void FUN_141a0a410(Stream_141a0a410* stream, void* data, uint32_t amount)
{
    stream->unk130 -= amount;
    Object_141a0a410* buffer = stream->unk58;
    if (buffer->unk18 > stream->unk128)
    {
        if (stream->unk130 <= 0)
        {
            if (stream->unk118 == 0)
            {
                int (__fastcall* callback)(void*) = stream->unk120;
                stream->unk130 = 0x13d;
                if (callback == 0 || callback(stream->unk48) == 0)
                {
                    stream->unk04 = stream->unk114 * stream->unk3c * 0x13d;
                    FUN_141a09780((Object_141a0a570*)stream, data, 0, 0);
                }
            }
        }
    }
}
}   // namespace f4m_141a0a410

// @f4 0x141a0a4a0
namespace f4m_141a0a4a0 {
namespace hkbInternal {

struct ChunkBits
{
    union
    {
        uint64_t m_flags;   // 0x00
        uint8_t m_flagsLow;
    };
    uint64_t m_extra;       // 0x08
};

struct HksObject
{
    uint32_t t;             // 0x00
    ChunkBits* p;           // 0x08
};

namespace hks {

struct GenericChunkHeader
{
    uint64_t m_flags;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
private:
    void pushGreyStack(const HksObject* obj);
};

// src: PC_PDB_2019 0x141a0a4a0
void GarbageCollector::writeBarrier(const GenericChunkHeader* to, const HksObject* from)
{
    uint32_t type = from->t & 0xf;
    if ((type >= 4 && type <= 10) || type == 12)
    {
        if (to->m_flags & 1)
        {
            if (type == 4 && (from->p->m_extra & 0x8000000000000000ULL))
                return;
            ChunkBits* chunk = from->p;
            if (!(chunk->m_flagsLow & 1))
            {
                chunk->m_flags |= 1;
                if (type != 4)
                    pushGreyStack(from);
            }
        }
    }
}

}}
}   // namespace f4m_141a0a4a0

// @f4 0x141a0a500
namespace f4m_141a0a500 {
void FUN_141a091b0(void* a, void* b);

void FUN_141a0a500(void* a, uint8_t* flags)
{
    if (*flags & 1)
        FUN_141a091b0(a, flags);
}
}   // namespace f4m_141a0a500

// @f4 0x141a0a520
namespace f4m_141a0a520 {
struct State_141a0a520
{
    int32_t unk00;        
    int32_t unk04;        
    int32_t unk08;        
    uint8_t unk0c[0x30];
    int32_t unk3c;        
    uint8_t unk40[0xd4];
    int32_t unk114;       
};

int32_t FUN_141a0a520(State_141a0a520* state, int32_t count)
{
    int32_t previous = state->unk114;

    if (count > 0)
    {
        int32_t stride = state->unk3c;
        state->unk114 = count;
        state->unk00 = 1;
        int32_t total = stride * count;
        state->unk08 = total;
        state->unk04 = total;
    }
    else
    {
        int32_t stride = state->unk3c;
        state->unk114 = 1;
        state->unk00 = (int32_t)0x80000000;
        state->unk08 = stride;
        state->unk04 = stride;
    }

    return previous;
}
}   // namespace f4m_141a0a520

// @f4 0x141a0a570
namespace f4m_141a0a570 {
struct Object_141a0a570
{
    int flags;                   
    uint8_t unk04[0x44];
    void* unk48;                 
    uint8_t unk50[0xd0];
    int (*callback)(void*);      
};

int FUN_141a09780(Object_141a0a570* object, void* arg, int count, int flags);

int FUN_141a0a570(Object_141a0a570* object, void* arg, int count)
{
    if (object->callback != 0)
    {
        if (object->callback(object->unk48))
            return 0;
    }

    int savedFlags = object->flags;
    object->flags = 0x80000000;
    int result = FUN_141a09780(object, arg, count, -1);
    object->flags = savedFlags;
    return result;
}
}   // namespace f4m_141a0a570

// @f4 0x141a0a5f0
namespace f4m_141a0a5f0 {
// src: PC_PDB_2019 0x141a0a5f0

namespace hkbInternal
{

struct lua_State;

namespace hks
{

enum GC_Call_Type
{
    GC_CALL_NONE = 0
};

class MemoryManager;

// One cost weight per garbage collection step.
class HksGcWeights
{
public:
    int m_weight[12];
};

// A stack of states visited by one collection phase.
template <int N>
class StateStack
{
public:
    lua_State* m_states[N];
};

// A script value: the type tag followed by the value itself.
class HksObject
{
public:
    unsigned int m_type;
    union
    {
        void* p;
        double n;
        bool b;
    } m_value;
};

class GarbageCollector
{
public:
    int stepIncremental(lua_State* callingState, GC_Call_Type callType, int size);

private:
    int increment(lua_State* callingState, GC_Call_Type callType, int size);

public:
    int m_target;                              // 0x00
    int m_stepsLeft;                           // 0x04
    int m_stepLimit;                           // 0x08
    HksGcWeights m_costs;                      // 0x0c
    int m_unit;                                // 0x3c
    void* m_jumpPoint;                         // 0x40
    lua_State* m_mainState;                    // 0x48
    lua_State* m_finalizerState;               // 0x50
    MemoryManager* m_memory;                   // 0x58
    int m_phase;                               // 0x60
    StateStack<2> m_resumeStack;               // 0x68
    StateStack<3> m_greyStack;                 // 0x78
    StateStack<3> m_remarkStack;               // 0x90
    StateStack<2> m_weakStack;                 // 0xa8
    int m_finalizing;                          // 0xb8
    HksObject m_safeTableValue;                // 0xc0
    lua_State* m_startOfStateStackList;        // 0xd0
    lua_State* m_endOfStateStackList;          // 0xd8
    lua_State* m_currentState;                 // 0xe0
    HksObject m_safeValue;                     // 0xe8
    void* m_compiler;                          // 0xf8
    void* m_bytecodeReader;                    // 0x100
    void* m_bytecodeWriter;                    // 0x108
    int m_pauseMultiplier;                     // 0x110
    int m_stepMultiplier;                      // 0x114
    bool m_stopped;                            // 0x118
    int (*m_gcPolicy)(lua_State*);             // 0x120
};

int GarbageCollector::stepIncremental(lua_State* callingState, GC_Call_Type callType, int size)
{
    if (m_gcPolicy && m_gcPolicy(m_mainState))
        return 0;

    if (size)
        m_stepLimit = m_unit * size;

    int previousTarget = m_target;
    m_stepsLeft = m_stepLimit;
    m_target = 1;

    int result = increment(callingState, callType, size);
    m_target = previousTarget;
    return result;
}

} // namespace hks

} // namespace hkbInternal
}   // namespace f4m_141a0a5f0

// @f4 0x141a0a680
namespace f4m_141a0a680 {
// Resets the garbage collector and sets up its weights, thresholds and work stacks for a new state.

namespace hkbInternal
{
    namespace hks
    {
        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
        };
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
    };

    namespace hks
    {
        class HksGcWeights
        {
        public:
            void initialize();
            int calculateScale();

            int unk00;
            int unk04;
            int unk08;
            int unk0C;
            int unk10;
            int unk14;
            int unk18;
            int unk1C;
            int unk20;
            int unk24;
            int unk28;
            int unk2C;
        };

        class GarbageCollector
        {
        public:
            void initialize(lua_State* s, int pauseValue, int stepSize, int (*callback)(lua_State*), int weakStackSize);

        private:
            void initVisitStack();
            void initWeakStack(int size);

            uint32_t mode;
            int threshold;
            int debt;
            HksGcWeights weights;
            int scale;
            uint64_t unk040;
            lua_State* state;
            uint64_t unk050;
            GlobalState* global;
            int phase;
            int unk064;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            int pauseValue;
            int stepSize;
            bool enabled;
            int (*callback)(lua_State*);
            uint64_t unk128;
            int unk130;
            int unk134;
            uint64_t unk138;
            uint64_t* globalEntry;
            uint64_t unk148;
        };

        // src: PC_PDB_2019 0x141a0a680
        void GarbageCollector::initialize(lua_State* s, int pauseValue, int stepSize, int (*callback)(lua_State*), int weakStackSize)
        {
            memset(this, 0, sizeof(*this));
            weights.initialize();
            scale = weights.calculateScale();
            mode = stepSize > 0 ? 1 : 0x80000000;
            state = s;
            global = s->global;
            enabled = true;
            threshold = scale * stepSize;
            debt = scale * stepSize;
            this->callback = callback;
            phase = 6;
            this->pauseValue = pauseValue;
            this->stepSize = stepSize;
            unk130 = 0x13d;
            globalEntry = &s->global->unk1F0;
            initVisitStack();
            initWeakStack(weakStackSize);
        }
    }
}
}   // namespace f4m_141a0a680

// @f4 0x141a0a770
namespace f4m_141a0a770 {
// src: PC_PDB_2019 0x141a0a770

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its depth to the visitor; only what this check touches is declared here.
class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depth, VisitData_Header* data);

private:
    __declspec(noreturn) void yield(VisitData_Header* data);

    unsigned char m_unk000[0x100];  // 0x000
};

void GarbageCollector::checkDepth(unsigned __int64 depth, VisitData_Header* data)
{
    if (depth > 300)
        yield(data);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a0a770

// @f4 0x141a0a7a0
namespace f4m_141a0a7a0 {
namespace hkbInternal
{
	namespace hks
	{
		struct HksGcWeights
		{
			int calculateScale();

			int m_initialTimeMs;
			int m_maxTimeMs;
			int m_incrementalWorkUnits;
			int m_workUnitsPerMs;
			int m_maxWorkUnits;
			int m_stepMultiplier;
			int m_pauseMultiplier;
			int m_stringWeight;
			int m_userdataWeight;
			int m_tableWeight;
			int m_closureWeight;
			int m_otherWeight;
		};

		class GarbageCollector
		{
		public:
			void setWeights(const HksGcWeights& weights);

			uint8_t unk00[0xC];
			HksGcWeights m_weights;  // 0C
			int m_scale;             // 3C
		};

		// src: PC_PDB_2019 0x141a0a7a0
		void GarbageCollector::setWeights(const HksGcWeights& weights)
		{
			m_weights = weights;
			m_scale = m_weights.calculateScale();
		}
	}
}
}   // namespace f4m_141a0a7a0

// @f4 0x141a0a810
namespace f4m_141a0a810 {
namespace hkbInternal
{
namespace hks
{
class MemoryManager;

enum AllocTypes
{
    ALLOC_RESUME_STACK = 23  // guessed name; only the value is known
};

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* memory, size_t size, AllocTypes type);
};

struct HksGlobal
{
    MemoryManager memory;  // field name inferred: the global's memory manager is its first member
};
}

union HksValue
{
    void* ptr;  // other members not used here
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct UpValue;
struct CallSite;
struct InternString;

// Layouts not used here (sizes from the lua_State offsets).
struct CallStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
};

struct ApiStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
};

namespace hks
{
int OutOfMemoryError(lua_State* s, size_t size);

struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// A resumable visit step: 32 bytes kept after the list header (field meanings unknown).
struct ResumeEntry
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

struct ResumeVisitData : VisitData_Header
{
    ResumeEntry entry;
};

class GarbageCollector
{
public:
    struct ResumeStack
    {
        ResumeEntry* data;  // guessed names
        int size;
        int capacity;
    };

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    int uiUnknown0C;  // HksGcWeights m_costs, not used here
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    int uiUnknown38;
    int m_unit;
    jmp_buf* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    ResumeStack m_resumeStack;
    uint64_t uiUnknown78;  // m_greyStack (24 bytes), layout unknown
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;  // m_remarkStack (24 bytes), layout unknown
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;  // m_weakStack (16 bytes), layout unknown
    uint64_t uiUnknownB0;
    int m_finalizing;
    HksObject m_safeTableValue;
    lua_State* m_startOfStateStackList;
    lua_State* m_endOfStateStackList;
    lua_State* m_currentState;

private:
    void yield(VisitData_Header* endOfVisitDataList);
};

// src: PC_PDB_2019 0x141a0a810
void GarbageCollector::yield(VisitData_Header* endOfVisitDataList)
{
    // Rotate the state stack list so the current state comes first.
    lua_State* current = m_currentState;
    if (current)
    {
        if (current != m_endOfStateStackList)
        {
            lua_State* start = m_startOfStateStackList;
            m_startOfStateStackList = current->m_nextStateStack;
            current->m_nextStateStack = 0;
            m_endOfStateStackList->m_nextStateStack = start;
            m_endOfStateStackList = m_currentState;
        }
        m_currentState = 0;
    }

    if (endOfVisitDataList)
    {
        // Reverse the visit list and count it.
        int count = 0;
        VisitData_Header* first = 0;
        VisitData_Header* node = endOfVisitDataList;
        do
        {
            VisitData_Header* prev = node->m_prev;
            node->m_prev = first;
            first = node;
            node = prev;
            ++count;
        } while (node);

        const int oldSize = m_resumeStack.size;
        const int oldCapacity = m_resumeStack.capacity;
        const int newSize = oldSize + count;
        m_resumeStack.size = newSize;
        if (newSize > oldCapacity)
        {
            const int newCapacity = newSize + 8;
            const size_t bytes = newCapacity * sizeof(ResumeEntry);
            void* data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            while (!data)
            {
                OutOfMemoryError(m_mainState, bytes);
                data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            }
            memcpy(data, m_resumeStack.data, oldSize * sizeof(ResumeEntry));
            m_mainState->m_global->memory.release(m_resumeStack.data, oldCapacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);
            m_resumeStack.data = static_cast<ResumeEntry*>(data);
            m_resumeStack.capacity = newCapacity;
        }

        ResumeEntry* entry = m_resumeStack.data + oldSize;
        VisitData_Header* visit = first;
        do
        {
            *entry++ = static_cast<ResumeVisitData*>(visit)->entry;
            visit = visit->m_prev;
        } while (visit);
    }

    longjmp(*m_jumpPoint, 1);
}
}
}
}   // namespace f4m_141a0a810

// @f4 0x141a0a9d0
namespace f4m_141a0a9d0 {
extern "C" char DAT_142df8a48[];
extern "C" char DAT_142df8a54[];
extern "C" char DAT_142df8a58[];
extern "C" char DAT_142df8a60[];
extern "C" char DAT_142d18c4c[];
extern "C" size_t (*DAT_142c17bb8)(const char*, const char*);

extern "C" void FUN_141a05f20(char* dest, uint64_t count, const char* src);
extern "C" int FUN_141a05f50(char* dest, uint64_t count, const char* format, ...);

// src: PC_PDB_2019 0x141a0a9d0
void FUN_141a0a9d0(char* dest, uint64_t destSize, const char* sourcename)
{
    if (!sourcename)
    {
        FUN_141a05f50(dest, destSize, DAT_142df8a58, DAT_142df8a48, DAT_142df8a54);
        return;
    }

    if (sourcename[0] == '@')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize - 7)
        {
            FUN_141a05f20(dest, 4, DAT_142d18c4c);
            FUN_141a05f20(dest + 3, destSize - 3, sourcename + 8 + (nameLength - destSize));
        }
        else
        {
            FUN_141a05f20(dest, destSize, sourcename + 1);
        }
    }
    else if (sourcename[0] == '=')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize)
            nameLength = destSize;
        FUN_141a05f20(dest, nameLength, sourcename + 1);
    }
    else
    {
        FUN_141a05f20(dest, 10, DAT_142df8a48);
        uint64_t split = DAT_142c17bb8(sourcename, DAT_142df8a60);
        if (split > destSize - 17)
        {
            split = destSize - 14;
            FUN_141a05f20(dest + 9, split + 1, sourcename);
            FUN_141a05f20(dest + 6 + split, 4, DAT_142d18c4c);
        }
        else
        {
            uint64_t nameLength = strlen(sourcename);
            if (split < nameLength)
            {
                FUN_141a05f20(dest + 9, split + 1, sourcename);
                FUN_141a05f20(dest + 9 + split, 4, DAT_142d18c4c);
                split += 3;
            }
            else
            {
                FUN_141a05f20(dest + 9, split + 1, sourcename);
            }
        }
        FUN_141a05f20(dest + 9 + split, 3, DAT_142df8a54);
    }
}
}   // namespace f4m_141a0a9d0

// @f4 0x141a0ac20
namespace f4m_141a0ac20 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3,
            TSTRING = 4,
            TTABLE = 5
        };

        inline int typeOf(const HksObject* o) { return o->t & 0xf; }

        class HashTable
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key);
        };

        class StructInst
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key) const;
        };

        class InternString
        {
        public:
            enum
            {
                LENGTH_MASK_HI = 0x3fffffff
            };

            size_t getLength() const { return m_lengthbits & ((size_t(LENGTH_MASK_HI) << 32) | 0xffffffff); }

            InternString* m_next;
            size_t m_lengthbits;
            unsigned int m_hash;
            char m_data[1];
        };

        int stringToNumber(const char* str, size_t length, float& result);
    }

    // 0 on success: n = the object's value as a number (numbers, and strings that parse as one).
    inline int hks_tonumber(const HksObject* x, float& n)
    {
        const int type = hks::typeOf(x);
        if (type == hks::TNUMBER)
        {
            n = x->v.number;
            return 0;
        }
        if (type == hks::TSTRING)
        {
            const hks::InternString* str = static_cast<const hks::InternString*>(x->v.ptr);
            if (hks::stringToNumber(str->m_data, str->getLength(), n))
            {
                return 0;
            }
        }
        return 1;
    }

    // True for numbers and strings convertible to numbers.
    // src: PC_PDB_2019 0x141a0ac20
    int hks_obj_isnumber(lua_State* s, const HksObject* x)
    {
        float n;
        return hks_tonumber(x, n) == 0;
    }
}
}   // namespace f4m_141a0ac20

// @f4 0x141a0ac90
namespace f4m_141a0ac90 {
// src: PC_PDB_2019 0x141a0ac90
struct InternString;
struct HksGlobal { char pad[0x1a8]; char stringTable; };
struct lua_State { char pad[0x10]; HksGlobal* m_global; };
struct HksObject { int type; int pad; void* value; };
InternString* FUN_141a06740(void* table, lua_State* s, const char* str, unsigned long long l, unsigned int hash);
HksObject FUN_141a0ac90(lua_State* s, const char* str, unsigned long long l, unsigned int hashcode)
{
  HksObject tmp;
  tmp.type = 4;
  tmp.value = FUN_141a06740(&s->m_global->stringTable, s, str, l, hashcode);
  HksObject obj;
  obj = tmp;
  return obj;
}
}   // namespace f4m_141a0ac90

// @f4 0x141a0ace0
namespace f4m_141a0ace0 {
struct ValueNode_141a0ace0 {
    uint32_t flags;                    
    uint32_t unk04;                    
    float floatValue;                  
};

struct RefNode_141a0ace0 {
    uint64_t unk00;                    
    uint64_t refBits;                  
    uint32_t unk10;                    
    uint32_t unk14;                    
};

int FUN_141a2daf0(void* data, uint64_t bits, float* out);

float FUN_141a0ace0(void* unused, ValueNode_141a0ace0* node)
{
    uint32_t kind = node->flags & 0xf;

    if (kind == 3)
        return node->floatValue;

    if (kind == 4) {
        RefNode_141a0ace0* ref = *(RefNode_141a0ace0**)((char*)node + 8);
        float result;
        if (FUN_141a2daf0((char*)ref + 0x14, ref->refBits & 0x3fffffffffffffffULL, &result))
            return result;
    }

    return 0.0f;
}
}   // namespace f4m_141a0ace0

// @f4 0x141a0ad40
#pragma push_macro("hks_final")
#pragma push_macro("hks_mix")
#pragma push_macro("hks_rot")
namespace f4m_141a0ad40 {
extern const char DAT_142df6650[];

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            uint8_t pad00[8];
            uint64_t m_lengthbits;
            uint32_t m_hash;
            char m_data[1];

            uint64_t getLength() const { return m_lengthbits & 0x3fffffffffffffffULL; }
            const char* getData() const { return m_data; }
        };

        unsigned int hashString(const char* str, uint64_t length);

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
            InternString* intern(lua_State* s, const char* str, uint64_t len);
        };

        class HksGlobal
        {
        public:
            uint8_t pad000[0x1a8];
            StringTable m_stringTable;
        };
    }

    union HksValue
    {
        float number;
        hks::InternString* str;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        uint8_t pad00[0x10];
        hks::HksGlobal* m_global;
    };

    int hkss_stringPrint(char* buffer, uint64_t size, const char* format, ...);

#define hks_rot(x, k) (((x) << (k)) | ((x) >> (32 - (k))))

#define hks_mix(a, b, c) { a -= c; a ^= hks_rot(c, 4); c += b; b -= a; b ^= hks_rot(a, 6); a += c; c -= b; c ^= hks_rot(b, 8); b += a; a -= c; a ^= hks_rot(c, 16); c += b; b -= a; b ^= hks_rot(a, 19); a += c; c -= b; c ^= hks_rot(b, 4); b += a; }

#define hks_final(a, b, c) { c ^= b; c -= hks_rot(b, 14); a ^= c; a -= hks_rot(c, 11); b ^= a; b -= hks_rot(a, 25); c ^= b; c -= hks_rot(b, 16); a ^= c; a -= hks_rot(c, 4); b ^= a; b -= hks_rot(a, 14); c ^= b; c -= hks_rot(b, 24); }

    __forceinline unsigned int hks::hashString(const char* str, uint64_t length)
    {
        unsigned int a, b, c;
        a = b = c = 0x6b6f7265 + (unsigned int)length;
        uint64_t remaining = length < 31 ? length : 31;
        const unsigned int* k = (const unsigned int*)str;
        if (remaining > 12)
        {
            a += k[0];
            b += k[1];
            c += k[2];
            hks_mix(a, b, c);
            remaining -= 12;
            k += 3;
            if (remaining > 12)
            {
                a += k[0];
                b += k[1];
                c += k[2];
                hks_mix(a, b, c);
                remaining -= 12;
                k += 3;
            }
        }
        const unsigned char* k8 = (const unsigned char*)k;
        switch (remaining)
        {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += ((unsigned int)k8[10]) << 8;
        case 10: c += ((unsigned int)k8[9]) << 16;
        case 9:  c += ((unsigned int)k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += ((unsigned int)k8[6]) << 8;
        case 6:  b += ((unsigned int)k8[5]) << 16;
        case 5:  b += ((unsigned int)k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += ((unsigned int)k8[2]) << 8;
        case 2:  a += ((unsigned int)k8[1]) << 16;
        case 1:  a += ((unsigned int)k8[0]) << 24; break;
        case 0:  return c;
        }
        hks_final(a, b, c);
        return c;
    }

    __forceinline hks::InternString* hks::StringTable::intern(lua_State* s, const char* str, uint64_t len)
    {
        return internHashed(s, str, len, hashString(str, len));
    }

    // src: PC_PDB_2019 0x141a0ad40
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, uint64_t* len)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
        {
            char buff[256];
            uint64_t l = hkss_stringPrint(buff, sizeof(buff), DAT_142df6650, (double)obj->v.number);
            hks::InternString* str = s->m_global->m_stringTable.intern(s, buff, l);
            if (len)
                *len = str->getLength();
            obj->v.str = str;
            obj->t = 4;
            return str->getData();
        }
        case 4:
        {
            hks::InternString* str = obj->v.str;
            if (len)
                *len = str->getLength();
            return str->getData();
        }
        default:
            if (len)
                *len = 0;
            return 0;
        }
    }
}
}   // namespace f4m_141a0ad40
#pragma pop_macro("hks_final")
#pragma pop_macro("hks_mix")
#pragma pop_macro("hks_rot")
