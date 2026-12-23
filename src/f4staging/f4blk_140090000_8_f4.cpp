// src/f4staging/f4blk_140090000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1400983b0
namespace f4m_1400983b0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Flags = 0xa0
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

enum EXTRA_FLAGS_ENUM {
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraFlags : public BSExtraData {
public:
    ExtraFlags() : BSExtraData(kExtraData_Flags), uiFlags(0) {}
    virtual ~ExtraFlags();

    uint32_t uiFlags;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400983b0
void ExtraDataList::SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraFlags* pExtra = static_cast<ExtraFlags*>(ExtraData.GetByType(kExtraData_Flags));
    if (pExtra) {
        if (abValue)
            pExtra->uiFlags |= aeFlag;
        else
            pExtra->uiFlags &= ~aeFlag;
        if (pExtra->uiFlags == 0) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        }
    } else if (abValue) {
        pExtra = new ExtraFlags();
        ExtraData.AddExtra(pExtra);
        pExtra->uiFlags |= aeFlag;
    }
}
}   // namespace f4m_1400983b0

// @f4 0x1400987f0
namespace f4m_1400987f0 {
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

class TESForm
{
public:
    virtual ~TESForm();

    bool QFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned int uiType;
};

// The reference an inventory item's extra data came from (type 0x1c).
struct ExtraReferenceHandle : public BSExtraData
{
    BSPointerHandle<TESObjectREFR> hContainerRef;
};

// The aliases a reference fills (type 0x88).
namespace TESObjectREFRDef
{
class IAliasFunctor;
}

struct ExtraAliasInstanceArray : public BSExtraData
{
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& arFunctor);

    void* pAliases;
    unsigned int uiCapacity;
    unsigned int uiCount;
};

class ExtraDataList
{
public:
    void ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arkFunctor) const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
};

// src: PC_PDB_2019 0x1400987f0
void ExtraDataList::ForEachAliasInExtraInstanceArray(TESObjectREFRDef::IAliasFunctor& arkFunctor) const
{
    ExtraReferenceHandle* pRefHandle = static_cast<ExtraReferenceHandle*>(GetExtraData(0x1c));
    const BSPointerHandle<TESObjectREFR> hRef = pRefHandle ? BSPointerHandle<TESObjectREFR>(pRefHandle->hContainerRef)
                                                           : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
    NiPointer<TESObjectREFR> spref = GetReference(hRef);
    ExtraAliasInstanceArray* pAliases;
    if (spref && spref->QFlag5())
        pAliases = static_cast<ExtraAliasInstanceArray*>(spref->QExtraList()->GetExtraData(0x88));
    else
        pAliases = static_cast<ExtraAliasInstanceArray*>(GetExtraData(0x88));
    if (pAliases)
        pAliases->ForEachAlias(arkFunctor);
}
}   // namespace f4m_1400987f0

// @f4 0x1400989a0
namespace f4m_1400989a0 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class ExtraDataList;

class TESForm
{
public:
	virtual ~TESForm();
	void* pSourceFiles;
	unsigned int iFormFlags;
	unsigned int iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	bool GetFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class TESObjectREFR : public TESForm
{
public:
	BSHandleRefObject handleRefObject;
	char pad30[0x100 - 0x30];
	ExtraDataList* pExtraList;
	void DecRefCount() { handleRefObject.DecRefCount(); }
};

template<class T>
class NiPointer
{
public:
	T* m_pObject;
	NiPointer() : m_pObject(0) {}
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }
};

template<int A, int B>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template<class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	H handle;
};

class HandleManager;

template<class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& ptr);
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

struct BSExtraData
{
	virtual ~BSExtraData();
	BSExtraData* pNext;
	uint16_t flags;
	uint8_t type;
};

struct ExtraReferenceHandle : BSExtraData
{
	BSPointerHandle<TESObjectREFR> hRef;
};

struct ExtraAliasInstanceArray : BSExtraData
{
	bool HasQuestObject() const;
};

class ExtraDataList
{
public:
	BSExtraData* GetByType(unsigned char type);
	bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 0x1400989a0
bool ExtraDataList::HasQuestObjectAlias() const
{
	ExtraReferenceHandle* pExtra = (ExtraReferenceHandle*)const_cast<ExtraDataList*>(this)->GetByType(0x1c);
	BSPointerHandle<TESObjectREFR> handle = pExtra ? BSPointerHandle<TESObjectREFR>(pExtra->hRef) : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
	NiPointer<TESObjectREFR> spref;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
	ExtraAliasInstanceArray* pAliases;
	if (spref && spref->GetFlag5()) pAliases = (ExtraAliasInstanceArray*)spref->pExtraList->GetByType(0x88);
	else pAliases = (ExtraAliasInstanceArray*)const_cast<ExtraDataList*>(this)->GetByType(0x88);
	return pAliases && pAliases->HasQuestObject();
}
}   // namespace f4m_1400989a0

// @f4 0x140098a70
namespace f4m_140098a70 {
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

class TESForm
{
public:
    virtual ~TESForm();

    bool QFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned int uiType;
};

// The reference an inventory item's extra data came from (type 0x1c).
struct ExtraReferenceHandle : public BSExtraData
{
    BSPointerHandle<TESObjectREFR> hContainerRef;
};

// The aliases a reference fills (type 0x88).
// The alias instance array's heap block (pointer and capacity) and its count.
struct AliasInstanceBlock
{
    void* pAliases;
    unsigned int uiCapacity;
};

struct ExtraAliasInstanceArray : public BSExtraData
{
    AliasInstanceBlock kBlock;
    unsigned int uiCount;
};

class ExtraDataList
{
public:
    bool HasAlias() const;
    BSExtraData* GetExtraData(unsigned char aeType) const;
};

// src: PC_PDB_2019 0x140098a70
bool ExtraDataList::HasAlias() const
{
    ExtraReferenceHandle* pRefHandle = static_cast<ExtraReferenceHandle*>(GetExtraData(0x1c));
    const BSPointerHandle<TESObjectREFR> hRef = pRefHandle ? BSPointerHandle<TESObjectREFR>(pRefHandle->hContainerRef)
                                                           : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
    NiPointer<TESObjectREFR> spref = GetReference(hRef);
    ExtraAliasInstanceArray* pAliases;
    if (spref && spref->QFlag5())
        pAliases = static_cast<ExtraAliasInstanceArray*>(spref->QExtraList()->GetExtraData(0x88));
    else
        pAliases = static_cast<ExtraAliasInstanceArray*>(GetExtraData(0x88));
    return pAliases && pAliases->uiCount != 0;
}
}   // namespace f4m_140098a70
