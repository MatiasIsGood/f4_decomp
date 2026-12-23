// src/f4staging/f4blk_141a20000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a262f0
namespace f4m_141a262f0 {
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

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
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

            iterator getEndIterator();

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
        typename HksDynamicVector<T, N, M>::iterator HksDynamicVector<T, N, M>::getEndIterator()
        {
            iterator it;
            it.m_vector = this;
            if (m_top)
            {
                it.m_node = m_current;
                it.m_ptr = m_end;
                it.m_index = m_size;
                it.prev();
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
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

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
                ExpDescription(ExpressionKind kind, int info, HksObjectType type, const StructProto* proto)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(type), m_inferredProto(proto)
                {
                    m_data.m_s.m_info = info;
                }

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

            class BlockState
            {
            public:
                int m_breakList;
                int m_hasUpvalue;
                int m_isBreakable;
                unsigned short m_numActiveLocals;
            };

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    HksObjectType m_type;
                    const StructProto* m_proto;
                    void* m_extra;
                };

                int findLocalVar(InternString* name);
                ExpressionKind resolveVariable(InternString* name, ExpDescription& exp, int isLocal);

                char m_header[0x260];
                HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
                char m_pad3a8[0xf70 - 0x3a8];
                HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
            };
        };

        // src: PC_PDB_2019 0x141a262f0
        CodeGenerator::ExpressionKind CodeGenerator::FunctionGenerationState::resolveVariable(InternString* name, ExpDescription& exp, int isLocal)
        {
            int i = findLocalVar(name);
            if (i >= 0)
            {
                const TypeInfo& type = m_localVarsTyping[i];
                new (&exp) ExpDescription(EXP_LOCAL, i, type.m_type, type.m_proto);
                if (!isLocal)
                {
                    HksDynamicVector<BlockState, 16, 2>::iterator it = m_localBlocks.getEndIterator();
                    BlockState* bl = it.get();
                    while (bl && bl->m_numActiveLocals > i)
                        bl = it.prev();
                    if (bl)
                        bl->m_hasUpvalue = 1;
                }
                return EXP_LOCAL;
            }
            return EXP_VOID;
        }
    }
}
}   // namespace f4m_141a262f0
