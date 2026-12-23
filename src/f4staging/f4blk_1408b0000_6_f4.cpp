// src/f4staging/f4blk_1408b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408b6af0
namespace f4m_1408b6af0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_1408b6af0 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_1408b6af0.
struct SharedRef_1408b6af0 {
    SharedRef_1408b6af0(Shared_1408b6af0* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_1408b6af0()
    {
        if (object)
            object->DecRef();
    }

    Shared_1408b6af0* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_1408b6af0 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_1408b6af0* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_1408b6af0* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_1408b6af0 {
    RequestRef_1408b6af0(Request_1408b6af0* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_1408b6af0()
    {
        Request_1408b6af0* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_1408b6af0* request;
};

// The object whose first field the request is made for.
struct Source_1408b6af0 {
    Shared_1408b6af0* target;       // 0x00
};

struct Queue_1408b6af0;
struct Handler_1408b6af0;

extern Queue_1408b6af0* DAT_1458ceb18;
extern Handler_1408b6af0* DAT_145a5c770;

bool FUN_14248c870(Queue_1408b6af0* queue, const SharedRef_1408b6af0& target, const RequestRef_1408b6af0& request);
bool FUN_1411debe0(Handler_1408b6af0* handler, void* argument, const SharedRef_1408b6af0& target,
                   const RequestRef_1408b6af0& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_1408b6af0(Source_1408b6af0* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_1408b6af0 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_1408b6af0

// @f4 0x1408b6c60
namespace f4m_1408b6c60 {
// ---------------------------------------------------------------------------
// External symbols used by this function
// ---------------------------------------------------------------------------

extern const char DAT_142d0ead8[];      // "CombatPathingRequestCovered"  // src: STRING
extern char DAT_1438cc980[];            // memory manager instance buffer
extern unsigned int DAT_1438cce00;      // memory manager init fence
extern unsigned int DAT_145a5ce40;      // CombatPathingRequestCovered class type
extern unsigned int DAT_145a5ce44;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10470(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* pBuffer, void* pMemory, bool bAligned);

// ---------------------------------------------------------------------------
// Types
// ---------------------------------------------------------------------------

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingSolution
{
public:
    ~BSPathingSolution();

    static void operator delete(void* pMemory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pMemory, false);
    }

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pPtr) { pPtr->IncRef(); }

    static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(static_cast<T*>(rOther.pPtr)) { Attach(); }

    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
};

// src: PDB 1.10.155
class CombatPathingRequestCovered
{
public:
    static unsigned int GetClassType()
    {
        if ((DAT_145a5ce44 & 1) == 0)
        {
            unsigned int auiClassType = 0;
            DAT_145a5ce44 |= 1u;
            FUN_141b10470(&auiClassType, DAT_142d0ead8, 0, 0);
            DAT_145a5ce40 = auiClassType;
        }

        return DAT_145a5ce40;
    }
};

// src: RTTI
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// src: PDB 1.10.155
class CombatPathingRequestBuilder
{
public:
    bool BuildPath(
        const BSTSmartPointer<CombatPathingRequest>& spRequest,
        const BSTSmartPointer<BSPathingSolution>& spRetSolution) const;
};

// src: PC_PDB_2019 0x1408b6c60
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1408b6c60
template <class TRequest, class TBuilder>
bool AutoRegisterPathBuilderFactory<TRequest, TBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == TRequest::GetClassType())
    {
        BSTSmartPointer<BSPathingRequest> spRequest(aspRequest);
        bResult = TBuilder::BuildPath(spRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}

template class AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>;
}   // namespace f4m_1408b6c60
