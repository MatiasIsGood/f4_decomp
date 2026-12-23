// src/f4staging/f4blk_141a40000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a4a890
namespace f4m_141a4a890 {
// src: PC_PDB_2019 0x141a4a890
// hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::~SimpleList

namespace hkbInternal {
namespace LuaPlus {

// 0x28-byte value; ~LuaObject is the shared symbol at 0x141a15c50.
class LuaObject {
public:
    ~LuaObject();
    unsigned char m_data[0x28];
};

struct KeyValue {
    LuaObject m_key;
    LuaObject m_value;
};

// src: Havok Content Tools 2012.1.0 (list node layout)
struct CNode {
    CNode* m_pNext;
    unsigned char m_pad[0x08];
    KeyValue m_item;
};

} // namespace LuaPlus
} // namespace hkbInternal

struct FUN_141a4a890 {
    hkbInternal::LuaPlus::CNode* m_pHead;
    hkbInternal::LuaPlus::CNode* m_pTail;
    ~FUN_141a4a890();
};

FUN_141a4a890::~FUN_141a4a890()
{
    while (m_pHead) {
        hkbInternal::LuaPlus::CNode* node = m_pHead;
        m_pHead = m_pHead->m_pNext;
        delete node;
    }
    m_pHead = nullptr;
    m_pTail = nullptr;
}
}   // namespace f4m_141a4a890

// @f4 0x141a4a910
namespace f4m_141a4a910 {
// Havok Script LuaPlus list types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a4a910

namespace hkbInternal
{
namespace LuaPlus
{
class LuaObject
{
public:
    ~LuaObject();

private:
    void* m_state; // 0x00
    int m_ref;     // 0x08
    int m_type;    // 0x0c
    void* m_owner; // 0x10
    void* m_meta;  // 0x18
    void* m_next;  // 0x20
};

struct KeyValue
{
    LuaObject m_key;   // 0x00
    LuaObject m_value; // 0x28
};

template <typename T>
class SimpleList
{
public:
    class CNode
    {
    public:
        ~CNode();

        CNode* m_pNext; // 0x00
        CNode* m_pPrev; // 0x08
        T m_element;    // 0x10
    };
};

template <typename T>
SimpleList<T>::CNode::~CNode()
{
}

template class SimpleList<KeyValue>::CNode;
}
}
}   // namespace f4m_141a4a910
