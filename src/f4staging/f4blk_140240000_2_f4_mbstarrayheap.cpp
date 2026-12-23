// src/f4staging/f4blk_140240000_2_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140242160
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140242160 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue,
        kStop
    };
}

namespace PowerUtils
{
    struct GridAdjacencyMapNode;
}

// std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
class __declspec(novtable) AdjacencyFunctionImplBase
{
public:
    virtual AdjacencyFunctionImplBase* _Copy(void* apWhere);
    virtual AdjacencyFunctionImplBase* _Move(void* apWhere);
    virtual BSContainer::ForEachResult _Do_call(PowerUtils::GridAdjacencyMapNode& arNode);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);
};

// vftable of the _Func_impl holding GatherAndCachePowered's lambda
extern const void* const DAT_142c66848[];

class __declspec(novtable) Lambdae0e04721FuncImpl : public AdjacencyFunctionImplBase
{
public:
    Lambdae0e04721FuncImpl() { *(const void**)this = DAT_142c66848; }
};

// std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)> holding the lambda
class AdjacencyFunction
{
public:
    AdjacencyFunction()
    {
        _Impl = ::new (&_Space) Lambdae0e04721FuncImpl;
    }
    ~AdjacencyFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    AdjacencyFunctionImplBase* _Impl;
};

struct AdjacencyVisitor
{
    const AdjacencyFunction* pFunction;
};

// the scatter table of the adjacency map
struct AdjacencyTable
{
    void FUN_140224e50(const AdjacencyVisitor& arVisitor);
};

struct AdjacencyMap
{
    uint64_t unk00;
    AdjacencyTable kTable;   // +0x08
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    void ForEach(const AdjacencyFunction& arFunction)
    {
        AdjacencyVisitor kVisitor = { &arFunction };
        kTable.FUN_140224e50(kVisitor);
    }
};

namespace PowerUtils
{
    class PowerGrid;
}

struct PoweredCollector
{
    PoweredCollector(PowerUtils::PowerGrid* apGrid) : pGrid(apGrid) {}
    PowerUtils::PowerGrid* pGrid;
};

struct PoweredVisitor
{
    const PoweredCollector* pCollector;
};

struct ScrapSetNode
{
    void FUN_140229980(const PoweredVisitor& arVisitor);
};

template <class T>
class BSTScrapSet
{
public:
    void ForEach(const PoweredCollector& arCollector)
    {
        PoweredVisitor kVisitor = { &arCollector };
        if (pRoot)
            pRoot->FUN_140229980(kVisitor);
    }

    uint64_t unk00;
    uint64_t unk08;
    ScrapSetNode* pRoot;   // +0x10
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace PowerUtils
{
    struct GridSaveLoadData;

    class PowerGrid
    {
    public:
        bool GatherPowered(BSTScrapSet<TESObjectREFR*>& arPoweredItemSet, const TESObjectREFR* apRoot, bool abFlag);
        void GatherAndCachePowered(BSTScrapSet<TESObjectREFR*>& arPoweredItemSet);

        AdjacencyMap AdjacencyMap;                   // +0x00
        BSTArray<GridSaveLoadData> LoadGameDataA;    // +0x30
        uint32_t LoadElement;                        // +0x48
        BSTArray<uint32_t> CurrentlyPoweredA;        // +0x50
        float fCapacity;                             // +0x68
        float fLoad;                                 // +0x6c
    };
}

// src: PC_PDB_2019 0x140242160
void PowerUtils::PowerGrid::GatherAndCachePowered(BSTScrapSet<TESObjectREFR*>& arPoweredItemSet)
{
    AdjacencyMap.ForEach(AdjacencyFunction());
    GatherPowered(arPoweredItemSet, 0, false);
    CurrentlyPoweredA.Clear();
    arPoweredItemSet.ForEach(PoweredCollector(this));
}
}   // namespace f4m_140242160
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
