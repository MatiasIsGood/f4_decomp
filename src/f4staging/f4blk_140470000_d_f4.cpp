// src/f4staging/f4blk_140470000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14047d030
namespace f4m_14047d030 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSExtraData {
    void* vtable;
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

private:
    char listData[0x18];
};

class ExtraDataList {
public:
    BSExtraData* GetExtraData(unsigned char type) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.GetExtraData(type);
    }

private:
    char precedingExtraData[8];
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* list, unsigned char type);

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

struct RADIO_DATA {
    uint32_t stationFormID;
    float radius;
    float staticPercentage;
    union {
        bool useEmitterLocation;
        uint32_t flags;
    };
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& data) const;

private:
    char precedingExtraList[0x100 - 0x30];
    ExtraDataList* spExtraList;
};

class ExtraRadioData : public BSExtraData {
public:
    RADIO_DATA data;
};

class ExtraRadioRepeater : public BSExtraData {
public:
    BSPointerHandle<TESObjectREFR> transmitter;
    float radius;
    float staticPercentage;
    bool useEmitterLocation;
};

enum { kExtraRadioData = 0x64, kExtraRadioRepeater = 0x82 };

// src: PC_PDB_2019 0x14047d030
bool TESObjectREFR::GetTransmitterData(RADIO_DATA& data) const
{
    bool found = false;
    ExtraRadioData* radio = static_cast<ExtraRadioData*>(spExtraList->GetExtraData(kExtraRadioData));
    if (!radio) {
        ExtraRadioRepeater* repeater = static_cast<ExtraRadioRepeater*>(spExtraList->GetExtraData(kExtraRadioRepeater));
        if (repeater) {
            NiPointer<TESObjectREFR> transmitter;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(repeater->transmitter, transmitter);
            if (TESObjectREFR* source = transmitter.get()) {
                ExtraRadioData* sourceRadio = static_cast<ExtraRadioData*>(FUN_1400436a0(source->spExtraList, kExtraRadioData));
                if (sourceRadio) {
                    found = true;
                    data.stationFormID = sourceRadio->data.stationFormID;
                    data.radius = repeater->radius;
                    data.staticPercentage = repeater->staticPercentage;
                    data.useEmitterLocation = repeater->useEmitterLocation;
                }
                source->DecRefCount();
            }
        }
    } else {
        data = radio->data;
        found = true;
    }
    return found;
}
}   // namespace f4m_14047d030

// @f4 0x14047d3b0
namespace f4m_14047d3b0 {
class TESBoundObject;
class TESWaterForm;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
namespace TESObjectACTIDefs {
struct RadioReceiverData {
    BGSSoundOutput* pOutputOverride;
    float fFrequency;
    float fVolume;
    bool bActive;
    bool NoStatic;
};
}
class TESForm {
public:
    virtual ~TESForm();
    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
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
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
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
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const;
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
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short uiUnknown10; // meaning unknown
    unsigned char cType;
};

class ExtraRadioReceiver : public BSExtraData {
public:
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
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BaseExtraList list;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(unsigned char type) const {
        ReadGuard guard(lock);
        return list.GetExtraData(type);
    }
};

// src: PC_PDB_2019 0x14047d3b0
bool TESObjectREFR::GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arOutData) const
{
    bool found = false;
    {
        ReadGuard guard(spExtraList.pPtr->lock);
        const ExtraRadioReceiver* receiver =
            static_cast<ExtraRadioReceiver*>(spExtraList.pPtr->GetExtraData(0xc0));
        if (receiver) {
            arOutData = receiver->data;
            found = true;
        }
    }
    if (!found) {
        bool hasReceiver = false;
        TESBoundObject* base = data.pObjectReference;
        if (base && base->cFormType == 0x1b) {
            const TESObjectACTI* activator = static_cast<const TESObjectACTI*>(base);
            bool isRadio = (activator->uiFlags >> 4) & 1;
            if (isRadio) {
                activator->QReceiverData(arOutData);
                hasReceiver = true;
            }
        }
        found = hasReceiver;
    }
    return found;
}
}   // namespace f4m_14047d3b0

// @f4 0x14047df90
namespace f4m_14047df90 {
// The copy constructor and destructor are needed for the stored sound node name.
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int uiWriterThread;
    int iLock;
};

template <class Policy>
class BSAutoReadWriteLock
{
public:
    explicit BSAutoReadWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        Policy::Lock(arLock);
    }

    ~BSAutoReadWriteLock()
    {
        if (pLock)
            Policy::Unlock(*pLock);
    }

private:
    BSReadWriteLock* pLock;
};

struct ExtraReadLock
{
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForRead(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockRead(); }
};

struct ExtraWriteLock
{
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData
{
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

private:
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char eType;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

private:
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType)
    {
        BSAutoReadWriteLock<ExtraReadLock> lock(kLock);
        return kList.GetExtraData(aeType);
    }

    void AddExtra(BSExtraData* apExtra)
    {
        BSAutoReadWriteLock<ExtraWriteLock> lock(kLock);
        kList.AddExtra(apExtra);
    }

private:
    char pad00[8];
    BaseExtraList kList;
    BSReadWriteLock kLock;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }

    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRefCount() == 0)
            delete apObject;
    }

private:
    T* pObject;
};

extern "C" const unsigned int DAT_1436d13ec;

struct BSTScatterTableDefaultKVStorage {};
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int GetHash(unsigned int& arHash, const K& arKey)
    {
        BSCRC32::GenerateCRC(arHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return arHash;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::Entry* apEntries, unsigned int auiHash,
        const typename Traits::Key& arKey, const typename Traits::Value& arValue, F& arPrevious);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::Entry Entry;

public:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiLastFree(0), pEntries(0)
    {
        pSentinel = reinterpret_cast<const Entry*>(&DAT_1436d13ec);
    }

    struct InsertData
    {
        template <class T>
        explicit InsertData(T* apValue) : spdata(apValue) {}

        unsigned int uiHash;
        typename Traits::Value spdata;
    };

    __forceinline void SetAt(const typename Traits::Key& arKey, InsertData& arData)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        const unsigned int uiHash = Traits::HashPolicy::GetHash(arData.uiHash, arKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, uiHash, arKey, arData.spdata, previous))
            Rehash();
    }

private:
    void Rehash();

    unsigned int uiAllocatorFlags;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const Entry* pSentinel;
    void* pAllocatorData;
    Entry* pEntries;
};

class ExtraAnimSounds : public BSExtraData
{
public:
    class SoundData
    {
    public:
        SoundData(const BSFixedString& arNodeName, unsigned int aDescriptorID)
            : iRefCount(0), kNodeName(arNodeName), uiDescriptorID(aDescriptorID) {}

        void IncRefCount() { _InterlockedIncrement(&iRefCount); }
        long DecRefCount() { return _InterlockedDecrement(&iRefCount); }

        static void* operator new(size_t auiSize)
        {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        static void operator delete(void* apMemory)
        {
            MemoryManager::Instance().Deallocate(apMemory, false);
        }

    private:
        long iRefCount;
        BSFixedString kNodeName;
        unsigned int uiDescriptorID;
    };

    typedef BSTSmartPointer<SoundData> SoundPtr;
    typedef BSTScatterTableEntry<BSFixedString, SoundPtr, BSTScatterTableDefaultKVStorage> SoundEntry;
    typedef BSTScatterTableTraits<BSFixedString, SoundPtr, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<SoundEntry>, 8> SoundTraits;

    enum { TYPE = 0xcf };

    ExtraAnimSounds() : BSExtraData(TYPE) {}
    virtual ~ExtraAnimSounds();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

private:
    char pad18[8];

public:
    BSTScatterTableBase<SoundTraits> kSounds;
};

class TESObjectREFR : public TESForm
{
public:
    void AddAnimSound(const BSFixedString& arSoundKey, const BSFixedString& arNodeName, unsigned int aDescriptorID);

private:
    char pad20[0xe0];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x14047df90
void TESObjectREFR::AddAnimSound(const BSFixedString& arSoundKey, const BSFixedString& arNodeName,
    unsigned int aDescriptorID)
{
    ExtraAnimSounds* pSounds = static_cast<ExtraAnimSounds*>(spExtraList->GetExtraData(ExtraAnimSounds::TYPE));
    if (!pSounds) {
        pSounds = new ExtraAnimSounds;
        spExtraList->AddExtra(pSounds);
        AddChange(0x80000000u);
    }

    ExtraAnimSounds::SoundData* pData = new ExtraAnimSounds::SoundData(arNodeName, aDescriptorID);
    BSTScatterTableBase<ExtraAnimSounds::SoundTraits>::InsertData data(pData);
    pSounds->kSounds.SetAt(arSoundKey, data);
    ExtraAnimSounds::SoundPtr::Release(pData);
}
}   // namespace f4m_14047df90
