// src/f4staging/f4blk_1403c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1403cd3c0
namespace f4m_1403cd3c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add_1403cd3c0(Arg aP0);

};

// src: PC_PDB_2019 0x1403cd3c0
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add_1403cd3c0<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_1403cd3c0

// @f4 0x1403cd810
namespace f4m_1403cd810 {
// src: PC_PDB_2019 0x1403cd810
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::ConditionalRemove<lambda> (Shared/TESForms/World/TESObjectCELL.cpp):
// walks the references, asks the functor about each one and takes out every one it marks for deletion.

class TESObjectREFR;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellReferenceRemoveFunctor;

// src: PC_PDB_2019 (<lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult FUN_1403c94b0(const CellReferenceRemoveFunctor* apFunctor, NiPointer<TESObjectREFR>& arRef,
                                         bool& abShouldDelete);

// The lambda of TESObjectCELL.cpp handed to ConditionalRemove.
struct CellReferenceRemoveFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& arRef, bool& abShouldDelete) const
    {
        return FUN_1403c94b0(this, arRef, abShouldDelete);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bshouldDelete = false;
            result = aFunctor(*it, bshouldDelete);
            if (bshouldDelete) {
                unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                if (abRemoveFast) {
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

template void BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::ConditionalRemove<CellReferenceRemoveFunctor>(
    const CellReferenceRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1403cd810
