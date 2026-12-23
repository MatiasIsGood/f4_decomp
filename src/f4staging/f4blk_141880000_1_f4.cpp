// src/f4staging/f4blk_141880000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141881fa0
namespace f4m_141881fa0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;
extern hkMemoryAllocator DAT_14382a4c8;

// The allocators the containers below use (heap and temp).
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
inline void hkConstructWithCopy(T* p, int n, const T& t)
{
    for (int i = 0; i < n; ++i) {
        new (p + i) T(t);
    }
}

template <typename T>
inline void hkConstructWithCopy(T** p, int n, T* const& t)
{
    for (int i = 0; i < n; ++i) {
        p[i] = t;
    }
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(int(0x80000000)) {}
    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & int(0x80000000)) == 0) {
            hkMemoryAllocator& alloc = Allocator::get();
            alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = int(0x80000000);
    }
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int index) { return m_data[index]; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        hkConstructWithCopy(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStringPtr {
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;

class hkbNode {
public:
    virtual void virtual00();
    virtual void virtual01();
    virtual void virtual02();
    virtual void virtual03();
    virtual void virtual04();
    virtual void virtual05();
    virtual void virtual06();
    virtual void virtual07();
    virtual void virtual08();
    virtual void virtual09();
    virtual void virtual10();
    virtual void virtual11();
    virtual void virtual12();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

class hkbBehaviorGraph {
public:
    char pad0[0xc0];
    hkbNode* m_rootGenerator;
};

class hkbCharacter {
public:
    char pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    char pad0[0x60];
};

class hkbUtils {
public:
    struct NodeBehaviorPair {
        hkbNode* m_node;
        const hkbBehaviorGraph* m_behavior;
    };

    static void collectNodesLeafFirst(hkbNode* node, const hkbBehaviorGraph* behavior, int depth,
                                      hkArray<NodeBehaviorPair, hkContainerTempAllocator>& nodesOut);
    static int computeAllNodeValidities(hkbCharacter* character, hkArray<hkbNode*>& validNodesOut,
                                        hkArray<hkbNode*>& invalidNodesOut, hkArray<hkStringPtr>& errorStringsOut);
};

// src: PC_PDB_2019 0x141881fa0
int hkbUtils::computeAllNodeValidities(hkbCharacter* character, hkArray<hkbNode*>& validNodesOut,
                                       hkArray<hkbNode*>& invalidNodesOut, hkArray<hkStringPtr>& errorStringsOut)
{
    hkArray<NodeBehaviorPair, hkContainerTempAllocator> nodes;
    collectNodesLeafFirst(character->m_behaviorGraph->m_rootGenerator, character->m_behaviorGraph, 0, nodes);

    int numInvalid = 0;
    hkbContext context(character, 0, 0);
    const int numNodes = nodes.getSize();
    for (int i = 0; i < numNodes; i++) {
        hkStringPtr errorString;
        if (!nodes[i].m_node->isValid(character, errorString)) {
            invalidNodesOut.pushBack(nodes[i].m_node);
            errorStringsOut.pushBack(errorString);
            numInvalid++;
        } else {
            validNodesOut.pushBack(nodes[i].m_node);
        }
    }
    return numInvalid;
}
}   // namespace f4m_141881fa0
