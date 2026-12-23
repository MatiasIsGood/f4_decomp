// src/f4staging/f4blk_141020000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141021010
namespace f4m_141021010 {
// src: PC_PDB_2019 0x141021010

class BGSLoadGameBuffer;
class BSPathingRequest;
class CombatObject;
class CombatObjectSaveLoadManager;

// The raw block a save game buffer fills.
class BGSSaveLoadBuffer
{
public:
    void* pBuffer;                  // 0x00
};

// The buffer a save file is written through.
class BGSSaveGameBuffer
{
public:
    virtual void Unused00();

    BGSSaveLoadBuffer Buffer;       // 0x08
    unsigned int iBufferSize;       // 0x10
    unsigned int iBufferPosition;   // 0x14
};

// A pathing object that carries its own reference count after its vtable.
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long iRefCount;        // 0x08
};

class BSTSmartPointerIntrusiveRefCount { };

// A counted pointer to a pathing object; copying it takes a reference.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }

    ~BSTSmartPointer()
    {
        T* pCounted = pObject;
        if (pCounted && _InterlockedDecrement(&pCounted->iRefCount) == 0)
            delete pCounted;
    }

    T* pObject;                     // 0x00
};

// The write side of the pathing stream hierarchy.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();                                                                        // 0
    virtual void Unused01();                                                                                // 1
    virtual void Unused02();                                                                                // 2
    virtual void Unused03();                                                                                // 3
    virtual void Unused04();                                                                                // 4
    virtual void Unused05();                                                                                // 5
    virtual void Unused06();                                                                                // 6
    virtual void Unused07();                                                                                // 7
    virtual void Unused08();                                                                                // 8
    virtual void Unused09();                                                                                // 9
    virtual void Unused10();                                                                                // 10
    virtual void Unused11();                                                                                // 11
    virtual void WritePath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arPath);  // 12
};

// A stream that writes pathing data into a save game buffer.
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* pBuffer;     // 0x08
};

// The save/load half of the combat object hierarchy.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// Where a find-cover pathing request looks for its cover.
class CombatPathingGoalPolicyFindCover
{
public:
    unsigned int uiFlags;           // 0x00
    unsigned int uiGoalType;        // 0x04
    CombatObject* pGoalObject;      // 0x08
};

// How a standard pathing search walks its way.
class CombatPathingSearchPolicyStandard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned int uiFlags;           // 0x00
    unsigned int uiSearchType;      // 0x04
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPath;     // 0x08
    unsigned int uiNodeCount;       // 0x10
    unsigned int uiMaxNodes;        // 0x14
};

// The pathing request a combat request wraps.
template <class TDerived>
class CombatPathRequest
{
public:
    BSPathingRequest* pRequest;     // 0x00
};

// The request a combat object builds when it wants a path.
template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathRequestGeneric<TGoalPolicy, TSearchPolicy> >
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    TGoalPolicy GoalData;           // 0x08
    TSearchPolicy SearchData;       // 0x18
};

template class CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>;

void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::SaveGame(
    BGSSaveGameBuffer* apSaveGameBuffer) const
{
    // The pathing request is streamed out and the stream is closed before the
    // goal object and the search policy are saved.
    {
        PathingStreamSaveGame stream(apSaveGameBuffer);
        BSPathingStreamWrite* pStream = &stream;
        pStream->WritePath(this->pRequest);
    }

    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(
        apSaveGameBuffer, GoalData.pGoalObject);

    SearchData.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_141021010

// @f4 0x141021f80
namespace f4m_141021f80 {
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

class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;
template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

// src: PC_PDB_2019 0x141021f80
template <>
bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> >::Start(CombatPath* apPath)
{
    bool bSuccess = true;
    CombatHandlePtr<Actor> spactor(apPath->hActor);
    if (!spactor || !spactor->SetPathfindingGoal(spRequest))
        bSuccess = false;
    return bSuccess;
}
}   // namespace f4m_141021f80
