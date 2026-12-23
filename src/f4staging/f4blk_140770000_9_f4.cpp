// src/f4staging/f4blk_140770000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x1407795e0
namespace f4m_1407795e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSPathingLocation;
extern void FUN_142488da0(BSPathingLocation*);

class BSPathingLocation {
    float Location[3];
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation() { FUN_142488da0(this); }
    ~BSPathingLocation();
    void SetUnused() { uiFlags |= 2; }
};

struct BSIntrusiveRefCounted {
    mutable unsigned refCount;
    BSIntrusiveRefCounted() : refCount(0) {}
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

class PathingDoor : public BSPathingDoor {
    unsigned DoorID, hDoor;
    BSPathingLocation ThisSideDoorLoc, OtherSideDoorLoc;
public:
    PathingDoor() : DoorID(0), hDoor(0) {
        ThisSideDoorLoc.SetUnused();
        OtherSideDoorLoc.SetUnused();
    }
    virtual ~PathingDoor();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1407795e0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingDoor* BSTDerivedCreator<PathingDoor, BSPathingDoor>::Create() const;
}   // namespace f4m_1407795e0

// @f4 0x140779f40
namespace f4m_140779f40 {
class TESActorBase;
class Actor;
class PlayerCharacter;

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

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

class TESForm
{
public:
    virtual ~TESForm();
    bool IsInitiallyDisabled() const { return (uiFormFlags >> 11) & 1; }

    char pad08[0x8];
    uint32_t uiFormFlags;
    char pad14[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetInaccessible() const;
    bool GetHasOwner() const;
    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckCrime) const;
    bool GetMinUseDoor() const;
};

class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
};

class PlayerCharacter
{
public:
    Actor* GetActorDoingPlayerCommand();
};

extern PlayerCharacter* DAT_145aa4388;

__declspec(noalias) bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class HandleManager;

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    FUN_14000ac90(ahHandle, spResult);
    return spResult;
}

class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    long uiRefCount;
};

class PathingDoor : public BSPathingDoor
{
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class ActorLockData
{
public:
    ActorLockData(Actor* apActor);
    ~ActorLockData();
    ActorLockData& operator=(const ActorLockData& arRhs);

    TESActorBase* pActorBase;
    char pad08[0x20];
};

class DoorLock
{
public:
    DoorLock();
    void SetFromDoorRef(TESObjectREFR* apDoor);
    bool CanActorUnlockDoorLock(const ActorLockData& aLockData, TESObjectREFR* apDoor, bool& arCrime) const;

    char pad00[0x40];
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const = 0;

    char pad08[0x8];
};

class PathingLockData : public BSPathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const;

    BSPointerHandle<Actor> hActor;
    mutable ActorLockData LockData;
    bool bRespectMinUse;
};

extern SettingT<INISettingCollection> fMinimalUsePathingCostSC;

class PathingDoorPointer
{
public:
    PathingDoorPointer(PathingDoor* apDoor) : pPtr(apDoor) { if (apDoor) _InterlockedIncrement(&apDoor->uiRefCount); }
    ~PathingDoorPointer()
    {
        if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    PathingDoor* operator->() const { return pPtr; }

    PathingDoor* pPtr;
};

// src: PC_PDB_2019 0x140779f40
bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const
{
    bool bresult = false;
    if (aspDoor.pPtr)
    {
        PathingDoorPointer sppathingDoor(static_cast<PathingDoor*>(aspDoor.pPtr));
        NiPointer<TESObjectREFR> spdoor = GetRefSmartPointer(sppathingDoor->QDoor());
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
        if (spactor && spdoor && !spdoor->GetInaccessible() && !spdoor->IsInitiallyDisabled())
        {
            arRetCommandMode = DAT_145aa4388->GetActorDoingPlayerCommand() == spactor;
            bool bdummy = false;
            DoorLock tempDoorLock;
            tempDoorLock.SetFromDoorRef(spdoor);
            if (!LockData.pActorBase)
                LockData = ActorLockData(spactor);
            else
                LockData.pActorBase = spactor->GetActorBase();
            if (!(spdoor->GetHasOwner() && spdoor->IsAnOwner(spactor, true, false)) && !tempDoorLock.CanActorUnlockDoorLock(LockData, spdoor, bdummy))
            {
                bresult = false;
            }
            else
            {
                bresult = true;
                arRetCost = 1.0f;
                if (spdoor->GetMinUseDoor() && bRespectMinUse)
                    arRetCost = fMinimalUsePathingCostSC.uValue.f;
            }
        }
    }
    return bresult;
}
}   // namespace f4m_140779f40
