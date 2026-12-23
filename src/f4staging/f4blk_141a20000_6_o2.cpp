// src/f4staging/f4blk_141a20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a260d0
namespace f4m_141a260d0 {
extern uint64_t FUN_141a0c290(uint64_t, uint64_t);
extern uint64_t FUN_141a0dea0(uint64_t, uint64_t);
extern void FUN_141a0df50(uint64_t, uint64_t);
extern uint64_t FUN_141a0e150(uint64_t);
extern void FUN_141a2ba30(uint64_t, uint64_t);
extern void FUN_141a2ba50(uint64_t, uint64_t, uint64_t);

void FUN_141a260d0(int64_t argument1)
{
  int value1;
  int64_t value2;

  if (*(int *)(argument1 + 0x28) != 0) {
    if (((*(int64_t *)(argument1 + 0x7df8) == 3) && (*(int *)(argument1 + 0x7e00) == 0)) &&
       (*(int *)(argument1 + 0x7e04) == 0)) {
      FUN_141a2ba30((uint64_t)(argument1), (uint64_t)("Empty structure definitions are not allowed."));
    }
    value2 = FUN_141a0dea0((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(*(uint64_t *)(argument1 + 0x7e10)));
    if (value2 != 0) {
      value1 = (int)FUN_141a0c290((uint64_t)(value2), (uint64_t)(argument1 + 0x7df8));
      if (value1 != 0) {
        return;
      }
      FUN_141a2ba50((uint64_t)(argument1), (uint64_t)("Structure \'%s\' already has a different definition."), (uint64_t)(*(uint64_t *)(argument1 + 0x7e10)));
    }
    value1 = (int)FUN_141a0e150((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
    if (value1 == 0) {
      FUN_141a2ba30((uint64_t)(argument1), (uint64_t)("Cannot define another structure in this VM: too many structure prototypes."));
    }
    FUN_141a0df50((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument1 + 0x7df8));
  }
  return;
}
}   // namespace f4m_141a260d0

// @f4 0x141a26190
namespace f4m_141a26190 {
extern char DAT_142df8680[];

void* FUN_141a0dea0(void* object);
void FUN_141a2ba50(void* self, const char* name, void* arg);

struct LoaderObject_141a26190
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;            
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;         
    char unk2c[0x92ec];
    void* unk9318;          
};

void FUN_141a26190(LoaderObject_141a26190* self, void* arg)
{
    if (self->unk28 == 0)
        return;

    void* result = FUN_141a0dea0(self->unk10);
    if (result == 0)
        FUN_141a2ba50(self, DAT_142df8680, arg);

    self->unk9318 = result;
}
}   // namespace f4m_141a26190

// @f4 0x141a261f0
namespace f4m_141a261f0 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onMkStructEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a261f0
void hkbInternal::hks::CodeGenerator::onMkStructEnd()
{
}
}   // namespace f4m_141a261f0

// @f4 0x141a26200
namespace f4m_141a26200 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class InternString;
        class StructProto;

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            class iterator
            {
            public:
                T* get() const { return m_ptr; }

                T* next()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data + (N - 1))
                        {
                            m_node = m_node->m_next;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data;
                                ++m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            ++m_ptr;
                            ++m_index;
                        }
                        if (m_ptr == m_vector->m_end)
                            m_ptr = 0;
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getStartIterator();
            T& increment();

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        template <typename T, int N, int M>
        typename HksDynamicVector<T, N, M>::iterator HksDynamicVector<T, N, M>::getStartIterator()
        {
            iterator it;
            it.m_vector = this;
            if (m_top)
            {
                it.m_node = m_head;
                it.m_ptr = m_head->m_data;
                it.m_index = 0;
            }
            else
            {
                it.m_node = 0;
                it.m_ptr = 0;
                it.m_index = 0;
            }
            return it;
        }

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum ExpressionKind
            {
                EXP_VOID = 0,
                EXP_LOCAL = 6
            };

            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class UpvalueDescription
            {
            public:
                UpvalueDescription(InternString* name, int index, int isLocal)
                    : m_name(name), m_index(index), m_isLocal(isLocal)
                {
                }

                InternString* m_name;
                int m_index;
                int m_isLocal;
            };

            class FunctionGenerationState
            {
            public:
                unsigned int resolveUpvalue(InternString* name, ExpDescription& exp);

                char m_header[0xe90];
                HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
            };
        };

        // src: PC_PDB_2019 0x141a26200
        unsigned int CodeGenerator::FunctionGenerationState::resolveUpvalue(InternString* name, ExpDescription& exp)
        {
            HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = m_upvalues.getStartIterator();
            for (UpvalueDescription* up = it.get(); up; up = it.next())
            {
                if (up->m_isLocal == (exp.m_kind == EXP_LOCAL) && up->m_index == exp.m_data.m_s.m_info)
                    return it.m_index;
            }
            new (m_upvalues.m_end) UpvalueDescription(name, exp.m_data.m_s.m_info, exp.m_kind == EXP_LOCAL);
            m_upvalues.increment();
            return m_upvalues.m_size - 1;
        }
    }
}
}   // namespace f4m_141a26200

// @f4 0x141a26430
namespace f4m_141a26430 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
class InternString;

struct Method
{
    struct LocalInfo
    {
        InternString* name;
        int start_pc;
        int end_pc;
    };
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

template <typename T, int N, int M>
struct HksDynamicVector
{
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    uint32_t m_size;
    uint32_t m_storageSize;

    T& operator[](unsigned int index)
    {
        unsigned int nodeIndex = index >> 4;
        unsigned int offset = index & 0xf;
        if ((m_size >> 4) == nodeIndex)
        {
            return m_currentNode->begin[offset];
        }
        else
        {
            HksDynamicVectorNode<T, N, M>* node = m_firstNode;
            for (unsigned int i = 0; i < nodeIndex; ++i)
            {
                node = node->next;
            }
            return node->begin[offset];
        }
    }
};

struct Block64
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
};

struct Block512
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
    Block64 b4;
    Block64 b5;
    Block64 b6;
    Block64 b7;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        Block512 blk000;
        Block512 blk200;
        Block512 blk400;
        Block512 blk600;
        Block512 blk800;
        Block512 blka00;
        Block64 blkc00;
        Block64 blkc40;
        Block64 blkc80;
        uint64_t unkcc0;
        uint64_t unkcc8;
        uint64_t unkcd0;
        HksDynamicVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;

        int findLocalVar(InternString* name);
    };
};

// src: PC_PDB_2019 0x141a26430
int CodeGenerator::FunctionGenerationState::findLocalVar(InternString* name)
{
    for (int i = static_cast<int>(m_numActiveLocals) - 1; i >= 0; --i)
    {
        unsigned short localIdx = m_localVars[static_cast<unsigned int>(i)];
        if (m_localVarsDebugInfo[localIdx].name == name)
        {
            return i;
        }
    }
    return -1;
}
}
}
}   // namespace f4m_141a26430

// @f4 0x141a26500
namespace f4m_141a26500 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    uint8_t unk00[0x10];
};

typedef uint32_t hksInstruction;

namespace hks {

struct HashTable;
struct InternString;

struct Method {
    struct LocalInfo {
        uint8_t unk00[0x10];
    };
};

template <typename T, int StackSize, int Scale>
class HksDynamicVector {
public:
    struct Node {
        uint64_t m_bufferStorage[(sizeof(T) * StackSize + sizeof(uint64_t) - 1) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;

        __forceinline Node()
            : m_buffer(reinterpret_cast<T*>(m_bufferStorage)), m_nextNode(0), m_prevNode(0) {}
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    __forceinline HksDynamicVector(lua_State* s)
        : m_state(s),
          m_stackNode(),
          m_firstNode(0),
          m_currentNode(0),
          m_bufferCurrentPlace(0),
          m_bufferNextPlace(0),
          m_size(0),
          m_storageSize(0) {
        m_firstNode = &m_stackNode;
        m_currentNode = &m_stackNode;
        m_bufferNextPlace = m_firstNode->m_buffer;
        m_storageSize = StackSize;
    }
};

template <typename T, int StackSize, int Scale>
class HksDynamicDestructVector : public HksDynamicVector<T, StackSize, Scale> {
public:
    __forceinline HksDynamicDestructVector(lua_State* s)
        : HksDynamicVector<T, StackSize, Scale>(s) {}
};

class CodeGenerator {
public:
    struct BlockState {
        uint8_t unk00[0x10];
    };
    struct UpvalueDescription {
        uint8_t unk00[0x10];
    };
    struct ExpDescription {
        uint8_t unk00[0x70];
    };
    struct LoopState {
        uint8_t unk00[0x18];
    };

    class FunctionGenerationState {
    public:
        struct TypeInfo {
            uint8_t unk00[0x18];
        };
        struct ExpListEntry {
            uint8_t unk00[0x158];
        };

        lua_State* m_state;
        Method* m_method;
        HashTable* m_constantsHash;
        HksDynamicVector<HksObject, 32, 2> m_constants;
        HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
        HksDynamicVector<hksInstruction, 256, 2> m_instructions;
        HksDynamicVector<unsigned int, 256, 2> m_debugLineNumbers;
        InternString* m_name;
        int m_listJpc;
        unsigned int m_firstFreeReg;
        unsigned int m_maxStackSize;
        HksDynamicVector<Method*, 8, 2> m_childMethods;
        HksDynamicDestructVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;
        HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
        unsigned char m_flags;
        unsigned int m_lineDefined;
        unsigned int m_numParams;
        unsigned int m_lastLineDefined;
        unsigned int m_forIteratorsCount;
        int m_lastJumpTarget;
        HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
        HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
        HksDynamicDestructVector<ExpDescription, 8, 2> m_expressionStack;
        HksDynamicDestructVector<LoopState, 4, 2> m_loopStack;
        unsigned int m_localsLHSCount;
        CodeGenerator* m_owner;
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;

        FunctionGenerationState(lua_State* s, CodeGenerator* codeGen, InternString* name);
    };
};

// src: PC_PDB_2019 0x141a26500
CodeGenerator::FunctionGenerationState::FunctionGenerationState(
    lua_State* s, CodeGenerator* codeGen, InternString* name)
    : m_state(s),
      m_method(0),
      m_constantsHash(0),
      m_constants(m_state),
      m_localBlocks(m_state),
      m_instructions(m_state),
      m_debugLineNumbers(m_state),
      m_name(name),
      m_listJpc(-1),
      m_firstFreeReg(0),
      m_maxStackSize(2),
      m_childMethods(m_state),
      m_localVarsDebugInfo(m_state),
      m_localVars(m_state),
      m_numActiveLocals(0),
      m_upvalues(m_state),
      m_flags(0),
      m_lineDefined(0),
      m_numParams(0),
      m_lastLineDefined(0),
      m_forIteratorsCount(0),
      m_lastJumpTarget(-1),
      m_localVarsTyping(m_state),
      m_assignLHS(m_state),
      m_expressionStack(m_state),
      m_loopStack(m_state),
      m_owner(codeGen),
      m_expListStack(m_state),
      m_assignmentLHSTypes(m_state) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a26500

// @f4 0x141a26bd0
namespace f4m_141a26bd0 {
// src: PC_PDB_2019 0x141a26bd0
struct HashTable;
struct lua_State {
  char pad0[0x18]; char callStack[0x30];
  char* top; char* base; char* limit;
};
void FUN_141a076a0(void* callStack, lua_State* L, int n);
void FUN_141a03880(lua_State* L, int narr, int nrec);
HashTable* FUN_141a51170(char* obj);
struct FunctionGenerationState {
  lua_State* m_state;
  void* m_method;
  HashTable* m_constantsHash;
  void pushConstantsHash();
};
void FUN_141a26bd0(FunctionGenerationState* self)
{
  lua_State* L = self->m_state;
  if (L->top + 0x10 > L->limit)
    FUN_141a076a0(&L->callStack, L, 1);
  FUN_141a03880(self->m_state, 0, 16);
  L = self->m_state;
  char* p = L->top - 0x10;
  if (p < L->base)
    self->m_constantsHash = 0;
  else
    self->m_constantsHash = FUN_141a51170(p);
}
}   // namespace f4m_141a26bd0

// @f4 0x141a26c40
namespace f4m_141a26c40 {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t unk04;
        void*    v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
        HksObject* alloc_top;
        HksObject* bottom;
    };

    struct lua_State
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        ApiStack m_apistack;
    };

    namespace hks
    {
        struct Method;
        struct HashTable;

        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                void popConstantsHash();

                lua_State* m_state;
                Method*    m_method;
                HashTable* m_constantsHash;
            };
        };

        // The constants hash table sits on the top of the API stack; drop it.
        // src: PC_PDB_2019 0x141a26c40
        void CodeGenerator::FunctionGenerationState::popConstantsHash()
        {
            --m_state->m_apistack.top;
        }
    }
}
}   // namespace f4m_141a26c40

// @f4 0x141a26c50
namespace f4m_141a26c50 {
extern uint64_t FUN_141a26c70(void);

int64_t FUN_141a26c50(void)
{
  int64_t value1;

  value1 = FUN_141a26c70();
  return value1 + 0x1340;
}
}   // namespace f4m_141a26c50

// @f4 0x141a26c70
namespace f4m_141a26c70 {
struct Object;

struct Object
{
    uint8_t pad0[0x7dd0];
    void* m7dd0; // +0x7dd0
};


void* FUN_141a26c70(Object* apArg1)
{
    return apArg1->m7dd0;
}
}   // namespace f4m_141a26c70

// @f4 0x141a26c80
namespace f4m_141a26c80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x7dd0];
    Object2* m7dd0; // +0x7dd0
};

struct Object2
{
    uint8_t pad0[0x390];
    void* m390; // +0x390
};


void* FUN_141a26c80(Object* apArg1)
{
    return apArg1->m7dd0->m390;
}
}   // namespace f4m_141a26c80

// @f4 0x141a26ca0
namespace f4m_141a26ca0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Method;
        struct HashTable;

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
            };

            // Chunks hold N items; the last chunk is reached directly.
            T& operator[](unsigned index) const
            {
                unsigned chunkIndex = index / N;
                unsigned itemIndex = index % N;
                if ((m_lastIndex / N) == chunkIndex)
                {
                    return m_tail->m_items[itemIndex];
                }
                Chunk* chunk = m_head;
                for (unsigned i = 0; i < chunkIndex; ++i)
                {
                    chunk = chunk->m_next;
                }
                return chunk->m_items[itemIndex];
            }

            Chunk    m_firstChunk;
            uint64_t unk410;
            uint64_t unk418;
            Chunk*   m_head;
            Chunk*   m_tail;
            uint64_t unk430;
            uint64_t unk438;
            unsigned m_lastIndex;
        };

        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                lua_State* m_state;
                Method*    m_method;
                HashTable* m_constantsHash;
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
                uint64_t unk1F8;
                uint64_t unk200;
                uint64_t unk208;
                uint64_t unk210;
                uint64_t unk218;
                uint64_t unk220;
                uint64_t unk228;
                uint64_t unk230;
                uint64_t unk238;
                uint64_t unk240;
                uint64_t unk248;
                uint64_t unk250;
                uint64_t unk258;
                uint64_t unk260;
                uint64_t unk268;
                uint64_t unk270;
                uint64_t unk278;
                uint64_t unk280;
                uint64_t unk288;
                uint64_t unk290;
                uint64_t unk298;
                uint64_t unk2A0;
                uint64_t unk2A8;
                uint64_t unk2B0;
                uint64_t unk2B8;
                uint64_t unk2C0;
                uint64_t unk2C8;
                uint64_t unk2D0;
                uint64_t unk2D8;
                uint64_t unk2E0;
                uint64_t unk2E8;
                uint64_t unk2F0;
                uint64_t unk2F8;
                uint64_t unk300;
                uint64_t unk308;
                uint64_t unk310;
                uint64_t unk318;
                uint64_t unk320;
                uint64_t unk328;
                uint64_t unk330;
                uint64_t unk338;
                uint64_t unk340;
                uint64_t unk348;
                uint64_t unk350;
                uint64_t unk358;
                uint64_t unk360;
                uint64_t unk368;
                uint64_t unk370;
                uint64_t unk378;
                uint64_t unk380;
                uint64_t unk388;
                uint64_t unk390;
                uint64_t unk398;
                uint64_t unk3A0;
                HksDynamicVector<unsigned int, 256, 2> m_instructions;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int& getTopFunInst(unsigned int index) const;
        };

        // src: PC_PDB_2019 0x141a26ca0
        unsigned int& CodeGenerator::getTopFunInst(unsigned int index) const
        {
            return getTopFun().m_instructions[index];
        }
    }
}
}   // namespace f4m_141a26ca0

// @f4 0x141a26d20
namespace f4m_141a26d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object* FUN_141a26c50();

void* FUN_141a26d20()
{
    return FUN_141a26c50()->m3b0;
}
}   // namespace f4m_141a26d20

// @f4 0x141a26d40
namespace f4m_141a26d40 {
struct Target_141a297f0;

struct Owner_141a26d40;

struct Object_141a26d40 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;
    uint16_t unk0c;
};
Target_141a297f0* FUN_141a26c70(Target_141a297f0*);
Object_141a26d40* FUN_141a54a10(void* array);

void FUN_141a26d40(void* owner, uint32_t value)
{
    Object_141a26d40* entry = FUN_141a54a10((uint8_t*)FUN_141a26c70((Target_141a297f0*)owner) + 0x260);
    if (entry)
    {
        uint16_t field = *(uint16_t*)((uint8_t*)FUN_141a26c70((Target_141a297f0*)owner) + 0xe88);
        entry->unk00 = 0xffffffff;
        entry->unk04 = 0;
        entry->unk0c = field;
        entry->value = value;
    }
}
}   // namespace f4m_141a26d40

// @f4 0x141a26db0
namespace f4m_141a26db0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            unsigned int size() const { return m_size; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void removeBlockVars(unsigned int topRegister);
        };

        // src: PC_PDB_2019 0x141a26db0
        void CodeGenerator::removeBlockVars(unsigned int topRegister)
        {
            for (int i = getTopFun().m_numActiveLocals - topRegister - 1; i >= 0; --i)
            {
                const int pc = getTopFun().m_code.size();
                getTopFun().m_localInfos[getTopFun().m_activeLocals[topRegister + i]].m_endpc = pc;
            }
            getTopFun().m_numActiveLocals = topRegister;
        }
    }
}
}   // namespace f4m_141a26db0

// @f4 0x141a26ee0
namespace f4m_141a26ee0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x260];
    unsigned char m260; // +0x260
    uint8_t pad261[0x12f];
    Object2* m390; // +0x390
    uint8_t pad398[0x8ac];
    int mc44; // +0xc44
    uint8_t padc48[0x240];
    int me88; // +0xe88
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    uint8_t pad8[0x4];
    unsigned short mc; // +0xc
};

Object* FUN_141a26c70(void*);
void* FUN_141a26db0(void*, int);
void* FUN_141a26f80(void*, int, int, int, int);
void FUN_141a2b7e0(void*, int);
void* FUN_141a4db60(void*);

struct CodeGenerator
{
    void leaveBlock();
};

// src: PC_PDB_2019 0x141a26ee0
void CodeGenerator::leaveBlock()
{
    Object* result = (Object*)FUN_141a26c70(this);
    Object2* value2 = result->m390;
    FUN_141a4db60(&result->m260);
    FUN_141a26db0(this, value2->mc);
    if (value2->m4 != 0)
    {
        FUN_141a26f80(this, 0 + 0x41, value2->mc, 0, 0);
    }
    Object* result5 = (Object*)FUN_141a26c70(this);
    Object* result6 = (Object*)FUN_141a26c70(this);
    result6->mc44 = result5->me88;
    FUN_141a2b7e0(this, value2->m0);
}
}   // namespace f4m_141a26ee0

// @f4 0x141a26f80
namespace f4m_141a26f80 {
// src: PC_PDB_2019 0x141a26f80
class CompilerStateInterface {
public:
  virtual unsigned int VSlot0();
  virtual unsigned int VSlot1();
  virtual unsigned int VSlot2();
  virtual unsigned int VSlot3();
  virtual unsigned int VSlot4();
  virtual unsigned int GetLine();
};
struct CodeGenerator { char pad[0x20]; CompilerStateInterface* m_stateInterface; };
unsigned int FUN_141a27220(CodeGenerator* cg, unsigned int instr, unsigned int line);
unsigned int FUN_141a26f80(CodeGenerator* self, unsigned int op, unsigned int a, unsigned int b, unsigned int c)
{
  unsigned int instr = (unsigned int)((((unsigned long long)c << 8) & 0x1ff00u) | (((unsigned long long)op << 25) & 0xfe000000u) | (((unsigned long long)b << 17) & 0x3fe0000u) | (a & 0xffu));
  return FUN_141a27220(self, instr, self->m_stateInterface->GetLine());
}
}   // namespace f4m_141a26f80
