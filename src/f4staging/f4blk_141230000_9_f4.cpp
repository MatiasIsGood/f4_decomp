// src/f4staging/f4blk_141230000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x141239820
namespace f4m_141239820 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingGoalPolicyFollow;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239820
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141239820

// @f4 0x141239900
namespace f4m_141239900 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
class CombatPathingRequest : public BSPathingRequest {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        Release(pPtr);
    }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
    T* pPtr;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aRequest);
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


template<class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
        pObject = spObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
private:
    // Member names inferred from the handle lookup and retained reference.
    NiPointer<T> spObject;
    T* pObject;
};
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestMultiGoal;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141239900
template <>
bool CombatPathRequest<CombatPathingRequestMultiGoal >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141239900

// @f4 0x1412399e0
namespace f4m_1412399e0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1412399e0
bool CombatPathRequestAdapter<PathingRequestFly>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.spObject.m_pObject || !spactor.spObject.m_pObject->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_1412399e0

// @f4 0x141239b00
namespace f4m_141239b00 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239b00 (PathingRequestFlyAction: the request type this adapter is made for)
class PathingRequestFlyAction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239b00
bool CombatPathRequestAdapter<PathingRequestFlyAction>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239b00

// @f4 0x141239c20
namespace f4m_141239c20 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239c20 (PathingRequestFlyHover: the request type this adapter is made for)
class PathingRequestFlyHover;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239c20
bool CombatPathRequestAdapter<PathingRequestFlyHover>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239c20

// @f4 0x141239d40
namespace f4m_141239d40 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSPathingRequest)
// src: modding-community layout (the reference count at 08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    // src: PC_PDB_2019 0x1424c22b0
    virtual void CopyTo(BSPathingRequest* apDest) const;

    long m_uiRefCount;          // 08
};

// src: RTTI (PathingRequestFly: its BSPathingRequest base is at 0; its own members are not used here)
class PathingRequestFly : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x141239d40 (PathingRequestFlyLand: the request type this adapter is made for)
class PathingRequestFlyLand;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
            delete pObject;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        T* pOld = m_pObject;
        m_pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
            delete pOld;
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    // Drops the reference the lookup added.
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the looked-up object, or null when the handle found none)
    T* GetObject() const { return spObject.m_pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatPathingRequestAdapter: a pathing request whose settings are copied into the request
// that is really run)
// src: reasoned layout (the members from 10 to 160 are not used here; the request to run at 168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint64_t unk10;           // 10
    uint64_t unk18;           // 18
    uint64_t unk20;           // 20
    uint64_t unk28;           // 28
    uint64_t unk30;           // 30
    uint64_t unk38;           // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint64_t unk78;           // 78
    uint64_t unk80;           // 80
    uint64_t unk88;           // 88
    uint64_t unk90;           // 90
    uint64_t unk98;           // 98
    uint64_t unka0;           // a0
    uint64_t unka8;           // a8
    uint64_t unkb0;           // b0
    uint64_t unkb8;           // b8
    uint64_t unkc0;           // c0
    uint64_t unkc8;           // c8
    uint64_t unkd0;           // d0
    uint64_t unkd8;           // d8
    uint64_t unke0;           // e0
    uint64_t unke8;           // e8
    uint64_t unkf0;           // f0
    uint64_t unkf8;           // f8
    uint64_t unk100;          // 100
    uint64_t unk108;          // 108
    uint64_t unk110;          // 110
    uint64_t unk118;          // 118
    uint64_t unk120;          // 120
    uint64_t unk128;          // 128
    uint64_t unk130;          // 130
    uint64_t unk138;          // 138
    uint64_t unk140;          // 140
    uint64_t unk148;          // 148
    uint64_t unk150;          // 150
    uint64_t unk158;          // 158
    uint64_t unk160;          // 160
    BSTSmartPointer<PathingRequestFly> spRequest;   // 168
};

// src: PC_PDB_2019 (CombatObject; the object base of the combat AI, 0x10 bytes)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatPath; 0x40 bytes)
// src: reasoned layout (the members after the handle are not used here)
class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;  // 10
};

// src: PC_PDB_2019 (CombatPathRequest<CombatPathingRequestAdapter>)
// src: reasoned layout (the request it builds at 00)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestAdapter<T>: its CombatPathRequest base is at 0, 8 bytes)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239d40
bool CombatPathRequestAdapter<PathingRequestFlyLand>::Start(CombatPath* apPath)
{
    bool bResult = true;
    // Look up the actor that follows the path.
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Take the request to run and copy the adapter's settings into it.
    // Q14: the request is taken by assignment to an empty pointer; copy-constructing it loads the adapter pointer
    // into the saved register that then holds the request (two instructions differ).
    BSTSmartPointer<PathingRequestFly> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.get());
    // Hand the request to the actor as its pathfinding goal; the start fails without an actor.
    // Q14: the result starts true and is cleared on failure; returning the condition itself compiles to a
    // different block layout and register use (nine bytes shorter).
    if (!spactor.GetObject() || !spactor.GetObject()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239d40

// @f4 0x141239e60
namespace f4m_141239e60 {
class Actor;
class HandleManager;

// src: PC_PDB_2019 0x1424c22b0 (BSPathingRequest layout: vtable, reference count at 8)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apDest) const;

    volatile long uiRefCount;
};

// src: RTTI (PathingRequestFlyOrbit)
class PathingRequestFlyOrbit : public BSPathingRequest
{
};

// src: PC_PDB_2019 0x1424c22b0 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x140dae310 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            _InterlockedIncrement(&pNew->uiRefCount);
        T* pOld = pObject;
        pObject = pNew;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
        return *this;
    }
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 0x140dae310 (Actor; handle reference object at 0x20)
class Actor
{
public:
    // src: PC_PDB_2019 0x140dae310
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pVtable00;
    void* pVtable08;
    void* pVtable10;
    void* pVtable18;
    BSHandleRefObject kHandleRef;
};

// src: PC_PDB_2019 0x140023740 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

// src: PC_PDB_2019 0x140023740 (BSUntypedPointerHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandle)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
};

// src: PC_PDB_2019 0x140023740 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspOut);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.pObject)
            spObject.pObject->kHandleRef.DecRefCount();
    }
    // src: reasoned name (the looked-up object, or null when the handle no longer resolves)
    T* GetObjectPtr() const { return spObject.pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 0x141220400 (CombatPathingRequestAdapter; request pointer at 0x168)
class CombatPathingRequestAdapter : public BSPathingRequest
{
public:
    uint8_t aData[0x158];
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPath)
class CombatPath
{
public:
    void* pVtable;
    uint64_t uiCombatObject08;
    BSPointerHandle<Actor> hActor;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequest)
template <class T>
class CombatPathRequest
{
public:
    T* pRequest;
};

// src: PC_PDB_2019 0x141239e60 (CombatPathRequestAdapter)
template <class T>
class CombatPathRequestAdapter : public CombatPathRequest<CombatPathingRequestAdapter>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x141239e60
bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Start(CombatPath* apPath)
{
    bool bResult = true;
    CombatHandlePtrProxy<Actor> spactor(apPath->hActor);
    // Q14: the request pointer is default-constructed, then assigned; copy-constructing it in one step
    // keeps the adapter pointer in rbx instead of rax at the first load.
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest;
    spRequest = pRequest->spRequest;
    pRequest->BSPathingRequest::CopyTo(spRequest.pObject);
    if (!spactor.GetObjectPtr() || !spactor.GetObjectPtr()->SetPathfindingGoal(spRequest))
        bResult = false;
    return bResult;
}
}   // namespace f4m_141239e60
