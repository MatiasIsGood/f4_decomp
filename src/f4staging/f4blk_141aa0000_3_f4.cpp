// src/f4staging/f4blk_141aa0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa3580
namespace f4m_141aa3580 {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_TIMER_DRILL_DOWN,
            NODE_TYPE_SINGLE,
            NODE_TYPE_DIRECTORY
        };

        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p) {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Node));
            }
        }

        Node(Node* parent, const char* name, NodeType type);

        char m_pad00[0x60];
        hkArray<Node*> m_children;   // 60
        char m_pad70[0x10];
        const char* m_name;          // 80
        char m_pad88[0x10];
    };
};

// src: PC_PDB_2019 0x141aa3580
hkMonitorStreamAnalyzer::Node* createNewNode(hkMonitorStreamAnalyzer::Node* root, hkMonitorStreamAnalyzer::Node* parent,
                                             const char* name, hkMonitorStreamAnalyzer::Node::NodeType type, bool wantNodeReuse)
{
    if (name[0] == '/') {
        name++;
        parent = root;
    }

    if (wantNodeReuse) {
        for (int i = 0; parent && name && i < parent->m_children.getSize(); i++) {
            if (parent->m_children[i]->m_name && hkString::strCmp(parent->m_children[i]->m_name, name) == 0) {
                return parent->m_children[i];
            }
        }
    }

    return new hkMonitorStreamAnalyzer::Node(parent, name, type);
}
}   // namespace f4m_141aa3580

// @f4 0x141aa3c40
namespace f4m_141aa3c40 {
class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType;
        Node(Node* parent, const char* name, NodeType type);

        void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }

        // Field names inferred from construction and use. Each node tracks 12 timer totals and counts.
        float values[12];
        int counts[12];
        hkArray<Node*> children;
        hkUint64 uiUnknown70; // meaning unknown
        Node* parent;
        const char* name;
        hkUint32 uiUnknown88; // meaning unknown
        hkUint32 uiUnknown8C; // meaning unknown
        hkEnum<NodeType, hkUint16> type;
    };
};

typedef hkMonitorStreamAnalyzer::Node Node;

// hkFindChildByName
extern "C" Node* FUN_141aa3dd0(Node* parent, const char* name, bool useFirstChild);

// src: PC_PDB_2019 0x141aa3c40
void hkMakeSumRecursive(Node* sum, const Node* tree)
{
    for (int i = 0; i < tree->children.getSize(); ++i)
    {
        const Node* child = tree->children[i];
        Node* total = FUN_141aa3dd0(sum, child->name, false);
        if (!total)
            total = new Node(sum, child->name, child->type);

        for (int j = 0; j < 12; ++j)
        {
            total->values[j] += child->values[j];
            total->counts[j] += child->counts[j];
        }
        hkMakeSumRecursive(total, child);
    }
}
}   // namespace f4m_141aa3c40
