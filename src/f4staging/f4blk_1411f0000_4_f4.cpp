// src/f4staging/f4blk_1411f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x1411f4300
namespace f4m_1411f4300 {
// Memory manager and path request type identifiers.

extern const char DAT_142d7a548[];      // "CombatPathingRequestMultiGoal"  // src: STRING
extern char DAT_1438cc980[];            // memory manager instance buffer
extern unsigned int DAT_1438cce00;      // memory manager init fence
extern unsigned int DAT_145ada658;      // CombatPathingRequestMultiGoal class type
extern unsigned int DAT_145ada65c;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10470(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* pBuffer, void* pMemory, bool bAligned);

// Types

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
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* pPtr) { pPtr->IncRef(); }

    template <class T> static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(static_cast<T*>(rOther.pPtr)) { Attach(); }

    ~BSTSmartPointer() { RefManager::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
};

// The request passed to the builder is held for the duration of the call.
template <> class BSTSmartPointer<CombatPathingRequest>
{
public:
    explicit BSTSmartPointer(CombatPathingRequest* request) : pPtr(request) {}
    CombatPathingRequest* pPtr;
};
class ScopedPathingRequestReference
{
public:
    explicit ScopedPathingRequestReference(CombatPathingRequest* request) : request_(request)
    {
        if (request_) request_->IncRef();
    }
    ~ScopedPathingRequestReference()
    {
        if (request_ && request_->DecRef() == 0) delete request_;
    }
private:
    ScopedPathingRequestReference(const ScopedPathingRequestReference&);
    ScopedPathingRequestReference& operator=(const ScopedPathingRequestReference&);
    CombatPathingRequest* request_;
};

// src: PDB 1.10.155
class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    static unsigned int GetClassType()
    {
        if ((DAT_145ada65c & 1) == 0)
        {
            unsigned int auiClassType = 0;
            DAT_145ada65c |= 1u;
            FUN_141b10470(&auiClassType, DAT_142d7a548, 0, 0);
            DAT_145ada658 = auiClassType;
        }

        return DAT_145ada658;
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

// src: PC_PDB_2019 0x1411f4300
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4300
template <>
bool AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == CombatPathingRequestMultiGoal::GetClassType())
    {
        CombatPathingRequest* request = static_cast<CombatPathingRequest*>(aspRequest.get());
        ScopedPathingRequestReference castReference(request);
        BSTSmartPointer<CombatPathingRequest> typedRequest(request);
        ScopedPathingRequestReference argumentReference(request);
        bResult = CombatPathingRequestBuilder::BuildPath(typedRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}
}   // namespace f4m_1411f4300

// @f4 0x1411f4440
namespace f4m_1411f4440 {

// Memory manager and path request type identifiers.

extern const char DAT_142d7a3c8[];      // "CombatPathingRequestStandard"  // src: STRING
extern char DAT_1438cc980[];            // memory manager instance buffer
extern unsigned int DAT_1438cce00;      // memory manager init fence
extern unsigned int DAT_145ada648;      // CombatPathingRequestStandard class type
extern unsigned int DAT_145ada64c;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10470(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* pBuffer, void* pMemory, bool bAligned);

// Types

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
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* pPtr) { pPtr->IncRef(); }

    template <class T> static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(static_cast<T*>(rOther.pPtr)) { Attach(); }

    ~BSTSmartPointer() { RefManager::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
};

// The request passed to the builder is held for the duration of the call.
template <> class BSTSmartPointer<CombatPathingRequest>
{
public:
    explicit BSTSmartPointer(CombatPathingRequest* request) : pPtr(request) {}
    CombatPathingRequest* pPtr;
};
class ScopedPathingRequestReference
{
public:
    explicit ScopedPathingRequestReference(CombatPathingRequest* request) : request_(request)
    {
        if (request_) request_->IncRef();
    }
    ~ScopedPathingRequestReference()
    {
        if (request_ && request_->DecRef() == 0) delete request_;
    }
private:
    ScopedPathingRequestReference(const ScopedPathingRequestReference&);
    ScopedPathingRequestReference& operator=(const ScopedPathingRequestReference&);
    CombatPathingRequest* request_;
};

// src: PDB 1.10.155
class CombatPathingRequestStandard : public CombatPathingRequest
{
public:
    static unsigned int GetClassType()
    {
        if ((DAT_145ada64c & 1) == 0)
        {
            unsigned int auiClassType = 0;
            DAT_145ada64c |= 1u;
            FUN_141b10470(&auiClassType, DAT_142d7a3c8, 0, 0);
            DAT_145ada648 = auiClassType;
        }

        return DAT_145ada648;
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

// src: PC_PDB_2019 0x1411f4440
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4440
template <>
bool AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == CombatPathingRequestStandard::GetClassType())
    {
        CombatPathingRequest* request = static_cast<CombatPathingRequest*>(aspRequest.get());
        ScopedPathingRequestReference castReference(request);
        BSTSmartPointer<CombatPathingRequest> typedRequest(request);
        ScopedPathingRequestReference argumentReference(request);
        bResult = CombatPathingRequestBuilder::BuildPath(typedRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}

}   // namespace f4m_1411f4440

// @f4 0x1411f47a0
namespace f4m_1411f47a0 {
struct Base_FUN_142488da0
{
    Base_FUN_142488da0();
    char data[0x30];
};

// A 64-byte record: the base part and two counters that start at zero.
struct Record_1411f47a0 : public Base_FUN_142488da0
{
    Record_1411f47a0() : first(0), second(0) {}

    uint32_t first;     // 0x30
    uint32_t pad34;
    uint32_t second;    // 0x38
    uint32_t pad3c;
};

struct RecordStorage_1411f47a0
{
    void FUN_1411f47a0(uint32_t start, uint32_t count);

    Record_1411f47a0* records;
};

// Default-constructs count records in place, starting at index start.
void RecordStorage_1411f47a0::FUN_1411f47a0(uint32_t start, uint32_t count)
{
    Record_1411f47a0* record = records + start;
    for (uint32_t i = 0; i < count; ++i, ++record)
        new (record) Record_1411f47a0();
}
}   // namespace f4m_1411f47a0

// @f4 0x1411f47f0
namespace f4m_1411f47f0 {
class BSFixedString {
public:
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
    const char* data;
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern long DAT_145c08e70;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(uint64_t, unsigned int, bool);
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};
inline const BSFixedString& EmptyName() {
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new(&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(DAT_142b57d10);
    }
    return DAT_1458d4170;
}
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int refCount;
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
};
class CombatObjectBase : public NiRefObject {};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
struct PathDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PathDataArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
struct PathingRequestPointer {
    void* pointer;
    PathingRequestPointer() : pointer(0) {}
};
struct CombatPathFlags {
    int flags;
    CombatPathFlags() : flags(0) {}
};
class CombatPathingDebugData : public CombatObjectBase {
public:
    PathDataArray PathData;
    PathingRequestPointer spRequest;
    CombatPathFlags Flags;
    BSFixedString Name;
    __forceinline CombatPathingDebugData(const BSFixedString& name) : Name(name) {}
};
template<class T> struct IBSTCreator { virtual ~IBSTCreator(); virtual T* Create() const = 0; };
template<class Derived, class Base> struct BSTDerivedCreator : IBSTCreator<Base> {
    virtual Base* Create() const;
};
// src: PC_PDB_2019 0x1411f47f0
template<> CombatObjectBase* BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::Create() const {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(CombatPathingDebugData), 0, false);
    return storage ? new(storage) CombatPathingDebugData(EmptyName()) : 0;
}
}   // namespace f4m_1411f47f0

// @f4 0x1411f4a70
namespace f4m_1411f4a70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void FUN_141b10d00(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArray {
    unsigned capacityAndLocalFlag;
    union {
        T local[N];
        T* heap;
    } storage;
    BSTArrayBase count;
public:
    BSTSmallArray() : capacityAndLocalFlag(0x80000000u) {
        FUN_141b10d00(&count);
    }
};

namespace CombatMathUtilities {
    struct GenericShape {
        unsigned char shapeData[160];
    };
    struct ShapeCollection {
        BSTSmallArray<GenericShape, 2> ShapeArray;
    };
}

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection {
public:
    virtual ~CombatPathingSearchArea();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411f4a70
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::Create() const;
}   // namespace f4m_1411f4a70
