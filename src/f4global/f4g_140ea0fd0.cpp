#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <algorithm>
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "ActorValueOwner.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <math.h>

// src: PC_PDB_2019 0x140ea0fd0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and enumerator names, bases, layouts and virtual slots of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSCreatedObjectManager;
class BGSDialogueBranch;
class BGSInventoryList;
class BGSLocation;
class BGSScene;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
class DialogueResponse;
class TBO_InstanceData;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
template <class T> class BSTEventSource;

// src: PDB 1.10.155 (enumeration, the enumerator the code tests)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration ITEM_REMOVE_REASON, the enumerator the code sends)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (class, base, the virtual destructor, IsActor, IsCreated, the members; the size, 0x20): a private stand-in because the shared header's TESForm declares no IsActor or IsCreated; Actor is only declared here, so the pointer is converted as it is
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

    Actor* IsActor() { return (cFormType == ACHR_ID) ? reinterpret_cast<Actor*>(this) : 0; }
    bool IsCreated() const;

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the conversion and getPtr)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignment from a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { RefCountPolicy<T>::Acquire(arPtr.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();

};

// src: PDB 1.10.155 (class, members, the constructor with its parameters, the destructor, QObject)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* QObject() const { return pObject; }

    TESForm* pObject;                                                                 // 00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 08
};

// src: PDB 1.10.155 (class template, from its instance over TESObjectWEAP: base, QObject)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance)
    {
    }

    T* QObject() const { return static_cast<T*>(pObject); }
};

// src: PDB 1.10.155 (class, member and QIndex; the size, 0x4)
class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int aiIndex);

    unsigned int QIndex() const { return uiIndex; }

    unsigned int uiIndex;  // 00
};

// src: PDB 1.10.155 (members, Initialize, QAllocSize, QBuffer and Deallocate)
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

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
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

// src: PDB 1.10.155 (class over the shared array base: the destructor, operator[], AddUninitialized, Add and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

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
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0x128)
class TESObjectWEAP : public TESBoundObject
{
public:
    uint8_t unknown068[0xc0];
};

// src: PDB 1.10.155 (class template BSTEventSource: the size, 0x58, Notify with its parameter)
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent);

    uint8_t unknown000[0x58];
};

// src: PDB 1.10.155 (namespace, class BGSEquipIndex is above; enumeration BGSEntryPoint::ENTRY_POINT, the enumerator the code sends)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        SET_RUN_WHILE_OVER_ENCUMBERED = 0x53
    };

    static bool HandleEntryPoint(ENTRY_POINT aePoint, Actor* apActor, ...);
};

// src: PDB 1.10.155 (bases in the PDB's order, the virtual functions up to RemoveItem in slot order (the GetEditorLocation overloads in descending slot order), members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData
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

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t unknown0b8[0x40];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x1e0)
class AlchemyItem : public TESBoundObject
{
public:
    uint8_t unknown068[0x178];
};

// src: PDB 1.10.155 (class, base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class, base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    static void PoisonWeapon(char acButtonPressed);

    uint8_t unknown490[0xc00 - 0x490];
    AlchemyItem* pPendingPoison;  // c00
    uint8_t unknownc08[0xe10 - 0xc08];
};

// src: PDB 1.10.155 (class, member, PoisonObject with its parameters)
class BGSInventoryList
{
public:
    void PoisonObject(TESBoundObject* apObject, AlchemyItem* apPoison, unsigned int aiCount);
};

// src: PDB 1.10.155 (class, DecrementRef with its parameter)
class BGSCreatedObjectManager
{
public:
    void DecrementRef(AlchemyItem* apPoison);
};

namespace SendUIMessage
{
    // src: PDB 1.10.155 (function SendInventoryUpdateMessage with its parameters)
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&, const TESBoundObject*);
}

namespace UIUtils
{
    // src: PDB 1.10.155 (function PlayMenuSound with its parameter)
    void PlayMenuSound(const char* apSoundName);
}

// src: PDB 1.10.155 (namespace, struct Event, the event source accessor in its anonymous namespace)
namespace PoisonedWeapon
{
    struct Event
    {
    };

    namespace
    {
        BSTEventSource<Event>& QEventSource();
    }
}

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// The created-object manager singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders (src: PDB 1.10.155)
extern BGSCreatedObjectManager* DAT_1458d0788;

extern BGSEquipIndex DAT_1458e2998;

// src: PC_PDB_2019 0x140ea0fd0
void PlayerCharacter::PoisonWeapon(char acButtonPressed)
{
    if (DAT_145aa4388->pPendingPoison && acButtonPressed == 0)
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        TESObjectWEAP* pWeapon = weaponInstance.QObject(); // Q14: the weapon read into a local once (the game keeps it in a register across the calls)
        if (pWeapon)
        {
            float fcount = 1.0f;
            BGSObjectInstance poisonInstance(DAT_145aa4388->pPendingPoison, 0);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::SET_RUN_WHILE_OVER_ENCUMBERED, DAT_145aa4388, &weaponInstance, &poisonInstance, &fcount);
            if (DAT_145aa4388->pInventoryList)
            {
                const float fPoisonCount = floorf(fcount); // Q14: clamped with a ternary at the call (an if-assign keeps 1.0f out of a register)
                DAT_145aa4388->pInventoryList->PoisonObject(pWeapon, DAT_145aa4388->pPendingPoison, static_cast<unsigned int>(fPoisonCount < 1.0f ? 1.0f : fPoisonCount));
            }
            TESObjectREFR::RemoveItemData data(DAT_145aa4388->pPendingPoison, 1, IRR_NONE, 0xffffffff, 0, 0, 0);
            DAT_145aa4388->RemoveItem(data);
            SendUIMessage::SendInventoryUpdateMessage(DAT_145aa4388->GetHandle(), 0);
            PoisonedWeapon::Event poisonedEvent;
            PoisonedWeapon::QEventSource().Notify(poisonedEvent);
            UIUtils::PlayMenuSound("ITMPoisonUse");
            if (DAT_145aa4388->pPendingPoison->IsCreated())
                DAT_1458d0788->DecrementRef(DAT_145aa4388->pPendingPoison);
        }
    }
    DAT_145aa4388->pPendingPoison = 0;
}
