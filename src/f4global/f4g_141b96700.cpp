// src: PC_PDB_2019 0x141b96700
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class NiCloningProcess;

class NiExtraData : public NiRefObject {
public:
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual NiExtraData* Clone(NiCloningProcess& arCloning);
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual bool CanClone();
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* pObject) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

struct ExtraArray : BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> {
    struct iterator : public BSTArrayIteratorBase {
        NiPointer<NiExtraData>* ptr;
        iterator(NiPointer<NiExtraData>* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        NiPointer<NiExtraData>& operator*() const { return *ptr; }
    };
    iterator begin() {
        NiPointer<NiExtraData>* first = 0;
        if (size) {
            first = static_cast<NiPointer<NiExtraData>*>(QBuffer());
        }
        return iterator(first);
    }
    iterator end() {
        NiPointer<NiExtraData>* last;
        if (!size) {
            last = 0;
        } else {
            last = static_cast<NiPointer<NiExtraData>*>(QBuffer()) + size;
        }
        return iterator(last);
    }
};

void FUN_141b10930(BSReadWriteLock* pLock);
void FUN_141b10bf0(BSReadWriteLock* pLock);
struct LockBits { uint32_t uiWriterThread; volatile uint32_t uiLock; };
LockBits* FUN_141b10910(BSReadWriteLock* pLock);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        FUN_141b10930(pLock);
    }
    ~BSAutoReadLock() {
        if (pLock) {
            FUN_141b10bf0(pLock);
        }
    }

    BSReadWriteLock* pLock;
};

class NiExtraDataContainer {
public:
    __forceinline NiExtraDataContainer(unsigned int uiInitialSize) {
        ExtraA.InitialReserve(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ExtraA),
            uiInitialSize,
            sizeof(NiPointer<NiExtraData>));
        *FUN_141b10910(&Lock);
    }

    NiExtraDataContainer* Clone(NiCloningProcess& arCloning);

    ExtraArray ExtraA;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141b96700
NiExtraDataContainer* NiExtraDataContainer::Clone(NiCloningProcess& arCloning) {
    BSAutoReadLock kLock(Lock);

    NiExtraDataContainer* pkClone = 0;
    unsigned int uiCloneable = 0;
    for (auto& rExtra : ExtraA) {
        if (rExtra->CanClone()) {
            uiCloneable++;
        }
    }

    if (uiCloneable) {
        void* pMem = MemoryManager::Instance().Allocate(sizeof(NiExtraDataContainer), 0, false);
        pkClone = pMem ? new (pMem) NiExtraDataContainer(uiCloneable) : 0;

        for (auto& rExtra : ExtraA) {
            if (rExtra && rExtra->CanClone()) {
                NiExtraData* pkCloned = rExtra->Clone(arCloning);
                unsigned int uiIndex = pkClone->ExtraA.AddUninitialized(
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pkClone->ExtraA),
                    pkClone->ExtraA.QAllocSize(),
                    sizeof(NiPointer<NiExtraData>));
                if (uiIndex != static_cast<unsigned int>(-1)) {
                    NiPointer<NiExtraData>* pSlot =
                        static_cast<NiPointer<NiExtraData>*>(pkClone->ExtraA.QBuffer()) + uiIndex;
                    new (pSlot) NiPointer<NiExtraData>(pkCloned);
                }
            }
        }
    }

    return pkClone;
}
