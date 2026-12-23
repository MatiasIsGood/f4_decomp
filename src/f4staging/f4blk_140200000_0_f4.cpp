// src/f4staging/f4blk_140200000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1402007d0
namespace f4m_1402007d0 {
// src: PC_PDB_2019 0x1402007d0

class ExtraDataList;

template <int ID, int Version>
class BSUntypedPointerHandle {
public:
    uint32_t m_value;
};

class TESObjectREFR;

template <class T, class U>
class BSPointerHandle : public U {
public:
    BSPointerHandle(const BSPointerHandle& other);
};

class HandleManager {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    uint8_t m_unk008[0x18];
    BSHandleRefObject m_refObject;
    uint8_t m_unk030[0x100 - 0x30];
    ExtraDataList* m_pExtraDataList;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahRefr, NiPointer<T>& aspSmartPointer);
};

void FUN_1402276a0(ExtraDataList* apList, void* apFunctor);

class RefReleaser {
public:
    RefReleaser(TESObjectREFR* apRefr) : m_pRefr(apRefr) {}
    ~RefReleaser() {
        if (m_pRefr)
            m_pRefr->m_refObject.DecRefHandle();
    }

    TESObjectREFR* m_pRefr;
};

namespace SplineUtils {

struct FindOtherEndpointFunc {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRefrB;
    unsigned int& arLinkTypeA;
    unsigned int& arLinkTypeB;
    bool& connected;

    FindOtherEndpointFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrA,
                          BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aRefrB,
                          unsigned int& aLinkTypeA, unsigned int& aLinkTypeB, bool& aConnected)
        : ahRefrA(aRefrA), ahRefrB(aRefrB), arLinkTypeA(aLinkTypeA), arLinkTypeB(aLinkTypeB), connected(aConnected) {}
};

bool GetLinkTypes(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrA,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefrB,
                  unsigned int& arLinkTypeA, unsigned int& arLinkTypeB)
{
    bool connected = false;
    NiPointer<TESObjectREFR> sprefrA;
    sprefrA.m_pObject = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefrA, sprefrA);
    TESObjectREFR* pRefr = sprefrA.m_pObject;
    RefReleaser release(pRefr);
    if (pRefr) {
        ExtraDataList* pExtraDataList = pRefr->m_pExtraDataList;
        FindOtherEndpointFunc func(ahRefrA, ahRefrB, arLinkTypeA, arLinkTypeB, connected);
        FUN_1402276a0(pExtraDataList, &func);
    }
    return connected;
}

}
}   // namespace f4m_1402007d0

// @f4 0x1402008c0
namespace f4m_1402008c0 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == DAT_1438cce04) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : DAT_1438cce04, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

// The captures of a lambda in Workshop.cpp (its own name is compiler-made): for a power link that is a spline, finds the
// spline's other end and, when that is the wanted end point, records the link and stops.
struct FindSplineLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const;

    BSPointerHandle<TESObjectREFR>& rhStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiValue;
    unsigned int& ruiLinkValue;
    bool& rbFound;
};

// src: PC_PDB_2019 0x1402008c0
BSContainer::ForEachResult FindSplineLambda::operator()(BSPointerHandle<TESObjectREFR>& ahLink, unsigned int aLinkType) const
{
    NiPointer<TESObjectREFR> splinkRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahLink, splinkRef);
    if (splinkRef && splinkRef->IsSpline())
    {
        SplineUtils::FindOtherEndpointFunc wireEndFunc = { rhStart, DAT_1438cce04, 0 };
        splinkRef->pExtraList->ForEachPowerLink(wireEndFunc);
        if (wireEndFunc.hOtherEndpoint == rhEnd)
        {
            ruiValue = aLinkType;
            ruiLinkValue = wireEndFunc.uiValue;
            rbFound = true;
        }
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1402008c0

// @f4 0x140200d30
namespace f4m_140200d30 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle;

class TESObjectREFR;
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

template <class T, class Handle>
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template member
// out of line in every file that uses it, and the caller keeps the looked-up reference in a register only because the
// body is visible; it follows the game's function but is not checked byte for byte here.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsSpline() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[26];
    ExtraDataList* pExtraList;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace SplineUtils
{
struct FindOtherEndpointFunc
{
    // Keeps the first link that is not the start point (and its value); stops once one is found.
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue)
    {
        if (!(ahLink == hEndpoint))
        {
            hOtherEndpoint = ahLink;
            uiValue = auiValue;
        }
        return (hOtherEndpoint == DAT_1438cce04) ? BSContainer::kContinue : BSContainer::kStop;
    }

    BSPointerHandle<TESObjectREFR> hEndpoint;
    BSPointerHandle<TESObjectREFR> hOtherEndpoint;
    unsigned int uiValue;
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// Holds a read lock for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
};

// One power link: the linked reference's form ID and the link's value.
struct PowerLink
{
    unsigned int uiFormID;
    unsigned int uiValue;
};

class ExtraPowerLinks : public BSExtraData
{
public:
    char cPad00[0x18];
    PowerLink* pLinks;        // 0x18
    unsigned int uiCapacity;  // 0x20
    unsigned int uiPad24;
    unsigned int uiCount;     // 0x28
};

class ExtraDataList
{
public:
    // Hands each power link to the functor until it says stop. The game compiles this template member out of line in
    // the file, and the caller's code depends on its body being visible; this body follows the game's function but is
    // not checked byte for byte here.
    template <class Func>
    void ForEachPowerLink(Func& arFunc)
    {
        ExtraPowerLinks* pPowerLinks;
        {
            BSAutoReadLock kLock(&kExtraLock);
            pPowerLinks = static_cast<ExtraPowerLinks*>(kList.GetExtraData(0xD0));
        }
        if (pPowerLinks)
        {
            const PowerLink* pEnd = pPowerLinks->uiCount ? pPowerLinks->pLinks + pPowerLinks->uiCount : 0;
            for (const PowerLink* pLink = pPowerLinks->uiCount ? pPowerLinks->pLinks : 0; pLink != pEnd; ++pLink)
            {
                TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
                if (arFunc(pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : DAT_1438cce04, pLink->uiValue) == BSContainer::kStop)
                    break;
            }
        }
    }

    char cPad00[0x08];
    BaseExtraList kList;            // 0x08
    char cPad09[0x20 - 0x09];
    BSReadWriteLock kExtraLock;     // 0x20
};

namespace Workshop
{
struct ContextData;
}

// The captures of the lambda UpdateSpline hands to ForEachPowerLink (the shared map names its type
// lambda_f072903c9f43c7a96682e3ea14407c08): the first two linked references and their link values.
struct lambda_f072903c9f43c7a96682e3ea14407c08
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahLink, unsigned int auiValue) const
    {
        if (rhStart == DAT_1438cce04)
        {
            rhStart = ahLink;
            ruiStart = auiValue;
        }
        else if (rhEnd == DAT_1438cce04)
        {
            rhEnd = ahLink;
            ruiEnd = auiValue;
        }
        return BSContainer::kContinue;
    }

    BSPointerHandle<TESObjectREFR>& rhStart;
    unsigned int& ruiStart;
    BSPointerHandle<TESObjectREFR>& rhEnd;
    unsigned int& ruiEnd;
};

namespace SplineUtils
{
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline, TESObjectREFR& arStart,
                  unsigned int auiStartLink, TESObjectREFR& arEnd, unsigned int auiEndLink);
bool UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline);
}

// src: PC_PDB_2019 0x140200d30
// Updates a spline from the two references its power links connect.
bool SplineUtils::UpdateSpline(const Workshop::ContextData* apContext, TESObjectREFR& arSpline)
{
    bool bUpdated = false;
    BSPointerHandle<TESObjectREFR> hEnd = DAT_1438cce04;
    BSPointerHandle<TESObjectREFR> hStart = DAT_1438cce04;
    unsigned int uiStartLink = 0;
    unsigned int uiEndLink = 0;
    lambda_f072903c9f43c7a96682e3ea14407c08 kFindEnds = { hStart, uiStartLink, hEnd, uiEndLink };
    arSpline.pExtraList->ForEachPowerLink(kFindEnds);
    NiPointer<TESObjectREFR> spStart;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hStart, spStart);
    NiPointer<TESObjectREFR> spEnd;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hEnd, spEnd);
    if (spStart && spEnd)
        bUpdated = UpdateSpline(apContext, arSpline, *spStart, uiStartLink, *spEnd, uiEndLink);
    return bUpdated;
}
}   // namespace f4m_140200d30
