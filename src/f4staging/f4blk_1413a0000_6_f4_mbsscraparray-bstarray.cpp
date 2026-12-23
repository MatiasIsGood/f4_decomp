// src/f4staging/f4blk_1413a0000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x1413a66d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1413a66d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class BGSEncounterZone;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiInitialReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kAlloc(this);
        this->InitialReserve(kAlloc, auiInitialReserve, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : pData(0) {}
        TypeInfo(const TypeInfo& arOther) : pData(arOther.pData) {}

        void* pData;
    };

    class Variable
    {
    public:
        void Cleanup();

        TypeInfo kType;
        void* pValue;
    };

    template <class T>
    class ArrayWrapper
    {
    public:
        ArrayWrapper()
        {
            kVar.kType.pData = 0;
            *reinterpret_cast<unsigned int*>(&kVar.kType.pData) = 0;
            kVar.pValue = 0;
        }

        static TypeInfo QTypeInfo(IVirtualMachine& arVM);

        template <class Allocator>
        void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

        void SetType(const TypeInfo& arType)
        {
            Variable kOld;
            kOld.kType = kVar.kType;
            kVar.kType = arType;
            kOld.pValue = kVar.pValue;
            kVar.pValue = 0;
            kOld.Cleanup();
        }

        Variable kVar;
    };
}

struct CollectActorsFunctor
{
    BGSEncounterZone* pZone;
    void** ppArg5;
    void** ppArg6;
    BSScrapArray<Actor*>** ppActors;
};

extern "C" BSContainer::ForEachResult FUN_1413a6e70(CollectActorsFunctor* apFunctor, unsigned int* apHandle);

struct HandleArray
{
    BSTArrayIterator<unsigned int> begin() const { return BSTArrayIterator<unsigned int>(uiSize == 0 ? 0 : pData); }
    BSTArrayIterator<unsigned int> end() const { return BSTArrayIterator<unsigned int>(uiSize == 0 ? 0 : pData + uiSize); }

    BSContainer::ForEachResult ForEach(CollectActorsFunctor& arFunctor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        BSTArrayIterator<unsigned int> current = begin();
        const BSTArrayIterator<unsigned int> last = end();
        for (; current != last; ++current)
        {
            unsigned int uiHandle = *current;
            result = FUN_1413a6e70(&arFunctor, &uiHandle);
            if (result != BSContainer::Continue)
            {
                break;
            }
        }
        return result;
    }

    unsigned int* pData; // +0x00
    unsigned int uiCap;  // +0x08
    unsigned int uiUnk;  // +0x0c
    unsigned int uiSize; // +0x10
};

struct ProcessLists
{
    unsigned char pad00[0xa0];
    HandleArray* pActorLists[4]; // +0xa0

    void ForEachActor(CollectActorsFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < 4 && eResult == BSContainer::Continue; ++i)
        {
            eResult = pActorLists[i]->ForEach(arFunctor);
        }
    }
};

extern "C" ProcessLists* DAT_1458cee98;

static inline void CollectActors(BGSEncounterZone* apSelf, void* apArg5, void* apArg6, BSScrapArray<Actor*>* apActors)
{
    CollectActorsFunctor kFunctor;
    kFunctor.pZone = apSelf;
    kFunctor.ppArg5 = &apArg5;
    kFunctor.ppArg6 = &apArg6;
    kFunctor.ppActors = &apActors;
    DAT_1458cee98->ForEachActor(kFunctor);
}

namespace GameScript
{
    // src: PC_PDB_2019 0x1413a66d0
    BSScript::ArrayWrapper<Actor*> mem_EncounterZone_GetActors(
        BSScript::IVirtualMachine* apVM,
        unsigned int auiStackID,
        BGSEncounterZone* apSelf,
        void* apArg5,
        void* apArg6)
    {
        BSScript::ArrayWrapper<Actor*> kResult;
        kResult.SetType(BSScript::ArrayWrapper<Actor*>::QTypeInfo(*apVM));

        BSScrapArray<Actor*> kActors(8);
        CollectActors(apSelf, apArg5, apArg6, &kActors);

        kResult.ReplaceArray(kActors, *apVM);
        return kResult;
    }
}
}   // namespace f4m_1413a66d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
