// src/f4staging/f4blk_141a40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a44300
namespace f4m_141a44300 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44300
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LPCD::LuaNil&, 0>(int key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace f4m_141a44300

// @f4 0x141a443a0
namespace f4m_141a443a0 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a443a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LuaPlus::LuaObject&, 0>(int key, const hkbInternal::LuaPlus::LuaObject& value);
}   // namespace f4m_141a443a0

// @f4 0x141a445e0
namespace f4m_141a445e0 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a445e0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const int, 0>(const hkbInternal::LuaPlus::LuaObject& key, int value);
}   // namespace f4m_141a445e0

// @f4 0x141a446a0
namespace f4m_141a446a0 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a446a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const float, 0>(const hkbInternal::LuaPlus::LuaObject& key, float value);
}   // namespace f4m_141a446a0

// @f4 0x141a44750
namespace f4m_141a44750 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44750
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const bool, 0>(const hkbInternal::LuaPlus::LuaObject& key, bool value);
}   // namespace f4m_141a44750

// @f4 0x141a44810
namespace f4m_141a44810 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44810
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const hkbInternal::LPCD::LuaNil&, 0>(const hkbInternal::LuaPlus::LuaObject& key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace f4m_141a44810

// @f4 0x141a448b0
namespace f4m_141a448b0 {
namespace hkbInternal {

struct HksObject
{
    uint64_t t;
    void* v;
};

struct lua_State;

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State
{
    char header[0x18];
    hks::CallStack callStack;   // 0x18
    char pad[0x48 - 0x18 - 1];
    HksObject* top;             // 0x48
    char pad2[0x58 - 0x50];
    HksObject* limit;           // 0x58

    void push(const HksObject& o)
    {
        HksObject* p = top;
        p->t = o.t;
        p->v = o.v;
        top = p + 1;
    }
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

namespace LuaPlus {

class LuaObject
{
public:
    template <class K, class V, int N> void SetByType(K key, V val);

    lua_State* m_state;         // 0x00
    HksObject m_object;         // 0x08
    LuaObject* m_next;          // 0x18
    LuaObject* m_prev;          // 0x20
};

// src: PC_PDB_2019 0x141a448b0
template <>
void LuaObject::SetByType<const LuaObject&, const LuaObject&, 0>(const LuaObject& key, const LuaObject& val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    s->push(m_object);
    s->push(key.m_object);
    s->push(val.m_object);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
}   // namespace f4m_141a448b0

// @f4 0x141a44970
namespace f4m_141a44970 {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		void* v;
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
	}

	struct lua_State
	{
		void* m_pad00[3];
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
	};

	void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

	enum HksObjectType
	{
		TLIGHTUSERDATA = 2
	};

	namespace LuaPlus
	{
		class LuaObject
		{
		public:
			template <typename KeyT, typename ValueT, int N>
			void SetByType(KeyT key, ValueT val);

			lua_State* L;
			HksObject m_object;
		};

		inline void checkStack(lua_State* L, int n)
		{
			if (L->m_apistack.top + n > L->m_apistack.alloc_top)
			{
				L->m_callStack.growApiStack(L, n);
			}
		}

		inline void pushLightUserData(lua_State* L, void* p)
		{
			HksObject* const top = L->m_apistack.top;
			top->v = p;
			top->t = TLIGHTUSERDATA;
			L->m_apistack.top = top + 1;
		}

		inline void pushObject(lua_State* L, const HksObject& obj)
		{
			HksObject* const top = L->m_apistack.top;
			*top = obj;
			L->m_apistack.top = top + 1;
		}

		// src: PC_PDB_2019 0x141a44970
		template <>
		void LuaObject::SetByType<const LuaObject&, void*, 0>(const LuaObject& key, void* const val)
		{
			lua_State* const s = L;
			checkStack(s, 3);
			pushObject(s, m_object);
			pushObject(s, key.m_object);
			pushLightUserData(s, val);
			hks_obj_settable(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
			s->m_apistack.top -= 3;
		}
	}
}
}   // namespace f4m_141a44970

// @f4 0x141a44a20
namespace f4m_141a44a20 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44a20
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const char*, 0>(const hkbInternal::LuaPlus::LuaObject& key, const char* value);
}   // namespace f4m_141a44a20

// @f4 0x141a44d90
namespace f4m_141a44d90 {
// src: PC_PDB_2019 0x141a44d90 (hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const LPCD::LuaNil&>,
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// table[key] = nil: pushes the table, the key and nil on the API stack, stores, then pops the table.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (tagged value: type tag, then the value)
    struct HksObject
    {
        unsigned int t;     // 00
        void* v;            // 08
    };

    enum
    {
        TNIL = 0
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* key, const HksObject* val);

namespace hks
{
    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;            // 00
        void* m_lastrecord;         // 08
        void* m_current;            // 10
        void* m_current_lua_pc;     // 18
        void* m_hook_return_addr;   // 20
        int m_hook_level;           // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];              // 00
        void* m_global;                 // 10
        hks::CallStack m_callStack;     // 18
        hks::ApiStack m_apistack;       // 48
    };

    inline void lua_checkstack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    inline void lua_pushnil(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }

    inline void lua_pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            lua_pushnil(s);
        else
            hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void lua_settable(lua_State* s, int /*index: -3*/)
    {
        HksObject* top = s->m_apistack.top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->m_apistack.top -= 2;
    }

    inline void lua_pop(lua_State* s, int n)
    {
        s->m_apistack.top -= n;
    }

namespace LPCD
{
    // src: PC_PDB_2019 (hkbInternal::LPCD::LuaNil)
    struct LuaNil
    {
    };

    inline void Push(lua_State* L, const char* value) { lua_pushstring(L, value); }
    inline void Push(lua_State* L, const LuaNil&) { lua_pushnil(L); }
}

namespace LuaPlus
{
    class LuaState;

    inline lua_State* LuaState_to_lua_State(LuaState* state) { return (lua_State*)state; }

    // src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject)
    class LuaObject
    {
    private:
        template <typename KeyT, typename ValueT, int N>
        void SetByType(const KeyT key, ValueT val);

        LuaState* m_state;      // 00
        HksObject m_object;     // 08
        LuaObject* m_next;      // 18
        LuaObject* m_prev;      // 20
    };

    template <>
    void LuaObject::SetByType<const char*, const LPCD::LuaNil&, 0>(const char* const key, const LPCD::LuaNil& val)
    {
        lua_State* L = LuaState_to_lua_State(m_state);
        lua_checkstack(L, 3);
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
        LPCD::Push(L, key);
        LPCD::Push(L, val);
        lua_settable(L, -3);
        lua_pop(L, 1);
    }
}
}
}   // namespace f4m_141a44d90

// @f4 0x141a44e50
namespace f4m_141a44e50 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int              m_type;
    char             m_padding[4];
    unsigned __int64 m_value;
};

namespace hks {

struct ApiStack {
    HksObject* m_top;
    void*      m_padding;
    HksObject* m_last;
};

struct CallStack {
    char m_data[48];
    void growApiStack(lua_State* state, int count);
};

} // namespace hks

struct lua_State {
    char           m_chunk[0x18];
    hks::CallStack m_callStack;
    hks::ApiStack  m_apiStack;
    char           m_rest[0xE8];
};

void hksi_lua_pushlstring(lua_State* state, char const* str, size_t len);
void hks_obj_settable(lua_State* state, HksObject const* table, HksObject const* key, HksObject const* value);

namespace LuaPlus {

class LuaObject {
public:
    template <typename T, typename U, int N>
    void SetByType(T const key, U const& val);

    lua_State* m_state;
    HksObject  m_object;
};

// src: PC_PDB_2019 0x141a44e50
template <>
void LuaObject::SetByType<char const*, hkbInternal::LuaPlus::LuaObject const&, 0>(
    char const* const key, hkbInternal::LuaPlus::LuaObject const& val)
{
    lua_State* state = m_state;
    hks::ApiStack& stack = state->m_apiStack;
    if (stack.m_top + 3 > stack.m_last)
        state->m_callStack.growApiStack(state, 3);

    HksObject* table = stack.m_top;
    *table = m_object;
    HksObject* keyObject = table + 1;
    stack.m_top = keyObject;

    if (!key) {
        keyObject->m_type = 0;
        stack.m_top = keyObject + 1;
    } else {
        hksi_lua_pushlstring(state, key, strlen(key));
    }

    HksObject* top = stack.m_top;
    *top = val.m_object;
    stack.m_top = ++top;

    hks_obj_settable(state, top - 3, top - 2, top - 1);
    stack.m_top -= 3;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace f4m_141a44e50
