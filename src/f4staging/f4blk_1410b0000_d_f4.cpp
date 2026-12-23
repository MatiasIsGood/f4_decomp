// src/f4staging/f4blk_1410b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1410bd660
namespace f4m_1410bd660 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1410bd660
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_1410bd660 { void* pCapture; };

template <class F> struct MapVisitor_1410bd660
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap_1410bd660
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void FUN_1410bdea0(MapVisitor_1410bd660<Lambda_1410bd660>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap_1410bd660 kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor_1410bd660<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.FUN_1410bdea0(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda_1410bd660>(Lambda_1410bd660&);
}   // namespace f4m_1410bd660

// @f4 0x1410bd7e0
namespace f4m_1410bd7e0 {
// FUN_1410bd7e0: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bcef0 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bcef0(Container* container, Visitor& visitor);

uint32_t FUN_1410bd7e0(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bcef0(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd7e0

// @f4 0x1410bd870
namespace f4m_1410bd870 {
// FUN_1410bd870: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bd040 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bd040(Container* container, Visitor& visitor);

uint32_t FUN_1410bd870(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bd040(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd870

// @f4 0x1410bd900
namespace f4m_1410bd900 {
// FUN_1410bd900: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bd150 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bd150(Container* container, Visitor& visitor);

uint32_t FUN_1410bd900(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bd150(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd900

// @f4 0x1410bd990
namespace f4m_1410bd990 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown1410bd990Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown1410bd990Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        int iValue = static_cast<const Unknown1410bd990Form*>(arItem.pObject)->cData2CF;
        bool bFound = false;
        if (iValue >= -1 && iValue <= 6)
            bFound = true;
        *rpbFound = bFound;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bd990
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown1410bd990Lambda>(unsigned char aeFormType, const Unknown1410bd990Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd990

// @f4 0x1410bda90
namespace f4m_1410bda90 {
// FUN_1410bda90: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bd2e0 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bd2e0(Container* container, Visitor& visitor);

uint32_t FUN_1410bda90(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bd2e0(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bda90

// @f4 0x1410bdbb0
namespace f4m_1410bdbb0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown1410bdbb0Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown1410bdbb0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        uint8_t ucValue = static_cast<const Unknown1410bdbb0Form*>(arItem.pObject)->cData2CF;
        *rpbFound = ucValue >= 7 && ucValue <= 9;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bdbb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown1410bdbb0Lambda>(unsigned char aeFormType, const Unknown1410bdbb0Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bdbb0

// @f4 0x1410bdcb0
namespace f4m_1410bdcb0 {
// FUN_1410bdcb0: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bd4a0 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bd4a0(Container* container, Visitor& visitor);

uint32_t FUN_1410bdcb0(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bd4a0(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bdcb0

// @f4 0x1410bddd0
namespace f4m_1410bddd0 {
// FUN_1410bddd0: under the owner's spin lock, hands the owner's container and the visitor to FUN_1410bd5e0 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1410bd5e0(Container* container, Visitor& visitor);

uint32_t FUN_1410bddd0(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1410bd5e0(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bddd0
