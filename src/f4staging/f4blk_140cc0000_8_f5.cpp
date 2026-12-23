// src/f4staging/f4blk_140cc0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140cc8090
namespace f4m_140cc8090 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (RADIO_DATA)
// src: reasoned name (the members: the frequency first, the rest cleared on construction)
struct RADIO_DATA
{
    RADIO_DATA() : fFrequency(0.0f), fRange(0.0f), uiFlags(0), bValid(false) {}

    float fFrequency;           // 00
    float fRange;               // 04
    uint32_t uiFlags;           // 08
    bool bValid;                // 0c
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047d030
    bool GetTransmitterData(RADIO_DATA& arData) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x14082fa90 (BGSAudio::QPipboyRadioMinFrequency)
float FUN_14082fa90();
// src: PC_PDB_2019 0x14082faa0 (BGSAudio::QPipboyRadioMaxFrequency)
float FUN_14082faa0();

// src: reasoned name (the closure of the channel purge: the transmitter's handle, captured by reference)
struct OuterCtx_140cc9420
{
    const BSPointerHandle<TESObjectREFR>* pTransRef;
};

// src: reasoned name (the transmitter's table of scene channels)
class IterScatterTable_140cc9420
{
public:
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx_140cc9420* apCtx);

    uint64_t unk00;             // 00  the first word of the table; the rest is not used here
};

// src: reasoned name (the range answer of the receiver; only the in-range flag at 3c is used here)
struct RangeInfo_140cc3b60
{
    uint32_t unk00;             // 00
    uint32_t unk04;             // 04
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint32_t unk38;             // 38
    bool bInRange;              // 3c
};

// src: PC_PDB_2019 (`anonymous namespace'::TransmitterData)
// src: reasoned name (the members used here)
struct TransmitterData
{
    uint64_t unk00;                         // 00
    IterScatterTable_140cc9420 channels;    // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint32_t unk30;                         // 30
    BSPointerHandle<TESObjectREFR> hOwner;  // 34
    uint32_t unk38;                         // 38
    uint16_t unk3c;                         // 3c
    bool bDetected;                         // 3e
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData)
struct ReceiverData
{
    // src: PC_PDB_2019 0x140cc3b60 (`anonymous namespace'::ReceiverData::UpdateRangeInfo)
    RangeInfo_140cc3b60* FUN_140cc3b60(BSPointerHandle<TESObjectREFR> ahTransRef, const RADIO_DATA& arData,
        BSPointerHandle<TESObjectREFR> ahOwner, void* apUnused);
};

// src: PC_PDB_2019 0x145a6be30 (`anonymous namespace'::pPipboyReceiver)
extern ReceiverData* DAT_145a6be30;

// src: PC_PDB_2019 0x140cc4510 (`anonymous namespace'::AddDetectedTransmitter)
void FUN_140cc4510(TransmitterData* apTransData);
// src: PC_PDB_2019 0x140cc60a0 (`anonymous namespace'::RemoveDetectedTransmitter)
void FUN_140cc60a0(TransmitterData* apTransData);

// src: PC_PDB_2019 (the closure of a lambda in Game/Misc/RadioManager.cpp; it captures nothing)
struct lambda_298336ac02bbcee4c6be3e113868cced
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahTransRef,
        TransmitterData* apTransData) const;
};

// src: PC_PDB_2019 0x140cc8090
// Updates whether the Pipboy receiver picks up one transmitter, then drops the transmitter's empty channels.
BSContainer::ForEachResult lambda_298336ac02bbcee4c6be3e113868cced::operator()(
    const BSPointerHandle<TESObjectREFR>& ahTransRef, TransmitterData* apTransData) const
{
    if (DAT_145a6be30) {
        RADIO_DATA radioData;
        bool bHasData = false;
        // Read the transmitter's radio data from its reference.
        NiPointer<TESObjectREFR> spfound(LookupRefByHandle(ahTransRef));
        if (spfound) {
            BSScopedHandleRef<TESObjectREFR> spref(spfound);
            bHasData = spref->GetTransmitterData(radioData);
        }
        if (bHasData) {
            float fFrequency = radioData.fFrequency;
            // Only frequencies the Pipboy can tune to are detected.
            if (fFrequency >= FUN_14082fa90() && fFrequency <= FUN_14082faa0()) {
                bool bWasDetected = apTransData->bDetected;
                RangeInfo_140cc3b60* pInfo =
                    DAT_145a6be30->FUN_140cc3b60(ahTransRef, radioData, apTransData->hOwner, 0);
                if (bWasDetected != pInfo->bInRange) {
                    apTransData->bDetected = pInfo->bInRange;
                    if (bWasDetected)
                        FUN_140cc60a0(apTransData);
                    else
                        FUN_140cc4510(apTransData);
                }
            }
        }
    }
    // Drop the channels that no longer play anything.
    OuterCtx_140cc9420 ctx;
    ctx.pTransRef = &ahTransRef;
    apTransData->channels.PurgeEmptyChannels(&ctx);
    return BSContainer::kContinue;
}
}   // namespace f4m_140cc8090

// @f4 0x140cc87b0
namespace f4m_140cc87b0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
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
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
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
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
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

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A radio transmitter's data; its frequency (offset 0x38) is not in the shared headers yet.
struct TransmitterData
{
    float QFrequency() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38); }
};

// A lambda in RadioManager.cpp, walking the transmitters: it captures by reference the frequency looked for, a found
// flag and the name of the transmitter on that frequency, and stops at the first match.
struct FindTransmitterNameLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahTransRef, const TransmitterData* apTransData) const;

    float& rfFrequency;
    bool& rbFound;
    const char*& rpName;
};

// src: PC_PDB_2019 0x140cc87b0
BSContainer::ForEachResult FindTransmitterNameLambda::operator()(BSPointerHandle<TESObjectREFR>& ahTransRef,
                                                                 const TransmitterData* apTransData) const
{
    if (apTransData->QFrequency() == rfFrequency)
    {
        rbFound = true;
        NiPointer<TESObjectREFR> sptransRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTransRef, sptransRef);
        rpName = sptransRef ? sptransRef->GetDisplayFullName() : 0;
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140cc87b0

// @f4 0x140cc8c50
namespace f4m_140cc8c50 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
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
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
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
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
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

class TESBoundObject;

// A transmitter's radio data, filled by TESObjectREFR::GetTransmitterData (three values and a flag; their meaning is not
// known yet).
struct RADIO_DATA
{
    RADIO_DATA() : fValue0(0.0f), fValue1(0.0f), fValue2(0.0f), bFlag(false) {}

    float fValue0;
    float fValue1;
    float fValue2;
    bool bFlag;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A radio transmitter's data; its frequency (offset 0x38) is not in the shared headers yet.
struct TransmitterData
{
    float QFrequency() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38); }
};

// The radio data of the reference a handle names.
inline bool GetTransmitterData(BSPointerHandle<TESObjectREFR> ahRef, RADIO_DATA& arData)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (spRef)
        return spRef->GetTransmitterData(arData);
    return false;
}

// The inner lambda this one hands each transmitter on the frequency to (its call operator is FUN_140cc8270).
struct TransmitterVisitorLambda
{
    BSContainer::ForEachResult FUN_140cc8270(BSPointerHandle<TESObjectREFR> ahTransRef, const TransmitterData* apTransData,
                                             RADIO_DATA& arRadioData);
};

// A lambda in RadioManager.cpp walking the transmitters: those on the captured frequency that have radio data are
// handed to the captured visitor, whose answer becomes the walk's result.
struct VisitTransmittersOnFrequencyLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahTransRef, const TransmitterData* apTransData) const;

    float& rfFrequency;
    BSContainer::ForEachResult& reResult;
    TransmitterVisitorLambda& rkVisitor;
};

// src: PC_PDB_2019 0x140cc8c50
BSContainer::ForEachResult VisitTransmittersOnFrequencyLambda::operator()(BSPointerHandle<TESObjectREFR>& ahTransRef,
                                                                          const TransmitterData* apTransData) const
{
    if (apTransData->QFrequency() == rfFrequency)
    {
        RADIO_DATA radioData;
        if (GetTransmitterData(ahTransRef, radioData))
            reResult = rkVisitor.FUN_140cc8270(ahTransRef, apTransData, radioData);
    }
    return reResult;
}
}   // namespace f4m_140cc8c50
