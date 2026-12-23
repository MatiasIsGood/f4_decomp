// src/f4staging/f4blk_140830000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140832600
namespace f4m_140832600 {
class BSIMusicTrack;
class ScrapHeap;

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                   unsigned int count, unsigned int itemSize);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int capacity)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        FUN_141b10d50(this, allocator, capacity, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int range);
}

namespace BGSMusicUtil {
bool QualifyTracks(const BSTArray<BSIMusicTrack*>& tracks, BSScrapArray<unsigned int>& qualifiedTracks,
                   bool excludeTrack, unsigned int excludedIndex);

// src: PC_PDB_2019 0x140832600
bool PickRandomTrack(unsigned int& selectedIndex, const BSTArray<BSIMusicTrack*>& tracks,
                     bool excludeTrack, unsigned int excludedIndex)
{
    const unsigned int capacity = tracks.size;
    bool found = false;
    BSScrapArray<unsigned int> qualifiedTracks(capacity);
    if (QualifyTracks(tracks, qualifiedTracks, excludeTrack, excludedIndex)) {
        selectedIndex = qualifiedTracks[BSRandom::UnsignedInt(qualifiedTracks.size)];
        found = true;
    }
    return found;
}
}
}   // namespace f4m_140832600

// @f4 0x140832870
namespace f4m_140832870 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    T* get() const { return m_pObject; }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESBoundObject : public TESForm {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsFurniture() const;
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    float Angle[4];                       // +0xc0, data.Angle (NiPoint3A)
    float Location[4];                    // +0xd0, data.Location (NiPoint3A)
    TESBoundObject* pObjectReference;     // +0xe0, data.pObjectReference
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class Actor : public TESObjectREFR {
};

class PlayerCharacter : public Actor {
public:
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

// The player (set at run time).
extern PlayerCharacter* DAT_145aa4388;

class BGSEntryPointFunctionDataActivateChoice;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_0E = 0xE
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    void* GetData() { return (uiCapacityAndLocal & 0x80000000) != 0 ? static_cast<void*>(&pLocalOrHeap) : pLocalOrHeap; }

    uint32_t uiCapacityAndLocal;
    void* pLocalOrHeap;
    void* pLocal1;
    void* pLocal2;
    void* pLocal3;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    void Free() {
        if (GetData()) {
            Deallocate();
            uiSize = 0;
        }
    }

    uint32_t uiSize;
};

struct PickRefUpdateEvent {
    ObjectRefHandle Handle;
    bool HasChanged;
    bool ActivateDistChange;
    bool ConnectionTypeChange;
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser();
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent) = 0;

    long uiRefCount;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent);

    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice*, 4> ActivateChoiceListA;
    float SkipDefaultChoice;
};

// src: PC_PDB_2019 0x140832870
void ActivateChoiceListener::UpdatePickRef(const PickRefUpdateEvent& arEvent)
{
    NiPointer<TESObjectREFR> sppickRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arEvent.Handle, sppickRef);
    if (sppickRef) {
        ActivateChoiceListA.Free();
        SkipDefaultChoice = 0.0f;
        Actor* pActor = DAT_145aa4388->GetActorDoingPlayerCommand();
        if (!pActor || pActor == sppickRef || DAT_145aa4388->CloseEnoughForPlayerToActivate(sppickRef)) {
            BGSObjectInstance pickRefInstance(sppickRef, nullptr);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_0E, DAT_145aa4388, &pickRefInstance,
                                            &ActivateChoiceListA, sppickRef.get(), &SkipDefaultChoice);
        }
    }
}
}   // namespace f4m_140832870
