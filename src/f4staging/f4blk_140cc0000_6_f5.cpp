// src/f4staging/f4blk_140cc0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140cc60a0
namespace f4m_140cc60a0 {
// src: PC_PDB_2019 0x140cc60a0

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct FloatIntEntry {
    float key;
    int value;
    FloatIntEntry* pNext;
};

struct NoOpPreviousValueFunctor {};
struct AlwaysMatchFunctor {};

struct FloatIntMap;
bool FUN_140ccc2d0(FloatIntMap* apThis, FloatIntEntry* apEntries, unsigned int auiCRC, const float& arKey, const int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
bool FUN_140cc90e0(FloatIntMap* apThis, FloatIntEntry* apEntries, unsigned int auiCRC, const float& arKey,
                   AlwaysMatchFunctor& arFunctor);
void FUN_140cd3c40(FloatIntMap* apThis);
void FUN_141b107a0(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);

struct FloatIntMap {
    __forceinline static unsigned int Hash(const float& arKey)
    {
        unsigned int uiCRC;
        FUN_141b107a0(uiCRC, *reinterpret_cast<const unsigned int*>(&arKey), 0);
        return uiCRC;
    }
    __forceinline bool GetAtHashed(unsigned int uiCRC, const float& arKey, int& arValue)
    {
        FloatIntEntry* pResult = 0;
        if (pEntries) {
            FloatIntEntry* pEntry = &pEntries[uiCRC & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (arKey == pEntry->key) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bResult = pResult != 0;
        if (bResult)
            arValue = pResult->value;
        return bResult;
    }
    __forceinline bool GetAt(const float& arKey, int& arValue)
    {
        unsigned int uiCRC = Hash(arKey);
        return GetAtHashed(uiCRC, arKey, arValue);
    }
    __forceinline void SetAt(const float& arKey, const int& arValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiCRC = Hash(arKey);
        while (!FUN_140ccc2d0(this, pEntries, uiCRC, arKey, arValue, kFunctor))
            FUN_140cd3c40(this);
    }
    __forceinline bool RemoveAt(const float& arKey)
    {
        AlwaysMatchFunctor kFunctor;
        unsigned int uiCRC = Hash(arKey);
        return FUN_140cc90e0(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiSize;          // 0x04
    unsigned int uiFree;          // 0x08
    unsigned int uiLastFree;      // 0x0c
    FloatIntEntry* pSentinel;     // 0x10
    void* pAllocPad;              // 0x18
    FloatIntEntry* pEntries;      // 0x20
};

struct PipboyFrequencyDetectionEvent {
    float fFrequency;
    bool bDetected;
};

struct PipboyTransmitterDetectionEvent {
    TESObjectREFR* pRef;
    bool bDetected;
};

struct RadioState {
    char pad00[0x4c];
    float fFrequency;    // 0x4c
    char pad50[0xc];
    bool bEnabled;       // 0x5c
};

struct TransmitterData {
    char pad00[0x30];
    ObjectRefHandle hTransmitter;   // 0x30
    ObjectRefHandle hSource;        // 0x34
    float fFrequency;               // 0x38
};

__declspec(noalias) bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
const char* FUN_14040b760(TESObjectREFR* apRef);
void FUN_140ae2af0(const char* apText);
void FUN_140cc1b90(bool abFirst, bool abSecond);
bool FUN_140cc5ea0(ObjectRefHandle aTransmitter, ObjectRefHandle aSource);
void FUN_140cd2830(void* apSource, const PipboyFrequencyDetectionEvent& arEvent);
void FUN_140cd2e30(void* apSource, const PipboyTransmitterDetectionEvent& arEvent);
int FUN_1400431d0(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern FloatIntMap DAT_143789638;
extern bool DAT_1437894e8;
extern RadioState* DAT_145a6be30;
extern bool DAT_145a6be3c;
extern char DAT_145a731d0;
extern char DAT_145a73230;
extern SettingT<GameSettingCollection> sRadioSignalLost;
extern SettingT<GameSettingCollection> sRadioStationDefaultName;

// src: PC_PDB_2019 0x140cc60a0
void FUN_140cc60a0(const TransmitterData& arTransData)
{
    NiPointer<TESObjectREFR> sptransRef;
    FUN_14000ac90(arTransData.hTransmitter, sptransRef);
    NiPointer<TESObjectREFR> spsourceRef;
    FUN_14000ac90(arTransData.hSource, spsourceRef);

    int itransCount;
    if (DAT_143789638.GetAt(arTransData.fFrequency, itransCount)) {
        --itransCount;
        if (itransCount > 0) {
            DAT_143789638.SetAt(arTransData.fFrequency, itransCount);
        } else {
            DAT_143789638.RemoveAt(arTransData.fFrequency);
            TESObjectREFR* spRef = arTransData.hSource.iBits ? spsourceRef : sptransRef;
            if (!DAT_1437894e8) {
                const char* pName = 0;
                if (spRef)
                    pName = FUN_14040b760(spRef);
                if (!pName || !*pName)
                    pName = sRadioStationDefaultName.uValue.str;
                char acBuffer[0x400];
                FUN_1400431d0(acBuffer, 0x400, sRadioSignalLost.uValue.str, pName);
                FUN_140ae2af0(acBuffer);
            }
            PipboyFrequencyDetectionEvent kFreqEvent;
            kFreqEvent.fFrequency = arTransData.fFrequency;
            kFreqEvent.bDetected = false;
            FUN_140cd2830(&DAT_145a731d0, kFreqEvent);
            RadioState* pRadio = DAT_145a6be30;
            if (pRadio && pRadio->bEnabled && pRadio->fFrequency == arTransData.fFrequency) {
                FUN_140cc1b90(false, true);
                DAT_145a6be3c = true;
            }
        }
        if (sptransRef) {
            PipboyTransmitterDetectionEvent kEvent;
            kEvent.pRef = sptransRef;
            kEvent.bDetected = false;
            FUN_140cd2e30(&DAT_145a73230, kEvent);
        }
        if (spsourceRef) {
            bool bOther = FUN_140cc5ea0(arTransData.hTransmitter, arTransData.hSource);
            if (!bOther) {
                PipboyTransmitterDetectionEvent kEvent;
                kEvent.pRef = spsourceRef;
                kEvent.bDetected = bOther;
                FUN_140cd2e30(&DAT_145a73230, kEvent);
            }
        }
    }
}
}   // namespace f4m_140cc60a0

// @f4 0x140cc6e50
namespace f4m_140cc6e50 {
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
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint32_t unk30;                         // 30
    BSPointerHandle<TESObjectREFR> hOwner;  // 34
    float fFrequency;                       // 38
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData)
struct ReceiverData
{
    // src: PC_PDB_2019 0x140cc3b60 (`anonymous namespace'::ReceiverData::UpdateRangeInfo)
    RangeInfo_140cc3b60* FUN_140cc3b60(BSPointerHandle<TESObjectREFR> ahTransRef, const RADIO_DATA& arData,
        BSPointerHandle<TESObjectREFR> ahOwner, void* apUnused);

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint32_t unk48;             // 48
    float fFrequency;           // 4c
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082fa70
    float QDefaultSpeedOfSound();
}

// src: PC_PDB_2019 (the closure of a lambda in Game/Misc/RadioManager.cpp)
// src: reasoned name (the captures: the receiver, the closest frequency gap so far and the frequency it belongs to)
struct lambda_a8e809a9ecab1717c29c694da8329b76
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahTransRef,
        TransmitterData* apTransData) const;

    ReceiverData* pReceiver;    // 00
    float& fBestDelta;          // 08
    float& fBestFrequency;      // 10
};

// src: PC_PDB_2019 0x140cc6e50
// Finds the transmitter whose frequency lies closest to the one the receiver is tuned to and that the receiver
// is in range of.
BSContainer::ForEachResult lambda_a8e809a9ecab1717c29c694da8329b76::operator()(
    const BSPointerHandle<TESObjectREFR>& ahTransRef, TransmitterData* apTransData) const
{
    // How far the transmitter's frequency lies from the receiver's.
    float fDelta = fabsf(pReceiver->fFrequency - apTransData->fFrequency);
    // Only a gap within the limit that beats the closest one so far is considered.
    if (fDelta <= BGSAudio::QDefaultSpeedOfSound() && fDelta < fBestDelta) {
        RADIO_DATA radioData;
        bool bHasData = false;
        // Read the transmitter's radio data from its reference.
        // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
        // reference was found; one pointer handed straight to the lookup and released by hand reorders the
        // stores before the lookup and the registers after it.
        NiPointer<TESObjectREFR> spfound(LookupRefByHandle(ahTransRef));
        if (spfound) {
            BSScopedHandleRef<TESObjectREFR> spref(spfound);
            bHasData = spref->GetTransmitterData(radioData);
        }
        // The receiver must be in range of the transmitter; then it becomes the closest one.
        if (bHasData) {
            RangeInfo_140cc3b60* pInfo = pReceiver->FUN_140cc3b60(ahTransRef, radioData, apTransData->hOwner, 0);
            if (pInfo->bInRange) {
                fBestDelta = fDelta;
                fBestFrequency = apTransData->fFrequency;
            }
        }
    }
    // Go on with the next transmitter.
    return BSContainer::kContinue;
}
}   // namespace f4m_140cc6e50
