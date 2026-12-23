// src/f4staging/f4blk_1418e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1418e4030
namespace f4m_1418e4030 {
// addr: 0x1418e4030

template <class T>
class hkArray_1418e4030 {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind_1418e4030 {
public:
    void FUN_1418e4030(int r1, int r2);
    hkArray_1418e4030<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind_1418e4030::FUN_1418e4030(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace f4m_1418e4030

// @f4 0x1418e40a0
namespace f4m_1418e40a0 {
struct IntArrayHolder_1418e40a0 {
    int* data;
};

struct IntSource_1418e40a0 {
    IntArrayHolder_1418e40a0* holder;
};

struct IntTarget_1418e40a0 {
    uint32_t unk00;
    uint32_t unk04;
    int count;
    int unk0c;
};

void FUN_1418e38f0(IntTarget_1418e40a0* target, int index, int value);

void FUN_1418e40a0(IntTarget_1418e40a0* target, IntSource_1418e40a0* source)
{
    target->unk0c = 0;
    for (int i = 0; i < target->count; ++i) {
        int value = source->holder->data[i];
        if (value >= 0)
            FUN_1418e38f0(target, i, value);
    }
}
}   // namespace f4m_1418e40a0

// @f4 0x1418e4110
namespace f4m_1418e4110 {
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int collapseTree();

    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    unsigned int m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e4110
int hkUnionFind::collapseTree()
{
    if (m_isCollapsed)
    {
        return m_numRoots;
    }

    int numRoots = m_numNodes;
    int* p = m_parents.begin();
    int* end = p + numRoots;
    for (; p != end; ++p)
    {
        if (*p >= 0)
        {
            --numRoots;
            while (m_parents[*p] >= 0)
            {
                *p = m_parents[*p];
            }
        }
    }

    m_isCollapsed = 1;
    m_numRoots = numRoots;
    return numRoots;
}
}   // namespace f4m_1418e4110

// @f4 0x1418e42a0
namespace f4m_1418e42a0 {
// addr: 0x1418e4030

template <class T>
class hkArray_1418e4030 {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind_1418e4030 {
public:
    void FUN_1418e42a0(int r1, int r2);
    hkArray_1418e4030<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind_1418e4030::FUN_1418e42a0(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace f4m_1418e42a0

// @f4 0x1418e4300
namespace f4m_1418e4300 {
struct HashSlot;
struct HashTable;

struct HashSlot_1418e4300
{
    uint32_t value;
};

struct HashTable_1418e4300
{
    int unk00;
    int unk04;
    uint32_t unk08;
    uint32_t count;
};

extern char DAT_14382a4d0;
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_1418e4300* FUN_1418e4300(HashTable_1418e4300* table, HashSlot_1418e4300* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        int newCapacity = capacity;
        void* key = &DAT_14382a4d0;
        if (capacity < doubled)
            newCapacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, newCapacity, 4);
        if (slot->value != 0)
            return slot;
    }
    else
    {
        slot->value = 0;
    }
    table->unk08 = capacity;
    return slot;
}
}   // namespace f4m_1418e4300

// @f4 0x1418e4380
namespace f4m_1418e4380 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum value) : m_enum(value) {}
    bool operator!=(hkResultEnum value) const { return m_enum != value; }

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

// The temporary-allocation allocator (hkContainerTempAllocator's shared instance).
extern hkMemoryAllocator DAT_14382a4c8;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeOfElement);
};

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult trySetSize(int size);

    // Grows the storage (at least doubling it) when it cannot hold the given number of elements.
    hkResult EnsureCapacity(int required)
    {
        int capacity = this->getCapacity();
        if (capacity < required)
        {
            int doubled = capacity * 2;
            int newCapacity = required < doubled ? doubled : required;
            return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }
};

// src: PC_PDB_2019 0x1418e4380
template <>
hkResult hkArray<int, hkContainerTempAllocator>::trySetSize(int size)
{
    hkResult result = EnsureCapacity(size);
    if (result.m_enum == HK_SUCCESS)
        m_size = size;
    return result;
}
}   // namespace f4m_1418e4380

// @f4 0x1418e4400
namespace f4m_1418e4400 {
struct Output_1418e4400
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t flags;      
    uint64_t unk10;      
    uint32_t unk18;      
    uint32_t unk1c;      
};

struct Source_1418e4400
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint64_t unk10;      
    uint32_t unk18;      
    uint32_t unk1c;      
};

void FUN_1418e5100(Output_1418e4400* output, uint64_t value, uint32_t zero, uint64_t first, uint32_t count);

Output_1418e4400* FUN_1418e4400(Output_1418e4400* output, Source_1418e4400* source)
{
    output->flags = 0x80000000;
    memset(output, 0, 8);
    output->unk08 = 0;

    uint64_t value = source->unk10;
    output->unk10 = value;

    uint32_t count = source->unk08;
    uint64_t first = source->unk00;
    FUN_1418e5100(output, value, 0, first, count);

    output->unk18 = source->unk18;
    output->unk1c = source->unk1c;
    return output;
}
}   // namespace f4m_1418e4400

// @f4 0x1418e4460
namespace f4m_1418e4460 {
class hkMemoryAllocator;

namespace hkStackTracer
{
class CallTree
{
 public:
    struct Node
    {
        uint64_t data[3];
    };

    void operator=(CallTree const& rhs);

 private:
    Node* m_nodes;
    int m_count;
    int m_capacity;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;
};
}

extern "C" void FUN_1418e5100(hkStackTracer::CallTree* tree, hkMemoryAllocator& allocator, int index, const hkStackTracer::CallTree::Node* nodes, int count);

// src: PC_PDB_2019 0x1418e4460
void hkStackTracer::CallTree::operator=(CallTree const& rhs)
{
    hkMemoryAllocator* allocator = m_allocator;
    int capacity = m_capacity;
    m_count = 0;
    if (capacity >= 0) {
        void** vtable = *(void***)allocator;
        Node* nodes = m_nodes;
        int size = (capacity & 0x3fffffff) * 24;
        ((void (__fastcall *)(hkMemoryAllocator*, Node*, int))vtable[4])(allocator, nodes, size);
    }
    m_nodes = 0;
    m_capacity = (int)0x80000000;
    m_allocator = rhs.m_allocator;
    int count = rhs.m_count;
    Node* rhsNodes = rhs.m_nodes;
    FUN_1418e5100(this, *m_allocator, 0, rhsNodes, count);
    m_rootNode = rhs.m_rootNode;
    m_firstFreeNode = rhs.m_firstFreeNode;
}
}   // namespace f4m_1418e4460

// @f4 0x1418e44f0
namespace f4m_1418e44f0 {
void FUN_1418e4500();

void FUN_1418e44f0(void)
{
    FUN_1418e4500();
    return;
}
}   // namespace f4m_1418e44f0

// @f4 0x1418e4500
namespace f4m_1418e4500 {
class Object_1418e4500 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Object2_1418e4500 {
    void* data;
    uint32_t field08;
    int32_t count;
    Object_1418e4500* allocator;
    uint64_t field18;
};

void FUN_1418e4500(Object2_1418e4500* buffer)
{
    Object_1418e4500* allocator = buffer->allocator;
    if (allocator != 0)
    {
        int32_t count = buffer->count;
        buffer->field08 = 0;
        if (count >= 0)
        {
            uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
            allocator->unk20(buffer->data, bytes);
        }
        buffer->data = 0;
        buffer->count = static_cast<int32_t>(0x80000000u);
        buffer->allocator = 0;
        buffer->field18 = 0xffffffffffffffffull;
    }
}
}   // namespace f4m_1418e4500

// @f4 0x1418e4570
namespace f4m_1418e4570 {
int FUN_1418e4d50(void* buffer, char* data, int size, int flags);
int FUN_1418e45d0(void* destination, const char* source, int maxLength);

int FUN_1418e4570(void* destination, void* source)
{
    char data[0x400];

    int length = FUN_1418e4d50(source, data, 0x80, 0);
    if (length > 0) {
        return FUN_1418e45d0(destination, data + 8, length - 1);
    }
    return -1;
}
}   // namespace f4m_1418e4570

// @f4 0x1418e45d0
namespace f4m_1418e45d0 {
typedef uint64_t hkUlong;

class hkMemoryAllocator;

template<typename T>
class hkArrayBase
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            hkUlong m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

        int insertCallStack(const hkUlong* addrs, int numAddrs);

    protected:
        int getFreeNode();

    public:
        hkArrayBase<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;
    };
};

// Adds a call stack (outermost frame last in addrs) to the tree and returns its leaf node.
// src: PC_PDB_2019 0x1418e45d0
int hkStackTracer::CallTree::insertCallStack(const hkUlong* addrs, int numAddrs)
{
    if (m_rootNode == -1)
        m_rootNode = getFreeNode();

    int parent = m_rootNode;
    for (int i = numAddrs - 1; i >= 0; i--)
    {
        const hkUlong addr = addrs[i];
        int child = -1;
        for (int c = m_nodes[parent].m_firstChild; c > 0; c = m_nodes[c].m_next)
        {
            if (m_nodes[c].m_value == addr)
            {
                child = c;
                break;
            }
        }
        if (child == -1)
        {
            child = getFreeNode();
            Node& node = m_nodes[child];
            node.m_value = addr;
            node.m_parent = parent;
            node.m_firstChild = -1;
            node.m_next = m_nodes[parent].m_firstChild;
            m_nodes[parent].m_firstChild = child;
        }
        parent = child;
    }
    m_nodes[parent].m_usageCount++;
    return parent;
}
}   // namespace f4m_1418e45d0

// @f4 0x1418e46e0
namespace f4m_1418e46e0 {
namespace hkStackTracer
{

// src: PC_PDB_2019 (hkStackTracer::CallTree)
class CallTree
{
public:
    struct Node
    {
        unsigned __int64 m_value;
        int m_parent;
        int m_firstChild;
        int m_next;
        int m_usageCount;
    };

    int getCallStack(int id, unsigned __int64* addrs, int maxAddrs) const;

    hkArrayBase<Node> m_nodes;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;
};

// src: PC_PDB_2019 0x1418e46e0
int CallTree::getCallStack(int id, unsigned __int64* addrs, int maxAddrs) const
{
    int i = 0;
    int cur = id;
    for (; i < maxAddrs && cur > 0; ++i)
    {
        addrs[i] = m_nodes[cur].m_value;
        cur = m_nodes[cur].m_parent;
    }
    return i;
}

}
}   // namespace f4m_1418e46e0

// @f4 0x1418e4740
namespace f4m_1418e4740 {
int FUN_1418e4740(int64_t *argument1,int argument2)
{
  int value1;

  value1 = 0;
  if (0 < argument2) {
    do {
      value1 = value1 + 1;
      argument2 = *(int *)(*argument1 + 8 + (int64_t)argument2 * 0x18);
    } while (0 < argument2);
  }
  return value1;
}
}   // namespace f4m_1418e4740

// @f4 0x1418e4770
namespace f4m_1418e4770 {
class hkMemoryAllocator { public: virtual void v0(); };
struct hkContainerHeapAllocator : hkMemoryAllocator {};

struct hkResult { int m_enum; hkResult() : m_enum(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

extern hkContainerHeapAllocator DAT_14382a4d0;

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n)
        {
            int grown = cap * 2;
            hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, sizeof(T));
        }
        m_size = n;
    }
    T& operator[](int i) { return m_data[i]; }
};

template <class T, class A>
struct hkArray : hkArrayBase<T>
{
};

namespace hkStackTracer {
class CallTree
{
public:
    struct Node
    {
        unsigned __int64 m_value;
        int m_parent;
        int m_children;
        int m_pad[2];
    };
    hkArrayBase<Node> m_nodes;
    hkMemoryAllocator* m_allocator;
    int m_rootNode;
    int m_firstFreeNode;

    void getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator>& addrs, hkArray<int, hkContainerHeapAllocator>& parents) const;
};

// src: PC_PDB_2019 0x1418e4770
void CallTree::getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator>& addrs, hkArray<int, hkContainerHeapAllocator>& parents) const
{
    int n = m_nodes.m_size;
    addrs._setSize(DAT_14382a4d0, n);
    parents._setSize(DAT_14382a4d0, n);
    if (n != 0)
    {
        addrs[0] = 0;
        parents[0] = -1;
        for (int i = 1; i < n; i++)
        {
            const Node& node = m_nodes.m_data[i];
            addrs[i] = node.m_value;
            parents[i] = node.m_parent;
        }
    }
}
}
}   // namespace f4m_1418e4770

// @f4 0x1418e4880
namespace f4m_1418e4880 {
struct hkOstream;

extern "C" {
extern const char DAT_142dd37b0[];
int FUN_1418e46e0(const void*, int, uint64_t*, int);
void FUN_1418e4b60(const void*, const uint64_t*, int, void (__cdecl*)(const char*, void*), void*);
void __cdecl FUN_1418e4ef0(const char*, void*);
void FUN_14174d030(void*, const char*);
}

struct hkStackTracer
{
    struct CallTree
    {
        void FUN_1418e4880(int id, hkOstream& stream) const;
    };
};

void hkStackTracer::CallTree::FUN_1418e4880(int id, hkOstream& stream) const
{
    if (id >= 0)
    {
        uint64_t addrs[16];
        hkStackTracer* tracer = (hkStackTracer*)((uint8_t*)addrs + 0xa8);
        int numAddresses = FUN_1418e46e0(this, id, addrs, 16);
        FUN_1418e4b60(tracer, addrs, numAddresses, FUN_1418e4ef0, &stream);
    }
    else
    {
        FUN_14174d030(&stream, DAT_142dd37b0);
    }
}
}   // namespace f4m_1418e4880

// @f4 0x1418e4980
namespace f4m_1418e4980 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1418e4980(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m18 == -1);
    return apArg2;
}
}   // namespace f4m_1418e4980

// @f4 0x1418e49a0
namespace f4m_1418e49a0 {
typedef uint64_t hkUlong;

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        return m_data[m_size++];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            hkUlong m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

    protected:
        int getFreeNode();

    public:
        hkArrayBase<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;
    };
};

// Takes a node from the free list (or appends one) and resets it.
// src: PC_PDB_2019 0x1418e49a0
int hkStackTracer::CallTree::getFreeNode()
{
    if (m_firstFreeNode != -1)
    {
        const int id = m_firstFreeNode;
        m_firstFreeNode = m_nodes[id].m_next;
        m_nodes[id].m_value = 0;
        m_nodes[id].m_parent = -1;
        m_nodes[id].m_firstChild = -1;
        m_nodes[id].m_next = -1;
        m_nodes[id].m_usageCount = 0;
        return id;
    }
    else
    {
        const int id = m_nodes.getSize();
        m_nodes._expandOne(*m_allocator);
        m_nodes[id].m_value = 0;
        m_nodes[id].m_parent = -1;
        m_nodes[id].m_firstChild = -1;
        m_nodes[id].m_next = -1;
        m_nodes[id].m_usageCount = 0;
        return id;
    }
}
}   // namespace f4m_1418e49a0

// @f4 0x1418e4a80
namespace f4m_1418e4a80 {
class hkMemoryAllocator;

template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T& operator[](int i) { return m_data[i]; }
};

class hkStackTracer
{
public:
    class CallTree
    {
    public:
        struct Node
        {
            uint64_t m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };

        void removeNodeIfUnused(int id);

        hkArray<Node> m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeIndex;
    };
};

// src: PC_PDB_2019 0x1418e4a80
void hkStackTracer::CallTree::removeNodeIfUnused(int id)
{
    Node& node = m_nodes[id];
    if (node.m_usageCount == 0 && node.m_firstChild == -1)
    {
        if (node.m_parent != -1)
        {
            int* link = &m_nodes[node.m_parent].m_firstChild;
            while (*link != id)
            {
                link = &m_nodes[*link].m_next;
            }
            *link = node.m_next;
            removeNodeIfUnused(node.m_parent);
        }
        else
        {
            m_rootNode = -1;
        }
        node.m_next = m_firstFreeIndex;
        m_firstFreeIndex = id;
    }
}
}   // namespace f4m_1418e4a80

// @f4 0x1418e4b20
namespace f4m_1418e4b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd37a8[];

Object* FUN_1418e4b20(Object* apArg1)
{
    apArg1->m0 = DAT_142dd37a8;
    return apArg1;
}
}   // namespace f4m_1418e4b20

// @f4 0x1418e4b40
namespace f4m_1418e4b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd37a8[];

void* FUN_1418e4b40(Object* apArg1)
{
    apArg1->m0 = DAT_142dd37a8;
    return DAT_142dd37a8;
}
}   // namespace f4m_1418e4b40

// @f4 0x1418e4b60
namespace f4m_1418e4b60 {
// Layout of SYMBOL_INFO with the name storage that follows it.  src: PDB 1.10.155
struct SymbolInfo
{
    unsigned long SizeOfStruct;     // 0x00
    unsigned long TypeIndex;        // 0x04
    unsigned __int64 Reserved[2];   // 0x08
    unsigned long Index;            // 0x18
    unsigned long Size;             // 0x1c
    unsigned __int64 ModBase;       // 0x20
    unsigned long Flags;            // 0x28
    unsigned __int64 Value;         // 0x30
    unsigned __int64 Address;       // 0x38
    unsigned long Register;         // 0x40
    unsigned long Scope;            // 0x44
    unsigned long Tag;              // 0x48
    unsigned long NameLen;          // 0x4c
    unsigned long MaxNameLen;       // 0x50
    char Name[1];                   // 0x54
};

struct SymbolInfoPackage
{
    SymbolInfo si;
    char name[2001];
};

// Record filled in by the line lookup.  src: PDB 1.10.155
struct LineInfo
{
    unsigned long SizeOfStruct;     // 0x00
    unsigned char pad0[4];          // 0x04
    unsigned __int64 reserved8;     // 0x08
    unsigned long LineNumber;       // 0x10
    unsigned char pad1[4];          // 0x14
    const char* FileName;           // 0x18
    unsigned __int64 reserved20;    // 0x20
};

// The implementation object owns the two dbghelp entry points.  src: PDB 1.10.155
struct StackTracerImpl
{
    unsigned char pad0[0x60];
    int (*pSymFromAddr)(void*, unsigned __int64, unsigned __int64*, SymbolInfo*);   // 0x60
    unsigned char pad1[0x18];
    int (*pSymGetLineFromAddr64)(void*, unsigned __int64, unsigned __int64*, LineInfo*);  // 0x80
};

extern "C" {
    __declspec(dllimport) void* GetCurrentProcess(void);
    __declspec(dllimport) void OutputDebugStringA(const char* text);
    __declspec(dllimport) int _snprintf(char* buffer, size_t count, const char* format, ...);
}

extern "C" void FUN_1418e52a0(void* impl);  // hkStackTracerImpl::ensureInitialized  // src: PDB 1.10.155

extern StackTracerImpl* DAT_143833a58;  // hkStackTracerImpl* s_impl  // src: PDB 1.10.155
extern bool DAT_145b07bb4;              // bool haveWarned  // src: PDB 1.10.155

class hkStackTracer  // src: PDB 1.10.155
{
public:
    void dumpStackTrace(const unsigned __int64* trace, int maxtrace,
                        void (*pfunc)(const char*, void*), void* context) const;  // src: PC_PDB_2019 0x1418e4b60
};

void hkStackTracer::dumpStackTrace(const unsigned __int64* trace, int maxtrace,
                                   void (*pfunc)(const char*, void*), void* context) const  // src: PC_PDB_2019 0x1418e4b60
{
    FUN_1418e52a0(DAT_143833a58);

    SymbolInfoPackage sym;
    sym.si.SizeOfStruct = sizeof(sym.si);
    sym.si.MaxNameLen = sizeof(sym.name);

    void* const curproc = GetCurrentProcess();

    for (int i = 0; i < maxtrace; ++i)
    {
        const unsigned __int64 symaddress = trace[i];

        unsigned __int64 displacement = 0;
        const int ok_symbol = DAT_143833a58->pSymFromAddr(curproc, symaddress, &displacement, &sym.si);
        if (!ok_symbol)
        {
            if (!DAT_145b07bb4)
            {
                OutputDebugStringA(
                    "**************************************************************\n"
                    "* Cannot find symbol for an address\n"
                    "* Either debug information was not found or your version of\n"
                    "* dbghelp.dll may be too old to understand the debug format.\n"
                    "* For more information, see comments in hkStackTracerWin32.cxx\n"
                    "* G:\\Projects\\rlea-x64_Institute\\Havok\\Source\\Common/Base/System/StackTracer/Impl/hkStackTracerWin32.cxx\n"
                    "**************************************************************");
                DAT_145b07bb4 = true;
            }
            strcpy(sym.si.Name, "(unknown - see comments in hkStackTracerWin32.cxx)");
        }

        LineInfo line;
        memset(&line, 0, sizeof(line));
        line.SizeOfStruct = sizeof(line);

        DAT_143833a58->pSymGetLineFromAddr64(curproc, symaddress, &displacement, &line);

        char traceBuffer[2048];
        _snprintf(traceBuffer, 2048, "%s(%i):'%s'\n", line.FileName, line.LineNumber, sym.si.Name);
        pfunc(traceBuffer, context);
    }
}
}   // namespace f4m_1418e4b60

// @f4 0x1418e4d50
namespace f4m_1418e4d50 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

extern Object* DAT_143833a58;
void FUN_1418e52a0(void*, void*, int, int);

int FUN_1418e4d50(void* apArg1, void* apArg2, int apArg3, int apArg4)
{
    FUN_1418e52a0(DAT_143833a58, apArg2, apArg3, apArg4);
    if (DAT_143833a58->m90 != 0)
    {
        return ((unsigned short (*)(int, int, void*, int))DAT_143833a58->m90)(apArg4, apArg3, apArg2, 0);
    }
    return 0;
}
}   // namespace f4m_1418e4d50

// @f4 0x1418e4dc0
namespace f4m_1418e4dc0 {
struct Manager_1418e4dc0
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
    void (*callback)(void* handle);
};

extern Manager_1418e4dc0* DAT_143833a58;

void FUN_1418e52a0(Manager_1418e4dc0* manager);

void FUN_1418e4dc0()
{
    FUN_1418e52a0(DAT_143833a58);
    Manager_1418e4dc0* manager = DAT_143833a58;
    if (manager->callback != 0)
        manager->callback(GetCurrentProcess());
}
}   // namespace f4m_1418e4dc0

// @f4 0x1418e4e10
namespace f4m_1418e4e10 {
extern void* DAT_143833a58;
void FUN_1416547a0(void*, int, const char*, void*);
void FUN_1418e52a0(void*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall GetModuleFileNameA(int, void*, int);

void FUN_1418e4e10(void* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[1024];
    unsigned char tmp2[1024];
    FUN_1418e52a0(DAT_143833a58, apArg2, apArg3);
    if ((GetModuleFileNameA(0, tmp, 0x400)) != 0)
    {
        FUN_1416547a0(tmp2, 0x400, "Win32 \"%s\"", tmp);
        ((void (*)(void*, void*))apArg2)(tmp2, apArg3);
    }
}
}   // namespace f4m_1418e4e10

// @f4 0x1418e4ed0
namespace f4m_1418e4ed0 {
int FUN_1418e4ed0(int apArg1)
{
    return (apArg1 != 0 ? apArg1 : 0x80000000);
}
}   // namespace f4m_1418e4ed0

// @f4 0x1418e4ef0
namespace f4m_1418e4ef0 {
void FUN_14174d030(void*, void*);

void FUN_1418e4ef0(void* apArg1, void* apArg2)
{
    FUN_14174d030(apArg2, apArg1);
}
}   // namespace f4m_1418e4ef0

// @f4 0x1418e4f00
namespace f4m_1418e4f00 {
namespace hkStackTracer {
struct CallTree {
    // src: PC_PDB_2019 (hkStackTracer::CallTree::Node), 24 bytes
    struct Node {
        uint8_t m_data[24];
    };
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// A Node has a non-trivial construction path.
template <>
struct TraitValue<hkStackTracer::CallTree::Node> {
    enum { value = 1 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1418e4f00
template void hkArrayUtil::construct<hkStackTracer::CallTree::Node>(hkStackTracer::CallTree::Node* t, int n, hkTrait::TraitBool<true>);
}   // namespace f4m_1418e4f00

// @f4 0x1418e4f10
namespace f4m_1418e4f10 {
struct Element_1418e4f10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_1418e4f10(Element_1418e4f10* destination, int32_t count, Element_1418e4f10* source)
{
    for (int32_t i = 0; i < count; ++i)
        destination[i] = source[i];
}
}   // namespace f4m_1418e4f10

// @f4 0x1418e4f50
namespace f4m_1418e4f50 {
void FUN_1418e4f50()
{
}
}   // namespace f4m_1418e4f50

// @f4 0x1418e4f60
namespace f4m_1418e4f60 {
class hkMemoryAllocator;

namespace hkMath {
template <typename T>
void swap(T& x, T& y);
}

// src: PC_PDB_2019 0x1418e4f60
template <>
void hkMath::swap<hkMemoryAllocator*>(hkMemoryAllocator*& x, hkMemoryAllocator*& y) {
    hkMemoryAllocator* a = y;
    hkMemoryAllocator* b = x;
    x = a;
    y = b;
}
}   // namespace f4m_1418e4f60

// @f4 0x1418e4f70
namespace f4m_1418e4f70 {
// src: PC_PDB_2019 0x1418e4f70
// hkStackTracerImpl::hkStackTracerImpl

struct RTL_CRITICAL_SECTION
{
    unsigned char m_data[0x28];
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(RTL_CRITICAL_SECTION* criticalSection);

class hkStackTracerImpl
{
public:
    hkStackTracerImpl();

private:
    RTL_CRITICAL_SECTION m_lock;    // 0x00
    bool m_lockInitialized;         // 0x28
    bool m_needsSymInitialize;      // 0x29
    bool m_initialized;             // 0x2A
};

hkStackTracerImpl::hkStackTracerImpl()
{
    m_needsSymInitialize = true;
    m_initialized = false;
    InitializeCriticalSection(&m_lock);
    m_lockInitialized = true;
}
}   // namespace f4m_1418e4f70

// @f4 0x1418e4fb0
namespace f4m_1418e4fb0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418e4fb0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1418e4fb0
