// src/f4staging/f4blk_141a40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a43840
namespace f4m_141a43840 {
namespace hkbInternal
{

// src: PDB 1.10.155
union HksValue
{
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PDB 1.10.155
struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155
struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

// src: PDB 1.10.155
struct CallStack
{
    void *m_records;
    void *m_lastrecord;
    void *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

// src: PDB 1.10.155
struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

}

// src: PDB 1.10.155
struct lua_State : hks::ChunkHeader
{
    void *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State *state, int nargs, int nresults, int errfunc);

namespace LuaPlus
{

// src: PDB 1.10.155
class LuaObject
{
public:
    ~LuaObject();

    lua_State *m_state;
    HksObject m_object;
    LuaObject *m_next;
    LuaObject *m_prev;
};

void ReportError(lua_State *state);

// src: PDB 1.10.155
template <typename RT>
class LuaFunction
{
public:
    template <typename T1>
    RT operator()(T1 p1);

    LuaObject m_functionObj;
};

// The inline forms of lua_gettop (0x141a55fc0) and lua_settop (0x141a56580) that this unit expands.
inline int hksi_lua_gettop(lua_State *state)
{
    return (int)(state->m_apistack.top - state->m_apistack.base);
}

inline void hksi_lua_settop(lua_State *state, int level)
{
    if (level >= 0)
    {
        HksObject *end = state->m_apistack.base + level;
        for (HksObject *object = state->m_apistack.top; object < end; ++object)
            object->t = 0;
        state->m_apistack.top = end;
    }
    else
    {
        state->m_apistack.top += level + 1;
    }
}

inline void PushObject(lua_State *state, const HksObject &object)
{
    HksObject *top = state->m_apistack.top;
    *top = object;
    state->m_apistack.top = top + 1;
}

// Restores the stack top on scope exit.
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State *state) : m_state(state), m_stackTop(hksi_lua_gettop(state)) {}
    ~LuaAutoBlock() { hksi_lua_settop(m_state, m_stackTop); }

    lua_State *m_state;
    int m_stackTop;
};

// src: PC_PDB_2019 0x141a43840
template <>
template <>
void LuaFunction<void>::operator()<LuaObject>(LuaObject p1)
{
    lua_State *state = m_functionObj.m_state;
    LuaAutoBlock autoBlock(state);
    PushObject(m_functionObj.m_state, m_functionObj.m_object);
    PushObject(state, p1.m_object);
    if (lua_pcall(state, 1, 0, 0) != 0)
        ReportError(state);
}

}

}
}   // namespace f4m_141a43840

// @f4 0x141a439f0
namespace f4m_141a439f0 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::CallStack
class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

// src: PC_PDB_2019 hkbInternal::hks::ApiStack
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State (fields up to m_apistack)
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);

// src: reasoned (Lua API stack size)
inline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

// src: reasoned (Lua API stack resize, new slots nil)
inline void lua_settop(lua_State* L, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = L->m_apistack.base + idx;
        for (HksObject* o = L->m_apistack.top; o < newTop; ++o)
            o->t = 0;
        L->m_apistack.top = newTop;
    }
    else
    {
        L->m_apistack.top += idx + 1;
    }
}

namespace LuaPlus
{
// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaState (empty: stands for lua_State)
class LuaState
{
};

void ReportError(lua_State* L);

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaObject
class LuaObject
{
public:
    ~LuaObject();
    lua_State* GetCState() const { return (lua_State*)m_state; } // src: reasoned (LuaState is the C state)
    void Push() const { Push(GetCState()); } // src: reasoned
    void Push(lua_State* L) const // src: reasoned
    {
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaAutoBlock
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State* state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaAutoBlock() { lua_settop(m_state, m_top); }

    lua_State* m_state;
    const int m_top;
};

// src: reasoned (LuaPlus call dispatch pushers)
namespace LPCD
{
inline void Push(lua_State* L, const LuaObject& value) { value.Push(L); }
inline void Push(lua_State* L, int value)
{
    HksObject* top = L->m_apistack.top;
    top->t = 3;
    top->v.number = (float)value;
    L->m_apistack.top = top + 1;
}
}

template <typename RT> class LuaFunction;

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaFunction<void>
template <> class LuaFunction<void>
{
public:
    template <typename P1, typename P2, typename P3>
    void operator()(P1 p1, P2 p2, P3 p3);

    LuaObject m_functionObj;
};

// src: PC_PDB_2019 0x141a439f0
template <>
void LuaFunction<void>::operator()<LuaObject, int, LuaObject>(LuaObject p1, int p2, LuaObject p3)
{
    lua_State* L = m_functionObj.GetCState();
    LuaAutoBlock autoBlock(L);
    m_functionObj.Push();
    LPCD::Push(L, p1);
    LPCD::Push(L, p2);
    LPCD::Push(L, p3);
    if (lua_pcall(L, 3, 0, 0))
        ReportError(L);
}
}
}
}   // namespace f4m_141a439f0

// @f4 0x141a43b00
namespace f4m_141a43b00 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::CallStack
class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

// src: PC_PDB_2019 hkbInternal::hks::ApiStack
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State (fields up to m_apistack)
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);

// src: reasoned (Lua API stack size)
inline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

// src: reasoned (Lua API stack resize, new slots nil)
inline void lua_settop(lua_State* L, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = L->m_apistack.base + idx;
        for (HksObject* o = L->m_apistack.top; o < newTop; ++o)
            o->t = 0;
        L->m_apistack.top = newTop;
    }
    else
    {
        L->m_apistack.top += idx + 1;
    }
}

namespace LuaPlus
{
// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaState (empty: stands for lua_State)
class LuaState
{
};

void ReportError(lua_State* L);

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaObject
class LuaObject
{
public:
    ~LuaObject();
    lua_State* GetCState() const { return (lua_State*)m_state; } // src: reasoned (LuaState is the C state)
    void Push() const { Push(GetCState()); } // src: reasoned
    void Push(lua_State* L) const // src: reasoned
    {
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaAutoBlock
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State* state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaAutoBlock() { lua_settop(m_state, m_top); }

    lua_State* m_state;
    const int m_top;
};

// src: reasoned (LuaPlus call dispatch pushers)
namespace LPCD
{
inline void Push(lua_State* L, const LuaObject& value) { value.Push(L); }
}

template <typename RT> class LuaFunction;

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaFunction<void>
template <> class LuaFunction<void>
{
public:
    template <typename P1, typename P2>
    void operator()(P1 p1, P2 p2);

    LuaObject m_functionObj;
};

// src: PC_PDB_2019 0x141a43b00
template <>
void LuaFunction<void>::operator()<LuaObject, LuaObject>(LuaObject p1, LuaObject p2)
{
    lua_State* L = m_functionObj.GetCState();
    LuaAutoBlock autoBlock(L);
    m_functionObj.Push();
    LPCD::Push(L, p1);
    LPCD::Push(L, p2);
    if (lua_pcall(L, 2, 0, 0))
        ReportError(L);
}
}
}
}   // namespace f4m_141a43b00

// @f4 0x141a43c00
namespace f4m_141a43c00 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43c00
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], L->m_apistack.top - 1);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const int, 1>(int key) const;
}   // namespace f4m_141a43c00

// @f4 0x141a43e40
namespace f4m_141a43e40 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43e40
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const hkbInternal::LuaPlus::LuaObject&, 0>(const hkbInternal::LuaPlus::LuaObject& key) const;
}   // namespace f4m_141a43e40
