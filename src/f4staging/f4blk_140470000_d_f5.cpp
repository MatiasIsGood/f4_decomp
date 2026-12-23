// src/f4staging/f4blk_140470000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14047d4e0
namespace f4m_14047d4e0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class BGSSoundOutput;

namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}
    RadioReceiverData(BGSSoundOutput* apSoundOutput, float afFrequency, float afVolume, bool abStartsActive, bool abNoSignalStatic)
        : pSoundOutput(apSoundOutput), fFrequency(afFrequency)
    {
        float fClamped = afVolume > 1.0f ? 1.0f : (afVolume < 0.0f ? 0.0f : afVolume);
        fVolume = fClamped;
        bStartsActive = abStartsActive;
        bNoSignalStatic = abNoSignalStatic;
    }

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void AddExtraLocked(BSExtraData* apExtra)
    {
        BSAutoWriteLock kLock(ExtraRWLock);
        ExtraData.AddExtra(apExtra);
    }
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    char pad08[0x12];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
void RegisterRadioReceiver(TESObjectREFR& arRef, const TESObjectACTIDefs::RadioReceiverData& arData);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void AddChange(unsigned int auiChangeFlags);

    void MakeReceiver(float aFreq, float aVolume, BGSSoundOutput* apOutputOverride, bool aActive, bool aNoStatic);
    // TESObjectREFR::IsCellAttached.
    bool FUN_1403f4d70() const;

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047d4e0
void TESObjectREFR::MakeReceiver(float aFreq, float aVolume, BGSSoundOutput* apOutputOverride, bool aActive, bool aNoStatic)
{
    TESObjectACTIDefs::RadioReceiverData newReceiverData(apOutputOverride, aFreq, aVolume, aActive, aNoStatic);
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    if (pReceiver)
    {
        if (bHasBaseData && newReceiverData == baseReceiverData)
            spExtraList->RemoveExtra(0xc0);
        else
            pReceiver->kData = newReceiverData;
    }
    else if (!bHasBaseData || !(newReceiverData == baseReceiverData))
    {
        pReceiver = new ExtraRadioReceiver(newReceiverData);
        spExtraList->AddExtraLocked(pReceiver);
        AddChange(0x80000000);
    }
    if (FUN_1403f4d70())
        RadioManager::RegisterRadioReceiver(*this, newReceiverData);
}
}   // namespace f4m_14047d4e0

// @f4 0x14047d740
namespace f4m_14047d740 {
class TESBoundObject;
class TESWaterForm;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
namespace TESObjectACTIDefs {
struct RadioReceiverData {
    RadioReceiverData() : pOutputOverride(0), fFrequency(0.0f), fVolume(1.0f), bActive(true), NoStatic(false) {}
    bool operator==(const RadioReceiverData& arData) const {
        return pOutputOverride == arData.pOutputOverride && fFrequency == arData.fFrequency &&
               fVolume == arData.fVolume && bActive == arData.bActive && NoStatic == arData.NoStatic;
    }
    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverActive(BSPointerHandle<TESObjectREFR> aReceiver, bool abActive);
}

class TESForm {
public:
    virtual ~TESForm();
    // UnknownVirtual slots: not used here, kept only for the vtable layout.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual bool AddChange(int aiChangeFlags);
    void* SourceFiles;                // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    uint64_t uiUnknown10;               // meaning unknown
    uint64_t uiUnknown18;               // meaning unknown
    TESBoundObject* pUnknown20;         // the base object (TESObjectACTI is tested)
    uint64_t uiUnknown28;               // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool SetReceiverActive(bool abActive);
    BSPointerHandle<TESObjectREFR> GetHandle();
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};
class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;
class BGSLocationRefType;
class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSOpenCloseForm : public BaseFormComponent
{
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    void* pProperties;  // +08 guess
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    BGSLocationRefType* pForcedType;  // +08 guess
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    BGSTerminal* pTerminal;  // +08 guess
};

class BGSNavmeshableObject
{
};
class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const;
    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

class BSExtraData {
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), cEtype(aeType) {}
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class ExtraRadioReceiver : public BSExtraData {
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), data(arData) {}
    virtual ~ExtraRadioReceiver();
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    TESObjectACTIDefs::RadioReceiverData data; // inferred
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> WriteGuard;

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    BaseExtraList list;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(unsigned char type) const {
        ReadGuard guard(lock);
        return list.GetExtraData(type);
    }
};


// src: PC_PDB_2019 0x14047d740
bool TESObjectREFR::SetReceiverActive(bool abActive)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool hasBaseData = false;
    TESBoundObject* base = data.pUnknown20;
    if (base && base->cFormType == 0x1b) {
        const TESObjectACTI* activator = static_cast<const TESObjectACTI*>(base);
        bool isRadio = (activator->uiFlags >> 4) & 1;
        if (isRadio) {
            activator->QReceiverData(baseReceiverData);
            hasBaseData = true;
        }
    }

    WriteGuard guard(spExtraList.pPtr->lock);
    ExtraRadioReceiver* receiver = static_cast<ExtraRadioReceiver*>(spExtraList.pPtr->GetExtraData(0xc0));
    bool result;
    if (!hasBaseData && !receiver) {
        result = false;
    } else {
        result = true;
        bool currentActive = receiver ? receiver->data.bActive : baseReceiverData.bActive;
        if (currentActive != abActive) {
            RadioManager::SetReceiverActive(GetHandle(), abActive);
            if (receiver) {
                receiver->data.bActive = abActive;
                // The extra is dropped once it holds nothing beyond the base object data.
                if (hasBaseData && receiver->data == baseReceiverData)
                    spExtraList.pPtr->RemoveExtra(0xc0);
            } else {
                ExtraRadioReceiver* newReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList.pPtr->AddExtra(newReceiver);
                newReceiver->data.bActive = abActive;
                AddChange(0x80000000);
            }
        }
    }
    return result;
}
}   // namespace f4m_14047d740

// @f4 0x14047d9f0
namespace f4m_14047d9f0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class BGSSoundOutput;

namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    char pad08[0x12];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiver, float afFrequency);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetReceiverFrequency(float afFrequency);
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047d9f0
bool TESObjectREFR::SetReceiverFrequency(float afFrequency)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    bool bResult;
    if (!bHasBaseData && !pReceiver)
    {
        bResult = false;
    }
    else
    {
        bResult = true;
        float fCurrent = pReceiver ? pReceiver->kData.fFrequency : baseReceiverData.fFrequency;
        if (fCurrent != afFrequency)
        {
            RadioManager::SetReceiverFrequency(GetHandle(), afFrequency);
            if (pReceiver)
            {
                pReceiver->kData.fFrequency = afFrequency;
                if (bHasBaseData && pReceiver->kData == baseReceiverData)
                    spExtraList->RemoveExtra(0xc0);
            }
            else
            {
                pReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList->AddExtra(pReceiver);
                pReceiver->kData.fFrequency = afFrequency;
                AddChange(0x80000000);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14047d9f0

// @f4 0x14047dcd0
namespace f4m_14047dcd0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    explicit BSExtraData(unsigned char aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class BGSSoundOutput;

namespace TESObjectACTIDefs
{
// src: PC_PDB_2019 (TESObjectACTIDefs::RadioReceiverData)
struct RadioReceiverData
{
    RadioReceiverData() : pSoundOutput(0), fFrequency(0.0f), fVolume(1.0f), bStartsActive(true), bNoSignalStatic(false) {}

    bool operator==(const RadioReceiverData& arOther) const
    {
        return pSoundOutput == arOther.pSoundOutput && fFrequency == arOther.fFrequency && fVolume == arOther.fVolume && bStartsActive == arOther.bStartsActive &&
               bNoSignalStatic == arOther.bNoSignalStatic;
    }

    BGSSoundOutput* pSoundOutput;
    float fFrequency;
    float fVolume;
    bool bStartsActive;
    bool bNoSignalStatic;
};
} // namespace TESObjectACTIDefs

// src: PC_PDB_2019 (ExtraRadioReceiver)
class ExtraRadioReceiver : public BSExtraData
{
public:
    explicit ExtraRadioReceiver(const TESObjectACTIDefs::RadioReceiverData& arData) : BSExtraData(0xc0), kData(arData) {}
    virtual ~ExtraRadioReceiver();

    TESObjectACTIDefs::RadioReceiverData kData;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aucType);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    char pad08[0x12];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void QReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;
    bool IsRadio() const { return static_cast<bool>((usActiFlags >> 4) & 1); }

    char pad020[0x120];
    unsigned short usActiFlags;
};

class TESObjectREFR;

namespace RadioManager
{
bool SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiver, float afVolume);
} // namespace RadioManager

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool SetReceiverVolume(float afVolume);
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad008[0xd8];
    TESForm* pObjectReference;
    char pad0E8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047dcd0
bool TESObjectREFR::SetReceiverVolume(float afVolume)
{
    TESObjectACTIDefs::RadioReceiverData baseReceiverData;
    bool bHasBaseData = false;
    TESForm* pBase = pObjectReference;
    if (pBase && pBase->cFormType == 0x1b && static_cast<TESObjectACTI*>(pBase)->IsRadio())
    {
        static_cast<TESObjectACTI*>(pBase)->QReceiverData(baseReceiverData);
        bHasBaseData = true;
    }
    BSAutoWriteLock kLock(spExtraList->ExtraRWLock);
    ExtraRadioReceiver* pReceiver = static_cast<ExtraRadioReceiver*>(spExtraList->GetByType(0xc0));
    bool bResult;
    if (!bHasBaseData && !pReceiver)
    {
        bResult = false;
    }
    else
    {
        bResult = true;
        float fCurrent = pReceiver ? pReceiver->kData.fVolume : baseReceiverData.fVolume;
        if (fCurrent != afVolume)
        {
            RadioManager::SetReceiverVolume(GetHandle(), afVolume);
            if (pReceiver)
            {
                pReceiver->kData.fVolume = afVolume;
                if (bHasBaseData && pReceiver->kData == baseReceiverData)
                    spExtraList->RemoveExtra(0xc0);
            }
            else
            {
                pReceiver = new ExtraRadioReceiver(baseReceiverData);
                spExtraList->AddExtra(pReceiver);
                pReceiver->kData.fVolume = afVolume;
                AddChange(0x80000000);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14047dcd0
