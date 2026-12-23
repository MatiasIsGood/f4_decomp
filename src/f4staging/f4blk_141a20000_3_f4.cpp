// src/f4staging/f4blk_141a20000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141a23b80
namespace f4m_141a23b80 {

namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct StructProto;

enum HksObjectType
{
    TNONE = -1
};

template <class T, int N, int GROWTH>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(HksDynamicVector* container, Node* node, T* pos, unsigned int index)
            : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
        {
        }

        bool isValid() const { return m_iterPos != 0; }
        T* operator->() const { return m_iterPos; }
        T& operator*() const { return *m_iterPos; }

        iterator& operator++()
        {
            if (m_iterPos == m_iterNode->m_buffer + (N - 1))
            {
                m_iterNode = m_iterNode->m_nextNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer;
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
            }

            ++m_index;
            if (m_iterPos == m_container->m_bufferNextPlace)
                m_iterPos = 0;
            return *this;
        }

        iterator& operator--()
        {
            if (m_iterPos == 0)
                return *this;

            if (m_iterPos == m_iterNode->m_buffer)
            {
                m_iterNode = m_iterNode->m_prevNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer + (N - 1);
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                    return *this;
                }
            }
            else
            {
                --m_iterPos;
            }
            --m_index;
            return *this;
        }

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };

    iterator beginForward()
    {
        return iterator(this, m_firstNode, m_firstNode->m_buffer, 0);
    }

    iterator beginReverse()
    {
        iterator it(this, m_currentNode, m_bufferNextPlace, m_size);
        --it;
        return iterator(it);
    }

    T& increment();

    void push_back(const T& item)
    {
        *m_bufferNextPlace = item;
        increment();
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

template <class T, int N, int GROWTH>
class HksDynamicDestructVector : public HksDynamicVector<T, N, GROWTH>
{
public:
    ~HksDynamicDestructVector();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isStaticType;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* state);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };

        bool hasTypeConstraints()
        {
            if (!m_assignmentLHSTypes.m_bufferCurrentPlace)
                return false;
            HksDynamicVector<TypeInfo, 4, 2>::iterator it = m_assignmentLHSTypes.beginForward();
            for (; it.isValid(); ++it)
                if (it->m_type != TNONE)
                    return true;
            return false;
        }

        lua_State* m_state;
        void* m_method;
        void* m_constantsHash;
        unsigned __int8 m_layout[0x17c0 - 0x18];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;
    };

    virtual void onLocalDefAssignmentStart();

    unsigned __int8 m_basePad[8];
    lua_State* m_state;

protected:
    FunctionGenerationState& getTopFun() const;
};

// src: PC_PDB_2019 0x141a23b80
void CodeGenerator::onLocalDefAssignmentStart()
{
    FunctionGenerationState* TopFun = &getTopFun();

    FunctionGenerationState::ExpListEntry* entry = &TopFun->m_expListStack.increment();
    if (entry != 0)
        new (entry) FunctionGenerationState::ExpListEntry(m_state);

    HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>& types = TopFun->m_assignmentLHSTypes;
    if (TopFun->hasTypeConstraints())
    {
        FunctionGenerationState::ExpListEntry& currentEntry = *TopFun->m_expListStack.m_bufferCurrentPlace;
        if (types.m_bufferCurrentPlace != 0)
        {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>::iterator typeIt = types.beginReverse();
            while (typeIt.isValid())
            {
                currentEntry.m_typeConstraints.push_back(*typeIt);
                --typeIt;
            }
        }
        currentEntry.m_hasTypeConstraints = 1;
    }
}

} // namespace hks
} // namespace hkbInternal

}   // namespace f4m_141a23b80
