// src/f4staging/f4blk_140210000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x1402122e0
namespace f4m_1402122e0 {
// Workshop::BuildWorkShopMenuNodeTree (0x1402122e0): rebuilds the workshop menu tree from the workshop menu form
// list, keeping the selected node (by the crc of its row) when the menu is rebuilt for the same workshop.

class TBO_InstanceData;
class BGSKeyword;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();
    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;         // 08
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    char cPad18[0x20 - 0x18];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& arArray, bool abFreeMemory);

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> arrayOfForms;   // 20
};

// src: PC_PDB_2019 (BGSConstructibleObject, reduced)
class BGSConstructibleObject : public TESForm
{
public:
    char cPad20[0x60 - 0x20];
    TESForm* pCreatedItem;          // 60
    BGSKeyword* pBenchKeyword;      // 68
};

// src: PC_PDB_2019 (TESDataHandler, reduced: the constructible object form array)
class TESDataHandler
{
public:
    char cPad000[0xdd0];
    BSTArray<TESForm*, BSTArrayHeapAllocator> ConstructibleObjectA;   // dd0
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (NiRefObject / BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject kHandleRefObject;     // 20
    char cPad30[0x50 - 0x30];
    IKeywordFormBase kKeywordFormBase;      // 50
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRefObject.DecRefCount();
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, reduced)
    class WorkshopMenuNode
    {
    public:
        void RenumberWorkshopNodes(unsigned short ausStart);
        bool FindAndSetSelectedNode(unsigned short ausDepth, unsigned int auiCRC, unsigned short& arusSelected);

        TESForm* pForm;                                                 // 00
        void* pParent;                                                  // 08
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> Children;    // 10
        void* pRecipe;                                                  // 28
        char cPad30[0x38 - 0x30];
        TESForm* pRowForm;                                              // 38
        char cPad40[0x44 - 0x40];
        unsigned short usRow;                                           // 44
        unsigned short usColumn;                                        // 46
        bool bSelected;                                                 // 48
    };

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
    void BuildWorkShopMenuNodeTree();
}

extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;    // the current workshop
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdc0;    // the workshop the tree was built for
extern unsigned short DAT_1458df5dc;                    // the selected row
extern __declspec(align(16)) Workshop::WorkshopMenuNode DAT_1458e0850;        // the menu tree root
extern BGSListForm* DAT_1458e0838;                      // the workshop menu form list
extern TESForm* DAT_1459d6fb0;
extern BGSConstructibleObject* DAT_1458e08c8;
extern TESForm* DAT_1458e08d8;

// The lambda of BuildWorkShopMenuNodeTree: adds the menu nodes of one form.
struct AddMenuNodesLambda1402122e0
{
    Workshop::WorkshopMenuNode& rRoot;
    unsigned short& rusDepth;

    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm) const { return FUN_1402118e0(apForm); }
    BSContainer::ForEachResult FUN_1402118e0(TESForm* apForm) const;
};

// src: PC_PDB_2019 0x1402122e0
void Workshop::BuildWorkShopMenuNodeTree()
{
    unsigned int uicrc = 0;
    if (DAT_1458dfdbc.kHandle.uiBits == DAT_1458dfdc0.kHandle.uiBits)
    {
        unsigned int uicolumn = 0;
        WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(DAT_1458df5dc, uicolumn);
        BSCRC32::GenerateCRC(uicrc, pNode->usRow + (pNode->pRowForm ? pNode->pRowForm->GetFormID() : 0) + (pNode->pForm ? pNode->pForm->GetFormID() : 0), 0);
    }

    DAT_1458df5dc = 0;
    DAT_1458e0850.pRecipe = 0;
    DAT_1458e0850.usRow = 0;
    DAT_1458e0850.usColumn = 0;
    DAT_1458e0850.bSelected = false;
    DAT_1458e0850.pForm = 0;
    DAT_1458e0850.pParent = 0;
    if (DAT_1458e0850.Children.size > 0)
        ClearArray(DAT_1458e0850.Children, true);

    const BSTArray<TESForm*, BSTArrayHeapAllocator>& kObjects = DAT_1458cf080->ConstructibleObjectA;
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = kObjects.begin(), itEnd = kObjects.end();
    BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator* pIt = &it;
    for (; *pIt != itEnd; ++*pIt)
    {
        BGSConstructibleObject* pObject = static_cast<BGSConstructibleObject*>(**pIt);
        if (pObject)
        {
            NiPointer<TESObjectREFR> spWorkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spWorkshop);
            if (spWorkshop->kKeywordFormBase.HasKeyword(pObject->pBenchKeyword, 0) && pObject->pCreatedItem && pObject->pCreatedItem == DAT_1459d6fb0)
            {
                DAT_1458e08c8 = pObject;
                DAT_1458e08d8 = pObject->pCreatedItem;
                break;
            }
        }
    }

    if (DAT_1458e0838)
    {
        unsigned short usDepth = 0;
        AddMenuNodesLambda1402122e0 kLambda = { DAT_1458e0850, usDepth };
        DAT_1458e0838->arrayOfForms.ForEach(kLambda);
        DAT_1458e0850.RenumberWorkshopNodes(0);
    }

    if (uicrc)
        DAT_1458e0850.FindAndSetSelectedNode(0, uicrc, DAT_1458df5dc);
}
}   // namespace f4m_1402122e0

// @f4 0x140212540
namespace f4m_140212540 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class HandleManager;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long val = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((val & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

    long m_uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const void* apKeyword, const void* apData) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    IKeywordFormBase keywordForm;
};

class WorkshopRecipeForm : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pOwner;
    void* pKeyword;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;
extern void* DAT_1459d6fb0;
extern WorkshopRecipeForm* DAT_1458e08c8;
extern void* DAT_1458e08d8;

struct WorkshopFindLambda {
    BSContainer::ForEachResult operator()(WorkshopRecipeForm* apForm) const;
};

// src: PC_PDB_2019 0x140212540
BSContainer::ForEachResult WorkshopFindLambda::operator()(WorkshopRecipeForm* apForm) const {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
    if (spworkshop->keywordForm.HasKeyword(apForm->pKeyword, 0) && apForm->pOwner && apForm->pOwner == DAT_1459d6fb0) {
        DAT_1458e08c8 = apForm;
        DAT_1458e08d8 = apForm->pOwner;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140212540

// @f4 0x1402126e0
namespace f4m_1402126e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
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
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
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
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context

// Sets the thread's memory context while it lives.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }
    unsigned int uiSaved;
};

class TESForm;
class BGSKeyword;
class BGSConstructibleObject;

class TESDataHandler
{
public:
    char cPad00[0xdd0];
    BSTArray<BGSConstructibleObject*> kConstructibleObjects;   // dd0
};

extern TESDataHandler* DAT_1458cf080;   // the data handler
extern BGSKeyword* DAT_1458dfab8;       // the scrappable keyword

namespace Workshop
{
    void InitItemRecipeMaps();
}

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbd78;   // recipe map
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> DAT_1436dbda8;   // recipe map

// The lambda in InitItemRecipeMaps: records one recipe in the maps.
struct AddRecipeToMaps
{
    AddRecipeToMaps(BGSKeyword*& arpScrappableKeyword) : rpScrappableKeyword(arpScrappableKeyword) {}
    BSContainer::ForEachResult FUN_140212850(BGSConstructibleObject* apRecipe) const;
    __forceinline BSContainer::ForEachResult operator()(BGSConstructibleObject* apRecipe) const { return FUN_140212850(apRecipe); }
    BGSKeyword*& rpScrappableKeyword;
};

// src: PC_PDB_2019 0x1402126e0
void Workshop::InitItemRecipeMaps()
{
    MemoryContextScope kScope(0x57);
    DAT_1436dbd78.Clear();
    DAT_1436dbda8.Clear();
    BGSKeyword* pscrappableKeyword = DAT_1458dfab8;
    AddRecipeToMaps kAdd(pscrappableKeyword);
    DAT_1458cf080->kConstructibleObjects.ForEach(kAdd);
}
}   // namespace f4m_1402126e0
