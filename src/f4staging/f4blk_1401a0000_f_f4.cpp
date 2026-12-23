// src/f4staging/f4blk_1401a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401afbd0
namespace f4m_1401afbd0 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class BGSSaveFormBuffer;

class SaveGameFunctor
{
public:
    BGSSaveFormBuffer* pSaveGameBuffer;
};

class BGSInventoryItem
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FUN_1401afbd0(SaveGameFunctor& arFunctor) const;

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }};

// src: PC_PDB_2019 0x1401afbd0 (BGSInventoryList::ForEach<SaveGameFunctor>; a member template, so placeholder name)
void BGSInventoryList::FUN_1401afbd0(SaveGameFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (const BGSInventoryItem& item : *this)
        item.SaveGame(arFunctor.pSaveGameBuffer);
}
}   // namespace f4m_1401afbd0

// @f4 0x1401afc60
namespace f4m_1401afc60 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
    void* pFiles;
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject : public TESForm {};
// TESForm::GetFormComponent, mutable overload.
BaseFormComponent* FUN_140154b60(TESForm*, unsigned);

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class A, class B, class C> unsigned Add(A, B, C);
};

class TBO_InstanceData;
class BSExtraData;
class BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLockCount;
};
class BSIntrusiveRefCounted {
    unsigned uiRefCount;
};
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned int, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct INSTANCE_FILTER;
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent {
public:
    BSTArray<Item*> items;
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject&, ExtraDataList&, const INSTANCE_FILTER*, bool);
};
} }

namespace BGSInventoryListEvent { class Event; }
template<class T> class BSTEventSink;
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BGSInventoryItem;
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    BSTArray<BGSInventoryItem> Items; // inferred name
    void AddItem(TESBoundObject*, unsigned, ExtraDataList*, unsigned short);
};

class ContainerObject {
public:
    int iCount;
    TESBoundObject* pObject;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned uiNumContainerObjects;
    template<class F> BSContainer::ForEachResult ForEachContainerObject(const F& arFunc) const;
};

struct lambda_3e19872cdd7ba1f74cc79c25dd728fb9 {
    BGSInventoryList* pThis;
    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        if (entry) {
            typedef BGSMod::Template::Items Items;
            Items* templates = static_cast<Items*>(FUN_140154b60(entry->pObject, 'TJBO'));
            if (templates && templates->items.size) {
                for (int i = 0; i < entry->iCount; ++i) {
                    ExtraDataList* extra = new ExtraDataList;
                    Items::CreateInstanceDataForObjectAndExtra(*entry->pObject, *extra, 0, false);
                    extra->CreateInstanceData(entry->pObject, true);
                    pThis->AddItem(entry->pObject, 1, extra, 0);
                }
            } else if (entry->pObject->cFormType != 0x38) {
                ExtraDataList* extra = new ExtraDataList;
                unsigned count = entry->iCount;
                pThis->Items.Add(entry->pObject, extra, count < 1 ? 1u : count);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1401afc60
template<class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc) const {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (unsigned i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_3e19872cdd7ba1f74cc79c25dd728fb9&) const;
}   // namespace f4m_1401afc60
