// src/f4staging/f4blk_142800000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x14280fe80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14280fe80 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14280fe80 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts and virtual slots of the
// stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
// src: PDB 1.10.155 (enum ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_RENDER_SHADOWS = 0x1b
};

// The thread's present memory context (src: PDB 1.10.155); a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiLight;

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class TPointedObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TPointedObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator TPointedObject*() const { return m_pObject; }
    TPointedObject* operator->() const { return m_pObject; }

    TPointedObject* m_pObject;
};

// src: PDB 1.10.155 (base, virtual destructor, the spLight member at its offset, GetLight; the size, 0x190)
class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();

    NiLight* GetLight() const { return spLight; }

private:
    uint8_t unknown010[0xa8];
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0xd0];
};

// src: PDB 1.10.155 (a stand-in base carrying the iterator destructor)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// src: PDB 1.10.155 (class template, member, the constructors, the comparison, the dereference and the increment)
template <class TIteratorValue>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(TIteratorValue* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}
    template <class TIteratorArray>
    BSTArrayIterator(TIteratorArray& arArray, unsigned int aiIndex)
    {
        if (arArray.size == 0)
            pCurrent = 0;
        else
            pCurrent = static_cast<TIteratorValue*>(arArray.QBuffer()) + aiIndex;
    }

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    TIteratorValue& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    TIteratorValue* pCurrent;
};

// src: PDB 1.10.155 (class template, bases, begin, end, Add, Remove, RemoveAt, the private GetIndex and ConditionalRemove with their parameters)
template <class TArrayValue, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<TArrayValue> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<TArrayValue*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<TArrayValue*>(this->QBuffer()) + size); }

    unsigned int Add(const TArrayValue& aValue);
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    iterator RemoveAt(iterator aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // __forceinline: measured need; written as a plain inline member the call stays out of line here (225 B against the game's 409 B).
    template <class TConditionalRemoveFunctor>
    __forceinline void ConditionalRemove(TConditionalRemoveFunctor& aFunctor)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
                it = RemoveAt(it);
            else
                ++it;
        }
    }

private:
    unsigned int GetIndex(iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<TArrayValue*>(this->QBuffer()));
    }
};

// src: PDB 1.10.155 (the members lLightQueueAdd, lLightQueueRemove, SSNLightQueueCrit and bAllowLightRemoveQueues at their offsets; the size, 0x330; the other ranges are gaps named by their offset)
class ShadowSceneNode
{
public:
    void RemoveLight(const NiPointer<BSLight>& apSSLight);

private:
    uint8_t unknown000[0x1a0];
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    uint8_t unknown1d8[0x140];
    bool bAllowLightRemoveQueues;
    uint8_t unknown319[0x17];
};

// Removes the light from the add queue if it is queued there (settling for the same underlying light), otherwise queues
// it for removal instead.
void ShadowSceneNode::RemoveLight(const NiPointer<BSLight>& apSSLight)
{
    bool bfound = false;

    if (!apSSLight)
        return;

    if (!bAllowLightRemoveQueues)
        return;

    SSNLightQueueCrit.Lock(0);

    bfound = false;
    auto removeQueued = [&](const NiPointer<BSLight>& apLight, bool& abShouldDelete) -> BSContainer::ForEachResult {
        if (apLight && (apLight->GetLight() == apSSLight->GetLight() || apLight == apSSLight))
        {
            abShouldDelete = true;
            bfound = true;
        }
        return BSContainer::kContinue;
    };
    lLightQueueAdd.ConditionalRemove(removeQueued);

    if (!bfound)
    {
        AutoMemContext memContext(MC_RENDER_SHADOWS, false, __FILE__, __LINE__);
        lLightQueueRemove.Add(apSSLight);
    }

    SSNLightQueueCrit.Unlock();
}
}   // namespace f4m_14280fe80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
