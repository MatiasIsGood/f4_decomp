// src/f4staging/f4blk_1408b0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408b8a30
namespace f4m_1408b8a30 {
// src: PC_PDB_2019 0x1408b8a30

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T> static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer& operator=(T* apPtr) {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr) RefManager::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld) RefManager::Release(pOld);
        }
        return *this;
    }
    T* get() const { return pPtr; }
    T* pPtr;
};

class CombatCoverSearch;
class BSPathingSolution;

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
};

class CombatPathingRequest {
public:
    CombatPathingRequest();
    virtual ~CombatPathingRequest();
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory);
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;
    char pUnknown0C[0x168 - 0x0C];
};

struct CombatCoveredPathParameters {
    CombatCoveredPathParameters() : pUnknown00(nullptr), pUnknown08(nullptr) {}
    void* pUnknown00;
    void* pUnknown08;
};

class CombatPathingRequestCovered : public CombatPathingRequest {
public:
    CombatPathingRequestCovered() : uiPathNode(0xFFFFFFFF) {}
    virtual ~CombatPathingRequestCovered();
    NiPointer<CombatCoverSearch> spCoverSearch;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    CombatCoveredPathParameters Parameters;
    unsigned int uiPathNode;
};

template <class T>
class CombatPathRequest {
public:
    T* CreateRequest();
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <>
CombatPathingRequestCovered* CombatPathRequest<CombatPathingRequestCovered>::CreateRequest()
{
    spRequest = new CombatPathingRequestCovered;
    return static_cast<CombatPathingRequestCovered*>(spRequest.get());
}
}   // namespace f4m_1408b8a30
