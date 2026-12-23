// src/f4staging/f4blk_140240000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x14024cf40
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14024cf40 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    char cPad00[0x14];
    unsigned int uiFormID;      // 14
};

class TESObjectREFR : public TESForm
{
};

// A BSScrapArray with the inline members this function uses.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void push_back(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &static_cast<T*>(data)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

namespace PowerUtils
{
    // One wire of a grid node: the node at its other end.
    struct GridConnection
    {
        unsigned int uiNodeID;
        unsigned int uiWireID;

        bool operator==(const GridConnection& arRhs) const { return uiNodeID == arRhs.uiNodeID && uiWireID == arRhs.uiWireID; }
    };

    class PowerGrid;
    struct GridAdjacencyMapNode;
    struct CollectConnectedNodes;

    template <class F>
    struct SetForEachConstShimFunctor
    {
        explicit SetForEachConstShimFunctor(F& arFunctor) : pFunctor(&arFunctor) {}
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) { return (*pFunctor)(arConnection); }
        F* pFunctor;
    };

    // BSTSet<GridConnection>
    class GridConnectionSet
    {
    public:
        struct entry_type
        {
            GridConnection kKey;
            entry_type* pNext;
        };

        void FUN_1402253e0(SetForEachConstShimFunctor<CollectConnectedNodes>& arShim) const;   // ForEachImpl

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline void Remove(const GridConnection& kKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&kKey), 0);
            if (!pEntries)
                return;
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (!pEntry->pNext)
                return;
            entry_type* pPrev = 0;
            do
            {
                if (pEntry->kKey == kKey)
                    goto found;
                pPrev = pEntry;
                pEntry = pEntry->pNext;
            } while (pEntry != pSentinel);
            return;
        found:
            entry_type* pNext = pEntry->pNext;
            if (pNext == pSentinel)
            {
                if (pPrev)
                    pPrev->pNext = pSentinel;
                pEntry->pNext = 0;
            }
            else
            {
                pEntry->pNext = 0;
                memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                pNext->pNext = 0;
            }
            ++uiFree;
        }

        class const_iterator
        {
        public:
            const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
            {
                if (apData)
                {
                    pEntry = apData;
                    pEnd = apData + auiCapacity;
                    while (!Done())
                        ++pEntry;
                }
            }
            bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
            const_iterator& operator++()
            {
                do
                {
                    ++pEntry;
                } while (pEntry < pEnd && !pEntry->pNext);
                return *this;
            }
            bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
            // The end position.
            const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
            entry_type* pEntry;
            entry_type* pEnd;
        };

        template <class F>
        void ForEachImpl(F& arFunctor) const
        {
            const_iterator it = begin();
            const_iterator itEnd = end();
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
                eResult = arFunctor(it.pEntry->kKey);
        }
        template <class F>
        void ForEach(F& arFunctor) const
        {
            SetForEachConstShimFunctor<F> kShim(arFunctor);
            ForEachImpl(kShim);
        }
        const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
        const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

        unsigned int uiPad00;
        unsigned int uiCapacity;    // 04
        unsigned int uiFree;        // 08
        unsigned int uiGood;        // 0c
        entry_type* pSentinel;      // 10
        unsigned __int64 uiAllocatorPad;    // 18
        entry_type* pEntries;       // 20
    };

    // Finds the wire to a node.
    struct FindWire
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const
        {
            if (arConnection.uiNodeID == rpNode->GetFormID())
                ruiWireID = arConnection.uiWireID;
            return ruiWireID ? BSContainer::kStop : BSContainer::kContinue;
        }

        unsigned int& ruiWireID;
        TESObjectREFR*& rpNode;
    };

    struct GridNode
    {
        char cPad00[0x08];
        GridConnectionSet kConnections;     // 08
    };

    // std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
    class __declspec(novtable) AdjacencyFunctionImplBase
    {
    public:
        virtual AdjacencyFunctionImplBase* _Copy(void* apWhere);
        virtual AdjacencyFunctionImplBase* _Move(void* apWhere);
        virtual BSContainer::ForEachResult _Do_call(GridAdjacencyMapNode& arNode);
        virtual const void* _Target_type() const;
        virtual void _Delete_this(bool abDeallocate);
    };
}

// vftable of the _Func_impl holding the power update lambda
extern const void* const DAT_142c66888[];

namespace PowerUtils
{
    class __declspec(novtable) UpdatePowerFuncImpl : public AdjacencyFunctionImplBase
    {
    public:
        UpdatePowerFuncImpl(PowerGrid* apGrid) { *(const void**)this = DAT_142c66888; pGrid = apGrid; }

        PowerGrid* pGrid;
    };

    // std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)> holding the lambda
    class AdjacencyFunction
    {
    public:
        AdjacencyFunction(PowerGrid* apGrid)
        {
            _Impl = ::new (&_Space) UpdatePowerFuncImpl(apGrid);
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

    struct NoOpPreviousValueFunctor
    {
        template <class T>
        void operator()(const T&) {}
    };

    // BSTHashMap<unsigned int, GridNode*>
    class AdjacencyTable
    {
    public:
        struct value_type
        {
            unsigned int kKey;
            GridNode* kValue;
        };

        struct entry_type : public value_type
        {
            bool IsEmpty() const { return pNext == 0; }
            entry_type* GetNext() const { return pNext; }
            void SetNext(entry_type* apNext) { pNext = apNext; }
            void SetValue(GridNode* const& arValue) { new (&kValue) GridNode*(arValue); }
            void Construct(const unsigned int& arKey, GridNode* const& arValue, entry_type* apNext)
            {
                new (&kKey) unsigned int(arKey);
                SetNext(apNext);
                SetValue(arValue);
            }

            entry_type* pNext;
        };

        struct iterator
        {
            iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
            {
                if (apData)
                {
                    pEntry = apData;
                    pEnd = apData + auiCapacity;
                    while (!Done())
                        ++pEntry;
                }
            }
            iterator() {}
            iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
            iterator(const iterator& arRhs) : pEntry(arRhs.pEntry), pEnd(arRhs.pEnd) {}
            iterator& operator=(const iterator& arRhs)
            {
                pEntry = arRhs.pEntry;
                pEnd = arRhs.pEnd;
                return *this;
            }
            bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
            iterator& operator++()
            {
                do
                {
                    ++pEntry;
                } while (pEntry < pEnd && !pEntry->pNext);
                return *this;
            }
            bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }
            entry_type* pEntry;
            entry_type* pEnd;
        };

        void FUN_140224e50(const AdjacencyVisitor& arVisitor);   // ForEachImpl
        entry_type* FUN_1402438b0(entry_type* apEntries);   // GetFreeEntry
        bool FUN_14022a800(entry_type* apEntries, unsigned int auiHash, const unsigned int& arKey, GridNode* const& arValue,
                           NoOpPreviousValueFunctor& arFunctor);   // SetAt
        void FUN_14024a140();   // Rehash
        iterator FUN_14024a690(const iterator& aIter);   // RemoveAtImpl
        iterator RemoveAt(const iterator& aIter) { return FUN_14024a690(aIter); }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool GetAt(const unsigned int& kKey, GridNode*& rValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, kKey, 0);
            const value_type* pPair = Find(uiHash, kKey);
            if (pPair)
            {
                rValue = pPair->kValue;
                return true;
            }
            return false;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline const value_type* Find(unsigned int auiHash, const unsigned int& kKey) const
        {
            entry_type* pFound = 0;
            if (pEntries)
            {
                entry_type* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey == kKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                        if (!pEntry)
                            break;
                    } while (pEntry != pSentinel);
                }
            }
            return pFound;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool GetValue(const unsigned int& kKey, GridNode*& rValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, kKey, 0);
            entry_type* pFound = 0;
            if (pEntries)
            {
                entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey == kKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                        if (!pEntry)
                            break;
                    } while (pEntry != pSentinel);
                }
            }
            bool bFound = pFound ? true : false;
            if (bFound)
                rValue = pFound->kValue;
            return bFound;
        }

        static unsigned int CalcHash(const unsigned int& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arKey, 0);
            return uiHash;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline void Insert(const unsigned int& arKey, GridNode* const& arValue)
        {
            const unsigned int uiHash = CalcHash(arKey);
            NoOpPreviousValueFunctor kFunctor;
            while (!FUN_14022a800(pEntries, uiHash, arKey, arValue, kFunctor))
                FUN_14024a140();
        }

        iterator begin() const { return iterator(pEntries, uiCapacity); }
        iterator end() const { return iterator(pEntries ? pEntries + uiCapacity : 0); }

        unsigned int uiPad00;
        unsigned int uiCapacity;    // 04
        unsigned int uiFree;        // 08
        unsigned int uiGood;        // 0c
        entry_type* pSentinel;      // 10
        unsigned __int64 uiAllocatorPad;    // 18
        entry_type* pEntries;       // 20
    };

    // Recurses into each connected node until the target is found.
    struct CollectConnectedNodes
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const;

        TESObjectREFR*& rpNode;
        TESObjectREFR*& rpExcludedFrom;
        TESObjectREFR*& rpTarget;
        bool& rbFound;
        const PowerGrid* pGrid;
        BSScrapArray<TESObjectREFR*>& rNodes;
        bool& rbStopAtTarget;
    };

    struct GridSaveLoadData;

    class PowerGrid
    {
    public:
        PowerGrid();

        void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        PowerGrid* Split(TESObjectREFR* apNode0, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit);

        void UpdatePower()
        {
            fCapacity = 0.0f;
            fLoad = 0.0f;
            AdjacencyFunction kFunction(this);
            AdjacencyVisitor kVisitor = { &kFunction };
            kNodes.FUN_140224e50(kVisitor);
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arNodes, TESObjectREFR* apExcludedFrom,
                                                     TESObjectREFR* apTarget, bool abStopAtTarget) const
        {
            bool bFound = false;
            if (apNode && arNodes.Find(apNode) == (uint32_t)-1)
            {
                arNodes.push_back(apNode);
                bFound = apNode == apTarget;
                if (!bFound || !abStopAtTarget)
                {
                    GridNode* pGridNode;
                    if (kNodes.GetValue(apNode->GetFormID(), pGridNode) && pGridNode)
                    {
                        CollectConnectedNodes kCollect = { apNode, apExcludedFrom, apTarget, bFound, this, arNodes, abStopAtTarget };
                        SetForEachConstShimFunctor<CollectConnectedNodes> kShim(kCollect);
                        pGridNode->kConnections.FUN_1402253e0(kShim);
                    }
                }
            }
            return bFound && abStopAtTarget;
        }

        char cPad00[0x08];
        AdjacencyTable kNodes;                       // 08
        char cPad30[0x38];                           // 30
        float fCapacity;                             // 68
        float fLoad;                                 // 6c
    };
}

using namespace PowerUtils;

// @f4-second-body 0x14024a690
AdjacencyTable::iterator AdjacencyTable::FUN_14024a690(const iterator& aIter)
{
    entry_type* pEntry = aIter.pEntry;
    if (pEntry)
    {
        entry_type* pNext = pEntry->GetNext();
        if (pNext)
        {
            entry_type* pRemoved;
            if (pNext == pSentinel)
            {
                entry_type* pHome = &pEntries[CalcHash(pEntry->kKey) & (uiCapacity - 1)];
                if (pHome != pEntry)
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->GetNext() != pEntry)
                        pPrev = pPrev->GetNext();
                    pPrev->SetNext(pSentinel);
                }
                pRemoved = pEntry;
                ++pEntry;
            }
            else
            {
                pEntry->kKey = pNext->kKey;
                pEntry->kValue = pNext->kValue;
                pEntry->pNext = pNext->pNext;
                pRemoved = pNext;
                if (pNext < pEntry)
                    ++pEntry;
            }
            pRemoved->SetNext(0);
            ++uiFree;
        }
        while (pEntry < aIter.pEnd && pEntry->IsEmpty())
            ++pEntry;
    }
    iterator kResult(aIter);
    kResult.pEntry = pEntry;
    return kResult;
}

// @f4-second-body 0x1402438b0
AdjacencyTable::entry_type* AdjacencyTable::FUN_1402438b0(entry_type* apEntries)
{
    entry_type* pFree = 0;
    if (uiFree)
    {
        do
        {
            uiGood = (uiGood - 1) & (uiCapacity - 1);
            entry_type* pEntry = &apEntries[uiGood];
            if (!pEntry->pNext)
                pFree = pEntry;
        } while (!pFree);
        --uiFree;
    }
    return pFree;
}

// @f4-second-body 0x14022a800
bool AdjacencyTable::FUN_14022a800(entry_type* apEntries, unsigned int auiHash, const unsigned int& arKey, GridNode* const& arValue,
                                   NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
    if (pEntry->IsEmpty())
    {
        pEntry->Construct(arKey, arValue, pSentinel);
        --uiFree;
        return true;
    }
    entry_type* pIter = pEntry;
    do
    {
        if (pIter->kKey == arKey)
        {
            arFunctor(pIter->kValue);
            pIter->SetValue(arValue);
            return true;
        }
        pIter = pIter->GetNext();
    } while (pIter != pSentinel);

    entry_type* pFree = FUN_1402438b0(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[CalcHash(pEntry->kKey) & (uiCapacity - 1)];
    if (pEntry == pHome)
    {
        pFree->Construct(arKey, arValue, pEntry->GetNext());
        pEntry->SetNext(pFree);
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->GetNext() != pEntry)
            pPrev = pPrev->GetNext();
        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
        pPrev->SetNext(pFree);
        pEntry->Construct(arKey, arValue, pSentinel);
    }
    return true;
}

// src: PC_PDB_2019 0x14024cf40
PowerGrid* PowerGrid::Split(TESObjectREFR* apNode0, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit)
{
    PowerGrid* pNewGrid = 0;
    BSScrapArray<TESObjectREFR*> kLocalNodes;
    BSScrapArray<TESObjectREFR*>& rNodes = apNodesAdjToAPostSplit ? *apNodesAdjToAPostSplit : kLocalNodes;

    bool bSplit;
    if (!apNodesAdjToAPostSplit)
        bSplit = !CollectNodesExcludingEdge(apNode0, rNodes, apNode0, apNode1, true);
    else
        bSplit = apNodesAdjToAPostSplit->Find(apNode1) == (uint32_t)-1;

    GridNode* pNode0 = 0;
    kNodes.GetAt(apNode0->GetFormID(), pNode0);

    if (bSplit)
    {
        unsigned int uiWireID = 0;
        FindWire kFind = { uiWireID, apNode1 };
        pNode0->kConnections.ForEach(kFind);

        pNewGrid = new PowerGrid;

        AdjacencyTable::iterator kIter;
        kIter = kNodes.begin();
        while (kIter != kNodes.end())
        {
            unsigned int uiNodeID = 0;
            GridNode* pNode = 0;
            if (kIter.pEntry)
            {
                uiNodeID = kIter.pEntry->kKey;
                pNode = kIter.pEntry->kValue;
            }
            TESForm* pForm = TESForm::GetFormByNumericID(uiNodeID);
            if (pForm && rNodes.Find(static_cast<TESObjectREFR*>(pForm)) == (uint32_t)-1)
            {
                pNewGrid->kNodes.Insert(uiNodeID, pNode);
                if (pForm == apNode1)
                {
                    GridConnection kConnection = { uiNodeID, uiWireID };
                    pNode->kConnections.Remove(kConnection);
                }
                kIter = kNodes.RemoveAt(kIter);
            }
            else
            {
                ++kIter;
            }
        }

        GridConnection kConnection = { apNode1->GetFormID(), uiWireID };
        pNode0->kConnections.Remove(kConnection);
    }

    UpdatePower();
    if (pNewGrid)
        pNewGrid->UpdatePower();
    return pNewGrid;
}
}   // namespace f4m_14024cf40
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
