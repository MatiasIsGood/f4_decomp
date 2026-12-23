// src/f4staging/f4blk_1401a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1401ac3e0
namespace f4m_1401ac3e0 {
class TESObjectREFR;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class TESForm
{
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator {
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSInventoryItem
{
public:
    class Stack;

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class HasExtraDataFunctor : public StackDataCompareFunctor
    {
    public:
        HasExtraDataFunctor(uint8_t aeType) : eType(aeType) {}
        virtual bool CompareData(const Stack& arStack);

        uint8_t eType;
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abSkipEquipped, BSPointerHandle<TESObjectREFR> ahContainer);

    TESBoundObject* pObject;
    Stack* pStackData;
};

class ModTimeLeftFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    ModTimeLeftFunctor(float afDelta) : fTimeLeft(0.0f), fDelta(afDelta) {}
    virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);

    float fTimeLeft;   // +0x10
    float fUnused;     // +0x14
    float fDelta;      // +0x18
};

class BGSInventoryList
{
public:
    float ModTorchTimer(float afDelta);

    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> DataA;   // +0x58
    float fCachedWeight;                // +0x70
    uint32_t hOwner;                    // +0x74
    BSReadWriteLock RWLock;             // +0x78
};

// src: PC_PDB_2019 0x1401ac3e0
float BGSInventoryList::ModTorchTimer(float afDelta)
{
    float fTimeLeft = -1.0f;
    BSAutoReadLock lock(&RWLock);
    for (BSTArray<BGSInventoryItem>::iterator it = DataA.begin(), itEnd = DataA.end(); it != itEnd; ++it)
    {
        BGSInventoryItem& rItem = *it;
        if (rItem.pObject && rItem.pObject->formType == 0x22 && HasIndexedStackActivity(&rItem, 0))
        {
            BGSInventoryItem::HasExtraDataFunctor compare(0x27);
            ModTimeLeftFunctor write(afDelta);
            rItem.FindAndWriteStackData(compare, write, false, DAT_1438cce04);
            fTimeLeft = write.fTimeLeft;
            break;
        }
    }
    return fTimeLeft;
}
}   // namespace f4m_1401ac3e0

// @f4 0x1401ac510
namespace f4m_1401ac510 {
// src: PC_PDB_2019 0x1401ac510

class TESBoundObject;
class EnchantmentItem;
class AlchemyItem;
class TESObjectREFR;

extern uint32_t DAT_1438cce04;

template <uint32_t T1 = 21, uint32_t T2 = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : hHandle(arOther.hHandle) {}
    Handle hHandle;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiThreadID;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    class Stack;

    class StackDataCompareFunctor {
    public:
        virtual bool CompareStack(const Stack& arStack) = 0;
        virtual bool UseDefaultStack();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor(bool abFlag1 = true, bool abFlag2 = false)
            : bWriteNeeded(abFlag1), bFlag2(abFlag2) {}
        virtual void WriteStack(TESBoundObject& arBaseObj, Stack& arStack) = 0;
        virtual void WriteExtra();
        bool bWriteNeeded;
        bool bFlag2;
    };

    bool FindAndWriteStackData(
        StackDataCompareFunctor& arCompare,
        StackDataWriteFunctor& arWrite,
        bool abDoNotify,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);

    TESBoundObject* pObject;
    void* spStackData;
};

class ProcessWeaponStrikeMagicFunctor :
    public BGSInventoryItem::StackDataCompareFunctor,
    public BGSInventoryItem::StackDataWriteFunctor {
public:
    ProcessWeaponStrikeMagicFunctor()
        : pEnchantment(nullptr), pPoison(nullptr) {}

    virtual bool CompareStack(const BGSInventoryItem::Stack&);
    virtual void WriteStack(TESBoundObject&, BGSInventoryItem::Stack&);

    EnchantmentItem* pEnchantment;
    AlchemyItem* pPoison;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* ptr = 0) : p(ptr) {}
        T* operator->() const { return p; }
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& other) const { return p != other.p; }
    };
    iterator begin() { if (!size) return iterator(0); return iterator(static_cast<T*>(this->data)); }
    iterator end() { if (!size) return iterator(0); return iterator(static_cast<T*>(this->data) + size); }
};

namespace BGSInventoryListEvent { struct Event; }
template <class T> class BSTEventSink;

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void ProcessWeaponStrikeMagic(
        TESBoundObject* apWeapon,
        EnchantmentItem*& apEnchantmentOUT,
        AlchemyItem*& apPoisonOUT);

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSReadWriteLock RWLock;
};

void BGSInventoryList::ProcessWeaponStrikeMagic(
    TESBoundObject* apWeapon,
    EnchantmentItem*& apEnchantmentOUT,
    AlchemyItem*& apPoisonOUT)
{
    apEnchantmentOUT = nullptr;
    apPoisonOUT = nullptr;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);

    for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator pIter = DataA.begin(), pEnd = DataA.end(); pIter != pEnd; ++pIter) {
        if (pIter->pObject == apWeapon) {
            ProcessWeaponStrikeMagicFunctor functor;
            pIter->FindAndWriteStackData(
                functor,
                functor,
                false,
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >());
            apEnchantmentOUT = functor.pEnchantment;
            apPoisonOUT = functor.pPoison;
            break;
        }
    }
}
}   // namespace f4m_1401ac510

// @f4 0x1401ac610
namespace f4m_1401ac610 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem::GetDisplayFullName)
class BGSInventoryItem
{
public:
    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    void* spStack;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BGSInventoryList::GetDisplayFullName)
class BGSInventoryList
{
public:
    const char* GetDisplayFullName(TESBoundObject* apObj, unsigned int auiStackID) const;

    char cListData[0x58];
    BSTArray<BGSInventoryItem> DataA;    // 0x58
    float fCachedWeight;                 // 0x70
    unsigned int hOwner;                 // 0x74: BSPointerHandle<TESObjectREFR>
    mutable BSReadWriteLock RWLock;      // 0x78
};

// Stops at the first item of the object that gives a display name.
struct FindDisplayNameFunctor
{
    TESBoundObject* pObject;
    unsigned int uiStackID;
    const char*& rpName;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject == pObject)
        {
            rpName = arItem.GetDisplayFullName(uiStackID);
            if (rpName)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// Finds the display name of the first stack of an object in the list.
// src: PC_PDB_2019 0x1401ac610
const char* BGSInventoryList::GetDisplayFullName(TESBoundObject* apObj, unsigned int auiStackID) const
{
    const char* pName = 0;
    BSAutoReadLock kLock(RWLock);
    FindDisplayNameFunctor kFunctor = { apObj, auiStackID, pName };
    DataA.ForEach(kFunctor);
    return pName;
}
}   // namespace f4m_1401ac610

// @f4 0x1401ac6c0
namespace f4m_1401ac6c0 {
struct Object_1401ac6c0 {
    void* key;      
    void* value;    
};

struct Table_1401ac6c0 {
    uint8_t unk00[0x58];
    Object_1401ac6c0* entries;   
    uint8_t unk60[8];
    uint32_t count;             
    uint8_t unk6c[0xc];
    uint64_t lock;              
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_1401a76f0(void* entry, void* arg, uint32_t flags);

struct ReadGuard_1401ac6c0 {
    void* lock;
    explicit ReadGuard_1401ac6c0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_1401ac6c0() { if (lock) FUN_141b10bf0(lock); }
};

void FUN_1401ac6c0(Table_1401ac6c0* table, void* key, void* arg, uint32_t flags)
{
    ReadGuard_1401ac6c0 guard(&table->lock);

    Object_1401ac6c0* end = 0;
    Object_1401ac6c0* begin = 0;
    uint32_t count = table->count;
    if (count != 0) {
        begin = table->entries;
        end = begin + count;
    }

    for (Object_1401ac6c0* entry = begin; entry != end; ++entry) {
        if (entry->key == key) {
            FUN_1401a76f0(entry, arg, flags);
            break;
        }
    }
}
}   // namespace f4m_1401ac6c0

// @f4 0x1401ac7f0
namespace f4m_1401ac7f0 {
// src: PC_PDB_2019 0x1401ac7f0

class TESBoundObject;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriter;
    long iCount;
};

// Holds a read lock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;
};

extern uint32_t DAT_145aa4390;
extern uint32_t DAT_1438cce04;

typedef bool (*ObjectCompare1401ac7f0)(TESBoundObject*, TESBoundObject*);

// The visitor's captures (all by reference).
struct FindAndWrite1401ac7f0 {
    ObjectCompare1401ac7f0* ppfnCompare;
    TESBoundObject** ppObject;
    BGSInventoryItem::StackDataCompareFunctor* pCompare;
    BGSInventoryItem::StackDataWriteFunctor* pWrite;
    uint32_t* phEventSource;
    bool* pbAlwaysContinue;
};

struct ItemArray1401ac7f0;

void FUN_1401af890(ItemArray1401ac7f0* apItems, FindAndWrite1401ac7f0& arFunctor);

class BGSInventoryList {
public:
    void FindAndWriteStackDataForItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
                                      BGSInventoryItem::StackDataWriteFunctor& arWriteFunc,
                                      bool (*apfnCompare)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue);

    uint8_t unk00[0x58];
    uint8_t Items[0x18];
    uint8_t unk70[0x74 - 0x70];
    uint32_t hOwner;
    BSReadWriteLock Lock;
};

// Finds the stack data of the item under the read lock and writes it; events come from the player's inventory only.
void BGSInventoryList::FindAndWriteStackDataForItem(TESBoundObject* apObject,
                                                    BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
                                                    BGSInventoryItem::StackDataWriteFunctor& arWriteFunc,
                                                    bool (*apfnCompare)(TESBoundObject*, TESBoundObject*),
                                                    bool abAlwaysContinue)
{
    uint32_t heventSource = hOwner == DAT_145aa4390 ? DAT_145aa4390 : DAT_1438cce04;
    FindAndWrite1401ac7f0 kFunctor = { &apfnCompare, &apObject, &arCompareFunc, &arWriteFunc, &heventSource,
                                       &abAlwaysContinue };
    BSAutoReadLock kLock(&Lock);
    FUN_1401af890(reinterpret_cast<ItemArray1401ac7f0*>(Items), kFunctor);
}
}   // namespace f4m_1401ac7f0

// @f4 0x1401acaa0
namespace f4m_1401acaa0 {
class TESForm;
class BGSInventoryItem;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class TESObjectREFR;

struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();

    uint32_t writerThread;
    uint32_t lockCount;
};

struct BSAutoWriteLock {
    BSAutoWriteLock(BSReadWriteLock* l) : lock(l) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock* lock;
};

class InventoryFunctor {
public:
    InventoryFunctor() : active(true), stop(false) {}
    virtual bool operator()(BGSInventoryItem& item);

    bool active;
    bool stop;
};

class SetItemOriginalReferenceFunctor : public InventoryFunctor {
public:
    SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR> ref) : originalRef(ref) {}
    virtual bool operator()(BGSInventoryItem& item);

    BSPointerHandle<TESObjectREFR> originalRef;
};

struct SetItemOriginalReferenceVisit {
    TESForm** specificForm;
    bool* overwrite;
    SetItemOriginalReferenceFunctor* functor;
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401af790(SetItemOriginalReferenceVisit& visit);
};

class BGSInventoryList {
public:
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahOriginalRef, bool abOverwrite, TESForm* apSpecificForm);

    uint8_t unk00[0x58];
    InventoryItemArray DataA;               // 0x58
    float fCachedWeight;                    // 0x70
    uint32_t hOwner;                        // 0x74
    BSReadWriteLock RWLock;                 // 0x78
};

// src: PC_PDB_2019 0x1401acaa0
void BGSInventoryList::SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahOriginalRef, bool abOverwrite, TESForm* apSpecificForm)
{
    SetItemOriginalReferenceFunctor functor(ahOriginalRef);
    SetItemOriginalReferenceVisit visit = { &apSpecificForm, &abOverwrite, &functor };
    BSAutoWriteLock writeControl(&RWLock);
    DataA.FUN_1401af790(visit);
}
}   // namespace f4m_1401acaa0
