// src/f4staging/f4blk_140790000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14079a0e0
namespace f4m_14079a0e0 {
// BSPathingRequest: vtable, reference count at +8, location at +0x10 (PC_PDB_2019 layout)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;        // slot 1
    volatile long iRefCount;                     // 0x8
};

class PathingRequestStopMoving : public BSPathingRequest
{
public:
    static unsigned int GetClassType();          // 0x140798c50
};

// BSPathingSolution: no vtable, reference count at +0
class BSPathingSolution
{
public:
    ~BSPathingSolution();                        // 0x14249c4f0
    void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }
    volatile long iRefCount;                     // 0x0
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* a_ptr)
    {
        if (a_ptr)
            _InterlockedIncrement(&a_ptr->iRefCount);
    }
    static void Release(T* a_ptr)
    {
        if (a_ptr && _InterlockedDecrement(&a_ptr->iRefCount) == 0)
            delete a_ptr;
    }
};

// The solution travels by value (the caller's copy, destroyed here).
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_pPtr = nullptr) : pPtr(a_pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& a_rhs) : pPtr(a_rhs.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;                                     // 0x0
};

// A request pointer handed to a builder by const&; its holder counts the reference by hand (Q14: shaped for the bytes).
struct BSTPathingRequestRef
{
    BSPathingRequest* pPtr;                      // 0x0
};

unsigned int FUN_140798c50();                    // PathingRequestStopMoving::GetClassType
bool FUN_140799960(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution);   // BuildZeroLengthPath

// The builder of the zero-length path (its BuildPath is inlined into the factory below)
class PathBuilderStopMovingPath
{
public:
    bool BuildPath(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution) const
    {
        BSPathingRequest* pRequest = arRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        bool bResult = FUN_140799960(spRequest, arSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
        return bResult;
    }
};

// src: PC_PDB_2019 0x14079a0e0
bool FUN_14079a0e0(const void* thisPtr, const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution)
{
    bool bResult;
    if (aspRequest.pPtr && aspRequest.pPtr->GetType() == FUN_140798c50())
    {
        BSPathingRequest* pRequest = aspRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        PathBuilderStopMovingPath builder;
        bResult = builder.BuildPath(spRequest, aspRetSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace f4m_14079a0e0
