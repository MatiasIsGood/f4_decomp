#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long IncRefCount() { return _InterlockedIncrement(&m_uiRefCount); }

    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    long m_uiRefCount;   // +0x08
};

class NiObject : public NiRefObject {};
class NiAVObject;
class NiNode;
class TESObjectCELL;
class BGSImpactData;
class BGSDecalEmitter;

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiPoint3 { public: float x, y, z; };
class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3]; // Three rows of the rotation matrix.
};
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// Field names are inferred from construction and update.
class BSTempEffect : public NiObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

class BSTempEffectParticle : public BSTempEffect
{
public:
    NiPointer<NiAVObject> spObject;
    void* uiUnknown38; // meaning unknown
    void* pModelEntry;
    NiPointer<NiNode> spParent;
    NiMatrix3 rotation;
    NiPoint3 position;
    float scale;
    unsigned int uiFlags;
    NiPointer<NiAVObject> spAttachObject;
    NiTransform transform;
    BGSImpactData* pImpactData;
    BGSDecalEmitter* pEmitter;
};

class BGSDecalEmitter
{
public:
    void Update();
    ~BGSDecalEmitter() { spParticle = 0; }
    int iRemaining;
    bool bFinished;
    BGSImpactData* pImpactData;
    NiPointer<BSTempEffectParticle> spParticle;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    // Guess: the assignment operator is assumed to test for self-assignment.
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex)
    {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + auiIndex);
    }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_71b4343a3c6e1fc0801a7f26dcc8666e
{
    BSContainer::ForEachResult operator()(BGSDecalEmitter*& pEmitter, bool& bRemove) const
    {
        bRemove = false;
        if (pEmitter)
        {
            pEmitter->Update();
            if (pEmitter->bFinished)
            {
                pEmitter->spParticle->pEmitter = 0;
                delete pEmitter;
                bRemove = true;
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140184800
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*curr, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>::ConditionalRemove<lambda_71b4343a3c6e1fc0801a7f26dcc8666e>(const lambda_71b4343a3c6e1fc0801a7f26dcc8666e&, bool);
