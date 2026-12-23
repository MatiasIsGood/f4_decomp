// src/f4staging/f4blk_1401a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401ad330
namespace f4m_1401ad330 {
class TESForm;
class TESObjectREFR;
class BGSLoadFormBuffer;

namespace BGSInventoryListEvent {
    struct Event;
}

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

void FUN_141b10930(BSReadWriteLock* apLock); // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* apLock); // BSReadWriteLock::UnlockRead

template <class T>
struct InventoryReadLockPolicy {
    static void Lock(T& arLock) { FUN_141b10930(&arLock); }
    static void Unlock(T& arLock) { FUN_141b10bf0(&arLock); }
};

class BGSChangeFlags {
public:
    uint32_t uiFlags; // 0x00
};

class BGSLoadGameBuffer {
public:
    void* pVftable;      // 0x00
    void* pBuffer;       // 0x08
    uint64_t unk10;      // 0x10
    uint32_t uiSize;     // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t uiPosition; // 0x24
};

class BGSLoadFormData {
public:
    TESForm* GetForm(); // 0x140d06430

    uint32_t uiFormID;             // 0x00
    uint32_t uiSize;               // 0x04
    uint32_t uiUncompressedSize;   // 0x08
    uint32_t pad0C;                // 0x0C
    TESForm* pForm;                // 0x10
    BGSChangeFlags ChangeFlags;    // 0x18
    BGSChangeFlags OldChangeFlags; // 0x1C
    uint16_t usFlags;              // 0x20
    uint8_t cVersion;              // 0x22
    uint8_t pad23[5];              // 0x23
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class BGSInventoryItem {
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer); // 0x1401a6990

    void* pObject; // 0x00
    void* pStack;  // 0x08
};

template <class T>
class InventoryArrayIterator {
public:
    InventoryArrayIterator(T* apItem = 0) : pItem(apItem) {}
    InventoryArrayIterator(const InventoryArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~InventoryArrayIterator() {}

    bool operator!=(const InventoryArrayIterator& arOther) const { return pItem != arOther.pItem; }
    InventoryArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    InventoryArrayIterator<BGSInventoryItem> BeginItems() {
        return InventoryArrayIterator<BGSInventoryItem>(
            DataA.size == 0 ? 0 : static_cast<BGSInventoryItem*>(DataA.data));
    }

    InventoryArrayIterator<BGSInventoryItem> EndItems() {
        return InventoryArrayIterator<BGSInventoryItem>(
            DataA.size == 0 ? 0 : static_cast<BGSInventoryItem*>(DataA.data) + DataA.size);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) {
        BSAutoLock<BSReadWriteLock, InventoryReadLockPolicy> lock(RWLock);
        for (InventoryArrayIterator<BGSInventoryItem> it = BeginItems(), end = EndItems(); it != end; ++it) {
            if (arFunctor(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;                 // 0x58
    float fCachedWeight;                                                     // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    BSReadWriteLock RWLock;                                                  // 0x78
};

// src: PC_PDB_2019 0x1401ad330
void BGSInventoryList::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    TESForm* pForm = apLoadGameBuffer->GetForm();
    BGSChangeFlags savedChangeFlags = apLoadGameBuffer->ChangeFlags;
    BGSChangeFlags savedOldFlags = apLoadGameBuffer->OldChangeFlags;
    uint32_t uiFormID = apLoadGameBuffer->uiFormID;

    apLoadGameBuffer->pForm = 0;
    apLoadGameBuffer->uiFormID = 0;
    apLoadGameBuffer->ChangeFlags.uiFlags = 0x400;
    apLoadGameBuffer->OldChangeFlags.uiFlags = 0;

    ForEach([&](BGSInventoryItem& arItem) {
        arItem.InitLoadGame(apLoadGameBuffer);
        return BSContainer::kContinue;
    });

    apLoadGameBuffer->pForm = pForm;
    apLoadGameBuffer->uiFormID = uiFormID;
    apLoadGameBuffer->ChangeFlags = savedChangeFlags;
    apLoadGameBuffer->OldChangeFlags = savedOldFlags;
}
}   // namespace f4m_1401ad330

// @f4 0x1401ad400
namespace f4m_1401ad400 {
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

class BGSLoadFormBuffer;

class BGSInventoryItem
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apBuffer);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apBuffer);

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
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401ad400
void BGSInventoryList::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.FinishLoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1401ad400

// @f4 0x1401ad570
namespace f4m_1401ad570 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lk;
    BSAutoWriteLock(BSReadWriteLock* l) : lk(l) { lk->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lk) lk->UnlockWrite();
    }
};

class TESObjectREFR;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Handle(o) {}
};

class BGSInventoryItem {
public:
    void* object;
    void* stack;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void RemoveFast(uint32_t index, uint32_t count);
};

namespace BGSInventoryListEvent {
struct Event {
    uint16_t type;
    uint16_t pad02;
    uint32_t ownerHandle;
    void* object;
    uint32_t zero;
    uint32_t index;

    Event(uint16_t t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> owner, void* obj, uint32_t z, uint32_t idx)
        : type(t), ownerHandle(owner.handle), object(obj), zero(z), index(idx) {}
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

class BGSInventoryInterface {
public:
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> owner, uint32_t index, uint32_t newSize);
};

extern "C" BGSInventoryInterface* DAT_1458d4980;

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> items;
    uint32_t pad70;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ownerHandle;
    BSReadWriteLock lock;
};

void FUN_1401ad570(BGSInventoryList* self, uint32_t index) {
    BSAutoWriteLock guard(&self->lock);
    if (index < self->items.size) {
        void* obj = static_cast<BGSInventoryItem*>(self->items.data)[index].object;
        BGSInventoryListEvent::Event ev(3, self->ownerHandle, obj, 0, index);
        self->Notify(ev);
        self->items.RemoveFast(index, 1);
        DAT_1458d4980->HandleItemRemoval(self->ownerHandle, index, self->items.size);
    }
}
}   // namespace f4m_1401ad570

// @f4 0x1401adc30
namespace f4m_1401adc30 {
class HandleManager;
class ExtraDataList;
class BGSEquipSlot;
class TESBoundObject;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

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
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;   // name is a guess
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aiEquipIndex) const;   // src: PC_PDB_2019 0x1403fe4f0
};

class BGSInventoryItem
{
public:
    void SetEquipState(bool abEquipped, const ExtraDataList* apExtra, const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abUnknown1, bool abUnknown2);   // src: PC_PDB_2019 0x1401a6fd0

    TESBoundObject* pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 for TESObjectREFR).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The lambda's enclosing class (the function is in BGSInventoryList.cpp); only the owner handle at +0x74 is used.
class BGSInventoryList
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint32_t uiUnknown70;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hOwner;
};

struct lambda_6706c0046e2f7160a7798cee567b09b0
{
    TESBoundObject*& rpObject;
    BGSInventoryList* pThis;
    ExtraDataList*& rpExtra;
    BGSEquipIndex& rEquipIndex;
    unsigned int& ruiStackID;
    bool& rbFlag;

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x1401adc30
BSContainer::ForEachResult lambda_6706c0046e2f7160a7798cee567b09b0::operator()(BGSInventoryItem& arItem) const
{
    if (arItem.pObject == rpObject)
    {
        NiPointer<TESObjectREFR> spowner;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pThis->hOwner, spowner);
        if (spowner)
            arItem.SetEquipState(true, rpExtra, spowner->GetEquipSlot(rEquipIndex), ruiStackID, rbFlag, false);
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401adc30

// @f4 0x1401adef0
namespace f4m_1401adef0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int m_uiWriterThread;
    unsigned int m_uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aeType) const;

    void* pHead;
    void* pTail;
    void* pPresenceBits;
};

class ExtraDataList
{
public:
    BSPointerHandle<class TESObjectREFR> GetOriginalReferenceHandle() const;

    bool HasType(unsigned char aeType)
    {
        BSAutoReadLock kLock(kExtraRWLock);
        return kBaseList.HasExtra(aeType);
    }

    void* unk00;
    BaseExtraList kBaseList;
    BSReadWriteLock kExtraRWLock;
};

bool ContainsFromAliasExtraData(const ExtraDataList* apList);

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        unsigned int uiCount;
    };
};

namespace StackConditionFunctions
{
    bool IsNotAliased(const BGSInventoryItem::Stack& arStack);
}

// src: PC_PDB_2019 0x1401adef0
bool StackConditionFunctions::IsNotAliased(const BGSInventoryItem::Stack& arStack)
{
    bool bAliased;
    if (ContainsFromAliasExtraData(arStack.spExtra))
        bAliased = true;
    else
    {
        NiPointer<TESObjectREFR> prefrObj = GetReference(arStack.spExtra->GetOriginalReferenceHandle());
        bAliased = prefrObj && prefrObj->QExtraList()->HasType(0x88);
    }
    return !bAliased;
}
}   // namespace f4m_1401adef0
