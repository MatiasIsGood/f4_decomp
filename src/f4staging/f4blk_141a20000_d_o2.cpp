// src/f4staging/f4blk_141a20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <string.h>
#include <stddef.h>

// @f4 0x141a2d210
namespace f4m_141a2d210 {
extern const int DAT_142df42d8[6];
extern const int DAT_142df46a0[4];

namespace hkbInternal
{
namespace hks
{
class InternString;
template <class T, int N, int Growth> class HksDynamicVector
{
  public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / sizeof(unsigned __int64)];
        T *m_buffer;
        Node *m_nextNode;
        Node *m_prevNode;
    };
    void *m_state;
    Node m_stackNode;
    Node *m_firstNode;
    Node *m_currentNode;
    T *m_bufferCurrentPlace;
    T *m_bufferNextPlace;
    unsigned m_size, m_storageSize;

    __forceinline T &operator[](unsigned index) const
    {
        unsigned block = index / N;
        unsigned offset = index % N;
        if (m_size / N == block)
            return m_currentNode->m_buffer[offset];
        Node *node = m_firstNode;
        for (unsigned i = 0; i < block; ++i)
            node = node->m_nextNode;
        return node->m_buffer[offset];
    }
    struct iterator
    {
        HksDynamicVector *m_container;
        Node *m_iterNode;
        T *m_iterPos;
        unsigned m_index;
        unsigned index() const { return m_index; }
        iterator &operator++()
        {
            if (!m_iterPos)
                return *this;
            if (m_iterPos == m_iterNode->m_buffer + N - 1)
            {
                m_iterNode = m_iterNode->m_nextNode;
                if (m_iterNode)
                {
                    m_iterPos = m_iterNode->m_buffer;
                    ++m_index;
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                }
            }
            else
            {
                ++m_iterPos;
                ++m_index;
            }
            if (m_iterPos == m_container->m_bufferNextPlace)
            {
                m_iterPos = 0;
                m_iterNode = 0;
            }
            return *this;
        }
    };
    iterator begin()
    {
        iterator it;
        it.m_container = this;
        if (m_bufferCurrentPlace)
        {
            it.m_iterNode = m_firstNode;
            it.m_iterPos = it.m_iterNode->m_buffer;
            it.m_index = 0;
        }
        else
        {
            it.m_iterNode = 0;
            it.m_iterPos = 0;
            it.m_index = 0;
        }
        return it;
    }
};
namespace Preprocessor
{
enum MatchStatus
{
    NoMatch,
    Incomplete,
    Matched
};
enum ActionType
{
    NameToken = 74,
    OpenToken = 79,
    CloseToken = 80,
    EndToken = 128
};
struct Action
{
    ActionType m_type;
    unsigned m_currentLine, m_lastLine;
    unsigned __int64 m_token[2];
    InternString *name;
    void *data;
};
typedef HksDynamicVector<Action, 32, 2> Buffer;
extern Action &FUN_141a4ae90(const Buffer *self, unsigned index);
struct Statement
{
    Buffer m_buffer;
};
class StrippableAssertMatcher
{
  public:
    enum State
    {
        Initial,
        CheckPrefix,
        CheckBody,
        Failed,
        Complete
    };
    State m_state;
    MatchStatus match(Statement *stmt, InternString **stripNames, unsigned __int64 stripNamesSize);
};

// src: PC_PDB_2019 0x141a2d210
MatchStatus StrippableAssertMatcher::match(Statement *stmt, InternString **stripNames, unsigned __int64 stripNamesSize)
{
    Buffer &buffer = stmt->m_buffer;
    switch (m_state)
    {
    case Initial: {
        if (buffer.m_size < 6)
            return Incomplete;
        const Action &name = FUN_141a4ae90(&buffer, 3);
        if (name.m_type != NameToken)
        {
            m_state = Failed;
            return NoMatch;
        }
        bool found = false;
        for (unsigned __int64 i = 0; i < stripNamesSize; ++i)
        {
            if (name.name == stripNames[i])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            m_state = Failed;
            return NoMatch;
        }
        m_state = CheckPrefix;
    }
    case CheckPrefix:
        for (unsigned __int64 i = 0; i < 6; ++i)
        {
            if (buffer[static_cast<unsigned>(i)].m_type != DAT_142df42d8[i])
            {
                m_state = Failed;
                return NoMatch;
            }
        }
        m_state = CheckBody;
    case CheckBody: {
        if (buffer.m_bufferCurrentPlace->m_type != EndToken)
            return Incomplete;
        Buffer::iterator it = buffer.begin();
        while (it.index() != 5)
            ++it;
        ++it;
        unsigned __int64 depth = 1;
        while (depth)
        {
            if (!it.m_iterPos)
                return Incomplete;
            if (it.m_iterPos->m_type == OpenToken)
                ++depth;
            else if (it.m_iterPos->m_type == CloseToken)
                --depth;
            ++it;
        }
        if (static_cast<unsigned __int64>(it.index()) + sizeof(DAT_142df46a0) / sizeof(int) != buffer.m_size)
        {
            m_state = Failed;
            return NoMatch;
        }
        for (unsigned __int64 i = 0; i < 4; ++i, ++it)
        {
            if (it.m_iterPos->m_type != DAT_142df46a0[i])
            {
                m_state = Failed;
                return NoMatch;
            }
        }
        m_state = Complete;
        return Matched;
    }
    case Failed:
        return NoMatch;
    case Complete:
        return Matched;
    default:
        return NoMatch;
    }
}
}
}
}
}   // namespace f4m_141a2d210

// @f4 0x141a2d520
namespace f4m_141a2d520 {
namespace hkbInternal {

namespace hks {

class InternString;

enum AllocTypes
{
    Alloc_Dynamic_Buffer = 0x21
};

class MemoryManager
{
public:
    void release(void* memory, size_t size, AllocTypes type);
};

class ChunkHeader
{
public:
    uint64_t m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    MemoryManager m_memory;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class CompilerLexer;

class SimpleCompilerState : public CompilerStateInterface
{
public:
    lua_State* m_state;
    CompilerLexer* m_lexer;
    InternString* m_internedSourceName;
};

class CompilerToken
{
public:
    unsigned int m_id;
    InternString* m_string;
};

class CompilerParseAcceptor
{
public:
    virtual void reservedCallback000();
    virtual void reservedCallback001();
    virtual void reservedCallback002();
    virtual void reservedCallback003();
    virtual void reservedCallback004();
    virtual void reservedCallback005();
    virtual void reservedCallback006();
    virtual void reservedCallback007();
    virtual void reservedCallback008();
    virtual void reservedCallback009();
    virtual void reservedCallback010();
    virtual void reservedCallback011();
    virtual void reservedCallback012();
    virtual void reservedCallback013();
    virtual void reservedCallback014();
    virtual void reservedCallback015();
    virtual void reservedCallback016();
    virtual void reservedCallback017();
    virtual void reservedCallback018();
    virtual void reservedCallback019();
    virtual void reservedCallback020();
    virtual void reservedCallback021();
    virtual void reservedCallback022();
    virtual void reservedCallback023();
    virtual void reservedCallback024();
    virtual void reservedCallback025();
    virtual void reservedCallback026();
    virtual void reservedCallback027();
    virtual void reservedCallback028();
    virtual void reservedCallback029();
    virtual void reservedCallback030();
    virtual void reservedCallback031();
    virtual void reservedCallback032();
    virtual void reservedCallback033();
    virtual void reservedCallback034();
    virtual void reservedCallback035();
    virtual void reservedCallback036();
    virtual void reservedCallback037();
    virtual void reservedCallback038();
    virtual void reservedCallback039();
    virtual void reservedCallback040();
    virtual void reservedCallback041();
    virtual void reservedCallback042();
    virtual void reservedCallback043();
    virtual void reservedCallback044();
    virtual void reservedCallback045();
    virtual void reservedCallback046();
    virtual void reservedCallback047();
    virtual void reservedCallback048();
    virtual void reservedCallback049();
    virtual void reservedCallback050();
    virtual void reservedCallback051();
    virtual void reservedCallback052();
    virtual void reservedCallback053();
    virtual void reservedCallback054();
    virtual void reservedCallback055();
    virtual void reservedCallback056();
    virtual void reservedCallback057();
    virtual void reservedCallback058();
    virtual void reservedCallback059();
    virtual void reservedCallback060();
    virtual void reservedCallback061();
    virtual void reservedCallback062();
    virtual void reservedCallback063();
    virtual void reservedCallback064();
    virtual void reservedCallback065();
    virtual void reservedCallback066();
    virtual void reservedCallback067();
    virtual void reservedCallback068();
    virtual void reservedCallback069();
    virtual void reservedCallback070();
    virtual void reservedCallback071();
    virtual void reservedCallback072();
    virtual void reservedCallback073();
    virtual void reservedCallback074();
    virtual void reservedCallback075();
    virtual void reservedCallback076();
    virtual void reservedCallback077();
    virtual void reservedCallback078();
    virtual void reservedCallback079();
    virtual void reservedCallback080();
    virtual void reservedCallback081();
    virtual void reservedCallback082();
    virtual void reservedCallback083();
    virtual void reservedCallback084();
    virtual void reservedCallback085();
    virtual void reservedCallback086();
    virtual void reservedCallback087();
    virtual void reservedCallback088();
    virtual void reservedCallback089();
    virtual void reservedCallback090();
    virtual void reservedCallback091();
    virtual void reservedCallback092();
    virtual void reservedCallback093();
    virtual void reservedCallback094();
    virtual void reservedCallback095();
    virtual void reservedCallback096();
    virtual void reservedCallback097();
    virtual void reservedCallback098();
    virtual void reservedCallback099();
    virtual void reservedCallback100();
    virtual void reservedCallback101();
    virtual void reservedCallback102();
    virtual void reservedCallback103();
    virtual void reservedCallback104();
    virtual void reservedCallback105();
    virtual void reservedCallback106();
    virtual void reservedCallback107();
    virtual void reservedCallback108();
    virtual void reservedCallback109();
    virtual void reservedCallback110();
    virtual void reservedCallback111();
    virtual void reservedCallback112();
    virtual void reservedCallback113();
    virtual void reservedCallback114();
    virtual void reservedCallback115();
    virtual void reservedCallback116();
    virtual void reservedCallback117();
    virtual void reservedCallback118();
    virtual void reservedCallback119();
    virtual void reservedCallback120();
    virtual void reservedCallback121();
    virtual void reservedCallback122();
    virtual void reservedCallback123();
    virtual void reservedCallback124();
    virtual void reservedCallback125();
    virtual void reservedCallback126();
    virtual void reservedCallback127();
    virtual void reservedCallback128();
    virtual void reservedCallback129();
    virtual void reservedCallback130();
    virtual void reservedCallback131();
    virtual void reservedCallback132();
    virtual void reservedCallback133();
    virtual void reservedCallback134();
    virtual void reservedCallback135();
    virtual void reservedCallback136();
    virtual void reservedCallback137();
    virtual void reservedCallback138();
    virtual void reservedCallback139();
    virtual void reservedCallback140();
    virtual void reservedCallback141();
    virtual void reservedCallback142();
    virtual void reservedCallback143();
    virtual void reservedCallback144();
    virtual void reservedCallback145();
    virtual void reservedCallback146();
    virtual CompilerStateInterface* setStateInterface(CompilerStateInterface* stateInterface);
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        uint64_t m_bufferStorage[N * sizeof(T) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(const HksDynamicVector* vector, Node* node, T* element)
            : m_vector(vector), m_node(node), m_element(element)
        {
        }

        T* get() const { return m_element; }

        T* next()
        {
            if (m_element == m_node->m_buffer + (N - 1))
            {
                m_node = m_node->m_nextNode;
                if (m_node)
                {
                    m_element = m_node->m_buffer;
                }
                else
                {
                    invalidate();
                }
            }
            else
            {
                ++m_element;
            }
            if (m_element == m_vector->m_bufferNextPlace)
                invalidate();
            return m_element;
        }

    private:
        void invalidate()
        {
            m_element = nullptr;
            m_node = nullptr;
        }

        const HksDynamicVector* m_vector;
        Node* m_node;
        T* m_element;
    };

    ~HksDynamicVector()
    {
        Node* node = m_firstNode->m_nextNode;
        while (node)
        {
            Node* nextNode = node->m_nextNode;
            m_state->m_global->m_memory.release(node, sizeof(Node), Alloc_Dynamic_Buffer);
            node = nextNode;
        }
    }

    iterator getStartIterator()
    {
        if (!m_bufferCurrentPlace)
            return iterator(this, nullptr, nullptr);
        return iterator(this, m_firstNode, m_firstNode->m_buffer);
    }

    unsigned int size() const { return m_size; }
    T& top() const { return *m_bufferCurrentPlace; }

    T& operator[](unsigned int index) const
    {
        // Q14: Compute both indices before testing the current node, with the size quotient on the left.
        const unsigned int nodeIndex = index / N;
        const unsigned int itemIndex = index % N;
        if (m_size / N == nodeIndex)
            return m_currentNode->m_buffer[itemIndex];

        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[itemIndex];
    }

    unsigned int push(const T& value)
    {
        const unsigned int index = m_size;
        *m_bufferNextPlace = value;
        increment();
        return index;
    }

    T& increment();
    void decrement();

    void destructDecrement()
    {
        top().~T();
        decrement();
    }

    lua_State* const m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onStatementEnd = 0x80
    };

    struct Action
    {
        union Args
        {
            struct
            {
                int arg1;
            } ArgBool;
            struct
            {
                InternString* arg1;
            } ArgString;
            struct
            {
                InternString* arg1;
                InternString* arg2;
            } ArgStringString;
            uint64_t m_storage[2];
        };

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        Args m_args;

        void dispatchAction(CompilerParseAcceptor* acceptor);
    };

    struct StrippableAssertMatcher
    {
        enum State
        {
            E_idle = 0
        };

        State m_state;
    };

    struct Statement
    {
        HksDynamicVector<Action, 32, 2> m_buffer;
        size_t m_skippedStatements;
        StrippableAssertMatcher m_assertMatcher;
    };

    class PreprocessorStateProxy : public SimpleCompilerState
    {
    public:
        Preprocessor* m_owner;
    };

protected:
    void popUnmatchedStatement();

    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    PreprocessorStateProxy m_stateProxy;
    InternString** m_stripNames;
    uint64_t m_stripNamesSize;
    Action* m_currentlyDispatchingAction;
    HksDynamicDestructVector<Statement, 4, 1> m_statements;
};

static_assert(sizeof(Preprocessor) == 6664, "Preprocessor size must match the PC layout");

// src: PC_PDB_2019 0x141a2d520
void Preprocessor::popUnmatchedStatement()
{
    Statement& top = m_statements.top();
    if (m_statements.size() > 1)
    {
        Statement& parent = m_statements[m_statements.size() - 2];
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            parent.m_buffer.push(*action);
        }
        if (parent.m_buffer.top().m_type != E_onStatementEnd)
        {
            ++parent.m_skippedStatements;
        }
    }
    else
    {
        m_nextAcceptor->setStateInterface(&m_stateProxy);
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            m_currentlyDispatchingAction = action;
            action->dispatchAction(m_nextAcceptor);
        }
        m_nextAcceptor->setStateInterface(m_stateInterface);
    }
    m_statements.destructDecrement();
}

} // namespace hks

} // namespace hkbInternal
}   // namespace f4m_141a2d520

// @f4 0x141a2d770
namespace f4m_141a2d770 {
// src: PC_PDB_2019 0x141a2d770

namespace hkbInternal {
namespace hks {

struct InternString;
struct Statement;

extern "C" Statement* FUN_141a54850(void* vector);
extern "C" void FUN_141a4d880(void* vector);
extern "C" void* FUN_141a54510(void* vector);
extern "C" void FUN_141a5c2e0(void* vector, const void* action);
extern "C" void FUN_141a4a1f0(void* vector);
extern "C" unsigned int FUN_141a2d210(void* matcher, Statement* stmt, InternString** names, unsigned __int64 count);
extern "C" void FUN_141a2d520(void* preprocessor);

class Preprocessor {
protected:
    struct Action {
        unsigned int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        unsigned int m_reserved0c;
        unsigned __int64 m_token[2];
        unsigned __int64 m_args[2];
    };

    int onIncomingAction(Action e);

    char m_base[8];
    void* m_state;
    char m_pad010[0x38];
    InternString** m_stripNames;
    unsigned __int64 m_stripNamesSize;
    char m_pad058[8];
    char m_statements[0x1990];
    Statement* m_currentStatement;
    char m_pad19f8[8];
    unsigned int m_statementCount;
    unsigned int m_pad1a04;
};

struct BlockHeader {
    char m_storage[0x600];
    void* m_link;
    void* m_f608;
    void* m_f610;
};

struct VectorView {
    char m_pad[0x638];
    void* m_writePtr;
};

struct Statement {
    void* m_state;
    char m_storage[0x600 - 8];
    void* m_link600;
    void* m_nextBlock;
    void* m_field610;
    void* m_field618;
    void* m_field620;
    void* m_block;
    void* m_lastSlot;
    void* m_writePtr;
    union {
        unsigned __int64 m_countCap;
        struct {
            unsigned int m_count;
            unsigned int m_capacity;
        };
    };
    unsigned __int64 m_size648;
    unsigned int m_matchState;
};

int Preprocessor::onIncomingAction(Action e)
{
    unsigned int type = e.m_type;

    if (type == 0x7f) {
        Statement* stmt = FUN_141a54850(&m_statements);
        if (stmt) {
            BlockHeader* p = (BlockHeader*)((char*)stmt + 8);
            *(void**)((char*)p - 8) = m_state;
            p->m_link = p;
            void* zero = nullptr;
            p->m_f608 = zero;
            p->m_f610 = zero;
            ((VectorView*)stmt)->m_writePtr = zero;
            stmt->m_countCap = 0;
            stmt->m_lastSlot = nullptr;
            stmt->m_field620 = p;
            stmt->m_block = p;
            void* q = p->m_link;
            stmt->m_capacity = 0x20;
            stmt->m_writePtr = q;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            stmt->m_size648 = 0;
            stmt->m_matchState = 0;
        }
        Action* slot = (Action*)stmt->m_writePtr;
        *slot = e;
        FUN_141a54510(stmt);
        return 0;
    }

    if (type == 0x80) {
        if (m_statementCount <= 0)
            return 1;
        Statement* stmt = m_currentStatement;
        unsigned __int64 n = stmt->m_size648;
        if (n != 0) {
            stmt->m_size648 = n - 1;
            FUN_141a5c2e0(stmt, &e);
            return 0;
        }
        FUN_141a5c2e0(stmt, &e);
        unsigned int status = FUN_141a2d210((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
        if (status <= 1) {
            FUN_141a2d520(this);
        } else if (status == 2) {
            FUN_141a4a1f0(m_currentStatement);
            FUN_141a4d880(&m_statements);
        }
        return 0;
    }

    if (m_statementCount == 0)
        return 1;
    Statement* stmt = m_currentStatement;
    if (stmt->m_size648 > 0) {
        FUN_141a5c2e0(stmt, &e);
        return 0;
    }
    FUN_141a5c2e0(stmt, &e);
    unsigned int status = FUN_141a2d210((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
    if ((unsigned int)(status - 1) > 1) {
        if (status == 0)
            FUN_141a2d520(this);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2d770

// @f4 0x141a2d980
namespace f4m_141a2d980 {
// HavokScript: collation compare of two interned strings (embedded '\0' segments compared one by one).


namespace hkbInternal
{
namespace hks
{
    class GenericChunkHeader
    {
    public:
        unsigned __int64 m_header;
    };

    class InternString : public GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;  // 0x08
        unsigned int m_hash;            // 0x10
        char m_data[30];                // 0x14
    };

    int compareString(InternString* o1, InternString* o2);
}
}

// src: PC_PDB_2019 0x141a2d980
int hkbInternal::hks::compareString(InternString* o1, InternString* o2)
{
    if (o1 == o2)
        return 0;

    const char* l = o1->m_data;
    const char* r = o2->m_data;
    size_t i1 = 0;
    size_t i2 = 0;
    int result = strcoll(l, r);
    while (result == 0 && i1 < (o1->m_lengthbits & 0x3fffffffffffffffull) && i2 < (o2->m_lengthbits & 0x3fffffffffffffffull))
    {
        i1 += strlen(l) + 1;
        i2 += strlen(r) + 1;
        l = o1->m_data + i1;
        r = o2->m_data + i2;
        if (i1 < (o1->m_lengthbits & 0x3fffffffffffffffull) && i2 < (o2->m_lengthbits & 0x3fffffffffffffffull))
            result = strcoll(l, r);
    }

    if (result != 0)
        return result > 0 ? 1 : -1;
    if (i1 == i2)
        return (o1->m_lengthbits & 0x3fffffffffffffffull) < (o2->m_lengthbits & 0x3fffffffffffffffull) ? -1 : 1;
    if (i1 > i2)
        return 1;
    return i1 < i2 ? -1 : 0;
}
}   // namespace f4m_141a2d980

// @f4 0x141a2daf0
namespace f4m_141a2daf0 {
extern double (*DAT_142c17a98)(const char* str, char** endptr);
extern unsigned long (*DAT_142c17950)(const char* str, char** endptr, int base);
extern int (*DAT_142c17988)(int ch);

int FUN_141a2daf0(const char* text, size_t length, float* out)
{
    char* end;
    double value = DAT_142c17a98(text, &end);
    *out = (float)value;

    if (text == end)
        return 0;

    char c = *end;
    if (!((uint8_t)(c - 0x58) & 0xdf)) {
        unsigned long hex = DAT_142c17950(text, &end, 16);
        *out = (float)(uint32_t)hex;
    }

    while (DAT_142c17988((uint8_t)*end))
        ++end;

    return text + length == end;
}
}   // namespace f4m_141a2daf0

// @f4 0x141a2dbc0
namespace f4m_141a2dbc0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct HashTable;
        class UpValue;

        enum AllocTypes
        {
            HKS_ALLOC_CLOSURE = 4
        };

        void* getMemoryNoSweep(lua_State* L, unsigned __int64 size, AllocTypes type);

        // A compiled function prototype (only the fields read here).
        struct Method
        {
            char m_header[0x10];
            unsigned short m_numUpvals;     // 0x10
            unsigned short m_numRegs;       // 0x12
            unsigned char m_numParams;      // 0x14
            unsigned char m_flags;          // 0x15
            char m_pad16[0x0a];
            const void* m_instructions;     // 0x20
            char m_pad28[0x08];
            const void* m_constants;        // 0x30
        };

        struct HksClosure
        {
#pragma pack(push, 1)
            struct MethodCache
            {
                const void* m_consts;               // 0x21
                const void* m_inst;                 // 0x29
                unsigned short m_numRegs;           // 0x31
                unsigned char m_flags;              // 0x33
                unsigned char m_numParams;          // 0x34
            };
#pragma pack(pop)
            char m_header[0x10];
            Method* m_method;                       // 0x10
            HashTable* m_globals;                   // 0x18
            unsigned char m_mayHaveUpvalues;        // 0x20
            MethodCache m_cache;                    // 0x21
            UpValue* m_upvalues[1];                 // 0x38
        };

        // src: PC_PDB_2019 0x141a2dbc0
        HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals)
        {
            const unsigned int numUpvals = method->m_numUpvals;
            HksClosure* closure = static_cast<HksClosure*>(getMemoryNoSweep(s, offsetof(HksClosure, m_upvalues) + numUpvals * sizeof(UpValue*), HKS_ALLOC_CLOSURE));
            closure->m_method = method;
            closure->m_mayHaveUpvalues = 0;
            closure->m_globals = globals;
            closure->m_cache.m_numRegs = method->m_numRegs;
            closure->m_cache.m_flags = method->m_flags;
            closure->m_cache.m_numParams = method->m_numParams;
            closure->m_cache.m_consts = method->m_constants;
            closure->m_cache.m_inst = method->m_instructions;
            for (unsigned int i = 0; i < numUpvals; ++i)
            {
                closure->m_upvalues[i] = 0;
            }
            return closure;
        }
    }
}
}   // namespace f4m_141a2dbc0

// @f4 0x141a2dc60
namespace f4m_141a2dc60 {
// src: PC_PDB_2019 0x141a2dc60
namespace hkbInternal {

struct HksObject
{
    unsigned int t;
    union
    {
        float n;
        void* p;
    } v;
};

namespace hks { struct ChunkHeader { void* m_next; unsigned __int64 m_flags; }; }

struct lua_State : public hks::ChunkHeader
{
    char pad10[0x38];
    HksObject* m_top;   // +0x48
    HksObject* m_base;  // +0x50
};

int luaL_checkinteger(lua_State* s, int narg);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

int vm_intern_inext(lua_State* s)
{
    int i = luaL_checkinteger(s, 2) + 1;
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    HksObject* o = s->m_top - 1;
    if (o >= s->m_base && (o->t & 0xf) == 0)
        return 1;
    HksObject* p = s->m_top;
    p->t = 3;
    p->v.n = (float)i;
    s->m_top = p + 1;
    HksObject* src = s->m_top - 1;
    *(s->m_top - 3) = *src;
    s->m_top = src;
    return 2;
}

}
}   // namespace f4m_141a2dc60

// @f4 0x141a2dd10
namespace f4m_141a2dd10 {
// src: PC_PDB_2019 0x141a2dd10

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    uint64_t v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
} // namespace hks

struct lua_State {
    uint8_t pad00[0x48];
    hks::ApiStack m_apistack;
};

int vm_intern_next(lua_State* s);

} // namespace hkbInternal

extern "C" {
void FUN_141a109f0(hkbInternal::lua_State* s, int narg);
void FUN_141a0ba30(hkbInternal::lua_State* s, const hkbInternal::HksObject* table, hkbInternal::HksObject* key, hkbInternal::HksObject* val);
}

static inline void hks_pushnil_n(hkbInternal::HksObject*& rpTop, int n) {
    hkbInternal::HksObject* p = rpTop;
    for (int i = 0; i < n; ++i) {
        p->t = 0;
        ++p;
    }
    rpTop = p;
}

// src: PC_PDB_2019 0x141a2dd10
int hkbInternal::vm_intern_next(hkbInternal::lua_State* s) {
    FUN_141a109f0(s, 1);

    HksObject* targetTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < targetTop; ++p) {
        p->t = 0;
    }
    s->m_apistack.top = targetTop;

    FUN_141a0ba30(s, s->m_apistack.base, targetTop - 1, targetTop);
    s->m_apistack.top = targetTop + 1;

    if ((targetTop[-1].t & 0xf) == 0) {
        s->m_apistack.top -= 2;
        hks_pushnil_n(s->m_apistack.top, 2);
    }

    return 2;
}
}   // namespace f4m_141a2dd10

// @f4 0x141a2ddb0
namespace f4m_141a2ddb0 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141a2ddb0()
{
    return 0;
}
}   // namespace f4m_141a2ddb0

// @f4 0x141a2ddc0
namespace f4m_141a2ddc0 {
// src: PC_PDB_2019 0x141a2ddc0
namespace hkbInternal { namespace hks {
struct HashTable;
struct CClosure { char header[24]; HashTable* env; };
struct LuaClosure { char header[24]; HashTable* env; };
struct CallSite { void* function; void* base; void* pc; };
}
struct HksObject {
    unsigned type;
    union { hks::HashTable* table; hks::CClosure* cClosure; hks::LuaClosure* closure; };
};
struct lua_State {
    char header[24];
    hks::CallSite* first;
    hks::CallSite* limit;
    hks::CallSite* current;
    char stackState[32];
    HksObject* base;
    char stackLimits[24];
    HksObject globals;
};
namespace hks {
HashTable* GetCurrentCallingEvironment(lua_State* state) {
    if (int(state->current - state->first) < 0) return state->globals.table;
    const HksObject caller = state->base[-1];
    if ((caller.type & 15) == 6) return caller.cClosure->env;
    return caller.closure->env;
}
} }
}   // namespace f4m_141a2ddc0

// @f4 0x141a2de10
namespace f4m_141a2de10 {
extern const char DAT_142df7bd8[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

struct HksObject {
    uint32_t t;
    void* ptr;
};

const char* hksi_lua_typename(lua_State* s, int t);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HksGlobal {
    uint8_t pad00[0x1c0];
    int32_t m_vmMode;
};

#pragma pack(push, 1)
struct HksClosure {
    uint8_t pad00[0x29];
    const hksInstruction* m_code;
    uint16_t m_maxStack;
};


#pragma pack(pop)

struct cclosure {
    uint8_t pad00[0x10];
    int (*m_function)(lua_State*);
};

void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);

struct CallStack {
    struct ActivationRecord {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        int16_t m_tailCallDepth;
        int16_t m_numVarargs;
        int32_t m_numExpectedReturns;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    uint8_t pad18[0x18];

    void growApiStack(lua_State* s, int size);
    HksObject* functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller, HksClosure*& cl,
                              const hksInstruction*& pc);
    int getLevel() const { return (int)(m_current - m_records); }
    template <int N> HksObject* cFunctionReturn(lua_State* s, int nresults);
    template <int N> HksObject* functionCall(lua_State* s, int nresults, HksObject* func, HksObject* top,
                                             const hksInstruction* pc);

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s)
    {
        ActivationRecord* record = m_current + 1;
        if (record == m_lastrecord) {
            grow(s);
            record = m_current + 1;
        }
        m_current = record;
        return *record;
    }
    friend void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* top);

}  // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    uint8_t pad68[0x30];
    int m_numberOfCCalls;
    uint8_t pad9c[0x24];
    int m_status;
};

}  // namespace hkbInternal

namespace hkbInternal {
namespace hks {

inline HksObject* CallStack::functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller,
                                            HksClosure*& cl, const hksInstruction*& pc)
{
    ActivationRecord* record = m_current;
    unsigned int available = (unsigned int)(s->m_apistack.top - first);
    unsigned int n = nresults;
    if (available < n)
        n = available;
    unsigned int wanted = record->m_numExpectedReturns;
    unsigned int count = wanted;
    if (n < wanted)
        count = n;
    HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < count; ++i)
        dest[i] = first[i];
    HksObject* base = record->m_base;
    HksClosure* closure = luaCaller ? (HksClosure*)base[-1].ptr : 0;
    HksObject* top;
    if (wanted != (unsigned int)-1) {
        if (luaCaller)
            top = base + closure->m_maxStack + record->m_numVarargs;
        else
            top = dest + wanted;
        for (HksObject* o = dest + count; o < top; ++o)
            o->t = 0;
    } else {
        top = dest + count;
    }
    cl = closure;
    pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    m_current = record - 1;
    return base;
}

}  // namespace hks
}  // namespace hkbInternal

int FUN_142c12c10(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int FUN_142c0c000(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int FUN_142c0f310(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);

namespace hkbInternal {
namespace hks {

static const int HKS_YIELD = -234325;

// src: PC_PDB_2019 0x141a2de10
void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*)
{
    int status = s->m_status;
    s->m_status = 2;
    const hksInstruction* pc;
    CallStack* callStack;
    if (status == 1) {
        HksObject* top = s->m_apistack.top;
        HksObject* func = top - ((size_t)nargs + 1);
        ptrdiff_t funcIndex = func - s->m_apistack.bottom;
        int type = func->t & 0xf;
        switch (type) {
        case 9:
            goto luaCall;
        case 10:
            goto cCall;
        }
        s->m_apistack.top = non_function_call(s, func, top);
        func = s->m_apistack.bottom + funcIndex;
        type = func->t & 0xf;
        if (type == 9)
            goto luaCall;
        if (type != 10) {
            hksi_luaL_error(s, "Attempt to call a %s value", hksi_lua_typename(s, type));
            return;
        }
    cCall:
        {
            HksObject* cTop = s->m_apistack.top;
            cclosure* closure = (cclosure*)func->ptr;
            CallStack::ActivationRecord& record = s->m_callStack.pushRecord(s);
            record.m_base = s->m_apistack.base;
            record.m_tailCallDepth = 0;
            record.m_numVarargs = 0;
            record.m_numExpectedReturns = -1;
            record.m_returnAddress = 0;
            s->m_apistack.top = cTop;
            s->m_apistack.base = func + 1;
            if ((int)(s->m_apistack.alloc_top - cTop) < 20)
                s->m_callStack.growApiStack(s, 20);
            int (*function)(lua_State*) = closure->m_function;
            if (++s->m_numberOfCCalls > 0x80)
                hksi_luaL_error(s, DAT_142df7bd8, 0x80);
            int nresults = function(s);
            --s->m_numberOfCCalls;
            if (nresults == HKS_YIELD) {
                s->m_status = 3;
                return;
            }
            s->m_callStack.cFunctionReturn<0>(s, nresults);
            s->m_status = 1;
            return;
        }
    luaCall:
        callStack = &s->m_callStack;
        pc = ((HksClosure*)func->ptr)->m_code;
        callStack->functionCall<1>(s, -1, func, s->m_apistack.top, 0);
    } else {
        callStack = &s->m_callStack;
        HksClosure* cl;
        callStack->functionReturn(s, (int)(s->m_apistack.top - s->m_apistack.base), s->m_apistack.base, true, cl, pc);
    }

    int level = callStack->getLevel();
    int nresults = 0;
    int vmMode = s->m_global->m_vmMode;
    if (vmMode == 0)
        nresults = FUN_142c12c10(s, pc, level);
    else if (vmMode == 1)
        nresults = FUN_142c0c000(s, pc, level);
    else if (vmMode == 2)
        nresults = FUN_142c0f310(s, pc, level);
    if (nresults == HKS_YIELD) {
        s->m_status = 3;
        return;
    }

    // Q14: CallStack::functionReturn(s, nresults, top - nresults, false, ...) written out: the game inlines it here
    {
        HksObject* top = s->m_apistack.top;
        CallStack::ActivationRecord* record = callStack->m_current;
        HksObject* first = top - nresults;
        unsigned int wanted = record->m_numExpectedReturns;
        unsigned int n = nresults;
        if ((unsigned int)(top - first) < n)
            n = (unsigned int)(top - first);
        unsigned int count = wanted;
        if (n < wanted)
            count = n;
        HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
        for (unsigned int i = 0; i < count; ++i)
            dest[i] = first[i];
        HksObject* base = record->m_base;
        HksObject* newTop;
        if (wanted != (unsigned int)-1) {
            newTop = dest + wanted;
            for (HksObject* o = dest + count; o < newTop; ++o)
                o->t = 0;
        } else {
            newTop = dest + count;
        }
        s->m_apistack.base = base;
        s->m_apistack.top = newTop;
        callStack->m_current = record - 1;
    }
    s->m_status = 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a2de10
