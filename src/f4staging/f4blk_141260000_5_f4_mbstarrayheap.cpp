// src/f4staging/f4blk_141260000_5_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"
#include "NiRefObject.h"
#include "TESFileContainer.h"
#include <intrin.h>

// @f4 0x141265c80
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141265c80 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141265c80 (function name, the parameters aItemIndex and aInContainer and the local spref)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TBO_InstanceData;
class TESRace;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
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

// src: PDB 1.10.155 (struct, member, DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Release with its parameter apPtr)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the typedefs PolicyType and ObjectType, member, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef RefCountPolicy<T> PolicyType;
    typedef T ObjectType;

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class, base, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (class, base, the destructor, GetFormType, IsActor, the members): a private stand-in, because the
// shared header's TESForm declares no GetFormType or IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only
// declared here, so the pointer is converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

class TESObjectREFR;

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), the player's reference: a static member the shared map does not name, so
// it is read through its address.
extern TESObjectREFR* DAT_1459d6fd0;

// src: PDB 1.10.155 (class, the first two bases, QIsPlayer, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool QIsPlayer() const { return this == DAT_1459d6fd0; }

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (class, base, the destructor)
class TESObject : public TESForm
{
public:
    virtual ~TESObject();
};

// src: PDB 1.10.155 (class, base, the destructor; its members are one gap)
class TESBoundObject : public TESObject
{
public:
    virtual ~TESBoundObject();

protected:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class, base, the destructor)
class TESBoundAnimObject : public TESBoundObject
{
public:
    virtual ~TESBoundAnimObject();
};

// src: PDB 1.10.155 (class, the first base; the other bases are one gap)
class TESActorBase : public TESBoundAnimObject
{
protected:
    unsigned char unknown068[0x148];
};

// src: PDB 1.10.155 (class, base, member, GetFormRace)
class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* GetFormRace() const { return pFormRace; }

private:
    TESRace* pFormRace;   // 08
};

// src: PDB 1.10.155 (class, the first two bases, the destructor, GetRace)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    virtual ~TESNPC();

    TESRace* GetRace() const { return GetFormRace(); }
};

// src: PC_PDB_2019 0x140332db0 (UseArmor); src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectARMO : public TESBoundObject
{
public:
    virtual ~TESObjectARMO();

    bool UseArmor(TESRace*);
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectWEAP : public TESBoundObject
{
public:
    virtual ~TESObjectWEAP();
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor); src: PDB 1.10.155 (class, members)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, the constructor with its parameters apObject and apInstanceData)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 0x140da4320, 0x140d8eb70 (GetNPC, CanUseWeapon); src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();

    TESNPC* GetNPC() const;
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, bool) const;
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// src: PDB 1.10.155 (class, members, QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;             // 00
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;                                  // 08
};

// src: PDB 1.10.155 (class template, member, QBuffer): a private stand-in, because the shared header's allocator declares no
// QBuffer. The extension's size is written from the template's argument; for the one instance here (8) it is the PDB's 16.
template <int Bytes>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[Bytes + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and the const operator[])
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
public:
    Elem& operator[](unsigned int auiIndex) { return static_cast<Elem*>(this->QBuffer())[auiIndex]; }
    const Elem& operator[](unsigned int auiIndex) const { return static_cast<const Elem*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int Count>
class BSTSmallArray : public BSTArray<Elem, BSTSmallArrayHeapAllocator<sizeof(Elem) * Count> >
{
};

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;   // 00
    };
}

// src: PDB 1.10.155 (class, members, QStackID with its parameter auiIndex, QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;             // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;    // 08
};

// InventoryUserUIInterface::INVALID_ENTRY (src: PDB 1.10.155), the entry handed out for an index outside the list: a static
// member the shared map does not name, so it is read through its address.
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// src: PDB 1.10.155 (class, GetEntry with its parameter aEntryIndex, members; the base is one gap)
class InventoryUserUIInterface
{
public:
    InventoryUserUIInterfaceEntry& GetEntry(int aEntryIndex)
    {
        return (!bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.size) ? StackedEntriesA[aEntryIndex] : DAT_145a66bb0;
    }

protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;   // 60
    bool bEntriesInvalid;                                                             // 78
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (class, member, QObject)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;   // 00
};

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};

// src: PC_PDB_2019 0x140e1cd00 (CanEquip); src: PDB 1.10.155 (class, the enumeration CanEquipResult and its enumerators)
class ActorEquipManager
{
public:
    enum CanEquipResult
    {
        SUCCESS = 0,
        INVALID_ITEM = 1,
        NO_MOD_EQUIP = 2,
        PA_WHILE_NOT_IN_PA = 3,
        NON_PA_WHILE_IN_PA = 4,
        EQUIP_STATE_LOCKED = 5,
        ITEM_BROKEN = 6,
        NO_EQUIP_KEYWORD = 7
    };

    CanEquipResult CanEquip(Actor&, const InventoryInterface::Handle&, unsigned int);
};

// src: PDB 1.10.155 (class, the destructor, GetCanEquipItem, QContainerRef, members; its first members are one gap)
class ContainerMenuBase
{
public:
    virtual ~ContainerMenuBase();

protected:
    virtual bool GetCanEquipItem(int aItemIndex, bool aInContainer);

    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }

    unsigned char unknown008[0x198];
    InventoryUserUIInterface PlayerInv;      // 1a0
    InventoryUserUIInterface ContainerInv;   // 220
    unsigned char unknown2a0[0x188];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

// src: PC_PDB_2019 0x141265c80 (GetCanEquipItem); src: PDB 1.10.155 (class, base, the destructor)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual bool GetCanEquipItem(int aItemIndex, bool aInContainer);
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// The two singletons' instance pointers, each read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr, one per
// instance (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)
extern ActorEquipManager* DAT_1459d75c8;       // ActorEquipManager's pinstanceS (src: PDB 1.10.155)

// src: PC_PDB_2019 0x141265c80
bool ContainerMenu::GetCanEquipItem(int aItemIndex, bool aInContainer)
{
    bool bEquippable = false;
    if (aItemIndex > -1)
    {
        // the player equips, or in the container's list the container itself when it is an actor
        Actor* pEquipper = DAT_145aa4388;
        if (aInContainer)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(QContainerRef());
            pEquipper = spref ? spref->IsActor() : 0;
        }

        if (pEquipper)
        {
            InventoryUserUIInterfaceEntry& rEntry = aInContainer ? ContainerInv.GetEntry(aItemIndex) : PlayerInv.GetEntry(aItemIndex);
            const BGSInventoryItem* pInvItem = DAT_1458d4980->RequestInventoryItem(rEntry.QInvHandle());
            TESBoundObject* pBaseObject = pInvItem ? pInvItem->QObject() : 0;
            if (pBaseObject)
            {
                switch (pBaseObject->GetFormType())
                {
                case 0x2b:   // the PDB's WEAP_ID
                    bEquippable = pEquipper->CanUseWeapon(BGSObjectInstanceT<TESObjectWEAP>(static_cast<TESObjectWEAP*>(pBaseObject), 0), true);
                    break;

                case 0x1d:   // the PDB's ARMO_ID
                    {
                        TESNPC* pNPC = pEquipper->GetNPC();
                        bEquippable = pNPC && pNPC->GetRace() && static_cast<TESObjectARMO*>(pBaseObject)->UseArmor(pNPC->GetRace());
                    }
                    break;
                }

                if (bEquippable)
                {
                    const ActorEquipManager::CanEquipResult eResult = DAT_1459d75c8->CanEquip(*pEquipper, rEntry.QInvHandle(), rEntry.QStackID(0));

                    // an item whose equip state is locked still counts as equippable for anyone but the player
                    bEquippable = eResult == ActorEquipManager::SUCCESS ||
                                  (!pEquipper->QIsPlayer() && eResult == ActorEquipManager::EQUIP_STATE_LOCKED);
                }
            }
        }
    }
    return bEquippable;
}
}   // namespace f4m_141265c80
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
