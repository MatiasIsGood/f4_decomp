// src/f4staging/f4blk_141600000_9_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141609910
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141609910 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141609910 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the virtual destructor in slot 0)
template <class EventType>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSAnimationGraphEvent;

// src: PDB 1.10.155 (Acquire and Release and their parameter, with the bodies of the game's own copies 0x1400b07d0 and
// 0x1400b3f80)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the copy constructor and its parameter, the destructor); the copy constructor with the
// body of the game's own copy 0x1400d1f90, the destructor with that of 0x1400ab940
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructor from a pointer object and SetFlag with their parameters); the constructor
// with the body of the game's own copy 0x14160be80 (the pointer object is built in the storage), SetFlag with that of
// 0x14160dc50; a private stand-in until include/ has it
template <class T, unsigned int FlagCount>
class BSTPointerAndFlags
{
public:
    BSTPointerAndFlags(const T& arspInitial) { new (&uiPtrAndFlagsStorage) T(arspInitial); }

    void SetFlag(unsigned int auiFlagIndex, bool abValue)
    {
        uiPtrAndFlagsStorage = (uiPtrAndFlagsStorage & ~(1ull << auiFlagIndex)) |
                               (static_cast<unsigned __int64>(abValue) << auiFlagIndex);
    }

private:
    unsigned __int64 uiPtrAndFlagsStorage;
};

// src: PDB 1.10.155 (bases, the nested dependent manager type, the virtual destructor); a private stand-in until
// include/ has it
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    class DependentManagerSmartPtr;

    virtual ~BSAnimationGraphManager();
};

// src: PDB 1.10.155 (base, the constructor from a manager and a flag); the flag is bit 0, the bit QChannelsLinked reads
// (its copy 0x14160d740); the parameter names are ours; a private stand-in until include/ has it
class BSAnimationGraphManager::DependentManagerSmartPtr
    : public BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>
{
public:
    DependentManagerSmartPtr(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager,
                             const bool abChannelsLinked)
        : BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, 1>(arspManager)
    {
        SetFlag(0, abChannelsLinked);
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add and ConstructItems with their
// parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class FirstArgument, class SecondArgument>
    unsigned int Add(FirstArgument aP0, SecondArgument aP1);

private:
    template <class FirstArgument, class SecondArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, FirstArgument aP0, SecondArgument aP1)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1);
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member template; the body is the template's for this element and these arguments. A slot is added
// at the end (growing the block when it is full) and the dependent manager entry is built in it from the given manager
// and flag; the slot's index is returned, or 0xFFFFFFFF when nothing could be added.
template <>
template <>
unsigned int BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::Add<
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, bool>(
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> aP0, bool aP1)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(BSAnimationGraphManager::DependentManagerSmartPtr));
    if (index != 0xFFFFFFFF)
        ConstructItems<BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>, bool>(index, 1, aP0,
                                                                                                          aP1);
    return index;
}
}   // namespace f4m_141609910
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
