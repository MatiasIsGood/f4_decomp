// src/f4staging/f4blk_140fd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

// @f4 0x140fd0850
namespace f4m_140fd0850 {
class HandleManager;
class MagicCaster;
class MagicItem;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    // src: PC_PDB_2019 0x140401f90 (slot 7c)
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    MagicCaster* DetermineMagicCaster() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0850
MagicCaster* Projectile::DetermineMagicCaster() const
{
    // Only a projectile cast as a spell has a caster: the shooter's caster for the projectile's casting source.
    // Q14: the answer goes through a local set in the branch; returning it from inside the branch compiles to
    // different code (the saved register is stored at the top and the two empty exits share one block).
    MagicCaster* pCaster = 0;
    if (pSpell) {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to different code. The handle is handed over as a copy from the getter; passing the
        // member itself also compiles to different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter)
            pCaster = spshooter->GetMagicCaster(eCastingSource);
    }
    return pCaster;
}
}   // namespace f4m_140fd0850

// @f4 0x140fd08f0
namespace f4m_140fd08f0 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody;

struct hknpActivationBehavior
{
    enum Enum
    {
        MANUAL = 0,
        ACTIVATE = 1
    };
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior = hknpActivationBehavior::ACTIVATE);

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    hknpBSWorld* FUN_141d7f880() const;   // AccessWorld
};

extern float DAT_145ad6ef8;   // havok world scale

class Projectile
{
public:
    void SetPosition(const NiPoint3& arLoc);

    hkUint8 pad000[0x170];
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 170
};


__forceinline void NiPoint3ToHkVector4(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = DAT_145ad6ef8 * arPoint.x;
    arVector(1) = DAT_145ad6ef8 * arPoint.y;
    arVector(2) = DAT_145ad6ef8 * arPoint.z;
    arVector(3) = 0.0f;
}

__forceinline hkVector4f NiPoint3ToHkVector4(const NiPoint3& arPoint)
{
    hkVector4f kVector;
    kVector(0) = DAT_145ad6ef8 * arPoint.x;
    kVector(1) = DAT_145ad6ef8 * arPoint.y;
    kVector(2) = DAT_145ad6ef8 * arPoint.z;
    kVector(3) = 0.0f;
    return kVector;
}

// src: PC_PDB_2019 0x140fd08f0
void Projectile::SetPosition(const NiPoint3& arLoc)
{
    if (spCollisionObject && spCollisionObject->GetBody())
    {
        hkVector4f transl;
        transl(0) = DAT_145ad6ef8 * arLoc.x;
        transl(1) = DAT_145ad6ef8 * arLoc.y;
        transl(2) = DAT_145ad6ef8 * arLoc.z;
        transl(3) = 0.0f;
        bhkWorldLock lock(spCollisionObject->FUN_141d7f880(), bhkWorldLock::kWrite);
        spCollisionObject->FUN_141d7f880()->setBodyPosition(spCollisionObject->GetBodyId(), transl);
    }
}
}   // namespace f4m_140fd08f0

// @f4 0x140fd0e20
namespace f4m_140fd0e20 {
class HandleManager;
class MagicItem;
class NiAVObject;
class TESObjectCELL;

namespace MagicSystem
{
    // src: PC_PDB_2019 (MagicSystem::CastingSource)
    // which hand or source a spell is cast from; its values are not used here
    enum CastingSource
    {
    };
}

// src: RTTI (MagicCaster)
// src: reasoned name (the node a caster's spells leave from, in virtual slot 0f; none of the other slots is used
// here, each carries its slot number)
class MagicCaster
{
public:
    virtual ~MagicCaster();                 // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e();
    virtual NiAVObject* GetMagicNode();     // 0f
};

// src: PC_PDB_2019 (BGSEquipIndex, a 4-byte index of an equipped item)
class BGSEquipIndex
{
public:
    uint32_t iIndex;
};

// src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 0x14034cf40
    NiAVObject* GetFireNode(NiAVObject* apRoot, NiAVObject* apWeaponRoot, bool abFirstPerson) const;
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>: the object, then its instance data)
struct BGSObjectInstanceWEAP
{
    TESObjectWEAP* pObject;
    void* spInstanceData;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8, the spell at 1c8, the casting source at 1d0)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0850
    MagicCaster* DetermineMagicCaster() const;
    NiAVObject* GetFireNode() const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
    uint64_t hSndHandle;                    // 1b0
    uint64_t hSndCountdown;                 // 1b8
    void* pExplosion;                       // 1c0
    MagicItem* pSpell;                      // 1c8
    MagicSystem::CastingSource eCastingSource;      // 1d0
    void* pAVEffect;                        // 1d8
    void* spProjectileDBFiles;              // 1e0
    void* hMuzzleFlashDBHandle;             // 1e8
    void* spMuzzleFlashArt;                 // 1f0
    void* pParticles;                       // 1f8
    uint32_t eTargetLimb;                   // 200
    void* spTargetLimbObj;                  // 208
    NiAVObject* pClonePoolKey;              // 210
    float fPower;                           // 218
    float fSpeedMult;                       // 21c
    float fRange;                           // 220
    float fAge;                             // 224
    float fDamage;                          // 228
    float fAlpha;                           // 22c
    float fExplosionTimer;                  // 230
    float fBlinkTimer;                      // 234
    BGSObjectInstanceWEAP WeaponSource;     // 238
    void* pAmmoSource;                      // 248
    BGSEquipIndex EquipIndex;               // 250
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d979b0
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 0x140fd0e20
NiAVObject* Projectile::GetFireNode() const
{
    // A projectile cast as a spell leaves from the magic node of its caster.
    MagicCaster* pCaster = DetermineMagicCaster();
    NiAVObject* pFireNode = pCaster ? pCaster->GetMagicNode() : 0;
    // Q14: the caster is tested again with the node; testing the node alone compiles to different code (the
    // node is known to be null below, so its register and the separate early exit are dropped).
    if (pCaster && pFireNode)
        return pFireNode;

    // Otherwise the shooter decides: an actor fires from its equipped item, any other reference from the fire
    // node of the projectile's weapon on its 3D.
    // Q14: the holder lives in a block of its own that returns its own result; one result variable for the
    // whole function, or the holder in the function scope, compiles to different code (the result and the
    // zero trade registers and the exit without a shooter shares the last epilogue).
    {
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder
        // with a destructor compiles to different code. The handle is handed over as a copy from the getter.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        if (spshooter) {
            NiAVObject* pNode = 0;
            Actor* pActor = spshooter->formType == 0x41 ? static_cast<Actor*>(spshooter.m_pObject) : 0;
            if (pActor) {
                pNode = pActor->GetFireNode(EquipIndex);
            } else {
                TESObjectWEAP* pWeapon = WeaponSource.pObject;
                if (pWeapon)
                    pNode = pWeapon->GetFireNode(spshooter->Get3D(), 0, true);
            }
            return pNode;
        }
    }
    return pFireNode;
}
}   // namespace f4m_140fd0e20

// @f4 0x140fd0f10
namespace f4m_140fd0f10 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (NiPoint3: x, y, z)
class NiPoint3
{
public:
    // Q14: the assignment and the sum are written out member by member; with the implicit assignment the node's
    // position is copied through a different register and the function is 2 bytes shorter, and with the three
    // sums written in the body the first addition takes its operands the other way round.
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (NiRefObject)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: modding-community layout (NiTransform: a rotation of three 16-byte rows, the translation, the scale)
class NiTransform
{
public:
    float m_Rotate[12];         // 00
    NiPoint3 m_Translate;       // 30
    float m_fScale;             // 3c
};

// src: RTTI (NiAVObject)
// src: modding-community layout (parent at 10, local transform at 30, world transform at 70)
class NiAVObject : public NiRefObject
{
public:
    void* m_pParent;            // 10
    void* m_spCollisionObject;  // 18
    void* m_pBound;             // 20
    void* m_pUserData;          // 28
    NiTransform m_kLocal;       // 30
    NiTransform m_kWorld;       // 70
};

// src: reasoned name (holds one counted reference to a scene object and drops it when it goes out of scope)
class NiAVObjectRef
{
public:
    explicit NiAVObjectRef(NiAVObject* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiAVObjectRef()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator NiAVObject*() const { return m_pObject; }
    NiAVObject* operator->() const { return m_pObject; }

private:
    NiAVObjectRef(const NiAVObjectRef&);
    NiAVObjectRef& operator=(const NiAVObjectRef&);

    NiAVObject* m_pObject;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b();
    // src: PC_PDB_2019 0x140405e50 (slot 8c)
    virtual NiAVObject* Get3D() const;
    virtual void Virtual8d();
    // src: reasoned name (slot 8e answers a yes/no question about the reference; nothing bound to the slot names
    // it, and the player's position is added to the fire node only when it says no)
    virtual bool Virtual8e() const;
    virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float angleW;                           // cc
    NiPoint3 location;                      // d0
    float locationW;                        // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (PlayerCharacter: its TESObjectREFR base is at 0)
class PlayerCharacter : public TESObjectREFR
{
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140fd0e20
    NiAVObject* GetFireNode() const;
    bool GetFireNodePos(NiPoint3& arPos) const;

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;  // 1ac
};


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: modding-community layout (the player as a reference, the player character)
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140fd0f10
bool Projectile::GetFireNodePos(NiPoint3& arPos) const
{
    // The position starts at the world position of the projectile's fire node, held for the whole function.
    // Q14: the node is kept in a named pointer and the test is made on it, not on the holder; testing the holder
    // (or building the holder straight from the call) makes the projectile and the node trade registers and the
    // node is read again for each member of the copy.
    NiAVObject* pFireNode = GetFireNode();
    NiAVObjectRef spfirenode(pFireNode);
    if (pFireNode)
        arPos = spfirenode->m_kWorld.m_Translate;

    // When the player fired it and slot 8e says no, the player's own position is added.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code. The handle is handed over as a copy from the getter.
    BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
    if (spshooter && spshooter == DAT_1459d6fd0 && !DAT_145aa4388->Virtual8e())
        arPos += spshooter->location;

    return spfirenode != 0;
}
}   // namespace f4m_140fd0f10
