// src/f4staging/f4blk_140f00000_8_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>
#include <new>

// @f4 0x140f08340
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140f08340 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140f08340 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual slots
// of the stand-in types; template parameter names are ours; untouched ranges are gaps named by their offset)

class Actor;
class Crime;
class TESObjectREFR;
class ProcessLists;
class ExtraDataList;
class HandleManager;
class NiAVObject;
class PlayerCharacter;
class TESActorBase;
class TESBoundObject;
class TESObjectCELL;
class TESFaction;
class TESObjectCELL;
class TESPackage;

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

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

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


struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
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

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, the base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (struct, the member; the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;  // 20
    uint8_t unknown028[0x8];
};

class BGSInventoryList;
class LOADED_REF_DATA;

// src: PDB 1.10.155 (the class template BSPointerHandle: base, the constructors and the assignments, with their
// parameters)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(unsigned int aiBits) { this->iBits = aiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }

    bool IsBitwiseNull() const { return this->iBits == 0; }
    unsigned int QIndex() const { return this->iBits & 0x1fffff; }
    unsigned int QAge() const { return this->iBits & 0x3e00000; }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer for a non-const handle and its parameters); the body as the game's
// own copy of the Actor instance (0x140023740) has it: the handle's entry gives the object, kept only while the entry
// is in use, of the handle's age, and still names that entry, else the handle is cleared. The const-handle overload is
// declared only.
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut.getPtr()->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut.getPtr()->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a non-const handle and its parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};



// src: PDB 1.10.155 (class TESForm: the virtual destructor and slots, the members used and their offsets,
// GetDeleted and SetInGameFormFlags with their parameters; the size, 0x20)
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
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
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
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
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

    bool GetDeleted() const { return (iFormFlags >> 21) & 1; }
    void SetInGameFormFlags(unsigned short ausFlags, bool abBool);

private:
    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;

public:
    unsigned char cFormType;

private:
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (class; the size, 0x20)
class TESObject : public TESForm
{
public:
    virtual ~TESObject();
};

// src: PDB 1.10.155 (class, the first base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};

class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

// src: PDB 1.10.155 (class template, member, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator : public BSTArrayIteratorBase
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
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

// src: PDB 1.10.155 (class template, the base)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (namespace, enumeration, the enumerator used)
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_TYPE_STEAL = 0
    };
}

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum DIALOGUE_SUBTYPE
{
    DST_COMBAT_STEAL_NC = 0x37
};

// src: PDB 1.10.155 (enumeration)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NORMAL = 3
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end
// and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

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

// src: PDB 1.10.155 (the struct; the size, 0x10)
struct FACTION_RANK
{
    class TESFaction* pFaction;  // 00
    char cRank;                  // 08
};

// src: PDB 1.10.155 (class with its base and the members at their offsets; the size, 0x68) and the faction-rank
// method with its parameters (apFactionC, abPC)
class TESActorBaseData
{
public:
    char GetFactionRank(const TESFaction* apFactionC, bool abPC) const;

    uint8_t unknown000[0x50];                                            // 00
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;             // 50
};

// src: PDB 1.10.155 (bases; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
public:
    uint8_t unknown0d0[0xe0];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x308)
class TESNPC : public TESActorBase
{
public:
    uint8_t unknown1b0[0x308 - 0x1b0];
};

// src: PDB 1.10.155 (base; the size, 0x100)
class TESFaction : public TESForm
{
public:
    uint8_t unknown020[0xe0];
};

// src: PDB 1.10.155 (members, the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

// src: PDB 1.10.155 (class with its bases and the distance method with its parameters; its virtual slots 74 to 191
// by their offset, the Get3D overload pair in descending slot order, and IsDead at its slot; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    ExtraDataList& QExtra() { return *spExtraList; }

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();

    TESObjectCELL* pParentCell;                                          // b8
    OBJ_REFR data;                                                       // c0
    LOADED_REF_DATA* pLoadedData;                                        // f0
    BGSInventoryList* pInventoryList;                                    // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class with its first base, the IsDead override and the next virtual slots; the life-state bit-field word at 0x130 follows the shared actor-state layout; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool GetIgnoreCrime(PackageNS::CRIME_TYPE aCrimeType, Actor* apCriminal, TESObjectREFR* apTarget, unsigned int aiValue);
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aCrimeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE aeSubtype);

    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual float GetHeading() const;

    uint8_t unknown110[0x20];
    unsigned int nMoveMode : 14;       // 130
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    uint8_t unknown134[0x490 - 0x134];
};

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x980];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// a .data global with no name in the shared map: the invalid handle (hNull, src: PDB 1.10.155)
extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// a .data global with no name in the shared map: the process lists singleton's instance pointer (pinstanceS, src: PDB 1.10.155)
extern ProcessLists* DAT_1458cee98;

// a .rdata float with no name in the shared map: the object-weight detection multiplier setting's value (fObjectWeightPickupDetectionMult, src: PDB 1.10.155)
extern const float DAT_14371b840;


// src: PDB 1.10.155 (class with its members at their offsets and the accessors; the size, 0x88)
class Crime
{
public:
    unsigned int CalculateValueofStolenItem() const;
    PackageNS::CRIME_TYPE GetCrimeType() const { return ecrime; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCrimeTarget() const { return hCrimetarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCriminal() const { return hCriminal; }
    float QWeight() const { return fWeight; }

    uint8_t unknown000[0x4];
    PackageNS::CRIME_TYPE ecrime;                                        // 04
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCrimetarget;  // 08
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCriminal;    // 0c
    uint8_t unknown010[0x70 - 0x10];
    float fWeight;                                                       // 70
    uint8_t unknown074[0x88 - 0x74];
};

// src: PDB 1.10.155 (class with its member at its offset; the size, 0x218)
class ProcessLists
{
public:
    uint8_t unknown000[0x40];                                            // 00
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 40
    uint8_t unknown058[0x218 - 0x58];

    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& aiLOSCount);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetOwnerIfStealingIsCrime(TESFaction* apFaction, TESNPC* apNpc, Crime* apCrime, bool abPlayerCriminal);
};

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetOwnerIfStealingIsCrime(TESFaction* apFaction, TESNPC* apNpc, Crime* apCrime, bool abPlayerCriminal)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hresult = DAT_1438cce04;  // Q14: the invalid handle held as the result, kept for the bytes (the PDB lists no such local)
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor.getPtr() && !spactor->GetDeleted())
        {
            if ((apNpc && (apNpc == spactor->GetObjectReference() || spactor->QExtra().GetLevCreaOriginalBase() == apNpc)) ||
                (apFaction && spactor->GetActorBase()->GetFactionRank(apFaction, spactor.getPtr() == DAT_145aa4388.getPtr()) > -1))
            {
            if (!spactor->IsDead(false) && spactor->nLifeState != 3)
            {
                float fWeight = apCrime->QWeight();
                if (fWeight > 0.0f)
                    fWeight *= DAT_14371b840;
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcriminal(apCrime->GetCriminal());
                unsigned int uiLOSCount = 0;
                if (!abPlayerCriminal)
                {
                    int iDetection = DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(DAT_145aa4388.getPtr(), uiLOSCount);
                    if (static_cast<float>(iDetection) + fWeight > 0.0f)
                    {
                        hresult = hactor;
                        break;
                    }
                }
                else
                {
                    int iDetectionLevel = spactor->RequestDetectionLevel(DAT_145aa4388.getPtr(), DETECTION_PRIORITY_NORMAL);
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcrim(apCrime->GetCriminal());
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(apCrime->GetCrimeTarget());
                    PackageNS::CRIME_TYPE eCrimeType = apCrime->GetCrimeType();
                    unsigned int uiValue = apCrime->CalculateValueofStolenItem();
                    if (spactor->GetIgnoreCrime(eCrimeType, spcrim.getPtr(), sptarget.getPtr(), uiValue))
                    {
                        if (iDetectionLevel > 0)
                            spactor->SayCrimeDialogue(apCrime->GetCrimeType(), spcrim.getPtr(), sptarget.getPtr(), DST_COMBAT_STEAL_NC);
                    }
                    else if (static_cast<float>(iDetectionLevel) + fWeight > 0.0f)
                    {
                        hresult = hactor;
                        break;
                    }
                }
            }
            }
        }
    }
    return hresult;
}
}   // namespace f4m_140f08340
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
