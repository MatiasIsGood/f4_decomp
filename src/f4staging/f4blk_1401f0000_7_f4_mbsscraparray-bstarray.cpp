// src/f4staging/f4blk_1401f0000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "TESObjectREFR.h"

// @f4 0x1401f7440
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1401f7440 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// TESForm::GetFormByNumericID (not in the shared TESForm)
TESForm* FUN_140152c90(unsigned int auiFormID);

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// table of the std::function holder made for CalculateCapacityAndLoad's node lambda (a compiler-named lambda)
extern const void* const DAT_142c66888[];

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace PowerUtils {
class PowerGrid;
struct GridAdjacencyMapNode;
}

template <class T>
class PtrIterator {
public:
    PtrIterator(T* p) : ptr(p) {}

    bool operator!=(const PtrIterator& other) const { return ptr != other.ptr; }
    PtrIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    T& operator*() const { return *ptr; }

    T* ptr;
};

template <>
class BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef PowerUtils::PowerGrid* T;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <>
class BSTArray<unsigned int, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef unsigned int T;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();

    void* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
};

template <class F>
struct SetForEachConstShimFunctor {
    SetForEachConstShimFunctor(const F& functor) : pFunctor(&functor) {}

    const F* pFunctor;
};

struct PoweredBeforeLambda;
struct PoweredAfterLambda;

template <class K, class V, class E, class Alloc, unsigned int NodeBytes, unsigned int Flags>
class BSTBTreePolicy : public Alloc {
public:
    enum { kMaxEntries = 6 };

    struct Node {
        E entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t entryCount;
    };

    BSTBTreePolicy() : entryCount(0), entryCapacity(kMaxEntries), root(0), freeNodes(0)
    {
        Node* node = static_cast<Node*>(this->Allocate(NodeBytes));
        node->entryCount = 0;
        node->children[0] = 0;
        root = node;
    }
    ~BSTBTreePolicy();

    bool SetAtImpl(const K& key, const V& value);

    // IterateNode for each set walk below
    static void FUN_1402297d0(Node* node, SetForEachConstShimFunctor<PoweredBeforeLambda>& shim);
    static void FUN_140229510(Node* node, SetForEachConstShimFunctor<PoweredAfterLambda>& shim);

    uint32_t entryCount;
    uint32_t entryCapacity;
    Node* root;
    Node* freeNodes;
};

template <class K>
class BSTScrapSet {
public:
    struct Entry {
        K key;
    };
    typedef BSTBTreePolicy<K, K, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    void Insert(const K& key) { kTree.SetAtImpl(key, key); }

    template <class F>
    void ForEach(const F& functor) const
    {
        SetForEachConstShimFunctor<F> shim(functor);
        if (kTree.root)
            Iterate(kTree.root, shim);
    }

    static void Iterate(typename Policy::Node* node, SetForEachConstShimFunctor<PoweredBeforeLambda>& shim) { Policy::FUN_1402297d0(node, shim); }
    static void Iterate(typename Policy::Node* node, SetForEachConstShimFunctor<PoweredAfterLambda>& shim) { Policy::FUN_140229510(node, shim); }

    Policy kTree;
};

// a node walk: the closure holds the other set and the reference to leave out
struct PoweredBeforeLambda {
    const BSTScrapSet<TESObjectREFR*>& kOther;
    TESObjectREFR*& pSkip;
};

struct PoweredAfterLambda {
    const BSTScrapSet<TESObjectREFR*>& kOther;
    TESObjectREFR*& pSkip;
};

// std::function<ForEachResult (GridAdjacencyMapNode&)> holding a lambda that captures the grid (stored in place)
class GridNodeFunction {
public:
    struct Base {
        virtual void* Copy(void* where) const;
        virtual void* Move(void* where);
        virtual BSContainer::ForEachResult Call(PowerUtils::GridAdjacencyMapNode& node);
        virtual const void* TargetType() const;
        virtual void DeleteThis(bool deallocate);
    };

    explicit GridNodeFunction(PowerUtils::PowerGrid* grid) : pImpl(0)
    {
        kSpace.pTable = DAT_142c66888;
        kSpace.pGrid = grid;
        pImpl = reinterpret_cast<Base*>(&kSpace);
    }
    ~GridNodeFunction()
    {
        if (pImpl) {
            pImpl->DeleteThis(pImpl != reinterpret_cast<Base*>(&kSpace));
            pImpl = 0;
        }
    }

private:
    struct Space {
        const void* const* pTable;
        PowerUtils::PowerGrid* pGrid;
        void* unk10;
    } kSpace;
    Base* pImpl;
};

namespace PowerUtils {

struct GridForEachWrapperLambda {
    const GridNodeFunction& kFunction;
};

class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apNode);
    void GatherAndCachePowered(BSTScrapSet<TESObjectREFR*>& arPowered);
    bool NeedsSplitOnRemoval(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit) const;
    PowerGrid* Split(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit);

    void ForEachNode(const GridNodeFunction& arFunction)
    {
        GridForEachWrapperLambda kWrapper = { arFunction };
        AdjacencyMapTable.FUN_140224e50(kWrapper);
    }

    void CalculateCapacityAndLoad()
    {
        fCapacity = 0;
        fLoad = 0;
        {
            GridNodeFunction kFunction(this);
            ForEachNode(kFunction);
        }
    }

private:
    void RemoveEdgeFromNode(TESObjectREFR* apNode, TESObjectREFR* apNode1, TESObjectREFR* apConnectionRefr);

public:
    void RemoveEdge(TESObjectREFR* apNode, TESObjectREFR* apNode1, TESObjectREFR* apConnectionRefr)
    {
        if (apNode != apNode1) {
            RemoveEdgeFromNode(apNode, apNode1, apConnectionRefr);
            RemoveEdgeFromNode(apNode1, apNode, apConnectionRefr);
        }
    }

    uint64_t unk00;
    struct AdjacencyTable {
        // ForEachImpl over the scatter table
        void FUN_140224e50(GridForEachWrapperLambda& functor);

        uint8_t unk00[0x28];
    } AdjacencyMapTable;
    uint8_t unk30[0x20];
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

namespace Workshop {

class ExtraData {
public:
    void RemoveConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr, bool abUpdatePowerOnRemoval);

private:
    void CleanUpEmptyPowerGrids();

    uint8_t unk00[0x18];
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
};

}

// src: PC_PDB_2019 0x1401f7440
void Workshop::ExtraData::RemoveConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr, bool abUpdatePowerOnRemoval)
{
    PowerUtils::PowerGrid* pGrid0 = 0;
    PowerUtils::PowerGrid* pGrid1 = 0;
    for (PtrIterator<PowerUtils::PowerGrid*> it(PowerGridA.begin()), itEnd(PowerGridA.end()); it != itEnd; ++it) {
        PowerUtils::PowerGrid* pGrid = *it;
        if (pGrid) {
            if (!pGrid0 && pGrid->ContainsNode(&arRefr0))
                pGrid0 = pGrid;
            if (!pGrid1 && pGrid->ContainsNode(&arRefr1))
                pGrid1 = pGrid;
        }
        if (pGrid0 && pGrid1)
            break;
    }

    BSTScrapSet<TESObjectREFR*> poweredSetBefore;
    if (pGrid0 && abUpdatePowerOnRemoval) {
        for (unsigned int* it = pGrid0->CurrentlyPoweredA.begin(), *itEnd = pGrid0->CurrentlyPoweredA.end(); it != itEnd; ++it) {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(FUN_140152c90(*it));
            if (pRef)
                poweredSetBefore.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*> poweredSetAfter;
    BSScrapArray<TESObjectREFR*> nodeAAdjA;
    if (pGrid0) {
        PowerUtils::PowerGrid* pNewGrid = 0;
        if (pGrid0->NeedsSplitOnRemoval(&arRefr0, &arRefr1, &nodeAAdjA)) {
            pGrid0->RemoveEdge(&arRefr1, &arRefr0, apConnectionRefr);
            pNewGrid = pGrid0->Split(&arRefr0, &arRefr1, &nodeAAdjA);
        }
        if (pNewGrid) {
            PowerGridA.Add(pNewGrid);
            if (abUpdatePowerOnRemoval) {
                pGrid0->GatherAndCachePowered(poweredSetAfter);
                pNewGrid->GatherAndCachePowered(poweredSetAfter);
            }
        } else {
            pGrid0->RemoveEdge(&arRefr0, &arRefr1, apConnectionRefr);
            pGrid0->CalculateCapacityAndLoad();
            if (abUpdatePowerOnRemoval)
                pGrid0->GatherAndCachePowered(poweredSetAfter);
            CleanUpEmptyPowerGrids();
        }
    }

    if (abUpdatePowerOnRemoval) {
        TESObjectREFR* pSkip = 0;
        {
            PoweredBeforeLambda kBefore = { poweredSetAfter, pSkip };
            poweredSetBefore.ForEach(kBefore);
        }
        {
            PoweredAfterLambda kAfter = { poweredSetBefore, pSkip };
            poweredSetAfter.ForEach(kAfter);
        }
    }
}
}   // namespace f4m_1401f7440
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
