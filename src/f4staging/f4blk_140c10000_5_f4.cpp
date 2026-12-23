// src/f4staging/f4blk_140c10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c15e70
namespace f4m_140c15e70 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};
class PipboyArray;

class PipboyValue
{
public:
    PipboyValue(PipboyValue* apParent);
    unsigned int GetId() const;
    virtual ~PipboyValue();

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), kValue(aValue) {}
    T kValue;
};

class PipboyObject : public PipboyValue
{
};

class PipboyArray : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T aValue)
    {
        PipboyPrimitiveValue<T>* pElement = new PipboyPrimitiveValue<T>(aValue, this);
        AddElement(pElement);
        return *pElement;
    }

private:
    void AddElement(PipboyValue* apValue);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = functor(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

// The capture name is a guess.
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    PipboyArray*& pArray;
    BSContainer::ForEachResult operator()(PipboyObject* apObject) const
    {
        pArray->CreateElement<unsigned int>(apObject->GetId());
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c15e70
template BSContainer::ForEachResult BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda_88d973a9abc28ee6f881faad85d12ae9>(const lambda_88d973a9abc28ee6f881faad85d12ae9& functor);
}   // namespace f4m_140c15e70
