// src/f4staging/f4blk_141260000_5_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include <new>

// @f4 0x1412652a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412652a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412652a0 (function name, the parameters aSelectedIndex, aInContainer and aQuantity and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, virtual function and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSAnimationSequencer;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BGSEquipSlot;
class TESPackage;
class TESTopicInfo;
class ActorCause;
class BGSDialogueBranch;
class DialogueResponse;
class NiAVObject;
class TESActorBase;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class TESWaterForm;
class BGSSoundDescriptorForm;
class TrapEntry;
class TargetEntry;
class MagicTarget;
class MagicCaster;
class TrapData;
class BSFaceGenNiNode;
class DynamicMemoryManagementPol;
template <class T, int CharacterCount, class Policy>
class BSStringT;
namespace MagicSystem
{
    enum CastingSource {};
}
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
enum BIPED_OBJECT {};
enum BGSEquipIndex {};
enum RESET_3D_FLAGS {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
enum COMMAND_REFUSAL_TYPE {};
class ActorValueInfo;
class TESFaction;
class TESGlobal;
class BGSEncounterZone;
class BGSKeyword;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;
struct ExtraDataList;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0,
    AQUIRE_TYPE_STEAL = 1,
    AQUIRE_TYPE_BUY = 2,
    AQUIRE_TYPE_PICKPOCKET = 3,
    AQUIRE_TYPE_PICKUP = 4,
    AQUIRE_TYPE_CONTAINER = 5,
    AQUIRE_TYPE_DEADBODY = 6,
    AQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = DAT_1438cd030[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the comparison, the dereference and the decrement)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator--()
    {
        --pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: the constructor, the destructor, operator[],
// AddUninitialized, Add, Clear with its parameter, RBegin and REnd, and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> RBegin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : &static_cast<T*>(this->QBuffer())[size - 1]);
    }
    BSTArrayIterator<T> REnd()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) - 1);
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

class TESObject;
class TESBoundObject;

// src: PDB 1.10.155 (class, base)
class TESObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool);
    virtual void UnClone3D(TESObjectREFR*);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR*);
};

// src: PDB 1.10.155 (class, base, the destructor; its members are one gap)
class TESBoundObject : public TESObject
{
public:
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData*) const;
    virtual const TBO_InstanceData* GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible(NiAVObject*) const;
    virtual void SetAttachedMarkersVisible(NiAVObject*, bool);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType*);
    virtual BGSVoiceType* GetObjectVoiceType() const;
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString&) const;
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&);
    virtual bool ReplaceModel(const char*);
    virtual bool GetActivateText(TESObjectREFR*, BSStringT<char, -1, DynamicMemoryManagementPol>&);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor*, bool, TESObjectREFR*, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR*);
    virtual void OnRemove3D(NiAVObject*);

    uint8_t unknown020[0x48];
};

class BGSInventoryItem;
class ContainerItemExtra;

class BGSInventoryList;

// src: PDB 1.10.155 (namespace, class, members, QInvHandle)
namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;   // 00
    };
}

// src: PC_PDB_2019 0x140aec830 (GetEntryCount); src: PDB 1.10.155 (class, members, QStackID with its parameter auiIndex,
// QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int GetEntryCount() const;
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;             // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;    // 08
};

// src: PDB 1.10.155 (class, members; the base is one gap)
class InventoryUserUIInterface
{
protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (class, base, member, QObject)
class BGSInventoryItem
{
public:
    class Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;   // 00
    uint8_t unknown008[0x8];
};

class TESObjectCELL;
struct LOADED_REF_DATA;
class TESObjectREFR;

// src: PDB 1.10.155 (the destructor, GetActorValue, GetPermanentActorValue and GetBaseActorValue)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// GetOwner, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    TESForm* GetOwner() const;

    uint8_t unknown060[0x58];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    uint8_t unknown100[0x10];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

// src: PDB 1.10.155 (class, the first base)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class, the first base)
class PlayerCharacter : public Actor
{
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem), 0x1401a38f0 (GetStealValue); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    unsigned int GetStealValue(const unsigned int&, unsigned int, TESObjectREFR*, int, bool) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* DAT_1458d4980;

// src: PC_PDB_2019 0x14016a290 (GetFormWeight); src: PDB 1.10.155 (class)
class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm*, const TBO_InstanceData*);
};

// src: PC_PDB_2019 0x14065d360 (ComputePickpocketSuccess); src: PDB 1.10.155 (class)
class AiFormulas
{
public:
    static int ComputePickpocketSuccess(float, float, unsigned int, float, Actor*, Actor*, TESForm*, bool);
};

// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}

// src: PDB 1.10.155 (class template, QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 0x14006b1f0 (QInstance); src: PDB 1.10.155 (class, base, QAGILITY, QPERCEPTION and the two members used)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QAGILITY() { return *QInstance().pAGILITY; }
    static const ActorValueInfo& QPERCEPTION() { return *QInstance().pPERCEPTION; }

    uint8_t unknown000[0x18];
    ActorValueInfo* pAGILITY;      // 18
    uint8_t unknown020[0x150];
    ActorValueInfo* pPERCEPTION;   // 170
};

class UIMessage;
class ButtonEvent;
template <class T>
class NiRect;
class UIShaderFXInfo;
struct InvInterfaceStateChangeEvent;
struct MenuOpenCloseEvent;

// src: PDB 1.10.155 (enumeration, enumerators)
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

// src: PDB 1.10.155 (struct template, the nested class Allocator): a private declaration, because the shared header
// BSTAlignedHeapArrayAllocator_16.h names the nested class differently
template <int AlignBytes>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

namespace Scaleform
{
// src: PDB 1.10.155 (class, the destructor, member)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // 08
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class CountImpl, int StatId>
class RefCountBaseStatImpl : public CountImpl
{
};

// src: PDB 1.10.155 (class template, base)
template <class Owner, int StatId>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatId>
{
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
// src: PDB 1.10.155 (class, base, the nested struct Params, the destructor, Call)
class FunctionHandler : public RefCountBase<FunctionHandler, 2>
{
public:
    struct Params;

    virtual ~FunctionHandler();
    virtual void Call(const Params&) = 0;
};

// src: PDB 1.10.155 (class Value: the enumerations ValueTypeControl and ValueType with the enumerators used, the nested class
// ObjectInterface with Invoke and ObjectRelease, the union ValueUnion, the members, the constructors, the destructor,
// GetType, IsDisplayObject, Invoke, IsManagedValue and ReleaseManagedValue); the library forces GetType, IsDisplayObject,
// Invoke and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_OrphanedBit = 0x20,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, Invoke and ObjectRelease)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}

        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                    bool abDisplayObject);
        void ObjectRelease(Value* apValue, void* apData);
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Integer = 0x04,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool abVal) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abVal; }
    Value(int aiVal) : pObjectInterface(0), Type(VT_Integer) { mValue.IValue = aiVal; }
    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
    }

protected:
    // src: PDB 1.10.155 (the member union of the script value)
    union ValueUnion
    {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 00
    ValueType Type;                      // 08
    ValueUnion mValue;                   // 10
    unsigned __int64 DataAux;            // 18

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, base, the destructor, MapCodeObjectFunctions, Call)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
};

// src: PDB 1.10.155 (class, the destructor, member)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

protected:
    bool InputEventHandlingEnabled;   // 08
};

// src: PDB 1.10.155 (class, bases, the destructor, the virtual functions of the primary table in order, member MenuObj; the
// members after it are one gap)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);

private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the destructor, AppendShaderFXInfos; its members are one gap)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;

protected:
    unsigned char unknown070[0x70];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};

// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, bases, the destructor, QContainerRef, QContainerMenuMode, the virtual
// functions of the primary table in order, members; untouched ranges are gaps named by their offset)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~ContainerMenuBase();

protected:
    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }
    ContainerMenuMode QContainerMenuMode() const { return eMode; }

    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR>, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;

    unsigned char unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;      // 1a0
    InventoryUserUIInterface ContainerInv;   // 220
    unsigned char unknown2a0[0x170];
    ContainerMenuMode eMode;                 // 410
    unsigned char unknown414[0x14];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

// src: PC_PDB_2019 0x1412652a0 (UpdateItemPickpocketInfo); src: PDB 1.10.155 (class, base, the destructor, ShouldPlantExplosiveWeapon)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual void UpdateItemPickpocketInfo(int aSelectedIndex, bool aInContainer, int aQuantity);

    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x1412652a0
void ContainerMenu::UpdateItemPickpocketInfo(int aSelectedIndex, bool aInContainer, int aQuantity)
{
    if (QContainerMenuMode() == PICKPOCKET)
    {
        const InventoryUserUIInterfaceEntry* pEntry =
            (aSelectedIndex != -1) ? GetInventoryItemByListIndex(aInContainer, aSelectedIndex) : 0;
        const BGSInventoryItem* pItem = pEntry ? DAT_1458d4980->RequestInventoryItem(pEntry->QInvHandle()) : 0;

        int iPickpocketResult = 0;
        if (pItem)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontainer(QContainerRef());
            if (spcontainer)
            {
                // the container reference is an actor when its form type is the PDB's ACHR_ID (0x41); the shared header's TESForm
                // declares no IsActor helper, so the form type is read here
                Actor* pActor = (spcontainer->cFormType == 0x41) ? static_cast<Actor*>(spcontainer.getPtr()) : 0;
                if (pActor)
                {
                    if (ShouldPlantExplosiveWeapon(*pItem))
                        aQuantity = 1;
                    else if (aQuantity == -1)
                        aQuantity = static_cast<int>(pEntry->GetEntryCount());

                    // Q14: the steal value of the selected stack, kept for the bytes (the PDB lists no such local)
                    const unsigned int uiStealValue = DAT_1458d4980->GetStealValue(pEntry->QInvHandle(), pEntry->QStackID(0),
                        spcontainer, aQuantity, aInContainer);
                    // Q14: the weight of the selected quantity, kept for the bytes (the PDB lists no such local)
                    const float fWeight =
                        TESWeightForm::GetFormWeight(pItem->QObject(), 0) * static_cast<unsigned int>(aQuantity);
                    iPickpocketResult = AiFormulas::ComputePickpocketSuccess(
                        DAT_145aa4388->GetActorValue(ActorValue::QAGILITY()),
                        pActor->GetActorValue(ActorValue::QPERCEPTION()),
                        BSMAX(uiStealValue, 1u),
                        fWeight,
                        DAT_145aa4388,
                        pActor,
                        pItem->QObject(),
                        !aInContainer);
                }
            }
        }

        Scaleform::GFx::Value argsA[3] = { pItem != 0, aInContainer, iPickpocketResult };
        MenuObj.Invoke("UpdatePickpocketInfo", 0, argsA, 3);
    }
}
}   // namespace f4m_1412652a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
