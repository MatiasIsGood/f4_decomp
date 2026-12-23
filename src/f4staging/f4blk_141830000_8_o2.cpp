// src/f4staging/f4blk_141830000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838590
namespace f4m_141838590 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbb78[];
void FUN_1418456f0(void*, void*, void*);

void FUN_141838590(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbb78;
    FUN_1418456f0(apArg2, apArg1, &tmp);
}
}   // namespace f4m_141838590

// @f4 0x1418385d0
namespace f4m_1418385d0 {
// hkcdSimdTree::buildFromAabbs, Havok SimdTree builder entry point.
// src: PC_PDB_2019 0x1418385d0

__declspec(align(16)) struct hkVector4f
{
    float x, y, z, w;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabb16
{
    unsigned short m_min[6];
    unsigned short m_key;
    unsigned short m_max[6];
    unsigned short m_key1;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdSimdTree
{

    struct Node;
    struct BuildContext;

    void buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride);
};

class hkcdSimdTreeUtils
{
public:
    struct Build
    {
        struct IRefit
        {
            virtual void refitBranch(const hkVector4f* leaves, int numLeaves, unsigned int* keys, hkcdSimdTree::Node& node, int level, int numLevels) const = 0;
            virtual void refitNode(const hkVector4f* leaves, int numLeaves, const hkcdSimdTree::Node* nodes, unsigned int* keys, hkcdSimdTree::Node& out) const = 0;
        };

        struct GetLeafAabbFromAabbs16
        {
            hkIntSpaceUtil m_intSpace;
            const hkAabb16* m_aabbs;
            int m_stride;

            GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
                : m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
        };

        template<class T>
        struct RefitT : IRefit
        {
            T m_getLeaf;

            RefitT(const T& getLeaf) : m_getLeaf(getLeaf) {}

            virtual void refitBranch(const hkVector4f*, int, unsigned int*, hkcdSimdTree::Node&, int, int) const;
            virtual void refitNode(const hkVector4f*, int, const hkcdSimdTree::Node*, unsigned int*, hkcdSimdTree::Node&) const;
        };

        static void build(hkcdSimdTree::BuildContext& buildContext, hkcdSimdTree& tree, const IRefit* refit);
    };
};

void hkcdSimdTree::buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
{
    hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16 getLeafAabb(intSpace, aabbs, stride);
    hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> refit(getLeafAabb);
    hkcdSimdTreeUtils::Build::build(buildContext, *this, &refit);
}
}   // namespace f4m_1418385d0

// @f4 0x141838670
namespace f4m_141838670 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbbb8[];
void FUN_1418456f0(void*, void*, void*);

void FUN_141838670(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbbb8;
    FUN_1418456f0(apArg2, apArg1, &tmp);
}
}   // namespace f4m_141838670

// @f4 0x1418386b0
namespace f4m_1418386b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142dcbbd8[];
void FUN_1418456f0(void*, void*, void*);

void FUN_1418386b0(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = DAT_142dcbbd8;
    FUN_1418456f0(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1418386b0

// @f4 0x1418386f0
namespace f4m_1418386f0 {
struct hkcdSimdTreeNode
{
    char pad[0x60];
    uint32_t m_data[4];             // 0x60
};

template <class T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    int countLeaves(int nodeIndex, bool recurse) const;

    hkArray<hkcdSimdTreeNode> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x1418386f0
int hkcdSimdTree::countLeaves(int nodeIndex, bool recurse) const
{
    const hkcdSimdTreeNode& node = m_nodes[nodeIndex];
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        uint32_t child = node.m_data[i];
        if (child & 1)
        {
            count++;
        }
        else if (child && recurse)
        {
            count += countLeaves(child >> 1, true);
        }
    }
    return count;
}
}   // namespace f4m_1418386f0

// @f4 0x141838770
namespace f4m_141838770 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;
class hkContainerHeapAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

namespace hkArrayUtil
{
    hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }

    void _setSize(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::FUN_1414d7140(DAT_14382a4d0, this, newCap, sizeof(T));
        }
    }

    void setSize(int n, const T& fill)
    {
        _setSize(n);
        int old = m_size;
        int diff = n - old;
        T* p = m_data + old;
        for (int i = 0; i < diff; ++i)
            p[i] = fill;
        m_size = n;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkcdSimdTreeNodes { char pad[0x70]; };

int FUN_14183ae30(const hkcdSimdTreeNodes* nodes, int nodeIndex, int* counters);   // hkcdSimdTreeUtils::countLeavesRecurse

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    void countLeaves(hkArray<int>& counters) const;

    hkArray<hkcdSimdTreeNodes> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x141838770
void hkcdSimdTree::countLeaves(hkArray<int>& counters) const
{
    counters.clear();
    int numNodes = m_nodes.m_size;
    counters.setSize(numNodes, 0);
    int* data = counters.begin();
    *data = FUN_14183ae30(m_nodes.m_data, 1, data);
}
}   // namespace f4m_141838770

// @f4 0x141838ac0
namespace f4m_141838ac0 {
struct HashSlot_141837080;
struct HashTable_141837080;

struct State_141838ac0 {
    uint32_t* data;  
    int32_t count;           
    int32_t flags;           
};

struct Owner_141838ac0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    uint64_t unk40;          
    uint64_t unk48;          
    uint64_t unk50;          
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t unk70;          
    uint64_t unk78;          
    uint64_t unk80;          
    uint64_t unk88;          
    uint64_t unk90;          
    uint64_t unk98;          
    uint64_t unka0;          
    uint64_t unka8;          
    uint64_t unkb0;          
    uint64_t unkb8;          
    uint64_t unkc0;          
    uint64_t unkc8;          
    uint64_t unkd0;          
    uint64_t unkd8;          
    uint64_t unke0;          
    uint64_t unke8;          
    uint64_t unkf0;          
    uint64_t unkf8;          
    uint64_t unk100;         
    uint64_t unk108;         
    uint64_t unk110;         
    uint64_t unk118;         
    uint64_t unk120;         
    uint64_t unk128;         
    uint32_t unk130;         
    uint32_t unk134;         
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
    uint64_t unk1a0;         
    uint64_t unk1a8;         
    uint64_t unk1b0;         
    uint64_t unk1b8;         
    uint64_t unk1c0;         
    uint64_t unk1c8;         
    uint64_t unk1d0;         
    uint64_t unk1d8;         
    uint64_t unk1e0;         
    uint64_t unk1e8;         
    uint64_t unk1f0;         
    uint64_t unk1f8;         
    uint64_t unk200;         
    uint64_t unk208;         
    uint64_t unk210;         
    uint64_t unk218;         
    uint64_t unk220;         
    uint64_t unk228;         
    uint64_t unk230;         
    State_141838ac0* state;  
    uint64_t unk240;         
    uint32_t* array;         
    int32_t arrayCount;      
    uint32_t unk254;         
    uint64_t unk258;         
    uint64_t unk260;         
    uint64_t unk268;         
    uint64_t unk270;         
    uint64_t unk278;         
    uint32_t unk280;         
};

extern uint8_t DAT_14382a4d0[];

void FUN_1415df270(Owner_141838ac0* owner);
void FUN_1414d7140(HashSlot_141837080*,void*,HashTable_141837080*,int,int);

void FUN_141838ac0(Owner_141838ac0* owner, bool flag)
{
    FUN_1415df270(owner);

    owner->unk130 = 0;
    State_141838ac0* state = (State_141838ac0 *)(&owner->state);
    state->count = 0;

    int32_t flags = (&state->flags)[0] & 0x3fffffff;
    if (flags < 2) {
        int32_t doubled = flags * 2;
        int32_t count = 2;
        if (doubled > count)
            count = doubled;
        uint32_t local;
        FUN_1414d7140((HashSlot_141837080*)&local, reinterpret_cast<uint8_t*>(&DAT_14382a4d0), (HashTable_141837080*)state, count, 4);
    }

    (&state->count)[0] = 2;
    uint32_t* buffer = state->data;
    *buffer = 0;
    buffer = state->data;
    buffer[1] = 0;

    if (!flag) {
        owner->arrayCount = 0;
        owner->unk20 = 0;
    }

    for (int32_t i = 0; i < owner->arrayCount; i++)
        owner->array[i] = 0;

    owner->unk280 = 0;
}
}   // namespace f4m_141838ac0

// @f4 0x141838ba0
namespace f4m_141838ba0 {
struct Elem70_838ba0 {
    char pad[0x70];
};

struct Obj_141838ba0 {
    char pad[8];
    hkArray<Elem70_838ba0> m_arr8;
    char pad2[0x238 - 0x18];
    hkArray<int> m_arr238;
    hkArray<int> m_arr248;

    void FUN_141838ba0(int n, bool resizeFlag);
};

void Obj_141838ba0::FUN_141838ba0(int n, bool resizeFlag) {
    m_arr8.reserve(n + 2);
    m_arr238.reserve(m_arr8.getCapacity());
    int oldSize = m_arr248.getSize();
    if (resizeFlag) {
        m_arr248.setSize(n);
    } else {
        m_arr248.reserve(n);
    }
    for (int i = oldSize; i < m_arr248.getSize(); ++i) {
        m_arr248[i] = 0;
    }
}
}   // namespace f4m_141838ba0

// @f4 0x141838d00
namespace f4m_141838d00 {
// src: PC_PDB_2019 0x141838d00

template <int N>
struct hkIntInplaceArray : hkArray<int, hkContainerHeapAllocator> {
    int storage[N];
};

struct hkcdDynamicSimdTree {
    char pad[0x18];
    hkIntInplaceArray<64> m_freeLeaves;
    hkIntInplaceArray<64> m_freeNodes;
    hkArray<int, hkContainerHeapAllocator> m_nodesParents;
    hkArray<int, hkContainerHeapAllocator> m_leavesLocations;

    int allocateLeaf();
};

int hkcdDynamicSimdTree::allocateLeaf()
{
    int index;
    if (m_freeLeaves.getSize()) {
        index = m_freeLeaves.back();
        m_freeLeaves.popBack();
    } else {
        index = m_leavesLocations.getSize();
        m_leavesLocations.expandOne();
    }
    m_leavesLocations[index] = 0;
    return index;
}
}   // namespace f4m_141838d00

// @f4 0x141838d90
namespace f4m_141838d90 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};

class hkcdSimdTree {
public:
    void* m_nodes[2];
    int m_root;
    int m_pad;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    // Where a node or leaf sits in the tree: zero means nowhere.
    struct Location {
        void clear() { m_data = 0; }
        unsigned int m_data;
    };

    void releaseLeaf(int leaf);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 18
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    char m_allocationLock[0x28];                                                // 258
    int m_numAllocations;                                                       // 280
};

// src: PC_PDB_2019 0x141838d90
void hkcdDynamicSimdTree::releaseLeaf(int leaf)
{
    m_leavesLocations[leaf].clear();
    m_freeLeaves.pushBack(leaf);
}
}   // namespace f4m_141838d90
