// src/f4staging/f4blk_140e50000_a_f5_mbstarrayheap-bstarray-bsuntypedpointerhandle-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <math.h>
#include <new>

// @f4 0x140e5a200
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140e5a200 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e5a200 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TManager, TUntyped, Manager,
// TElement, TAllocator) are ours; bytes no member names are gaps named by their offset)

class HandleManager;
class Actor;
class BGSScene;
class PackageLocation;
class PackageTarget;
class TESPackage;
class DialoguePackage;
class Pathing;
class BSPathingAvoidNodeArray;
class BSNavmeshInfo;
class BSPathingCell;
class TESObjectCELL;
class TESBoundObject;
class BSPathingRequest;
class BSPathingLocation;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ObjectstoAcquire;
class BGSListForm;
class CachedValues;

// src: PDB 1.10.155 (enumeration ACHR_ID)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration PTYPE)
enum PTYPE : int
{
    PTYPE_NONE = -1,
    PTYPE_EXPLORE = 0,
    PTYPE_FOLLOW = 1,
    PTYPE_ESCORT = 2,
    PTYPE_EAT = 3,
    PTYPE_SLEEP = 4,
    PTYPE_WANDER = 5,
    PTYPE_TRAVEL = 6,
    PTYPE_ACCOMPANY = 7,
    PTYPE_USEITEMAT = 8,
    PTYPE_AMBUSH = 9,
    PTYPE_FLEE_NON_COMBAT = 10,
    PTYPE_CAST_MAGIC = 11,
    PTYPE_SANDBOX = 12,
    PTYPE_PATROL = 13,
    PTYPE_GUARD = 14,
    PTYPE_DIALOGUE = 15,
    PTYPE_USEWEAPON = 0x10,
    PTYPE_FIND = 0x11,
    PTYPE_CUSTOM = 0x12,
    PTYPE_TEMPLATE = 0x13,
    PTYPE_ACTIVATE = 0x14,
    PTYPE_ALARM = 0x15,
    PTYPE_FLEE = 0x16,
    PTYPE_TRESPASS = 0x17,
    PTYPE_SPECTATOR = 0x18,
    PTYPE_GREET = 0x19,
    PTYPE_GET_UP = 0x1a,
    PTYPE_DO_NOTHING = 0x1b,
    PTYPE_IN_GAME_DIALOGUE = 0x1c,
    PTYPE_SURFACE = 0x1d,
    PTYPE_SEARCH_FOR_ATTACKER = 0x1e,
    PTYPE_AVOID_REFERENCE = 0x1f,
    PTYPE_BUMP_REACTION = 0x20,
    PTYPE_GRENDADE_MINE_REACTION = 0x21,
    PTYPE_STEAL_WARNING = 0x22,
    PTYPE_PICKPOCKET_WARNING = 0x23,
    PTYPE_MOVEMENT_BLOCKED = 0x24,
    PTYPE_VAMPIRE_FEED = 0x25,
    PTYPE_CANNIBAL = 0x26,
    PTYPE_LAND = 0x27,
    PTYPE_UNUSED01 = 0x28,
    PTYPE_MOUNT_ACTOR = 0x29,
    PTYPE_DISMOUNT_ACTOR = 0x2a,
    PTYPE_CLEAR_MOUNT_POSITION = 0x2b,
    PTYPE_CLEAR_POWER_ARMOR_EXIT = 0x2c,
    PTYPE_COUNT = 0x2d
};

// src: PDB 1.10.155 (enumeration SIT_SLEEP_STATE, the enumerator the code compares against)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in
// because the shared header declares no QHandleEntryIndex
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

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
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

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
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

// src: PDB 1.10.155 (class template, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: operator[])
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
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

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructors from a handle and their parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the virtual destructor, members; the size, 0x20); its other slots by their offset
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

    Actor* IsActor();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (class, the member at its offset and the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x8];
    unsigned char ucFlags; // 0x10
    uint8_t unknown011[0x7];
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetSitSleepState in slot 36, GetSitSleepState, the bit-field
// members; the size, 0x10); the other slots by their offset
class ActorState
{
public:
    virtual ~ActorState();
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
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;   // 0xc
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned int, BGSScene>: SetBit and its
// parameters, the member; the size, 0x4)
template <class TFlagValue, class TOwner>
class NiTFlags
{
public:
    void SetBit(bool abTF, unsigned int aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    unsigned int Flags;
};

// src: PDB 1.10.155 (bases, GetCurrentScene in slot 92, IsDead in slot 192, GetDistanceSqFromReference and
// InitDefaultWorn with their parameters, the members at their offsets; the size, 0x110); its other slots by
// their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    void InitDefaultWorn(bool abInitialWorn, bool abIdentical);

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
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual BGSScene* GetCurrentScene() const;
        virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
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
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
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
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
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
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
        virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (bases, InitiateDialogue in slot 245, EndDialogue in slot 246 and InitiateGetUpPackage in
// slot 249, the non-virtual methods with their parameters; the size, 0x490); its other slots in the primary
// vtable by their offset, the other bytes gaps named by their offset
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESPackage* GetPackageSetAsPcurrent();
    const NiPoint3& GetLocationOnActor() const;
    // Actor::IsPathing (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140daf800() const;
    // Actor::DidPathingFail (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140daf860() const;
    // Actor::GetCurrentPathfindingGoal (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_140db03e0(NiPoint3& arRetLocation);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSPathingLocation& arLocation, float afSpeed, BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
    bool RequestRotate(NiPoint3 aLocation, float afSpeed);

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
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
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
    virtual void unknown7A0();
    virtual bool InitiateDialogue(Actor* apTalker, PackageLocation* apLocation, PackageLocation* apSecondLocation);
    virtual void EndDialogue();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    uint8_t unknown138[0x490 - 0x138];
};

// src: PDB 1.10.155 (IsActor, at its game copies 0x1400439a0 and 0x140024320)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (class, GetTargValue; the size, 0x18)
class PackageTarget
{
public:
    int GetTargValue() const;

    unsigned char eTargType;
    uint8_t unknown001[0x7];
    uint8_t unknown008[0x8];
    int iValue; // 0x10
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackageData;

// src: PDB 1.10.155 (enumeration PACKAGE_PROCEDURE_TYPE)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_NONE = -1,
    PACKAGE_PROCEDURE_EXPLORE_TRAVEL = 0,
    PACKAGE_PROCEDURE_EXPLORE_WANDER = 1,
    PACKAGE_PROCEDURE_EXPLORE_ACTIVATE = 2,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE = 3,
    PACKAGE_PROCEDURE_SLEEP = 4,
    PACKAGE_PROCEDURE_EAT = 5,
    PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT = 6,
    PACKAGE_PROCEDURE_AMBUSH_FOLLOW = 7,
    PACKAGE_PROCEDURE_ESCORT_ACTOR = 8,
    PACKAGE_PROCEDURE_ESCORT_OBJECT = 9,
    PACKAGE_PROCEDURE_DIALOGUE = 10,
    PACKAGE_PROCEDURE_ALARM = 11,
    PACKAGE_PROCEDURE_ACTIVATE = 12,
    PACKAGE_PROCEDURE_GREET = 13,
    PACKAGE_PROCEDURE_OBSERVE_COMBAT = 14,
    PACKAGE_PROCEDURE_OBSERVE_DIALOGUE = 15,
    PACKAGE_PROCEDURE_TALK_TO_DEAD = 0x10,
    PACKAGE_PROCEDURE_FLEE = 0x11,
    PACKAGE_PROCEDURE_TRESPASS = 0x12,
    PACKAGE_PROCEDURE_GET_UP = 0x13,
    PACKAGE_PROCEDURE_EXPLORE_NPC = 0x14,
    PACKAGE_PROCEDURE_MOUNT = 0x15,
    PACKAGE_PROCEDURE_DISMOUNT = 0x16,
    PACKAGE_PROCEDURE_DO_NOTHING = 0x17,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC = 0x18,
    PACKAGE_PROCEDURE_ACCOMPANY = 0x19,
    PACKAGE_PROCEDURE_USEITEMAT = 0x1a,
    PACKAGE_PROCEDURE_VAMPIRE_FEED = 0x1b,
    PACKAGE_PROCEDURE_AMBUSH = 0x1c,
    PACKAGE_PROCEDURE_SURFACE = 0x1d,
    PACKAGE_PROCEDURE_FLEE_NON_COMBAT = 0x1e,
    PACKAGE_PROCEDURE_SEARCH = 0x1f,
    PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION = 0x20,
    PACKAGE_PROCEDURE_WAIT_FOR_DIALOGUE = 0x21,
    PACKAGE_PROCEDURE_AVOID_REFERENCE = 0x22,
    PACKAGE_PROCEDURE_SANDBOX = 0x23,
    PACKAGE_PROCEDURE_PATROL = 0x24,
    PACKAGE_PROCEDURE_BUMP_REACTION = 0x25,
    PACKAGE_PROCEDURE_GRENADE_MINE_REACTION = 0x26,
    PACKAGE_PROCEDURE_GUARD = 0x27,
    PACKAGE_PROCEDURE_STEAL_WARN = 0x28,
    PACKAGE_PROCEDURE_PICKPOCKET_WARN = 0x29,
    PACKAGE_PROCEDURE_USEWEAPON = 0x2a,
    PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT = 0x2b,
    PACKAGE_PROCEDURE_MOVEMENT_BLOCKED = 0x2c,
    PACKAGE_PROCEDURE_CANNIBAL = 0x2d,
    PACKAGE_PROCEDURE_CUSTOM = 0x2e,
    PACKAGE_PROCEDURE_LANDING = 0x2f,
    PACKAGE_PROCEDURE_KEEP_AN_EYE_ON = 0x30,
    PACKAGE_PROCEDURE_WARN_TO_LEAVE = 0x31,
    PACKAGE_PROCEDURE_CUSTOM_FLEE = 0x32,
    PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT = 0x33,
    PACKAGE_PROCEDURE_COUNT = 0x34
};

// src: PDB 1.10.155 (base, GetPackType, GetPackageTarget and SetNeverRun with their parameters, the members at
// their offsets; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }
    PackageTarget* GetPackageTarget() { return pPackTarg; }
    void SetNeverRun(TESObjectREFR* apRef, bool abNeverRun);

    PACKAGE_DATA PackData;       // 0x20
    uint8_t unknown02c[0x4];
    TESPackageData* pPackData;   // 0x30
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40
    uint8_t unknown048[0xc0 - 0x48];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // 0xc0
    unsigned int uiRefCount;     // 0xc4
};

// src: PDB 1.10.155 (base, QSceneGenerated, SetSceneGenerated and its parameter, the getters the code calls, the
// members at their offsets; the size, 0xe8)
class DialoguePackage : public TESPackage
{
public:
    bool QSceneGenerated() const { return bSceneGenerated; }
    void SetSceneGenerated(bool abGenerated);
    // DialoguePackage::GetTargetOfConversation (src: PDB 1.10.155): the shared map has no name at this address.
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FUN_140f53000();
    // DialoguePackage::GetActorStartedConversation (src: PDB 1.10.155): the shared map has no name at this address.
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FUN_140f52fe0();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTalkingActor;        // 0xc8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLoc; // 0xcc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;               // 0xd0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;         // 0xd4
    bool bActorHeadTrack;   // 0xd8
    bool bCreatedPack;      // 0xd9
    uint8_t unknown0da[0x2];
    float fEventWaitTimer;  // 0xdc
    float fListenTimer;     // 0xe0
    bool bSceneGenerated;   // 0xe4
    uint8_t unknown0e5[0x3];
};

// src: PDB 1.10.155 (base, the member at its offset, the nested enumeration Flag; the size, 0xe8)
class BGSScene : public TESForm
{
public:
    enum Flag
    {
        BeginOnQuestStart = 0,
        StopQuestOnEnd = 1,
        ShowAllTextInEditor = 2,
        Repeats = 3,
        Interruptible = 4,
        PlayerDialogue = 5,
        NoPlayerExitDialogue = 6,
        PlayerRadioStation = 7,
        BroadCastScene = 8,
        PauseActorsCurrentSceneinDialogue = 9,
        LookAhead = 10,
        AllowDialogueCamera = 11,
        NoFollowerIdleChatter = 12
    };

    uint8_t unknown020[0x8];
    NiTFlags<unsigned int, BGSScene> m_uFlags; // 0x28
    uint8_t unknown02c[0xb8 - 0x2c];
    unsigned int uiFlags; // 0xb8
    uint8_t unknown0bc[0xe8 - 0xbc];
};

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IDebugText;

// src: PDB 1.10.155 (class, members, the constructor, the destructor, SetClientByteMasked and its parameters;
// the size, 0x30)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x142488de0
    BSPathingLocation(const BSPathingLocation& arLocation);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();

    void SetClientByteMasked(unsigned char aiB, unsigned char aucMask)
    {
        uiClientData = (uiClientData & ~aucMask) | aiB;
    }

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (class, members, the nested enumeration GOAL_RADIUS_TYPE, SetRadiusType and its parameter,
// the size, 0x50)
class BSPathingGoal
{
public:
    enum GOAL_RADIUS_TYPE
    {
        GOAL_RADIUS_NONE = 0,
        GOAL_RADIUS_SOFT = 1,
        GOAL_RADIUS_HARD = 2,
        GOAL_RADIUS_MASK = 3
    };

    void SetRadiusType(GOAL_RADIUS_TYPE aeType)
    {
        Location.uiClientData = (Location.uiClientData & ~GOAL_RADIUS_MASK) | aeType;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 7, SetActorAvoidanceParametersIgnoreOneActor and
// its parameter, the size, 0x140, gaps named by their offset)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiActorID);

    uint8_t unknown00c[0x3c];
    BSPathingGoal Goal;
    uint8_t unknown098[0x140 - 0x98];
};

// src: PDB 1.10.155 (base, the constructor, the destructor; the size, 0x140)
class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();

    virtual ~PathingRequest();
};

// src: PDB 1.10.155 (class, MakePathingLocation and its parameter)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PDB 1.10.155 (class, methods with their parameters, the members at their offsets; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* FUN_140e2a710();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);

private:
    bool ProcessDialogueActivate_High(Actor* apActor);

public:

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh; // 0x8
    HighProcessData* pHigh;             // 0x10
    ActorPackage CurrentPackage;        // 0x18
    float fHourLastProcessed;           // 0x48
    float fTimeAdjustmentsMade;         // 0x4c
    unsigned int iDateLastProcessed;    // 0x50
    CachedValues* pCachedValues;        // 0x58
    int iNumberItemsActivate;           // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;          // 0x98
    float fDeathTime;                   // 0x9c
    float fTrackedDamage;               // 0xa0
    TESBoundObject* pItemBeingUsed;     // 0xa8
    AITimer fCombatDelayTimer;          // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation; // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation; // 0xc4
    BGSListForm* pTargetFormList;       // 0xc8
    unsigned int CurrentSpeakingTopicID; // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation; // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;     // 0xd8
    short sFormListNumb;                // 0xdc
    unsigned char ucLowProcessFlags;    // 0xde
    unsigned char ucProcessLevel;       // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;               // 0xe1
    bool bEndAlarmOnActor;              // 0xe2
    bool bEscortingPlayer;              // 0xe3
    bool bUpdateEditorDeadModel;        // 0xe4
    bool bEditorDeadActive;             // 0xe5
    bool InitializingPosition;          // 0xe6
    uint8_t unknown0e7;
};

// fAIDialogueDistance (src: PDB 1.10.155), the game setting object that the dialogue distance is read from
extern SettingT<GameSettingCollection> fAIDialogueDistance;
// NiPoint3::INFINITY_POINT3 (src: PDB 1.10.155): a .rdata NiPoint3 with no name in the shared map, read through its placeholder
extern const NiPoint3 DAT_1438487e0;
// the pathing singleton's instance pointer, read through its placeholder (src: PDB 1.10.155)
extern Pathing* DAT_1458cd038;

// src: PC_PDB_2019 0x140e5a200
bool AIProcess::ProcessDialogueActivate_High(Actor* apActor)
{
    TESPackage* pPackage = FUN_140e2a710();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
        {
            apActor->EndDialogue();
            return true;
        }
    }

    if (sptarget->IsDead(false))
    {
        if (TESPackage* pCurrentPackage = apActor->GetPackageSetAsPcurrent())
        {
            apActor->EndDialogue();
            pCurrentPackage->SetNeverRun(sptarget, true);
            return false;
        }
    }

    if (pPackage->GetPackType() != PTYPE_IN_GAME_DIALOGUE)
    {
        apActor->InitiateDialogue(sptarget->IsActor(), 0, 0);
        return true;
    }

    DialoguePackage* pDialoguePackage = static_cast<DialoguePackage*>(FUN_140e2a710());
    if (apActor->GetCurrentScene())
    {
        if (!pDialoguePackage->QSceneGenerated())
            pDialoguePackage->SetSceneGenerated(true);

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptargettalker(pDialoguePackage->FUN_140f53000());
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spstartedconversation(pDialoguePackage->FUN_140f52fe0());

        if (apActor == spstartedconversation.getPtr())
        {
            float fDialogueDistance;
            if (pPackage->GetPackageTarget())
            {
                fDialogueDistance = static_cast<float>(pPackage->GetPackageTarget()->GetTargValue());
                if (!(fDialogueDistance > 0.0f))
                    fDialogueDistance = fAIDialogueDistance.uValue.f;
            }
            else
                fDialogueDistance = fAIDialogueDistance.uValue.f;
            // Q14: the talker's height read before the actor's, kept for the bytes (the PDB lists no such local; inline, or with the operands swapped, the target DIFFERS)
            float fTalkerZ = sptargettalker->GetLocationOnActor().z;
            if (fabsf(apActor->GetLocationOnActor().z - fTalkerZ) > 20.0f)
                fDialogueDistance += 20.0f;

            bool bTooFar;
            if (apActor->FUN_140daf800() && !apActor->FUN_140daf860())
            {
                NiPoint3 delta = DAT_1438487e0;
                apActor->FUN_140db03e0(delta);
                delta -= sptargettalker->data.Location;
                bTooFar = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 10000.0f;
            }
            else
            {
                bTooFar = apActor->GetDistanceSqFromReference(sptargettalker, false, false, true) > fDialogueDistance * fDialogueDistance;
            }

            if (bTooFar)
            {
                if (apActor->GetSitSleepState() != SIT_SLEEP_NORMAL)
                {
                    apActor->InitiateGetUpPackage();
                }
                else
                {
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(new PathingRequest);
                    BSPathingLocation targetLoc = DAT_1458cd038->MakePathingLocation(sptargettalker);
                    apActor->BuildRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(spRequest), targetLoc, fDialogueDistance, 0, false);
                    spRequest->Goal.SetRadiusType(BSPathingGoal::GOAL_RADIUS_HARD);
                    spRequest->SetActorAvoidanceParametersIgnoreOneActor(sptargettalker->iFormID);
                    apActor->SetPathfindingGoal(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(spRequest));
                }
            }
            else if (apActor->GetDistanceSqFromReference(sptargettalker, false, false, true) < fDialogueDistance * fDialogueDistance)
            {
                if (sptargettalker.getPtr())
                {
                    if (spstartedconversation.getPtr())
                    {
                        // Q14: the talker's sit state read before the rotate speed, kept for the bytes (the PDB lists no such local; inline, or read after the speed, the target DIFFERS)
                        SIT_SLEEP_STATE eTalkerSitSleepState = sptargettalker->GetSitSleepState();
                        float fRotateSpeed = FLT_MIN;
                        if (eTalkerSitSleepState == SIT_SLEEP_NORMAL && sptargettalker.getPtr() != apActor)
                            sptargettalker->RequestRotate(spstartedconversation->data.Location, fRotateSpeed);
                        if (spstartedconversation->GetSitSleepState() == SIT_SLEEP_NORMAL && spstartedconversation.getPtr() != sptargettalker.getPtr())
                            spstartedconversation->RequestRotate(sptargettalker->data.Location, fRotateSpeed);
                        if (apActor->GetCurrentScene())
                            apActor->GetCurrentScene()->m_uFlags.SetBit(false, 1 << BGSScene::ShowAllTextInEditor);
                        AddToProcedureIndexRunning(apActor, 1);
                    }
                }
            }
        }
        return true;
    }

    apActor->EndDialogue();
    return false;
}
}   // namespace f4m_140e5a200
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
