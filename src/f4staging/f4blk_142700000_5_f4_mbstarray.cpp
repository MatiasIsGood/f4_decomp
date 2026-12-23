// src/f4staging/f4blk_142700000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <utility>

// @f4 0x142705d40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142705d40 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142705d40 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;  // 00
};

// src: PDB 1.10.155 (policy, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: PDB 1.10.155 (policy, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerAutoPtr
{
    static T* Acquire(T*& arPtr)
    {
        T* pPtr = arPtr;
        arPtr = 0;
        return pPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr) MemoryManager::Instance().Deallocate(apPtr, false);
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignment, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(RefCountPolicy<T>::Acquire(arOther.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;  // 00
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructors, the destructor, operator[],
// Add with its parameter, AddUninitialized, Clear with its parameter, RemoveLast, InitialReserve, InitialSetup,
// ConstructDefaultItems and DestructItems with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T&& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(arItem));
        return uiIndex;
    }

    void RemoveLast()
    {
        DestructItems(BSTArrayBase::size - 1, 1);
        --BSTArrayBase::size;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, BSTArrayBase::size);
            if (abFreeMemory) this->Deallocate();
            BSTArrayBase::size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        BSTArrayBase::size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            BSTArrayBase::size = aiInitialSize;
        }
        return result;
    }
};

// src: PDB 1.10.155 (class, members, Initialize, QAllocSize, QBuffer and Deallocate with their parameters)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;          // 00
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;  // 08
};

// src: PDB 1.10.155 (class template over the core: the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;  // 00
};

// src: PDB 1.10.155 (class template over BSTArray with the small-array allocator)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace BSScript
{
    class Stack;
    class StackFrame;

    // src: PDB 1.10.155 (class, the union member)
    class TypeInfo
    {
    public:
        union
        {
            unsigned int unknown000;
            void* unknownPtr;
        };
    };

    // src: PDB 1.10.155 (class, members)
    class Variable
    {
    public:
        TypeInfo VarType;          // 00
        unsigned __int64 uiValue;  // 08
    };

    // src: PDB 1.10.155 (class, member, QSize and QPageMemory)
    class MemoryPage
    {
    public:
        unsigned int QSize() const { return uiPageSize; }
        unsigned char* QPageMemory() { return reinterpret_cast<unsigned char*>(this + 1); }
        const unsigned char* QPageMemory() const { return reinterpret_cast<const unsigned char*>(this + 1); }

        unsigned int uiPageSize;  // 00
    };

    // src: PDB 1.10.155 (struct, the nested enumerations and their enumerators, virtual slots 0 to 5)
    struct IMemoryPagePolicy
    {
        enum AllocationStatus
        {
            ALLOC_SUCCESS = 0,
            ALLOC_FAILED = 1,
            ALLOC_WAIT = 2
        };

        enum NewPageStrategy
        {
            STRATEGY_ALLOC_CAN_WAIT = 0,
            STRATEGY_ALLOC_IF_NEEDED = 1
        };

        virtual ~IMemoryPagePolicy();
        virtual unsigned int MaximumPageSize() const = 0;
        virtual unsigned int MaximumStackDepth() const = 0;
        virtual AllocationStatus AllocatePage(unsigned int auiSize, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
        virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
        virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
    };

    // src: PDB 1.10.155 (class, members, the constructor with its parameters)
    class StackFrame
    {
        friend class Stack;

        StackFrame(Stack& arkParent, unsigned int auiSize);

    public:
        Stack& rkParent;             // 00
        StackFrame* pPreviousFrame;  // 08
        uint8_t unknown010[0x30];    // 10
    };

    // src: PDB 1.10.155 (class, the nested struct MemoryPageData with its members and constructors, the nested enumeration
    // PushResult and its enumerators, members, PushBlankFrame with its parameters)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        struct MemoryPageData
        {
            MemoryPageData(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>&& aspPage, unsigned int auiAvailableMemoryInBytes)
                : pPage(std::move(aspPage)), uiAvailableMemoryInBytes(auiAvailableMemoryInBytes)
            {
            }

            MemoryPageData(MemoryPageData&& arOther)
                : pPage(std::move(arOther.pPage)), uiAvailableMemoryInBytes(arOther.uiAvailableMemoryInBytes)
            {
                arOther.uiAvailableMemoryInBytes = 0;
            }

            BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> pPage;  // 00
            unsigned int uiAvailableMemoryInBytes;                      // 08
            uint32_t unknown00c;                                        // 0c
        };

        enum PushResult
        {
            PUSH_SUCCESS = 0,
            PUSH_FAIL = 1,
            PUSH_WAIT = 2
        };

        PushResult PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc);

        IMemoryPagePolicy& rkPolicy;                   // 08
        uint8_t unknown010[0x8];                        // 10
        BSTSmallArray<MemoryPageData, 3> kPages;        // 18
        unsigned int uiFrames;                          // 58
        uint32_t unknown05c;                            // 5c
        StackFrame* pTop;                               // 60
        uint8_t unknown068[0x40];                       // 68
    };
}

// src: PC_PDB_2019 0x142705d40
BSScript::Stack::PushResult BSScript::Stack::PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc)
{
    PushResult eResult = PUSH_SUCCESS;
    unsigned int uiOldPageCount = kPages.size;
    unsigned int uiAvailableMemoryInBytes = uiOldPageCount ? kPages[uiOldPageCount - 1].uiAvailableMemoryInBytes : 0;
    unsigned int uiSavedAvailableMemoryInBytes = uiAvailableMemoryInBytes;
    unsigned char* pFrameMemory = 0;

    if (uiAvailableMemoryInBytes < sizeof(StackFrame))
    {
        BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> knewPage;
        IMemoryPagePolicy::AllocationStatus eStatus = rkPolicy.AllocatePage((auiFrameSize + 4) * sizeof(Variable),
            abForceAlloc ? IMemoryPagePolicy::STRATEGY_ALLOC_IF_NEEDED : IMemoryPagePolicy::STRATEGY_ALLOC_CAN_WAIT, knewPage);
        if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
        {
            eStatus = rkPolicy.GetLargestAvailablePage(knewPage);
            if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
                eResult = eStatus == IMemoryPagePolicy::ALLOC_FAILED ? PUSH_FAIL : PUSH_WAIT;
            else if (knewPage->QSize() < sizeof(StackFrame))
            {
                rkPolicy.DisposePage(knewPage);
                eResult = PUSH_WAIT;
            }
        }
        if (eResult == PUSH_SUCCESS)
        {
            uiAvailableMemoryInBytes = knewPage->QSize() - sizeof(StackFrame);
            pFrameMemory = knewPage->QPageMemory();
            kPages.Add(MemoryPageData(std::move(knewPage), uiAvailableMemoryInBytes));
        }
    }
    else
    {
        unsigned int uiLast1 = kPages.size;
        unsigned int uiOffset = kPages[uiLast1 - 1].pPage->QSize() - uiAvailableMemoryInBytes;
        unsigned int uiLast2 = kPages.size;
        pFrameMemory = kPages[uiLast2 - 1].pPage->QPageMemory() + uiOffset;
        uiAvailableMemoryInBytes -= sizeof(StackFrame);
        unsigned int uiLast3 = kPages.size;
        kPages[uiLast3 - 1].uiAvailableMemoryInBytes = uiAvailableMemoryInBytes;
    }

    if (eResult == PUSH_SUCCESS)
    {
    unsigned int uiAvailableFrames = uiAvailableMemoryInBytes >> 4;
    unsigned int uiTakenFrames = uiAvailableFrames < auiFrameSize ? uiAvailableFrames : auiFrameSize;
    unsigned int uiRemainingFrames = auiFrameSize - uiTakenFrames;
    unsigned int uiLast = kPages.size; kPages[uiLast - 1].uiAvailableMemoryInBytes = uiAvailableMemoryInBytes - uiTakenFrames * sizeof(Variable);

    while (uiRemainingFrames != 0 && eResult == PUSH_SUCCESS)
    {
        BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> knewPage;
        IMemoryPagePolicy::AllocationStatus eStatus = rkPolicy.AllocatePage(uiRemainingFrames * sizeof(Variable),
            abForceAlloc ? IMemoryPagePolicy::STRATEGY_ALLOC_IF_NEEDED : IMemoryPagePolicy::STRATEGY_ALLOC_CAN_WAIT, knewPage);
        if (eStatus == IMemoryPagePolicy::ALLOC_SUCCESS)
        {
            unsigned int uiPageAvailableMemoryInBytes = knewPage->QSize() - uiRemainingFrames * sizeof(Variable);
            kPages.Add(MemoryPageData(std::move(knewPage), uiPageAvailableMemoryInBytes));
            uiRemainingFrames = 0;
        }
        else
        {
            eStatus = rkPolicy.GetLargestAvailablePage(knewPage);
            if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
            {
                eResult = eStatus == IMemoryPagePolicy::ALLOC_FAILED ? PUSH_FAIL : PUSH_WAIT;
            }
            else if (knewPage->QSize() < sizeof(Variable))
            {
                rkPolicy.DisposePage(knewPage);
                eResult = PUSH_WAIT;
            }
            else
            {
                unsigned int uiPageFrames = knewPage->QSize() >> 4;
                unsigned int uiTakenPageFrames = uiPageFrames < uiRemainingFrames ? uiPageFrames : uiRemainingFrames;
                unsigned int uiPageAvailableMemoryInBytes = knewPage->QSize() - uiTakenPageFrames * sizeof(Variable);
                uiRemainingFrames -= uiTakenPageFrames;
                kPages.Add(MemoryPageData(std::move(knewPage), uiPageAvailableMemoryInBytes));
            }
        }
    }

    }

    if (eResult == PUSH_SUCCESS)
    {
        StackFrame* pNewFrame = new (pFrameMemory) StackFrame(*this, auiFrameSize);
        pNewFrame->pPreviousFrame = pTop;
        ++uiFrames;
        pTop = pNewFrame;
    }
    else
    {
        while (kPages.size > uiOldPageCount)
        {
            unsigned int uiLast = kPages.size; rkPolicy.DisposePage(kPages[uiLast - 1].pPage);
            kPages.RemoveLast();
        }
        if (kPages.size != 0)
            kPages[kPages.size - 1].uiAvailableMemoryInBytes = uiSavedAvailableMemoryInBytes;
    }
    return eResult;
}
}   // namespace f4m_142705d40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
