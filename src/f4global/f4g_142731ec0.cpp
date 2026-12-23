#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// src: PC_PDB_2019 0x142731ec0 (function name, parameter name and the locals)
// src: PDB 1.10.155 (class, member, method and template argument names; layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

inline void BSSpinLock::Lock(const char*) throw()
{
    const uint32_t currentThread = GetCurrentThreadId();
    if (owningThread == currentThread)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(const_cast<uint32_t*>(&lockCount)));
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&lockCount)), 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        owningThread = currentThread;
        _mm_mfence();
    }
}

class BSPrecisionTimer
{
public:
    static __int64 GetTimer() throw();
};



extern float DAT_143845850; // the timer tick scale

namespace BSScript
{
namespace Internal
{
class CodeTasklet
{
public:
    void Process() throw();
};
}
}

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() { pCurrent[0] = 0; }
    BSTArrayConstIterator(const T* apItem) { pCurrent[0] = apItem; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent[0] != arOther.pCurrent[0]; }
    bool operator==(const BSTArrayConstIterator& arOther) const { return pCurrent[0] == arOther.pCurrent[0]; }
    const T& operator*() const { return *pCurrent[0]; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent[0];
        return *this;
    }
    const T* pCurrent[1];
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator() : BSTArrayConstIterator<T>() {}
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    BSTArrayIterator(const BSTArrayConstIterator<T>& arOther) : BSTArrayConstIterator<T>(arOther) {}
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent[0];
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent[0]); }
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() throw() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
    unsigned int QSize() const { return size; }

    template <class TCopyElement, class TCopyAllocator>
    bool CopyTo(BSTArray<TCopyElement, TCopyAllocator>& arDestArray) const throw();

    void Clear(bool abFreeMemory) throw()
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
};

// src: PDB 1.10.155 (class BSScrapArray, size 0x20; base BSTArray with the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BSScript
{
namespace Internal
{
// src: PDB 1.10.155 (class BSScript::Internal::VirtualMachine, size 0xc080; members at their offsets)
class VirtualMachine
{
public:
    virtual void UpdateTasklets(float aUpdateBudget) throw();

    uint8_t unknown000[0x238];
    BSSpinLock kFuncQueueLock;
    uint8_t unknown248[0x8058];
    BSTArray<BSScript::Internal::CodeTasklet*, BSTArrayHeapAllocator> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    uint8_t unknown82BC[0x27C4];
};
}
}

// src: PC_PDB_2019 0x142731ec0
void BSScript::Internal::VirtualMachine::UpdateTasklets(float aUpdateBudget) throw()
{
    __int64 iStartTime = BSPrecisionTimer::GetTimer();
    __int64 iBudgetTicks = static_cast<__int64>(DAT_143845850 * aUpdateBudget);
    bool bContinue = true;
    while (bContinue)
    {
        BSScrapArray<BSScript::Internal::CodeTasklet*> localTaskCopy;
        {
            kFuncQueueLock.Lock();
            VMTaskA.CopyTo(localTaskCopy);
            if (VMTaskA.QBuffer()) VMTaskA.size = 0;
            kFuncQueueLock.Unlock();
        }
        for (BSScript::Internal::CodeTasklet* pTasklet : localTaskCopy)
        {
            pTasklet->Process();
        }
        bContinue = localTaskCopy.QSize() > 0 && BSPrecisionTimer::GetTimer() - iStartTime <= iBudgetTicks;
    }
}
