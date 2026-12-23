// src/f4staging/f4blk_140240000_4_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// @f4 0x140244150
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140244150 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace PowerUtils
{
    struct GridConnection;
    class PowerGrid;
}

template <class T>
class BSTSet;

namespace PowerUtils
{
    struct GridAdjacencyMapNode
    {
        uint32_t uiKey;
        BSTSet<GridConnection>* pConnections;
    };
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

// vftable of the _Func_impl holding the node reset lambda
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
    BSContainer::ForEachResult operator()(PowerUtils::GridAdjacencyMapNode& arNode) const
    {
        if (_Impl == 0)
            std::_Xbad_function_call();
        return _Impl->_Do_call(arNode);
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    AdjacencyFunctionImplBase* _Impl;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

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
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}

        entry_type* pEntry;
        entry_type* pEnd;
    };

    void ForEach(const AdjacencyFunction& arFunction) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            PowerUtils::GridAdjacencyMapNode kNode = { it.pEntry->kKey, it.pEntry->kValue };
            eResult = arFunction(kNode);
        }
    }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTable<Key, Value>
{
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)this->QBuffer())[i]; }
    T* begin() { T* p = 0; if (size) p = (T*)this->QBuffer(); return p; }
    T* end() { if (!size) return 0; return (T*)this->QBuffer() + size; }
    void Clear()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR;
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void* Allocate(uint32_t auiSize) const;
};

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

template <class K, class V, class E, class A, int BLOCK, int FLAGS>
class BSTBTreePolicy
{
public:
    struct Node
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        Node* pFirstChild;    // +0x30
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint32_t uiCount;     // +0x68
        uint32_t unk6c;
        uint64_t unk70;
        uint64_t unk78;
    };

    BSTBTreePolicy() : uiUnk08(0), uiUnk0C(6), pRoot(0), uiUnk18(0) { pRoot = NewNode(); }
    ~BSTBTreePolicy();

    Node* NewNode()
    {
        Node* pNode = (Node*)kAllocator.Allocate(sizeof(Node));
        pNode->uiCount = 0;
        pNode->pFirstChild = 0;
        return pNode;
    }

    A kAllocator;
    uint32_t uiUnk08;
    uint32_t uiUnk0C;
    Node* pRoot;          // +0x10
    uint64_t uiUnk18;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    void ForEach(const PoweredCollector& arCollector)
    {
        PoweredVisitor kVisitor = { &arCollector };
        if (kTree.pRoot)
            ((ScrapSetNode*)kTree.pRoot)->FUN_140229980(kVisitor);
    }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        uint32_t uiNodeA;
        uint32_t uiNodeB;
        uint32_t uiFlags;
    };

    class PowerGrid
    {
    public:
        void InitItem(TESForm* apForm);
        bool GatherPowered(BSTScrapSet<TESObjectREFR*>& arPoweredItemSet, const TESObjectREFR* apRoot, bool abFlag);

    private:
        void AddEdgeToNode(uint32_t auiNode, uint32_t auiOther, uint32_t auiFlags);

    public:

        BSTHashMap<uint32_t, BSTSet<GridConnection>*> AdjacencyMap;   // +0x00
        BSTArray<GridSaveLoadData> LoadGameDataA;                     // +0x30
        uint32_t LoadElement;                                         // +0x48
        BSTArray<uint32_t> CurrentlyPoweredA;                         // +0x50
        float fCapacity;                                              // +0x68
        float fLoad;                                                  // +0x6c
    };
}

// src: PC_PDB_2019 0x140244150
void PowerUtils::PowerGrid::InitItem(TESForm* apForm)
{
    GridSaveLoadData* pIter = LoadGameDataA.begin();
    GridSaveLoadData* pEnd = LoadGameDataA.end();
    for (; pIter != pEnd; ++pIter)
    {
        TESForm::AddCompileIndex(pIter->uiNodeA, apForm->GetFile(-1));
        TESForm::AddCompileIndex(pIter->uiNodeB, apForm->GetFile(-1));
        TESForm::AddCompileIndex(pIter->uiFlags, apForm->GetFile(-1));
        const uint32_t uiFlags = pIter->uiFlags;
        const uint32_t uiNodeB = pIter->uiNodeB;
        const uint32_t uiNodeA = pIter->uiNodeA;
        if (uiNodeA != uiNodeB)
        {
            AddEdgeToNode(uiNodeA, uiNodeB, uiFlags);
            AddEdgeToNode(uiNodeB, uiNodeA, uiFlags);
        }
    }
    LoadGameDataA.Clear();
    BSTScrapSet<TESObjectREFR*> kPowered;
    AdjacencyMap.ForEach(AdjacencyFunction());
    GatherPowered(kPowered, 0, false);
    CurrentlyPoweredA.Clear();
    kPowered.ForEach(PoweredCollector(this));
}
}   // namespace f4m_140244150
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1402443d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1402443d0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace PowerUtils
{
    struct GridConnection;
    class PowerGrid;
}

template <class T>
class BSTSet;

namespace PowerUtils
{
    struct GridAdjacencyMapNode
    {
        uint32_t uiKey;
        BSTSet<GridConnection>* pConnections;
    };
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

// vftable of the _Func_impl holding InitLoadGameData's lambda
extern const void* const DAT_142c66888[];

class __declspec(novtable) Lambda8ecb0e8bFuncImpl : public AdjacencyFunctionImplBase
{
public:
    Lambda8ecb0e8bFuncImpl(PowerUtils::PowerGrid* apGrid)
    {
        *(const void**)this = DAT_142c66888;
        pGrid = apGrid;
    }

    PowerUtils::PowerGrid* pGrid;
};

// std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)> holding the lambda
class AdjacencyFunction
{
public:
    explicit AdjacencyFunction(PowerUtils::PowerGrid* apGrid)
    {
        _Impl = ::new (&_Space) Lambda8ecb0e8bFuncImpl(apGrid);
    }
    ~AdjacencyFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }
    BSContainer::ForEachResult operator()(PowerUtils::GridAdjacencyMapNode& arNode) const
    {
        if (_Impl == 0)
            std::_Xbad_function_call();
        return _Impl->_Do_call(arNode);
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    AdjacencyFunctionImplBase* _Impl;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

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
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}

        entry_type* pEntry;
        entry_type* pEnd;
    };

    void ForEach(const AdjacencyFunction& arFunction) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            PowerUtils::GridAdjacencyMapNode kNode = { it.pEntry->kKey, it.pEntry->kValue };
            eResult = arFunction(kNode);
        }
    }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTable<Key, Value>
{
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)this->QBuffer())[i]; }
    T* begin() { T* p = 0; if (size) p = (T*)this->QBuffer(); return p; }
    T* end() { if (!size) return 0; return (T*)this->QBuffer() + size; }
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
    struct GridSaveLoadData
    {
        uint32_t uiNodeA;
        uint32_t uiNodeB;
        uint32_t uiFlags;
    };

    class PowerGrid
    {
    public:
        void InitLoadGameData();

    private:
        void AddEdgeToNode(uint32_t auiNode, uint32_t auiOther, uint32_t auiFlags);

    public:

        BSTHashMap<uint32_t, BSTSet<GridConnection>*> AdjacencyMap;   // +0x00
        BSTArray<GridSaveLoadData> LoadGameDataA;                     // +0x30
        uint32_t LoadElement;                                         // +0x48
        BSTArray<uint32_t> CurrentlyPoweredA;                         // +0x50
        float fCapacity;                                              // +0x68
        float fLoad;                                                  // +0x6c
    };
}

// src: PC_PDB_2019 0x1402443d0
void PowerUtils::PowerGrid::InitLoadGameData()
{
    GridSaveLoadData* pIter = LoadGameDataA.begin();
    GridSaveLoadData* pEnd = LoadGameDataA.end();
    for (; pIter != pEnd; ++pIter)
    {
        const uint32_t uiNodeB = pIter->uiNodeB;
        const uint32_t uiNodeA = pIter->uiNodeA;
        const uint32_t uiFlags = pIter->uiFlags;
        if (uiNodeA != uiNodeB)
        {
            AddEdgeToNode(uiNodeA, uiNodeB, uiFlags);
            AddEdgeToNode(uiNodeB, uiNodeA, uiFlags);
        }
    }
    LoadGameDataA.Clear();
    if (fCapacity < 0.0f)
    {
        fCapacity = 0.0f;
        fLoad = 0.0f;
        AdjacencyMap.ForEach(AdjacencyFunction(this));
    }
}
}   // namespace f4m_1402443d0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
