// src/f4staging/f4blk_141a40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a45340
namespace f4m_141a45340 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksClosure;
struct HksGlobal;
}

// src: PC_PDB_2019 value type and reasoned closure member.
union HksValue
{
    hks::HksClosure* closure;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a45340
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 0x141a45340
struct hksInstruction
{
    unsigned int code;
};

namespace ktl
{
template <class T>
void krotate(T* first, int count, int shift); // src: PC_PDB_2019 0x141a45a60
}

namespace hks
{
// src: Reasoned from the object header and closure metadata layout.
struct ChunkHeader
{
    ChunkHeader* next;
    uint64_t metadata;
};

// src: Lua vararg flags.
enum VarargFlags
{
    IsVararg = 2,
    NeedsArgTable = 4
};

// src: Reasoned from the nil values used to initialize missing arguments.
const unsigned int NilType = 0;

// src: PC_PDB_2019 type name and reasoned closure metadata layout.
#pragma pack(push, 1)
struct HksClosure
{
    ChunkHeader header;
    uint64_t closureData;
    uint64_t debugData;
    uint64_t codeData;
    uint64_t constantData;
    uint8_t upvalueCount;
    uint16_t frameSize;  // src: Reasoned from the number of stack slots reserved.
    uint8_t varargFlags; // src: Lua vararg flags.
    uint8_t numParams;   // src: Reasoned from the number of fixed arguments.
};
#pragma pack(pop)

// src: PC_PDB_2019 type name and reasoned API stack positions.
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};

// src: PC_PDB_2019 0x141a45340
class CallStack
{
public:
    template <int adjustArguments>
    HksObject* functionCall(lua_State* s, int numExpectedReturns, HksObject* function,
                            HksObject* arg_end, const hksInstruction* retaddr);

    void growApiStack(lua_State* s, int extraSlots); // src: PC_PDB_2019 0x141a076a0

private:
    // src: PC_PDB_2019 type name and reasoned activation record fields.
    struct ActivationRecord
    {
        HksObject* callerBase;
        const hksInstruction* returnAddress;
        uint16_t tailCallDepth;
        uint16_t numVarargs;
        int numExpectedReturns;
    };

    void grow(lua_State* s); // src: PC_PDB_2019 0x141a07420
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* argTable,
                        HksObject* function); // src: PC_PDB_2019 0x141a07540

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};
}

// src: PC_PDB_2019 0x141a45340
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a45340
template <>
HksObject* CallStack::functionCall<1>(lua_State* s, int numExpectedReturns, HksObject* function,
                                      HksObject* arg_end, const hksInstruction* retaddr)
{
    ActivationRecord* record = m_current + 1;
    if (record == m_lastrecord) {
        grow(s);
        record = m_current + 1;
    }
    m_current = record;
    record->callerBase = s->m_apistack.base; // Q14: Initialize the saved base before the return count.
    record->numExpectedReturns = numExpectedReturns;
    record->returnAddress = retaddr;
    record->tailCallDepth = 0;
    record->numVarargs = 0;

    HksClosure* closure = function->v.closure;
    ptrdiff_t numArgs = arg_end - function;
    int frameSize = closure->frameSize;
    int numParams = closure->numParams;
    HksObject* neededTop = arg_end + 1 + frameSize;
    if (neededTop > s->m_apistack.limit) {
        ptrdiff_t functionOffset = function - s->m_apistack.storage;
        ptrdiff_t endOffset = arg_end - s->m_apistack.storage;
        growApiStack(s, static_cast<int>(neededTop - s->m_apistack.top));
        function = s->m_apistack.storage + functionOffset;
        arg_end = s->m_apistack.storage + endOffset;
    }

    HksObject* base = function + 1;
    if (closure->varargFlags & IsVararg) {
        int extraArgs = static_cast<int>(arg_end - numParams - base);
        int numVarargs = extraArgs > 0 ? extraArgs : 0;
        if (numVarargs != 0) {
            m_current->numVarargs = static_cast<uint16_t>(numVarargs);
            ktl::krotate(function, static_cast<int>(numArgs), numVarargs);
            base += numVarargs;
        }

        if (closure->varargFlags & NeedsArgTable) {
            createArgTable(s, closure, base + numParams, function);
        } else {
            (base + numParams)->t = NilType;
        }
    }

    s->m_apistack.base = base;
    HksObject* fixedEnd = base + numParams;
    while (arg_end < fixedEnd) {
        arg_end->t = NilType;
        ++arg_end;
    }
    s->m_apistack.top = base + frameSize;
    return base;
}
}
}
}   // namespace f4m_141a45340

// @f4 0x141a455b0
namespace f4m_141a455b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
        };

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a455b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace f4m_141a455b0

// @f4 0x141a45660
namespace f4m_141a45660 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
        };

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45660
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace f4m_141a45660

// @f4 0x141a45710
namespace f4m_141a45710 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
        };

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45710
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, false>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace f4m_141a45710

// @f4 0x141a457b0
namespace f4m_141a457b0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
        };

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a457b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoSweepAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace f4m_141a457b0

// @f4 0x141a45860
namespace f4m_141a45860 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141a45860(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141a45860

// @f4 0x141a45930
namespace f4m_141a45930 {
struct Block_141a45930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_141a45930(Block_141a45930* a, Block_141a45930* b)
{
    Block_141a45930 temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_141a45930

// @f4 0x141a45a60
namespace f4m_141a45a60 {
// src: PC_PDB_2019 0x141a45a60

namespace hkbInternal {
typedef struct {
    unsigned long long raw;
} HksValue;
typedef struct {
    unsigned int t;
    unsigned int pad;
    HksValue v;
} HksObject;
namespace ktl {
template <class T>
static __forceinline void rev(T* b, int count)
{
    for (int i = 0; i < count / 2; ++i) {
        int j = count - 1 - i;
        T t = b[i];
        b[i] = b[j];
        b[j] = t;
    }
}

template <class T>
void krotate(T* array, int size, int amount)
{
    int first = size - amount;
    rev(array, first);
    rev(array + first, amount);
    rev(array, size);
}
template void krotate<HksObject>(HksObject*, int, int);
}
}
}   // namespace f4m_141a45a60

// @f4 0x141a45b80
namespace f4m_141a45b80 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 3
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* DAT_14383b6c8;

static __forceinline bool toNumber_141a45b80(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45b80
hkbInternal::HksObject operator_outofline_141a45b80(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber_141a45b80(a, fa) && toNumber_141a45b80(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb + fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, DAT_14383b6c8, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace f4m_141a45b80

// @f4 0x141a45cd0
namespace f4m_141a45cd0 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 6
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* DAT_14383b6e0;

static __forceinline bool toNumber_141a45cd0(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45cd0
hkbInternal::HksObject operator_outofline_141a45cd0(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber_141a45cd0(a, fa) && toNumber_141a45cd0(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa / fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, DAT_14383b6e0, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace f4m_141a45cd0

// @f4 0x141a45fb0
namespace f4m_141a45fb0 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 5
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* DAT_14383b6d8;

static __forceinline bool toNumber_141a45fb0(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45fb0
hkbInternal::HksObject operator_outofline_141a45fb0(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber_141a45fb0(a, fa) && toNumber_141a45fb0(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb * fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, DAT_14383b6d8, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace f4m_141a45fb0
