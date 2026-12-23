// src/f4staging/f4blk_1411e0000_3_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include <intrin.h>

// @f4 0x1411e3880
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411e3880 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSNavmesh class name. Destruction and reference count inferred from release.
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

template<> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
public:
    ~BSTSmartPointer()
    {
        BSNavmesh* navmesh = pPtr;
        if (navmesh && !_InterlockedDecrement(&navmesh->refCount))
            delete navmesh;
    }

    BSNavmesh* pPtr;
};

// src: PC_PDB_2019 BSScrapArray base layout and BSNavmeshEdgeLocation declaration.
struct BSNavmeshEdgeLocation;

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    // src: reasoned name for the scrap array traversal position.
    struct Iterator
    {
        Iterator() {}
        explicit Iterator(T* value) : item(value) {}
        Iterator(T* items, unsigned int count) { item = count == 0 ? 0 : items + count; }
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T& operator*() const { return *item; }
        void operator++() { ++item; }

        static Iterator* SetPosition(Iterator* position, T* items, unsigned int count, unsigned int index)
        {
            if (!count)
                position->item = nullptr;
            else
                position->item = items + index;
            return position;
        }

        Iterator& operator=(const Iterator& other)
        {
            item = other.item;
            return *this;
        }

        T* item;
    };

    T* Items() { return static_cast<T*>(this->data); }

    ~BSScrapArray()
    {
        if (this->data)
        {
            T* item = Items();
            const unsigned int count = this->size;
            if (count)
            {
                size_t remaining = count;
                do
                {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 ArrayQuickSortRecursive and SortedFind instantiations.
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> NavmeshPointer;
template<class T> struct ArrayQuickSortFunctor {};

template<class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& array, const Compare& compare,
    unsigned int first, unsigned int last);

template<class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& array, const T& item);

// src: reasoned name for swapping intrusive pointers without changing ownership counts.
inline void SwapNavmeshPointers(NavmeshPointer& left, NavmeshPointer& right)
{
    BSNavmesh* saved = left.pPtr;
    left.pPtr = right.pPtr;
    right.pPtr = saved;
}

// src: reasoned name for the exchange of partition entries.
// Q14: Preserve the partition exchange order.
inline void ExchangePartitionEntries(NavmeshPointer& high, NavmeshPointer& low)
{
    BSNavmesh* highNavmesh = high.pPtr;
    BSNavmesh* lowNavmesh = low.pPtr;
    low.pPtr = highNavmesh;
    high.pPtr = lowNavmesh;
}

// src: PC_PDB_2019 Pathing class name. Nearby navmesh query inferred from its use.
class Pathing
{
    virtual ~Pathing();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();

public:
    virtual bool FindPotentialNavmeshesForLocation(BSPathingLocation& location, float radius,
        BSScrapArray<NavmeshPointer>& navmeshes);
};

// src: PC_PDB_2019 BSPathing::FindClosestEdges.
class BSPathing
{
public:
    bool FindClosestEdges(BSPathingLocation& location, unsigned char navmeshFlags,
        unsigned int maxEdges, const BSScrapArray<NavmeshPointer>& navmeshes,
        float radius, BSScrapArray<BSNavmeshEdgeLocation>& edges);
};

extern Pathing* DAT_1458cd038;
extern BSPathing* DAT_1458ceb18;
void FUN_14076bda0(Pathing* pathing, const BSNavmeshInfo* startNavmesh,
    BSScrapArray<NavmeshPointer>& connectedNavmeshes);

// src: PC_PDB_2019 CombatPathingRequest class name. The request byte supplies the edge query flags.
class CombatPathingRequest
{
    // The request layout before the navmesh flags is unresolved.
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;

public:
    unsigned char navmeshFlags;
};

static_assert(offsetof(CombatPathingRequest, navmeshFlags) == 0xdc, "Unexpected request layout");

template<> class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
    CombatPathingRequest* pPtr;
};

class BSPathingSolution;

template<> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingSolution* pPtr;
};

// src: PC_PDB_2019 CombatPathBuilder base and member layout.
class IPathBuilder
{
public:
    virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder
{
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    BSPathingLocation StartLocation;

public:
    // Q14: The path query is nonthrowing.
    __declspec(nothrow) bool FindCloseEdges(BSPathingLocation& arLocation, float afRadius,
        BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray) const;
};

// src: PC_PDB_2019 0x1411e3880
bool CombatPathBuilder::FindCloseEdges(BSPathingLocation& arLocation, float afRadius,
    BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray) const
{
    if (arEdgeArray.data)
        arEdgeArray.size = 0;

    BSScrapArray<NavmeshPointer> potentialNavmeshArray;
    DAT_1458cd038->FindPotentialNavmeshesForLocation(arLocation, afRadius, potentialNavmeshArray);

    const BSNavmeshInfo* startNavmesh = StartLocation.pNavMesh;
    if (startNavmesh)
    {
        BSScrapArray<NavmeshPointer> connectedNavmeshArray;
        FUN_14076bda0(DAT_1458cd038, StartLocation.pNavMesh, connectedNavmeshArray);
        const ArrayQuickSortFunctor<NavmeshPointer> compare = {};
        if (connectedNavmeshArray.size > 1)
        {
            const unsigned int last = connectedNavmeshArray.size - 1;
            if (last != 0)
            {
                const NavmeshPointer& first = connectedNavmeshArray.Items()[0];
                unsigned int left = 0;
                unsigned int right = last;
                do
                {
                    BSNavmesh* pivot = first.pPtr;
                    do
                    {
                        if (connectedNavmeshArray.Items()[right].pPtr <= pivot)
                            break;
                        --right;
                    } while (left < right);

                    while (left < right && connectedNavmeshArray.Items()[left].pPtr <= pivot)
                        ++left;

                    if (left >= right)
                        break;

                    ExchangePartitionEntries(connectedNavmeshArray.Items()[right],
                        connectedNavmeshArray.Items()[left]);
                } while (true);

                SwapNavmeshPointers(connectedNavmeshArray.Items()[0], connectedNavmeshArray.Items()[right]);
                if (right != 0)
                    ArrayQuickSortRecursive(connectedNavmeshArray, compare, 0, right - 1);
                if (right < connectedNavmeshArray.size - 1)
                    ArrayQuickSortRecursive(connectedNavmeshArray, compare, right + 1, last);
            }
        }

        typedef BSScrapArray<NavmeshPointer>::Iterator Iterator;
        NavmeshPointer* items = potentialNavmeshArray.Items();
        unsigned int count = potentialNavmeshArray.size;
        NavmeshPointer* first = items;
        if (count == 0)
            first = 0;
        // Q14: Keep the current and successor positions together.
        struct IteratorPositions
        {
            Iterator current;
            Iterator replacement;
        };
        IteratorPositions positions;
        Iterator& navmesh = positions.current;
        navmesh = Iterator(first);
        // Q14: Carry the connectivity predicate into the iterator comparison.
        while (startNavmesh && navmesh != Iterator(items, count))
        {
            if (SortedFind(connectedNavmeshArray, *navmesh) == UINT32_MAX)
            {
                const unsigned int index = static_cast<unsigned int>(navmesh.item - items);
                if (count == 1)
                {
                    if (items)
                    {
                        if (items->pPtr)
                        {
                            items->~NavmeshPointer();
                            items = potentialNavmeshArray.Items();
                        }
                        count = 0;
                        potentialNavmeshArray.size = count;
                    }
                }
                else
                {
                    if (items[index].pPtr)
                    {
                        items[index].~NavmeshPointer();
                        items = potentialNavmeshArray.Items();
                        count = potentialNavmeshArray.size;
                    }
                    potentialNavmeshArray.MoveItems(items, index, index + 1, count - index - 1,
                        sizeof(NavmeshPointer));
                    // Q14: Refresh the size and buffer together before the size update.
                    count = potentialNavmeshArray.size;
                    items = potentialNavmeshArray.Items();
                    potentialNavmeshArray.size = --count;
                }
                navmesh = *Iterator::SetPosition(&positions.replacement, items, count, index);
            }
            else
            {
                // Q14: Advance through the address of the current iterator.
                Iterator* current = &navmesh;
                ++*current;
            }
        }
    }

    const bool found = DAT_1458ceb18->FindClosestEdges(arLocation, spRequest.pPtr->navmeshFlags, 10,
        potentialNavmeshArray, afRadius, arEdgeArray);
    return found;
}
}   // namespace f4m_1411e3880
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
