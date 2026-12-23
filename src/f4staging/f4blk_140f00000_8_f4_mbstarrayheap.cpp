// src/f4staging/f4blk_140f00000_8_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x140f08030
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f08030 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f08030 (function name, parameters and the locals)
// src: PDB 1.10.155 (classes, bases, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (class template, the base, the constructors with their parameters)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (static const member hNull of BSUntypedPointerHandle<21, 5>)
extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class, the members, GetDeleted; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    bool GetDeleted() const { return (iFormFlags >> 21) & 1; }

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;        // 10
    unsigned int iFormID;           // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;        // 1a
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (classes; the sizes, 0x20 and 0x68)
class TESObject : public TESForm
{
public:
    virtual ~TESObject();
};

class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class, the base; the size, 0x68)
class TESBoundAnimObject : public TESBoundObject
{
};

// src: PDB 1.10.155 (class, the first base; the size, 0x1b0)
class TESActorBase : public TESBoundAnimObject
{
public:
    uint8_t unknown068[0x148];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x308)
class TESNPC : public TESActorBase
{
public:
    uint8_t unknown1b0[0x158];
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

class ExtraDataList;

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
class TESObjectCELL;

// src: PDB 1.10.155 (class, the bases, the members, GetObjectReference and QExtra; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    ExtraDataList& QExtra() { return *spExtraList; }

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    LOADED_REF_DATA* pLoadedData;        // f0
    BGSInventoryList* pInventoryList;    // f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // 100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry)
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// src: PC_PDB_2019 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023740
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
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PDB 1.10.155 (the base, the constructor with its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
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

// src: PDB 1.10.155 (class template, the base, the constructor, the dereference and the increment)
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

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (class, the member at 0x40; the size, 0x218)
class ProcessLists
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESNPC* apNpc, bool __formal);

    uint8_t unknown000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;  // 40
    uint8_t unknown058[0x1c0];
};

BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetActorRefInHigh(TESNPC* apNpc, bool __formal)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > result = DAT_1438cce04; // Q14: holds the null handle at entry and the matching handle once found, kept for the bytes (the PDB lists no such local)
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(hactor);
        if (spactor.getPtr() && !spactor->GetDeleted() &&
            (apNpc == spactor->GetObjectReference() || spactor->QExtra().GetLevCreaOriginalBase() == apNpc))
        {
            result = hactor;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f08030
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f08750
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f08750 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Q14: User-defined copy constructor and assignment match the engine ABI (by-value handles pass through memory).
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = ahThat.iBits;
        return *this;
    }
};

class Actor;
class AIProcess;
class CombatController;
class ExtraDataList;
class HandleManager;
class PackageLocation;
class PackageTarget;
class ProcessLists;
class TESObjectREFR;
class TESPackage;


class TESForm
{
public:
    virtual ~TESForm();
    unsigned char unknown008[8];
    unsigned int iFormFlags;
    unsigned int unknown014[1];
    unsigned short unknown018;
    unsigned char cFormType;
    unsigned char unknown01b[5];
};

// BSPointerHandleManager entry layout matching engine handle lookup.
template<class HandleType> class BSPointerHandleManager;
template<> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Handle lookup interface; out-of-line bodies are kept at the noted addresses.
template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    // Lookup through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // Lookup through a mutable handle; clears stale handles.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template<class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSExtraData
{
public:
    unsigned char unknown000[0x24];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollower;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    unsigned char unknown000[0x18];
};

// scoped read lock over the extra list's lock: locks at once, unlocks when the pointer is set
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class ExtraDataList
{
public:
    void RemoveFollower(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle);
    // the extra data of one type, looked up under the list's read lock
    BSExtraData* GetByType(unsigned char type)
    {
        BSAutoReadLock locker(readWriteLock);
        return extraDataList.GetExtraData(type);
    }
    unsigned char unknown000[8];
    BaseExtraList extraDataList;
    BSReadWriteLock readWriteLock;
};

class CombatController
{
public:
    void RemoveTarget(Actor* target);
};

class AIProcess
{
public:
    void SetGreetingFlag(bool flag);
    void ClearMovementStopped();
    void ClearCurrentPackage(Actor& actor);
    void ClearRunOncePackage(Actor& actor);
    void ClearPathLookTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
    void ClearTarget();
    void ClearObjectFromAcquireList(TESObjectREFR* object);
    TESPackage* GetPackageThatIsRunning_FUN_140e2a710();
    TESPackage* GetRunOncePackage_FUN_140e72bb0();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetIdleTarget_FUN_140e2a230();
};

class PackageTarget
{
    friend class ProcessLists;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};

class TESPackage
{
public:
    bool GetIsCreated() const;
    void SetPackageTarget(PackageTarget* target);
    TESObjectREFR* GetLocationReference(Actor* actor);
    void SetPackageLocation(const PackageLocation* location);
    unsigned char unknown000[0x40];
    // Q14: Inline accessor returning pTarget; preserves the live-range pressure of the caller.
    PackageTarget* GetPackageTarget() const { return pTarget; }
    PackageTarget* pTarget;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown030[0xd0];
    ExtraDataList* spExtraList;
    unsigned char unknown108[8];
};

class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown008();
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
    virtual void unknownVirtual110();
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
    virtual void unknownVirtual308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknownVirtual330();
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
    virtual void unknown458();
    virtual void unknown460();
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
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void EndDialogue();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    TESPackage* GetPackageSetAsPcurrent();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPackageTarget();
    bool IsinDialogue();
    int GetProcessLevel_FUN_140db8920();
    TESPackage* GetCurrentPackage() const;
    void EndInterruptPackage(bool end);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR* target);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDialogueItemTarget() { return hDialogueItemTarget; }
    unsigned char unknown110[0x1f0];
    AIProcess* pCurrentProcess;
    unsigned char unknown308[0x20];
    CombatController* pCombatController;
    unsigned char unknown330[0x4c];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
};

// Q14: Empty base with a user-declared destructor keeps the range-for iterator materialized in memory.
class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}
};

template<class T> class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    BSTArrayIterator(T* current) : m_current(current) {}
    BSTArrayIterator& operator++() { ++m_current; return *this; }
    T& operator*() const { return *m_current; }
    bool operator!=(const BSTArrayIterator& other) const { return m_current != other.m_current; }
    bool operator==(const BSTArrayIterator& other) const { return m_current == other.m_current; }
    T* m_current;
};

template<class T, class TAllocator> class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ProcessLists
{
public:
    unsigned char unknown000[0xa0];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];
    unsigned char unknown0c0[0xa8];
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> TempShouldMoveArray;
    void ReferDestructorNullOut(TESObjectREFR* apActor);
};


extern unsigned int DAT_1438cce04;
extern Actor* DAT_145aa4388;

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandleManager;

// src: PC_PDB_2019 0x140f08750
void ProcessLists::ReferDestructorNullOut(TESObjectREFR* apActor)
{
    Actor* pApActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hApActorHandle;
    hApActorHandle.iBits = DAT_1438cce04;
    pApActor = (apActor->cFormType == 0x41) ? static_cast<Actor*>(apActor) : nullptr;
    if (pApActor)
    {
        hApActorHandle = pApActor->GetActorHandle();
        if (BSPointerHandleSmartPointer<ReferenceHandleManager>(DAT_145aa4388->GetDialogueItemTarget()) == apActor)
            DAT_145aa4388->hDialogueItemTarget.iBits = DAT_1438cce04;
    }
    hReference.iBits = hApActorHandle.iBits;
    if (hApActorHandle.iBits == DAT_1438cce04)
        hReference = apActor->GetHandle();

    bool bFirstProcessArray = true;
    for (auto* processArray : AllProcessArrays)
    {
        if (processArray)
        {
            for (auto hActor : *processArray)
            {
                AIProcess* pProcess;
                TESPackage* pRunningPackage;
                TESPackage* pSetPackage;
                BSExtraData* pExtra;
                bool bLoading;
                BSPointerHandleSmartPointer<ActorHandleManager> spactor(hActor);
                if (spactor)
                {
                bLoading = (spactor->iFormFlags >> 21) & 1;
                if (!bLoading)
                {
                pProcess = spactor->pCurrentProcess;
                if (BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetDialogueItemTarget()) == apActor)
                {
                    spactor->hDialogueItemTarget.iBits = DAT_1438cce04;
                    if (pProcess)
                    {
                        pProcess->SetGreetingFlag(false);
                        pProcess->ClearMovementStopped();
                    }
                }
                if (pProcess)
                {
                    pRunningPackage = spactor->pCurrentProcess->GetPackageThatIsRunning_FUN_140e2a710();
                    pSetPackage = spactor->GetPackageSetAsPcurrent();
                    if (pRunningPackage && pRunningPackage->GetIsCreated())
                    {
                        if (pRunningPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pRunningPackage->GetPackageTarget()->GetTargReference()) == apActor))
                            pRunningPackage->SetPackageTarget(nullptr);
                        if (pRunningPackage->GetLocationReference(spactor) == apActor)
                            pRunningPackage->SetPackageLocation(nullptr);
                    }
                    if (pSetPackage && pSetPackage->GetIsCreated())
                    {
                        if (pSetPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pSetPackage->GetPackageTarget()->GetTargReference()) == apActor))
                            pSetPackage->SetPackageTarget(nullptr);
                        if (pSetPackage->GetLocationReference(spactor) == apActor)
                            pSetPackage->SetPackageLocation(nullptr);
                    }
                    if (bFirstProcessArray)
                    {
                        if ((BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetCurrentPackageTarget()) == apActor) ||
                            (pProcess->GetRunOncePackage_FUN_140e72bb0() && pProcess->GetRunOncePackage_FUN_140e72bb0()->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetRunOncePackage_FUN_140e72bb0()->GetPackageTarget()->GetTargReference()) == apActor)))
                        {
                            if (spactor->IsinDialogue())
                                spactor->EndDialogue();
                            else if (spactor->GetCurrentPackage() && spactor->GetCurrentPackage()->GetIsCreated())
                                spactor->EndInterruptPackage(false);
                            else
                            {
                                pProcess->ClearCurrentPackage(*spactor);
                                pProcess->ClearRunOncePackage(*spactor);
                            }
                        }
                    }
                    pProcess->ClearPathLookTarget(hReference);
                    pExtra = spactor->spExtraList->GetByType(0x19);

                    if (pExtra && (pExtra->hFollower.iBits == hReference.iBits))
                        pExtra->hFollower.iBits = DAT_1438cce04;
                    if (spactor->pCombatController)
                        spactor->pCombatController->RemoveTarget(static_cast<Actor*>(apActor));
                    if (pApActor)
                        spactor->spExtraList->RemoveFollower(hApActorHandle);
                    if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetIdleTarget_FUN_140e2a230()) == apActor)
                        pProcess->ClearTarget();
                    if (BSPointerHandleSmartPointer<ReferenceHandleManager>(spactor->GetCurrentTarget()) == apActor)
                        spactor->SetCurrentTarget(nullptr);
                }
                }
                }
            }
        }
        bFirstProcessArray = false;
    }
    for (auto hitem : TempShouldMoveArray)
    {
        Actor* pActor;
        AIProcess* pProcess;
        TESPackage* pRunningPackage;
        TESPackage* pSetPackage;
        BSExtraData* pExtra;
        bool bLoading;
        BSPointerHandleSmartPointer<ReferenceHandleManager> spitem(hitem);
        if (spitem)
        {
        pActor = (spitem->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spitem)) : nullptr;
        if (pActor)
        {
        bLoading = (pActor->iFormFlags >> 21) & 1;
        if (!bLoading)
        {
        pProcess = pActor->pCurrentProcess;
        if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetDialogueItemTarget()) == apActor)
        {
            pActor->hDialogueItemTarget.iBits = DAT_1438cce04;
            if (pProcess)
            {
                pProcess->SetGreetingFlag(false);
                pProcess->ClearMovementStopped();
            }
        }
        if (pProcess)
        {
            pRunningPackage = pActor->pCurrentProcess->GetPackageThatIsRunning_FUN_140e2a710();
            pSetPackage = pActor->GetPackageSetAsPcurrent();
            if (pRunningPackage && pRunningPackage->GetIsCreated())
            {
                if (pRunningPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pRunningPackage->GetPackageTarget()->GetTargReference()) == apActor))
                    pRunningPackage->SetPackageTarget(nullptr);
                if (pRunningPackage->GetLocationReference(pActor) == apActor)
                    pRunningPackage->SetPackageLocation(nullptr);
            }
            if (pSetPackage && pSetPackage->GetIsCreated())
            {
                if (pSetPackage->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pSetPackage->GetPackageTarget()->GetTargReference()) == apActor))
                    pSetPackage->SetPackageTarget(nullptr);
                if (pSetPackage->GetLocationReference(pActor) == apActor)
                    pSetPackage->SetPackageLocation(nullptr);
            }
            if (pActor->GetProcessLevel_FUN_140db8920() < 2)
            {
                if ((BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetCurrentPackageTarget()) == apActor) ||
                    (pProcess->GetRunOncePackage_FUN_140e72bb0() && pProcess->GetRunOncePackage_FUN_140e72bb0()->GetPackageTarget() && (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetRunOncePackage_FUN_140e72bb0()->GetPackageTarget()->GetTargReference()) == apActor)))
                {
                    if (pActor->IsinDialogue())
                        pActor->EndDialogue();
                    else if (pActor->GetCurrentPackage()->GetIsCreated())
                        pActor->EndInterruptPackage(false);
                    else
                    {
                        pProcess->ClearCurrentPackage(*pActor);
                        pProcess->ClearRunOncePackage(*pActor);
                    }
                }
            }
            pProcess->ClearObjectFromAcquireList(apActor);
            pExtra = pActor->spExtraList->GetByType(0x19);

            if (pExtra)
            {
                BSPointerHandleSmartPointer<ReferenceHandleManager> spextraTarget(pExtra->hFollower);
                if (spextraTarget == apActor)
                    pExtra->hFollower.iBits = DAT_1438cce04;
            }
            if (pActor->pCombatController)
                pActor->pCombatController->RemoveTarget(static_cast<Actor*>(apActor));
            if (pApActor)
                pActor->spExtraList->RemoveFollower(hApActorHandle);
            if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pProcess->GetIdleTarget_FUN_140e2a230()) == apActor)
                pProcess->ClearTarget();
            if (BSPointerHandleSmartPointer<ReferenceHandleManager>(pActor->GetCurrentTarget()) == apActor)
                pActor->SetCurrentTarget(nullptr);
        }
        }
        }
        }
    }
}
}   // namespace f4m_140f08750
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
