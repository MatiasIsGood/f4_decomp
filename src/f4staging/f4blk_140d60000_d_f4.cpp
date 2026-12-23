// src/f4staging/f4blk_140d60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140d6ddb0
namespace f4m_140d6ddb0 {
class EquippedItem;
class AIProcess;
class HandleManager;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

template <class T, class Handle>
inline bool operator==(const BSPointerHandle<T, Handle>& arLhs, const BSPointerHandle<T, Handle>& arRhs)
{
    return arLhs.kHandle.uiBits == arRhs.kHandle.uiBits;
}

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (the form part of a reference, 0x20 bytes)
class TESFormPart
{
public:
    virtual ~TESFormPart();

    char cData[0x18];
};

// src: PC_PDB_2019 (the reference part of an actor, up to its ActorState base at 0x128)
class TESObjectREFRPart : public TESFormPart, public BSHandleRefObject
{
public:
    char cData[0xf8];
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED = 0,
    WEAPON_STATE_WANT_TO_DRAW = 1,
    WEAPON_STATE_DRAWING = 2,
    WEAPON_STATE_DRAWN = 3,
};

// The enumerator names are not in the facts; 2 is the value the sheathe handler passes.
enum WEAPON_CULL_TYPE
{
    WEAPON_CULL_TYPE_2 = 2,
};

// src: PC_PDB_2019 (ActorState: SetWeaponMagicDrawn in vtable slot 33, the weapon state in bits 1-3 of the second flags)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual bool SetWeaponMagicDrawn(bool abDrawn);   // slot 33 (+0x108)

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(uiWeaponState); }

    unsigned int uiFlags1;
    unsigned int uiFlags2Low : 1;
    unsigned int uiWeaponState : 3;
    unsigned int uiFlags2High : 28;
};

// src: PC_PDB_2019 (Actor, 1168 bytes: BSHandleRefObject at 0x20, ActorState at 0x128, pCurrentProcess at 0x300)
class Actor : public TESObjectREFRPart, public ActorState
{
public:
    bool IsOnMount() const;

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    char cActor[0x300 - 0x138];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    void EnableTorchLight();
};

// src: PC_PDB_2019 (PlayerCamera: the camera target handle at 0x64)
class PlayerCamera
{
public:
    void ProcessWeaponDrawnChange(bool abDrawn);

    char cData[0x64];
    BSPointerHandle<Actor> hCameraTarget;
};

extern PlayerCharacter* DAT_1459d6fd0;           // the player
extern PlayerCharacter* DAT_145aa4388;           // the player character singleton
extern PlayerCamera* DAT_1458ceb28;              // the player camera
extern const BSPointerHandle<Actor> DAT_1438cce04;    // the invalid actor handle

// The handle of an actor; one that is already being destroyed (no handle references left) gets the invalid handle.
inline BSPointerHandle<Actor> GetActorHandle(Actor& arActor)
{
    if ((arActor.GetRefCount() & 0x3ff) == 0)
        return DAT_1438cce04;
    BSPointerHandle<Actor> hNew(BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(&arActor));
    return hNew;
}

namespace
{
    // The lambda run on each equipped weapon of the actor.
    struct SheatheWeaponFunctor
    {
        Actor& rActor;
        AIProcess*& rpProcess;
    };
}

// Passes the equipped items of one form type to the functor.
template <class F>
struct EquippedTypeFilter
{
    const unsigned char& rcType;
    const F* const& rpFunctor;
};

void FUN_140dd3100(BSTArray<EquippedItem>* apItems, const EquippedTypeFilter<SheatheWeaponFunctor>& arFilter);   // BSTArray<EquippedItem>::ForEach<lambda>

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    bool SetWeaponBonesCulled(const Actor& arActor, bool abCulled, WEAPON_CULL_TYPE aeType);

    BSSpinLock* FUN_140e7ace0();                  // AIProcess::GetEquippedItemArray (its lock)
    BSTArray<EquippedItem>* FUN_140e7ad00();      // AIProcess::GetEquippedItemArray

    // Runs the functor on the equipped items of a form type, under the equipped items' lock.
    template <class F>
    void ForEachEquippedItemOfType(unsigned char acType, const F& arFunctor)
    {
        const F* const pFunctor = &arFunctor;
        BSAutoLock<BSSpinLock> kLock(FUN_140e7ace0());
        BSTArray<EquippedItem>* pItems = FUN_140e7ad00();
        if (pItems)
        {
            const EquippedTypeFilter<F> kFilter = { acType, pFunctor };
            FUN_140dd3100(pItems, kFilter);
        }
    }
};

namespace WeaponHandlerHelper
{
    void WeaponSheatheHandler(Actor& arActor);
}

// Puts the actor's weapon away: culls the weapon bones, clears the drawn state, updates the equipped weapons, and
// updates the player's torch and the camera.
// src: PC_PDB_2019 0x140d6ddb0
void WeaponHandlerHelper::WeaponSheatheHandler(Actor& arActor)
{
    AIProcess* pprocess = arActor.GetCurrentProcess();
    if (pprocess && arActor.GetWeaponState() >= WEAPON_STATE_DRAWN)
        pprocess->SetWeaponBonesCulled(arActor, true, WEAPON_CULL_TYPE_2);
    arActor.SetWeaponMagicDrawn(false);
    if (pprocess)
    {
        const SheatheWeaponFunctor kFunctor = { arActor, pprocess };
        pprocess->ForEachEquippedItemOfType(0x2b, kFunctor);
        if (&arActor == DAT_1459d6fd0)
            DAT_145aa4388->EnableTorchLight();
    }
    if (GetActorHandle(arActor) == DAT_1458ceb28->hCameraTarget || arActor.IsOnMount())
        DAT_1458ceb28->ProcessWeaponDrawnChange(false);
}
}   // namespace f4m_140d6ddb0
