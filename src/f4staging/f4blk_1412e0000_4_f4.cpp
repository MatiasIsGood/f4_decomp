// src/f4staging/f4blk_1412e0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x1412e4180
namespace f4m_1412e4180 {
// GameScript::HandlePolicy::HandleSaveLoadRemap: records that a form ID saved in the game maps to a new one on load.

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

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

protected:
    template <class> friend class BSTScatterTableKernel;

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

private:
    void Rehash();

protected:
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        void HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID);

        void* pVtable;                                              // 00
        unsigned char ucUnk08[0x70 - 0x08];                         // 08
        BSSpinLock kRemapLock;                                      // 70
        BSTHashMap<unsigned int, unsigned int> kSaveLoadRemap;      // 78 (table at 80)
    };
}

// src: PC_PDB_2019 0x1412e4180
void GameScript::HandlePolicy::HandleSaveLoadRemap(unsigned int aOldFormID, unsigned int aNewFormID)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kRemapLock);
    kSaveLoadRemap.SetAt(aOldFormID, aNewFormID);
}
}   // namespace f4m_1412e4180

// @f4 0x1412e4cf0
namespace f4m_1412e4cf0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESContainer;

class TESFile;
class TESBoundObject;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TBO_InstanceData;
class TESObjectREFR;
template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T0, class T1, template <class, class> class T2> class BSTHashMap;

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its virtual functions up to IsReference, named as in the shared TESForm.h.
// Overloaded virtual functions are laid out in reverse order, so the non-const IsReference is declared first to sit at +0x198)
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * __formal);
    virtual bool LoadPartial(TESFile * __formal);
    virtual bool LoadEdit(TESFile * apFile);
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;
    virtual void unresolved_vfunc_16();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);
    virtual void Revert(BGSLoadFormBuffer * __formal);
    virtual void InitItemImpl();
    virtual TESFile * GetRevertFile() const;
    virtual TESFile * GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile * __formal);
    virtual void SavePreviewTransform(CHUNK_ID __formal);
    virtual void LoadPreviewTransform(TESFile * __formal);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();   // +0x198
    virtual const TESObjectREFR* IsReference() const;   // +0x190

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char pad_001b[0x5];
};

TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cOBJ_REFR[0xc8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr);   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    FUN_14000ac90(arHandle, spRefr);
    return spRefr;
}

namespace GameScript
{
    namespace
    {
        // Looks through a container's inventory for the stack with an inventory ID and keeps its original reference.
        struct InventoryObjectRefrVisitor
        {
            // Keeps the original reference of a stack with the inventory ID.
            BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
            {
                ExtraDataList* pExtra = arStack.spExtra;
                unsigned short usStackID = 0;
                unsigned int uiOwnerFormID = 0;
                pExtra->GetUniqueID(usStackID, uiOwnerFormID);
                if (usStackID == usInventoryID)
                {
                    NiPointer<TESObjectREFR> spRefr(GetSmartPointer(pExtra->GetOriginalReferenceHandle()));
                    pRefr = spRefr;
                    eResult = BSContainer::Stop;
                }
                return eResult;
            }

            TESObjectREFR* pRefr;
            BSContainer::ForEachResult eResult;
            unsigned short usInventoryID;
        };

        // The container lambda: visits the base container's objects through the scratch item.
        struct ContainerObjectVisitor
        {
            BGSInventoryItem& rScratchItem;
            InventoryObjectRefrVisitor& rFunctor;
        };
    }

    void FUN_1412e5f60(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

    namespace
    {
        // The reference an inventory object (a container's stack with the inventory ID) came from.
        // src: PC_PDB_2019 0x1412e4cf0
        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID)
        {
            TESObjectREFR* pRefr = 0;
            TESForm* pForm = FUN_140152c90(auiContainerID);
            TESObjectREFR* pContainerRef = pForm ? pForm->IsReference() : 0;
            if (pContainerRef)
            {
                InventoryObjectRefrVisitor kvisitor = { 0, BSContainer::Continue, ausInventoryID };
                BGSInventoryList* pList = pContainerRef->pInventoryList;
                if (pList)
                {
                    BSAutoReadLock kLock(pList->rwLock);
                    for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
                    {
                        BSContainer::ForEachResult eStackResult = BSContainer::Continue;
                        for (const BGSInventoryItem::Stack* pStack = it->pStackData; eStackResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                            eStackResult = kvisitor(*pStack);
                        if (kvisitor.eResult != BSContainer::Continue)
                            break;
                    }
                }
                else
                {
                    TESContainer* pContainer = FUN_1404011f0(pContainerRef);
                    if (pContainer)
                    {
                        ContainerObjectVisitor kContainerVisitor = { BGSInventoryItem::GetScratchItem(), kvisitor };
                        FUN_1412e5f60(pContainer, kContainerVisitor);
                    }
                }
                pRefr = kvisitor.pRefr;
            }
            return pRefr;
        }
    }
}
}   // namespace f4m_1412e4cf0

// @f4 0x1412e4f60
namespace f4m_1412e4f60 {
class TESObjectREFR : public TESForm {
  public:
    bool IsFlagSet(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual TESObjectREFR *GetObjectForHandle(unsigned type, uint64_t handle);
};
class IVirtualMachine {
  public:
    virtual ~IVirtualMachine();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual IObjectHandlePolicy *GetObjectHandlePolicy();
    volatile long refCount;
};
} // namespace BSScript
struct VMRef {
    BSScript::IVirtualMachine *pObject;
    VMRef(BSScript::IVirtualMachine *const &src) : pObject(0) {
        if (src) {
            pObject = src;
            _InterlockedIncrement(&pObject->refCount);
        }
    }
    ~VMRef() {
        if (pObject) {
            long refs = _InterlockedDecrement(&pObject->refCount);
            if (!refs)
                delete pObject;
        }
    }
    BSScript::IVirtualMachine *operator->() const { return pObject; }
};
struct GameVM {
    char eventSinks[0xb0];
    BSScript::IVirtualMachine *impl;
};
extern GameVM *DAT_1458d3308;
class BSInputEnableLayer {
  public:
    unsigned uiLayerID;
    long iRefCount;
    unsigned DecRef();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->iRefCount);
    }
    static void Release(T *p) {
        if (p && !p->DecRef())
            MemoryManager::Instance().Deallocate(p, false);
    }
    T *ptr;
};
class BSInputEnableManager {
  public:
    bool GetLayerFromIDAlways(unsigned, BSTSmartPointer<BSInputEnableLayer> &);
};
class BGSDynamicPersistenceManager {
  public:
    bool PromoteReference(TESObjectREFR *, TESForm *);
};
extern BSInputEnableManager *DAT_1458d0780;
extern BGSDynamicPersistenceManager *DAT_1458d0888;
typedef BSTSmartPointer<BSInputEnableLayer> LayerPtr;
extern bool FUN_1412e4f40(const LayerPtr &, unsigned);
extern TESForm *FUN_140152c90(unsigned);
extern BSTArrayHeapAllocator DAT_145adcab0;
extern BSTArrayBase DAT_145adcac0;

static inline bool ContainsLayer(unsigned id) {

    unsigned found = -1;
    unsigned count = DAT_145adcac0.size;
    if (count) {
        LayerPtr *items = static_cast<LayerPtr *>(DAT_145adcab0.data);
        for (unsigned i = 0; i < count && found == -1; ++i)
            if (FUN_1412e4f40(items[i], id))
                found = i;
    }
    return found != -1;
}
static inline void AppendLayer(LayerPtr &pinputLayer) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_145adcab0);
    unsigned index = DAT_145adcac0.AddUninitialized(functor, DAT_145adcab0.capacity, sizeof(LayerPtr));
    if (index != -1)
        new (static_cast<LayerPtr *>(DAT_145adcab0.data) + index) LayerPtr(pinputLayer);
}
static inline BSInputEnableLayer *LookupLayer(uint64_t auiHandle, LayerPtr &pinputLayer) {
    unsigned layerID = static_cast<unsigned>(auiHandle >> 48) == 3 ? static_cast<unsigned>(auiHandle) : -1;
    return DAT_1458d0780->GetLayerFromIDAlways(layerID, pinputLayer) ? pinputLayer.ptr : 0;
}
namespace GameScript {
// src: PC_PDB_2019 0x1412e4f60
bool PersistObject(uint64_t auiHandle) {
    VMRef vm(DAT_1458d3308->impl);
    TESObjectREFR *ref = vm->GetObjectHandlePolicy()->GetObjectForHandle(0x40, auiHandle);
    bool persisted = ref != 0;
    if (persisted) {
        if (!ref->IsFlagSet(21))
            DAT_1458d0888->PromoteReference(ref, FUN_140152c90(0x28a));
        else
            persisted = false;
    } else {
        LayerPtr pinputLayer;

        persisted = true;
        BSInputEnableLayer *held = LookupLayer(auiHandle, pinputLayer);
        if (!held || !ContainsLayer(held->uiLayerID)) {
            if (held)
                AppendLayer(pinputLayer);
            held = pinputLayer.ptr;
        }
        LayerPtr::Release(held);
    }
    return persisted;
}
} // namespace GameScript
}   // namespace f4m_1412e4f60
