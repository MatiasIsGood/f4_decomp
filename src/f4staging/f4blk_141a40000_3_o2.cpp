// src/f4staging/f4blk_141a40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141a43180
namespace f4m_141a43180 {
// Same code as 0x1428ca780 (matched). Original name unknown.

int FUN_141a43180(int handle, int value)
{
    (void)handle;
    return value;
}
}   // namespace f4m_141a43180

// @f4 0x141a43190
namespace f4m_141a43190 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_141a43190(void* self) { return 1; }
}   // namespace f4m_141a43190

// @f4 0x141a431e0
namespace f4m_141a431e0 {
// src: PC_PDB_2019 0x141a431e0
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
// Jenkins lookup3 (big-endian byte order) over at most the first 31 characters
__forceinline unsigned int stringHash(char const* str, unsigned __int64 length)
{
    unsigned __int64 n = length < 31 ? length : 31;
    unsigned int a, b, c;
    a = b = c = (unsigned int)length + 0x6b6f7265u;
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    switch (n) {
    case 12: c += *(const unsigned int*)(str + 8); b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 11: c += (unsigned int)(unsigned char)str[10] << 8;
    case 10: c += (unsigned int)(unsigned char)str[9] << 16;
    case 9:  c += (unsigned int)(unsigned char)str[8] << 24;
    case 8:  b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 7:  b += (unsigned int)(unsigned char)str[6] << 8;
    case 6:  b += (unsigned int)(unsigned char)str[5] << 16;
    case 5:  b += (unsigned int)(unsigned char)str[4] << 24;
    case 4:  a += *(const unsigned int*)(str); break;
    case 3:  a += (unsigned int)(unsigned char)str[2] << 8;
    case 2:  a += (unsigned int)(unsigned char)str[1] << 16;
    case 1:  a += (unsigned int)(unsigned char)str[0] << 24; break;
    case 0:  return c;
    }
    c ^= b; c -= _rotl(b, 14);
    a ^= c; a -= _rotl(c, 11);
    b ^= a; b -= _rotr(a, 7);
    c ^= b; c -= _rotl(b, 16);
    a ^= c; a -= _rotl(c, 4);
    b ^= a; b -= _rotl(a, 14);
    c ^= b; c -= _rotr(b, 8);
    return c;
}

class StringTable {
public:
    InternString* internHashed(lua_State* s, char const* str, unsigned __int64 length, unsigned int hash);
    __forceinline InternString* intern(lua_State* s, char const* str, unsigned __int64 length)
    {
        return internHashed(s, str, length, stringHash(str, length));
    }
};
}
struct HksGlobal {
    char m_unknown000[0x1a8];
    hks::StringTable m_stringTable;  // 0x1a8
};
struct lua_State {
    void* m_unknown00;
    void* m_unknown08;
    HksGlobal* m_global;  // 0x10
};
struct HksObject {
    unsigned int t;  // low 4 bits: type tag
    union {
        float number;
        hks::InternString* str;
    } v;
};
int hkss_stringPrint(char* buffer, unsigned __int64 size, char const* format, ...);


hks::InternString* stackObjectToString(lua_State* s, HksObject* src)
{
    if ((src->t & 0xf) == 3) {
        char buff[0x100];
        unsigned __int64 length = hkss_stringPrint(buff, sizeof(buff), "%0.8g", (double)src->v.number);
        hks::StringTable& table = s->m_global->m_stringTable;
        src->v.str = table.intern(s, buff, length);
        src->t = 4;
    }
    return (src->t & 0xf) == 4 ? src->v.str : 0;
}
}
}   // namespace f4m_141a431e0

// @f4 0x141a434d0
namespace f4m_141a434d0 {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            void* m_next;                         // 00
            unsigned __int64 m_lengthbits;        // 08
            unsigned int m_hash;                  // 10
            char m_data[1];                       // 14

            unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
            static InternString* getStringMemory(lua_State* s, unsigned __int64 length);
        };

        enum AllocTypes
        {
            HKS_ALLOC_STRING = 0x1c
        };

        class MemoryManager
        {
        public:
            void release(void* p, unsigned __int64 size, AllocTypes type);
        };

        class StringTable
        {
        public:
            InternString* intern_inplace(lua_State* s, InternString* str, unsigned __int64 length);
        };
    }

    struct HksObject
    {
        unsigned int t;                           // 00
        union
        {
            void* ptr;
            hks::InternString* str;
        } v;                                      // 08
    };

    struct HksGlobal
    {
        hks::MemoryManager m_memoryManager;       // 000
        char m_pad1[0x1a8 - 1];
        hks::StringTable m_stringTable;           // 1a8
    };

    struct ApiStack
    {
        HksObject* top;                           // 00
        HksObject* base;                          // 08
    };

    struct lua_State
    {
        void* m_header[2];                        // 00
        HksGlobal* m_global;                      // 10
        char m_pad18[0x48 - 0x18];
        ApiStack m_apistack;                      // 48
    };


}

hkbInternal::hks::InternString* FUN_141a431e0(hkbInternal::lua_State* s, hkbInternal::HksObject* obj);

namespace hkbInternal
{
    inline HksObject* index2adr(lua_State* s, int idx)
    {
        if (idx > 0)
            return s->m_apistack.base + idx - 1;
        return s->m_apistack.top + idx;
    }

    // src: PC_PDB_2019 0x141a434d0
    int concatenateStrings(lua_State* s, int maxItems)
    {
        int i = 1;
        unsigned __int64 totalLength = 0;
        for (; i <= maxItems; ++i)
        {
            hks::InternString* str = FUN_141a431e0(s, index2adr(s, -i));
            if (!str)
                break;
            totalLength += str->getLength();
        }
        int numItems = i - 1;
        HksObject* first = s->m_apistack.top - numItems;
        hks::InternString* result = hks::InternString::getStringMemory(s, totalLength);
        char* dest = result->m_data;
        for (HksObject* o = first; o < s->m_apistack.top; ++o)
        {
            hks::InternString* str = o->v.str;
            unsigned __int64 len = str->getLength();
            memcpy(dest, str->m_data, len);
            dest += len;
        }
        *dest = 0;
        hks::InternString* interned = s->m_global->m_stringTable.intern_inplace(s, result, totalLength);
        if (result != interned)
        {
            s->m_global->m_memoryManager.release(result, result->getLength() + 0x1b, hks::HKS_ALLOC_STRING);
            result = interned;
        }
        s->m_apistack.top = first + 1;
        first->v.str = result;
        first->t = 4;
        return numItems;
    }
}
}   // namespace f4m_141a434d0

// @f4 0x141a43650
namespace f4m_141a43650 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    virtual void* vf2(void*, int);
};

extern int DAT_145b02960;
void* FUN_1416550a0(void*, void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* FUN_141a43650(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg3 == 0)
    {
        void* value4 = apArg3;
        if (apArg4 != 0)
        {
            Object* result = (Object*)TlsGetValue(DAT_145b02960);
            void* result2 = result->m58->vf1((int)(__int64)apArg4);
            if (apArg2 != 0)
            {
                FUN_1416550a0(result2, apArg2, 0);
            }
            value4 = result2;
        }
        return value4;
    }
    if (apArg2 != 0)
    {
        Object* result4 = (Object*)TlsGetValue(DAT_145b02960);
        result4->m58->vf2(apArg2, (int)(__int64)apArg3);
    }
    return 0;
}
}   // namespace f4m_141a43650

// @f4 0x141a43820
namespace f4m_141a43820 {
extern void FUN_141a1e050(uint64_t, uint64_t);

uint32_t FUN_141a43820(uint32_t argument1)
{

  FUN_141a1e050((uint64_t)(&argument1), (uint64_t)(4));
  return argument1;
}
}   // namespace f4m_141a43820

// @f4 0x141a43910
namespace f4m_141a43910 {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TNUMBER = 3
    };

    // src: PC_PDB_2019 HksObject and HksObjectType, with the stack value layout.
    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            ChunkHeader* next;
        };

        struct HksGlobal;
        struct ActivationRecord;
        struct hksInstruction;

        // src: reasoned from the call stack and API stack roles.
        struct CallStack
        {
            ActivationRecord* records;
            ActivationRecord* lastRecord;
            ActivationRecord* current;
            const hksInstruction* currentLuaPC;
            const hksInstruction* hookReturnAddress;
            int hookLevel;
        };

        struct ApiStack
        {
            HksObject* bottom;
            HksObject* top;
            HksObject* base;
        };
    }

    // src: PC_PDB_2019 lua_State, with the prefix through the API stack.
    struct lua_State
    {
        hks::ChunkHeader header;
        hks::HksGlobal* global;
        hks::CallStack callStack;
        hks::ApiStack apiStack;
    };

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* state, int arguments, int results, int errorHandler) throw(); // Q14: This API reports script errors through its status code.

    namespace LuaPlus
    {
        // src: reasoned from the state pointer used by LuaObject.
        class LuaState : public lua_State
        {
        public:
            void PushInteger(int value)
            {
                HksObject* slot = apiStack.top;
                slot->type = HKS_TNUMBER;
                slot->value.number = static_cast<float>(value);
                apiStack.top = slot + 1;
            }
        };

        // src: LuaPlus scoped stack restoration.
        class LuaAutoBlock
        {
        public:
            explicit LuaAutoBlock(LuaState* state)
                : m_state(state),
                  m_startTop(static_cast<int>(state->apiStack.top - state->apiStack.base))
            {
            }

            ~LuaAutoBlock()
            {
                if (m_startTop >= 0)
                {
                    HksObject* top = m_state->apiStack.top;
                    HksObject* restoredTop = m_state->apiStack.base + m_startTop;
                    while (top < restoredTop)
                        (top++)->type = HKS_TNIL;
                    m_state->apiStack.top = restoredTop;
                }
                else
                {
                    m_state->apiStack.top += m_startTop + 1;
                }
            }

        private:
            LuaState* m_state;
            int m_startTop;
        };

        // src: PC_PDB_2019 0x141a16be0
        void ReportError(lua_State* state) throw(); // Q14: Script errors follow the Lua error path.

        // src: PC_PDB_2019 LuaObject layout.
        class LuaObject
        {
        public:
            ~LuaObject(); // src: PC_PDB_2019 0x141a15c50

            // src: LuaPlus stack push operation.
            void PushStack(LuaState* state) const
            {
                HksObject* slot = state->apiStack.top;
                *slot = m_object;
                state->apiStack.top = slot + 1;
            }

            void PushStack() const
            {
                PushStack(m_state);
            }

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };

        template <class Result>
        class LuaFunction;

        template <>
        class LuaFunction<void>
        {
        public:
            template <class First, class Second>
            void operator()(First first, Second second);

        private:
            LuaObject m_functionObj;
        };

        // src: PC_PDB_2019 0x141a43910
        template <>
        void LuaFunction<void>::operator()<LuaObject, int>(LuaObject object, int number)
        {
            LuaState* state = m_functionObj.m_state;
            LuaAutoBlock autoBlock(state);

            m_functionObj.PushStack();
            object.PushStack(state);
            state->PushInteger(number);

            if (lua_pcall(state, 2, 0, 0))
                ReportError(state);
        }
    }
}
}   // namespace f4m_141a43910

// @f4 0x141a43d80
namespace f4m_141a43d80 {
struct Vec4_141a43d80 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Allocator_141a43d80 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x30];
    uint8_t* cursor;   
    uint8_t unk50[8];
    uint8_t* end;      
};

struct Context_141a43d80 {
    Allocator_141a43d80* allocator;
    Vec4_141a43d80 first;
    Vec4_141a43d80 second;
};

void FUN_141a076a0(void* allocator, Allocator_141a43d80* state, uint32_t count);
void FUN_141a0b8c0(Allocator_141a43d80* state, uint8_t* dest, uint8_t* src, uint8_t* src2);
void FUN_141a15bb0(void* target, Allocator_141a43d80* state, int flags);

void* FUN_141a43d80(Context_141a43d80* context, void* target, Vec4_141a43d80* source)
{
    Allocator_141a43d80* state = context->allocator;

    if ((uint8_t*)(state->cursor + 0x20) > state->end)
        FUN_141a076a0((uint8_t*)state + 0x18, state, 2);

    uint8_t* cursor = state->cursor;
    *(uint64_t*)(cursor) = context->first.x;
    *(uint64_t*)(cursor + 8) = context->first.y;
    uint8_t* next = cursor + 0x10;
    state->cursor = next;
    *(uint64_t*)(next) = source->y;
    *(uint64_t*)(next + 8) = source->z;
    next += 0x10;
    state->cursor = next;

    uint8_t* src2 = next - 0x10;
    FUN_141a0b8c0(state, next - 0x20, src2, src2);

    FUN_141a15bb0(target, context->allocator, -1);

    state->cursor -= 0x20;
    return target;
}
}   // namespace f4m_141a43d80

// @f4 0x141a43f10
namespace f4m_141a43f10 {
// hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 1>(const char* key) const
// src: PC_PDB_2019 0x141a43f10 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Raw-gets this[key] and returns it as a new LuaObject.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (object type tags)
    enum HksObjectType
    {
        TNIL = 0
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    void hks_obj_rawget(lua_State* s, const HksObject* t, const HksObject* key, HksObject* result);
    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
    // src: Havok Script (CallStack)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
        void* m_global;            // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
    };

namespace LuaPlus
{
    class LuaState;

    class LuaObject
    {
    public:
        LuaObject(LuaState* state, int stackIndex);

        template <typename KeyT, int N>
        LuaObject GetByType(const KeyT key) const;

        LuaState* m_state;         // 00
        HksObject m_object;        // 08
        LuaObject* m_next;         // 18
        LuaObject* m_prev;         // 20
    };

    template <>
    LuaObject LuaObject::GetByType<const char*, 1>(const char* const key) const
    {
        lua_State* L = (lua_State*)m_state;
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);

        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;

        if (key == 0)
        {
            HksObject* nil = L->m_apistack.top;
            nil->t = TNIL;
            L->m_apistack.top = nil + 1;
        }
        else
        {
            hksi_lua_pushlstring(L, key, strlen(key));
        }

        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
        LuaObject ret(m_state, -1);
        L->m_apistack.top -= 2;
        return ret;
    }
}
}
}   // namespace f4m_141a43f10
