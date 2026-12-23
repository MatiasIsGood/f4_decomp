// src/f4staging/f4blk_1424f0000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424fd450
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424fd450 {
// The shared header's own switch: it declares the array base's constructor, which the game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424fd450 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base)
class AStarSearchBase : public BSIntrusiveRefCounted
{
};

// src: PDB 1.10.155 (Allocate and its parameter)
struct BSTObjectArenaHeapAlloc
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155 (base, members, the page type, the constructor with the body of the game's own copy 0x1424d3880)
template <class T, class PageAllocator, unsigned int PageItems>
class BSTObjectArena : protected PageAllocator
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template <class SearchNode, class SearchLink>
class AStarNode;

// src: PDB 1.10.155 (member, the constructor, as the game's own copy 0x1424d2fe0 builds it)
template <class SearchNode, class SearchLink, unsigned int ArenaItems>
class AStarNodeHeap
{
public:
    AStarNodeHeap() {}

private:
    BSTObjectArena<AStarNode<SearchNode, SearchLink>, BSTObjectArenaHeapAlloc, ArenaItems> Arena;
};

// src: PDB 1.10.155 (base, members, the node type and its members, the constructor with the body of the game's own copy
// 0x1424d37d0: the root node is allocated at once); the node holds as many entries as fit in a page, with one more child
// pointer than entries (the count's name is ours)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    static const unsigned int ENTRY_COUNT =
        (PageBytes - sizeof(void*) - sizeof(unsigned int)) / (sizeof(EntryType) + sizeof(void*));

    struct Node
    {
        EntryType Entries[ENTRY_COUNT];
        Node* pNodes[ENTRY_COUNT + 1];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(ENTRY_COUNT), pRoot(0), pAvailNodes(0)
    {
        Node* root = static_cast<Node*>(this->Allocate(PageBytes));
        root->uiUsedEntries = 0;
        root->pNodes[0] = 0;
        pRoot = root;
    }

private:    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (the traits of a map)
template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

// src: PDB 1.10.155 (bases, the default constructor, as the game's own copy 0x1424d3820 builds it)
template <class Traits, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (base, the default constructor, as the game's own copy 0x1424d3770 builds it)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTree
    : public BSTHashMapBase<
          BSTHashMapTraits<KeyType, StoredType,
                           BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >,
          BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >
{
public:
    BSTBTree() {}
};

// src: PDB 1.10.155 (members, the constructor with the body of the game's own copy 0x1424d3000, Clear with the body of
// its copies (0x14078cc20))
template <class SearchNode, class SearchLink>
class AStarQueue
{
public:
    AStarQueue() : fMaxFitness(-1.0f) { Clear(); }

    void Clear() { memset(Buckets, 0, sizeof(Buckets)); }

private:
    float fMaxFitness;
    AStarNode<SearchNode, SearchLink>* Buckets[20];
};

// src: PDB 1.10.155 (members, the default constructor with the body of the game's own copy 0x1400e9b00)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (base, members, the map entry type, the constructor, the virtual destructor and the two pure
// virtual functions in their slots); a private stand-in until include/ has it
template <class SearchNode, class SearchLink, unsigned int ConnectionCount>
class AStarSearch : public AStarSearchBase
{
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<SearchNode, SearchLink>*>
    {
    };

    AStarSearch();
    virtual ~AStarSearch();

    virtual bool GetNodeConnections(const AStarNode<SearchNode, SearchLink>*,
                                    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount>&) = 0;
    virtual bool IsGoalNode(const AStarNode<SearchNode, SearchLink>*) = 0;

private:
    AStarNodeHeap<SearchNode, SearchLink, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<SearchNode, SearchLink>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<SearchNode, SearchLink> SearchQueue;
    AStarNode<SearchNode, SearchLink>* pBestNodeSoFar;
    AStarNode<SearchNode, SearchLink>* pLastSearchedNode;
    AStarNode<SearchNode, SearchLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount> ConnectedNodes;
    bool bIsRunningInTasklet;
};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for these node and link types. A new search: no nodes, an empty
// node map with its root node, an empty queue, no timer and no connections yet, not running in a tasklet.
template <>
AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 22>::AStarSearch()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), bIsRunningInTasklet(false)
{
}
}   // namespace f4m_1424fd450
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
