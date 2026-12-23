// src/f4staging/f4blk_1405d0000_b_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"

// @f4 0x1405db200
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1405db200 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, bases TESForm and BSHandleRefObject, the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class template NiPointer: the constructors, the destructor, the assignment, the conversion, the dereference and getPtr)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    ~NiPointer() { Release(m_pObject); }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) { Manager::GetSmartPointer(arHandle, *this); }
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The handle manager's entry table: 16-byte entries holding the entry bits and the referenced object.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];   // the handle entry table

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.iBits;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || static_cast<uint32_t>(smartPointer->m_uiRefCount) >> 11 != index)
        {
            handle.iBits = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

// src: PDB 1.10.155 (the small-array heap allocator core: members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (an empty base class with a user-declared destructor)
template <class T>
class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

// src: PDB 1.10.155 (class template BSTArrayIterator: operator!=, operator==, operator* and operator++)
template <class T>
class BSTArrayIterator : private BSTArrayIteratorBase<T>
{
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    bool operator==(const BSTArrayIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArray over the shared allocator and base: begin, end, operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(pbegin()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(pend()); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

protected:
    T* pbegin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer());
    }

    T* pend()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer()) + size;
    }
};

// src: PDB 1.10.155 (class template BSTSmallArray over BSTArray with the small-array heap allocator)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PC_PDB_2019 (LockForWrite and UnlockWrite); src: PDB 1.10.155 (members, the size 0x8)
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// src: PDB 1.10.155 (class BGSDynamicPersistenceManager, the nested RefPromoteAutoLock struct of size 0x1 and its constructor and destructor)
class BGSDynamicPersistenceManager {
public:
    class RefPromoteAutoLock {
    public:
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
    };
};

// src: PDB 1.10.155 (class BGSBaseAlias, the size 0x28, and UpdateLinkedAliases)
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    void UpdateLinkedAliases() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (class BGSRefAlias over BGSBaseAlias, the size 0x48)
class BGSRefAlias : public BGSBaseAlias {
public:
    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (class BGSRefCollectionAlias over BGSRefAlias, the member ucMaxInitialCount, the size 0x50)
class BGSRefCollectionAlias : public BGSRefAlias {
public:
    unsigned char ucMaxInitialCount;   // 48
    uint8_t unknown049[7];
};

// src: PC_PDB_2019 0x1405db200 (ClearRefCollectionAlias); src: PDB 1.10.155 (class TESQuest, the members
// hAliasedHandlesA, AliasAccessLock and uiTotalRefsAliased, the size 0x2f0)
class TESQuest : public TESForm {
public:
    void ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias);

protected:
    void ClearAliasFromRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;

public:
    uint8_t unknown020[0x98];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    uint8_t unknown0d8[0x1d8];
    uint32_t uiTotalRefsAliased;
};

// src: PC_PDB_2019 0x1405db200
void TESQuest::ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias)
{
    BGSDynamicPersistenceManager::RefPromoteAutoLock promotelocker;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasAccessLock);
    unsigned int uiIndex = GetAliasIndex(arAlias);
    if (uiIndex != 0xFFFFFFFF) {
        for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : hAliasedHandlesA[uiIndex]) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            if (spref)
                ClearAliasFromRef(arAlias, *spref);
        }
        BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiIndex];
        uiTotalRefsAliased -= handles.size;
        handles.Clear(true);
    }
    arAlias.UpdateLinkedAliases();
}
}   // namespace f4m_1405db200
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
