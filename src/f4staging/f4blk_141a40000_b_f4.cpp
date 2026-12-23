// src/f4staging/f4blk_141a40000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a4b770
namespace f4m_141a4b770 {
void* AllocateDefaultAlignedBytes(unsigned __int64 size);
void DeallocateDefaultAlignedBytes(void* p);

namespace hkbInternal {
    namespace LuaPlus {
        // src: PC_PDB_2019 (class name).  Reasoned layout (0x28 bytes).
        class LuaObject {
        public:
            LuaObject(const LuaObject& src);
            ~LuaObject();

            void* pad[5];
        };

        // src: PC_PDB_2019 (struct and member names, layout)
        struct KeyValue {
            LuaObject key;    // 00
            LuaObject value;  // 28
        };

        // src: PC_PDB_2019 (class and member names, layout)
        template <typename T>
        class SimpleList {
        public:
            struct CNode {
                CNode(const T& data) : m_data(data) {}

                static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
                static void operator delete(void* p) { DeallocateDefaultAlignedBytes(p); }

                CNode* m_pNext;  // 00
                CNode* m_pPrev;  // 08
                T m_data;        // 10
            };

            void AddTail(T& element);

            CNode* m_pHead;  // 00
            CNode* m_pTail;  // 08
        };

        // src: PC_PDB_2019 0x141a4b770
        template <>
        void SimpleList<KeyValue>::AddTail(KeyValue& element)
        {
            CNode* pNode = new CNode(element);
            pNode->m_pPrev = m_pTail;
            pNode->m_pNext = NULL;
            if (m_pTail) {
                m_pTail->m_pNext = pNode;
                m_pTail = pNode;
            } else {
                m_pHead = pNode;
                m_pTail = pNode;
            }
        }
    }
}
}   // namespace f4m_141a4b770

// @f4 0x141a4be20
namespace f4m_141a4be20 {
namespace hkbInternal {
struct HksObject {
    unsigned int t;
    union { void* pointer; double number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hks_obj_next(lua_State*, const HksObject*, HksObject*, HksObject*);

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaStackObject {
public:
    LuaState* m_state;
    int m_stackIndex;
    LuaStackObject(LuaState* state, int index) : m_state(state), m_stackIndex(index) {}
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    ~LuaObject();
    LuaObject& operator=(const LuaObject&);

    void Push() const {
        LuaState* state = m_state;
        HksObject* top = state->GetCState()->m_apistack.top;
        *top++ = m_object;
        state->GetCState()->m_apistack.top = top;

    }
};

class LuaTableIterator {
    LuaObject m_table, m_key, m_value;
    bool m_finished;
public:
    void Next();
};

// src: PC_PDB_2019 0x141a4be20
void LuaTableIterator::Next() {
    LuaState* state = m_table.m_state;
    m_table.Push();
    LuaStackObject table(state, int(state->GetCState()->m_apistack.top - state->GetCState()->m_apistack.base));
    m_key.Push();
    HksObject* result = state->GetCState()->m_apistack.top;
    hks_obj_next(state->GetCState(), result - 2, result - 1, result);
    state->GetCState()->m_apistack.top = result + 1;
    int hasNext;
    if (!(result[-1].t & 15)) {
        state->GetCState()->m_apistack.top -= 2;
        hasNext = 0;
    } else {
        hasNext = 1;
    }
    m_finished = hasNext != 0;
    if (m_finished) {
        m_key = LuaObject(state, -2);
        m_value = LuaObject(state, -1);
        state->GetCState()->m_apistack.top -= 2;
    }
    HksObject* top = state->GetCState()->m_apistack.top;
    int tableIndex = table.m_stackIndex;
    if (tableIndex > 0)
        tableIndex = tableIndex - int(top - state->GetCState()->m_apistack.base) - 1;
    for (int i = tableIndex; i < 0; ++i)
        top[i] = top[i + 1];
    state->GetCState()->m_apistack.top = top - 1;
}
}
}
}   // namespace f4m_141a4be20
