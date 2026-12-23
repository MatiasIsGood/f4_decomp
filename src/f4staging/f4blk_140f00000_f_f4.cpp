// src/f4staging/f4blk_140f00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140f0f190
namespace f4m_140f0f190 {
class Actor;
class AIProcess;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return this->uiHandle == arOther.uiHandle; }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteSelf();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }

    long uiRefCount;
    unsigned int uiUnknown0C;   // meaning unknown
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
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject.m_pObject != 0;
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();

    void* pSourceFiles;      // +0x08 TESFileContainer
    unsigned int iFormFlags; // +0x10
    unsigned int iFormID;    // +0x14
    uint16_t sInGameFormFlags;  // +0x18
    uint8_t cFormType;          // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
};

template <class T, class Owner>
class NiTFlags
{
public:
    T m_uFlags;   // name is a guess
};

class DetectionState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint32_t uiUnknown48;   // meaning unknown
    short sDetectionLevel;     // +0x4c, name is a guess
    short sAltDetectionLevel;  // +0x4e, name is a guess
    unsigned int uiFlags;      // +0x50, name is a guess
};

enum DETECTION_PRIORITY
{
    kDetectionPriorityHighest = 3   // src: reasoned
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetCommandingActor() const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);

    unsigned char unknownA[0x2d0 - 0x30];
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2d0
    unsigned char unknownB[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;               // +0x300
    unsigned char unknownC[0x43c - 0x308];
    unsigned int uiFlags;                     // +0x43c
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        if (this != &arOther)
            pEntry = arOther.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    T* data;              // +0x00
    unsigned int capacity; // +0x08
    unsigned int uiPad0C;   // padding of the allocator
    unsigned int size;     // +0x10
};

class ProcessLists
{
public:
    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aruiLOSCount);

    uint64_t uiUnknown00;              // BSTEventSink<PositionPlayerEvent> vtable
    uint64_t uiUnknown08;              // BSTSingletonSDM base
    uint64_t MovementSyncSema;         // +0x10 BSSemaphore
    float fCrimeUpdateTimer;           // +0x18
    float fRemoveExcessDeadTimer;      // +0x1c
    int iNumberHighActors;             // +0x20
    int iNumberFullyEnabledHighActors; // +0x24
    int iCrimeNumber;                  // +0x28
    BSPointerHandle<Actor> hStatdetect; // +0x2c
    bool bRunDetection;                // +0x30
    bool bShowDetectionStats;          // +0x31
    bool bProcessHigh;                 // +0x32
    bool bProcessLow;                  // +0x33
    bool bProcessMHigh;                // +0x34
    bool bProcessMLow;                 // +0x35
    bool bProcessSche;                 // +0x36
    bool bShowSubtitle;                // +0x37
    bool bUpdatingLowList;             // +0x38
    float fSecondsPassedNoProcess;     // +0x3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // +0x40
};

extern BSPointerHandle<Actor> DAT_1438cce04;
extern Actor* DAT_1459d6fd0;                    // the player
extern BSPointerHandle<Actor> DAT_145aa4390;    // the player handle
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;

// src: PC_PDB_2019 0x140f0f190
int ProcessLists::RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aruiLOSCount)
{
    aruiLOSCount = 0;
    int iHighestLevel = -1000;
    int iLevel = -1000;
    const BSPointerHandle<Actor> hStart = DAT_1438cce04;
    NiPointer<Actor> sphighactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hStart, sphighactor);

    BSTArray<BSPointerHandle<Actor> >::iterator it(0);
    BSTArray<BSPointerHandle<Actor> >::iterator end(0);
    for (it = HighActorHandleArray.begin(), end = HighActorHandleArray.end(); it != end; ++it)
    {
        BSPointerHandle<Actor> hactor = *it;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* pActor = spactor.m_pObject;
        if (pActor && !pActor->IsDead(false))
        {
            const bool bFlag9 = (pActor->m_uFlags.m_uFlags >> 9) & 1;
            const bool bFormFlag21 = (pActor->iFormFlags >> 21) & 1;
            const bool bFlag1 = (pActor->m_uFlags.m_uFlags >> 1) & 1;
            if (!bFlag9 && !bFormFlag21 && bFlag1 && pActor->pCurrentProcess)
            {
                if (apActor == DAT_1459d6fd0)
                {
                    const bool bMoreFlag26 = (pActor->uiFlags >> 26) & 1;
                    const bool bFlag26 = (pActor->m_uFlags.m_uFlags >> 26) & 1;
                    const bool bMoreFlag16 = (pActor->uiFlags >> 16) & 1;
                    if (bMoreFlag26 || bFlag26 || (bMoreFlag16 && pActor->GetCommandingActor() == DAT_145aa4390))
                        continue;
                }
                DetectionState* pState = pActor->RequestDetectionState(apActor, kDetectionPriorityHighest);
                if (pState)
                {
                    iLevel = pState->sDetectionLevel > pState->sAltDetectionLevel ? pState->sDetectionLevel : pState->sAltDetectionLevel;
                    const bool bLOS = (pState->uiFlags >> 3) & 1;
                    if (bLOS)
                        ++aruiLOSCount;
                    if (iLevel > iHighestLevel)
                    {
                        iHighestLevel = iLevel;
                        sphighactor = spactor;
                    }
                }
            }
        }
    }

    if (iLevel < 0 && sphighactor.m_pObject)
    {
        DetectionState* pState = sphighactor.m_pObject->RequestDetectionState(apActor, kDetectionPriorityHighest);
        int iDetection = pState->sDetectionLevel;
        int iAltDetection = pState->sAltDetectionLevel;
        if (iAltDetection > iDetection && fSneakSoundBaseValue.uValue.f >= static_cast<float>(iAltDetection))
            iHighestLevel = iDetection;
    }
    return iHighestLevel;
}
}   // namespace f4m_140f0f190

// @f4 0x140f0f4c0
namespace f4m_140f0f4c0 {
extern uint32_t DAT_1438cce04;

class HandleManager;
class Actor;

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apPtr) : pPtr(apPtr) {}
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pPtr != arOther.pPtr; }

        const T* pPtr;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    void* formFields[3];
};

template <typename T>
class NiPointer
{
public:
    NiPointer()
        : m_pObject(0)
    {
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IDBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
        : m_uiBits(DAT_1438cce04)
    {
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiBits(arOther.m_uiBits)
    {
    }

    bool operator!=(const BSUntypedPointerHandle& arOther) const
    {
        return m_uiBits != arOther.m_uiBits;
    }

    uint32_t m_uiBits;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle()
        : Handle()
    {
    }

    BSPointerHandle(const BSPointerHandle& arOther)
        : Handle(arOther)
    {
    }
};

struct HandleTableEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[];

template <typename T, typename Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut)
{
    uint32_t uiBits = arHandle.m_uiBits;
    if (uiBits == 0)
    {
        arOut = 0;
        return false;
    }

    uint32_t uiIndex = uiBits & 0x1fffff;
    HandleTableEntry& rEntry = DAT_1438cd030[uiIndex];
    arOut = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiBits & 0x3e00000)
        && (static_cast<uint32_t>(arOut->m_uiRefCount) >> 11) == uiIndex)
        return true;

    arHandle.m_uiBits = 0;
    arOut = 0;
    return false;
}

class Actor : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    void NotifyActorLoaded(Actor* apActor);
};

class ProcessLists
{
public:
    void NotifyActorLoaded(Actor* apActor) const;

private:
    uint64_t pad00[8];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0f4c0
void ProcessLists::NotifyActorLoaded(Actor* apActor) const
{
    typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
    ActorHandle hLoadedActor = apActor ? ActorHandle(apActor->GetActorHandle()) : ActorHandle();

    for (ActorHandle hactor : HighActorHandleArray)
    {
        if (hactor != hLoadedActor)
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
            if (spactor)
            {
                spactor->NotifyActorLoaded(apActor);
            }
        }
    }
}
}   // namespace f4m_140f0f4c0

// @f4 0x140f0f5b0
namespace f4m_140f0f5b0 {
// The base of every form. src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
// An object that handles can point at; low 10 bits of its count are references. src: PC_PDB_2019
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); if ((newRefCount & 0x3ff) == 0) DeleteThis();
    }
    uint32_t uiRefCount;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<T>)
template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    void IncRef() { if (m_pObject) m_pObject->IncRefCount(); }
    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019
template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}
// const overload. src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BSPathingLocation {
public:
    BSPathingLocation(); ~BSPathingLocation();
    NiPoint3 position; uint32_t flags; void* navMesh; void* cell; void* refr; void* edge; void* node;
};
class AIProcess { public: void SetDoorActivated(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > door, bool activated); };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromPoint(const NiPoint3& point) const;
};
class ActorMover { public: bool GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& door, BSPathingLocation& loc) const; };
class Actor : public TESObjectREFR {
public:
    ActorMover* GetCurrentActorMover() const;
    char padActor[0x2d0];
    AIProcess* pProcess;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class IterBase { public: ~IterBase() {} };
template <class T> struct PlIter : IterBase {
    T* p;
    PlIter(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    bool operator!=(const PlIter& o) const { return p != o.p; }
    PlIter& operator++() { ++p; return *this; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    PlIter<T> begin() { T* first = 0; if (size) first = static_cast<T*>(this->data); return PlIter<T>(first); }
    PlIter<T> end() { T* last; if (!size) last = 0; else last = static_cast<T*>(this->data) + size; return PlIter<T>(last); }
};

extern float DAT_14372c408;

class ProcessLists {
public:
    void AlertActorsToDoorOpen(TESObjectREFR* apDoor);
    char pad[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140f0f5b0
void ProcessLists::AlertActorsToDoorOpen(TESObjectREFR* apDoor)
{
        for (ActorHandle& h : HighActorHandleArray) {
        ActorHandle hactor = h;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            ActorMover* mover = spactor->GetCurrentActorMover();
            if (mover) {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hdoor;
                BSPathingLocation loc;
                mover->GetNextTeleportDoorOnLoadedPath(hdoor, loc);
                NiPointer<TESObjectREFR> spdoor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hdoor, spdoor);
                if (spdoor == apDoor) {
                    float r = DAT_14372c408;
                    float dist = spactor->GetDistanceSqFromPoint(loc.position);
                    if (!(dist > r * r)) {
                        spactor->pProcess->SetDoorActivated(hdoor, true);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140f0f5b0

// @f4 0x140f0fdb0
namespace f4m_140f0fdb0 {
// src: PC_PDB_2019 0x140f0fdb0

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { FUN_141b10fd0(this); }
    ~BSTArrayHeapAllocatorPart() { FUN_141b11250(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        T* pData = static_cast<T*>(data);
        if (pData) {
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pData[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDest) const;
};

class BGSSaveLoadScrapBuffer {
public:
    void* pBuffer;
    uint64_t unk08;
    uint64_t unk10;
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    uint32_t LoadVariableSizedValue();

    void* vtable;
    BGSSaveLoadScrapBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

enum TEMP_EFFECT_TYPE { TEMP_EFFECT_TYPE_COUNT = 7 };

class BSTempEffect : public NiRefObject {
public:
    static BSTempEffect* CreateEffectForLoadGame(TEMP_EFFECT_TYPE aeType);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};
extern uint32_t DAT_1437437b8;

class BGSDecalManager {
public:
    void LoadAllDecals(BGSLoadGameBuffer* apBuffer);
};
extern BGSDecalManager* DAT_1458d4660;

template <class T>
struct BSSpinLockInlinePolicy {
    static __forceinline void Lock(T& arLock)
    {
        const uint32_t uiThread = GetCurrentThreadId();
        if (arLock.owningThread == uiThread) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThread;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

class ProcessLists {
public:
    void LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad000[0xf8];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
};

static __forceinline void LoadEffects(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arArray, BGSLoadGameBuffer* apBuffer)
{
    const uint32_t uiCount = apBuffer->LoadVariableSizedValue();
    arArray.SetSize(uiCount);
    if (uiCount) {
    uint64_t uiOffset = 0;
    for (uint32_t i = 0; i < uiCount; ++i) {
        char* pData = static_cast<char*>(arArray.data);
        TEMP_EFFECT_TYPE etype = TEMP_EFFECT_TYPE_COUNT;
        apBuffer->LoadDataEndian(&etype, 4, 4);
        *reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset) = BSTempEffect::CreateEffectForLoadGame(etype);
        (*reinterpret_cast<NiPointer<BSTempEffect>*>(pData + uiOffset))->LoadGame(apBuffer);
        uiOffset += sizeof(NiPointer<BSTempEffect>);
    }}
}

void ProcessLists::LoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    DAT_1458d4660->LoadAllDecals(apLoadGameBuffer);
    uint32_t uinextID = 0;
    apLoadGameBuffer->LoadDataEndian(&uinextID, 4, 4);
    DAT_1437437b8 = uinextID;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> tempArray;
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(GlobalEffectsLock);
        tempArray.AppendTo(GlobalTempEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(MagicEffectsLock);
        tempArray.AppendTo(MagicEffectA);
    }
    LoadEffects(tempArray, apLoadGameBuffer);
    {
        BSAutoLock<BSSpinLock, BSSpinLockInlinePolicy> locker(InterfaceEffectsLock);
        tempArray.AppendTo(InterfaceEffectA);
    }
}
}   // namespace f4m_140f0fdb0
