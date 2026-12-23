#include "f4_common.h"
#include <intrin.h>

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in.
// src: PDB 1.10.155 (class name, member name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// Private stand-ins with the members this function uses.
// src: PDB 1.10.155 (class names, member names, enumerators)
class NiObject : public NiRefObject
{
};

class BSTempEffect : public NiObject
{
};

enum ProcessResult
{
    Success = 0,
    Discard = 1,
    EmptyQueue = 2,
};

template <class T, unsigned int N>
class QueueWithOverflow
{
public:
    // src: PC_PDB_2019 0x140d32060
    bool Pop(T& aItem);
};

namespace
{
    struct TempEffectQueuePolicy;

    template <class Policy>
    class ProcessQueuePolicyBase
    {
    public:
        ProcessResult PopProcessedItem(NiPointer<BSTempEffect>& aItem);

        virtual bool ProcessItemImpl(const NiPointer<BSTempEffect>&, NiPointer<BSTempEffect>&) const = 0;

        uint8_t unknown008[0x78];
        QueueWithOverflow<NiPointer<BSTempEffect>, 2048> ItemQueue;
    };

    // src: PDB 1.10.155 0x140d32610 (function name, parameter and local names)
    template <class Policy>
    ProcessResult ProcessQueuePolicyBase<Policy>::PopProcessedItem(NiPointer<BSTempEffect>& aItem)
    {
        NiPointer<BSTempEffect> topItem;
        ProcessResult result = EmptyQueue;
        if (ItemQueue.Pop(topItem))
        {
            result = ProcessItemImpl(topItem, aItem) ? Success : Discard;
        }
        return result;
    }

    template ProcessResult ProcessQueuePolicyBase<TempEffectQueuePolicy>::PopProcessedItem(NiPointer<BSTempEffect>&);
}
